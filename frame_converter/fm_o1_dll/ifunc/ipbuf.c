/*
 * файл ipbuf.с - реализация средств управления процессом
 * буферизации и асинхронной передачи покадровых пакетов
 * на основе клиент-серверной модели взаимодействия
 * между комплексом-потребителем и комплексом-источником
 * покадровых данных.
 */

#ifdef _BUF_CTRL

#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "../ifunc/multythr.h"
#include "../ifunc/rt_serv.h"
#include "../ifunc/stst.h"
#include "../ifunc/ipbuf.h"

#define    PRINT_BUF_LEN    0
#define    PRINT_REAL_LEN   0

int
kadr_io_proc(
    SOCKET              socket,
    int                 sock_type,
    int                 to0from1,
    char                *buf,
    int                 *len,
    FILE                *flog)
{
    int                 real_len = *len;
    int                 buf_len;
    unsigned char       *pbuf_len = (unsigned char *)&buf_len;
    int                 ret;
    int                 num_io = 0;
    char                *diag = (to0from1 == 1)? "recv": "send";
#ifdef _MultiCore
#define IO(pp, sz, opcode) fprintf(flog, "Macros IO\n")
#else
#define IO(pp, sz, opcode)\
    num_io++;\
    ret = sock_io(socket, sock_type, to0from1, (char *)pp, sz, flog);\
    if (ret != 0) {\
        if (flog) fprintf(flog, "kadr_io_proc: %d-th sock_io() ret %d, %s error\n",\
            num_io, ret, diag);\
        return (-1);\
    }
#endif

    UINT32_INTO(pbuf_len, 0, real_len);

    IO(pbuf_len, sizeof (int), to0from1);

    if (flog && PRINT_BUF_LEN) 
        fprintf(flog, "kadr_io_proc: buf_len - %.2x%.2x%.2x%.2x\n",
            0xff & pbuf_len[0], 0xff & pbuf_len[1], 
            0xff & pbuf_len[2], 0xff & pbuf_len[3]);

    if (to0from1 == 1) {
        real_len = UINT32_OUT(pbuf_len, 0);
        if (flog && PRINT_REAL_LEN) 
            fprintf(flog, "kadr_io_proc: real_len %d\n", real_len);
        if (real_len > *len) {
            return (-2);
        } else if (real_len < 0) {
            return (-3);
        }
        *len = real_len;
    } else {
        if (flog && PRINT_REAL_LEN) 
            fprintf(flog, "kadr_io_proc: real_len %d\n", real_len);
    }

    if (real_len > 0) {
        IO(buf, real_len, to0from1);
    }
    return (0);
}

/*
 * Процедура обмена через сокет данными буфера,
 * при выдаче производится эмуляция обмена с формированием
 * буфера для последующей асинхронной выдачи по запросу
 */
int
buf_io(BUF_CTRL_t *buf_ctrl)
{
    FILE    *flog = buf_ctrl->ipio_ctrl->flog;
    int    ret, rval = 0;
    int    buf_len;
    char    *buf;
    unsigned int    mod_buf;
    unsigned int    ind_buf;
    RT_STAMP_t    rt0 = rt_stamp(), rt1, dt;
    int    io_lost_bufs = 0;
    char rt_str[12];

#ifndef _MultiCore
    if (buf_ctrl->ns == INVALID_SOCKET) {
        attempt_state_stat(&buf_ctrl->iprt_stst);

        if (!buf_ctrl->ipio_ctrl->server_mode || buf_ctrl->ipio_ctrl->s == INVALID_SOCKET) {
            ret = init_ip_socket(
                buf_ctrl->ipio_ctrl->ip,
                buf_ctrl->ipio_ctrl->ip_port,
                buf_ctrl->ipio_ctrl->sock_type,
                buf_ctrl->ipio_ctrl->server_mode,
                buf_ctrl->ipio_ctrl->num_clients,
                buf_ctrl->ipio_ctrl->max_buf_len,
                &buf_ctrl->ipio_ctrl->s,
                flog);
            if (ret != 0) {
                if (flog) fprintf(flog, "buf_io: init_ip_socket() error %d\n", ret);
                return(-1);
            }
        }
        if (!buf_ctrl->ipio_ctrl->server_mode) {
            if (buf_ctrl->ipio_ctrl->s == INVALID_SOCKET) {
                if (flog) fprintf(flog, "buf_io: no connect\n");
                return(-2);
            }
            buf_ctrl->ns = buf_ctrl->ipio_ctrl->s;
        } else {
            if (buf_ctrl->ipio_ctrl->s == INVALID_SOCKET) {
                if (flog) fprintf(flog, "buf_io: no socket\n");
                return(-3);
            }
            if (buf_ctrl->ipio_ctrl->sock_type == SOCK_STREAM) {
                ret = accept_ip_socket(buf_ctrl->ipio_ctrl->s,
                    buf_ctrl->ipio_ctrl->max_buf_len, &buf_ctrl->ns,
                    &buf_ctrl->sin_addr, flog);

                if (ret != 0 || buf_ctrl->ns == INVALID_SOCKET) {
                    if (flog) fprintf(flog, "buf_io: accept_ip_socket() error %d\n", ret);
                    return(-4);
                }
            } else {
                buf_ctrl->ns = buf_ctrl->ipio_ctrl->s;
            }
        }
        ready_state_stat(&buf_ctrl->iprt_stst);
        MUTEX_LOCK(buf_ctrl->mutex);
        buf_ctrl->all_bufs += (buf_ctrl->curr_io_bufs +
            buf_ctrl->curr_lost_bufs);
        buf_ctrl->curr_bufs -= (buf_ctrl->curr_io_bufs +
            buf_ctrl->curr_lost_bufs);
        buf_ctrl->io_bufs += buf_ctrl->curr_io_bufs;
        buf_ctrl->curr_io_bufs = 0;
        buf_ctrl->lost_bufs += buf_ctrl->curr_lost_bufs;
        buf_ctrl->curr_lost_bufs = 0;
        buf_ctrl->io_lost_bufs += buf_ctrl->curr_io_lost_bufs;
        buf_ctrl->curr_io_lost_bufs = 0;
        MUTEX_UNLOCK(buf_ctrl->mutex);
    }
#endif

    while (1) {
        MUTEX_LOCK(buf_ctrl->mutex);
        if (buf_ctrl->ipio_ctrl->to0from1 == 1) {
            ind_buf = buf_ctrl->ind_buf_io + 1;
            mod_buf = ind_buf % buf_ctrl->ipio_ctrl->num_buf;

            if (buf_ctrl->ind_buf_io > buf_ctrl->ind_buf &&
                mod_buf == ((buf_ctrl->ind_buf + 1) % buf_ctrl->ipio_ctrl->num_buf)) {
                buf_ctrl->ind_buf++;
                buf_ctrl->curr_lost_bufs++;
            }

            buf_len = buf_ctrl->ipio_ctrl->max_buf_len;
            buf_ctrl->buf_len[mod_buf] = 0;
            MUTEX_UNLOCK(buf_ctrl->mutex);
            break;
        }
        if (buf_ctrl->ind_buf && buf_ctrl->ind_buf_io < buf_ctrl->ind_buf) {
            ind_buf = (++buf_ctrl->ind_buf_io);
            mod_buf = ind_buf % buf_ctrl->ipio_ctrl->num_buf;
            buf_len = buf_ctrl->buf_len[mod_buf];
            if (buf_len > 0) {
                buf_ctrl->buf_len[mod_buf] = 0;
                buf_ctrl->cur_buf_io = buf_ctrl->ind_buf_io;
                MUTEX_UNLOCK(buf_ctrl->mutex);
                break;
            }
            /* буфер пуст, сразу переходим к следующему */
            MUTEX_UNLOCK(buf_ctrl->mutex);
            continue;
        }
        MUTEX_UNLOCK(buf_ctrl->mutex);
        /* все буфера пусты, подождем */
        return (-5);
    }

    buf = buf_ctrl->buf[mod_buf];

    if ((ret = kadr_io_proc(buf_ctrl->ns, buf_ctrl->ipio_ctrl->sock_type,
            buf_ctrl->ipio_ctrl->to0from1, buf, &buf_len, flog))) {
        buf_len = 0;
        io_lost_bufs = 1;
        if (flog) fprintf(flog, "buf_io: ind_buf %d, kadr_io_proc error %d\n", ind_buf, ret);
#ifndef _MultiCore
    if (buf_ctrl->ipio_ctrl->sock_type == SOCK_STREAM) {
        unready_state_stat(&buf_ctrl->iprt_stst);
#ifdef    WIN32
        ret = closesocket(buf_ctrl->ns);
#else
        ret = close(buf_ctrl->ns);
#endif
        if (ret != 0) {
            perror("buf_io: close ns"); exit(1);
        }
        buf_ctrl->ns = INVALID_SOCKET;
    }
#endif
        rval = -7;
    }
    rt1 = rt_stamp();
    dt = rt_stamp_minus(rt1, rt0);

    MUTEX_LOCK(buf_ctrl->mutex);
    if (buf_ctrl->ipio_ctrl->debug) {
        if (flog) fprintf(flog, "buf_io: ind_buf_io %d, buf_len %d\n",
            buf_ctrl->ind_buf_io, buf_len);
    }
    buf_ctrl->curr_io_bufs++;
    buf_ctrl->curr_io_lost_bufs += io_lost_bufs;
    if (buf_ctrl->ipio_ctrl->to0from1 == 0) {
        buf_ctrl->cur_buf_io = 0;
    } else {
        buf_ctrl->ind_buf_io++;
        buf_ctrl->buf_len[mod_buf] = buf_len;
        buf_ctrl->buf_stamp[mod_buf] = rt1;
        buf_ctrl->curr_bufs++;
    }
    MUTEX_UNLOCK(buf_ctrl->mutex);

    if (buf_ctrl->ipio_ctrl->debug) {
        if (flog) {
            onlytime(rt1, rt_str);

            fprintf(flog, "buf_io %s.%d: kadr %d io for %d mls\n",
                rt_str, RT_USEC(rt1), ind_buf, RT2MLS(dt));
        }
    }

    return (rval);
}

/*
 * Процедура формирования или разбора буфера данных кадра
 * (формирование - для последующей асинхронной выдачи по запросу)
 */
int
buf_io_v(
    BUF_CTRL_t    *buf_ctrl,
    char    *bufkadr,
    int    *buflen,
    FILE    *flog)
{
    char    *diag = (buf_ctrl->ipio_ctrl->to0from1 == 1)? "recv": "send";
    int    ret, rval = 0;
    int    len = 0;
    char    *buf;

    if ((ret = get_buf_io_v(buf_ctrl, &buf, &len, flog))) {
        if (flog) fprintf(flog, "buf_io_v %s: get_buf_io_v error %d\n",
            diag, ret);
        return (-1);
    }

    if (buf_ctrl->ipio_ctrl->to0from1 == 0) {
        if (len < *buflen) {
            if (flog) fprintf(flog, "buf_io_v %s: buf_io len (%d) <"
                " buflen (%d)\n",
                diag, len, *buflen);
            len = 0;
            rval = -2;
        } else {
            len = *buflen;
            memcpy(buf, bufkadr, len);
        }
    } else {
        *buflen = len;
        memcpy(bufkadr, buf, len);
    }

    if ((ret = adopt_buf_io_v(buf_ctrl, len, flog))) {
        if (flog) fprintf(flog, "buf_io_v %s: adopt_buf_io_v error %d\n",
            diag, ret);
        rval = -3;
    }

    return (rval);
}

/*
 * Процедура выборки буфера для подготовки/извлечения данных
 */
int
get_buf_io_v(
    BUF_CTRL_t    *buf_ctrl,
    char    **bufkadr,
    int    *buflen,
    FILE    *flog)
{
    char    *diag = (buf_ctrl->ipio_ctrl->to0from1 == 1)? "recv": "send";
    unsigned int    mod_buf;

    MUTEX_LOCK(buf_ctrl->mutex);
    if (buf_ctrl->ind_buf_get > 0) {
        if (flog) fprintf(flog, "\nget_buf_io_v %s error: ind_buf_get(%d) > 0\n",
            diag, buf_ctrl->ind_buf_get);
        MUTEX_UNLOCK(buf_ctrl->mutex);
        return (-1);
    }

if (buf_ctrl->ipio_ctrl->to0from1 == 0) {
    mod_buf = (buf_ctrl->ind_buf + 1) % buf_ctrl->ipio_ctrl->num_buf;
    /*
     * Буфер очередного кадра занят в обмене, переходим к следующему
     */
    if (buf_ctrl->cur_buf_io && mod_buf == (buf_ctrl->cur_buf_io % buf_ctrl->ipio_ctrl->num_buf)) {
        mod_buf = (++buf_ctrl->ind_buf + 1) % buf_ctrl->ipio_ctrl->num_buf;
    }
    /*
     * Буфер не пуст (еще не выдан), и будет потерян (перезаписан новым
     * кадром), определяем его пустым, если он же - следующий для выдачи,
     * сдвигаем io указатель
     */
    if (buf_ctrl->buf_len[mod_buf]) {
        buf_ctrl->buf_len[mod_buf] = 0;
        buf_ctrl->curr_lost_bufs++;
        if (mod_buf == ((buf_ctrl->ind_buf_io + 1) % buf_ctrl->ipio_ctrl->num_buf)) {
            buf_ctrl->ind_buf_io++;
        }
    }
} else if (buf_ctrl->ind_buf_io && buf_ctrl->ind_buf < buf_ctrl->ind_buf_io) {
    /*
     * Есть неизвлеченные принятые кадры
     */
    mod_buf = (buf_ctrl->ind_buf + 1) % buf_ctrl->ipio_ctrl->num_buf;
    if (!buf_ctrl->buf_len[mod_buf]) {
        if (flog) fprintf(flog, "get_buf_io_v %s error: buf_len[%d] == 0,\n",
            diag, buf_ctrl->ind_buf);
        MUTEX_UNLOCK(buf_ctrl->mutex);
        return (-2);
    }
    /*
     * Увеличиваем счет извлеченных кадров, взводим признак извлечения
     */
    buf_ctrl->ind_buf_get = ++buf_ctrl->ind_buf;
} else {
    if (flog) fprintf(flog, "get_buf_io_v %s: are no bufs for io\n", diag);
    MUTEX_UNLOCK(buf_ctrl->mutex);
    return (-3);
}
    if (buf_ctrl->ipio_ctrl->debug) {
        if (flog) fprintf(flog, "get_buf_io_v: ind_buf %d, ind_buf_io %d,\n",
            buf_ctrl->ind_buf, buf_ctrl->ind_buf_io);
    }
    MUTEX_UNLOCK(buf_ctrl->mutex);

    *bufkadr = buf_ctrl->buf[mod_buf];
if (buf_ctrl->ipio_ctrl->to0from1 == 0) {
    *buflen = buf_ctrl->ipio_ctrl->max_buf_len;
} else {
    *buflen = buf_ctrl->buf_len[mod_buf];
}
    if (buf_ctrl->ipio_ctrl->debug) {
        if (flog) fprintf(flog, "get_buf_io_v: buflen %d\n", *buflen);
    }
    return (0);
}

/*
 * Процедура "адапатации" буфера для последующей
 * асинхронной выдачи (подготовленного) или использования
 */
int
adopt_buf_io_v(
    BUF_CTRL_t    *buf_ctrl,
    int    buflen,
    FILE    *flog)
{
    char    *diag = (buf_ctrl->ipio_ctrl->to0from1 == 1)? "recv": "send";
    unsigned int    mod_buf;
    RT_STAMP_t    rt = rt_stamp();

    if (buflen < 0 || buflen > buf_ctrl->ipio_ctrl->max_buf_len) {
        if (flog) fprintf(flog, "adopt_buf_io_v %s error: buflen/max (%d)/%d\n",
            diag, buflen, buf_ctrl->ipio_ctrl->max_buf_len);
        return (-1);
    }

    MUTEX_LOCK(buf_ctrl->mutex);
    if (buf_ctrl->ipio_ctrl->to0from1 == 0) {
        mod_buf = ++buf_ctrl->ind_buf % buf_ctrl->ipio_ctrl->num_buf;
        buf_ctrl->buf_len[mod_buf] = buflen;
        buf_ctrl->buf_stamp[mod_buf] = rt;
        buf_ctrl->curr_bufs++;
    } else if (buf_ctrl->ind_buf_get == 0) {
        MUTEX_UNLOCK(buf_ctrl->mutex);
        if (flog) fprintf(flog, "adopt_buf_io_v %s error: ind_buf_get = 0\n",
            diag);
        return (-2);
    } else {
        buf_ctrl->ind_buf_get = 0;
    }
    if (buf_ctrl->ipio_ctrl->debug) {
        if (flog) fprintf(flog, "adopt_buf_io_v: ind_buf %d, ind_buf_io %d\n",
            buf_ctrl->ind_buf, buf_ctrl->ind_buf_io);
    }
    MUTEX_UNLOCK(buf_ctrl->mutex);

    if (buf_ctrl->ipio_ctrl->debug) {
        if (flog) fprintf(flog, "adopt_buf_io_v: buflen %d\n", buflen);
    }
    return (0);
}

/*
 * печать статистики потерь пакетов данных обмена
 */
void
print_buf_ctrl_stat(BUF_CTRL_t *buf_ctrl, FILE *flog)
{
    unsigned int    all_bufs;    /* количество готовых буферов */
    unsigned int    io_bufs;        /* количество io */
    unsigned int    lost_bufs;    /* количество потерь буфера */
    unsigned int    io_lost_bufs;    /* количество потерь при обмене */

    unsigned int    curr_bufs;
    unsigned int    curr_io_bufs;
    unsigned int    curr_lost_bufs;
    unsigned int    curr_io_lost_bufs;
    unsigned int    mod_buf;
    RT_STAMP_t        rt;
    char            rt_str[12];

    MUTEX_LOCK(buf_ctrl->mutex);
    all_bufs = buf_ctrl->all_bufs;
    io_bufs = buf_ctrl->io_bufs;
    lost_bufs = buf_ctrl->lost_bufs;
    io_lost_bufs = buf_ctrl->io_lost_bufs;
    curr_bufs = buf_ctrl->curr_bufs;
    curr_io_bufs = buf_ctrl->curr_io_bufs;
    curr_lost_bufs = buf_ctrl->curr_lost_bufs;
    curr_io_lost_bufs = buf_ctrl->curr_io_lost_bufs;
    mod_buf = buf_ctrl->ind_buf % buf_ctrl->ipio_ctrl->num_buf;
    rt = buf_ctrl->buf_stamp[mod_buf];
    MUTEX_UNLOCK(buf_ctrl->mutex);

    onlytime(rt, rt_str);

    if (flog) fprintf(flog, "kadrs (stamp.usecs): all(lost)/io(lost) curr(lost)/io(lost)\n" 
        "    %s.%d: %.3u(%.3u)/%.3u(%.3u)  %.3u(%.3u)/%.3u(%.3u)\n",
        rt_str, RT_USEC(rt),
        all_bufs + curr_bufs,
        lost_bufs + curr_lost_bufs + io_lost_bufs + curr_io_lost_bufs,
        io_bufs + curr_io_bufs,
        io_lost_bufs + curr_io_lost_bufs,
        curr_bufs,
        curr_lost_bufs + curr_io_lost_bufs,
        curr_io_bufs,
        curr_io_lost_bufs);
}

void
serv_cicl(void *params)
{
    int        ret;
    BUF_CTRL_t    *buf_ctrl = (BUF_CTRL_t *)params;

    while (1) {
        WAIT_EVENT(buf_ctrl->event, buf_ctrl->event_delay, buf_ctrl->mutex, ret);
        if (ret) {
            break;
        }
        ret = buf_io(buf_ctrl);
    }
}
 
/*
 * Инициализация структуры для управления процессом
 * буферизации и асинхронной передачи покадровых пакетов:
 * - выделение заданного числа буферов заданной длины,
 * - инициализация сетевого взаимодействия и сокета,
 * - создание ветви задачи для ведения асинхронной передачи.
 */
BUF_CTRL_t
*init_buf_ctrl_ipio(
    char                *ip,
    int                 nport,
    int                 sock_type,
    int                 server_mode,
    int                 num_clients,
    int                 to0from1,
    int                 nbuf,
    long                buflen,
    int                 event_delay,
    FILE                *flog)
{
    IPIO_CTRL_t         *ipio_ctrl;
    BUF_CTRL_t          *buf_ctrl, *pbuf_ctrl;
    unsigned int    i;
    int        ii, ret;
    int        k;

    if (sock_type != SOCK_STREAM && sock_type != SOCK_DGRAM) {
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio error: sock_type (%d)"
            " should be SOCK_STREAM or SOCK_DGRAM\n",
            sock_type);
        return (NULL);
    }

    if (nbuf < 1) {
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio error: nbuf (%d) < 1\n",
            nbuf);
        return (NULL);
    }

    if (num_clients < 1) {
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio error: num_clients (%d) < 1\n",
            num_clients);
        return (NULL);
    }

    if (num_clients > 4) {
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio error: num_clients (%d) > 4\n",
            num_clients);
        return (NULL);
    }

    if (!server_mode && num_clients != 1) {
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio error: for client mode"
            " num_clients (%d) should be equal to 1\n",
            num_clients);
        return (NULL);
    }

    if (server_mode && num_clients > 1 && to0from1) {
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio error: for server mode"
            " num_clients (%d) > 1 is allowed for to0from1 (%d) = 0 only\n",
            num_clients, to0from1);
        return (NULL);
    }

#ifndef _MultiCore
    if (!server_mode && !ip) {
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio error: for client mode"
            " ip (%p) should be specified\n",
            ip);
        return (NULL);
    }
#endif

    if ((ipio_ctrl = (IPIO_CTRL_t *) calloc(1, sizeof (IPIO_CTRL_t))) ==
            NULL) {
        if (flog) fprintf(flog, "init_buf_ctrl_ipio ipio_ctrl: malloc error %s\n",
            strerror(errno));
        return (NULL);
    }

    if ((pbuf_ctrl = (BUF_CTRL_t *) calloc(num_clients, sizeof (BUF_CTRL_t))) ==
//    if ((pbuf_ctrl = (BUF_CTRL_t *) calloc(1, sizeof (BUF_CTRL_t))) ==
            NULL) {
        if (flog) fprintf(flog, "init_buf_ctrl_ipio buf_ctrl: malloc error %s\n",
            strerror(errno));
        return (NULL);
    }

    ipio_ctrl->num_clients = num_clients;
    ipio_ctrl->to0from1 = to0from1;
    ipio_ctrl->debug = 1;
    ipio_ctrl->flog = flog;
    ipio_ctrl->num_buf = nbuf;
    ipio_ctrl->max_buf_len = buflen;
    ipio_ctrl->server_mode = server_mode;
    ipio_ctrl->sock_type = sock_type;
    ipio_ctrl->ip[0] = 0;
    if (!server_mode && ip) {
        strncpy(ipio_ctrl->ip, ip, sizeof (ipio_ctrl->ip));
        if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio: ip '%s'\n", ipio_ctrl->ip);
    }
    if (flog) fprintf(flog, "\ninit_buf_ctrl_ipio: ip '%s'\n", ipio_ctrl->ip);
    ipio_ctrl->ip_port = nport;
    if (flog) fprintf(flog, "init_buf_ctrl_ipio: ip_port %d\n",
        ipio_ctrl->ip_port);

#ifndef _MultiCore
    ret = init_ip_socket(
        ipio_ctrl->ip, ipio_ctrl->ip_port, ipio_ctrl->sock_type,
        ipio_ctrl->server_mode, ipio_ctrl->num_clients,
        ipio_ctrl->max_buf_len, &ipio_ctrl->s, flog);
#endif
/*
    for (k = 0; k < num_clients; k++) {
    if ((buf_ctrl = (BUF_CTRL_t *) calloc(1, sizeof (BUF_CTRL_t))) ==
            NULL) {
        if (flog) fprintf(flog, "init_buf_ctrl_ipio buf_ctrl: malloc error %s\n",
            strerror(errno));
        break;
    }
    pbuf_ctrl[k] = buf_ctrl;
*/
  for (k = 0; k < num_clients; k++) {
//while (1) {
//    buf_ctrl = pbuf_ctrl;
    buf_ctrl = pbuf_ctrl + k;

    buf_ctrl->ipio_ctrl = ipio_ctrl;
    buf_ctrl->ns = INVALID_SOCKET;
    buf_ctrl->event_delay = TIME_FACTOR *
        ((event_delay)? event_delay: WAIT_NEXT_BUF_SECS);

    if ((buf_ctrl->buf_len = (int *) calloc(nbuf, sizeof (int))) ==
            NULL) {
        if (flog) fprintf(flog, "init_buf_ctrl_ipio buf_len: malloc error %s\n",
            strerror(errno));
        free(buf_ctrl);
        break;
    }

    if ((buf_ctrl->buf_stamp = (RT_STAMP_t *) malloc(nbuf * sizeof (RT_STAMP_t))) ==
            NULL) {
        if (flog) fprintf(flog, "init_buf_ctrl_ipio buf[]: malloc error %s\n",
            strerror(errno));
        free(buf_ctrl->buf_len);
        free(buf_ctrl);
        break;
    }

    if ((buf_ctrl->buf = (char **) malloc(nbuf * sizeof (char *))) ==
            NULL) {
        if (flog) fprintf(flog, "init_buf_ctrl_ipio buf[]: malloc error %s\n",
            strerror(errno));
        free(buf_ctrl->buf);
        free(buf_ctrl->buf_len);
        free(buf_ctrl);
        break;
    }
    for (i = 0; i < buf_ctrl->ipio_ctrl->num_buf; i++) {
        if ((buf_ctrl->buf[i] = (char *)malloc(
            buflen * sizeof (char))) == NULL) {
            if (flog) fprintf(flog, "не выделен массив buf_ctrl->buf[%d]\n", i);
            break;
        }
    }
    if (i < buf_ctrl->ipio_ctrl->num_buf) {
        for (ii = 0; ii < (int)i; ii++) free(buf_ctrl->buf[ii]);
        if (flog) fprintf(flog, "не выделено %d массивов buf_ctrl->buf\n", buf_ctrl->ipio_ctrl->num_buf - i);
        free(buf_ctrl->buf);
        free(buf_ctrl->buf_len);
        free(buf_ctrl);
        break;
    }
    buf_ctrl->ind_buf = 0;
                /* 0 - нет данных для выдачи */
    buf_ctrl->ind_buf_io = 0;

    MUTEX_INIT(buf_ctrl->mutex, USYNC_THREAD, NULL);

    EVENT_INIT(buf_ctrl->event);

    init_state_stat(&buf_ctrl->iprt_stst);

    if (!buf_ctrl->ipio_ctrl->server_mode && buf_ctrl->ipio_ctrl->s != INVALID_SOCKET) {
        buf_ctrl->ns = buf_ctrl->ipio_ctrl->s;
        ready_state_stat(&buf_ctrl->iprt_stst);
    }

#ifdef WIN32
    buf_ctrl->tid_cicl = (thread_t)_beginthread(
        (start_address)(&serv_cicl), 0, buf_ctrl);
#else

#ifndef _MultiCore
    if ((ret = pthread_attr_init(&buf_ctrl->attr)) !=0) {
        if (flog) fprintf(flog, "pthread_attr_init error: %d\n", ret);
        return (NULL);
    }
#ifndef _CYGWIN
    if ((ret = pthread_attr_setschedpolicy(&buf_ctrl->attr,
            SCHED_RR)) != 0) {
        if (flog) fprintf(flog, "pthread_attr_setschedpolicy error: %d\n", ret);
        return (NULL);
    }
#endif
    if ((ret = pthread_create(&buf_ctrl->tid_cicl, &buf_ctrl->attr,
            (start_address)serv_cicl, buf_ctrl)) != 0) {
        if (flog) fprintf(flog, "pthread_create error: %d\n"
            "may be superuser privileges didn't set\n", ret);
        return (NULL);
    }
#endif

#endif
//        return (pbuf_ctrl);
}
        return (pbuf_ctrl);
/*
    if (k == num_clients) {
        return (pbuf_ctrl);
    }

    if (k == 0) {
        if (ipio_ctrl->s != INVALID_SOCKET) {
#ifdef    WIN32
            closesocket(ipio_ctrl->s);
#else
            close(ipio_ctrl->s);
#endif
        }
        free(ipio_ctrl);
    } else {
        ipio_ctrl->num_clients = k;
        fini_buf_ctrl_ipio(pbuf_ctrl, flog);
    }
*/
    return (NULL);
}

/*
 * Возврат ресурсов структуры для управления процессом
 * буферизации и асинхронной передачи покадровых пакетов.
 */
void
//fini_buf_ctrl_ipio(BUF_CTRL_t **pbuf_ctrl, FILE *flog)
fini_buf_ctrl_ipio(BUF_CTRL_t *pbuf_ctrl, FILE *flog)
{
//    IPIO_CTRL_t    *ipio_ctrl = pbuf_ctrl[0]->ipio_ctrl;
    IPIO_CTRL_t    *ipio_ctrl = pbuf_ctrl->ipio_ctrl;
    BUF_CTRL_t    *buf_ctrl;
    unsigned int    i;
//    int    ii;

//for (ii = 0; ii < ipio_ctrl->num_clients; ii++) {

//    buf_ctrl = pbuf_ctrl[ii];
    buf_ctrl = pbuf_ctrl;
#ifdef    WIN32
    if (buf_ctrl->tid_cicl &&
            TerminateThread(buf_ctrl->tid_cicl, 1) == 0) {
        if (flog) fprintf(flog, "fini_buf_ctrl_ipio: error TerminateThread() == 0\n");
    }
    CloseHandle(buf_ctrl->mutex);
    CloseHandle(buf_ctrl->event);
    if (buf_ctrl->ns != INVALID_SOCKET)
        closesocket(buf_ctrl->ns);
    if (buf_ctrl->ipio_ctrl->server_mode && buf_ctrl->ipio_ctrl->s != INVALID_SOCKET)
        closesocket(buf_ctrl->ipio_ctrl->s);
#else
#ifndef _MultiCore
    if (buf_ctrl->tid_cicl)
        pthread_kill(buf_ctrl->tid_cicl, (int)NULL);
#endif
    if (buf_ctrl->ns != INVALID_SOCKET)
        close(buf_ctrl->ns);
    if (buf_ctrl->ipio_ctrl->server_mode && buf_ctrl->ipio_ctrl->s != INVALID_SOCKET)
        close(buf_ctrl->ipio_ctrl->s);
#endif
    for (i = 0; i < buf_ctrl->ipio_ctrl->num_buf; i++)
        free(buf_ctrl->buf[i]);
    free(buf_ctrl->buf);
    free(buf_ctrl->buf_len);
    free(buf_ctrl->buf_stamp);
    free(buf_ctrl);
//}
    free(ipio_ctrl);
}

#ifdef    IPBUF_EXAMPLE
/*
 * Примерная схема применения средств покадрового взаимодействия с буферизацией.
 * Имитирует выдачу и прием данных буфера обмена по протоколу ПКООИ - ПКС.
 *
 * Выдача имитирует работу ПКООИ-О3 и работает в режиме сервера с частотой
 * одна посылка в 4 секунды, запускается из командной строки в рабочем каталоге
 * RUN_RD (содержит файлы с данными) приказом:
 *    pks_srv
 *
 * Прием имитирует работу ПКС и работает в режиме клиента с частотой попыток приема
 * 1 раз в секунду, запускается из командной строки в рабочем каталоге RUN_WR (здесь
 * сохраняются файлы с принятыми данными) приказом:
 *    pks_srv <IP>, где <IP> - IP-адрес УВБ ПКООИ-О3, например, 127.0.0.1
 */

/*
 * Задает явное определение глобалов, иначе будут ссылки через extern
 */
#define _GLOB_DEF

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

/*
 * Номера портов для взаимодействия с серверами прототипа УВП БКОИ.
 * Ports < IPPORT_RESERVED are reserved for privileged processes(e.g. root).
 */
#define IPRT_PORT_BASE  (512 * 12 + 10)    /* базовый номер порта */
#define IPRT_PORT_O3    (IPRT_PORT_BASE + 37)   /* УO3 */

#define    NUM_BUF    2    /* число буферов */
#define    MAX_BUF    sizeof (buf_o3_cs_t)    /* максимальный размер буфера */

int
main(int argc, char *argv[])
{
    char    *ip = NULL;
    int    i, nport = IPRT_PORT_O3;
    int    ret, nokadr_count;
    buf_o3_cs_t    *buf;
    int    buf_len;
    int    server_mode = 1;
    int    to0from1 = 0;
    int    event_delay = 5;
    BUF_CTRL_t    *buf_ctrl;
    FILE   *flog = NULL;
    FILE   *fbuf = NULL;
    size_t szr;
    char fname[256];

    if (argc > 1) {
        ip = argv[1];
        server_mode = 0;
        to0from1 = 1;
    }

    ip = argv[1];

    if ((buf = (buf_o3_cs_t *) malloc(sizeof (buf_o3_cs_t))) == NULL) {
        perror("malloc buf_o3_cs");
        return -2;
    }

    /*
     * Инициализация асинхронного процесса сетевого обмена
     */
    if ((buf_ctrl =
        init_buf_ctrl_ipio(ip, nport, SOCK_STREAM, server_mode, 1 /* num_clients */,
            to0from1, NUM_BUF, MAX_BUF, event_delay, flog))
                == NULL) {
        puts("main: init_buf_ctrl_ipio error");
        exit(1);
    }

    for (i = 2; i < 1000; i++) {
        sprintf(fname, "./b_%.4d.bin", i);
        if ((fbuf = fopen(fname, (to0from1)? "wb": "rb")) == NULL)
            break;

        if (to0from1 == 0) {
            szr = fread(buf, sizeof (buf_o3_cs_t), 1, fbuf);
            if (szr != 1)
                break;
        }
        /*
         * Перенос очередного кадра в очередь готовности
         * и инициация его асинхронной передачи
         */
        nokadr_count = 0;
        do {
            buf_len = sizeof (buf_o3_cs_t);
            ret = buf_io_v(buf_ctrl, to0from1, (char *)buf, &buf_len, stdout);
            SET_EVENT(buf_ctrl->event);
            if (ret == 0) break;
            if (to0from1 == 0) {
                puts("to0from1 == 0: buf_io_v error");
                break;
            }
            nokadr_count++;
            if ((nokadr_count % 7) == 0)
                printf("TO: buf_io_v errors for R1 kadr %d (%d secs)\n",
                    i, nokadr_count);
            sleep(1 * TIME_FACTOR);
        } while (1);
        if (to0from1 == 1) {
            szr = fwrite(buf, sizeof (buf_o3_cs_t), 1, fbuf);
            if (szr != 1)
                break;
        } else {
            /* Задержка для имитации РВ */
            sleep(4 * TIME_FACTOR);
        }

        fclose(fbuf);
        /*
         * Печать статистики процесса выдачи
         */
        print_state_stat(&buf_ctrl->iprt_stst, "interconnection", stdout);
        print_buf_ctrl_stat(buf_ctrl, stdout);
        
        puts(fname);
    }
    /*
     * Возврат ресурсов и завершение работы
     */
    fini_buf_ctrl_ipio(buf_ctrl, stdout);
    return (0);
}
#endif

#endif





