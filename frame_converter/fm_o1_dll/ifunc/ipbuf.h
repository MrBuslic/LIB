/*
 * файл ipbuf.h - описания средств управления процессом
 * буферизации и асинхронной передачи покадровых пакетов
 * на основе клиент-серверной модели взаимодействия
 * между комплексом-потребителем и комплексом-источником
 * покадровых данных.
 */

#ifndef _IPBUF_H_
#define _IPBUF_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _MultiCore

#include "../ifunc/ipio.h"

#else

typedef unsigned int    SOCKET;

/*
 * Internet address (old style... should be updated)
 */
struct in_addr {
        union {
                struct { u_char s_b1,s_b2,s_b3,s_b4; } S_un_b;
                struct { u_short s_w1,s_w2; } S_un_w;
                u_long S_addr;
        } S_un;
#define s_addr  S_un.S_addr
                                /* can be used for most tcp & ip code */
#define s_host  S_un.S_un_b.s_b2
                                /* host on imp */
#define s_net   S_un.S_un_b.s_b1
                                /* network */
#define s_imp   S_un.S_un_w.s_w2
                                /* imp */
#define s_impno S_un.S_un_b.s_b4
                                /* imp # */
#define s_lh    S_un.S_un_b.s_b3
                                /* logical host */
};

/*
 * This is used instead of -1, since the
 * SOCKET type is unsigned.
 */
#define INVALID_SOCKET  (SOCKET)(~0)
#define SOCKET_ERROR            (-1)

#define SOCK_STREAM     1               /* stream socket */
#define SOCK_DGRAM      2               /* datagram socket */

#endif

/*typedef    struct _buf_ctrl BUF_CTRL_t;*/
struct _buf_ctrl;

/*
 * Структура для управления установкой соединения
 * между взаимодействующими комплексами по сокету
 */
typedef struct _ipio_ctrl {
    char                ip[24];
    int                 ip_port;
    int                 sock_type;
    int                 server_mode;
    int                 num_clients;    /* максимальное число клиентов у сервера */
    int                 to0from1;       /* основное направление передачи по сокету */
    int                 max_buf_len;    /* максимальный размер записи в буфере */
    SOCKET              s;
    state_stat_t        iprt_stst_ipio;
    FILE                *flog;
    int                 debug;
    unsigned int        num_buf;        /* число буферов (>1) */
/*    struct _buf_ctrl    *buf_ctrl;*/
} IPIO_CTRL_t;

/*
 * Структура для управления процессом буферизации
 * и асинхронной передачи покадровых пакетов
 */
typedef struct _buf_ctrl {
    char                **buf;
    int                 *buf_len;       /* размер записи в буфере */
    RT_STAMP_t          *buf_stamp;
//    unsigned int    ind_ctrl;    /* индекс структуры */
    unsigned int        ind_buf;        /* для определения индекса буфера
                       0 - нет данных для выдачи */
    unsigned int        ind_buf_io;     /* для определения индекса буфера io */
    unsigned int        cur_buf_io;     /* буфер io в обмене */
    unsigned int        ind_buf_get;    /* для определения индекса буфера mod */

    /*
     * интегральная статистика потока готовности буферов
     * данных для приема/передачи по предыдущим сеансам
     */
    unsigned int        all_bufs;       /* количество готовых буферов */
    unsigned int        io_bufs;        /* количество io */
    unsigned int        lost_bufs;      /* количество потерь буфера */
    unsigned int        io_lost_bufs;   /* количество потерь при обмене */

    /*
     * статистика потока готовности буферов данных
     * для приема/передачи в текущем сеансе
     */
    unsigned int        curr_bufs;
    unsigned int        curr_io_bufs;
    unsigned int        curr_lost_bufs;
    unsigned int        curr_io_lost_bufs;

    thread_t            tid_cicl;
#ifdef POSIX_THREADS
    pthread_attr_t      attr;
#endif
    mutex_t             mutex;          /* семафор критического блока */
    event_t             event;          /* семафор готовности пакета */
    int                 event_delay;    /* задержка процесса покадровой выдачи
                       на семафоре готовности пакета */ 

    SOCKET              ns;
    struct in_addr      sin_addr;

    state_stat_t        iprt_stst;
    IPIO_CTRL_t         *ipio_ctrl;    /* обратная ссылка на общую структуру */
} BUF_CTRL_t;

#define WAIT_NEXT_BUF_SECS    5    /* задержка по-умолчанию (в секундах)
           процесса покадровой выдачи на семафоре готовности пакета */ 

#define ORD_BYTE        256
#define ORD_2BYTES      (ORD_BYTE * ORD_BYTE)
#define ORD_3BYTES      (ORD_BYTE * ORD_BYTE * ORD_BYTE)

#define USHORT_INTO(bmdest, i, ussource)\
        (bmdest)[2 * i] = ussource / ORD_BYTE;\
        (bmdest)[2 * i + 1] = ussource % ORD_BYTE
#define USHORT_OUT(bmsource, i)\
        (bmsource)[2 * i] * ORD_BYTE + (bmsource)[2 * i + 1]

#define UINT32_INTO(bmdest, i, uisource)\
        (bmdest)[4 * i] = uisource / ORD_3BYTES;\
        (bmdest)[4 * i + 1] = (uisource % ORD_3BYTES) / ORD_2BYTES;\
        (bmdest)[4 * i + 2] = (uisource % ORD_2BYTES) / ORD_BYTE;\
        (bmdest)[4 * i + 3] = uisource % ORD_BYTE
#define UINT32_OUT(bmsource, i)\
        (bmsource)[4 * i] * ORD_3BYTES + (bmsource)[4 * i + 1] * ORD_2BYTES +\
        (bmsource)[4 * i + 2] * ORD_BYTE + (bmsource)[4 * i + 3]

/*
 * Процедура обмена через сокет данными буфера,
 * при выдаче производится эмуляция обмена с формированием
 * буфера для последующей асинхронной выдачи по запросу
 */
int buf_io(BUF_CTRL_t *buf_ctrl);

/*
 * Процедура формирования или разбора буфера данных кадра
 * ( формирование - для последующей асинхронной выдачи по запросу)
 */
int buf_io_v(
    BUF_CTRL_t          *buf_ctrl,
    char                *bufkadr,
    int                 *buflen,
    FILE                *flog);

/*
 * Процедура выборки буфера для подготовки/извлечения данных
 */
int get_buf_io_v(
    BUF_CTRL_t          *buf_ctrl,
    char                **bufkadr,
    int                 *buflen,
    FILE                *flog);

/*
 * Процедура "адапатации" буфера для последующей
 * асинхронной выдачи (подготовленного) или использования
 */
int adopt_buf_io_v(
    BUF_CTRL_t          *buf_ctrl,
    int                 buflen,
    FILE                *flog);

/*
 * печать статистики потерь пакетов данных обмена
 */
void print_buf_ctrl_stat(BUF_CTRL_t *buf_ctrl, FILE *flog);

void serv_cicl(void *params);
 
/*
 * Инициализация структуры для управления процессом
 * буферизации и асинхронной передачи покадровых пакетов:
 * - выделение заданного числа буферов заданной длины,
 * - иницилизация сетевого взаимодействия и сокета,
 * - создание ветви задачи для ведения асинхронной передачи.
 */
BUF_CTRL_t *init_buf_ctrl_ipio(
    char                *ip,
    int                 nport,
    int                 sock_type,
    int                 server_mode,
    int                 num_clients,
    int                 to0from1,
    int                 nbuf,
    long                buflen,
    int                 event_delay,
    FILE                *flog);

/*
 * Возврат ресурсов структуры для управления процессом
 * буферизации и асинхронной передачи покадровых пакетов.
 */
void fini_buf_ctrl_ipio(BUF_CTRL_t *pbuf_ctrl, FILE *flog);

#ifdef __cplusplus
}
#endif

#endif /* _IPBUF_H_ */
