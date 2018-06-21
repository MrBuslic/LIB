/*
 * ФМ СПО-БО, Управляющая программа обработки
 * $Revision: 1.46 $
 *
 */

/* Внимание, при GCC-компиляции задается опция -fpack-struct */

#ifndef _MultiCore

/* Доступны примитивы БОС */
//#define _BOS

/* Платформа, аналогичная ЦБК БКУПИ */
//#define _CBK

/*
 * Включение кэш микропроцессора MC24
 * Внимание! Подключать только опцией компилятора -D _CACHE_MC24.
 */
//#define _CACHE_MC24

/*
 * Реализация математической библиотеки на DSP MC24.
 * Внимание! Подключать только опцией компилятора -D _DSP_LIBM.
 * Одновременно обеспечить подключение библиотеки libefm12 вместо
 * libm в командном файле линковщика _FM_SPO.xl
 */
//#define _DSP_LIBM

/* Печать в буфер в ОП */
//#define PRNT2MEM

/* Файловый форматный вывод в буфер в ОП */
//#define FPRNT2MEM

/*
 * Статическое выделение оперативной памяти (в отличие от
 * динамического с примитивами alloc/free)
 */
//#define STATIC_MEM_ALLOC

/*
 * Задает явное определение глобалов, иначе будут ссылки через extern
 */
#define _GLOB_DEF

#ifdef _CBK

#define _BOS
#define STATIC_MEM_ALLOC

/*
 * Использовать вариант timeREAD() для ЦБК.
 * Представление времени: секунды, миллисекунды.
 */
#define CBK_TIME_READ

#endif

/* Вместе с первичной обработкой */
//#define _PO_ENABLED

/*
 * Отладочный вариант с модификацией R1
 * для разнообразия тестовых условий
 */
//#define _R1_UPDATE

/*
 * Исключение из обработки вычислений Функционального контроля (FK)
 */
//#define _WITHOUT_FK

/*
 * Исключение из ТО вычислений Формирования выходной информации (FVI)
 */
//#define _WITHOUT_FVI

/*
 * Режим формирования кадров ИК-15
 */
//#define _FORM_IK15

/*
 * Режим восстановления данных из кадров ИК-15 (ПКООИ-О1)
 */
//#define _PKOOI_O1

/*
 * Режим обработки по схеме с контролем бортовых сообщений
 * по результатам наземной обработки по ПРА, аналогичным
 * реализованным в СПО-БО, данных видеосигнала, восстановленных
 * из кадров ИК-15, и результатов сигнальной обработки СПО-БО
 * (канал, аналогичный бортовому)
 */
//#define _PKOOI_O2

/*
 * Обеспечение выдачи временной диаграммы
 */
//#define FPO_OUT_TSTAMP_UVP

/*
 * Добавление вычислений режима Функционального контроля БАО
 */
//#define _FK_BAO

/*
 * Контрольная задача для Определения параметров
 */
//#define _OP_KZ_01
#ifdef _OP_KZ_01
#define _WITHOUT_TR
#endif

#if defined (WIN32) || defined (LINUX)
#undef _BOS
#undef _CACHE_MC24
#endif

#ifdef _BOS

#include "bos.h"

#else

#ifndef WIN32
void exit(int exit_code) {while (1) {}}
#else
#ifdef _MT_ENABLED
#include <process.h>
#endif
#endif

/*
 * Устанавливается, если недоступны средства учета времени.
 * При их вызове будет возвращена нулевая отметка времени.
 */
//#define ZERO_TIME_READ

#endif

/*
 * Настройки контрольной задачи для исполнения на MultiCore
 */
//#define _MultiCore

#ifndef _BOS

#ifndef _MultiCore
//#include <io.h>
#endif

#ifndef ZERO_TIME_READ
#include <time.h>
#include <sys/timeb.h>
#endif

#endif

#if defined _MultiCore
#include <linux/zlib.h>
#endif

#ifdef _MultiCore
#include "../uvp_bo/uvp_break.h"
#endif

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

// Используется для анализа выделения памяти
//#define _MultiCore

#ifdef _FK_BAO

unsigned szFK_BAO_Mem, szFK_BAO_VP_Mem;
unsigned short  *UsrTemKadrPtr, *UsrTemKadrPtr_upk;	/* Кадр структурной помехи */
FK_BAO_UVP_NastrParStruType *NastrPar = NULL;

FK_BAO_ParOtUVP_StruType	*FK_BAO_ParOtUVP, *FK_BAO_ParOtUVPupk;
char		                *FK_BAO_VP, *FK_BAO_VPupk;
char 						*FK_BAO_MemPtr, *FK_BAO_MemPtr_upk;
FK_BAO_MemStruType			*MemStruPtr, *MemStruPtr_upk;

#include "../FK/FK_BAO/FK_BAO_ConstMaxDef.h"
#include "../FK/FK_BAO/FK_BAO_NadzorFunc.h"

#endif
unsigned char *Psb_fr_SPK;

/*
 * Контрольная задача для расчета сдвига зон кадра:
 * в проект добавить файл SAF\saf_kz_sdv\src\kz_sdv_kdr.c
 */
//#define _KZ_SDV_KDR
#ifdef _KZ_SDV_KDR
void KZ_sdv_kdr(char *film_path, sd_t *SD, par_com_t *Par_com,
    int Ns, short *X, R1_t *R1);
#endif

#ifdef _CHECK_FACT_IZMER
double ugol(double a[], double b[], int p);
#endif

#if defined _IMIT_SBOI || defined _IMIT_SBOI_F_IK15
void UPR_imit_sb(int Nk , int Tip_inf, pr_sboi_t *P_sboi, short *X,  b2sli_t *b2sli, int p_sli);
#endif

void doc_rez_M32(buf_m32_t *buf_m32);
void Print_M33(sd_ob_t *SD_ob, M_33_t *m33, int i);
char* f_time_C(double T);
void Print_CAT_B(sd_t *SD, Cat_B_t *CAT_B, Cat_B_pix_t *CAT_B_pix, d_pr_t *D_pr);
void Print_Mtot_KZ(sd_t *SD, int n_r, mtot_t *Mtot);
void Print_R1_KZ(int N_to, sd_t *SD, R1_t *R1);
void Print_M33(sd_ob_t *SD_ob, M_33_t *m33, int i);
void doc_rez_M33(sd_ob_t *SD_ob, M_33_t *buf_m33, int N_k);
void collect_M32(M_32_t *M32, buf_m32_t *buf_m32);
void Print_U10_Nevyazki(sd_t *SD, U10_t *U10);
void Print_allX(sd_t *SD, short *X);
void Print_H(sd_t *SD, H_t *H, int, int);
void Print_sr_SDV(sd_t *SD, par_com_t *Par_com);
void stat_M32(stat_obn_t *stat_obn, M_32_t *M32);
void stat_M33(stat_obn_t *stat_obn, M_33_t *M33);

#ifndef _MultiCore
/* Тип интерфейсной процедуры мониторинга обработки */
typedef int ext_proc_t(buf_to_ot_t *buf_to_ot);
#endif

/*
 * Включение задания параметров ФПО константами
 * в виде списков значений, сгруппированных согласно
 * определению соответствующих структур данных
 * (иначе берутся из файлов двоичных данных).
 */
//#define PAR_FPO_INTERNAL

/*
 * Перевычисление параметров ФК по эталонному кадру
 */
//#define PAR_FK_RECULC

addrFPO_par_t FPO_par_obj, *FPO_par = &FPO_par_obj;

#if defined _FORM_IK15 || defined _FORM_IK8
MRZ_t MRZ_obj =
#include "../spo_soi/MRZ.h"
;
#endif

#ifdef _FORM_IK15
par_IK15_t Par_IK15_obj =
#include "../pk_ooi_o1/par_ik15.h"
;
#endif

#ifdef _FORM_IK8
par_IK8_t Par_IK8_obj =
#include "../pk_ooi_o1/par_ik8.h"
;
#endif

#ifdef _PKOOI_O2

par_contr_PO_t Par_contr_PO_obj =
#include "../pk_ooi/par_contr_PO.h"
;

par_contr_TR_t Par_contr_TR_obj =
#include "../pk_ooi/par_contr_TR.h"
;

par_contr_OP_t Par_contr_OP_obj =
#include "../pk_ooi/par_contr_OP.h"
;

par_comb_IN_t Par_comb_IN_obj =
#include "../pk_ooi/par_comb_IN.h"
;

#endif

/*
 * Сокращение R1 до заданной области для отладки
 */
//#define DBG_CUT_R1

#ifdef DBG_CUT_R1
#define CUT_R1_X  2378
#define CUT_R1_Y  723
#define CUT_R1_NX 240
#define CUT_R1_NY 260
#endif

#ifdef _MT_ENABLED
#include "../ifunc/multythr.h"
#include "../ifunc/rt_serv.h"
#endif

int
edsut[12] = {
    0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334
};

#ifdef _MultiCore

#ifdef _MSC_VER
#pragma warning( disable : 4305 ) /* 'initializing' : truncation from 'const int ' to 'char ' */
#endif

#endif

#define MAX_STAMPS 200

sysTime_t stamps[MAX_STAMPS + 1];
sysTime_t stamp2[2];

int
DT_MLS(sysTime_t *T1, sysTime_t *T0)
{
    int rval;

    if (T1->time_msec < T0->time_msec) {
        rval = (int)((T1->time_sec - 1 - T0->time_sec) * 1000 +
#ifdef CBK_TIME_READ
            (T1->time_msec + 1000 - T0->time_msec));
#else
            (T1->time_msec + 1000000 - T0->time_msec) / 1000);
#endif
    } else {
        rval = (int)((T1->time_sec - T0->time_sec) * 1000 +
#ifdef CBK_TIME_READ
           (T1->time_msec - T0->time_msec));
#else
           (T1->time_msec - T0->time_msec) / 1000);
#endif
    }
    return rval;
}

#if defined(_MultiCore) && !(defined (WIN32) || defined (LINUX))

#include "../uvp_bo/uvp_cpu_regs.h"

#endif /* _MultiCore */

#ifdef WIN32

int got_matherr = 0;
/*
 * Handle math errors. When this happens, _matherr
 * can suppress the usual error actions.
 */
int
_matherr(struct _exception *except)
{
    got_matherr = 1;
    /* Handle _DOMAIN errors for log or log10. */
    if (except->type == DOMAIN) {
        if (strcmp(except->name, "log") == 0) {
            except->retval = log(-(except->arg1));
            printf("Special: using absolute value: %s: _DOMAIN "
                     "error\n", except->name);
            return 1;
        } else if (strcmp(except->name, "log10") == 0) {
            except->retval = log10(-(except->arg1));
            printf("Special: using absolute value: %s: _DOMAIN "
                     "error\n", except->name);
            return 1;
        }
    }
    printf("_matherr: %s\n", except->name);
    return 0;    /* Else use the default actions */
}
#endif

#ifndef _BOS

#define CLOCKS_PER_SEC0 80000000
#define CLOCKS_PER_USEC0 80
#define USECS_IN_SEC 1000000

#if defined _MultiCore && !defined ZERO_TIME_READ
static unsigned int ct = 0, last_ct, dt;
static sysTime_t last_st;
#endif

/*
 * Работа с таймером как в rt_serv.c
 */

#ifdef WIN32
#include <windows.h>
#include <winbase.h>
typedef unsigned __int64    uint64_t;
#else

#if 0
typedef unsigned long long  uint64_t;
struct timeval {
        long    tv_sec;         /* seconds */
        long    tv_usec;        /* and microseconds */
};
#endif

#include <inttypes.h>

#endif

static uint64_t     TimerFrequency;

/*
 * Извлекает частоту генератора CPU (если поддерживается)
 */
void rt_init(void)
{
#ifdef WIN32
    LARGE_INTEGER       LocalTimerFrequency;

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
uint64_t rt_get_usec_timer(void);

uint64_t
rt_get_usec_timer(void)
{
#ifdef WIN32
    LARGE_INTEGER       Timer;

    /* Сначала проверим наличие таймера с высоким разрешением */
    if (TimerFrequency && QueryPerformanceCounter (&Timer)) {
        /* Конвертируем в микросекунды */
        return ((uint64_t) ((Timer.QuadPart * (uint64_t) 1000000) / TimerFrequency));
    } else {
        return ((uint64_t) GetTickCount() * 1000000);
    }
#else

#include <sys/time.h>

#ifdef LINUX
    struct timeval  time;

    gettimeofday(&time, NULL);

    return (((uint64_t) time.tv_sec * 1000000) + (uint64_t) time.tv_usec);
#else
    return 0;
#endif

#endif
}

/*
 * Измерение времени в отсутствие БОС
 * на основе регистра счетчика тактов.
 */
void
timeRead(sysTime_t *tb)
{
#ifdef ZERO_TIME_READ
    tb->time_sec = 0;
    tb->time_msec = 0;
#else
#ifdef _MultiCore
#if defined (WIN32) || defined (LINUX)
    uint64_t cusec = rt_get_usec_timer();

    tb->time_sec = (unsigned int)(cusec / 1000000);
    tb->time_msec = (unsigned int)(cusec % 1000000);
#else
	/*
	 * Чтение регистра счетчика тактов в GPR
	 * и сохранение в глобал
	 */
	asm("MFC0 $8, $9");
	asm("SW $8, ct");

	if (ct > last_ct) {
		dt = ct - last_ct;
	} else {
		dt = ct + (UINT_MAX - last_ct) + 1;
	}

    last_st.time_sec += dt / CLOCKS_PER_SEC0;
    last_st.time_msec += (dt % CLOCKS_PER_SEC0) / CLOCKS_PER_USEC0;

	if (last_st.time_msec >= USECS_IN_SEC) {
		last_st.time_msec -= USECS_IN_SEC;
		last_st.time_sec += 1;
	}
    *tb = last_st;

	last_ct = ct;
#endif
#else
    uint64_t cusec = rt_get_usec_timer();

    tb->time_sec = (unsigned int)(cusec / 1000000);
    tb->time_msec = (unsigned int)(cusec % 1000000);
#endif
#endif
}

#endif

typedef struct _rt_stat_ {
    int total, max, nk_max, average;
} rt_stat_t;

static int dt_mlsec;
static rt_stat_t dt_all;
static rt_stat_t to_dt[2];

#define FIX_TSTAT(stamp, dt_mlsec, dt_all, nk) \
        timeRead(&(stamp)[1]);\
        dt_mlsec = DT_MLS(&(stamp)[1], &(stamp)[0]);\
        dt_all.total += dt_mlsec;\
        if (dt_mlsec > dt_all.max) {\
            dt_all.max = dt_mlsec;\
            dt_all.nk_max = nk;\
        }

void CutR1(R1_t *R1, int sm_str, int sm_ots, int n_str, int n_ots)
{
    int i, j;

    for (i = 0, j = 0; i < R1->n_r; i++) {
        if (R1->pix[i].x < sm_ots ||
            R1->pix[i].x > sm_ots + n_ots ||
            R1->pix[i].y < sm_str ||
            R1->pix[i].y > sm_str + n_str)
            continue;
        if (j < i)
            R1->pix[j] = R1->pix[i];
        j++;
    }
    R1->n_r = j;
}

int
R1_check_order(R1_t *R1, int Notm)
{
    int i, bug0 = 0, bug1 = 0, bug2 = 0;

    if (R1->n_r > Notm) {
        printf("Error: expected Notm (%d) < n_r (%d)\n", Notm, R1->n_r);
        return (1);
    }

    for (i = 1; i < R1->n_r; i++) {
        if (R1->pix[i].y < R1->pix[i - 1].y) {
            bug0++;
            if (bug0 < 3)
                printf("Error: %d-th out_of_order 0 for R1->pix[%d].y(%d) < prev.y(%d), x(%d)/prev.x(%d)\n",
                    bug0, i, R1->pix[i].y, R1->pix[i - 1].y, R1->pix[i].x, R1->pix[i - 1].x);
        } else if (R1->pix[i].y == R1->pix[i - 1].y) {
            if (R1->pix[i].x < R1->pix[i - 1].x) {
                bug1++;
                if (bug1 < 3)
                    printf("Error: %d-th out_of_order 1 for R1[%d].y(%d) x(%d) < prev.x(%d)\n",
                        bug1, i, R1->pix[i].y, R1->pix[i].x, R1->pix[i - 1].x);
            } else if (R1->pix[i].x == R1->pix[i - 1].x) {
                bug2++;
                if (bug2 < 3)
                    printf("Error: %d-th out_of_order 2 for R1[%d].y(%d) x(%d) == prev.x\n",
                        bug2, i, R1->pix[i].y, R1->pix[i].x);
            }
        }
    }

    return (bug0 + bug1 + bug2);
}

/*
 * Сортировка R1, применяется при отладке после
 * манипуляций с исходным R1 контрольной задачи.
 *
 * Реализует алгоритм двоичной сортировки.
 */
void
poR1_sort(_poR1_t *R1, char *Rab, unsigned int Rp_len)
{
    int n_r = R1->n_r;
    poPix_t *pixR1_ini;
    auxR1_t *aR1;
    auxR1_t *R1_cell[R1_SORTKEY_NUM_CELL];
    int R1_cell_cnt[R1_SORTKEY_NUM_CELL], All_cell_cnt;
    int i, j, k, shft, m;
    unsigned int mask_yx;
    unsigned int Rab_len = 0;

    if (n_r == 0) return;

    if (Rp_len < sizeof (poPix_t) * poNtot +
        n_r * (R1_SORTKEY_NUM_CELL + 1) * sizeof (auxR1_t))
        /* Мало рабочее поле */
        return;

    RABALLOC_0(pixR1_ini, poPix_t, poNtot);
    RABALLOC_0(aR1, auxR1_t, n_r);
    for (k = 0; k < R1_SORTKEY_NUM_CELL; k++) {
		RABALLOC_0(R1_cell[k], auxR1_t, n_r);
    }

    /* Подготовка структур с полями индекса и ключа */
    for (i = 0; i < n_r; i++) {
        aR1[i].indR1 = i;
        aR1[i].yx.yx = 0;
        aR1[i].yx.y2x.y = R1->pix[i].y;
        aR1[i].yx.y2x.x = R1->pix[i].x;
    }

    /* Сортировка по N-битовым фрагментам ключа */

//    shft = R1_SORTKEY_LEN;
    shft = 0;
    mask_yx = (1 << R1_SORTKEY_MASK_LEN) - 1;
//    mask_yx <<= shft;

    for (j = 0; j < R1_SORTKEY_MASK_NUM; j++) {
//        shft -= R1_SORTKEY_MASK_LEN;
//        mask_yx >>= R1_SORTKEY_MASK_LEN;

        for (k = 0; k < R1_SORTKEY_NUM_CELL; k++) {
            R1_cell_cnt[k] = 0;
        }

        /* Рассыпаем массив */
        for (i = 0; i < n_r; i++) {
            k = aR1[i].yx.yx & mask_yx;
            k >>= shft;
            R1_cell[k][R1_cell_cnt[k]++] = aR1[i];
        }

        All_cell_cnt = 0;
        for (k = 0; k < R1_SORTKEY_NUM_CELL; k++) {
            All_cell_cnt += R1_cell_cnt[k];
        }
        if (All_cell_cnt != n_r)
            EXIT_SIT(1);

        /* Соединяем рассыпанное */
        i = 0;
        for (k = 0; k < R1_SORTKEY_NUM_CELL; k++) {
            for (m = 0; m < R1_cell_cnt[k]; m++) {
                aR1[i++] = R1_cell[k][m];
            }
        }
        shft += R1_SORTKEY_MASK_LEN;
        mask_yx <<= R1_SORTKEY_MASK_LEN;
    }

    /* Размещаем R1 в соответствии с результатом сортировки*/
    memcpy(pixR1_ini, R1->pix, sizeof (poPix_t) * R1->n_r);
    n_r = 0;
    R1->pix[n_r++] = pixR1_ini[aR1[0].indR1];
    for (i = 1; i < R1->n_r; i++) {
        /* Отсев возможных повторов координат отметок */
        if (aR1[i].yx.yx == aR1[i - 1].yx.yx)
            continue;
        R1->pix[n_r++] = pixR1_ini[aR1[i].indR1];
    }
    R1->n_r = n_r;
}

#ifdef _R1_UPDATE

/*
 * Генерация в R1 совокупности отметок в форме окружности
 * заданного радиуса с центром, заданным атрибутами Pix_t
 */
int
R1_circle(R1_t *R1, int r, Pix_t *otm)
{
    int dr2 = 0, dr2_01, dr2_10, dr2_11;
    int x = -r, y = 0, ax, ay;
    int n_r = R1->n_r;
    int n_otm = 0;
#define R1_ADD_OTM(dx, dy) \
    ax = otm->x + (dx);\
    ay = otm->y + (dy);\
    if (((0 <= ax && ax < Nx) && (0 <= ay && ay < Ny))) {\
        R1->pix[n_r] = *otm;\
        R1->pix[n_r].x = ax;\
        R1->pix[n_r].y = ay;\
        n_otm++;\
        if (++n_r == Ntot) break;\
    }

    while (y <= r && x <= 0) {
        if (n_r == Ntot) break;

        R1_ADD_OTM(x, y);
        R1_ADD_OTM(-x, y);
        R1_ADD_OTM(-x, -y);
        R1_ADD_OTM(x, -y);

        dr2_01 = dr2 + 2 * x + 1;
        dr2_10 = dr2 + 2 * y + 1;
        dr2_11 = dr2_01 + 2 * y + 1;
        if (abs(dr2_01) < abs(dr2_10)) {
            if (abs(dr2_01) < abs(dr2_11)) {
                dr2 = dr2_01;
                x++;
            } else {
                dr2 = dr2_11;
                x++; y++;
            }
        } else {
            if (abs(dr2_10) < abs(dr2_11)) {
                dr2 = dr2_10;
                y++;
            } else {
                dr2 = dr2_11;
                x++; y++;
            }
        }
    }
    R1->n_r = n_r;

    return n_otm;
}

/*
 * Генерация в R1 совокупности отметок в форме прямоугольника
 * с заданными сторонами и углом, заданным атрибутами Pix_t
 */
int
R1_rectangle(R1_t *R1, int sx, int sy, Pix_t *otm)
{
    int i, ax, ay;
    int n_r = R1->n_r;
    int n_otm = 0;

    for (i = 0; i < sx; i++) {
        if (n_r == Ntot) break;

        R1_ADD_OTM(i, 0);
        R1_ADD_OTM(i, sy - 1);
    }
    for (i = 1; i < sy - 1; i++) {
        if (n_r == Ntot) break;

        R1_ADD_OTM(0, i);
        R1_ADD_OTM(sx - 1, i);
    }
    R1->n_r = n_r;

    return n_otm;
}

/*
 * Генерация в R1 совокупности отметок в квадрате 3x3 с углом,
 * заданным атрибутами Pix_t, по заданной битовой маске
 */
int
R1_3x3(R1_t *R1, int mask, Pix_t *otm)
{
    int i, j, ax, ay;
    int n_r = R1->n_r;
    int n_otm = 0;

    for (i = 0; i < 3; i++) {
        if (n_r == Ntot) break;
        for (j = 0; j < 3; j++) {
            if (mask & (1 << (i * 3 + j))) {
                R1_ADD_OTM(j, i);
            }
        }
    }
    R1->n_r = n_r;

    return n_otm;
}

#define MASK_N_3x3_L 0x11c
#define MASK_N_3x3_R 0x071
#define MASK_N_3x3_U 0x152
#define MASK_N_3x3_D 0x095

/*
 * Генерация в R1 совокупности отметок в форме звездочки
 * с центром, заданным атрибутами Pix_t, (из набора элементов)
 */
int
R1_star(R1_t *R1, Pix_t *otm)
{
    int n_otm = 0;
    Pix_t otm0;

    otm0 = *otm; otm0.x -= 1; otm0.y -= 3;
    n_otm += R1_3x3(R1, MASK_N_3x3_D, &otm0);

    otm0 = *otm; otm0.x -= 3; otm0.y -= 1;
    n_otm += R1_3x3(R1, MASK_N_3x3_R, &otm0);

    otm0 = *otm; otm0.x -= 1; otm0.y += 1;
    n_otm += R1_3x3(R1, MASK_N_3x3_U, &otm0);

    otm0 = *otm; otm0.x += 1; otm0.y -= 1;
    n_otm += R1_3x3(R1, MASK_N_3x3_L, &otm0);

    return n_otm;
}

/*
 * Построение вертикальной ломаной линии  \
 * в паре смежных вертикальных полос,     /
 * начиная с заданной полосы.             \
 */
int
R1_zigzag(R1_t *R1, int vpol)
{
    int n_r = R1->n_r;
    int i, dx, dy, m, n, ex, ey, y;
    int num_gpol = (Ny + ZstrMax - 1) / ZstrMax;
    int num_vpol = Nx / 256;
    int num_otm;
    int n_otm = 0;

    for (m = vpol; m < vpol + 2; m++) {
        for (n = 0; n < num_gpol; n++) {
            if (n_r == Ntot) break;
            if (m == vpol) {
                dx = (n % 2)? 255: 196;
                dy = (n % 2)? 60: 0;
            } else {
                dx = (n % 2)? 59: 0;
                dy = (n % 2)? 0: 60;
            }
            ex = (n % 2)? -1: 1;
            ey = (n % 2)? 1: 1;
            num_otm = ZstrMax >> 1;
//            num_otm = 59;
            for (i = 0; i < num_otm; i++) {
                y = n * ZstrMax + dy + ey * i;
                if (y >= Ny) continue;
                n_otm++;
                R1->pix[n_r].x = m * 256 + dx + ex * i;
                R1->pix[n_r].y = n * ZstrMax + dy + ey * i;
                R1->pix[n_r].Af = 1;
                R1->pix[n_r].n = 1;
                if (++n_r == Ntot) break;
            }
        }
        if (n_r == Ntot) break;
    }
    R1->n_r = n_r;

    return n_otm;
}


/*
 * Размножение отметок по всем областям
 */
int
R1_zreplicate(R1_t *R1, int nz)
{
    int n_r = R1->n_r;
    int i, gpol, vpol, dx, dy, m, n;
    int num_gpol = (Ny + ZstrMax - 1) / ZstrMax;
    int num_vpol = Nx / 256;
    int n_otm = 0;

    for (i = 0; i < R1->n_r; i++) {
        if (n_r == Ntot)
            break;
        vpol = R1->pix[i].x / 256;
        gpol = R1->pix[i].y / ZstrMax;
        dx = R1->pix[i].x % 256;
        dy = R1->pix[i].y % ZstrMax;

        for (m = 0; m < num_vpol; m++) {
            for (n = 0; n < num_gpol; n++) {
                if (m == vpol && n == gpol)
                    continue;
                R1->pix[n_r] = R1->pix[i];
                R1->pix[n_r].x = m * 256 + dx + n;
                R1->pix[n_r].y = n * ZstrMax + dy + n;
                n_otm++;
                if (++n_r == Ntot)
                    break;
                if (n_otm >= nz)
                    break;
            }
            if (n_r == Ntot)
                break;
            if (n_otm >= nz)
                break;
        }
    }
    R1->n_r = n_r;

    return n_otm;
}

/*
 * Модификация R1 для разнообразия тестовых условий
 */
void
R1_upd(R1_t *R1, int nk)
{
    Pix_t otm0;
    int n_otm;

//R1->n_r = 0;

    /* Размножение отметок по всем областям */
    n_otm = R1_zreplicate(R1, 33);

    return;

    /* Генерация окружности вокруг целеподобной отметки */
    n_otm = R1_circle(R1, 5, &R1->pix[0]);
//return;

    /* Генерация окружности */
    otm0.x = 8 * 256;
    otm0.y = 8 * ZstrMax;
    otm0.Af = 10;
    otm0.n = 2;
    n_otm = R1_circle(R1, 6, &otm0);

    /* Генерация движущейся окружности */
    if (nk > 10 && nk < 30) {
    otm0.x = 9 * 256 + 60 + nk;
    otm0.y = 9 * ZstrMax + 45 + nk;
    otm0.Af = (nk > 20)? 12: 15;
    otm0.n = 3;
    n_otm = R1_circle(R1, 3, &otm0);
    }

    /* Генерация прямоугольника */
    otm0.x = 7 * 256 + 120;
    otm0.y = 7 * ZstrMax + 40;
    otm0.Af = 17;
    otm0.n = 4;
    n_otm = R1_rectangle(R1, 12, 13, &otm0);


    /* Генерация "звездочки" */
    otm0.x = 7 * 256 + 170;
    otm0.y = 7 * ZstrMax + 80;
    otm0.Af = 19;
    otm0.n = 5;
    n_otm = R1_star(R1, &otm0);

    /* Размножение отметок по всем областям */
//    n_otm = R1_zreplicate(R1, -1);

    /* Построение ломаной линии */
    n_otm = R1_zigzag(R1, 3);
}

#endif


#ifdef _PO_ENABLED

#ifdef _MultiCore
typedef int PO_PROC_KADR_t;
#else

#ifdef _MT_ENABLED
typedef struct _uvp_mt_ctrl {
    int                 nendkadr;
    mutex_t             main_mutex;
    mutex_t             nendkadr_mutex;
} UVP_MT_CTRL_t;
#endif    /* _MT_ENABLED */

typedef struct _ctrlblc  {

    Desc_BM_PO_t        *PO_data;
    short               *Fon;
    short               *X;
    short               *X1;
    short               *Xp;
    short               *Y;
    short               *can;

    short               *PD;
    mtot_t              *Mtot;
    Z_t                 *z;
    int                 *Tnp;
    int                 *b_f;
#ifdef _PKOOI_O2
	int                 *Tlp;
#endif
    par_po_t            *Par_po;
    par_com_t           *Par_com;
    par_target_t        *Par_target;
    char                *Rab;

#ifdef _MT_ENABLED
    thread_t            tid;
    mutex_t             kadr_mutex;

    int                 *pNum_BM;
    UVP_MT_CTRL_t       *mt_ctrl;

#ifdef POSIX_THREADS
    pthread_attr_t        attr;
#endif

#endif    /* _MT_ENABLED */

}BM_CTRL_BLC_t;

typedef struct _prockadr  {
    int                 Num_BM;
    BM_CTRL_BLC_t       BM_cb[MAX_BM_PO];

#ifdef _MT_ENABLED
    UVP_MT_CTRL_t       mt_ctrl;
#endif    /* _MT_ENABLED */

} PO_PROC_KADR_t;

void
BM_PO_init(
    BM_CTRL_BLC_t       *BM_cb,
    Desc_BM_PO_t        *PO_data,
    par_po_t            *Par_po,
    par_com_t           *Par_com,
    par_target_t        *Par_target,
    short               *Fon,
    short               *X,
    short               *X1,
    short               *Xp,
    short               *Y,
    short               *can,
    short               *PD)
{
    int beg_y_pix = PO_data->beg_y_range * Par_com->par_kadr.nx;
    int shift_y_pix = 0;
    /* Число пикселей дополнения фона */
    int pixs_joinFon = sizeof (joinFon_t) / sizeof (short);

    if (PO_data->NBM > 0)
        shift_y_pix = (PO_data->NBM * 2 - 1) * pixs_joinFon;

    BM_cb->PO_data = PO_data;
    BM_cb->Par_po = Par_po;
    BM_cb->Par_com = Par_com;
    BM_cb->Par_target = Par_target;
    BM_cb->b_f = (int*)malloc(Kn * 3 * 11 * sizeof (int));
    BM_cb->Tnp = (int*)malloc(9 * Kn * 1024 * sizeof (int));
#ifdef _PKOOI_O2
    BM_cb->Tlp = (int*)malloc(Kn * 1024 * sizeof (int));
#endif
    BM_cb->Mtot = (mtot_t*)malloc(poNtot * sizeof (mtot_t));
    BM_cb->z = (Z_t*)malloc(sizeof (Z_t));
    BM_cb->Rab = (char*)malloc(PO_Rab_len);
	if (PO_data->Tip_inf == FKP4_TINF)
	    BM_cb->X = X + MAX_FRAGM_FKP4 * (beg_y_pix + shift_y_pix);
	else
	    BM_cb->X = X + beg_y_pix + shift_y_pix;
    BM_cb->Fon = Fon + beg_y_pix + shift_y_pix;
    BM_cb->X1 = X1 + beg_y_pix + shift_y_pix;
    BM_cb->Xp = Xp + beg_y_pix + shift_y_pix;
    BM_cb->can = can + beg_y_pix + shift_y_pix;
    BM_cb->Y = Y + beg_y_pix + shift_y_pix;

    BM_cb->PD = PD + beg_y_pix + shift_y_pix;
}

void
BM_PO_fini(BM_CTRL_BLC_t *BM_cb)
{
    free(BM_cb->b_f);
    free(BM_cb->Tnp);
#ifdef _PKOOI_O2
    free(BM_cb->Tlp);
#endif
    free(BM_cb->Mtot);
    free(BM_cb->z);
    free(BM_cb->Rab);
}

void
BM_PO_processing(BM_CTRL_BLC_t *BM_cb)
{

    if (BM_cb->PO_data->n_k == 0) {
        /* Только прием данных в буфер первого кадра */
        BM_cb->PO_data->n_k++;
    } else
        UPR_PO(BM_cb->PO_data,
            BM_cb->Fon, BM_cb->X, BM_cb->X1, BM_cb->Xp, BM_cb->Y,
            BM_cb->can, BM_cb->Mtot, BM_cb->z, BM_cb->Tnp, BM_cb->b_f,
#ifdef _PKOOI_O2
            BM_cb->Tlp,
#endif
            BM_cb->Par_po, BM_cb->Par_com, BM_cb->Par_target, BM_cb->PD,
            BM_cb->Rab);
}

#ifdef _MT_ENABLED
void
BM_PO_thread(BM_CTRL_BLC_t *BM_cb)
{
#ifdef LINUX
	/* Due to the limit for number of threads to create */
	while (1) {
#endif
        MUTEX_LOCK(BM_cb->kadr_mutex);

        BM_PO_processing(BM_cb);

        MUTEX_LOCK(BM_cb->mt_ctrl->nendkadr_mutex);
#ifdef LINUX
        if (BM_cb->mt_ctrl->nendkadr == -1) {
            MUTEX_UNLOCK(BM_cb->mt_ctrl->main_mutex);
            break;
        }
#endif
        (BM_cb->mt_ctrl->nendkadr)++;

        if (BM_cb->mt_ctrl->nendkadr == *(BM_cb->pNum_BM)) {
            BM_cb->mt_ctrl->nendkadr = 0;
            MUTEX_UNLOCK(BM_cb->mt_ctrl->main_mutex);
        }
        MUTEX_UNLOCK(BM_cb->mt_ctrl->nendkadr_mutex);
#ifdef LINUX
	}
#endif
}

void
BM_PO_threads_init(PO_PROC_KADR_t *proc_kadr)
{
    int i;
#ifndef WIN32
    int ret;
#endif

    MUTEX_INIT(proc_kadr->mt_ctrl.main_mutex, USYNC_THREAD, NULL);
    MUTEX_INIT(proc_kadr->mt_ctrl.nendkadr_mutex, USYNC_THREAD, NULL);
    MUTEX_LOCK(proc_kadr->mt_ctrl.main_mutex);

    proc_kadr->mt_ctrl.nendkadr = 0;

    for (i = 0; i < proc_kadr->Num_BM; i++)
    {
        proc_kadr->BM_cb[i].mt_ctrl = &proc_kadr->mt_ctrl;
        proc_kadr->BM_cb[i].pNum_BM = &proc_kadr->Num_BM;

        MUTEX_INIT((proc_kadr->BM_cb[i].kadr_mutex), USYNC_THREAD, NULL);

        MUTEX_LOCK((proc_kadr->BM_cb[i].kadr_mutex));

#ifdef WIN32
        proc_kadr->BM_cb[i].tid = (HANDLE)
            _beginthread((start_address)(&BM_PO_thread), 0, &proc_kadr->BM_cb[i]);
#else
        if ((ret = pthread_attr_init(&proc_kadr->BM_cb[i].attr)) !=0) {
            printf("BM_PO_threads_init, pthread_attr_init error: %d\n", ret);
            exit(-1);
        };

        if ((ret = pthread_attr_setschedpolicy(&proc_kadr->BM_cb[i].attr,
                        SCHED_RR)) != 0) {
            printf("BM_PO_threads_init, pthread_attr_setschedpolicy error: %d\n",
                ret);
            exit(-1);
        }

        if ((ret = pthread_attr_setdetachstate(&proc_kadr->BM_cb[i].attr,
        	    PTHREAD_CREATE_DETACHED)) != 0) {
            printf("BM_PO_threads_init, pthread_attr_setdetachstate error: %d\n",
                ret);
            exit(-1);
        }

        if ((ret = pthread_create(&proc_kadr->BM_cb[i].tid, &proc_kadr->BM_cb[i].attr,
                        (start_address)BM_PO_thread, &proc_kadr->BM_cb[i])) != 0) {
            printf("BM_PO_threads_init, pthread_create error: %d\n"
                "may be superuser privileges didn't set\n", ret);
            exit(-1);
        }
#endif /* WIN32 */
    }
}
#endif    /* _MT_ENABLED */

#endif    /* _MultiCore */

int
BM_PO_calc(
    int                 Num_BM,
    int                 Tip_inf,
    PO_PROC_KADR_t      *proc_kadr,
    Desc_BM_PO_t        *PO_data,
    par_po_t            *Par_po,
    par_com_t           *Par_com,
    par_target_t        *Par_target,
    short               *Fon,
    short               *X,
    short               *X1,
    short               *Xp,
    short               *Y,
    short               *can,
    short               *PD)
{
    int i, dzy;

    if (Num_BM < 1 || Num_BM > MAX_BM_PO) {
        printf("Error: Num_BM %d should be from 1 to %d\n", Num_BM, MAX_BM_PO);
        return -1;
    }
#ifndef _MultiCore
    proc_kadr->Num_BM = Num_BM;
#endif

    dzy = (Par_com->par_kadr.Nzs + Num_BM - 1) / Num_BM;

    if (Num_BM > 1 && Par_com->par_kadr.Nzs < Num_BM) {
        printf("Error: Par_com->Nzs %d less than Num_BM %d\n", Par_com->par_kadr.Nzs, Num_BM);
        return -1;
    }

    PO_data[0].beg_y_range = 0;
    for (i = 1; i < Num_BM; i++) {
        PO_data[i].beg_y_range = i * dzy * Par_po->Zstr;
        PO_data[i - 1].Ny_range = PO_data[i].beg_y_range -
            PO_data[i - 1].beg_y_range;
    }
    PO_data[Num_BM - 1].Ny_range = Par_com->par_kadr.ny - PO_data[Num_BM - 1].beg_y_range;

    for (i = 0; i < Num_BM; i++) {
        PO_data[i].Num_BM = Num_BM;
        PO_data[i].Tip_inf = Tip_inf;
        PO_data[i].NBM = i;
        PO_data[i].pbx_po = 0;
        PO_data[i].n_s = 0;
        PO_data[i].BEG_ZONE_Y = PO_data[i].beg_y_range / Par_po->Zstr;
        PO_data[i].NUM_ZONE_Y = (PO_data[i].Ny_range + Par_po->Zstr - 1) / Par_po->Zstr;
        PO_data[i].buf_so_to.P_no_so_to = 1;
#ifndef _MultiCore
        BM_PO_init(&proc_kadr->BM_cb[i], &PO_data[i],
            Par_po, Par_com, Par_target, Fon, X, X1, Xp, Y, can, PD);
#endif
#ifdef _MT_ENABLED
		if (i > 0) {
			PO_data[i - 1].nextVMloc_startFon = &PO_data[i].loc_startFon;
			PO_data[i - 1].nextVMcnt_start_fragm = &PO_data[i].cnt_start_fragm;
		}
		if (i < Num_BM - 1) {
			PO_data[i + 1].prevVMloc_endFon = &PO_data[i].loc_endFon;
			PO_data[i + 1].prevVMcnt_end_fragm = &PO_data[i].cnt_end_fragm;
		}
#endif
    }

    return 0;
}

#endif    /* _PO_ENABLED */

#ifdef _CBK
void collect_M32(M_32_t *M32, buf_m32_t *buf_m32)
{
    int i;

#define UPDATE_START_ATTR_M32 \
    buf_m32->vars.start_ind += buf_m32->attr[buf_m32->vars.start_attr].Ncel;\
    buf_m32->vars.start_ind %= BUF_TR_MAX2;\
    buf_m32->vars.buf_cel -= buf_m32->attr[buf_m32->vars.start_attr].Ncel;\
    if (++buf_m32->vars.start_attr == BUF_TR_MAX1) buf_m32->vars.start_attr = 0;\
    buf_m32->vars.buf_nk_cel--

    if (!buf_m32->vars.init_flag) {
        buf_m32->vars.init_flag = 1;
        buf_m32->vars.max1 = BUF_TR_MAX1;
        buf_m32->vars.max2 = BUF_TR_MAX2;
    }
    if (M32->attr.Ncel) {
        if (buf_m32->vars.count_nk_cel && buf_m32->vars.last_attr == buf_m32->vars.start_attr) {
            /* не в первый раз */
            UPDATE_START_ATTR_M32;
        }

        for (i = 0; i < M32->attr.Ncel; i++) {
            if (buf_m32->vars.count_nk_cel && buf_m32->vars.last_ind == buf_m32->vars.start_ind) {
                UPDATE_START_ATTR_M32;
            }

            memcpy(&buf_m32->par_32[buf_m32->vars.last_ind], &M32->par_32[i], sizeof (m32_t));

            if (++buf_m32->vars.last_ind == BUF_TR_MAX2) buf_m32->vars.last_ind = 0;
        }

        buf_m32->attr[buf_m32->vars.last_attr] = M32->attr;
        if (++buf_m32->vars.last_attr == BUF_TR_MAX1) buf_m32->vars.last_attr = 0;

        buf_m32->vars.count_nk_cel++;
        buf_m32->vars.buf_nk_cel++;
        buf_m32->vars.count_cel += M32->attr.Ncel;
        buf_m32->vars.buf_cel += M32->attr.Ncel;
    }
}
#endif

void
bin_rez_M32(buf_m32_t *buf_m32)
{
    FILE *f;
    size_t wsz;

    f = fopen("rezM32.bin", "wb");
    if (f != NULL) {
        wsz = fwrite(buf_m32, sizeof (buf_m32_t), 1, f);
        if (wsz != 1) {
            printf("Error: buf_m32 can't be wrote - wsz (%d) != 1\n", wsz);
        }
        fclose(f);
    }

}

#define OUT_R1_KZ
#define path_fout_TEMPL "../out_UPR/r1out"
#define PATH_R1BIN_TEMPL "../outR1bin/r1_"

char    path_fout[240];

#define R1_NOTM(R1)    R1->n_r
#define R1_STRK(R1, i) R1->pix[i].y
#define R1_OPRS(R1, i) R1->pix[i].x
#define R1_AMPL(R1, i) R1->pix[i].Af
#define R1_FLTR(R1, i) R1->pix[i].n

//#define _FPO_KOY
#ifdef _FPO_KOY
typedef struct {
    short x; // Номер отсчета
    short y; //Номер строки
    double Af; //Амплитуда выходного сигнала после первичной фильтрации
    char n; //Номер канала
    char m; //маркер
}
R1Fpoint_t;

#pragma pack(push)
#pragma pack()
typedef struct {
    int Nr;
    R1Fpoint_t points[19278];
}
R1Wbase_t;
#pragma pack(pop)
#endif

void
UVP_r1_out(int NumK, double tnk,
           R1_t *R1)
{
    FILE                *fr1out;
    int                 i;

    snprintf(path_fout, 240, "%s%.3d.dat", path_fout_TEMPL, NumK);

    if ((fr1out = fopen(path_fout, "w")) == NULL) {
        perror("UVP_r1_out: fopen error");
        exit(1);
    }

#ifdef OUT_R1_KZ
    fprintf(fr1out,"\nN_to= %d\n\n  N  N_str  N_otsch  Ampl  N_can\n", 63);
    fprintf(fr1out,"\nkadr %d, tnk %d:%5d", NumK, DBL2INT(tnk / 86400),
        DBL2INT(tnk) % 86400);
#else
    fprintf(fr1out, "N_str  N_otsch   Ampl   N_can\n");
#endif

    for(i = 0; i < R1_NOTM(R1); i++) {
#ifdef OUT_R1_KZ
        fprintf(fr1out,"\n%3d %4d %6d %9.2f %4d",
            i + 1,DBL2INT(R1_STRK(R1, i)),DBL2INT(R1_OPRS(R1, i)),
            (float)R1_AMPL(R1, i),
            DBL2INT(R1_FLTR(R1, i)));
#else
        fprintf(fr1out, "%4d    %4d   %5d   %3d\n",
           DBL2INT(R1_STRK(R1, i)),DBL2INT( R1_OPRS(R1, i)),
           DBL2INT((R1_AMPL(R1, i)) * 50 + 9 * 512),
           DBL2INT(R1_FLTR(R1, i)));
#endif
    }

    fclose(fr1out);

#ifdef _FPO_KOY
{
    R1Wbase_t *R1W;

    snprintf(path_fout, 240, "%s%d.bin", PATH_R1BIN_TEMPL, NumK);
    if ((fr1out = fopen(path_fout, "wb")) == NULL) {
        perror("UVP_r1_out: fopen error");
        exit(1);
    }
    MALLOC_0(R1W, R1Wbase_t, 1);

    for(i = 0; i < R1_NOTM(R1); i++) {
        R1W->points[i].y = R1_STRK(R1, i);
        R1W->points[i].x = R1_OPRS(R1, i);
        R1W->points[i].Af = R1_AMPL(R1, i);
        R1W->points[i].n = R1_FLTR(R1, i);
    }
    R1W->Nr = R1_NOTM(R1);

    fwrite(R1W, 1, sizeof (R1Wbase_t), fr1out);
    free(R1W);
    fclose(fr1out);
}
#endif

    return;
}

char msg[256];

#ifdef _MultiCore

/* Глобалы для внешнего доступа к buf_m32 */
buf_m32_t   *buf_m32_gl;
size_t      buf_m32_sz;
unsigned short buf_m32_chsum;

/*
 * Покадровая валидация М32 для контроля при включенном
 * кэшировании MultiCore MC24-RT2
 */
//#define PER_KADR_M32_VALIDATION

#ifdef PER_KADR_M32_VALIDATION
static char *rezM32_KZ_name = "../../films_TO/rezM32_KZ.bin";
buf_m32_t   *buf_m32_vld; /* буфер с данными для валидации */
int compare_rez_M32_ret;

/* Заглушка для точки останова по чтению данных для валидации */
void
break_on_m32_KZ_read(void) {return;}

/* Заглушка для точки останова при несовпадении М32 */
void
break_on_m32_invalid(void) {return;}

/* Сравнение контрольного и текущего буферов М32 */
int
compare_rez_M32(buf_m32_t *buf_m32_exp, buf_m32_t *buf_m32, int Nk)
{
    int i, i1, j, j1;
    m32_t *m32_exp, *m32_act;
    double abs_del_lim = 0.0000000001;
    double del, rel_del;
    double del_max = 0, rel_del_max = 0;
    int del_cnt = 0, rel_del_cnt = 0;
#define calc_del_cnt(del, del_cnt) del_cnt++
#define CHECK_DEL_MAX \
    calc_del_cnt(del, del_cnt);\
    calc_del_cnt(rel_del, rel_del_cnt);\
    if (del > del_max) del_max = del;\
    if (rel_del > rel_del_max) rel_del_max = rel_del

    if (!buf_m32_exp->vars.init_flag || buf_m32_exp->vars.max1 != BUF_TR_MAX1 || buf_m32_exp->vars.max2 != BUF_TR_MAX2) {
        printf("\nError: buf_m32_exp is incorrectly initialized, "
            "init: %d, max1: %d (?= %d), max2: %d (?= %d)\n",
            buf_m32_exp->vars.init_flag, buf_m32_exp->vars.max1, BUF_TR_MAX1, buf_m32_exp->vars.max2, BUF_TR_MAX2);
        return -1;
    }

    if (!buf_m32->vars.init_flag || buf_m32->vars.max1 != BUF_TR_MAX1 || buf_m32->vars.max2 != BUF_TR_MAX2) {
        printf("\nError: buf_m32 is incorrectly initialized, "
            "init: %d, max1: %d (?= %d), max2: %d (?= %d)\n",
            buf_m32->vars.init_flag, buf_m32->vars.max1, BUF_TR_MAX1, buf_m32->vars.max2, BUF_TR_MAX2);
        return -2;
    }

    if (buf_m32_exp->vars.start_attr != buf_m32->vars.start_attr) {
        printf("\nError: expected start_attr (%d) is not equal to actual (%d)\n",
            buf_m32_exp->vars.start_attr, buf_m32->vars.start_attr);
        return -3;
    }

    if (buf_m32_exp->vars.start_ind != buf_m32->vars.start_ind) {
        printf("\nError: expected start_ind (%d) is not equal to actual (%d)\n",
            buf_m32_exp->vars.start_ind, buf_m32->vars.start_ind);
        return -4;
    }

    if (buf_m32_exp->vars.buf_nk_cel < buf_m32->vars.buf_nk_cel) {
        printf("\nError: expected buf_nk_cel (%d) is not equal to actual (%d)\n",
            buf_m32_exp->vars.buf_nk_cel, buf_m32->vars.buf_nk_cel);
        return -5;
    }

    i = buf_m32->vars.start_attr;
    j = buf_m32->vars.start_ind;
    for (i1 = 0; i1 < buf_m32->vars.buf_nk_cel; i1++) {

        if (buf_m32_exp->attr[i].n_k != buf_m32->attr[i].n_k) {
            printf("\nError: expected attr[%d].n_k (%d) is not equal to actual (%d)\n",
                i, buf_m32_exp->attr[i].n_k, buf_m32->attr[i].n_k);
            return -6;
        }

        if (buf_m32_exp->attr[i].Ncel != buf_m32->attr[i].Ncel) {
            printf("\nError: expected attr[%d].Ncel (%d) is not equal to actual (%d)\n",
                i, buf_m32_exp->attr[i].Ncel, buf_m32->attr[i].Ncel);
            return -7;
        }

        for (j1 = 0; j1 < buf_m32->attr[i].Ncel; j1++) {
            m32_exp = buf_m32_exp->par_32 + j;
            m32_act = buf_m32->par_32 + j;
            if (m32_exp->nom_b != m32_act->nom_b) {
                printf("Error: expected m32[%d].nom_b (%d)"
                    " is not equal to actual (%d)\n",
                    j1, m32_exp->nom_b, m32_act->nom_b);
                return -8;
            }
            if (m32_exp->nom_M != m32_act->nom_M) {
                printf("Error: expected m32[%d].nom_M (%d)"
                    " is not equal to actual (%d)\n",
                    j1, m32_exp->nom_M, m32_act->nom_M);
                return -9;
            }

            if ((del = fabs(m32_exp->t_obn - m32_act->t_obn)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->t_obn);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].t_obn \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->t_obn, m32_act->t_obn, del, rel_del);
            }

            if ((del = fabs(m32_exp->t_sopr - m32_act->t_sopr)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->t_sopr);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].t_sopr \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->t_sopr, m32_act->t_sopr, del, rel_del);
            }

            if ((del = fabs(m32_exp->tmin - m32_act->tmin)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->tmin);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].tmin \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->tmin, m32_act->tmin, del, rel_del);
            }

            if ((del = fabs(m32_exp->tmax - m32_act->tmax)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->tmax);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].tmax \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->tmax, m32_act->tmax, del, rel_del);
            }

            if ((del = fabs(m32_exp->shst - m32_act->shst)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->shst);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].shst \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->shst, m32_act->shst, del, rel_del);
            }

            if ((del = fabs(m32_exp->dlst - m32_act->dlst)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->dlst);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].dlst \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->dlst, m32_act->dlst, del, rel_del);
            }

            if ((del = fabs(m32_exp->ee - m32_act->ee)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->ee);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].ee \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->ee, m32_act->ee, del, rel_del);
            }

            if ((del = fabs(m32_exp->ae - m32_act->ae)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->ae);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].ae \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->ae, m32_act->ae, del, rel_del);
            }

            if ((del = fabs(m32_exp->be - m32_act->be)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->be);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].be \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->be, m32_act->be, del, rel_del);
            }

            if ((del = fabs(m32_exp->azst - m32_act->azst)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->azst);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].azst \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->azst, m32_act->azst, del, rel_del);
            }

            if ((del = fabs(m32_exp->dazst - m32_act->dazst)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->dazst);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].dazst \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->dazst, m32_act->dazst, del, rel_del);
            }

            if ((del = fabs(m32_exp->a0 - m32_act->a0)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->a0);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].a0 \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->a0, m32_act->a0, del, rel_del);
            }

            if ((del = fabs(m32_exp->a1 - m32_act->a1)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->a1);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].a1 \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->a1, m32_act->a1, del, rel_del);
            }

            if ((del = fabs(m32_exp->a2 - m32_act->a2)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->a2);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].a2 \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->a2, m32_act->a2, del, rel_del);
            }

            if ((del = fabs(m32_exp->b0 - m32_act->b0)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->b0);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].b0 \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->b0, m32_act->b0, del, rel_del);
            }

            if ((del = fabs(m32_exp->b1 - m32_act->b1)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->b1);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].b1 \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->b1, m32_act->b1, del, rel_del);
            }

            if ((del = fabs(m32_exp->b2 - m32_act->b2)) > abs_del_lim) {
                rel_del = del / fabs(m32_exp->b2);
                CHECK_DEL_MAX;
                printf("Warn: exp. m32[%d].b2 \t(%.17lf)"
                    " differs from act. \t(%.17lf), del\t%.17lf \t(%.17lf)\n",
                    j1, m32_exp->b2, m32_act->b2, del, rel_del);
            }

            if (m32_exp->p_soob != m32_act->p_soob) {
                del_cnt++;
                printf("Warn: exp. m32[%d].p_soob (%d)"
                    " differs from act. (%d)\n",
                    j1, m32_exp->p_soob, m32_act->p_soob);
            }

            if (m32_exp->n_n != m32_act->n_n) {
                del_cnt++;
                printf("Warn: exp. m32[%d].n_n (%d)"
                    " differs from act. (%d)\n",
                    j1, m32_exp->n_n, m32_act->n_n);
            }

            if (m32_exp->n_v != m32_act->n_v) {
                del_cnt++;
                printf("Warn: exp. m32[%d].n_v (%d)"
                    " differs from act. (%d)\n",
                    j1, m32_exp->n_v, m32_act->n_v);
            }

            if (m32_exp->p_d != m32_act->p_d) {
                del_cnt++;
                printf("Warn: exp. m32[%d].p_d (%d)"
                    " differs from act. (%d)\n",
                    j1, m32_exp->p_d, m32_act->p_d);
            }

            if (del_cnt) {
                return -10;
            }

            if (++j == BUF_TR_MAX2)
                j = 0;
        }
        if (++i == BUF_TR_MAX1)
            i = 0;
    }
    if (del_max  > abs_del_lim) {
        printf("Warn: del_max %.9lf, rel_del_max %.9lf\n",
            del_max, rel_del_max);
    }

    return 0;
}

#endif
#endif

#ifdef _OP_KZ_01
/* КЗ dlya OP */
void OP_KZ_01(sd_t *SD, Cat_B_t *CAT_B)
{
    if (SD->Nk == 19) {
        CAT_B->N_b = 1;
        CAT_B->par_b[0].nom_b=11;
        CAT_B->par_b[0].t_obn=1.411428531673335e8;
        CAT_B->par_b[0].t_sopr=53.3540138409007;
        CAT_B->par_b[0].t[0]=53.3540138409007;
        CAT_B->par_b[0].alfa0=-0.00787443471114168;
        CAT_B->par_b[0].beta0=-0.0167253583373203;
        //  CAT_B->par_b[0].alfa_pt=-0.0079539744557;
        CAT_B->par_b[0].alfa_pt=-0.00803351420025574;
        CAT_B->par_b[0].beta_pt=-0.0169052009000871;
        CAT_B->par_b[0].a0=-0.00786750932971844;
        CAT_B->par_b[0].a1=-1.51121405843102e-6;
        CAT_B->par_b[0].a2=2.75587555448233e-8;
        CAT_B->par_b[0].b0=-0.0167661883945295;
        CAT_B->par_b[0].b1=-3.3071785796394e-6;
        CAT_B->par_b[0].b2=1.19133371147621e-9;
        CAT_B->par_b[0].nom_stp=1;
        CAT_B->par_b[0].p_cam=0;
        CAT_B->par_b[0].p_soob=1;
        CAT_B->par_b[0].p_d=1;
    } else
        CAT_B->N_b = 0;
}
#endif

#ifdef _CHECK_FACT_IZMER
/*
 * Контроль матожиданий и СКО по осям X, Y, Z
 */
void
Check_fact_izmer(char *film_path, sd_t *SD, buf_sli_t *BUF_SLI)
{
    b_pr_t *B_pr = &BUF_SLI->B_pr;
    buf_sli_p_t *BUF_SLI_p = BUF_SLI->BUF_SLI_p;
    buf_sli_sm_t *BUF_SLI_sm = BUF_SLI->BUF_SLI_sm;
    buf_sli_or_t *BUF_SLI_or = BUF_SLI->BUF_SLI_or;
    int nom_ich_p, nom_ich_sm, nom_ich_or;
    double a_fact[9];
    double a_izmer[9];
    double ug[3], T_fact, dT_fact_izmer;
    int i;
    char name[128];
    FILE *f, *f1;

    if (SD->pbx_op == 0) {
        SD->Num_z_fact = 0;
        SD->Tsist_fact.Nsut = 0;
        SD->Tsist_fact.t_sut = 0.0;
        f1 = fopen("Check_fact_izmer.txt", "w");
        fclose(f1);
        SD->num_ugol = 0;
        for (i = 0; i < 3; i++) {
            SD->mougol[i] = 0;
            SD->scougol[i] = 0;
        }

    }

    T_fact = SD->Tsist_fact.Nsut * 86400 + SD->Tsist_fact.t_sut;
    strcpy(name, film_path);
    strcat(name, "fact.rcd");
    if ((f = fopen(name, "rb")) != NULL) {
        while (SD->Tk > T_fact) {
            if (fseek(f, SD->Num_z_fact * SLI_FACT_LEN, SEEK_SET))
                break;
            if (fread(&SD->buf_fact, sizeof (sli_fact_f_t), 1, f) != 1)
                break;
            SD->Num_z_fact++;
            SD->Tsist_fact.Nsut = SUTKI_OT_DNOB(SD->buf_fact.T_sev.Y - 2000,
                SD->buf_fact.T_sev.M, SD->buf_fact.T_sev.D);
            SD->Tsist_fact.t_sut = OT_DNOB(0,
                SD->buf_fact.T_sev.h, SD->buf_fact.T_sev.m, SD->buf_fact.T_sev.s);
            T_fact = SD->Tsist_fact.Nsut * 86400 + SD->Tsist_fact.t_sut;
        }
        fclose(f);
    }

    E_OBR_M_03_01(BUF_SLI_p, BUF_SLI_sm, BUF_SLI_or, T_fact, B_pr,
                  &nom_ich_p, &nom_ich_sm, &nom_ich_or);

    SD->num_ugol++;
    for (i = 0; i < 9; i++) {
        a_fact[i] = SD->buf_fact.M[i];
        a_izmer[i] = BUF_SLI_or[nom_ich_or].par_or.M[i];
    }
    dT_fact_izmer = T_fact - BUF_SLI_or[nom_ich_or].t_matr;

    /* Вычисление матожиданий и СКО по осям X, Y, Z */
    for (i = 0; i < 3; i++) {
        ug[i] = ugol(a_fact + 3 * i, a_izmer + 3 * i, 1);
        SD->mougol[i] = ((SD->num_ugol - 1) * SD->mougol[i] +
            ug[i]) / SD->num_ugol;
        SD->scougol[i] = sqrt(((SD->num_ugol-1) * pow2(SD->scougol[i]) +
        pow2(ug[i] - SD->mougol[i])) / SD->num_ugol);
    }

    f1 = fopen("Check_fact_izmer.txt", "a+");
    fprintf(f1, "\n\nNk=%d, num=%d, nom_ich_or=%d, dT_fact_izmer=%e\n",
        SD->Nk, SD->num_ugol, nom_ich_or, dT_fact_izmer);

    fprintf(f1, "ugol\tmo\tsco\n");
    for (i = 0; i < 3; i++) {
        fprintf(f1, "%e\t%e\t%e\n", ug[i], SD->mougol[i], SD->scougol[i]);
    }

    fclose(f1);
}
#endif

int stop_flag = 0;

#ifdef _MultiCore
/* Глобалы для отображения средствами ПСО ТСРП */
//sd_t SD_obj;
//buf_sli_t BUF_SLI_obj;
// Cat_tr_t CAT_tr_obj;
#endif

char banner_mem[64], *banner_str = banner_mem;

#ifndef _MultiCore

/* Результаты поиска кадров в каталоге фильма фильмотеки ФЦО */
struct _finddata_t s1_fileinfo[3];

void *Data4view_proc;

#endif

unsigned PO_enabled = 1;//0 - r1
unsigned PD_from_file = 0;

#ifdef _MultiCore

char *strstr_ret;
char *mc_fprintf_buf_loc;

char FCOdir_buf[PATH_FILM_LEN], *FCOdir = FCOdir_buf;
char FCOdir_buf2[PATH_FILM_LEN], *FCOdir2 = FCOdir_buf2;
char kadr_sample_buf[16];
char kadr_sample_buf2[16];

#ifdef _PO_ENABLED

void shpk_init(int z_flag, int crc_flag,
               unsigned BEG_ZONE_Y, unsigned NUM_ZONE_Y);
void shpk_pointers (short **ADDR_X, struct_R1 **DSP_R1, short **DSP_H,
    short **ADDR_X1, short **ADDR_D, short **ADDR_F, short **ADDR_X3, short **ADDR_KANAL);
void shpk_clean_kadr(short *ADDR_X, int runDSP, int checkCsum);
void shpk_kadr_validate(short *ADDR_X, int checkCsum, unsigned *numFrames,
    unsigned *numFragm, unsigned *numHerr, unsigned *numCSUMerr);
void shpk_kadr_po(Desc_BM_PO_t *BM_data, par_po_t *Par_po, par_com_t *Par_com, int n_kadr);
int shpk_send_R1(unsigned dst, int wait, unsigned *sendState);

#endif

//struct_R1 *DSP_R1;
//short *DSP_H;

#endif

#ifdef _FonDBG
short *FonDBG;
#endif

/******************************************************************************/
//void UPR(ext_proc_t *ext_proc, char *film_path_arg, char *dcim_path_arg)
//{
    /* Флаг автономной работы по фильму (Q10 или IK15) */
    int film_flag = 1;
    /* Признак работы по обеим камерам */
    int both_cam = 0;
    /* Номер первого принимаемого кадра */
    int nk1 = 1;
    /* Число принимаемых кадров */
    int numk4inp = 0;

	int Nka = 1;

    char *kadr_sample = NULL, *kadr_sample2 = NULL;
	int Tip_inf = NONE_TINF, Tip_inf2 = NONE_TINF;

    int  N_fr_max;

    char *inR1dir[2] = {"./R1_inp", "./R1_inp_2"};
    char *outR1dir[2] = {"./R1_out", "./R1_out_2"};

    par_to_t *Par_to[2] = {NULL, NULL};
    par_op_t *Par_op;
    par_po_t *Par_po[2] = {NULL, NULL};
    par_com_t *Par_com[2] = {NULL, NULL};
    par_target_t *Par_target[2] = {NULL, NULL};
    par_ngc_t *Par_ngc[2] = {NULL, NULL};
    par_gospr_t *Par_gospr;
	par_JV_z_t *Par_JV_z;
    gupr_t *Gupr;
	sd_ob_t *SD_ob;
    sd_t *SD[2] = {NULL, NULL};
    FCOupr_t *FCOupr;

#ifndef _WITHOUT_FK
    par_fk_t *Par_fk[2];
#endif

    Cat_B_t *CAT_B[2];
    Cat_B_pix_t *CAT_B_pix[2];
    Cat_tr_t *CAT_tr[2];

	Cat_B_t *CAT_B_ob;

    Cat_Bprit_t *CAT_Bprit[2];

    buf_sli_t *BUF_SLI;
    b2sli_t *b2sli;
    b2i01_t *b2i01;

    M_32_t *M32;
    d_pr_t *D_pr;
    buf_m32_t *buf_m32;

    H_t *H[2];
    R1_t *R1[2];
    K_obs_t *K_obs[2];
    K_str_t *K_str[2];
    K_otm_t *K_otm[2];
    U10_t *U10[2];
    P_U10_t *P_U10[2];
    Mb_t *Mb;
    Q_per_t *Q_per;
    par_per_t *Par_per;
	par_dost_t *Par_dost;
	par_sli_t *Par_sli;
    K1M_t *K1M;
    Nisk_t *Nisk;
    BCO_t *BCO;

    KJV_t *KJV;
	KJV_t *KJV_N;
	BUF_JV_t *BUF_JV;
	buf_bao_v_t *BUF_BAO_V;

    sis_bao_v_t *SIS_BAO_V;
    M_33_t *M33;
    int count_nk_cel2 = 0;

#ifdef _R1_UPDATE
    char *Rab_R1_UPDATE[2];
    unsigned int Rab_R1_UPDATE_len = sizeof (R1_t) + Ntot * 8 * (R1_SORTKEY_NUM_CELL + 1);
#endif

    short *BufX[2], *X[2];
    short *BufX_fr, *X_fr;

	int sz_frBM;

#ifndef _MultiCore
	buf_to_ot_t *buf_to_ot;
#endif

#ifdef _PO_ENABLED

#ifdef _MT_ENABLED
    int Num_BM = DEF_BM_PO;
#else
    int Num_BM = 1;
#endif

    Desc_BM_PO_t *BM_PO_data[2];

#ifndef _MultiCore
    buf_so_to_t *buf_so_to[2][MAX_BM_PO];
    buf_to_so_t *buf_to_so[2][MAX_BM_PO];
#endif

    PO_PROC_KADR_t proc_kadr_obj[2], *proc_kadr[2];

#ifdef _MultiCore
 	int BEG_ZONE_Y = 0;
	int NUM_ZONE_Y = Nzs_spk_max;
#endif

    short *Fon[2], *X1[2], *Xp[2], *Y[2], *can[2];
    short  *PD[2];

    short *parX;

#ifndef _WITHOUT_FK
    short *X_f[2], *Y_f[2];
    unsigned int Rab_FK_len = (Ny_max) * sizeof (double);
#endif

#endif /* _PO_ENABLED */

    char *Rab;
    unsigned int Rab_len = 0;

#ifndef _WITHOUT_FVI
    Nvi_t *Nvi, *NviG, *NviJv;
    M_VIX_t *M_VIX;
	BUF_BSnv_t *BUF_BSnv;
	BUF_BSnv_t *BUF_BSnvBRTK;
#endif

#if defined _FORM_IK15 || defined _FORM_IK8
#define DEF_DIR_IK15 "./filmIK15"
#define DEF_DIR_IK8 "./filmIK8"
    sd_o1_t *SD1;
    bufMRZ_t *bufMRZ;
    par_IK15_t *Par_IK15;
	par_IK8_t *Par_IK8;
    unsigned char *Mzbk, *Buf_M_VIX;
    unsigned char *kadr_IK15;
	unsigned char *kadr_IK8;
    Xszhat_t *Xszhat;
#endif

#ifdef _PKOOI_O1
#define INP_KADR_Q10 1
#define INP_KADR_IK15 2
#define INP_KADR_IK8 3
    int inp_kadr_type = INP_KADR_IK15;
    bvix_1_t *Bvix_1;
    bvix_2_t *Bvix_2;
    bvix_3_t *Bvix_3;
    short  *o1PD[2] = {NULL, NULL};
    m_sli_orPi8_t *M_SLI_orPi8;
    buf_o1_obz_t *buf_o1_obz;
    buf_o1_kbo_t *buf_o1_kbo;
    buf_o1_ono_t *buf_o1_ono;
    buf_o1_dno_t *buf_o1_dno;
#endif

#ifdef _PKOOI_O2
    par_contr_PO_t *Par_contr_PO;
    par_contr_TR_t *Par_contr_TR;
    par_contr_OP_t *Par_contr_OP;
    M_32_t *BufM32b;
    R1_t *BufR1s;
    R1_t *BufR1u;
	M_32_t *bufM32;
	M_33_t *bufM33;
    par_comb_IN_t *Par_comb_IN;
    bz_t *BZ_os;
    bz_t *BZ_b;
    //sd_o2_t *SD2;
    sd_o2_kbo_t *SD2kbo;
    M_32_t *M32_rez;
    M_33_t *M33_rez;
#endif

    double t_tr = 0;
    double t_po = 0;
#ifdef PRNT2MEM
    char *output_mem_loc;
#endif
    fout_ctrl_t fout_ctrl_gl;

int
initUPR(void *Data4view_arg, char *film_path_arg, char *film_path_arg2,
    char *dcim_path_arg, char *dcim_path_arg2)
{
#ifndef _MultiCore
	int i;
    time_t timer_cnt;
    struct tm *p_tm;
    FILE *f;
#endif

	MALLOC_START;

#ifndef _MultiCore
    memset(&fout_ctrl_gl, 0xFF, sizeof (fout_ctrl_t));
#endif

#ifndef WIN32
#ifndef LINUX
#ifdef _MultiCore

#ifdef _CACHE_MC24
    get_cnfg0reg();
#ifdef _BOS
    /* Выключение CACHE (временно) при работе под _BOS */
    cache_off();
    get_cnfg0reg();
#endif
#endif

	get_stts0reg();
    if ((stts0reg & CP0_FPU_PRESENT) != CP0_FPU_PRESENT) {
        /* Включение CP1 */
	    fpa_on();
	    get_stts0reg();
	}

#ifndef _BOS
    get_fcsr0reg();
    if (fcsr0reg != FCSR_INI) {
    	/* Инициализация FCSR */
    	fcsr_init();
    	get_fcsr0reg();
    }
#endif

#endif
#endif
#endif

#ifdef PRNT2MEM
#ifndef _MultiCore
    MALLOC(output_mem_loc, char, OUTPUT_MEM_LEN);
    mem_prnt_init(output_mem_loc, OUTPUT_MEM_LEN);
#endif
#endif

#if defined _MultiCore && !defined FPRNT2MEM && !defined WIN32
    MALLOC(mc_fprintf_buf_loc, char, MC_FPRINTF_BUF_LEN);
    mc_fprintf_buf_init(mc_fprintf_buf_loc,
        MC_FPRINTF_BUF_LEN, MC_FPRINTF_BUF_DEL);
#endif

#if !(defined _BOS && defined _MultiCore)
    rt_init();
#endif

    SAVE_DBL4DBG_INIT;

#ifndef _MultiCore
    time(&timer_cnt);
    p_tm = gmtime(&timer_cnt);
    snprintf(banner_str, sizeof (banner_mem),
        "Прогон на ФМ, дата %.4d.%.2d.%.2d, время %.2d:%.2d:%.2d\n",
        p_tm->tm_year + 1900, p_tm->tm_mon + 1, p_tm->tm_mday,
        p_tm->tm_hour + 3 + 1, p_tm->tm_min, p_tm->tm_sec);
	both_cam = 0;

	allFPO_par_init(FPO_par);
#else
    /* Подавление символа конца строки */
    strstr_ret = strstr(FCOdir, " ");
    if (strstr_ret) *strstr_ret = '\0';

    snprintf(kadr_sample_buf, 15, "r%c000.q10", (int)tinf_letters[Tip_inf]);
    kadr_sample = kadr_sample_buf;

    if (both_cam) {
    	strstr_ret = strstr(FCOdir2, " ");
    	if (strstr_ret) *strstr_ret = '\0';

    	snprintf(kadr_sample_buf2, 15, "r%c000.q10", (int)tinf_letters[Tip_inf2]);
    	kadr_sample2 = kadr_sample_buf2;
    }
#endif

    MALLOC_0(Gupr, gupr_t, 1);

	if (film_path_arg) {
		/* Приоритет заданию через параметры */
		SET_PATH(Gupr->last_path, film_path_arg);
		if (dcim_path_arg) {
			Gupr->p_dcim = 1;
			SET_PATH(Gupr->last_dcim, dcim_path_arg);
		}
		if (film_path_arg2) {
			both_cam = 1;
			SET_PATH(Gupr->last_path2, film_path_arg2);
			if (Gupr->p_dcim && dcim_path_arg2) {
				SET_PATH(Gupr->last_dcim2, dcim_path_arg2);
			}
		}
#ifdef _MultiCore
	} else {
		/* Неявное задание */
		SET_PATH(Gupr->last_path, FCOdir);
	    if (both_cam) {
		    SET_PATH(Gupr->last_path2, FCOdir2);
	    }
#else
	} else if ((f = fopen("data_gupr", "rb")) != NULL) {
        fread(Gupr, sizeof(gupr_t), 1, f);
        fclose(f);
		PO_enabled = Gupr->p_vkl_po;
		nk1 = Gupr->nk1;
		Nka = Gupr->Nka;
		both_cam = Gupr->both_cam;
	} else {
        printf("Warning: NULL film dir, IK15 server's data is expected\n");
        film_flag = 0;
#endif
    }

#ifndef _PO_ENABLED
	PO_enabled = 0;
#endif
	Gupr->p_vkl_po = PO_enabled;
    Gupr->nk1 = nk1;
	Gupr->Nka = Nka;
	Gupr->both_cam = both_cam;
    if (!Gupr->p_vkl_po)
		Gupr->p_dcim = 0;
    if (Gupr->p_dcim && strlen(Gupr->last_dcim2) == 0) {
        strcpy(Gupr->last_dcim2, Gupr->last_dcim);
        strcat(Gupr->last_dcim2, "_2");
        strcat(Gupr->last_dcim2, "/");
    }

#ifndef _MultiCore
    if (film_flag) {
        /* Выбор режима обработки по содержимому фильма фильмотеки ФЦО */
        Tip_inf = CalcFCOattr(&both_cam, Gupr->last_path, Gupr->last_path2,
            s1_fileinfo, &Tip_inf2, &kadr_sample, &kadr_sample2);
#ifdef _PKOOI_O1
        if (Tip_inf != NONE_TINF && strstr(kadr_sample, ".i15") == NULL)
            inp_kadr_type = INP_KADR_Q10;
#endif
    } else {
        /* Работа в сетевой цепочке по данным от сервера кадров ИК-15 */
        Tip_inf = SPK_TINF;
        Tip_inf2 = UPK_TINF;
        both_cam = 1;
    }
#endif

    if (film_flag && Tip_inf == NONE_TINF) {
        printf("По фильму '%s' не определен тип ВИ (нет кадров?)\n",
            Gupr->last_path);
        return -1;
    }
    printf("\n%s\n", banner_str);
    printf("СПО-БО, версия %X\n", SPO_BO_RELEASE);

  if (film_flag) {
    if (Gupr->p_dcim) {
        printf("Задан фоновый фильм '%s', dcim '%s'\n", Gupr->last_path, Gupr->last_dcim);
    } else {
        printf("Задан фильм ФЦО '%s'\n", Gupr->last_path);
        if (both_cam)
        	printf("Сопряженный фильм ФЦО '%s'\n", Gupr->last_path2);
    }
#ifdef _PKOOI_O2
#ifdef _PO_ENABLED
    printf("Работа канала контроля БО ПКООИ-О2 по фильму ИК-15\n");
#else
    printf("Работа основного канала ПКООИ-О2 по фильму ИК-15\n");
#endif
#endif

    printf("Задан тип камеры фильма '%c'\n", (int)tinf_letters[Tip_inf]);
    if (both_cam)
    	printf("Тип камеры сопряженного фильма '%c'\n", (int)tinf_letters[Tip_inf2]);

    MALLOC_0(FCOupr, FCOupr_t, 1);
  }

#ifdef _PKOOI_O1
  if (inp_kadr_type == INP_KADR_Q10) {
#endif
    InitFCOupr(both_cam, nk1, numk4inp, Gupr->last_path, Tip_inf,
        Gupr->last_path2, Tip_inf2, (Gupr->p_dcim)? Gupr->last_dcim: Gupr->last_path, FCOupr);
    if (FCOupr->nkadrs == 0) {
        printf("Error: none kadr %d in %s\n", FCOupr->nk1, Gupr->last_path);
        return (-1);
    }
#ifdef _PKOOI_O1
  }
#endif

#ifdef _PO_ENABLED
//    if (Tip_inf == FKP4_TINF && DEF_BM_PO > 1) {
//        printf("Error: Tip_inf == FKP4_TINF && DEF_BM_PO (%d) > 1\n", DEF_BM_PO);
//        return (-1);
//    }
    if (Num_BM < DEF_BM_PO) {
        printf("Num_BM PO updated from %d to %d as configured\n", Num_BM, DEF_BM_PO);
        Num_BM = DEF_BM_PO;
    }
#endif

    if (!Gupr->p_vkl_po)
        printf("Secondary processing only!\n");
#ifdef _PO_ENABLED
    else
        printf("For PO specified %d Num_BM\n", Num_BM);
#endif

    MALLOC_0(Par_po[0], par_po_t, 1);
    MALLOC_0(Par_to[0], par_to_t, 1);
    MALLOC_0(Par_op, par_op_t, 1);
    MALLOC_0(Par_com[0], par_com_t, 1);
    MALLOC_0(Par_target[0], par_target_t, 1);
    MALLOC_0(Par_ngc[0], par_ngc_t, 1);
    MALLOC_0(Par_gospr, par_gospr_t, 1);
	MALLOC_0(Par_JV_z, par_JV_z_t, 1);

    MALLOC_0(Par_per, par_per_t, 1);
	MALLOC_0(Par_dost, par_dost_t, 1);
	MALLOC_0(Par_sli, par_sli_t, 1);

#ifndef _WITHOUT_FK
    MALLOC_0(Par_fk[0], par_fk_t, 1);
#endif
#ifdef _FORM_IK15
    MALLOC_0(Par_IK15, par_IK15_t, 1);
#endif
#ifdef _PKOOI_O2
    MALLOC_0(Par_contr_PO, par_contr_PO_t, 1);
    MALLOC_0(Par_contr_TR, par_contr_TR_t, 1);
    MALLOC_0(Par_contr_OP, par_contr_OP_t, 1);
    MALLOC_0(Par_comb_IN, par_comb_IN_t, 1);
#endif

    init_par(Tip_inf, FPO_par, Par_com[0], Par_target[0],
        Par_to[0], Par_po[0], Par_op, Par_ngc[0], Par_gospr,
        Par_JV_z, Par_dost, Par_sli
#ifndef _WITHOUT_FK
        ,Par_fk[0]
#endif
#ifndef _WITHOUT_PER
        ,Par_per
#endif
        );

#ifdef _FORM_IK15
    memcpy(Par_IK15, &Par_IK15_obj, sizeof (par_IK15_t));
#endif

#ifdef _FORM_IK8
    MALLOC_0(Par_IK8, par_IK8_t, 1);

    memcpy(Par_IK8, &Par_IK8_obj, sizeof (par_IK8_t));
#endif

#ifdef _PKOOI_O2
    init_par_KBO(
        Par_contr_PO,
        Par_contr_TR,
        Par_contr_OP,
        Par_comb_IN);
#endif

/*
 * Альтернатива определения данных в сегменте кода, т.к.
 * отладчик ТСРП не отображает структуры, заданные указателями
 */
#ifndef _MultiCore
    MALLOC_0(SD[0], sd_t, 1);
    MALLOC_0(SD_ob, sd_ob_t, 1);
    SD_ob->bukvaFU = FCOupr->bukvaFU;
#else
//    SD[0] = &SD_obj;
    MALLOC_0(SD[0], sd_t, 1);
    MALLOC_0(SD_ob, sd_ob_t, 1);
#endif
    strncpy(SD_ob->comp_date, __DATE__, sizeof (SD_ob->comp_date));
    strncpy(SD_ob->comp_time, __TIME__, sizeof (SD_ob->comp_time));
    SD_ob->cbk_i16.PS = 1;

    MALLOC_0(BUF_SLI, buf_sli_t, 1);
    MALLOC_0(b2sli, b2sli_t, 1);
    MALLOC_0(b2i01, b2i01_t, 1);
    MALLOC_0(CAT_tr[0], Cat_tr_t, 1);

    MALLOC_0(H[0], H_t, 1);
    MALLOC_0(R1[0], R1_t, 1);
    MALLOC_0(CAT_B[0], Cat_B_t, 1);
    MALLOC_0(CAT_B[1], Cat_B_t, 1);
    MALLOC_0(CAT_B_pix[0], Cat_B_pix_t, 1);
    MALLOC_0(CAT_B_pix[1], Cat_B_pix_t, 1);
    MALLOC_0(K_obs[0], K_obs_t, 1);
    MALLOC_0(K_str[0], K_str_t, 1);
    MALLOC_0(K_otm[0], K_otm_t, 1);
    MALLOC_0(U10[0], U10_t, 1);
    MALLOC_0(P_U10[0], P_U10_t, 1);
    MALLOC_0(M32, M_32_t, 1);
    MALLOC_0(CAT_Bprit[0], Cat_Bprit_t, 1);
    MALLOC_0(CAT_Bprit[1], Cat_Bprit_t, 1);
    MALLOC_0(CAT_B_ob, Cat_B_t, 1);

    MALLOC_0(D_pr, d_pr_t, 1);

    MALLOC_0(Mb, Mb_t, 1);
    MALLOC_0(Q_per, Q_per_t, 1);

    MALLOC_0(K1M, K1M_t, Nzk_max);
    MALLOC_0(Nisk, Nisk_t, 1);
    MALLOC_0(BCO, BCO_t, 1);

    MALLOC_0(KJV, KJV_t, 1);
	MALLOC_0(KJV_N, KJV_t, 1);

	MALLOC_0(BUF_JV, BUF_JV_t, 1);
	MALLOC_0(BUF_BAO_V, buf_bao_v_t, 1);

    MALLOC_0(SIS_BAO_V, sis_bao_v_t, 1);
    MALLOC_0(M33, M_33_t, 1);

    MALLOC_0(buf_m32, buf_m32_t, 1);
#ifdef _MultiCore
    buf_m32_gl = buf_m32;
    buf_m32_sz = sizeof (buf_m32_t);
#ifdef PER_KADR_M32_VALIDATION
    MALLOC_0(buf_m32_vld, buf_m32_t, 1);
#if defined (WIN32) || defined (LINUX)
    Film_TO_read(rezM32_KZ_name, buf_m32_vld, buf_m32_sz);
#else
    /* Точка останова для чтения данных для валидации */
    break_on_m32_KZ_read();
#endif
#endif
#endif

#ifdef _R1_UPDATE
    MALLOC_0(Rab_R1_UPDATE[0], char, Rab_R1_UPDATE_len);
#endif

#ifdef _PO_ENABLED
#ifndef _MultiCore
  if (Gupr->p_vkl_po) {
    proc_kadr[0] = &proc_kadr_obj[0];
    proc_kadr[1] = &proc_kadr_obj[1];

    MALLOC(Fon[0], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM) + 8);
#ifdef _FonDBG
    MALLOC(FonDBG, short, Ny_max * Nx_max);
#endif
    MALLOC_0(BufX[0], short, Ny_max * Nx_max);
    MALLOC(X[0], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    MALLOC(X1[0], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    MALLOC(Xp[0], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM) + 8);
    MALLOC(Y[0], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM) + 8);
    MALLOC(can[0], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    MALLOC(PD[0], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    /* Обеспечение выравнивания на 16-байтную границу в Form_MapF() */
    Xp[0] += 8;
    Y[0] += 8;
    Fon[0] += 8;
  }
#endif
#ifndef _WITHOUT_FK
    MALLOC_0(X_f[0], short, Ny_max);
    MALLOC_0(Y_f[0], short, Ny_max);
    if (Rab_len < Rab_FK_len) Rab_len = Rab_FK_len;
#endif
#endif

#ifndef _WITHOUT_FVI
    MALLOC_0(Nvi, Nvi_t, 1);
    MALLOC_0(NviG, Nvi_t, 1);
    MALLOC_0(NviJv, Nvi_t, 1);
    MALLOC_0(M_VIX, M_VIX_t, 1);
	MALLOC_0(BUF_BSnv, BUF_BSnv_t, 1);
	MALLOC_0(BUF_BSnvBRTK, BUF_BSnv_t, 1);

    if (Rab_len < Rab_FVI_len) Rab_len = Rab_FVI_len;
#endif

#if defined _FORM_IK15 || defined _FORM_IK8

    MALLOC_0(SD1, sd_o1_t, 1);
	SD1->save_dirIK15 = DEF_DIR_IK15;
    SD1->whithout_vosst_bsi = 1;
    MALLOC_0(bufMRZ, bufMRZ_t, 1);

#ifdef _FORM_IK15
    {
        FILE *f = fopen("Koeff_szhat.xls", "w");
        fprintf(f, "Коэфф_МАИ\tКоэфф\tКоэфф_Ф\tКоэфф_mem\n");
        fclose(f);
    }
    MALLOC_0(Xszhat, Xszhat_t, 1);
    MALLOC_0(kadr_IK15, unsigned char, Par_IK15->S * Par_IK15->B);
    MALLOC_0(Mzbk, unsigned char, 2 * Par_IK15->Szbk * Par_IK15->Bzbk);
    MALLOC_0(Buf_M_VIX, unsigned char, sizeof (M_VIX_t) * N_m_vix_max);
    if (Rab_len < Rab_IK15_len) Rab_len = Rab_IK15_len;
#endif

#ifdef _FORM_IK8
	SD1->save_dirIK8 = DEF_DIR_IK8;
    MALLOC_0(kadr_IK8, unsigned char, Par_IK8->L_str * Par_IK8->n_strok);
#endif

#endif

#ifdef _PKOOI_O1
  if (inp_kadr_type == INP_KADR_IK15)
    SD1->flagIK15 = 1;

    MALLOC_0(Bvix_1, bvix_1_t, 1);
    MALLOC_0(Bvix_2, bvix_2_t, 1);
    MALLOC_0(Bvix_3, bvix_3_t, 1);
    MALLOC_0(M_SLI_orPi8, m_sli_orPi8_t, 1);
    MALLOC_0(buf_o1_obz, buf_o1_obz_t, 1);
    MALLOC_0(buf_o1_kbo, buf_o1_kbo_t, 1);
    MALLOC_0(buf_o1_ono, buf_o1_ono_t, 1);
    MALLOC_0(buf_o1_dno, buf_o1_dno_t, 1);
#endif

#ifdef _PKOOI_O2
    MALLOC_0(BufM32b, M_32_t, MaxNbuf_contr_OP);
    MALLOC_0(BufR1s, R1_t, N_m_vix_max + 1);
    MALLOC_0(BufR1u, R1_t, N_m_vix_max + 1);
    MALLOC_0(BufM32,  M_32_t, N_m_vix_max + 1);
    MALLOC_0(BufM33,  M_33_t, N_m_vix_max + 1);
    MALLOC_0(SD2kbo, sd_o2_kbo_t, 1);

    MALLOC_0(BZ_os, bz_t, Ntm_max);
    MALLOC_0(BZ_b, bz_t, Ntm_max);
    MALLOC_0(SD2, sd_o2_t, 1);
    MALLOC_0(M32_rez, M_32_t, 1);
    MALLOC_0(M33_rez, M_33_t, 1);
#endif

    if (Rab_len < Ng_av_max * sizeof(Mpar_t)) Rab_len = Ng_av_max * sizeof(Mpar_t);
    if (Rab_len < toRab_len) Rab_len = toRab_len;

    MALLOC(Rab, char, (Rab_len) * sizeof(char));

  if (both_cam) {
    /* Выделение памяти для второй камеры */

    MALLOC_0(Par_po[1], par_po_t, 1);
    MALLOC_0(Par_to[1], par_to_t, 1);
    MALLOC_0(Par_com[1], par_com_t, 1);
    MALLOC_0(Par_target[1], par_target_t, 1);
    MALLOC_0(Par_ngc[1], par_ngc_t, 1);
#ifndef _WITHOUT_FK
    MALLOC_0(Par_fk[1], par_fk_t, 1);
#endif

    init_par_tip(Tip_inf2, FPO_par, Par_com[1], Par_target[1],
        Par_to[1], Par_po[1]
#ifndef _WITHOUT_FK
        ,Par_fk[1]
#endif
        );

    MALLOC_0(SD[1], sd_t, 1);
    MALLOC_0(CAT_tr[1], Cat_tr_t, 1);
    MALLOC_0(H[1], H_t, 1);
    MALLOC_0(R1[1], R1_t, 1);
    MALLOC_0(K_obs[1], K_obs_t, 1);
    MALLOC_0(K_str[1], K_str_t, 1);
    MALLOC_0(K_otm[1], K_otm_t, 1);
    MALLOC_0(U10[1], U10_t, 1);
    MALLOC_0(P_U10[1], P_U10_t, 1);

#ifdef _PO_ENABLED
  if (Gupr->p_vkl_po) {
#ifndef _MultiCore
    MALLOC_0(BufX[1], short, Ny_max * Nx_max);
    MALLOC(Fon[1], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM) + 8);
    MALLOC(X[1], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    MALLOC(X1[1], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    MALLOC(Xp[1], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM) + 8);
    MALLOC(Y[1], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM) + 8);
    MALLOC(can[1], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    MALLOC(PD[1], short, Ny_max * Nx_max + EXT_PO_PIXS(Num_BM));
    /* Обеспечение выравнивани\ на 16-байтную границу в Form_MapF() */
    Xp[1] += 8;
    Y[1] += 8;
    Fon[1] += 8;
#endif
#ifndef _WITHOUT_FK
    MALLOC_0(X_f[1], short, Ny_max);
    MALLOC_0(Y_f[1], short, Ny_max);
#endif
  }
#endif
  }

	MALLOC_0(Psb_fr_SPK, unsigned char, Ny_max);

#ifdef _MultiCore
    MALLOC_0(BufX[0], short, Ny_max * Nx_max);
#endif

#ifdef _FK_BAO

    szFK_BAO_Mem = FK_BAO_CONST_INT_SIZE_SHPK_MAX;// + 6600000;
    MALLOC_0(FK_BAO_MemPtr, char, szFK_BAO_Mem);
	szFK_BAO_VP_Mem = (  CHISLO_VYR - ( int )( char * )FK_BAO_MemPtr % CHISLO_VYR ) & MASKA_CHISLA;
	MemStruPtr = ( FK_BAO_MemStruType * )( ( char * )FK_BAO_MemPtr + szFK_BAO_VP_Mem );

#ifndef _MultiCore
    szFK_BAO_Mem = FK_BAO_CONST_INT_SIZE_UPK_MAX;// + 6600000;
    MALLOC_0(FK_BAO_MemPtr_upk, char, szFK_BAO_Mem);
	szFK_BAO_VP_Mem = (  CHISLO_VYR - ( int )( char * )FK_BAO_MemPtr_upk % CHISLO_VYR ) & MASKA_CHISLA;
	MemStruPtr_upk = ( FK_BAO_MemStruType * )( ( char * )FK_BAO_MemPtr_upk + szFK_BAO_VP_Mem );
#endif
    /* Кадр структурной помехи */
    MALLOC(UsrTemKadrPtr, unsigned short, Ny_max * Nx_max);
#ifndef _MultiCore
    MALLOC(UsrTemKadrPtr_upk, unsigned short, Ny_upk * Nx_max);
#endif

    MALLOC_0(FK_BAO_ParOtUVP, FK_BAO_ParOtUVP_StruType, 1);
#ifndef _MultiCore
    MALLOC_0(FK_BAO_ParOtUVPupk, FK_BAO_ParOtUVP_StruType, 1);
#endif

    szFK_BAO_VP_Mem = FK_BAO_CONST_INP_PAR_SIZE_SHPK_MAX;
    MALLOC_0(FK_BAO_VP, char, szFK_BAO_VP_Mem);
#ifndef _MultiCore
    szFK_BAO_VP_Mem = FK_BAO_CONST_INP_PAR_SIZE_UPK_MAX;
    MALLOC_0(FK_BAO_VPupk, char, szFK_BAO_VP_Mem);
#endif

#endif

    SD[0]->Tip_inf = Tip_inf;
    SD_ob->Nka = Gupr->Nka;

    SD_ob->p_vkl_po = Gupr->p_vkl_po;

    /* Установка счетчика кадров */
    SD_ob->Nk = Gupr->nk1;
    Form_str_Nk(SD_ob);
    memcpy(SD[0]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));

    strncpy(SD[0]->name_ext, "", sizeof (SD[0]->name_ext));

    SD[0]->p_PD_from_file = PD_from_file;

#ifdef _PKOOI_O2
	SD[0]->p_ono = 1;
#endif

#ifdef _PKOOI_O1
    SD1->Nk = SD_ob->Nk;
#endif

    SD_ob->fout_ctrl = fout_ctrl_gl;
    SD[0]->fout_ctrl = SD_ob->fout_ctrl;

#ifdef _FORM_IK15
    CHK_MK_DIR(SD1->save_dirIK15, "output IK-15");
    if (SD1->flagIK15) {
        IO_mrz(Gupr->last_path, &bufMRZ->MRZ, 0);
        bufMRZ->n_mrz = 1;
    } else {
        nach_vosst(&SD1->Pasp_s, Gupr->last_path);
        FormMRZ(1, &MRZ_obj, bufMRZ, &SD1->Pasp_s, FCOupr);
        IO_mrz(SD1->save_dirIK15, &bufMRZ->MRZ, 1);
		memcpy(&SD1->MRZ, &bufMRZ->MRZ, sizeof(MRZ_t));
    }
#endif
#ifdef _FORM_IK8
    CHK_MK_DIR(SD1->save_dirIK8, "output IK-8");
    if (!SD1->flagIK15) {
		FormMRZ(0, &MRZ_obj, bufMRZ, &SD1->Pasp_s, FCOupr);
        IO_mrz(SD1->save_dirIK8, &bufMRZ->MRZ, 1);
		memcpy(&SD1->MRZ, &bufMRZ->MRZ, sizeof(MRZ_t));
    }
#endif

//#ifdef PAR_FPO_INTERNAL
//    if (SD[0]->Tip_inf != SPK_TINF) {
#ifdef _BAO_PI2
        SD[0]->Nx_cen_sh = Par_com_spk_obj.Nx_cen;
        SD[0]->Ny_cen_sh = Par_com_spk_obj.Ny_cen;
        SD[0]->d_alfa_sh = Par_com_spk_obj.d_alfa;
        SD[0]->d_beta_sh = Par_com_spk_obj.d_beta;
#endif
//    }
//#endif

#ifdef _PO_ENABLED
    if (Par_po[0]->Nzd > Nzd_max) {
        printf("Error: Nzd (%d) > Nzd_max (%d)!\n", Par_po[0]->Nzd, Nzd_max);
        return (-1);
    }
    if (SD_ob->p_vkl_po) {
        MALLOC_0(BM_PO_data[0], Desc_BM_PO_t, Num_BM);
        if (BM_PO_calc(Num_BM, SD[0]->Tip_inf, proc_kadr[0],
                BM_PO_data[0], Par_po[0], Par_com[0], Par_target[0],
                Fon[0], X[0], X1[0], Xp[0], Y[0], can[0], PD[0]))
            return -1;
#ifndef _MultiCore
        for (i = 0; i < Num_BM; i++) {
            MALLOC_0(buf_so_to[0][i], buf_so_to_t, 1);
            MALLOC_0(buf_to_so[0][i], buf_to_so_t, 1);
        }
#endif
    }
#endif
#ifndef _MultiCore
	MALLOC_0(buf_to_ot, buf_to_ot_t, 1);
#endif


  if (both_cam) {
    /* Инициализация для второй камеры */
    memcpy(SD[1], SD[0], sizeof (sd_t));
    SD[1]->Tip_inf = Tip_inf2;
    strncpy(SD[1]->name_ext, "_2", sizeof (SD[1]->name_ext));

#ifdef _PO_ENABLED
    if (Par_po[1]->Nzd > Nzd_max) {
        printf("Error: [1] Nzd (%d) > Nzd_max (%d)!\n", Par_po[1]->Nzd, Nzd_max);
        return (-1);
    }
    if (SD_ob->p_vkl_po) {
        MALLOC_0(BM_PO_data[1], Desc_BM_PO_t, Num_BM);
        if (BM_PO_calc(Num_BM, SD[1]->Tip_inf, proc_kadr[1],
                BM_PO_data[1], Par_po[1], Par_com[1], Par_target[1],
                Fon[1], X[1], X1[1], Xp[1], Y[1], can[1], PD[1]))
            return -1;
#ifndef _MultiCore
        for (i = 0; i < Num_BM; i++) {
            MALLOC_0(buf_so_to[1][i], buf_so_to_t, 1);
            MALLOC_0(buf_to_so[1][i], buf_to_so_t, 1);
        }
#endif
    }
#endif
  }

#if defined _PO_ENABLED && defined _PKOOI_O1
  if (Gupr->p_vkl_po && inp_kadr_type == INP_KADR_IK15) {

    SD1->whithout_vosst_bsi = 0;

    /* Получение подложки кадров - массивов априорной структурной помехи */
    MALLOC(o1PD[0], short, Ny_max * Nx_max);
    if (ReadPD_Q10(Gupr->last_path, SD[0]->Tip_inf, o1PD[0], Par_com[0]->par_kadr.ny * Par_com[0]->par_kadr.nx)) {
        printf("Warning: fills PD with 0\n");
        memset(o1PD[0], 0, sizeof (short) * Par_com[0]->par_kadr.ny * Par_com[0]->par_kadr.nx);
    }

    if (both_cam) {
        MALLOC(o1PD[1], short, Ny_max * Nx_max);
        if (ReadPD_Q10(Gupr->last_path, SD[1]->Tip_inf, o1PD[1], Par_com[1]->par_kadr.ny * Par_com[1]->par_kadr.nx)) {
            printf("Warning: fills PD UPK with 0\n");
            memset(o1PD[1], 0, sizeof (short) * Par_com[1]->par_kadr.ny * Par_com[1]->par_kadr.nx);
        }
    }
  }
#endif

//#ifndef _BOS
#ifdef _CACHE_MC24
    get_cnfg0reg();

#ifdef DBL_DEBUG
  if (SAVE_DBL_obj.mode == DBL_DEBUG_MODE_SAVE)
    /* В режиме контроля данных кэш не включать*/
#endif
    cache_on();

    get_cnfg0reg();

	cacheHm_on();
	get_csr_icache();

#endif
//#endif

#ifdef _DSP_LIBM
    init_libefm();
#endif

    timeRead(&stamps[(SD_ob->Nk) % MAX_STAMPS]);

//    Form_Tnp(Par_po->Nt, Par_po->Qt, Par_po->Pnp, Tnp); //вынести в УП
//    Print_Tnp(SD, Par_po, Tnp);

    Print_Par(SD_ob, SD[0], Par_po[0], Par_to[0], Par_com[0], Par_ngc[0], Gupr->last_path, Gupr->last_dcim);
    if (both_cam)
		Print_Par(SD_ob, SD[1], Par_po[1], Par_to[1], Par_com[1], Par_ngc[1], Gupr->last_path2, Gupr->last_dcim);
//mem_prnt_save();
//return 0;

#ifndef _WITHOUT_FK
    if (SD[0]->Tip_inf == SPK_TINF || SD[0]->Tip_inf == UPK_TINF) {
#ifdef _PO_ENABLED

#ifdef PAR_FPO_INTERNAL
#undef PAR_FK_RECULC
#endif

#ifdef PAR_FK_RECULC
        /* Первый запуск FK для формирования параметров */
        UPR_FK(SD[0], Par_com[0], Par_fk[0], X_f, Y_f);
#endif
#endif
    }
#endif

	if (!SD_ob->p_vkl_po)
            SD[0]->p_PD = 1;
	if (both_cam && !SD_ob->p_vkl_po)
            SD[1]->p_PD = 1;

#ifndef _MultiCore
	Data4view_proc = Data4view_arg;
#endif
#if 0
#ifdef _FORM_IK15
	if (both_cam == 0) {
        /* Предопределенные режимы сжатия при единственной камере */
        if (SD[0]->Tip_inf == SPK_TINF)
            Par_szhat[0]->Rezh = A1_bsi;
        else if (SD[0]->Tip_inf == UPK_TINF)
            Par_szhat[0]->Rezh = A2_bsi;
        else {/* FKP4 */
            Par_szhat[0]->Rezh = A2_bsi;
            Par_szhat[0]->p_fr = 1;
        }
    }
#endif
#endif
    Print_M33(SD_ob, M33, 0);

	Print_Buf_zna4_sob(SD_ob->Nk, &SD_ob->Buf_zna4_sob, 1);
	Print_upr_UPK(SD_ob->Nk, &SD_ob->buf_upr_UPK,1);

    SD_ob->p_buf_cbk_i10 = 0; // Нет массива И10 от ЦБК
	Ctrl_nastr_par(SD_ob);
	if (SD_ob->Buf_zna4_sob.p_i10_csum) {
	    Set_nastr_par_so(&SD_ob->cbk_i10,
	    	FPO_par->po_spk_obj, FPO_par->po_upk_obj, FPO_par->po_fkp4_obj,
	    	FPO_par->com_spk_obj, FPO_par->com_upk_obj, FPO_par->com_fkp4_obj);
		Set_nastr_par(&SD_ob->cbk_i10,
			FPO_par->to_spk_obj, FPO_par->to_upk_obj, FPO_par->to_fkp4_obj,
			FPO_par->ngc_obj, FPO_par->sli_obj, FPO_par->jv_z_obj,
			FPO_par->gospr_obj, FPO_par->fk_spk_obj, FPO_par->fk_upk_obj,
			FPO_par->op_obj);
	}
    Set_RotXYZ(FPO_par->com_spk_obj, FPO_par->com_upk_obj, FPO_par->com_fkp4_obj);

    printf("initUPR() finished\n");

    return 0;
}

#ifndef _MultiCore

#include "../pk_ooi_o1/int4cimit.h"

/* Режим организации работы ЦИМИТ по фильму Q10 или IK15 */
int modeBOint4cimit = 0;
short *BufX_io[2];
int4cimit_t *int4cimit_bo;

#ifdef _PKOOI_O1
#ifdef _PKOOI_CIK
buf_o1_cim_t *buf_o1_cim;
#endif
/* Режим формирования IK15 при работе по фильму Q10 */
void
int4cimitIK15onQ10(void) {
    modeBOint4cimit = 0;
}
#endif

/* Подготовка сохранения данных фильма с подыгрышем ЦИМИТ для Q10 */
void
iniSaveQ10(int4cimit_t *int4cimit)
{
    empty_SIS(".");
    if (int4cimit->flag_SPK)
        CHK_MK_DIR("./cimSPK", "output Cimit");
    if (int4cimit->flag_UPK)
        CHK_MK_DIR("./cimUPK", "output Cimit");
    if (int4cimit->flag_FKP4)
        CHK_MK_DIR("./cimFKP4", "output Cimit");
}

int
initBO_IK15orQ10(char *dirIK15orQ10, int4cimit_t *int4cimit,
    char *save_dirIK15, char *dirQ10_2)
{
    int ret;

    modeBOint4cimit = 1;

    malloc_lim *= 2;

    int4cimit_bo = int4cimit;

    nk1 = 1;

    ret = initUPR(NULL, dirIK15orQ10, dirQ10_2, NULL, NULL);
    if (ret == 0) {
		memset(int4cimit, 0, sizeof (int4cimit_t));
#ifdef _PKOOI_O1
        if (inp_kadr_type == INP_KADR_IK15) {
            int4cimit->flag_IK15 = 1;
            SD1->inIK15 = 1;
#ifdef _PKOOI_CIK
            MALLOC(buf_o1_cim, buf_o1_cim_t, 1);
            int4cimit->buf_o1_cim = buf_o1_cim;
            int4cimit->sz_buf_o1_cim = sizeof (buf_o1_cim_t);
#endif
        } else {
#endif
            MALLOC_0(BufX_io[0], short, Ny_max * Nx_max);
            if (both_cam)
                MALLOC_0(BufX_io[1], short, Ny_max * Nx_max);
#ifdef _PKOOI_O1
        }
#endif

#ifdef _PKOOI_O1
		if (save_dirIK15 != NULL) {
			SD1->save_dirIK15 = save_dirIK15;
            CHK_MK_DIR(SD1->save_dirIK15, "output IK15");
        } else
			SD1->save_dirIK15 = DEF_DIR_IK15;
#endif

        if (both_cam) {
			int4cimit->flag_SPK = 1;
#ifdef _PKOOI_O1
          if (int4cimit->flag_IK15) {
			int4cimit->pasp_kadr_spk = &SD1->Pasp_k_spk;
			int4cimit->kadr_Q10_spk = BufX[0];
			int4cimit->kadr_Q10_upk = BufX[1];
          } else {
#endif
			int4cimit->pasp_kadr_spk = &SD[0]->Pasp_k;
			int4cimit->kadr_Q10_spk = BufX_io[0];
			int4cimit->kadr_Q10_upk = BufX_io[1];
#ifdef _PKOOI_O1
          }
#endif
            if (SD[1]->Tip_inf == UPK_TINF) {
				int4cimit->flag_UPK = 1;
				int4cimit->flag_FKP4 = 0;
#ifdef _PKOOI_O1
              if (int4cimit->flag_IK15)
                int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;
              else
#endif
                int4cimit->pasp_kadr_upk = &SD[1]->Pasp_k;
            } else {
				int4cimit->flag_UPK = 1;
				int4cimit->flag_FKP4 = 1;
#ifdef _PKOOI_O1
                if (int4cimit->flag_IK15)
                    int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;
                else
#endif
                    int4cimit->pasp_kadr_upk = &SD[1]->Pasp_k;
            }
#ifdef _PKOOI_O1
          if (int4cimit->flag_IK15) {
			int4cimit->par_vos_spk = &Bvix_3->out_vosst_k.Par_vos_s;
			int4cimit->par_vos_upk = &Bvix_3->out_vosst_k.Par_vos_u;
          }
#endif
		} else {
			if (SD[0]->Tip_inf == SPK_TINF) {
				int4cimit->flag_SPK = 1;
				int4cimit->flag_UPK = 0;
				int4cimit->flag_FKP4 = 0;
#ifdef _PKOOI_O1
              if (int4cimit->flag_IK15) {
				int4cimit->par_vos_spk = &Bvix_3->out_vosst_k.Par_vos_s;
				int4cimit->pasp_kadr_spk = &SD1->Pasp_k_spk;
				int4cimit->kadr_Q10_spk = BufX[0];
              } else {
#endif
                int4cimit->pasp_kadr_spk = &SD[0]->Pasp_k;
				int4cimit->kadr_Q10_spk = BufX_io[0];
#ifdef _PKOOI_O1
              }
#endif
			} else if (SD[0]->Tip_inf == UPK_TINF) {
				int4cimit->flag_SPK = 0;
				int4cimit->flag_UPK = 1;
				int4cimit->flag_FKP4 = 0;
#ifdef _PKOOI_O1
              if (int4cimit->flag_IK15) {
				int4cimit->par_vos_upk = &Bvix_3->out_vosst_k.Par_vos_u;
				int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;
				int4cimit->kadr_Q10_upk = BufX[0];
              } else {
#endif
                int4cimit->pasp_kadr_upk = &SD[0]->Pasp_k;
				int4cimit->kadr_Q10_upk = BufX_io[0];
#ifdef _PKOOI_O1
              }
#endif
			} else if (SD[0]->Tip_inf == FKP4_TINF) {
				int4cimit->flag_SPK = 0;
				int4cimit->flag_UPK = 1;
				int4cimit->flag_FKP4 = 1;
#ifdef _PKOOI_O1
              if (int4cimit->flag_IK15) {
				int4cimit->par_vos_upk = &Bvix_3->out_vosst_k.Par_vos_u;
				int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;
				int4cimit->kadr_Q10_upk = BufX[0];
              } else {
#endif
                int4cimit->pasp_kadr_upk = &SD[0]->Pasp_k;
				int4cimit->kadr_Q10_upk = BufX_io[0];
#ifdef _PKOOI_O1
              }
#endif
            }
        }
#ifdef _PKOOI_O1
        if (int4cimit->flag_IK15) {
            int4cimit->b2sli = &Bvix_2->b2sli;
            int4cimit->bBAO_V = &Bvix_2->SIS_BAO_V;
            int4cimit->kadr_IK15 = kadr_IK15;
        } else {
#endif
            int4cimit->b2sli = b2sli;
            int4cimit->bBAO_V = SIS_BAO_V;
#ifdef _PKOOI_O1
        }
#endif
        /* Отключение вывода в файлы результатов */
//        memset(&(SD[1]->fout_ctrl), 0, sizeof (fout_ctrl_t));
    }

    return ret;
}

int
nextKadrVosst(void)
{
#ifdef _PKOOI_O1
	if ((inp_kadr_type == INP_KADR_IK15) || (inp_kadr_type == INP_KADR_IK8)) {
		if (SD_ob->p_vkl_po) {
            /* Задана первичная обработка */
			memcpy(X[0], BufX[0], sizeof (short) * Nx_max * Ny_max);
			if (both_cam)
				memcpy(X[1], BufX[1], sizeof (short) * Nx_max * Ny_max);
		}

		if (film_flag) {
            if (inp_kadr_type == INP_KADR_IK15)
                read_IK(SD1->Nk, Gupr->last_path, ".i15", kadr_IK15, Par_IK15->S * Par_IK15->B, &stop_flag);
            else
                read_IK(SD1->Nk, Gupr->last_path, ".i8", kadr_IK15, Par_IK8->L_str * Par_IK8->n_strok, &stop_flag);
            SD1->p_buf_ik = (stop_flag == 0);
        } else
            /* Данные кадра заносятся в kadr_IK15 посредством указателя в массве интерфейса с ЦИМИТ */
			stop_flag = 0;

		if (stop_flag == 0) {
			UPR_PKOOI_O1(bufMRZ, SD1, BufX[0], BufX[1],
                Par_com[0], Par_po[0], Par_com[1], Par_po[1],
				Par_IK15, kadr_IK15, Par_IK8, M_SLI_orPi8,
                Bvix_1, Bvix_2, Bvix_3, buf_o1_obz, buf_o1_kbo,
                buf_o1_ono, buf_o1_dno, Rab);
            SD_ob->buf_upr_UPK = SD1->buf_upr_UPK;

			if (!film_flag)
				Form_Buf_cim(Bvix_1, Bvix_2, Bvix_3, SD1, BufX[0], BufX[1], int4cimit_bo->buf_o1_cim);
		}
  } else {
#endif
  if (modeBOint4cimit) {
    /* Задержка на кадр для имитации асинхронного приема в РВ */
    memcpy(BufX[0], BufX_io[0], sizeof (short) * Nx_max * Ny_max);
    nach_vosst_k(SD_ob, SD[0], Par_com[0], FPO_par->com_spk_obj, &stop_flag, FCOupr, 0,
		Gupr->last_path, &kadr_sample,
		(!Gupr->p_dcim)? NULL : Gupr->last_dcim, BufX_io[0], NULL);

    if (stop_flag == 0 && both_cam) {
        memcpy(BufX[1], BufX_io[1], sizeof (short) * Nx_max * Ny_max);
        nach_vosst_k(SD_ob, SD[1], Par_com[1], FPO_par->com_spk_obj, &stop_flag, FCOupr, 1,
		    Gupr->last_path2, &kadr_sample2,
		    (!Gupr->p_dcim)? NULL : Gupr->last_dcim2, BufX_io[1],
#ifndef _MultiCore
            s1_fileinfo + 2
#else
            NULL
#endif
            );
    }
    proc_Tk(SD_ob, kds2000(&SD[0]->Pasp_k.T_sev));

    if (BUF_SLI->B_pr.off_p_sm == 0) {
        /* Пропуск СЛИ вплоть до текущего кадра */
        do {
            read_SLI(SD_ob->Tk - dT_k, dT_k, &BUF_SLI->B_pr, b2sli, b2i01, FCOupr);
        } while (b2sli->nz_p || b2sli->nz_or || b2i01->nz_i01);
    }

    read_SLI(SD_ob->Tk, dT_k, &BUF_SLI->B_pr, b2sli, b2i01, FCOupr);

    OBR_inf_cbk(SD_ob, b2i01);

    if (b2sli->nz_p == 0 || b2sli->nz_or == 0) {
        printf("Error: b2sli->nz_p %d, b2sli->nz_or %d\n", b2sli->nz_p, b2sli->nz_or);
        if (SD[0]->p_PD && (BUF_SLI->n_p == 0)) {
            /* После готовности PD работать без SLI нельзя */
            stop_flag = 1;
        }
    }
  }
#ifdef _PKOOI_O1
  }
#endif

    return stop_flag;
}

/* Сохранение данных очередного кадра фильма с подыгрышем ЦИМИТ для Q10 */
int
nextKadrSaveQ10(int4cimit_t *int4cimit)
{
    sd_t *SD0 = SD[0], *SD1 = SD0;

    if (both_cam)
        SD1 = SD[1];
#ifdef _PKOOI_O1
    if (modeBOint4cimit && int4cimit_bo->flag_IK15 &&
            (void *)int4cimit_bo->pasp_kadr_spk != (void *)&SD[0]->Pasp_k) {
        memcpy(&SD[0]->Pasp_k, int4cimit_bo->pasp_kadr_spk, sizeof (SD[0]->Pasp_k));
        if (both_cam || int4cimit_bo->flag_UPK || int4cimit_bo->flag_FKP4)
            memcpy(&SD[1]->Pasp_k, int4cimit_bo->pasp_kadr_upk, sizeof (SD[1]->Pasp_k));
    }
#endif
    write_SIS(int4cimit->bBAO_V, ".");
    if (int4cimit->flag_SPK)
        SaveKadrQ10(SD0->Tip_inf, SD_ob->Nk, &SD0->Pasp_k, "./cimSPK", (short *)int4cimit->kadr_Q10_spk);
    if (int4cimit->flag_UPK)
        SaveKadrQ10(SD1->Tip_inf, SD_ob->Nk, &SD1->Pasp_k, "./cimUPK", (short *)int4cimit->kadr_Q10_upk);
    if (int4cimit->flag_FKP4)
        SaveKadrQ10(SD1->Tip_inf, SD_ob->Nk, &SD1->Pasp_k, "./cimFKP4", (short *)int4cimit->kadr_Q10_upk);

    return 0;
}

int kadrUPR(void);
void endUPR(void);

int
nextKadrBO(void)
{
    return kadrUPR();
}

int
nextKadrBOreFormIK15(void)
{
    return kadrUPR();
}

int
nextKadrFormIK15(void)
{
#ifdef _FORM_IK15
          if (SD_ob->p_vkl_po) {

#ifdef _PKOOI_O1
            if (modeBOint4cimit && int4cimit_bo->flag_IK15 &&
                    (void *)int4cimit_bo->pasp_kadr_spk != (void *)&SD[0]->Pasp_k) {

                memcpy(&SD[0]->Pasp_k, int4cimit_bo->pasp_kadr_spk, sizeof (SD[0]->Pasp_k));
                SD[0]->Tip_inf = SPK_TINF;
                if (both_cam || int4cimit_bo->flag_UPK || int4cimit_bo->flag_FKP4) {
                    memcpy(&SD[1]->Pasp_k, int4cimit_bo->pasp_kadr_upk, sizeof (SD[1]->Pasp_k));
                    SD[1]->Tip_inf = (int4cimit_bo->flag_UPK)? UPK_TINF: FKP4_TINF;
                }
                proc_Tk(SD_ob, kds2000(&SD[0]->Pasp_k.T_sev));
            }

          if (inp_kadr_type != INP_KADR_IK15 || modeBOint4cimit) {
#endif
            SD1->Nk = SD_ob->Nk;
            SD1->Tk = SD_ob->Tk;

            if (inp_kadr_type != INP_KADR_IK15) {
                read_SIS(SD_ob->Tk + dT_k, SIS_BAO_V, FCOupr);
            }

#ifdef _PKOOI_O1
            if (inp_kadr_type == INP_KADR_IK15) {
                /* Используем Mzbk, полученный при восстановлении */
                memcpy(Mzbk, &Bvix_1->Mzbk, Par_IK15->Szbk * Par_IK15->Bzbk);
            }
#endif

            F_IK15(SD1, SD_ob, Par_com[0], Par_com[1],
                BufX[0], BufX[1], b2sli, Par_IK15, M_VIX,
                Buf_M_VIX, Mzbk, kadr_IK15, SIS_BAO_V, Rab);
            OUT_TSTAMP("FPO", "SZH");

            /* Установка признаков имитации */
            ((IK_attr_t *)(kadr_IK15 + IK15_ATTR_BYTE))->Pim = 1;
            ((IK_attr_t *)(kadr_IK15 + IK15_ATTR_BYTE))->Pim_fon = 1;
            if (modeBOint4cimit)
                ((IK_attr_t *)(kadr_IK15 + IK15_ATTR_BYTE))->Pim_cimit = 1;

            Save_ik(SD1->Nk, kadr_IK15, Par_IK15->S, Par_IK15->B, SD1->save_dirIK15, "i15");
#ifdef _PKOOI_O1
          }
#endif
          }
#endif
    return 0;
}

int
buf_o1_cim2int4cim(int4cimit_t *int4cimit, char* data)
{
#ifdef _PKOOI_O1
    buf_o1_cim_t *buf_o1_cim;

    if (data)
        int4cimit->buf_o1_cim = data;
    buf_o1_cim = (buf_o1_cim_t *) int4cimit->buf_o1_cim;
    int4cimit->flag_IK15 = 1;
    int4cimit->flag_SPK = buf_o1_cim->flag_SPK;
    int4cimit->flag_UPK = buf_o1_cim->flag_UPK;
    int4cimit->flag_FKP4 = buf_o1_cim->flag_FKP4;

    memcpy(int4cimit->b2sli, &buf_o1_cim->b2sli, sizeof (b2sli_t));
    memcpy(int4cimit->bBAO_V, &buf_o1_cim->SIS_BAO_V, sizeof (sis_bao_v_t));
    memcpy(&Bvix_1->Mzbk, &buf_o1_cim->Mzbk, Par_IK15->Szbk * Par_IK15->Bzbk);
#ifdef _ZLIB_
    if (int4cimit->flag_SPK) {
        uncompress_kadr(buf_o1_cim->zX, buf_o1_cim->sz0_zX,
            int4cimit->kadr_Q10_spk, sizeof (short) * Nx_max * Ny_max);
        memcpy(int4cimit->pasp_kadr_spk, &buf_o1_cim->Pasp_k[0], sizeof (pasport_k_t));
	    memcpy(int4cimit->par_vos_spk, &buf_o1_cim->par_k_neobr[0].Par_vos, sizeof (Par_vos_t) * Npol_max);
        memcpy(&Bvix_3->out_vosst_k.par_BSI[0], &buf_o1_cim->par_BSI[0], sizeof (par_BSI_t));
    }
    if (int4cimit->flag_UPK || int4cimit->flag_FKP4) {
        uncompress_kadr(buf_o1_cim->zX + buf_o1_cim->sz0_zX, buf_o1_cim->sz1_zX,
            int4cimit->kadr_Q10_upk, sizeof (short) * Nx_max * Ny_upk);
        memcpy(int4cimit->pasp_kadr_upk, &buf_o1_cim->Pasp_k[1], sizeof (pasport_k_t));
	    memcpy(int4cimit->par_vos_upk, &buf_o1_cim->par_k_neobr[1].Par_vos, sizeof (Par_vos_t) * Npol_max);
        memcpy(&Bvix_3->out_vosst_k.par_BSI[1], &buf_o1_cim->par_BSI[1], sizeof (par_BSI_t));
    }
#endif
#endif
    return 0;
}

void
finiBO_IK15orQ10(void)
{
    endUPR();
}

void
incKadrCnt(void)
{
	if (modeBOint4cimit) {
        SD_ob->Nk++;
		Form_str_Nk(SD_ob);
        memcpy(SD[0]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
        if (both_cam)
            memcpy(SD[1]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
#ifdef _PKOOI_O1
		if (inp_kadr_type == INP_KADR_IK15)
			SD1->Nk = SD_ob->Nk;
#endif
	}
}
void decKadrCnt(void)
{
	if (modeBOint4cimit) {
        SD_ob->Nk--;
		Form_str_Nk(SD_ob);
        memcpy(SD[0]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
        if (both_cam)
            memcpy(SD[1]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
#ifdef _PKOOI_O1
		if (inp_kadr_type == INP_KADR_IK15)
			SD1->Nk = SD_ob->Nk;
#endif
	}
}

void nthKadrCnt(int n)
{
	if (modeBOint4cimit) {
        SD_ob->Nk = n;
		Form_str_Nk(SD_ob);
        memcpy(SD[0]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
        if (both_cam)
            memcpy(SD[1]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
#ifdef _PKOOI_O1
		if (inp_kadr_type == INP_KADR_IK15)
			SD1->Nk = SD_ob->Nk;
#endif
	}
}

#endif /* _MultiCore */


int
kadrUPR(void)
{
#ifndef _MultiCore
    ext_proc_t *ext_proc = (ext_proc_t *)Data4view_proc;
#endif
#ifndef _MultiCore
#ifdef _PO_ENABLED
    int i;
    int i_fr;
#endif
#endif
    int ic, ret = 1, bugs = 0;
    DEF_TSTAMP();

    while (1) {
      /* Для каждой камеры, получение входных данных */
      for (ic = 0; ic < (both_cam + 1); ic++) {

      N_fr_max = (SD[ic]->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

#ifdef _PKOOI_O1
      if (inp_kadr_type == INP_KADR_IK15) {
        /* По фильму ИК-15 */
        if (!modeBOint4cimit && ic == 0)
            nextKadrVosst();

        if (ic == 0) {
            memcpy(b2sli, &Bvix_2->b2sli, sizeof (b2sli_t));
            memcpy(SIS_BAO_V, &Bvix_2->SIS_BAO_V, sizeof (sis_bao_v_t));
        }
      }
#endif

#ifdef _PKOOI_O1
      if (inp_kadr_type == INP_KADR_IK8) {
        /* По фильму ИК-8 */
        if (!modeBOint4cimit && ic == 0)
            nextKadrVosst();
        if (ic == 0) {
          //  memcpy(b2sli, &Bvix_2->b2sli, sizeof (b2sli_t));
            memcpy(SIS_BAO_V, &Bvix_2->SIS_BAO_V, sizeof (sis_bao_v_t));
        }
      }
#endif //_PKOOI_O1

#ifdef _PO_ENABLED
#ifndef _MultiCore
        if ((!SD_ob->p_vkl_po) || (SD[ic]->p_PD_from_file && !SD[ic]->p_PD))
            parX = NULL;
        else {

        /* Моделирование изменения растра УПК */
        if (ic == 1 && SD[ic]->rastrUPKizm) {
            if (SD_ob->p_vkl_po) {
                if (BM_PO_calc(Num_BM, FKP4_TINF, proc_kadr[1],
        		        BM_PO_data[1], FPO_par->po_fkp4_obj, FPO_par->com_fkp4_obj, FPO_par->target_upk_obj,
        		        Fon[1], X[1], X1[1], Xp[1], Y[1], can[1], PD[1])) {
                    printf("Error: BM_PO_calc() returned nonzero!\n");
                    EXIT_SIT(-1);
                }
            }
            printf("Reset BM_PO to FKP4!\n");
            N_fr_max = MAX_FRAGM_FKP4;
            SD[1]->rastrUPKizm = 0;
            for (i = 0; i < Num_BM; i++) {
                BM_PO_data[ic][i].rastrUPKizm = 1;
            }
        }

#ifdef _IMIT_SBOI
	    UPR_imit_sb(SD_ob->Nk , SD[ic]->Tip_inf,  &SD[ic]->P_sboi, BufX[ic], b2sli, 0);
#endif

        for (i = 0; i < Num_BM; i++) {
            int nx, ny, pixs_joinFon;

            nx = proc_kadr[ic]->BM_cb[i].Par_com->par_kadr.nx;
            ny = proc_kadr[ic]->BM_cb[i].Par_com->par_kadr.ny;
            pixs_joinFon = sizeof (joinFon_t) / sizeof (short);
			sz_frBM = (BM_PO_data[ic][i].Ny_range * nx +
                ((i > 0) + (i < Num_BM - 1)) * pixs_joinFon);
            for (i_fr = 0; i_fr < N_fr_max; i_fr++) {
				X_fr = proc_kadr[ic]->BM_cb[i].X + i_fr * sz_frBM;
				BufX_fr = BufX[ic] + i_fr * ny * nx + BM_PO_data[ic][i].beg_y_range * nx -
					 (i > 0) * pixs_joinFon;
                memcpy(X_fr, BufX_fr, sizeof (short) * sz_frBM);
		WriteKadrQ10_fr(&BM_PO_data[ic][i], NULL, "./film_X/", X_fr +  (i > 0) * pixs_joinFon, i_fr);
            }
		  }
          parX = BufX[ic];
        }
#ifdef _PKOOI_O1
            if (ic == 0 && SD_ob->p_vkl_po) {
                WriteKadrQ10(BM_PO_data[0], NULL, "./IK15_q10/", X[0]);
                write_SLI("./IK15_q10/", b2sli);
            }
#endif
#else
            parX = NULL;
#endif
#ifdef _PKOOI_O1
      if (inp_kadr_type != INP_KADR_IK15)
#endif
#ifndef _MultiCore
      if (!modeBOint4cimit)
#endif
        nach_vosst_k(SD_ob, SD[ic], Par_com[ic], FPO_par->com_spk_obj, &stop_flag, FCOupr, ic,
			(ic == 0)? Gupr->last_path: Gupr->last_path2, (ic == 0)? &kadr_sample: &kadr_sample2,
			(!Gupr->p_dcim)? NULL : (ic == 0)? Gupr->last_dcim: Gupr->last_dcim2, parX,
#ifndef _MultiCore
            s1_fileinfo + 2
#else
            NULL
#endif
            );
#else
#ifdef _PKOOI_O1
      if (inp_kadr_type != INP_KADR_IK15)
#endif
        nach_vosst_k(SD[ic], Par_com[ic], Par_com_spk_obj, &stop_flag, FCOupr, ic,
			(ic == 0)? Gupr->last_path: Gupr->last_path2, &kadr_sample, NULL, NULL,
#ifndef _MultiCore
            s1_fileinfo + 2
#else
            NULL
#endif
            );
#endif
#ifndef _MultiCore
      if ((!modeBOint4cimit) || (!film_flag)
#ifdef _PKOOI_O1
          || (film_flag && (inp_kadr_type == INP_KADR_IK15))
#endif
          )
#endif

        if (ic == 0 && stop_flag)
            break;
#ifndef _MultiCore
      if (ic == 1 && stop_flag) {
          printf("Error: there are no cam2 kadrs\n");
          break;
      } /* ic == 1 */
#endif /* _MultiCore */
      }

      /* Контроль завершения обработки кадров */
      if (ic < (both_cam + 1))
          break;

#ifdef _PKOOI_O1
      if (inp_kadr_type == INP_KADR_IK15)
          SD[0]->Pasp_k = SD1->Pasp_k_spk;
#endif
      proc_Tk(SD_ob, kds2000(&SD[0]->Pasp_k.T_sev));

#ifdef _PKOOI_O1
      if (inp_kadr_type != INP_KADR_IK15) {
#endif
#ifdef _PKOOI_O1
      if (inp_kadr_type != INP_KADR_IK8) {
#endif
#ifndef _MultiCore
    if (!modeBOint4cimit) {
#endif
      if (BUF_SLI->B_pr.off_p_sm == 0) {
          /* Пропуск СЛИ вплоть до текущего кадра */
          do {
              read_SLI(SD_ob->Tk - dT_k, dT_k, &BUF_SLI->B_pr, b2sli, b2i01, FCOupr);
#ifdef _IMIT_SBOI
              /* Сохранение СЛИ с имитацией сбоев для использования при проверках на БСО */
              write_SLI("./SLI_sb/", b2sli);
#endif /**/
          } while (b2sli->nz_p || b2sli->nz_or || b2i01->nz_i01);
      }

        read_SLI(SD_ob->Tk, dT_k, &BUF_SLI->B_pr, b2sli, b2i01, FCOupr);

	    OBR_inf_cbk(SD_ob, b2i01);

#ifdef _IMIT_SBOI
	    UPR_imit_sb(SD_ob->Nk , SD[0]->Tip_inf,  &SD[0]->P_sboi, BufX[0], b2sli, 1);
        /* Сохранение СЛИ с имитацией сбоев для использования при проверках на БСО */
        write_SLI("./SLI_sb/", b2sli);
#endif /**/
      if (b2sli->nz_p == 0 || b2sli->nz_or == 0) {
          printf("Error: b2sli->nz_p %d, b2sli->nz_or %d\n", b2sli->nz_p, b2sli->nz_or);
          if (SD[0]->p_PD && (BUF_SLI->n_p == 0)) {
              /* После готовности PD работать без SLI нельзя */
              stop_flag = 1;
              break;
          }
      }
#ifndef _MultiCore
    }
#endif

#ifndef _MultiCore
#if defined _FORM_IK15 || defined _FORM_IK8
      if (SIS_BAO_V->Nsis == 0)
#endif
        if (SD[0]->Tip_inf == SPK_TINF)
            read_SIS(SD_ob->Tk, SIS_BAO_V, FCOupr);
#endif
#ifdef _PKOOI_O1
      }
#endif
#ifdef _PKOOI_O1
      }
#endif

        memset(D_pr, 0, sizeof (d_pr_t));

        D_pr->SHka = Mb->sli_vih.shk;
        D_pr->DLka = Mb->sli_vih.shk;
        D_pr->Rka = Mb->r_ka;
        D_pr->Nka = SD_ob->Nka;
//        D_pr->SHTnav = BUF_SLI->B_pr.Pasp_s.Par_KA.SHnav * M_PI / 180;
//        D_pr->DLTnav = BUF_SLI->B_pr.Pasp_s.Par_KA.DLnav * M_PI / 180;

#ifdef _CHECK_FACT_IZMER
        Check_fact_izmer(film_path, SD[0], BUF_SLI);
#endif

      /* Для каждой камеры, первичная обработка входных данных */
      for (ic = 0; ic < (both_cam + 1); ic++) {

        N_fr_max = (SD[ic]->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

#ifdef _PO_ENABLED

    if (SD_ob->p_vkl_po) {
        /* Задана первичная обработка */
#ifndef _MultiCore
      if (SD_ob->Nk > nk1)
        WriteKadrQ10(BM_PO_data[ic], &SD[ic]->Pasp_k_prev, "./FilmX0/", X[ic]);
#endif

#ifdef _KZ_SDV_KDR
      if (SD_ob->Nk > nk1) {
        KZ_sdv_kdr(film_path, SD[ic], Par_com[ic], Par_po[ic]->Ns, X[ic], NULL);

        /* Фиксация фильма контрольной задачи компенсации сдвигов */
        WriteKadrQ10(BM_PO_data[ic], &SD[ic]->Pasp_k_prev, "./FilmX_KZ_SDV/", X[ic]);
      }
#endif

#ifndef _MultiCore
        if (Gupr->p_dcim && SD_ob->Nk > nk1)
            WriteKadrQ10(BM_PO_data[ic], &SD[ic]->Pasp_k_prev, "./FilmX_dcim/", X[ic]);
#endif
		/*---------------------------------------------*/

        GET_TSTAMP();

#ifndef _MultiCore

#ifdef _IMIT_SBOI
		if (SD[ic]->Tip_inf == SPK_TINF) {
            for (i = 0; i < Num_BM; i++) {
                memcpy(BM_PO_data[ic][i].P_sb_po.P_no_fr,
                    SD[ic]->P_sboi.P1 + BM_PO_data[ic][i].beg_y_range - (i > 0) * NUM_STR_dopFON,
                    sizeof (BM_PO_data[ic][i].P_sb_po.P_no_fr));
                BM_PO_data[ic][i].P_sb_po.P_no_kadr =  SD[ic]->P_sboi.P2;
            }
//	        memcpy(SD[ic]->P_sb_to.P_no_fr, SD[ic]->P_sboi.P1, sizeof (SD[ic]->P_sb_to.P_no_fr));
		}
		else {
            for (i = 0; i < Num_BM; i++) {
                memcpy(BM_PO_data[ic][i].P_sb_po.P_no_fr,
                    SD[ic]->P_sboi.P3 + BM_PO_data[ic][i].beg_y_range - ( i > 0) * NUM_STR_dopFON,
                    sizeof (BM_PO_data[ic][i].P_sb_po.P_no_fr));
                BM_PO_data[ic][i].P_sb_po.P_no_kadr =  SD[ic]->P_sboi.P4;
            }
//	        memcpy(SD[ic]->P_sb_to.P_no_fr, SD[ic]->P_sboi.P3, sizeof (SD[ic]->P_sb_to.P_no_fr));
		}
#endif

        /* Моделирование взаимодействия с ВМ ПО */
        for (i = 0; i < Num_BM; i++) {
            memcpy(buf_so_to[ic][i], &(BM_PO_data[ic][i].buf_so_to), sizeof (buf_so_to_t));
        }
#ifdef _FonDBG
        /* Чтение отладочной карты фона */
        if (BM_PO_data[ic][i].n_s >= Par_po[ic]->Ns)
            ReadKadrQ10(SD[ic], "", "./Res_1BM/filmFon",
            (ic == 0)? kadr_sample: kadr_sample2, FonDBG);
#endif

#ifdef _MT_ENABLED
#ifdef LINUX
      if (proc_kadr[ic]->BM_cb[0].tid == 0)
#endif
        BM_PO_threads_init(proc_kadr[ic]);
#endif /* _MT_ENABLED */
        for (i = 0; i < Num_BM; i++) {
#ifdef _MT_ENABLED
            MUTEX_UNLOCK(proc_kadr[ic]->BM_cb[i].kadr_mutex);
#else
            BM_PO_processing(&proc_kadr[ic]->BM_cb[i]);
#endif /* _MT_ENABLED */
        }
#ifdef _MT_ENABLED
        MUTEX_LOCK(proc_kadr[ic]->mt_ctrl.main_mutex);
#ifndef LINUX
        for (i = 0; i < Num_BM; i++) {
            proc_kadr[ic]->BM_cb[i].tid = 0;
            MUTEX_FINI(proc_kadr[ic]->BM_cb[i].kadr_mutex);
        }
        MUTEX_FINI(proc_kadr[ic]->mt_ctrl.main_mutex);
        MUTEX_FINI(proc_kadr[ic]->mt_ctrl.nendkadr_mutex);
#endif
#endif /* _MT_ENABLED */

        if (ic == 1 && buf_so_to[ic][0]->rastrUPKizm) {
            SD[1]->Tip_inf = FKP4_TINF;

            init_par_tip(SD[1]->Tip_inf, FPO_par, Par_com[1], Par_target[1],
                Par_to[1], Par_po[1]
#ifndef _WITHOUT_FK
                ,Par_fk[1]
#endif
            );
            SD[1]->pbx_to = 0;
            printf("Reset TO to FKP4!\n");
        }

        so_to_conv(SD_ob->Tk_prev2, Num_BM, N_fr_max, Par_po[ic], Par_com[ic],
            &buf_so_to[ic][0], R1[ic], H[ic],
#ifdef _PKOOI_O2
            NULL, NULL
#endif
#ifdef _RASTR
            SD[ic]->bij,
			SD[ic]->D3, 
			Par_target[ic],
#endif
	        &SD[ic]->P_sb_to);

        SD[ic]->P_sb_to.P_b_sli = BUF_SLI->p_no_sli;
        SD[ic]->P_sb_to.P_no_rez2 = BUF_SLI->p_no_sli;
//        Print_R1_ml(SD[ic], R1[ic]);

#endif /* _MultiCore */

        OUT_TSTAMP("FPO", "PO ");

        timeRead(&stamps[(SD_ob->Nk + 1) % MAX_STAMPS]);
        dt_mlsec = DT_MLS(&stamps[(SD_ob->Nk + 1) % MAX_STAMPS], &stamps[(SD_ob->Nk) % MAX_STAMPS]);
//        printf("PO for kadr %s time %d mlsec\n", SD[ic]->str_Nk, dt_mlsec);
        t_po = (double)dt_mlsec / 1000;

        if (SD[ic]->p_PD == 0) {
            if (BM_PO_data[ic][0].n_s == Par_po[ic]->Ns) {
                SD[ic]->p_PD = 1;
#ifndef _MultiCore
                if (SD[ic]->p_PD_from_file) {
                    /* Чтение карты структурной помехи */
                    ReadKadrQ10(SD[ic], Gupr->last_path, "./PD",
                        (ic == 0)? kadr_sample: kadr_sample2, PD[ic]);
                } else {
#ifdef _FORM_IK15
			        CHK_MK_DIR("./PD", "output PD");
#endif
                    /* Отладочная запись карты структурной помехи в файл */
                    WriteKadrQ10_fr(BM_PO_data[ic], &SD[ic]->Pasp_k_prev, "./PD", PD[ic], 0);
                }
#endif
            }
        }

//        if (Num_BM == 1)
//            Print_Mtot_KZ(SD[ic], R1[ic]->n_r, proc_kadr->BM_cb[0].Mtot);

//        Print_R1_KZ(Par_po[ic]->Nzd, SD[ic], R1[ic]);

#ifndef _MultiCore
        if (SD[ic]->fout_ctrl.OUT_PO) {
			for (i = 0; i < Num_BM; i++) {
                Print_SDV_PO(&BM_PO_data[ic][i], SD[ic]->name_ext, Par_com[ic]);
				Print_H_PO(&BM_PO_data[ic][i], Par_com[ic]->par_kadr.Nzo, SD[ic]->name_ext);
				Print_R1_PO(&BM_PO_data[ic][i], SD[ic]->name_ext);
			}
        }
#endif

#ifndef _WITHOUT_FK
//        if (SD_ob->buf_upr_UPK_p2.sostSZK) {
#ifndef _MultiCore
        	fk_so_to_merge(Num_BM, SD_ob, SD[ic], Par_fk[ic],
        		&buf_so_to[ic][0], X_f[ic], Y_f[ic]);
#endif
            UPR_FK(SD_ob, SD[ic], Par_com[ic], Par_fk[ic], X_f[ic], Y_f[ic], Rab);
            OUT_TSTAMP("FPO", "FK ");
//        }
#endif

    /* Не задана первичная обработка */
    } else {
#ifndef _PKOOI_O1

        Form_R_file(Par_po[ic], inR1dir[ic], R1[ic], H[ic],
            &SD[ic]->P_sb_to, SD[ic]->bij, SD[ic]->str_Nk, &stop_flag);

#endif
    }
#endif /* _PO_ENABLED */

    if (ic == 1 && !SD_ob->p_vkl_po) {
        if (SD[ic]->rastrUPKizm) {
            if (SD[ic]->rastrUPKizm < 3) {
                SD[ic]->rastrUPKizm++;
            } else {
                SD[ic]->rastrUPKizm = 0;
                SD[1]->Tip_inf = FKP4_TINF;

                init_par_tip(SD[1]->Tip_inf, FPO_par, Par_com[1], Par_target[1],
                    Par_to[1], Par_po[1]
#ifndef _WITHOUT_FK
                    ,Par_fk[1]
#endif
                );
                SD[1]->pbx_to = 0;
                printf("Reset TO to FKP4!\n");
            }
        }
    }


#ifdef _FK_BAO
        FK_BAO_ParOtUVP->ParPeredan = 0;

    if (SD[ic]->Tip_inf == SPK_TINF &&
#ifndef _MultiCore
    		SD_ob->p_vkl_po &&
#endif
    		SD[ic]->Pasp_k_prev.T_sev.Y != 0 &&
            (!SD[ic]->Pasp_k_prev.P_SZK || MemStruPtr->ePriznakBlochRasch)
    		) {
        FK_BAO_ParOtUVP->PriznakCamerEn = eFK_BAO_SHPK;
//        memcpy(Psb_fr_SPK, SD[0]->P_sb_to.P_no_fr, Ny_max);
        if (SD_ob->buf_cbk_fk_bao.A1 && SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_s)
            FK_BAO_ParOtUVP->PriznakKadraEn = eFK_BAO_Tabl;
        else if (SD_ob->buf_cbk_fk_bao.A1 && SD_ob->buf_cbk_fk_bao.p_fk_bao_s)
            FK_BAO_ParOtUVP->PriznakKadraEn = eFK_BAO_Temn;
        else
            FK_BAO_ParOtUVP->PriznakKadraEn = eFK_BAO_Obych;

	    FK_BAO_Nadzor(
			FK_BAO_ParOtUVP,
			FK_BAO_MemPtr,
            FK_BAO_VP,
            (unsigned short *)BufX[ic],
            Psb_fr_SPK,
            Par_target[ic],
            UsrTemKadrPtr,
            NastrPar);

        OUT_TSTAMP("FPO", "FKB");

        if (FK_BAO_ParOtUVP->SostFK.FK_Vypolnen)
            PrintRezFK_BAO(FK_BAO_ParOtUVP);
    }

    if (SD[ic]->Tip_inf == UPK_TINF &&
#ifndef _MultiCore
    		SD_ob->p_vkl_po &&
#endif
    		SD[ic]->Pasp_k_prev.T_sev.Y != 0 &&
            (!SD[ic]->Pasp_k_prev.P_SZK || MemStruPtr->ePriznakBlochRasch)
    		) {

        FK_BAO_ParOtUVPupk->ParPeredan = 0;

        FK_BAO_ParOtUVPupk->PriznakCamerEn = eFK_BAO_UPK;
//        memcpy(Psb_fr_SPK, SD[0]->P_sb_to.P_no_fr, Ny_max);
        if (SD_ob->buf_cbk_fk_bao.A2 && SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_u)
            FK_BAO_ParOtUVPupk->PriznakKadraEn = eFK_BAO_Tabl;
        else if (SD_ob->buf_cbk_fk_bao.A2 && SD_ob->buf_cbk_fk_bao.p_fk_bao_u)
            FK_BAO_ParOtUVPupk->PriznakKadraEn = eFK_BAO_Temn;
        else
            FK_BAO_ParOtUVPupk->PriznakKadraEn = eFK_BAO_Obych;

	    FK_BAO_Nadzor(
			FK_BAO_ParOtUVPupk,
			FK_BAO_MemPtr_upk,
            FK_BAO_VPupk,
            (unsigned short*)BufX[ic],
            Psb_fr_SPK,
            Par_target[ic],
            UsrTemKadrPtr_upk,
            NastrPar);

        OUT_TSTAMP("FPO", "FKB");

        if (FK_BAO_ParOtUVPupk->SostFK.FK_Vypolnen)
            PrintRezFK_BAO(FK_BAO_ParOtUVPupk);
    }

#endif

#ifndef _PO_ENABLED
#ifdef _PKOOI_O1
        memcpy(R1[ic],
            (SD[ic]->Tip_inf == SPK_TINF)? &Bvix_2->R1s: &Bvix_2->R1u,
            sizeof (R1_t));
        memcpy(H[ic],
            (SD[ic]->Tip_inf == SPK_TINF)? &Bvix_2->Hs: &Bvix_2->Hu,
            sizeof (H_t));
        if (SD[ic]->fout_ctrl.R_file)
            Form_R_file(Par_po[ic], outR1dir[ic], R1[ic], H[ic], &SD[ic]->P_sb_to, SD[ic]->bij, SD[ic]->str_Nk, NULL);
#else

        /* При отключенной первичной обработке чтение R1 из файла */
        Form_R_file(Par_po[ic], inR1dir[ic], R1[ic], H[ic], &SD[ic]->P_sb_to, SD[ic]->bij, SD[ic]->str_Nk, &stop_flag);

        /* Действительный выход будет по исчерпанию фильма, а не файлов R1 */
        if (stop_flag) {
            break;
            stop_flag = 0;
            R1[ic]->n_r = 0;
        }

#endif
#endif

        /* Ограничение области обработки R1 до заданного фрагмента*/
//        if (Par_po[ic]->p_fr)
//            CutR1(R1[ic], Par_po[ic]->sm_str, Par_po[ic]->sm_ots,
//                Par_po[ic]->n_str, Par_po[ic]->n_ots);

#ifdef _PO_ENABLED
        if (SD[ic]->fout_ctrl.R_file && SD_ob->p_vkl_po)
            Form_R_file(NULL, outR1dir[ic], R1[ic], H[ic],
                &SD[ic]->P_sb_to, SD[ic]->bij, SD[ic]->str_Nk, NULL);
#endif

#ifdef DBG_CUT_R1
        /* Запись модифицированного R1 в файл */
        if (SD[ic]->fout_ctrl.R_file)
            Form_R_file(outR1dir[ic], R1[ic], NULL, &SD[ic]->P_sb_to, SD[ic]->bij, SD[ic]->str_Nk, NULL);
#endif

#ifdef _R1_UPDATE
        memcpy(Rab_R1_UPDATE[ic], R1[ic], sizeof (R1_t));
        R1_upd(Rab_R1_UPDATE[ic], SD_ob->Nk);
        R1_sort(R1[ic], Rab_R1_UPDATE[ic], Rab_R1_UPDATE_len);
        /* Запись модифицированного R1 в файл */
//        Form_R_file(outR1upd_dir, R1[ic], SD[ic]->str_Nk, NULL);
#endif

      if (SD[ic]->Tip_inf != FKP4_TINF && (SD_ob->buf_upr_UPK_p2.sostSZK)) {
        bugs = R1_check_order(R1[ic], R1[ic]->n_r);

        if (bugs) {
            printf("Error: %d out of order bugs for R1\n", bugs);
        }
#if defined _MT_ENABLED && !defined _MultiCore
      } else if (SD_ob->p_vkl_po && buf_so_to[ic][0]->Tip_inf == FKP4_TINF && Num_BM > 1) {
        for (i = 0; i < Num_BM; i++) {
            printf("BM%d wait_cnt: %d %d %d %d %d %d %d %d\n", i,
                BM_PO_data[ic][i].wait_cnt[0], BM_PO_data[ic][i].wait_cnt[1], BM_PO_data[ic][i].wait_cnt[2], BM_PO_data[ic][i].wait_cnt[3],
                BM_PO_data[ic][i].wait_cnt[4], BM_PO_data[ic][i].wait_cnt[5], BM_PO_data[ic][i].wait_cnt[6], BM_PO_data[ic][i].wait_cnt[7]);
        }
#endif
      }
      }

        GET_TSTAMP();

        UPR_SLI(SD_ob,
            FPO_par->com_spk_obj,
            FPO_par->com_upk_obj,
            Par_sli, b2sli, BUF_SLI, Mb);
        OUT_TSTAMP("FPO", "SLI");
        if (BUF_SLI->p_no_sli) {
            printf("Note: p_no_sli, P %d, OR %d, SM %d\n",
                BUF_SLI->zp_p, BUF_SLI->zp_or, BUF_SLI->zp_sm);
        }
 //       Print_Mb(SD_ob, Mb, b2sli);
        Print_Mb_new(SD_ob, Mb);

#ifndef _MultiCore
#ifdef _PO_ENABLED
    if (SD_ob->p_vkl_po) {
      for (ic = 0; ic < (both_cam + 1); ic++)
        for (i = 0; i < Num_BM; i++) {
            Form_buf_to_so(SD_ob, SD[ic], buf_to_so[ic][i], i + 1, Mb);
            buf_to_so[ic][i]->p_no_sli = BUF_SLI->p_no_sli;
#ifndef _LOC_joinFon
            Fon2buf_to_so(buf_to_so[ic][i],
            (i > 0) && !buf_so_to[ic][i - 1]->P_no_so_to && !buf_so_to[ic][i - 1]->p_no_endFon?
#ifndef _ZLIB_
                &(buf_so_to[ic][i - 1]->endFon): NULL,
#else
                &(buf_so_to[ic][i - 1]->z_endFon): NULL,
#endif
            (i < Num_BM - 1) && !buf_so_to[ic][i + 1]->P_no_so_to && !buf_so_to[ic][i + 1]->p_no_startFon?
#ifndef _ZLIB_
                &(buf_so_to[ic][i + 1]->startFon): NULL);
#else
                &(buf_so_to[ic][i + 1]->z_startFon): NULL);
#endif
            buf_to_so[ic][i]->p_no_topFon = 0;
            buf_to_so[ic][i]->p_no_bottomFon = 0;
#endif

#ifdef PR_STROB_EXP
            Prognos_strob(SD[ic], Par_com[ic], Par_to[ic], CAT_tr[ic], &buf_to_so[ic][i]->Strobs);
#endif
            memcpy(&(BM_PO_data[ic][i].buf_to_so), buf_to_so[ic][i], sizeof (buf_to_so_t));
        }
    }
#endif
#endif

      /* Для каждой камеры, вторичная обработка входных данных */
      for (ic = 0; ic < (both_cam + 1); ic++) {

        GET_TSTAMP();
#ifdef _BAO_PI2
        UPR_sr_sdv(SD[ic], Par_com[ic], Par_po[ic], BUF_SLI, Mb);
#else
        UPR_sr_sdv(SD_ob, SD[ic], Par_com[ic], FPO_par->com_fkp4_obj, BUF_SLI, Mb);
#endif
        OUT_TSTAMP("FPO", "SDV");

		if (BUF_SLI->n_p > 0 && BUF_SLI->n_or > 0)
            /* Условие определенности данных для печати */
            Print_sr_SDV(SD[ic], Par_com[ic]);

        timeRead(&stamp2[0]);
        GET_TSTAMP();

//        sprintf(SD[ic]->str_Nk, "%d", SD_ob->Nk);

        UPR_TR(SD_ob, SD[ic], Par_to[ic], CAT_B[ic], CAT_B_pix[ic],
            R1[ic], H[ic], CAT_tr[ic], CAT_tr[0],
            U10[ic], D_pr, Q_per, Par_com[ic], FPO_par->com_spk_obj, Par_target[ic],
			Mb, Par_gospr, KJV, Par_JV_z,
#ifdef _PKOOI_O2
			NULL, NULL, NULL, NULL,
#endif
            BUF_SLI, BUF_BAO_V, Rab);

        OUT_TSTAMP("FPO", "TR ");

        FIX_TSTAT(stamp2, dt_mlsec, to_dt[0], SD_ob->Nk);

        t_tr = (double)dt_mlsec / 1000;

        Print_H(SD[ic], H[ic], Par_com[ic]->par_kadr.Nzo, Par_com[ic]->par_kadr.Nzs);

//        Print_U10_Nevyazki(SD[ic], U10[ic]);
        if (SD[ic]->Tip_inf != FKP4_TINF)
			Print_allU10(SD[ic], Par_com[ic], U10[ic], 0);

        if (CAT_B[ic]->N_b != 0) {
//            Print_CAT_B(SD[ic], CAT_B[ic], CAT_B_pix[ic], D_pr);
            Print_CAT_B_ml(SD_ob, SD[ic], CAT_B[ic], CAT_B_pix[ic]);
            D_pr->Ncat_b = 0;
        }

//        Form_B_file("out_B", CAT_B[ic], SD_ob->Nk);

        if (both_cam && ic == 1) {
            GET_TSTAMP();
			UPR_Q_per(SD_ob, SD[1], Par_per, Par_com[0], FPO_par->com_upk_obj/*Par_com[1]*/, Par_to[0],
				CAT_B_pix[0], CAT_tr[0], CAT_tr[1],
				Q_per, K1M, Rab);
            OUT_TSTAMP("FPO", "UPR_UPK");
            Print_i16(SD_ob, FPO_par->com_upk_obj);
        }

		if (ic == both_cam) {
			UPR_id(Par_com[0], FPO_par->com_upk_obj, SD_ob, CAT_Bprit[0], CAT_Bprit[1],
				CAT_B_pix[0], CAT_B_pix[1],	CAT_B[0], CAT_B[1],	CAT_B_ob);
            OUT_TSTAMP("FPO", "ID");
			if (CAT_B_ob->N_b != 0) {
				Print_CAT_B_ml_ob(SD_ob, CAT_B_ob);
				D_pr->Ncat_b = 0;
			}

            timeRead(&stamp2[0]);
            GET_TSTAMP();

            OPR_PAR(SD_ob, Par_op, Par_gospr, M32, BUF_SLI, CAT_B_ob);
            OUT_TSTAMP("FPO", "OP ");

        if (SD[0]->Tip_inf == SPK_TINF && SD[0]->P_sb_to.P_new_fon_po == 0) {
            /* Допускается НГЦ только для ШПК */
            UPR_ngc(Par_ngc[0], Par_com[0], SD_ob, BUF_SLI,
                M32, U10[0], K1M, Nisk, Mb, Rab);
            OUT_TSTAMP("FPO", "NGC");

            UPR_OP_ngc(Par_ngc[0], Par_op, Par_com[0], Par_gospr, Nisk, BUF_SLI,
                SD_ob, M32, BCO, K1M, Mb, Rab);
            OUT_TSTAMP("FPO", "OPG");

            Print_K1M(SD[0], Par_com[0]->par_kadr.Nzo * Par_com[0]->par_kadr.Nzs, Par_ngc[0]->K12, K1M);
        }

        if (SD[0]->Tip_inf == SPK_TINF) {

			Print_CAT_tr_KJV(SD[ic], KJV);
			UPR_JV(SD_ob, BUF_SLI, KJV, Par_JV_z, Par_op, SIS_BAO_V, KJV_N, BUF_BAO_V, M33, Rab);

            OUT_TSTAMP("FPO", "JV ");
        }

			UPR_dost(Par_dost, M32, M33);

            stat_M32(&SD_ob->stat_obn, M32);
            collect_M32(M32, buf_m32);

            if (M33->attr.Ncel)
                Print_M33(SD_ob, M33, count_nk_cel2++);
            stat_M33(&SD_ob->stat_obn, M33);
        }

        FIX_TSTAT(stamp2, dt_mlsec, to_dt[1], SD_ob->Nk);

#ifdef _MultiCore
#ifdef PER_KADR_M32_VALIDATION
        compare_rez_M32_ret =
            compare_rez_M32(buf_m32_vld, buf_m32, SD_ob->Nk);
        if (compare_rez_M32_ret != 0) {
            /* Точка останова при несовпадении М32 */
            break_on_m32_invalid();
        }
#endif
#endif

#ifdef _PKOOI_O2
        if (SD_ob->p_vkl_po) {
            /* Контроль по результатам первичной обработки восстановленного кадра */
            UPR_contr_PO(SD2kbo, Par_contr_PO,
                Bvix_2, Bvix_3, BufR1s, BufR1u,
                R1[0], R1[1]);
        } else {
            SD2kbo->p_spo = 1;

            /* Контроль по результатам траеторной обработки, адекватной СПО-БО */
            UPR_contr_TR(SD2kbo, Par_contr_TR, Par_contr_OP,
                Bvix_2, M32, M33);

            UPR_contr_OP(SD2kbo, Par_contr_OP, Bvix_2,
                BufM32b, M32);

            /* Имитация вызова объединения каналов: основного и аналогичного бортовому*/
            SD2->Pbort = 1;
            SD2->Posn = 1;
            UPR_comb_IN0(SD2, Par_comb_IN, M32, BufM32b,
                M33, &Bvix_2->M33, BZ_os, BZ_b, M32_rez, M33_rez);
        }
#endif

#if !defined _WITHOUT_FVI && !defined _PKOOI_O2
        if (ic == both_cam) {
#ifdef _IMIT_SBOI_IK
	        Imit_sb0i_IK8_IK15(SD_ob, Par_com[0], M32, M33, R1[0], (both_cam)? R1[1]: NULL);
#endif
            UPR_FVI(SD_ob, SD[0], SD[1], BUF_SLI, M32, M33,
                R1[0], (both_cam)? R1[1]: NULL,
                Nvi, NviG, NviJv, M_VIX, BUF_BSnv, BUF_BSnvBRTK, Rab);

            OUT_TSTAMP("FPO", "FVI");

#ifndef _MultiCore
            if (SD[ic]->fout_ctrl.M_VIX_file)
                Save2file(SD_ob->Nk, "./FVI/", "kdr0000.bin", (char *)M_VIX, sizeof (M_VIX_t));

			Print_Buf_zna4_sob(SD_ob->Nk, &SD_ob->Buf_zna4_sob, 0);
			Print_upr_UPK(SD_ob->Nk, &SD_ob->buf_upr_UPK,0);

#endif

#ifdef _FORM_IK15
          if (SD_ob->p_vkl_po && film_flag) {
#ifdef _PKOOI_O1
          if (inp_kadr_type != INP_KADR_IK15 || modeBOint4cimit) {
#endif
            SD1->Nk = SD_ob->Nk;
            SD1->Tk = SD_ob->Tk;

            if (inp_kadr_type != INP_KADR_IK15) {
                read_SIS(SD_ob->Tk + dT_k, SIS_BAO_V, FCOupr);
            }

#ifdef _PKOOI_O1
            if (inp_kadr_type == INP_KADR_IK15) {
                /* Используем Mzbk, полученный при восстановлении */
                memcpy(Mzbk, &Bvix_1->Mzbk, Par_IK15->Szbk * Par_IK15->Bzbk);
            }
#endif
		//if(SD_ob->Nk >= 1)
		//  Print_XL( Par_com[ic]->nx, Par_com[ic]->ny, BufX[0], SD_ob->Nk);
#ifdef _IMIT_SBOI_F_IK15
	    UPR_imit_sb(SD_ob->Nk , SD[0]->Tip_inf,  &SD1->P_sboi, BufX[0], b2sli, 1);
#endif
            F_IK15(SD1, SD_ob, Par_com[0], Par_com[1],
                BufX[0], BufX[1], b2sli,Par_IK15, M_VIX,
                Buf_M_VIX, Mzbk, kadr_IK15, SIS_BAO_V, Rab);
            OUT_TSTAMP("FPO", "SZH");

            if (SD1->p_sb_szhat) {
                /* Сигнал останова */
                stop_flag = 1;
                printf("Error: p_sb_szhat\n");
                break;
            }

            Save_ik(SD1->Nk, kadr_IK15, Par_IK15->S, Par_IK15->B, SD1->save_dirIK15, "i15");
#ifdef _PKOOI_O1
          }
#endif
          }
#endif

#ifdef _FORM_IK8
		 	SD1->Nk = SD_ob->Nk;
            SD1->Tk = SD_ob->Tk;

		    F_IK8(SD1, Par_IK8, M_VIX, kadr_IK8);

            Save_ik(SD1->Nk, kadr_IK8, Par_IK8->n_strok, Par_IK8->L_str, SD1->save_dirIK8, "i8");
#endif

        }
#endif

        FIX_TSTAT(stamps + (SD_ob->Nk) % MAX_STAMPS, dt_mlsec, dt_all, SD_ob->Nk);
        /* Зацикливание буфера отметок времени */
        if ((SD_ob->Nk) % MAX_STAMPS == (MAX_STAMPS - 1))
            stamps[0] = stamps[MAX_STAMPS];

#ifdef DBL_DEBUG
        /* Чтобы при контроле не реагировать на различия времен */
        dt_mlsec = 55;
#endif
      if (ic == 0)
        printf("Kadr %s n_r %d, N_tr %d/%d/%d, N_b %d, N_b_ob %d: for %d mlsec,"
            " Od(c2/bo)/Gr(lt)/Sgr(lt) %d(%d/%d)/%d(%d)/%d(%d)\n",
            SD[ic]->str_Nk, R1[ic]->n_r,
            CAT_tr[ic]->N_tr, CAT_tr[ic]->N_tr_s, SD[ic]->lost_tr.cur_cnt,
            CAT_B[ic]->N_b, CAT_B_ob->N_b, dt_mlsec,
            SD_ob->stat_obn.num_od, SD_ob->stat_obn.num_c2, SD_ob->stat_obn.num_c2bao, SD_ob->stat_obn.num_gr,
            SD_ob->stat_obn.num_lgr, SD_ob->stat_obn.sum_gr, SD_ob->stat_obn.sum_lgr);
      if (both_cam && ic == 1)
        printf(" UPK %s n_r %d, N_tr %d/%d/%d, N_b %d: for %d mlsec\n",
            SD[ic]->str_Nk, R1[ic]->n_r,
            CAT_tr[ic]->N_tr, CAT_tr[ic]->N_tr_s, SD[ic]->lost_tr.cur_cnt,
            CAT_B[ic]->N_b, dt_mlsec);

#ifndef _MultiCore
        if (ic == both_cam && ext_proc) {
            Form_buf_to_ot(buf_to_ot, both_cam, SD_ob,
				SD[0]->Tip_inf, SD[1]->Tip_inf, U10[0], U10[1], CAT_tr[0], CAT_tr[1],
				CAT_B_ob, Mb, M32, M33, D_pr, t_po, t_tr);
            if (ext_proc(buf_to_ot)) {
                /* Сигнал останова */
                stop_flag = 1;
                break;
            }
        }
#endif
      } /* По камерам */
#ifndef _MultiCore
        if (!modeBOint4cimit) {
#endif
        SD_ob->Nk++;
		Form_str_Nk(SD_ob);
        memcpy(SD[0]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
        if (both_cam)
            memcpy(SD[1]->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
#ifndef _MultiCore
        }
#endif
#ifdef _PKOOI_O1
        if (inp_kadr_type == INP_KADR_IK15 && ic == 0)
			SD1->Nk = SD_ob->Nk;
#endif
      if (stop_flag) {
#ifdef _MT_ENABLED
          for (ic = 0; ic <= both_cam; ic++) {
			  MUTEX_LOCK(proc_kadr[ic]->mt_ctrl.nendkadr_mutex);
			  proc_kadr[ic]->mt_ctrl.nendkadr = -1;
			  MUTEX_UNLOCK(proc_kadr[ic]->mt_ctrl.main_mutex);
			  for (i = 0; i < Num_BM; i++) {
				  MUTEX_UNLOCK(proc_kadr[ic]->BM_cb[i].kadr_mutex);
			  }
          }
#endif /* _MT_ENABLED */
          break;
      }

      ret = 0;
      break;
    }

    fflush(stdout);

    return ret;
}

void
endUPR(void)
{
#if !defined _MultiCore && defined _PO_ENABLED
    int i, ic;
#endif
    SAVE_DBL4DBG_FINI;

  if (film_flag) {
    if (SD_ob->Nk - nk1 > 1) {
        dt_all.average = dt_all.total / (SD_ob->Nk - nk1 - 1);
        to_dt[0].average = to_dt[0].total / (SD_ob->Nk - nk1 - 1);
        to_dt[1].average = to_dt[1].total / (SD_ob->Nk - nk1 - 1);
    }

    snprintf(msg, 256, "Film (%d kadrs) processed for %d mlsec: %d M32, %d M33\n",
        SD_ob->Nk - nk1 - 1, dt_all.total, buf_m32->vars.count_cel, SD_ob->stat_obn.num_c2);

    printf("%s\n", msg);
    if (CAT_Bprit[0]->N_b > 0)
        printf("There were %d lost Bprit[0]!\n", CAT_Bprit[0]->N_b);
    if (both_cam)
        if (CAT_Bprit[1]->N_b > 0)
            printf("There were %d lost Bprit[1]!\n", CAT_Bprit[1]->N_b);

    if (SD_ob->kappa_max > Par_ngc[0]->Gamma[0])
        printf("kappa_max %.3f in zone %d\n",
            SD_ob->kappa_max, SD_ob->z_kappa_max);

    if (SD[0]->lost_tr.total_cnt)
        printf("There were %d lost tr!\n", SD[0]->lost_tr.total_cnt);
    if (SD[0]->lost_B.total_cnt)
        printf("There were %d lost B!\n", SD[0]->lost_B.total_cnt);
    if (SD[0]->lost_M32.total_cnt)
        printf("There were %d lost M32!\n", SD[0]->lost_M32.total_cnt);
    if (SD[0]->lost_KJV.total_cnt)
        printf("There were %d lost KJV!\n", SD[0]->lost_KJV.total_cnt);
    if (SD[0]->lost_VJV.total_cnt)
        printf("There were %d lost VJV!\n", SD[0]->lost_VJV.total_cnt);

    if (both_cam) {
      if (SD[1]->lost_tr.total_cnt)
        printf("There were %d lost tr for cam 2!\n", SD[1]->lost_tr.total_cnt);
      if (SD[1]->lost_B.total_cnt)
        printf("There were %d lost B for cam 2!\n", SD[1]->lost_B.total_cnt);

      if (SD[0]->lost_M32id.total_cnt)
        printf("There were %d lost M32id!\n", SD[0]->lost_M32id.total_cnt);
      if (SD[0]->lost_M32otst.total_cnt)
        printf("There were %d lost M32otst!\n", SD[0]->lost_M32otst.total_cnt);
 	  if (SD[0]->lost_Bprit_s.total_cnt)
		printf("There were %d lost Bprit_s!\n", SD[0]->lost_Bprit_s.total_cnt);
	  if (SD[1]->lost_Bprit_u.total_cnt)
		printf("There were %d lost Bprit_u!\n", SD[0]->lost_Bprit_u.total_cnt);
   }

//    doc_rez_B(buf_B);
//    bin_rez_M32(buf_m32);
    if (SD[0]->fout_ctrl.M32)
    	doc_rez_M32(buf_m32);
  }

#if !defined _MultiCore && defined _PO_ENABLED
  if (Gupr->p_vkl_po) {
   for (ic = 0; ic < (both_cam + 1); ic++) {
    for (i = 0; i < Num_BM; i++) {
        BM_PO_fini(&proc_kadr[ic]->BM_cb[i]);
    }
   }
  }
#endif

#ifdef _CACHE_MC24
	get_csr_icache();
#endif

#if !(defined (WIN32) || defined (LINUX))
#ifdef _MultiCore
#ifdef _BOS
    sleep(100000); // задержка 100 mls для синхронизации ВМ
#endif
#endif
#endif

#ifdef _MultiCore
    buf_m32_chsum = checksum(buf_m32, buf_m32_sz);
#endif

#ifdef PRNT2MEM
#ifndef _MultiCore
    mem_prnt_save();
#endif
#endif

	MALLOC_FREE;
}

void
UPR(void *Data4view_arg, char *film_path_arg, char *film_path_arg_2,
	char *dcim_path_arg, char *dcim_path_arg_2)
{
    if (initUPR(Data4view_arg, film_path_arg, film_path_arg_2,
		dcim_path_arg, dcim_path_arg_2))
        return ;

        /* Покадровый цикл */
    do {
#ifdef _PKOOI_O1
        if (inp_kadr_type == INP_KADR_IK15 && modeBOint4cimit)
            /* По фильму ИК-15 */
            nextKadrVosst();
#endif
        if (kadrUPR())
            break;
    } while (1);

    endUPR();
}

#endif
