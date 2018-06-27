
#include <stdio.h>

#ifdef _MultiCore
int snprintf(char *string, size_t length, const char * format, ...);
#else

#ifdef WIN32
#include <windows.h>
#include <winbase.h>
#define snprintf _snprintf
#endif

#endif

#include "../ifunc/rt_serv.h"

char
*NameMonths[] = {
    "jan",
    "feb",
    "mar",
    "apr",
    "may",
    "jun",
    "jul",
    "aug",
    "sep",
    "oct",
    "nov",
    "dec",
};

int
edsut[12] = {
    0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334
};

#ifdef _MultiCore
/* Номер текущих суток от ДНОВ */
unsigned int SutkiFromDNOV = 0;
#endif

/*
 * RT_STAMP_t rt_stamp(void) is machine independent function,
 * return time in seconds since midnight (00:00:00), 01.01.2000
 */
RT_STAMP_t
rt_stamp(void)
{
    RT_STAMP_t t;
#ifdef _MultiCore
    sysTime_t stamp;

    timeRead(&stamp);
    RT_SECS(t) = stamp.time_sec + SutkiFromDNOV * KOLSEKSUTK;
    RT_USEC(t) = stamp.time_msec;
#else
    struct timeb curt;

    ftime(&curt);
    RT_SECS(t) = curt.time + FTIME_DNOV_SECS_SHIFT;
    RT_USEC(t) = curt.millitm * 1000;
#endif

    return t;
}

RT_STAMP_t
rt_stamp_plus(RT_STAMP_t t0, RT_STAMP_t t1)
{
    RT_STAMP_t t;

    RT_SECS(t) = RT_SECS(t0) + RT_SECS(t1);
    RT_USEC(t) = RT_USEC(t0) + RT_USEC(t1);
    if (RT_USEC(t) >= 1000000) {
        RT_USEC(t) -= 1000000;
        RT_SECS(t) += 1;
    }
    return t;
}

RT_STAMP_t
rt_stamp_minus(RT_STAMP_t t0, RT_STAMP_t t1)
{
    RT_STAMP_t t;

    if (RT_USEC(t0) < RT_USEC(t1)) {
        RT_USEC(t0) += 1000000;
        RT_SECS(t0) -= 1;
    }
    RT_SECS(t) = RT_SECS(t0) - RT_SECS(t1);
    RT_USEC(t) = RT_USEC(t0) - RT_USEC(t1);
    return t;
}

/*
 * перевод времени в год месяц число часы минуты секунды
 */
void
strip_time(
    RT_STAMP_t T,
    int32_t *year, int32_t *month, int32_t *day,
    int32_t *hour, int32_t *min, int32_t *sec)
{
    int    sutki = RT_SECS(T) / KOLSEKSUTK;
    int    t = RT_SECS(T) - KOLSEKSUTK * sutki;
    int    chas = t / 3600;
    int    minuta = (t % 3600) / 60;
    int    cek = t - chas * 3600 - minuta * 60;
    int    god4 = sutki % (4 * 365 + 1);
    int    god = 2000 + 4 * (sutki / (4 * 365 + 1)) + (god4 / 365);
    int    sutok = god4 % 365;
    int    m, d, z = (god % 4) ? 0 : 1;

    sutok += z;
    for (m = 1; m < 12; m++) {
        if (sutok <= edsut[m] + (m > 1) * z) break;
    }
    d = sutok - (edsut[m - 1] + ((m - 1) > 1) * z);

    if (year != NULL) *year = god;
    if (month != NULL) *month = m;
    if (day != NULL) *day = d;
    if (hour != NULL) *hour = chas;
    if (min != NULL) *min = minuta;
    if (sec != NULL) *sec = cek;
}

void getname_monthdir(RT_STAMP_t tN, int8_t *dirname_buf, int32_t len_buf)
{
    int32_t year, month;

    if (len_buf < 6) return;

    strip_time(tN, &year, &month, NULL, NULL, NULL, NULL);

    /* 2 последние цифры года */
    snprintf(dirname_buf, len_buf, "%c%c%c%.2d",
        (int)NameMonths[month - 1][0],
        (int)NameMonths[month - 1][1],
        (int)NameMonths[month - 1][2],
        (int)(year % 100));
}

void getname_daydir(RT_STAMP_t tN, int8_t *dirname_buf, int32_t len_buf)
{
    int32_t day, month;

    if (len_buf < 6) return;

    strip_time(tN, NULL, &month, &day, NULL, NULL, NULL);

    /* 2 последние цифры года */
    snprintf(dirname_buf, len_buf, "%.2d%c%c%c",
        (int)day,
        (int)NameMonths[month - 1][0],
        (int)NameMonths[month - 1][1],
        (int)NameMonths[month - 1][2]);
}

void getname_hmsfile(RT_STAMP_t tN, int8_t *dirname_buf, int32_t len_buf)
{
    int32_t chas, minuta, cek;

    if (len_buf < 7) return;

    strip_time(tN, NULL, NULL, NULL, &chas, &minuta, &cek);

    /* 2 последние цифры года */
    sprintf(dirname_buf, "%.2d%.2d%.2d", (int)chas, (int)minuta, (int)cek);
}

/*------------------------------------------------
перевод времени в число месяц год часы минуты секунды
       и запись результата в символьную строку
--------------------------------------------------*/
void ttime(RT_STAMP_t tN, int8_t *c)
{
    int32_t god, m, d, chas, minuta, cek;

    strip_time(tN, &god, &m, &d, &chas, &minuta, &cek);

    sprintf(c, "%2.2d.%2.2d.%2.2d %2.2d:%2.2d:%2.2d",
        (int)d, (int)m, (int)god, (int)chas, (int)minuta, (int)cek);
}

/*------------------------------------------------
    перевод времени в часы.минуты.секунды
    и запись результата в символьную строку
--------------------------------------------------*/
int8_t *
onlytime(RT_STAMP_t tN, int8_t *c)
{
    int32_t chas, minuta, cek;

    strip_time(tN, NULL, NULL, NULL, &chas, &minuta, &cek);

    sprintf(c, "%2.2d:%2.2d:%2.2d", (int)chas, (int)minuta, (int)cek);

    return c;
}


uint64_t                    TimerFrequency;

/*
 * Извлекает частоту генератора CPU (если поддерживается)
 */
void rt_init(void)
{
#ifdef WIN32
    LARGE_INTEGER           LocalTimerFrequency;

    TimerFrequency = 0;
    if (QueryPerformanceFrequency (&LocalTimerFrequency))
    {
        /* Частота генератора (тиков в секунду) */

        TimerFrequency = LocalTimerFrequency.QuadPart;
    }
#else
    TimerFrequency = 1000000;
#endif
}

/*
 * Выдает показания таймера, приведенные к микросекундам
 */
uint64_t
rt_get_usec_timer(void)
{
#ifdef WIN32
    LARGE_INTEGER           Timer;

    /* Сначала проверим наличие таймера с высоким разрешением */
    if (TimerFrequency && QueryPerformanceCounter (&Timer)) {
        /* Конвертируем в микросекунды */
        return ((uint64_t) ((Timer.QuadPart * (uint64_t) 1000000) / TimerFrequency));
    } else {
        return ((uint64_t) GetTickCount() * 1000000);
    }
#else

#ifdef _MultiCore
    sysTime_t stamp;

    timeRead(&stamp);

    return (((uint64_t) stamp.time_sec * 1000000) + (uint64_t) stamp.time_msec);
#else
    struct timeval  time;

    gettimeofday(&time, NULL);

    return (((uint64_t) time.tv_sec * 1000000) + (uint64_t) time.tv_usec);
#endif
#endif
}
