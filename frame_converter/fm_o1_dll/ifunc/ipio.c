#ifdef _BUF_CTRL

#include <sys/types.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#ifdef WIN32
#ifndef i386
#define i386
#endif
//#include <conio.h>
#endif

#include "../ifunc/ipio.h"
#include "../ifunc/rt_serv.h"

#define PRINT_SOCK_IO   0

/* Время контроля приема (в секундах с учетом масштабирования) */
#define SO_RCVTIMEO_VAL (7 * TIME_FACTOR)


#ifdef WIN32

//#define close closesocket

static int          done_WSAStartup = 0;

#define DEF_ERR_MSG \
    char                *sock_err_msg;\
    static char         err_msg[256]

#define get_err_msg()   sprintf(err_msg, "%d", WSAGetLastError());\
            sock_err_msg = err_msg
#else

#define DEF_ERR_MSG \
    char                *sock_err_msg

#define get_err_msg()   sock_err_msg = strerror(errno)

#endif

int opt_ip_socket(
    SOCKET              ip_socket,
    int                 sock_type,
    int                 server_mode,
    int                 io_buf_len,
    FILE                *flog);

int
init_ip_socket(
    char                *iprt,
    int                 iprt_port,
    int                 sock_type,
    int                 server_mode,
    int                 num_clients,
    int                 io_buf_len,
    SOCKET              *iprt_socket,
    FILE                *flog)
{
    struct hostent      *hp;
    int                 ip_socket;
    struct sockaddr_in  serv_addr;
    int                 ret;
    union {
        BOOL                bOpt;
        unsigned long       lOpt;
    }                   Opt;
#ifdef    WIN32
    int                 sock_err;
    WORD                wVersionRequested;
    WSADATA             wsaData;
#endif
    DEF_ERR_MSG;

    if (flog) fprintf(flog, "\ninit_ip_socket: IP '%s', PORT %d, MODE %d, BLEN %d\n",
        iprt, iprt_port, server_mode, io_buf_len);

    *iprt_socket = INVALID_SOCKET;

#ifdef    WIN32
    while (done_WSAStartup == 0) {
        wVersionRequested = MAKEWORD(2, 2);
         sock_err = WSAStartup( wVersionRequested, &wsaData );
        if (sock_err != 0) {
/* Tell the user that we could not find a usable */
/* WinSock DLL.                                  */
            sock_err_msg = "wVersionRequested";

/* Confirm that the WinSock DLL supports 2.2.*/
/* Note that if the DLL supports versions greater    */
/* than 2.2 in addition to 2.2, it will still return */
/* 2.2 in wVersion since that is the version we      */
/* requested.                                        */

        } else if ( LOBYTE( wsaData.wVersion ) != 2 ||
                HIBYTE( wsaData.wVersion ) != 2 ) {
/* Tell the user that we could not find a usable */
/* WinSock DLL.                                  */
            WSACleanup( );
            sock_err_msg = "wVersion";
        } else {
/* The WinSock DLL is acceptable. Proceed. */
            done_WSAStartup = 1;
            break;
        }
        if (flog) fprintf(flog, "init_ip_socket: WSAStartup() error - %s\n",
            sock_err_msg);
        return(-1);
    }
#endif

    if (!server_mode && (hp = gethostbyname(iprt)) == 0) {
        get_err_msg();
        if (flog) fprintf(flog, "init_ip_socket: gethostbyname() error - %s\n",
            sock_err_msg);
        return(-2);
    }

    if ((ip_socket = socket(AF_INET, sock_type, 0)) == INVALID_SOCKET) {
        get_err_msg();
        if (flog) fprintf(flog, "init_ip_socket: socket() error %s\n",
            sock_err_msg);
        return(-3);
    }
    if (flog) fprintf(flog, "SOCKET 0x%X created\n", ip_socket);

    Opt.bOpt=TRUE;
    if (setsockopt(ip_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&Opt.bOpt, sizeof(Opt.bOpt)) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "init_ip_socket: setsockopt(SO_REUSEADDR) error %s\n",
            sock_err_msg);
        close(ip_socket);
        return(-4);
    }

    if (sock_type == SOCK_DGRAM) {
        Opt.bOpt=TRUE;
        if (setsockopt(ip_socket, SOL_SOCKET, SO_BROADCAST,
            (char *)&Opt.bOpt, sizeof(Opt.bOpt)) == SOCKET_ERROR) {
            get_err_msg();
            if (flog) fprintf(flog, "init_ip_socket: setsockopt(SO_BROADCAST) error %s\n",
                sock_err_msg);
            close(ip_socket);
            return(-5);
        }
    }

    memset(&serv_addr, 0, sizeof (serv_addr));
    serv_addr.sin_port = htons((unsigned short)iprt_port);

    if (server_mode) {
        serv_addr.sin_addr.s_addr = INADDR_ANY; //INADDR_BROADCAST;
        serv_addr.sin_family = AF_INET;

        if (bind(ip_socket, (struct sockaddr *)&serv_addr, sizeof (serv_addr)) == -1) {
            get_err_msg();
            if (flog) fprintf(flog, "init_ip_socket: bind() error %s\n",
                sock_err_msg);
            close(ip_socket);
            return(-6);
        }
    if (sock_type == SOCK_STREAM) {
        if (listen(ip_socket, num_clients) != 0) {
//        if (listen(ip_socket, SOMAXCONN) != 0) {
            get_err_msg();
            if (flog) fprintf(flog, "init_ip_socket: listen() error %s\n",
                sock_err_msg);
            close(ip_socket);
            return (-7);
        }
    }

        *iprt_socket = ip_socket;
        return (0);
//    } else {
    } else if (sock_type != SOCK_DGRAM) {
        memcpy(&serv_addr.sin_addr, hp->h_addr, hp->h_length);
        serv_addr.sin_family = hp->h_addrtype;
        if (connect(ip_socket, (struct sockaddr *)&serv_addr, sizeof (serv_addr)) == -1) {
            get_err_msg();
            if (flog) fprintf(flog, "init_ip_socket: connect() error %s\n",
                sock_err_msg);
            close(ip_socket);
            return (0);
        }

    } else {
        memcpy(&serv_addr.sin_addr, hp->h_addr, hp->h_length);
        serv_addr.sin_family = hp->h_addrtype;
        if (bind(ip_socket, (struct sockaddr *)&serv_addr, sizeof (serv_addr)) == -1) {
            get_err_msg();
            if (flog) fprintf(flog, "init_ip_socket: bind() error %s\n",
                sock_err_msg);
            close(ip_socket);
            return(-8);
        }
    }

    if (flog) fprintf(flog, "created SOCKET options:\n");

#ifndef _CYGWIN
    if ((ret = opt_ip_socket(ip_socket, sock_type, server_mode,
            io_buf_len, flog)) != 0) {
        if (flog) fprintf(flog, "init_ip_socket: opt_ip_socket()"
            " %d error\n", ret);
        close(ip_socket);
        return(-9);
    }
#endif

    *iprt_socket = ip_socket;

    return (0);
}

int
accept_ip_socket(
    SOCKET              init_socket,
    int                 io_buf_len,
    SOCKET              *iprt_socket,
    struct in_addr      *sin_addr,
    FILE                *flog)
{
    SOCKET              acc_ip_socket = INVALID_SOCKET;
    struct sockaddr_in  accept_addr;
    int                 acc_addr_len;
    int                 ret;
    int                 sock_type = SOCK_STREAM;
    int                 server_mode = 1;
    DEF_ERR_MSG;

    *iprt_socket = INVALID_SOCKET;

    memset(&accept_addr, 0, sizeof (accept_addr));
    acc_addr_len = sizeof (accept_addr);
    acc_ip_socket = accept(init_socket, (struct sockaddr *)&accept_addr, &acc_addr_len);
    if (acc_ip_socket != INVALID_SOCKET) {
        if (acc_ip_socket == init_socket) {
            if (flog) fprintf(flog, "accept_ip_socket: acc_ip_socket == init_socket\n");
            close(acc_ip_socket);
            return (-1);
        }
        if (flog) fprintf(flog, "\naccept_ip_socket 0x%X for  0x%X: interconnect with '%s'\n",
            acc_ip_socket, init_socket, inet_ntoa(accept_addr.sin_addr));
        if (sin_addr != NULL) *sin_addr = accept_addr.sin_addr;
    } else {
        get_err_msg();
        if (flog) fprintf(flog, "accept_ip_socket: accept() error %s\n",
            sock_err_msg);
        return (-2);
    }

    if (flog) fprintf(flog, "accepted SOCKET options:\n");

    if ((ret = opt_ip_socket(acc_ip_socket, sock_type, server_mode,
            io_buf_len, flog)) != 0) {
        if (flog) fprintf(flog, "accept_ip_socket: opt_ip_socket()"
            " %d error\n", ret);
        close(acc_ip_socket);
        return(-3);
    }

    *iprt_socket = acc_ip_socket;
    return (0);
}

int
opt_ip_socket(
    SOCKET              ip_socket,
    int                 sock_type,
    int                 server_mode,
    int                 io_buf_len,
    FILE                *flog)
{
    /* For setsockopt(), getsockopt() */
    int                 optval;
#ifdef    LINUX
    struct timeval      opttime;
#endif
    int                 optlen;
    union {
        BOOL                bOpt;
        unsigned long       lOpt;
    }                   Opt;
    DEF_ERR_MSG;

#ifdef WIN32
    Opt.lOpt = 0;
    if (ioctlsocket(ip_socket, FIONBIO, &Opt.lOpt) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: ioctlsocket(FIONBIO) error %s\n",
            sock_err_msg);
        return(-1);
    }

if (sock_type == SOCK_STREAM) {
    Opt.bOpt=TRUE;
    if (setsockopt(ip_socket, IPPROTO_TCP, TCP_NODELAY, (char *)&Opt.bOpt, sizeof(Opt.bOpt)) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: setsockopt(TCP_NODELAY) error %s\n",
            sock_err_msg);
        return(-2);
    }
}
#endif

if (sock_type == SOCK_STREAM) {
    Opt.bOpt=TRUE;
    if (setsockopt(ip_socket, SOL_SOCKET, SO_KEEPALIVE, (char *)&Opt.bOpt, sizeof(Opt.bOpt)) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: setsockopt(SO_KEEPALIVE) error %s\n",
            sock_err_msg);
        return(-3);
    }
}

    if (io_buf_len) {
        optval = io_buf_len;
        optlen = sizeof (optval);
        if (setsockopt(ip_socket, SOL_SOCKET,
            (server_mode)? SO_SNDBUF: SO_RCVBUF,
                (char *)&optval, optlen) == SOCKET_ERROR) {
            get_err_msg();
            if (flog) fprintf(flog, "opt_ip_socket: setsockopt(SO_*BUF) error %s\n",
                sock_err_msg);
            return(-4);
        }
    }

#ifndef    WIN32
    optlen = sizeof (opttime);
    opttime.tv_sec = SO_RCVTIMEO_VAL;
    opttime.tv_usec = 0;
    if (setsockopt(ip_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&opttime, optlen) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: setsockopt() error %s\n",
            sock_err_msg);
        return(-5);
    }
#else
    optval = SO_RCVTIMEO_VAL;
    optlen = sizeof (optval);
    if (setsockopt(ip_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&optval, optlen) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: setsockopt() error %s\n",
            sock_err_msg);
        return(-5);
    }
#endif

#ifndef    WIN32
    optlen = sizeof (opttime);
    if (getsockopt(ip_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&opttime, &optlen) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt() error %s\n",
            sock_err_msg);
        return(-6);
    } else if (optlen != sizeof (opttime)) {
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt(SO_RCVTIMEO) optlen = %d\n",
            optlen);
        return(-7);
    }
    optval = opttime.tv_sec;
#else
    optlen = sizeof (optval);
    if (getsockopt(ip_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&optval, &optlen) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt() error %s\n",
            sock_err_msg);
        return(-6);
    } else if (optlen != sizeof (optval)) {
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt(SO_RCVTIMEO) optlen = %d\n",
            optlen);
        return(-7);
    }
#endif
    if (flog) fprintf(flog, "    SO_RCVTIMEO = %d\n", optval);

    optlen = sizeof (optval);
    if (getsockopt(ip_socket, SOL_SOCKET, SO_RCVBUF, (char *)&optval, &optlen) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt() error %s\n",
            sock_err_msg);
        return(-8);
    } else if (optlen != sizeof (optval)) {
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt(SO_RCVBUF) optlen = %d\n",
            optlen);
        return(-9);
    }
    if (flog) fprintf(flog, "    SO_RCVBUF = %d\n", optval);

    optlen = sizeof (optval);
    if (getsockopt(ip_socket, SOL_SOCKET, SO_SNDBUF, (char *)&optval, &optlen) == SOCKET_ERROR) {
        get_err_msg();
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt() error %s\n",
            sock_err_msg);
        return(-10);
    } else if (optlen != sizeof (optval)) {
        if (flog) fprintf(flog, "opt_ip_socket: getsockopt(SO_SNDBUF) optlen = %d\n",
            optlen);
        return(-11);
    }
    if (flog) fprintf(flog, "    SO_SNDBUF = %d\n", optval);

    return (0);
}

int
sock_io(
    SOCKET              socket,
    int                 sock_type,
    int                 to0from1,
    char                *array,
    int                 len,
    FILE                *flog)
{
    int                 curr_len = 0, diff_len = len, io_len;
    int                 curr_steps = 0;
    int                 zero_steps = 0;
    int                 full_steps = 0;
//    struct sockaddr     sock_addr = {INADDR_BROADCAST};
    struct sockaddr_in  sock_addr;
    int                 addr_len = sizeof (sock_addr);
    int                 ret;
    DEF_ERR_MSG;

    if (len == 0) {
        if (flog) fprintf(flog, "\nsock_io error: len == 0\n");
        return (-1);
    }

    while (diff_len > 0) {
        curr_steps++;
        io_len = (diff_len > MAX_LEN_SOCK_IO)? MAX_LEN_SOCK_IO: diff_len;
        if (to0from1)
            if (sock_type == SOCK_STREAM) {
                ret = recv(socket, array + curr_len, io_len, 0);
            } else {
                ret = recvfrom(socket, array + curr_len, io_len, 0,
                    (struct sockaddr *)&sock_addr, &addr_len);
            }
        else {
            if (sock_type == SOCK_STREAM) {
                ret = send(socket, array + curr_len, io_len,
#ifdef WIN32
                    0
#else
                    MSG_NOSIGNAL /* Не генерировать SIG_PIPE при разрыве соединения */
#endif
                    );
            } else {
                sock_addr.sin_addr.s_addr = INADDR_BROADCAST;
                sock_addr.sin_family = AF_INET;

                ret = sendto(socket, array + curr_len, io_len, 0,
                    (struct sockaddr *)&sock_addr, sizeof (sock_addr));
            }
        }
        if (ret < 0) {
            get_err_msg();
            if (flog) fprintf(flog, "\nsock_io: %s() ret(%d) < 0: error %s\n",
                (to0from1)? "recv": "send", ret, sock_err_msg);
            if (flog) fprintf(flog, "\nsock_io: len %d, diff %d, steps: %d, full %d, zero %d\n",
                len, diff_len, curr_steps, full_steps, zero_steps);
            return (-1);
        } else if (ret == 0) {
            if (++zero_steps > MAX_ZERO_SOCK_IO) {
            if (flog) fprintf(flog, "\nsock_io zero_steps > MAX_ZERO_SOCK_IO: len %d, diff %d, steps: %d, full %d, zero %d\n",
                len, diff_len, curr_steps, full_steps, zero_steps);
            return (-1);
            }
        } else if (ret == io_len) {
            full_steps++;
        }
        curr_len += ret;
        diff_len -= ret;
    }

    if (flog && PRINT_SOCK_IO)
        fprintf(flog, "\nsock_io %s(): len %d, diff %d, steps: %d, full %d, zero %d\n",
            (to0from1)? "recv": "send", len, diff_len,
            curr_steps, full_steps, zero_steps);

    return (0);
}
#endif
