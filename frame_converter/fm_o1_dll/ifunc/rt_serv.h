/*
 * СПО-БО, Заголовочный файл rt_serv.h - описания средств
 * обеспечения контроля вычислительного процесса в реальном времени
 * $Revision: 1.1 $
 *
 */

#ifndef _RT_SERV_H_
#define _RT_SERV_H_

#ifdef _MultiCore
#include "bos.h"
#else
#include <time.h>
#endif

#ifdef LINUX
#include <sys/time.h>
#endif
#include <sys/timeb.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "base_types.h"

/*
 * Системное время начала кадра (ВНК) в секундах от
 * ДНОВ - даты начала отсчета времени, соответствует
 * 0 часов 0 минут 0 секунд 1 января 2000 года
 * Московского зимнего времени
 */
typedef union rt_stamp_t {
    uint64_t            t64;        /* Число секунд ВНК от ДНОВ */
    uint32_t            UsecSec[2]; /* Число микросекунд в неполной секунде ВНК */
} RT_STAMP_t;

#define RT_SECS(rt_stamp) ((rt_stamp).UsecSec[1])
#define RT_USEC(rt_stamp) ((rt_stamp).UsecSec[0])

#define RT2MLS(dt)      (RT_SECS(dt) * 1000 + RT_USEC(dt) / 1000)
typedef struct _TNK_t {
    uint32_t            TNKsec;  /* Число секунд ВНК от ДНОВ */
    uint32_t            TNKusec; /* Число микросекунд в неполной секунде ВНК */
} TNK_t;

#define FTIME_DNOV_DAYS_SHIFT   (-365 * 30 - 7)
#define KOLSEKSUTK      86400
#define KOLSEKHOURK     3600
#define KOLSEKMINK      60
#define GMT_CEB_SHIFT   (3 * KOLSEKHOURK)
#define FTIME_DNOV_SECS_SHIFT   FTIME_DNOV_DAYS_SHIFT * KOLSEKSUTK \
                + GMT_CEB_SHIFT

#ifdef WIN32

#define TIME_FACTOR     1000
#define rt_sleep(dT)    SleepEx(dT, 0)

#else

#ifdef _MultiCore
#define TIME_FACTOR     10000000
#else
#define TIME_FACTOR     1
#endif

#define rt_sleep(dT)    sleep(dT)

#endif

extern int edsut[];
#define SUTKI_OT_DNOB(y, m, d)  (1 + (y) * 365 + edsut[(m) - 1] + ((d) - 1) + (y) / 4)

#define OT_DNOB(s, h, m, c)     ((s) * KOLSEKSUTK + (h) * KOLSEKHOURK + \
                (m) * KOLSEKMINK + (c))

/*
 * RT_STAMP_t rt_stamp(void) is machine independent function,
 * return time in seconds since midnight (00:00:00), 01.01.2000
 */
RT_STAMP_t rt_stamp(void);
RT_STAMP_t rt_stamp_plus(RT_STAMP_t t0, RT_STAMP_t t1);
RT_STAMP_t rt_stamp_minus(RT_STAMP_t t0, RT_STAMP_t t1);

void getname_monthdir(RT_STAMP_t tN, int8_t *dirname_buf, int32_t len_buf);
void getname_daydir(RT_STAMP_t tN, int8_t *dirname_buf, int32_t len_buf);
void getname_hmsfile(RT_STAMP_t tN, int8_t *dirname_buf, int32_t len_buf);

/*   Перевод времени для печати и вывода на экран  */
void ttime(RT_STAMP_t t , int8_t *c );    /* с датой      */
int8_t *onlytime(RT_STAMP_t T ,int8_t *c);  /* только время */

void rt_init(void);
uint64_t rt_get_usec_timer(void);

void strip_time(
    RT_STAMP_t T,
    int32_t *year, int32_t *month, int32_t *day,
    int32_t *hour, int32_t *min, int32_t *sec);


#ifdef __cplusplus
}
#endif

#endif /* _RT_SERV_H_ */
