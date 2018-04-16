/*
 * СПО-БО, Средства форматной печати в буфер в ОЗУ
 * $Revision: 1.5 $
 *
 */

#ifdef _MSC_VER
#pragma warning( disable : 4103 ) /* used #pragma pack to change alignment */
#endif

#ifndef _MultiCore
#pragma pack(1)
#endif

#include <stdlib.h>
#include <string.h>

#include "../ifunc/mem_prnt.h"

#if !defined _MultiCore || defined WIN32
#define mc_fopen fopen
#define mc_fseek fseek
#define mc_fread fread
#define mc_fwrite fwrite
#define mc_fclose fclose
#else
#ifdef DBG_SPO_BO
FILE *mc_fopen(const char *fname, const char *mode);
int mc_fseek(FILE *stream, long offset, int origin);
size_t mc_fread(void *buf, size_t len_el, size_t num_el, FILE *f);
size_t mc_fwrite(void *buf, size_t num_el, size_t len_el, FILE *f);
int mc_fclose(FILE *f);
#endif
#endif

#ifdef MEM_PRNT_STMP

#ifdef _BOS
#include "bos.h"
#else
typedef struct  /* время в секундах и микросекундах */
{
   unsigned int time_sec;  /* секунды */
   unsigned int time_msec; /* микросекунды (0 - 999999 ) */
} sysTime_t;
extern void timeRead(sysTime_t *tb);
#endif

sysTime_t stamp;

#endif

#define OUTPUT_MEM_DEL  512

char                    *output_mem; // [OUTPUT_MEM_LEN];
int                     output_mem_len = 0;
int                     output_mem_ind = 0;
unsigned int            output_mem_off = 0;
int                     print_stamp_flag = 0;

void
mem_prnt_init(char *mem, int len)
{
    output_mem = mem;
    output_mem_len = len;
    output_mem_ind = 0;
#ifdef MEM_PRNT_STMP
    print_stamp_flag = 1;
#endif
}

#if defined _MultiCore && !defined DBG_SPO_BO

#define mem_prnt_save() (1)
#define UART_BUF_LEN  1024
extern unsigned USE_UART;
extern unsigned CNT_MSGS_UART;
extern unsigned LEN_MSGS_UART;
extern unsigned ERR_MSGS_UART;

int
mem_send_uart(int outl)
{
    int rval = -1;

    if (!USE_UART)
        return rval;
    rval = uartSend(output_mem + output_mem_ind, (outl > UART_BUF_LEN)? UART_BUF_LEN: outl);
    CNT_MSGS_UART++;
    ERR_MSGS_UART += (rval != 0);
    LEN_MSGS_UART += outl;

    return rval;
}

#else

#ifndef _FM_PKOOI
#define mem_send_uart(len) (1)
#else

extern int *send2console(char *str);

int
mem_send_uart(int outl)
{
    int rval = -1;

    rval = send2console(output_mem + output_mem_ind);

    return rval;
}
#endif
#ifdef _MultiCore
extern unsigned int mc_wr_into_air;
#endif

int
mem_prnt_save(void)
{
    int mem_ind = output_mem_ind, rval = -1;
    FILE *fout;
    char *err_msg;

#ifdef _MultiCore
    /* Включен ли файловый вывод */
    if (mc_wr_into_air)
        return rval;
#endif

    /* Предупреждение возможной рекурсии */
    output_mem_ind = output_mem_len + 1;

    fout = mc_fopen(".\\Output.txt", (output_mem_off)? "a+b": "wb");

    if (fout) {
        if (output_mem) {
            mc_fseek(fout, output_mem_off, SEEK_SET);
            mc_fwrite(output_mem, 1, mem_ind, fout);
            output_mem_off += mem_ind;
            output_mem_ind = 0;
            rval = 0;
        } else {
            err_msg = "Warning: output_mem is NULL\n";
            mc_fwrite(err_msg, 1, strlen(err_msg), fout);
        }
        mc_fclose(fout);
    }
    return rval;
}
#endif

#ifdef MEM_PRNT_STMP
#define PRNT_STMP \
        timeRead(&stamp);\
        outl = ext_snprintf(output_mem + output_mem_ind,\
            output_mem_len - output_mem_ind, "%.3ds%.6du:\t",\
            stamp.time_sec, stamp.time_msec);\
        if (outl > 0) output_mem_ind += outl
#else
#define PRNT_STMP
#endif

#define PRNT2MEM_BODY \
    va_list    args;\
    int        outl;\
\
	if (output_mem_ind > output_mem_len) return 0;\
	if (output_mem_ind + OUTPUT_MEM_DEL > output_mem_len)\
        if (mem_prnt_save()) return 0;\
    if (print_stamp_flag) {print_stamp_flag = 0; PRNT_STMP;}\
\
    va_start(args, frmt);\
    outl = strlen(frmt);\
    if (frmt[outl - 1] == '\n') print_stamp_flag = 1;\
    outl = ext_vsnprintf(output_mem + output_mem_ind,\
        output_mem_len - output_mem_ind, frmt, args);\
    if (outl > 0) {\
    	mem_send_uart(outl);\
    	output_mem_ind += outl;\
    }\
    va_end (args);\
\
    return (outl)

int
mem_fprintf(
	const FILE *airf,
    const char *frmt,
    ...)
{
    PRNT2MEM_BODY;
}

#ifdef WIN32

int
mem_printf(
    const char *frmt,
    ...)
{
    PRNT2MEM_BODY;
}
#endif
