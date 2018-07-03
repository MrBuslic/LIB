/*
 * файл ipio.h - описания средств обеспечения межпроцессного
 * взаимодействия комплексов КСАФ на базе библиотеки сокетов
 */

#ifndef _IPIO_H_
#define _IPIO_H_

#ifndef WIN32

#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#else

#include <winsock.h>
#include <io.h>

#endif

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef LINUX
#define SOCKET          int
#define INVALID_SOCKET  (-1)
#define SOCKET_ERROR    (-1)
#ifndef BOOL
#define BOOL            unsigned int
#endif
#define TRUE            (1)
#define FALSE           (0)
#endif

#define MAX_LEN_SOCK_IO     0x200    /* предельный объем одной посылки через сокет */
#define MAX_ZERO_SOCK_IO    0x1000    /* допустимое число обращений к сокету
                                         без продвижения по массиву обмена */

int init_ip_socket(
    char                *iprt,
    int                 iprt_port,
    int                 sock_type,
    int                 server_mode,
    int                 num_clients,
    int                 io_buf_len,
    SOCKET              *iprt_socket,
    FILE                *flog);

int accept_ip_socket(
    SOCKET              init_socket,
    int                 io_buf_len,
    SOCKET              *iprt_socket,
    struct in_addr      *sin_addr,
    FILE                *flog);

int sock_io(
    SOCKET              socket,
    int                 sock_type,
    int                 to0from1,
    char                *array,
    int                 len,
    FILE                *flog);

#ifdef __cplusplus
}
#endif

#endif /* _IPIO_H_ */
