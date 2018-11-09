/*
 * СПО-БО, Заголовочный файл base_types.h - описания типов
 * данных базового (машинного) уровня представления
 * $Revision: 1.4 $
 *
 */

#ifndef _BASE_TYPES_H_
#define	_BASE_TYPES_H_

#ifdef	__cplusplus
extern "C" {
#endif

#ifdef _MSC_VER

#include <stdint.h>
//typedef char                int8_t;
//typedef unsigned char       uint8_t;
//
//typedef short               int16_t;
//typedef unsigned short      uint16_t;
//
//typedef __int32             int32_t;
//typedef unsigned __int32    uint32_t;
//
//typedef __int64             int64_t;
//typedef unsigned __int64    uint64_t;

#else

#include <sys/types.h>

#ifndef _MultiCore
#include <stdint.h>
#else
#ifdef LINUX
#include <stdint.h>
#else
#ifdef OPO_v3_31
typedef signed char         int8_t;
typedef unsigned char       uint8_t;
typedef short               int16_t;
typedef unsigned short      uint16_t;
typedef signed long         int32_t;
typedef unsigned long       uint32_t;
typedef long long           int64_t;
typedef unsigned long long  uint64_t;
#else
#include "general.h"
#endif
#endif
#endif

#endif


#ifdef	__cplusplus
}
#endif

#endif	/* _BASE_TYPES_H_ */
