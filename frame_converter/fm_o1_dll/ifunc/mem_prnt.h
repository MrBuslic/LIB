/*
 * СПО-БО, Заголовочный файл mem_prnt.h
 * $Revision: 1.5 $
 *
 */

#ifndef _MEM_PRNT_H
#define _MEM_PRNT_H

#include <stdio.h>
#include <stdarg.h>

#define OUTPUT_MEM_LEN  0x400000

void mem_prnt_init(char *mem, int len);

#if !defined _MultiCore || defined DBG_SPO_BO
int mem_prnt_save(void);
#endif

int mem_fprintf(
	const FILE  *airf,
    const char  *frmt,
    ...);

#ifdef WIN32

int mem_printf(
    const char  *frmt,
    ...);
#define printf mem_printf

#else

#define printf(args...) mem_fprintf(0, ##args)

#endif

int
vsnprintf(char *string, size_t length, const char * format, va_list args);
int
snprintf(char *string, size_t length, const char * format, ...);

#ifdef WIN32
#ifndef PRNT2MEM
#define ext_snprintf _snprintf
#define ext_vsnprintf _vsnprintf
#else
#define ext_snprintf snprintf
#define ext_vsnprintf vsnprintf
#endif
#else
#define ext_snprintf snprintf
#define ext_vsnprintf vsnprintf
#endif

#ifdef FPRNT2MEM
#define fprintf mem_fprintf
#endif

#endif /* _MEM_PRNT_H */
