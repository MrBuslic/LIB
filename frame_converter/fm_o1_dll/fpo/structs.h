/*
 * СПО-БО, Заголовочный файл structs.h
 *
 */


#ifndef structsH
#define structsH

#define SPO_BO_RELEASE 0x20150203

/* Настройка компиляции на обработку для БАО ПРИ */
//#define _BAO_PRI
/* Настройка компиляции на обработку для БАО КА1(ЭРТИ) */
#define _BAO_KA1
/* Настройка компиляции на обработку для БАО КА2 */
//#define _BAO_KA2

/* Настройка компиляции на работу по кадрам ИК-15 (ИК-8) с МЦА */
#define _UP2DATE_IK15

/* Настройка компиляции на отладку СПО-БО на НОК */
#if defined _MultiCore && !defined DBG_SPO_BO
//#define DBG_SPO_BO
#endif

/* Возможность задания диапазона подадресов МКО для пакетного обмена */
#define MKO_DIAP_SA

#ifdef _SPO_KOY

#ifndef _RASTR
#define _RASTR
#endif

#ifndef WIN32

#ifndef LINUX
#define LINUX
#endif

#define STATIC_MEM_ALLOC

#endif

#ifndef _PO_ENABLED
#define _PO_ENABLED
#endif

#ifndef PAR_FPO_INTERNAL
#define PAR_FPO_INTERNAL
#endif

#ifndef _PKOOI_O1
#define _PKOOI_O1
#endif
#ifndef _PKOOI_O2
#define _PKOOI_O2
#endif
#ifndef _PKOOI_O3
#define _PKOOI_O3
#endif
#ifndef  _FK_BAO
#define  _FK_BAO
#endif

#ifndef _LOC_joinFon
#define _LOC_joinFon
#endif
#ifndef _ZLIB_
#define _ZLIB_
#endif
#ifndef _COMP4_
#define _COMP4_
#endif

#ifndef _TEST_TIME
#define _TEST_TIME
#endif

#ifndef KBO_2D_SO
#define KBO_2D_SO
#endif

#ifndef KBO_PIX_OT
#define KBO_PIX_OT
#endif

#endif

#ifdef _PKOOI_O1
#define _FORM_IK15
#define _FORM_IK8
#endif

#ifdef _PKOOI_O2
/* Отработка получения параметров КА в ПКООИ из ПКД */
#ifndef _PAR_KA_BD
#define _WITHOUT_PER
#define _WITHOUT_FK
#endif
#define _WITHOUT_FVI
#endif

/*
 * Для уменьшения объемов заказа памяти
 * вместо штатных значений Ncel и Ntot (1000 и 19278)
 * будут использованы меньшие величины (100 и 200)
 */
//#define NCEL100_NTOT200

#ifndef max
#define max(a,b)    (((a) > (b))? (a): (b))
#endif

#ifndef min
#define min(a,b)    (((a) < (b))? (a): (b))
#endif

#include <stdio.h>

#ifndef _MultiCore
#ifdef LINUX
#include <dirent.h>
struct _finddata_t {
    int         ent_num;
    struct dirent **namelist;
    char        dir_name[260];
    char        name[260];
};
#else
#ifndef _BOS
#include <io.h>
#endif
#endif
#include <time.h>
#endif

#ifdef _DSP_LIBM
#include "libefm12.h"
#else
#include <float.h>
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif
#include <math.h>
#ifdef __BORLANDC__
#define sqrtf sqrt
#endif
#endif

#include <limits.h>
#include <string.h>

/* To ignore max(), min(), itoa() in stdlib.h on MSVC */
#ifdef _MSC_VER
#define _POSIX_
#endif

#include <stdlib.h>

#ifdef _MultiCore

#include <malloc.h>

#include "BOS.h"
#include "BRPO.h"
#include "mcDrv.h"

#define ATTR_ALIGNED(Nbytes) __attribute__ ((aligned (Nbytes)))
#else
#define ATTR_ALIGNED(Nbytes)

typedef struct  /* время в секундах и микросекундах */
{
   unsigned int time_sec;  /* секунды */
   unsigned int time_msec; /* микросекунды (0 - 999999 ) */
} sysTime_t;
//void timeRead(sysTime_t *tb);

#endif

/*
 * Определения для организации выдачи временной диаграммы
 * в функциональных модулях. Включается установкой
 * #define FPO_OUT_TSTAMP в начале файла текста модуля.
 */
#ifdef FPO_OUT_TSTAMP_UVP
#define FPO_OUT_TSTAMP
#endif

#ifdef FPO_OUT_TSTAMP

#ifndef WIN32
#include <sys/time.h>
#endif
#include <sys/timeb.h>

#ifdef FPO_OUT_TSTAMP_UVP

#define GET_TSTAMP() \
     timeRead(&tb);\
     tstamp[1] = ((double)tb.time_sec + (double)tb.time_msec / 1000000)

#define DEF_TSTAMP() \
    double tstamp[2];\
    sysTime_t tb;\
    GET_TSTAMP();

#define OUT_TSTAMP(prefix, name) \
            tstamp[0] = tstamp[1];\
            GET_TSTAMP();\
            printf("%s (%s) time %.6lf sec\n",\
                prefix, name,\
                tstamp[1] - tstamp[0])
#else

#define DEF_TSTAMP() \
    double tstamp[2] = {0.0, 0.0};\
    struct timeb tb;

#define GET_TSTAMP() \
     ftime(&tb);\
     tstamp[1] = ((double)tb.time * 1000 + (double)tb.millitm) / 1000

#define OUT_TSTAMP(prefix, name) \
            tstamp[0] = tstamp[1];\
            GET_TSTAMP();\
            printf("%s (%s) lasted for %.3lf sec\n",\
                prefix, name,\
                tstamp[1] - tstamp[0])
#endif

#else

#define checkSB(struc) (struc.p_no_sli || struc.p_no_MRZ || struc.p_no_buf || struc.p_sb_Rezh)



#define DEF_TSTAMP()
#define GET_TSTAMP()
#define OUT_TSTAMP(prefix, name)

#endif

/* math.h для MS Compiler VC6.0 не включает математические константы */
#ifdef _MSC_VER
#if _MSC_VER < 1310
#define M_PI        3.14159265358979323846L
#define M_PI_2      1.57079632679489661923L
#define M_1_PI      0.318309886183790671538L
#endif
#endif

#ifndef _MultiCore
#define Ncel_max    1000
#else
#define Ncel_max    1000
#endif

#ifdef _PKOOI_O2
#define N_nom_max    (0x8000)
#endif

#define Nb2p_max 2
#define delta_p 4.0
#define Nb2sm_max 2
#define delta_sm 4.0

#define Nsec_min 60
#define Nmin_chas 60
#define Nchas_sut 24
#define Nsec_chas (Nsec_min * Nmin_chas)
#define Nss (Nsec_chas * Nchas_sut) /* 86400 */

#define R_min 31500 //32500
#define R_max 46500
#define V_min 1.5
#define V_max 3.5

#ifdef _SLI_OR_1x9
/* Старый вариант интерфейса SLI_OR */
#define Nb2or_max 2
#define Npar_or 9
#define delta_or 0.406
#else

#define Nb2or_max 5
#define Npar_or 5
#define delta_or 0.2
#endif

#define dTmsg_or (Npar_or * delta_or)

#define dTs_p        0.1  /* Максимально допустимое отклонение разности времен привязки двух
                             соседних записей с ПДЦМ КА ????????????????? */
#define dTs_or       0.1  /* Максимально допустимое отклонение разности времен привязки двух
                             соседних записей с параметрами ориентации КА ????????????????????? */

#define eps1         2              /* Порог на гладкость изменения радиус-вектора КА ????????????????????? */
#define eps2         0.999403       /* Порог на гладкость изменения матрицы ориентации ???????????????????? */
#define eps3		1.8e-3 			/* Порог на гладкость изменения угловых скоростей в M_SLI_p ????????????????????? */
#define eps4_min	3e-5		/* Порог на гладкость изменения угловых скоростей в M_SLI_or ????????????????????? */
#define eps4_max	7.5e-5		/* Порог на гладкость изменения угловых скоростей в M_SLI_or ????????????????????? */
#define eps5		1.5e-5//4e-5
#define GRADr	    (M_PI / 180)
#define obr_GRADr	(180 / M_PI)

#define BSLI_DT_MAX   600 /* предел длины буфера СЛИ (в секундах) */
#define Nsli_p_max 150 // (BSLI_DT_MAX / delta_p)
#define Nsli_sm_max 150 // (BSLI_DT_MAX / delta_sm)
#define Nsli_or_max   (int)(BSLI_DT_MAX / (delta_or * Npar_or))
#define A_sli         (Nsli_or_max * Npar_or)

#define NorIK8max	13			/*Максимальное количество записей с параметрами ориентации в поле СлИ M_VIX*/
#define NpIK8max	2			/*Максимальное количество записей с параметрами движения в поле СлИ M_VIX*/
#define NsmIK8max	2			/*Максимальное количество записей с координатами Солнца в поле СлИ M_VIX*/

//#define MAC_P(a0,a1,b0,b1) ((a0<=b1 && a0>=b0)||(a1<=b1 && a1>=b0)||(b0<=a1 && b0>=a0) || (b1<=a1 && b1>=a0))
#define MAC_P(a0,a1,b0,b1) (max(a0, b0) <= min(a1, b1))

/* Типы кадровой информации */
#define SPK_TINF  0
#define UPK_TINF  1
#define FKP4_TINF 2
#define NONE_TINF 3
#ifndef _UP2DATE_IK15
#define K_M 25
#else
#define K_M 34
#endif

#ifdef _PKOOI_O2
/*
 * Режим экземпляра УТО
 */
#ifndef UVP_TO_FM
#define UVP_TO_FM         1        /* функциональный макет СПО-БО */
#define UVP_TO_ONO        2        /* канал основной наземной обработки ПКООИ-О2 */
#define UVP_TO_DNO        3        /* канал детальной наземной обработки ПКООИ-О2 */
#define UVP_TO_KBO        4        /* канал контроля бортовой обработки ПКООИ-О2 */
#define UVP_TO_ABO        5        /* аналог бортовой обработки для обеспечения ЦИМИТ */
#define UVP_TO_NUM        5
#endif
#endif

#ifndef _BAO_PI2

#define ftrub_sh	0.401425
#define ftrub_up	0.523598

#define RAD_IN_PSI 5.9921128e-6
#ifdef OLD_BAO_SLI01
#define SIGN_PSI(Psi) ((Psi & 0x8000)? -1: 1)
#define MOD_PSI(Psi) (Psi & 0x7FFF)
#endif

#endif

#ifdef _GLOB_DEF
const char *tinf_letters = "sufn";
const char *hex_letters = "0123456789ABCDEF";
const char *num1in4bits = "\x00\x01\x01\x02\x01\x02\x02\x03\x01\x02\x02\x03\x02\x03\x03\x04";
#else
extern const char *tinf_letters;
extern const char *hex_letters;
extern const char *num1in4bits;
#endif

#define LETTER_TINF(t) tinf_letters[t]

/* Подсчет числа единиц в битовом представлении байта */
#define NUM1IN_BYTE(b) (num1in4bits[(b) & 0xF] + num1in4bits[((b) >> 4) & 0xF])

/* Предельное число ВМ для раздельной по полосам первичной обработки кадра */
#if defined _RASTR && !defined _MultiCore
#define MAX_BM_PO       3
#else
#define MAX_BM_PO       3//1
#endif

/* Число ВМ для раздельной по полосам первичной обработки кадра по умолчанию */
#if defined _MultiCore && !defined _1BM_PO_TO
#if MAX_BM_PO != 3
#error "MAX_BM_PO != 3"
#endif
#define DEF_BM_PO       MAX_BM_PO
#else
#ifndef _MT_ENABLED
#ifndef _PKOOI_O2
#define DEF_BM_PO       MAX_BM_PO
#else
#define DEF_BM_PO       MAX_BM_PO
#endif
#else
#define DEF_BM_PO       MAX_BM_PO
#endif
#endif

/* Для ШПК соответствует 7501665.00942-01 13 02-1 */
//#define dT_k 4.1
#define dT_k 4.104
#define Nx_max 4608
#define Ny_max 2038

#define _tstr_spk 0.00201472031403
#define _totsch_spk 4.372222903718242e-07

#define Ny_upk 1528

//#ifdef _BAO_PI2
#define d_x 6.2194   // d_alfa SPK / d_alfa UPK
#define d_y 4.66301  // d_beta SPK / d_beta UPK
//#endif

#define MAX_FRAGM_FKP4 8
#define dTkadr_fkp4 (dT_k / MAX_FRAGM_FKP4)

#define Nx_fkp4 1328
#define Ny_fkp4 489
#define Npix_fkp4 (Nx_fkp4 * Ny_fkp4)
#define Npix_fkp4_buf (Npix_fkp4 * MAX_FRAGM_FKP4)

#define Kn 8
#define Np 10
#define Nf 9    /* Предел количества нел.преобр. в фильтре */
#define Q1 1023
#define Qn 1024
#define R_e 6371.0
#define eps 10e-12
#define  omegaz_    7.29211585530659e-5
#define  zvt1_      0.15234149711266
#define  zvt2_      0.00273790931497

#define Nzs_max 18
#define Nzs_spk_max 17
#define Npol_max Nzs_spk_max
#define Nzs_fkp4_max 6
#define Nzo_max 18
#define Nzo_fkp4_max 6
#define Nzkx (Nzo_max + 1)
#define zNy_max ((Ny_max + Npol_max - 1) / Npol_max)

#define ZstrMax zNy_max

#define Nzk_max (Nzs_spk_max * Nzo_max) /* 306 */
#define Nzfr_fkp4_max (Nzs_fkp4_max * Nzo_fkp4_max) /* 36 */
#define iskazh_tsopr 15

/* Максимальное число отметок в зоне */
#ifndef _MultiCore
#define Nzd_max 63/* 63 */
#else
#define Nzd_max 63
#endif

#define Ntot    (Nzk_max * Nzd_max) /* 19278 */
#define Ntot_fr_fkp4 (Nzfr_fkp4_max * Nzd_max) /* 2268 */

#define poNzs_spk_max ((Nzs_spk_max + DEF_BM_PO - 1) / DEF_BM_PO) /* 6 */
#define poNzs_max ((Nzs_max + DEF_BM_PO - 1) / DEF_BM_PO) /* 6 */
#define poNzk_max (poNzs_spk_max * Nzo_max) /* 108 */
#define poNtot  (poNzk_max * Nzd_max) /* 6804 */
#define poNy_max (poNzs_spk_max * zNy_max)

#define Nsb_mrz_max 3

/* Предварительные определения для структуры массива выходной информации СПО-БО */
//для XKO.OH.5.5
#define grds 0.017453292 //Коэффициент перевода из градусов в радианы
#define kgeo 0.003358 //Коэффициент для расчета отличия геодезической и геоцентрической широт

typedef struct
{
    int PS, Pd, P1, P2, P3, P4;
    int PFK2, p_PFK2;
	int PFK2_sh[3], PFK2_u[3], p_PFK2_sh[3], p_PFK2_u[3], UFK2_sh[3], UFK2_u[3];
}
Res_fk_t;

/* Число строк дополнения карты фона на границе полос кадра */
#define NUM_STR_dopFON 4

/* Число пикселов для заказа памяти под полосы кадра для ПО */
#define poNum_pixs ((poNy_max + 2 * NUM_STR_dopFON) * Nx_max)

#if !defined _MultiCore && !defined _4_MultiCore
#define N_B_max 200
#else
#define N_B_max 100
#endif

#define N_Bprit_max (2 * N_B_max)
#define N_M32_max (N_B_max + 50)

#define toRab_len (7000000 + Ncel_max * 3000)

/* Ограничение числа отметок, объединненых в отметке U10 */
#define Notm_r1_u10_max 128

/* Для стыковки с кодом С++ переопределяется на extern "C" */
#ifndef __cplusplus
#define _EXTERN_C
#else
#ifndef _EXTERN_C
#define _EXTERN_C extern "C"
#endif
#endif

/*Для ХКО_ОН_7_4 и Госпринадлености ПКООИ*/

/* Константы булевых значений */
#ifndef		MTRUE

typedef		unsigned int		MBOOL;	/* Тип для булевых переменных */
#define		MTRUE				1
#define		MFALSE				0

#endif		/* #ifndef MTRUE */

/* Точка на плоскости */
typedef struct {
	double		x;
	double		y;
} MPOINT;
/*-------------------------------------------*/

/* Для двоичной сортировки R1 */

typedef struct {
    int indR1;
    union {
        unsigned int yx;
        struct {
            unsigned int x: 13;
            unsigned int y: 12;
            unsigned int : 7;
        } y2x;
    } yx;
}
auxR1_t;

#define R1_SORTKEY_MASK_LEN  2 // 5
#define R1_SORTKEY_MASK_NUM  13 // 5
#define R1_SORTKEY_NUM_CELL  (1 << R1_SORTKEY_MASK_LEN)
#define R1_SORTKEY_LEN  (R1_SORTKEY_MASK_LEN * R1_SORTKEY_MASK_NUM)

#ifdef _MSC_VER
#pragma warning( disable : 4103 ) /* used #pragma pack to change alignment */
#endif

#if !(defined _MultiCore && ! defined WIN32)
#pragma pack(push, 1)
#endif

#define size_sli        240
#define MaxNsliKadr     11

/* Параметр области пригоризонтного блика */
#define Kd_pbl 0.05

/* Канал постановки на сопровождение в НБУ */
#ifndef _EXP_TO_KA1
#define NCAN_MIN_NBU 6
#else
#define NCAN_MIN_NBU 7
#endif

#ifdef _PKOOI_O2
#define NCAN_MIN_DNO 70
#endif

#define K2_max 60
#define K12_max (K2_max * 2)
#define halfK2_max (K2_max / 2)
#define Ng_av_max 200 //30

#define NBCO_max 200

/* Ограничение числа найденных отметок в стробе прогноза */
#define M_pr_max 16

/* Дефекты БАО и сегменты отсечения поля зрения в модели БАО */

typedef struct {
	int Left, Top, Right, Bottom;
} BlankRect;

typedef struct {
    int BORD_NUM;
    int DEFECT_NUM;
	BlankRect *blanks;
} Blanks_bao_t;

#define NUM_FRAMES_STR_FKP4 2
#define NUM_FRAMES_STR_SUPK 8
#define Num_pixs_frame_FKP4 (Nx_fkp4 / NUM_FRAMES_STR_FKP4)
#define Num_pixs_frame_SUPK (Nx_max / NUM_FRAMES_STR_SUPK)
#define SZ_FRAME_FKP4 (Num_pixs_frame_FKP4 * 2)
#define SZ_FRAME_SUPK (Num_pixs_frame_SUPK * 2)

#define NUM_FRAGM_SUPK 1
#define NUM_FRAGM_FKP4 8
#define NUM_STRS_FKP4 Ny_fkp4
#define NUM_STRS_UPK  Ny_upk
#define NUM_STRS_SPK  Ny_max
#define NUM_STRS_MAX  NUM_STRS_SPK

#define Num_frames_SPK (NUM_STRS_SPK * NUM_FRAMES_STR_SUPK * NUM_FRAGM_SUPK)
#define Num_frames_UPK (NUM_STRS_UPK * NUM_FRAMES_STR_SUPK * NUM_FRAGM_SUPK)
#define Num_frames_FKP4 (NUM_STRS_FKP4 * NUM_FRAMES_STR_FKP4 * NUM_FRAGM_FKP4)

/* Максимальное число фреймов в ПО при делении кадра по ВМ */
#define poNfr_max (poNum_pixs / Num_pixs_frame_SUPK)

typedef struct {
	unsigned short stroka;
	unsigned short otschet;
	unsigned short ampl;
	unsigned short kanal;
} struct_R1;

#ifdef _MultiCore

/* Состав блока числовых параметров реализации первичной обработки на БСО */
typedef struct {
	int NUM_FRAGM_KADR;		    // Количество фрагментов в кадре (1 для ШПК и УПК, 8 - ФКП4)
	int NUM_STRING_KADR;		// Количество строк в кадре
	int SIZE_STRING_K;			// Количество отсчетов в строке
	int SIZE_STRING_D;			// Количество отсчетов в строке в "грязном" кадре
	int BEG_ZONE_Y;				// Начальная зона по вертикали в обрабатываемой части кадра
	int NUM_ZONE_Y;				// Количество зон по вертикали в обрабатываемой части кадра
	int NUM_ZONE_X;				// Количество зон по горизонтали в обрабатываемой части кадра
	int NUM_OTMETOK;			// Количество отметок на зону
	int NUM_OTMETOK_OTBOR;		// Количество отметок на зону для процедуры отбора
	int NUM_KDR_STRUCT;			// Количество кадров для создания стркуктурной помехи
	int NUM_STRING;				// Количество строк для обработки
	int SIZE_STRING_ZONE;		//
	int NUM_STRING_ZONE;		//
	int BEGIN_OBR;				// Начальная строка обработки
	int TIME_KADR;				//
	int NUM_FRAMES_STR;			// Количество фреймов в строке
	int SIZE_FRAME_STR;		    // Число байтов строки в фрейме
	// Размеры
	int SIZE_KADR_BYTE_SR;		// Размер полного кадра в байтах для пересылки
	int SIZE_KADR_BYTE_O;		// Размер полного кадра в байтах для обработки
	int SIZE_PART_BYTE_O;		// Размер части для обработки в байтах
	int SIZE_TNP_BYTE;
	int SIZE_TNP2_BYTE;
	int SIZE_OTBOR_BYTE;
	int SIZE_H_BYTE;
	int SIZE_R1_BYTE;
	int SIZE_KS_BYTE_SR;		// Размер контрольных сумм кадра
	int SIZE_RAB;		        // Размер рабочей памяти в байтах
	int SZ_ZAG_F;
	int SZ_ZAG_L;
	int SZ_KS;
} str_par_kdr;

/* Состав блока адресных параметров реализации первичной обработки на БСО */
typedef struct {
	char  *POOL_X_CL;
	char  *POOL_KDR;
	char  *POOL_MASS;
	int   szPOOL_MASS;
	short *ADDR_X_CL[MAX_FRAGM_FKP4];
	short *ADDR_D;
	short *ADDR_F1;
	short *ADDR_F;
	short *ADDR_X2;
	short *ADDR_X3;
	short *ADDR_KANAL;
	short *ADDR_TNP;
	struct_R1 *ADDR_REZ_OTBOR;
	short *ADDR_H;
	short *ADDR_K;
	struct_R1 *ADDR_R1;
	char  *ADDR_RAB;
	unsigned *crc_table;
} str_addr_kdr;

#endif

#if defined _IMIT_SBOI || defined _IMIT_SBOI_F_IK15
#define Max_sboi 25

typedef struct {
    int p_bx;
    int p_bx_sboi[Max_sboi];
    unsigned char  P1[Num_frames_SPK / 8], P3[Num_frames_UPK / 8];
    unsigned char  P2, P4, P5, P6;
    double n_seed[Max_sboi];
} pr_sboi_t;
#endif

#ifdef _IMIT_SBOI_IK
typedef struct {
    int p_bx;
} pr_sboi_IK8_IK15_t;

#endif

#define N_Smax 20
#define N_bad_fr 100

/* Атрибуты деления кадра для обработки на ВМ */
typedef struct
{
    /* Начальная и количество зон по вертикали в обрабатываемой полосе */
    int BEG_ZONE_Y, NUM_ZONE_Y;
    /* Начальная и количество строк в обрабатываемой полосе */
    int beg_y_range, Ny_range;
}
BM_y_range_attr_t;

#define poP_no_fr_frgm (((poNfr_max + 7) / 8 + MAX_FRAGM_FKP4 - 1) / MAX_FRAGM_FKP4)
#define poP_no_fr_max (poP_no_fr_frgm * MAX_FRAGM_FKP4)

/* Признаки нештатных ситуаций в ПО */
typedef struct {
    /* Признаки нарушений от УВП */
    /* Признак сбойного кадра */
    short P_no_kadr;
    /* Признак сбоя приема данных от ТО */
    short P_no_to_so;
    /* Количество сбойных фреймов от УВП */
    short N_no_fr;
    /* Признаки сбойных фреймов от УВП */
    unsigned char P_no_fr[poP_no_fr_max];

    /* Признаки нарушений от ТО */
    /* Признак сбоев СЛИ */
    short P_no_rez2;
    /* Признаки сбоев верхнего и нижнего доп. фона */
    short P_no_dop_str_v, P_no_dop_str_n;

    /* Признаки состояний ПО */

    short P_pvx_po;
    /* Признак наличия результата ПО */
    short P_po;
    /* Счетчик сбойных кадров */
    short P_no_kadr_li;
    /* Счетчик сбоев СЛИ */
    short P_no_rez2_li;
    /* Счетчик и признак сбоев фреймов при расчете структурной помехи */
    short P_struct;
    /* Признак нестационарного фона */
    short P_new_fon;
    /* Счетчик дефектных точечных отметок */
    short N_ex_R1;
//    short reserve;
} pr_sboi_po_t;

#define P_no_fr_frgm (((Num_frames_SPK + 7) / 8 + MAX_FRAGM_FKP4 - 1) / MAX_FRAGM_FKP4)
#define P_no_fr_max (P_no_fr_frgm * MAX_FRAGM_FKP4)

typedef struct {
    int Num_BM;
    BM_y_range_attr_t ra[3];
    unsigned char P_b_sli, P_no_rez2;
    /* Обобщенный признак нестационарности ПО */
    unsigned char P_new_fon_po;
    /* Признак сбоя приема данных от ПО */
    unsigned char P_sb_sync_tk[3]; /* Сбой синхронизации Tk */
    unsigned char P_no_so_to[3];
    unsigned char P_no_kadr_li[3];
    unsigned char P_po[3];
    unsigned char P_no_rez2_li[3];
    unsigned char P_new_fon[3];
    unsigned char P_pvx_po[3];
    unsigned char Nr[3];
    unsigned char reserve;
    short N_no_fr[3];
    /* Здесь граница 86 байт (size_prPsb_to) */
    unsigned char P_no_fr[P_no_fr_max];
    /* После P_no_fr ничего не вставлять !!!  */
} pr_sboi_to_t;


#ifdef _RASTR
typedef struct {
    float bi0, bi1, bi2;
    float bj0, bj1, bj2;
} koef_reg_t;
typedef struct {
    float rj, ri;
    int rp;
}Dx_t;
#endif

#define UST_PR_FRAG_R(p, i, z) \
    p |= (z << (i % 8))

typedef double d_zSxO_t[Nzs_max][Nzo_max];
typedef int i_zSxO_t[Nzs_max][Nzo_max];

typedef struct
{
    int Nsut;
    double t_sut;
}
ttime_t;

typedef struct
{
    double X, Y, Z;
}
coor_t;

typedef struct
{
    float X, Y, Z;
}
fcoor_t;

typedef struct
{
    ttime_t Tsist_zbk, Tsist_d;
    coor_t Coor_KA, Coor_S, Coor_M;
    double M[9], KrlM[9];
    coor_t Omega_KA;
}
m_sli_t;

typedef struct
{
    /* год, месяц, день, час, минута */
    unsigned short Y, M, D, h, m;
    /* секунда с долями */
    double s;
}
T_sev_t;

typedef struct
{
    int V_form;
    T_sev_t T_sev;
    double dT_film;
    int Nk, Nk_u;
    struct
    {
        int Nka;
        double SHnav, DLnav,
        SHka, DLka, Rka;
    }
    Par_KA;
    struct
    {
        double i, omega, IDVU, Rp, T, IA;
    }
    Par_ORB;
    double T_prog, T_ism, T_fact;
}
pasport_s_t;

typedef struct
{
    int x, y;
    int Af_i;
    int n;
    double Af;
}
Pix_t;

typedef struct
{
    short x, y;
    short Af_i;
    short n;
}
poPix_t;

typedef struct
{
    unsigned short cnt[Kn];
} hist_can_t;

#ifdef _TEST_TIME

typedef struct
{
	 double  t0_sev_s, t0_sis_s;
	 double  t0_sev_u, t0_sis_u;
	 double  t_pred_s, t_itog_s;
	 double t_pred_u, t_itog_u;
	 double t_pred_o, t_itog_o;

}time_tr_sev_t;

#endif

typedef struct
{
    int nom_b, nom_stp, p_cam, p_cam1, p_soob, p_d, p_blag;
    int pad; /* Выравнивание на границу 8 байт */
    int x0, y0;
    double t_obn, t_sopr, t[4],
        alfa0, beta0, alfa_pt, beta_pt;
	double a01, a11, a21, b01, b11, b21;
	double a02, a12, a22, b02, b12, b22;
	/* учет сбоев */
	int Nsb_kdr, Nsb_fr, Nsb_po, Nb_sli;
#ifdef HIST_CAN_TO
    hist_can_t hist_can;
#endif
#ifdef _TEST_TIME
	 time_tr_sev_t time_tr_sev;
#endif
}
Par_b_t;

typedef struct
{
    int N_b;
    int pad; /* Выравнивание на границу 8 байт */
    Par_b_t par_b[N_B_max];
}
Cat_B_t;

#define PAR_M32_COM \
    int nom_b, p_soob, p_tr;\
    double t_obn, t_sopr;\
    double a01, b01;\
    double shst, dlst

typedef struct
{
    int nom_b, nom_M, p_soob, p_tr;
    double shst, dlst, ee, ae, be,
        t_obn, t_sopr, t[4], azst, dazst;
	int p_cam, p_cam1, p_ident0, p_blag;
	int n_n, n_v, Pd, n_st;

	int x0, y0;

    double tmin, tmax;
	double a01, a11, a21, b01, b11, b21;
	double a02, a12, a22, b02, b12, b22;

    int tip, kl, gos;
	int p_vosst, p_sb, Nsbkdr, Nsbfr, NsbPO, NB_SLI;
    int n_aM32;
#if defined _PKOOI_O1 || defined _PKOOI_O2 || defined _PKOOI_O3
    int p_azim, Pr, R, ROR;
#endif
#ifdef HIST_CAN_TO
    hist_can_t hist_can;
#endif
#ifdef _TEST_TIME
	time_tr_sev_t time_tr_sev;
	double t_pred_ono, t_itog_ono;
#endif
}
m32_t;

#ifndef _BAO_PI2
typedef union {
    double Ug_pov; /* угол поворота кадра УПК относительно кадра ШПК - рад */
    struct {
        unsigned short _y;
        unsigned short _z;
        unsigned int reserve;
    } Psi;
} Ug_t;
#endif

typedef struct
{
    /*unsigned*/ int M;      /* количество строк фрагмента (Длина столбца) */
    /*unsigned*/ int N;      /* количество столбцов фрагмента (Длина строки) */
    unsigned int Nstr_VL_fr; /* номер строки для верхнего левого угла фрагмента */
    unsigned int Ncol_VL_fr; /* номер столбца для верхнего левого угла фрагмента */
    unsigned char flag_u;  /* признак перенацеливания УПК */
    unsigned short Nstr_c; /* номер строки в кадре ШПК для центрального элемента кадра УПК */
    unsigned short Ncol_c; /* номер столбца в кадре ШПК для центрального элемента кадра УПК */
    double Ug_pov; /* угол поворота кадра УПК относительно кадра ШПК - рад */
}
Coor_frag_f_t;

typedef struct
{
    unsigned char P_SZK: 1; /* Признак открытых СЗК, 1 - открыты */
    unsigned char P_TST: 1; /* Признак тест-таблицы для ФК БАО, 1 - выдается */
    unsigned char P_PSI: 1; /* Признак задания положения УПК через Psi_y/Psi_z */
    unsigned char Reserve: 5;
    Coor_frag_f_t Coor_frag;  /* Положение фрагмента изображения */
    T_sev_t T_sev;  /* Время СЕВ начала кадра */
    //    unsigned char   Qsig[0];   /* [M, N] Амплитуда сигнала */
}
pasport_k_t;

typedef struct
{
    /* От ЦБК приходит в составе И4 */
    fcoor_t Coor_KA, V_KA, sko_KA;
    float M[9];
    fcoor_t Omega_KA;
    float S0;
    float K[9];
	int p_vost;
    /* От ЦБК приходит в составе И5 */
    T_sev_t T_sev_i05;
    T_sev_t T_sev;
    char P_ASN;
    /* Выравнивание на границу 8 байт */
    char pad[3];
}
m_sli_p_t;

typedef struct
{
    fcoor_t Coor_S, Coor_M;
	int p_vost;
    /* От ЦБК приходит в составе И3 */
    T_sev_t T_sev;
    /* Выравнивание на границу 8 байт */
    char pad[2];
}
m_sli_sm_t;

typedef struct
{
    float M[9];
    fcoor_t Omega_KA;
	int p_ori;
	int p_vost;
}
par_or_t;

typedef struct
{
    par_or_t par_or[Npar_or];
    T_sev_t T_sev;
	int n_m;
    /* Выравнивание на границу 8 байт */
    char pad[2];
}
m_sli_or_t;

typedef struct
{
    m_sli_p_t M_SLI_p[Nb2p_max];
    m_sli_sm_t M_SLI_sm[Nb2sm_max];
    m_sli_or_t M_SLI_or[Nb2or_max];
    int nz_p, nz_or, nz_sm;
	int DopSli_p[Nb2p_max][2], OrtSli_or[Nb2or_max][Npar_or];
}
b2sli_t;

typedef struct
{
    double tk, ts;
    m_sli_p_t par_m_sli_p;
#ifdef _FORM_IK15
    int p_ik15;
#endif
}
buf_sli_p_t;

typedef struct
{
    double tk, ts;
    m_sli_sm_t par_m_sli_sm;
}
buf_sli_sm_t;

typedef struct
{
    double tk, ts, t_matr;
    par_or_t par_or;
#ifdef _FORM_IK15
    int p_ik15;
#endif
}
buf_sli_or_t;

typedef struct
{
    double tk;
    int off_p_sm, off_or, off_i01;
}
b_pr_t;

/* Выравнивание на границу 4-х байт */
#define OFFSET4MASK 0x3
#define OFFSET4SIZE(size) ((unsigned int)(size + 3) & (~OFFSET4MASK))
#define OFFSET4OFF(addr) ((unsigned int)(addr) & OFFSET4MASK)

/*
 * Структура данных фильма ФЦО:
 * - число камер (1 или 2),
 * - номер первого кадра,
 * - число кадров,
 * - буфера паспортов,
 * - размер буфера m_sli_p_t + m_sli_sm_t,
 * - буфер m_sli_p_t + m_sli_sm_t,
 * - размер буфера m_sli_or_t,
 * - буфер m_sli_or_t.
 */

/* Обеспечение работы по фильму на всю рабочую зону */
#ifdef RAB_ZONE_FCO
#define FCO_DT_MAX    (3600 * 7 + 1800) /* предел длины фильма ФЦО (в секундах) */
#else
#define FCO_DT_MAX    1000 /* предел длины фильма ФЦО (в секундах) */
#endif

#define FCO_KADRS_MAX (1 + (int)(FCO_DT_MAX / dT_k))
#define FCO_P_SM_MAX  (1 + (int)(FCO_DT_MAX / delta_p))
#define FCO_T_SEV_SZ  (sizeof (T_sev_t))
#define FCO_P_Coor_V_sko_SZ  (3 * sizeof (fcoor_t))
#define FCO_P_ASN_SZ  (sizeof (char))
#define FCO_P_M_Omega_S0_SZ  (9 * sizeof (float) +\
    sizeof (fcoor_t) + sizeof (float))
#define FCO_P_1_SZ    (FCO_T_SEV_SZ + FCO_P_Coor_V_sko_SZ + FCO_P_ASN_SZ +\
    FCO_P_M_Omega_S0_SZ)
#define FCO_SM_1_SZ   (2 * sizeof (fcoor_t))
#define PAR_OR_1_SZ   (9 * sizeof (float) + sizeof (fcoor_t))
#define PAR_OR_N_SZ   (Npar_or * PAR_OR_1_SZ)
#define FCO_OR_1_SZ   (FCO_T_SEV_SZ + PAR_OR_N_SZ)
#define FCO_P_SM_SZ   (int)(FCO_P_1_SZ + FCO_SM_1_SZ)
#define FCO_BUF_P_SM_SZ  OFFSET4SIZE(FCO_P_SM_MAX * FCO_P_SM_SZ)
#define FCO_OR_MAX    (1 + (int)(FCO_DT_MAX / (delta_or * Npar_or)))
#define FCO_BUF_OR_SZ  OFFSET4SIZE(FCO_OR_MAX * sizeof (m_sli_or_t))
#define delta_i01   (4.0)
#define FCO_i01_MAX  (1 + (int)(FCO_DT_MAX / delta_i01))
#define CBK_i01_SZ   34
#define FCO_i01_SZ   (FCO_T_SEV_SZ + CBK_i01_SZ)
#define FCO_BUFi01_SZ   OFFSET4SIZE(FCO_i01_MAX * FCO_i01_SZ * 10)
#define FCO_BUF_SIS_BAO_V_SZ   32000

/* Для имитации информационного взаимодействия по фильму ФЦО */
typedef struct
{
    int both_cam;
#ifndef _MultiCore
    int bukvaFU; /* буква типа фоновых условий: n, d, b, e */
    int PFR_UPK; /* фрагментарный растр УПК */
#endif
    int nk1;
    int nkadrs;
    int nkadrs2;
    int buf_p_sm_sz;
    int num_p_sm;
    int buf_or_sz;
    int num_or;
    int buf_i01_sz;
    int num_i01;
    int buf_SIS_BAO_V_sz;
    int buf_SIS_BAO_V_off;
    pasport_k_t M_Pasp_k[FCO_KADRS_MAX];
    pasport_k_t M_Pasp_k_2[FCO_KADRS_MAX];
    char buf_p_sm[FCO_BUF_P_SM_SZ];
    char buf_or[FCO_BUF_OR_SZ];
    char buf_i01[FCO_BUFi01_SZ];
    char buf_SIS_BAO_V[FCO_BUF_SIS_BAO_V_SZ];
}
FCOupr_t;

typedef struct {
	struct {
		double Tk;
		int Sum_p, Sum_or, Sum_sm;
		struct {
			double Tp;
			int p_sb[5];
		} P[Nb2p_max];
		struct {
			double Tor;
			int p_sb[Npar_or][5];
		} OR[Nb2or_max];
		int p_prop[3];
	} SLI_kadr;
} stat_control_t;

typedef struct
{
    b_pr_t B_pr;
    buf_sli_p_t BUF_SLI_p[Nsli_p_max];
    buf_sli_or_t BUF_SLI_or[Nsli_or_max * Npar_or];
    buf_sli_sm_t BUF_SLI_sm[Nsli_sm_max];
	buf_sli_p_t B_SLI_p[4];
    buf_sli_or_t B_SLI_or[50];
    int Nz_sli_p, Nz_sli_sm, Nz_sli_or;
	int Nz_sli_p_n, Nz_sli_sm_n, Nz_sli_or_n;
	int zp_p, zp_or, zp_sm,
		n_p, n_or, n_sm;
	int Nzp, Nzor, Nkp, Nkor;
	/* Данные буфера СЛИ не определены */
    int p_no_sli;
	stat_control_t stat_control;

	struct{
		int pbx_sb, Nsb;
	}sboi;
}
buf_sli_t;

typedef struct
{
    int Ncel, n_k;
#ifdef _TEST_TIME
	double t_27;
#endif
}
BUF_TR_attr_t;

typedef struct
{
    BUF_TR_attr_t attr;
    m32_t par_32[N_M32_max];
}
M_32_t;

/*
 * Параметры накопления данных в технологических циклических
 * буферах покадрово формируемых однотипных выходных структур
 * (ОВС, например записи каталогов М32). Кроме параметров,
 * структура данных буфера содержит циклически заполняемые
 * подмассив атрибутов покадровых записей и подмассив ОВС.
 */
typedef struct
{
    int init_flag; /* флаг инициализации буфера */
    int max1;      /* предельное число кадров для покадровых записей */
    int max2;      /* предельное число однотипных выходных структур */
    int count_nk_cel; /* общее число кадров с записями */
    int buf_nk_cel;/* число кадров с записями в буфере */
    int count_cel; /* общее число экземляров ОВС за период накопления */
    int buf_cel;   /* текущее число экземляров ОВС в буфере */
    int start_attr;/* начальный индекс по подмассиву атрибутов */
    int last_attr; /* конечный индекс по подмассиву атрибутов */
    int start_ind; /* начальный индекс по подмассиву ОВС */
    int last_ind;  /* конечный индекс по подмассиву ОВС */
}
BUF_TR_vars_t;

/*
 * Лимиты ресурсов для накопления М32:
 * *_MAX1 число кадров, с которых возможен сбор М32
 * *_MAX2 общее число М32, возможных для сбора
 */
#ifdef RAB_ZONE_FCO
#define BUF_TR_MAX1     FCO_KADRS_MAX
#else
#define BUF_TR_MAX1     210
#endif
#define BUF_TR_MAX2     (N_M32_max * 20)

typedef struct
{
    BUF_TR_vars_t vars;
    BUF_TR_attr_t attr[BUF_TR_MAX1];
    m32_t par_32[BUF_TR_MAX2];
}
buf_m32_t;

typedef struct
{
    double SHka, DLka, Rka/*, SHTnav, DLTnav*/;
    char Data[12];
    int Nka;
    int Nobn, Nsopr, Nsb_sop, Nsb_sel,
        Ncat_b, N_okr[10], Nsel[5];
}
d_pr_t;

typedef struct
{
    double Tk;
    int n_r;
    Pix_t pix[Ntot];
    int fr_n_r[MAX_FRAGM_FKP4];
}
R1_t;

typedef struct
{
    int n_r;
    Pix_t *pix;
}
toR1_t;

typedef struct
{
    int n_r;
    poPix_t pix[poNtot];
    int fr_n_r[MAX_FRAGM_FKP4];
}
poR1_t;

typedef struct
{
    int n_r;
    poPix_t *pix;
}
_poR1_t;

/* Пороговые характеристики сигнала в зоне кадра */
typedef struct
{
    /* Минимальная амплитуда в R1 */
    unsigned short h;
    /* Минимальный номер фильтра */
    unsigned short k;
#ifdef ZONE_HIST_CAN
    /* Гистограмма каналов (номеров фильтра) сигнала в зоне по X1 */
    unsigned short X1hist_can[Kn];
#ifdef ZONE_HIST_CAN_MAX
    /* Максимальный по X1 канал в зоне */
    int max_k;
#endif
#endif
#ifdef H_ZONE_STAT
    /* Приведенная минимальная амплитуда в R1 */
    double h_priv;
    /* Матожидание и скв.отклонение сигнала в зоне по X1*/
    double mato, sigm;
    /* Гистограмма каналов в зоне по R1 */
    int R1hist_can[Kn];
    /* Номер минимального канала постановки на сопровождение по R1 (экспериментально) */
    int min_k;
#endif
}
Hzone_t;

typedef struct
{
    Hzone_t z[Nzs_max][Nzo_max];
}
H_t;

typedef struct
{
    Hzone_t z[poNzs_max][Nzo_max];
}
poH_t;

/* Описывает обрабатываемую построчно область в кадре */
typedef struct
{
    /* Минимальный и максимальный индексы строк */
    int i_min, i_max;
    /* Минимальный и максимальный индексы столбцов */
    struct {
        int j_min, j_max;
    } span[poNy_max];
}
scope_t;

typedef struct
{
    int i_pix, x0, x1, nom, Apr, y;
}
Par_obs_t;

typedef struct
{
    int n_obs;
    //    Par_obs_t par_obs[Ntot];
    /* Индекс 0 резервируется, чтобы не было противоречия с Apr = 0 */
    Par_obs_t par_obs[Ntot + 1];
}
K_obs_t;

typedef struct
{
    int y_otm, i_obs_0, i_obs_1, x_min, x_max;
}
Par_str_t;

typedef struct
{
    int n_str;
    Par_str_t par_str[Ny_max];
}
K_str_t;

typedef struct
{
    int i_otm_0, i_otm_1, nom_otm;
}
Par_otm_t;

typedef struct
{
    int n_otm;
    Par_otm_t par_otm[Ntot];
}
K_otm_t;

/* Признаки целеподобности объединенной отметки */
typedef struct
{
    unsigned int max1sosed: 1;      /* максимумом на краю */
    unsigned int _2npix_ne2x1: 1;   /* 2-х пиксельная не в одной строке */
    unsigned int Dx_lt_Dy: 1;       /* Dx < Dy */
    unsigned int _2max: 1;          /* не соседний второй максимум */
    /* не согласованы номер канала (амплитуда) и размер (Dx, Dy) */
    unsigned int ogrDxDy: 1;        /* превышены ограничения на Dx, Dy */
    unsigned int porog_nevyazki: 1; /* невязка превышает порог */
    unsigned int n_pix_n_can: 1;    /* 2-х пиксельная с N канала < 6 */
    unsigned int celepod: 1;        /* признак целеподобности */
    unsigned int: 24;               /* чтобы размер структуры был 4 байта */
}
pr_celepod_t;

#define PAR_OTM_COM \
    double Af;\
    short n, x, y;\
    short Dx, Dy, n_pix

/* Строка и столбец по зонам кадра, распределение отметок по каналам */
#define PAR_OTM_NGC \
    short zm, zn;\
    hist_can_t hist_can

typedef struct
{
    PAR_OTM_COM;
    PAR_OTM_NGC;
    short x_min, y_min;
    int nom, A_pr_U, p_u;
    short Dx1, Dy1;
#ifdef _PKOOI_O2
	int p_filt;
#endif
    int i_otm_0;
    double Nevyazka;
    /* Признаки целеподобности */
    pr_celepod_t pr_celepod;

    /* Число связанных отметок R1 из зон с неблагоприятными условиями (НБУ) */
    int num_nbu;
}
Par_Lb_t;

typedef struct
{
    int n_lb;
    int hist_can[Kn];
    int hist_can_1pix[Kn];
    /* Гистограмма по числу пикселов для отметок с номером канала > 3 */
    int hist_n_pix[Nzd_max + 1];
    /* Число отметок с Dx < Dy */
    int histDx_lt_Dy[Kn];
    /* Число 2-х пиксельных отметок не в одной строке */
    int num2npix_ne2x1;
    /* Число отметок с максимумом на краю */
    int num_max1sosed;
    /* Число отметок с не соседним вторым максимумом */
    int num2max;
    /* Число отметок с превышенными ограничениями на Dx, Dy */
    int num_ogrDxDy;
    /* Число отметок, у которых невязка превышает порог */
    int num_porog_nevyazki;
    /* Число 2-х пиксельных отметок с номером канала меньше 6 */
    int num_n_pix_n_can;
    /* Число отметок из канала старше 3 */
    int num_z;
    /* Число целеподобных отметок */
    int num_celepod;
    /* Число отметок, имевших локальные максимумы */
    int num_otm_loc_max;
    /* Число локальных максимумов */
    int num_loc_max;
    /* Число целеподобных отметок по зонам первичной обработки */
    unsigned char z[Nzs_max][Nzo_max];
    unsigned char z_celepod[Nzs_max][Nzo_max];

    Par_Lb_t Lb[Ntot];
}
U10_t;

typedef struct _par_otm4ngc
{
    PAR_OTM_COM;
    PAR_OTM_NGC;
}
par_otm4ngc_t;

typedef struct _otm4ngc_U10
{
    int n_lb;
    par_otm4ngc_t Lb[Ntot];
}
otm4ngc_U10_t;

typedef struct
{
    int i_lb0, i_lb1, x_min, x_max, i_x_min, i_x_max, n_lby;
}
Par_y_t;

#ifdef _RASTR
// Буферная зона для выхода отметок за пределы кадра при компенсации растра
#define iRastr_delta_str 100
#else
#define iRastr_delta_str 0
#endif

typedef struct
{
    int N_y, y_min, y_max;
    Par_y_t par_y[Ny_max + 2 * iRastr_delta_str];
}
P_U10_t;

typedef struct {
    double t, R;
    int A, da, db;
    int x, y;
}
par_otm_jv_t;


#define MAX_KADR_1ST 40

#define Notm_jv_max  300//150 /* По крайней мере на 500 секунд */

#define NUM_P_OKR 22
typedef struct
{
    int nom_tr;
    double tk0, t0, t_pt, t_pr, t_sopr, ts_pred, t0_pr;
    int x0, y0, x_pt, y_pt, x_pred, y_pred;
    int x_end[3], y_end[3];
    int x_start[2], y_start[2], xend, yend;
    int k_end[3];
    int k_start[2], kend;
    double x_pr, y_pr;
    double Af, A_pr, A_pt;
#ifdef _PKOOI_O2
    double A_prw[4];
	double Ssigm;
    int N_Recalc1;
#else
    double A_prw[3];
#endif
    double A1_max, A2, A3;
    double a0, a1, b0, b1, c0, c1, a0_pred, a1_pred, b0_pred, b1_pred;
    int dx, dy;
    int N, N_can, Npr[3], iProp, Nst;
    int Ndef_pdr, Ndef_pdr_max, Ndef[3];
    double W[3], Wmax[3], SW23max;
    double a0_end[3], a1_end[3], b0_end[3], b1_end[3], a0end, a1end, b0end, b1end;
    double t_end[3], tend;
    int P;
    double L[3], S1, S2, S3;
    double S1a, S2a, S3a;
    int P_okr[NUM_P_OKR];
    char Sms[12];
    double V, R, T, Lr, W_1st;
    double Sdelta_ti, Sdelta_tj;
    int m, n;
    int cnt_napr_x, cnt_napr_y;
    int napr_x, napr_y;
    int tfon; /* 0 - ночь, 1 - день, 2 - неблагоприятный */
    int Dx, Dy, n_pix;
    int N_M;
    int num_ne_celepod[3];

    /* Селекция по динамике амплитуды первой ступени */
    int  N_can_1st[MAX_KADR_1ST];
    double Af_1st[MAX_KADR_1ST];
    double Af_c1;

    //par_otm_jv_t par_otm_jv[Notm_jv_max];

    int n_ror;
    /* Признак геометрического предблика */
    int pr_pbl;
    /* Число отметок траектории из зон с НБУ */
    int num_nbu;
    int p_shpk;
    /*Доработка в части определения момента перехода с 1-й ступени на 2-ю*/
    double W4, Wmax4, t1max, nev;
    int K1max;
    int cnt_NM2;
    /***************************/
    double a0_b[2], a1_b[2], b0_b[2], b1_b[2], a2_b[2], b2_b[2];
    /* Первая точка - JV подобная */
    int flagJVpod;
	/* Для наземной обработки */
	double Sx, Sy, Sz, St, Sxt, Syt, St2, Sxt2, Syt2;
	double St3, St4, SA, SAt, St_A, St2_A;
	double a2, b2;
#ifdef HIST_CAN_TO
    hist_can_t hist_can;
#endif
	/* учет сбоев */
	int Nsb_kd, Nsb_fr, Nsb_po, Nb_sli, Nsb_sdv, Nsb_pdr;
	int p_per;//1-tr из Q_per
	int Pp_upk;//признак попадания точки прогноза в УПК
	int Pvl_upk;//признак влета цели в УПК
	int Pvl_upk_etap; //Этап, на котором цель влетает в УПК
	int Pvil_upk;//признак вылета цели из УПК
	int p_per_vn;//внешний признак перенацеливания (для ПКООИ)
	double psi_Z, psi_Y;
	int N_per;
#ifdef _PKOOI_O2
	int N_koor_podr;
#endif
	int p_def1, p_def2;
#ifdef	_TEST_TIME
	double t0_sev;
#endif
//    int pad; /* Выравнивание на границу 8 байт */
}
Par_tr_t;

typedef struct
{
    int N_tr;   /* Общее число на сопровождении */
    int N_tr_s; /* Осталось на сопровождении с предыдущего кадра ("старые") */
    /* Не поставлено на сопровождение по лимиту Ncel_max */
    int N_tr_okr; /* Число сброшенных по подкраске, по-возможности, размещаются в хвосте */
    double tk;
    Par_tr_t par_tr[Ncel_max];
	par_otm_jv_t par_otm_jv[Ncel_max][Notm_jv_max];
}
Cat_tr_t;

#ifdef PR_STROB_EXP

#define PR_STROB_MAX 100

typedef struct
{
    unsigned int N_pr; /* Общее число */
	struct {
		unsigned int x_pr, y_pr;
	} strobs[PR_STROB_MAX];
}
Pr_strobs_t;
#endif

typedef struct
{
    int nom_b;
    int nom_stp, p_cam, p_cam1, p_soob, p_d;
    double t_obn, t_sopr, t[4];
    int x0, y0, x_pt, y_pt;
    double a0, a1, a2, b0, b1, b2;
    double V, R, T, Lr, W_1st;
    int pr_pbl, num_nbu, num_nc_1st;
    int cnt_napr_x, cnt_napr_y;
    /* Для идентификации */
    int p_par, nom_c, nom_predv_soob;
    double nev;
//#ifdef _ONO
    double alfa0, beta0, alfa_pt, beta_pt;
	/* для наземной обработки*/
	double a01, a11, a21, b01, b11, b21;
	double a02, a12, a22, b02, b12, b22;
//#endif
#ifdef HIST_CAN_TO
    hist_can_t hist_can;
#endif
#ifdef _TEST_TIME
	time_tr_sev_t time_tr_sev;
#endif
}
Par_b_pix_t;

typedef struct
{
    int N_b;
    int pad; /* Выравнивание на границу 8 байт */
    Par_b_pix_t par_b[N_B_max];
}
Cat_B_pix_t;

typedef struct
{
    int N_b;
    int cnt_lost;
    Par_b_pix_t par_b[N_Bprit_max];
}
Cat_Bprit_t;

typedef struct
{
    int x, y, sx, sy;
}
z_t;

typedef struct
{
    int Nz, Nzx, Nzy;
    z_t z[Nzk_max];
}
Z_t;

typedef struct
{
    short a;
    short str, ots;
}
mtot_t;

#ifdef _PKOOI_O2
typedef int Tlp_t[Nf][Qn];
#endif
typedef int Tnp_t[Nf][Kn][Qn];
typedef int b_f_t[][3][11];

/* Количество точек, описывающих области блика */
#define N_gbl  8
#define K_bl   8

/* Структура массива параметров областей блика */
typedef struct
{
	double sh, dl;
}
Tb_t;

#define Mb_COM \
    /* Координаты центра UPK */ \
    double alfa_upk; \
    double beta_upk; \
	double psi_Z, psi_Y; \
    double alfa_tzo; /* Азимут ТЗО */ \
    double beta_tzo; /* Угол места ТЗО */ \
    double alfa_ka;  /* Азимут подспутниковой точки */ \
    double beta_ka;  /* Угол места подспутниковой точки */ \
    double r_ka;     /* Модуль радиус-вектора КА */ \
    double r1;       /* Малая полуось эллипса центрального блика */ \
    double r2;       /* Большая полуось эллипса центрального блика */ \
    double fi;       /* Угол наклона большой полуоси эллипса к экватору */ \
    double alfa_b;   /* Азимут центра окружности пригоризонтного блика */ \
    double beta_b;   /* Угол места центра окружности пригоризонтного блика */ \
    double alfa_pb;   /* Азимут центра окружности пригоризонтного предблика */ \
    double beta_pb;   /* Угол места центра окружности пригоризонтного предблика */ \
    double r_b;      /* Радиус окружности горизонтного блика */ \
    double p0;       /* Расстояние от ТЗО до подспутниковой точки */ \
    double alfa_l;   /* Азимут центра Луны */ \
    double beta_l;   /* Угол места центра Луны */ \
 \
    double ma[9];    /* Матрица пересчета из */ \
    double ek[3];    /* Единичный вектор КА */ \
 \
    /* Широта и долгота КА, Солнца и ТЗО */ \
    struct { \
        double shk, dk, shs, ds, ftzo, ltzo; \
    } sli_vih; \
	int pr_out;      /* Признак "центр снаружи" для пригоризонтного блика */ \
    int pr_tzo;      /* Признак наличия центрального блика */ \
    int pr_gor_bl   /* Признак наличия горизонтного блика */

/* Структура массива параметров областей блика */
typedef struct
{
    Mb_COM;

	/* Координаты центра УПК в пикселах ШПК */
    int Nstr_c_upk, Ncol_c_upk;

#ifdef _PKOOI_O2
    double sh_nav_upk;
    double dl_nav_upk;

	int ki; //Число граничных точек (для XKO.OH.5.5)
	double Zhd[5][2]; //Массив координат граничных точек УПК (для XKO.OH.5.5)
	double Zhd_spk[16][2]; //Массив координат граничных точек ШПК (для XKO.OH.5.6)

	struct {
		Tb_t T_gr[N_gbl];
		Tb_t T_cn[K_bl];
	} Gr_bl;
#endif
#ifndef _MultiCore
    int bukvaFU; /* буква типа фоновых условий: n, d, b, e */
#endif
}
Mb_t;

typedef struct
{
    /* Положение УПК(ФКПЧ) из паспорта кадра */
    unsigned int Nstr_VL_fr; //* номер строки для верхнего левого угла фрагмента
    unsigned int Ncol_VL_fr; //* номер столбца для верхнего левого угла фрагмента
    unsigned short Nstr_c; //* номер строки в кадре ШПК для центрального элемента кадра УПК
    unsigned short Ncol_c; //* номер столбца в кадре ШПК для центрального элемента кадра УПК

    int pr_zap_n_tr;

    int nom_tr;
    double tk, t_1st, t0, t0_pr;
	int x_fr, y_fr, x_pr_u, y_pr_u, x_pr_f, y_pr_f;
    int n, x0_u, y0_u, x0_f, y0_f;
    double A_pr, A1_max, a0_end_u, a1_end, a2_end, b0_end_u, b1_end, b2_end;
	double a0_end_f, b0_end_f;
	int x_pt_sh, y_pt_sh, x_pt_u, y_pt_u;
	double a1_sh, a2_sh, b1_sh, b2_sh, psi_Z, psi_Y;
    int nom_stp, P;
	//-------------------
	double ts;
	int P_cel, P_rej;
	int P_per, P_rastr;
	int P_cam_na4,i_tr,p_zap_tr;
}
Q_per_t;

#define Max_zap_buf_per 10
typedef struct
{
	int n_zap;
	struct{
		double T;
		unsigned short Kk;
	}par_k[Max_zap_buf_per];
}buf_k_t;

typedef struct
{
	int n_zap;
	struct{
		double T;
		int x_cen, y_cen, x_fr, y_fr;
		int R;
	}par_coor_fr[Max_zap_buf_per];
}buf_upk_t;

/* № адреса/подадреса информационных сообщений ЦБК */
#define ADDR_BSO_SPK 23 /* канал БСО обработки ШПК */
#define ADDR_BSO_UPK 24 /* канал БСО обработки УПК */
#define ADDR_USU     11 /* УСУ БКОИ */
#define SUBADDR_i01  3 /* Служебная информация БАО и управление режимами */
#define SUBADDR_i02  4 /* Информация от БАО-В */
#define SUBADDR_i03  5 /* Параметры внешних объектов */
#define SUBADDR_i04  6 /* Программная информация об ориентации КА */
#define SUBADDR_i05  7 /* Параметры движения центра масс */
#ifndef MKO_DIAP_SA
#define SUBADDR_i06  8 /* Измеренная информация об ориентации КА (из УКП) */
#else
#define SUBADDR_i06  19
#endif
#define SUB_USU_i07  2 /* Команды управления резервом в режиме непосредственного управления */
#define SUBADDR_i08  9 /* Координаты реперных наземных объектов с МКП */
#define SUBADDR_i09 10 /* Информация управления УПК с МКП */
#define SUBADDR_i10 11 /* Массив данных с МКП для БКОИ */
#define SUBADDR_i11 12 /* Массив программной информации с МКП для БКОИ (ОПО БСО БКОИ и СПО-БО) */
#define SUBADDR_i12 13 /* Время UTC */
#define SUB_USU_i13  3 /* Команды управления режимами БСИ БКОИ */
#define SUB_USU_i14 18 /* Команды задания левой границы полосы передаваемой информации ШПК и УПК БАО в БСИ */
#define SUB_USU_i15  4 /* Команды управления режимами БС БАО БКОИ */
#define SUBADDR_i16 14 /* Информация БКОИ для управления режимом работы УПК */
#define SUB_USU_i17  1 /* Информация оперативного контроля УСУ БКОИ */
#define SUBADDR_i18 16 /* Информация оперативного контроля СПО-БО */
#define SUBADDR_i19 15 /* Информация для БРТК */
#define SUBADDR_i20 17 /* Информация результатов обработки массива И11 */
#define SUBADDR_i21 30 /* Информация циркулярного возврата данных */
#define SUBADDR_i22  0 /* Команды управления */
#define SUBADDR_i23 18 /* Информация для ЦБК БКУПИ о И19 */

#define NUM_BSO_MASK 0x7 /* маска номера канала БСО на шине адреса МКО */
#define BSO_SPK (ADDR_BSO_SPK & NUM_BSO_MASK) /* канал БСО обработки ШПК */
#define BSO_UPK (ADDR_BSO_UPK & NUM_BSO_MASK) /* канал БСО обработки УПК */

/* И1. Служебная информация БАО и управление режимами (УПК) */

typedef struct
{
    /* И1.1-5 */
    unsigned short reserve0: 11; /* 1/9-19 */
    unsigned short SPN_UPK: 1;   /* Включение системы перенацеливания: 1/8 16ВСПН-ОК, 0/1 – отключена/Включена */
    unsigned short SPN_UPK_Z: 1; /* Режим перенацеливания по оси Z: 1/7 16ПН2-ОК */
    unsigned short SPN_UPK_Y: 1; /* Режим перенацеливания по оси Y: 1/6 16ПН1-ОК */
    unsigned short sostSZK: 1;   /* Состояние СЗК: 1/5 16ЗСЗК-ОК, 0/1 – Открыты/Закрыты */
    unsigned short rastrUPK: 1;  /* Текущий режим растра УПК: 1/4 15ВРФ2-ОК, 0/1 – полного/фрагментарного */

    /* И1.6-7 Текущее положение угла перенацеливания */
#ifdef OLD_BAO_SLI01
    unsigned
#endif
    short psiY; /* По Y оси: 2/4-19 16ТУПН1-ТМ (Угол PSIy), -30600: 30600 */
#ifdef OLD_BAO_SLI01
    unsigned
#endif
    short psiZ; /* По Z оси: 3/4-19 16ТУПН2-ТМ (Угол PSIz), -30600: 30600 */

    /* И1.8-16 Признаки назначения режима (для ФК БАО за закрытыми крышками) */
#ifdef OLD_BAO_SLI01
    unsigned short reserve1: 8;   /* 4/12-19 */
    unsigned short bsiB3: 1; /* В3 БСИ БКОИ: 4/11 1-ВКЛ; 0-ВЫКЛ */
    unsigned short bsiA4: 1; /* А4 БСИ БКОИ: 4/10 1-ВКЛ; 0-ВЫКЛ */
    unsigned short bsiA2: 1; /* А2 БСИ БКОИ: 4/9 1-ВКЛ; 0-ВЫКЛ */
    unsigned short bsiA1: 1; /* А1 БСИ БКОИ: 4/8 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoUPKtt: 1; /* ФК УПК с включенным источником (тест-таблица): 4/7 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoSPKtt: 1; /* ФК ШПК с включенным источником (тест-таблица): 4/6 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoUPK: 1; /* ФК УПК с выключенным источником: 4/5 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoSPK: 1; /* ФК ШПК с выключенным источником: 4/4 1-ВКЛ; 0-ВЫКЛ */
#else
    unsigned short reserve1: 7;   /* 4/13-19 */
    unsigned short bsiA4: 1; /* А4 БСИ БКОИ: 4/12 1-ВКЛ; 0-ВЫКЛ */
    unsigned short bsiA2: 1; /* А2 БСИ БКОИ: 4/11 1-ВКЛ; 0-ВЫКЛ */
    unsigned short bsiA1: 1; /* А1 БСИ БКОИ: 4/10 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoUPKtt: 1; /* ФК УПК с включенным источником (тест-таблица): 4/9 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoSPKtt: 1; /* ФК ШПК с включенным источником (тест-таблица): 4/8 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoUPK: 1; /* ФК УПК с выключенным источником: 4/7 1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoSPK: 1; /* ФК ШПК с выключенным источником: 4/6 1-ВКЛ; 0-ВЫКЛ */
    unsigned short baoUPK: 1; /* Признак включения УПК БАО: 4/5 1-ВКЛ; 0-ВЫКЛ */
    unsigned short baoSPK: 1; /* Признак включения ШПК БАО: 4/4 1-ВКЛ; 0-ВЫКЛ */
#endif
    /* И1.17 Требуемое положение камеры УПК */
    unsigned short psiYf0: 16; /* По Y оси: 5/4-19 (Угол PSIy), рад. -0.15: 0.15 */
    unsigned short psiYf1: 16; /*           6/4-19, старшая часть */
    unsigned short psiZf0: 16; /* По Z оси: 7/4-19 (Угол PSIz), рад. -0.15: 0.15 */
    unsigned short psiZf1: 16; /*           8/4-19, старшая часть */

    /* И1.18 Требуемое положение фрагмента в кадре УПК */
    unsigned short iFR: 16; /* Строка iFR: 9/4-19, 0 - 1039 */
    unsigned short jFR: 16; /* Отсчет jFR: 10/4-19, 0 - 6560 */

    /* И1.19 Признаки управления с МКП */
    unsigned short reserve2: 12; /* 1/8-19 */
    unsigned short PN_UPK_K4: 1;  /* Переход от полного растра к фрагменту и его перенацеливание в пределах УПК по ЦПО (К4): 11/7,
       1- режим разрешен, 0- режим не разрешен */
    unsigned short PN_UPK_K3: 1;  /* Перенацеливание УПК по ЦПО с последующим возвратом в исходное положение  (К3): 11/6,
       1- режим разрешен, 0- режим не разрешен */
    unsigned short GeoUPK_K2: 1;  /* Отслеживание заданной ГЕО-точки с помощью УПК и фрагмента  (К2): 11/5,
       1- отслеживание задано, 0- отслеживание не задано */
    unsigned short rastrUPK_K1: 1;  /* Полный растр / фрагмент (К1): 11/4,
       1- полный растр с возможным переходом по ЦПО на фрагмент, 0- фрагмент постоянно */

    /* И1.20 Координаты заданной точки на поверхности Земли */
    unsigned short Fi_f0: 16; /* Широта:   12/4-19 (Fi) (0,01 гр.)	-90 +90,
                         значение 0 соответствует -90, 1 - -89.99, и т.д. */
    unsigned short Fi_f1: 16; /*           13/4-19, старшая часть */
    unsigned short Lya_f0: 16; /* Долгота: 14/4-19 (Lya) (0,01 гр.)	0 360,
                         значение 0 соответствует 0, 1 - 0.01, и т.д. */
    unsigned short Lya_f1: 16; /*          15/4-19, старшая часть */
    unsigned short RUPK_f0: 16; /* Радиус допустимых отклонений (RUPK): 16/4-19, км 0 20000 */
    unsigned short RUPK_f1: 16; /*          17/4-19, старшая часть */
}
CBK_i01_t;

#ifdef OLD_BAO_SLI01
#define SZK_3AKP  0 /* Состояние СЗК: Закрыты */
#define SZK_OTKP  1 /* Состояние СЗК: Открыты */
#else
#define SZK_3AKP  1 /* Состояние СЗК: Закрыты */
#define SZK_OTKP  0 /* Состояние СЗК: Открыты */
#endif

#define rastrUPK_POLNR 0 /* режим полного растра УПК */
#define rastrUPK_FRAGM 1 /* режим фрагментарного растра УПК */

#define spUPK_OTKL 0 /* система перенацеливания УПК отключена */
#define spUPK_VKL 1 /* система перенацеливания УПК включена */

#define OSZK_TRUE 1 /* Состояние СЗК: Открыты - истина */
#define OSZK_FALSE 0 /* Состояние СЗК: Открыты - ложь */

#define ZSZK_TRUE 1 /* Состояние СЗК: Закрыты - истина */
#define ZSZK_FALSE 0 /* Состояние СЗК: Закрыты - ложь */

#define modeUPK_POLNR 1 /* режим полного растра УПК */
#define modeUPK_FRAGM 2 /* режим фрагментарного растра УПК */

#define modeCPOfr_RAZR 1 /* режим образования фрагмента по ЦПО разрешен */
#define modeCPOfr_ZAPR 2 /* режим образования фрагмента по ЦПО запрещен */

#define modeGEO_VKL 1 /* работа БАО в режиме слежения включена */
#define modeGEO_OTKL 0 /* работа БАО в режиме слежения отключена */

#define modeCPO_RAZR 1 /* режим образования фрагмента по ЦПО разрешен */
#define modeCPO_ZAPR 0 /* режим образования фрагмента по ЦПО запрещен */

#define GOD_DHOB 2000

#define UTC_FIELDS \
    unsigned short ch1UTC: 1; /* Часы: 1/19, [2/4-7] */\
    unsigned short dayUTC: 5; /* Число: 1/14-18 */\
    unsigned short mesUTC: 4; /* Месяц: 1/10-13 */\
    unsigned short godUTC: 6; /* Год: 1/4-9 */\
    unsigned short secUTC: 6; /* Секунды: 2/14-19 */\
    unsigned short minUTC: 6; /* Минуты: 2/8-13 */\
    unsigned short ch2UTC: 4; /* Часы: [1/19], 2/4-7 */

/*
 * Время UTC в составе массивов от ЦБК (без миллисекунд),
 * размещается, начиная с границы слова данных (2 байта)
 * сообщения, передаваемого по МКО.
 */
typedef struct
{
    UTC_FIELDS
}
T_UTCp3s_t;

/* Время UTC в составе массивов от ЦБК с миллисекундами */
typedef struct
{
    UTC_FIELDS
    unsigned short mlsUTC: 10; /* Миллисекунды: 3/10-19 */
    unsigned short reserve: 6; /* Не используется: 3/4-9 */
}
T_UTCp3_t;

/* И2. Информация от БАО-В */

/*
 * И2.2 Параметры зарегистрированного сигнала и карта сработавших датчиков
 */
typedef struct
{
    /* Время события с шагом 0,25 мкс */
    unsigned short tst: 6; /* Старшая часть: 4/14-19 */
    unsigned short reserve0: 2; /* Резерв: 4/12-13 */
    unsigned short classSIS: 8; /* Класс события: 4/4-11 */
    /* Время события с шагом 0,25 мкс */
    unsigned short tml: 16; /* Младшая часть: 5/4-19 */
    /* Относительные координаты в диапазоне ± 100 с разрешением 5',
     * 0-7 и 249-255 соответствует выходу координат за диапазон */
    unsigned short YY: 8; /* YY: 6/12-19 */
    unsigned short XX: 8; /* XX: 6/4-11 */
    /* Карта сработавших датчиков. Единичное значение в разрядах
     * соответствует срабатыванию соответствующих датчиков БРГИ,
     * ДРИ, ДНИ, ДРС */
    unsigned short BRGI_1_1: 1; /* БРГИ-1.1: 7/19 */
    unsigned short BRGI_1_2: 1; /* БРГИ-1.2: 7/18 */
    unsigned short BRGI_2_1: 1; /* БРГИ-2.1: 7/17 */
    unsigned short BRGI_2_2: 1; /* БРГИ-2.2: 7/16 */
    unsigned short BRGI_3_1: 1; /* БРГИ-3.1: 7/15 */
    unsigned short BRGI_3_2: 1; /* БРГИ-3.2: 7/14 */
    unsigned short BRGI_4_1: 1; /* БРГИ-4.1: 7/13 */
    unsigned short BRGI_4_2: 1; /* БРГИ-4.2: 7/12 */
    unsigned short DRI_1_1: 1; /* ДРИ-2.1: 7/11 */
    unsigned short DRI_1_2: 1; /* ДРИ-2.2: 7/10 */
    unsigned short DNI_1: 1; /* ДНИ-1: 7/9 */
    unsigned short DRS_1: 1; /* ДРС-1: 7/8 */
    unsigned short DRI_2_1: 1; /* ДРИ-2.1: 7/7 */
    unsigned short DRI_2_2: 1; /* ДРИ-2.2: 7/6 */
    unsigned short DNI_2: 1; /* ДНИ-2: 7/5 */
    unsigned short DRS_2: 1; /* ДРС-2: 7/4 */
}
SEGM_SIS_t;

typedef struct
{
    /* И2.1 Заголовок СИС */
    unsigned short nomSIS: 12; /* Номер СИС: 1/8-19 */
    unsigned short numSIS: 3; /* Число событий в СИС: 1/5-7 */
    unsigned short mfSIS: 1; /* Молниевый фильтр: 1/4 */
    T_UTCp3s_t  tSIS; /* Время UTC: 2, 3 */
    /* И2.2 Параметры зарегистрированного сигнала и карта сработавших датчиков */
    SEGM_SIS_t SEGM_SIS[6]; /* Измерительные сегменты: 4-7, ..., 24-27 */
    unsigned short csumSIS: 16; /* Контрольная сумма: 28/4-19 */
}
CBK_i02_t;

/* И3. Параметры внешних объектов */

typedef struct
{
    /* И3.1 Радиус-вектор Солнца */
    double Xc; /* Координата Хс: 1-4 */
    double Yc; /* Координата Хс: 5-8 */
    double Zc; /* Координата Хс: 9-12 */
    /* И3.2 Радиус-вектор Луны */
    double Xl; /* Координата Хл: 13-16*/
    double Yl; /* Координата Хл: 17-20 */
    double Zl; /* Координата Хл: 21-24 */
    /* И3.3 Время */
    T_UTCp3s_t tUTC; /* Время UTC: 25-26 */
}
CBK_i03_t;

/* И4. Программная информация об ориентации КА */

typedef struct
{
    /* И4.1 Время привязки информации */
    T_UTCp3s_t t_p; /* Время UTCp3: 1-2 */
    /* И4.2 Матрица ориентации КА */
    float M[9]; /* x[3], y[3], z[3]: 3-20 */
    /* И4.3 Вектор угловых скоростей КА */
    float Om[3]; /* 21-26 */
    /* И4.4 Звездное время */
    float t_z; /* 27-28 */
}
CBK_i04_t;

/* И5. Параметры движения ЦМ */

typedef struct
{
    /* И5.1 Радиус-вектор КА */
    float rKA[3]; /* 1-6 */
    /* И5.2 Вектор скорости КА */
    float vKA[3]; /* 7-12 */
    /* И5.3 Вектор СКО определения ЦМ КА */
    float SKO[3]; /* 13-18 */
    /* И5.4 Время привязки информации */
    T_UTCp3s_t  t_p; /* Время UTCp3: 19-20 */
    /* И5.5 Признак использования АСН в расчётах */
    unsigned short pASN: 1; /* 21/4 */
    unsigned short reserve: 15; /* 21/5-19 */
}
CBK_i05_t;

/* И6. Измеренная информация об ориентации КА */

/* И6.8 Слово признаков достоверностей */
typedef struct
{
    /* Наличие */
    unsigned short pr_tochn: 1; /* признака точностных характеристик: 1/19 */
    unsigned short tochn_stab: 1; /* выполнения точности стабилизации: 1/18 */
    unsigned short tochn_or: 1; /* выполнения точности ориентации: 1/17 */
    unsigned short razvorot: 1; /* разворота: 1/16 */
    unsigned short GIVUS: 1; /* точностной готовности ГИВУС: 1/15 */
    /* Наличие признака разгрузки */
    unsigned short rGD: 1; /* с использованием ГД: 1/14 */
    unsigned short rGrav: 1; /* гравитационной: 1/13 */
    unsigned short rDDY: 1; /* с использованием ДДУ: 1/12 */
    unsigned short rTM: 1; /* с использованием ТМ: 1/11 */
    /* Наличие достоверных данных */
    unsigned short BOK3_3: 1; /* БОКЗ-3: 1/10 */
    unsigned short BOK3_2: 1; /* БОКЗ-2: 1/9 */
    unsigned short BOK3_1: 1; /* БОКЗ-1: 1/8 */
    unsigned short m4: 1; /* кинетического момента маховика 4: 1/7 */
    unsigned short m3: 1; /* кинетического момента маховика 3: 1/6 */
    unsigned short m2: 1; /* кинетического момента маховика 2: 1/5 */
    unsigned short m1: 1; /* кинетического момента маховика 1: 1/4 */
}
UKP_flags_t;

typedef struct
{
    /* И6.3 Матрица ориентации связанной СК относительно инерциальной,
     * полученная по результатам обработки измерений */
    float G[9]; /* Элементы матрицы G направляющих косинусов: 1-18 */
    /* И6.4 Угловые скорости 14Ф142 в СКК по измерениям ГИВУС */
    float Om[3]; /* Угловые скорости по каналам X,Y,Z: 19-24 */
    /* И6.5 Скорости вращения маховиков */
    float vM[4]; /* Маховики №№1-4: 25-32 */
    /* И6.6 Расчетный требуемый управляющий момент маховика */
    float mM[4]; /* Маховики №№1-4: 33-40 */
    /* И6.7 Признак работы ДУ */
    unsigned short pDY: 16; /* 41/4-19 */
    /* И6.8.1-2 Слово признаков достоверностей */
    UKP_flags_t flags; /* 42/4-19 */
}
UKP_DATA_t;

#define NUM_TAKT_UKP 5
typedef struct
{
    /* И6.1 КК (Контрольный код) */
    unsigned short KK:16; /* 1/4-19 */
    /* И6.2 Время привязки информации */
    T_UTCp3_t  t_p; /* Время UTCp3: 2-4 */
    /* И6.3-6.8.2 Данные 5-ти тактов БКУ УКП */
    UKP_DATA_t UKP_DATA[NUM_TAKT_UKP]; /* 5-214 */
    /* И6.8.3 Прочие параметры ориентации */
    unsigned short dopPar_or[37]; /* 215-251 */
    /* И6.8.4 КС */
    unsigned short KC:16 /* 252/4-19 */;
}
CBK_i06_t;

/* И10. Информация настраиваемых параметров СПО-БО */
#define CBK_i10_SZ (31 * 32 * sizeof (short))
typedef struct
{
    unsigned char data[CBK_i10_SZ];
}
CBK_i10_t;

/* И11. Массив программной информации с МКП для БКОИ (ОПО БСО БКОИ и СПО-БО */
#define CBK_i11_MSG_MAXSZ (32 * sizeof (short))
#ifndef _LOC_joinFon
#define CBK_i11_MSGS_MAX  (96)
#else
#define CBK_i11_MSGS_MAX  (129)
#endif
#define CBK_i11_SZ (CBK_i11_MSGS_MAX * CBK_i11_MSG_MAXSZ)
#define CBK_i11_ti_PMZ 0x1 /* Тип информации - программный модуль замены (ПМЗ) */
#define CBK_i11_ti_COM 0x2 /* Тип информации - команды для СПО-БО */
#define CBK_i11_COM_USE_DATA 0xF0F0 /* Команда для СПО-БО - применить данные */
#define CBK_i11_COM_DIS_CORR 0x0F0F /* Команда для СПО-БО - отклонить изменения */
#define CBK_i11_COM_MOD_PROM 0xFF0F /* Команда для СПО-БО - модифировать ПЗУ */
#define CBK_i11_COM_RR_DIAGN 0xFCCC /* Команда для СПО-БО - режим расширенной диагностики */
#define CBK_i11_CLEAR_PROM   0xF    /* Код предварительной очистки сектора ППЗУ с ПМЗ */
#define CBK_i11_HSZ (4 * sizeof (short)) /* Размер части И11, предшествующей ПМЗ */

typedef struct
{
    /* И11.1 Служебная информация */
    unsigned short ti: 2; /* Тип информации: 1/18-19, программный модуль замены – 0x1;
                                                             команды для СПО-БО – 0x2 */
    unsigned short num_words: 6; /* Количество слов в последнем информационном сообщении: 1/12-17, 1-32 */
    unsigned short num_msgs: 8;  /* Количество сообщений в информационном массиве: 1/4-11, 1 – 137 */

    unsigned short MK_size_0: 8; /* Размер массива коррекции в ОЗУ, младшая часть: 2/12-19, 0 – 4095 */
    unsigned short PZ_size: 8;   /* Размер программы записи в ППЗУ: 2/4-11, 0 - 255 */
    unsigned short reserve0: 12; /* Резерв: 3/8-19 */
    unsigned short MK_size_1: 4; /* Размер массива коррекции в ОЗУ, старшая часть: 3/4-7, 0 – 4095 */
    unsigned short reserve1;     /* Резерв для выравнивания CSUM на 4-х байтную границу : 4/4-19 */
    union {
        struct {
            unsigned short Command;  /* Команды для СПО-БО: 5/4-19, 61680 - применить данные:
                                                                     3855 - отклонить изменения;
                                                                    65295 - модифировать ПЗУ
                                                                    64716 - перейти в режим расширенной диагностики
                                      */
            unsigned short num_segm: 12; /* Номер сегмента СПО-БО в ТОПСЕГ: 6/8-19 */
            unsigned short clear_code:4; /* Задание очистки сектора ППЗУ: 6/4-7 */
            unsigned int addrPROM;   /* Адрес сегмента СПО-БО в ППЗУ: 7-8/4-19 */
            unsigned int CSUM;       /* Контрольная сумма: 9-10/4-19 */
        } com;
        unsigned short data[1]; /* Массив коррекции в ОЗУ + KC: 4 - */
    } inf;
}
CBK_i11_t; /* sizeof (CBK_i11_t) <= CBK_i11_MSG_MAXSZ */

/* И12. Время UTC */
typedef struct
{
    T_UTCp3s_t  tCM_ACH; /* Время UTC ближайшей секундной метки от АСН: 1-2 */
}
CBK_i12_t;

/* И16. Информация БКОИ для управления режимом работы УПК при сопровождении ЦПО */

#define REG_UPK_POLNR 1 /* режим полного растра УПК */
#define REG_UPK_FRAGM 0 /* режим фрагментарного растра УПК */

typedef struct
{
    unsigned short reserve0: 14; /* 1/6-19 */
    unsigned short RR: 1; /* 1/5 Режим растра УПК:
                             1- растр полный, 0- растр фрагментарный */
    unsigned short PS: 1; /* 1/4 Признак окончания (начала) сопровождения ЦПО:
                             1- нет сопровождения (окончено), 0- сопровождение ЦПО */
    /* Информация о положении кадра УПК в поле зрения ШПК */
#ifdef OLD_BAO_SLI01
    unsigned
#endif
    short Psi_y; /* Угол по оси Y: 2/4-19 (1,235962 угловой секунды, -30600 - +30600) */
#ifdef OLD_BAO_SLI01
    unsigned
#endif
    short Psi_z; /* Угол по оси Z: 3/4-19 (1,235962 угловой секунды, -30600 - +30600) */

    /* Информация о положении фрагмента в поле зрения УПК */
    unsigned short reserve1: 5; /* 4/15-19 */
    unsigned short iFMR: 11; /* Строка: 4/4-14, 0 - 1039 */
    unsigned short reserve2: 3; /* 4/17-19 */
    unsigned short jFMR: 13; /* Такт: 5/4-16, 0 - 6560*/
	T_UTCp3s_t  t_p;	/* Время UTC */

}
CBK_i16_t;

#define Nb2i01_max 2
typedef struct
{
	double tpr[Nb2i01_max];
	T_sev_t T_sev[Nb2i01_max];
	CBK_i01_t cbk_i01[Nb2i01_max];
    int nz_i01;
}
b2i01_t;

/* Определения кодов состояний обработки ПМЗ на всем БСО */
#define BSO_NONE_PMZ_I11  0 /* нет обработки ПМЗ */
#define BSO_WAIT_PMZ_I11  1 /* идет рассылка ПМЗ на ВМ */
#define BSO_FAIL_PMZ_I11  2 /* ошибка рассылки ПМЗ на ВМ */
#define BSO_GOT_PMZ_I11   3 /* на всех ВМ есть непрошитый ПМЗ */
#define BSO_WAIT_COM_I11  4 /* идет отработка команды на ВМ */
#define BSO_FAIL_COM_I11  5 /* отрицательный результат команды */
#define BSO_LUCK_COM_I11  6 /* положительный результат команды */
#define WAIT_I11(state)  (state == BSO_WAIT_PMZ_I11 || state == BSO_WAIT_COM_I11)

#define MAX_CDRS_WAIT_I11  3 /* Число кадров ожидания обработки И11 */

typedef struct
{
    /* 1 */
    unsigned short p_i10_proc: 1; /* И10 корректно обработан всеми ВМ */
    unsigned short p_i10_csum: 1; /* Контрольная сумма И10 корректна */
    unsigned short p_i10_0: 1;    /* И10 получен, к.сумма = 0 */
    unsigned short p_i10_CBK: 1;  /* И10 получен от ЦБК */
    unsigned short bsiA4: 1; /* А4 БСИ БКОИ:  1-ВКЛ; 0-ВЫКЛ */
    unsigned short bsiA2: 1; /* А2 БСИ БКОИ:  1-ВКЛ; 0-ВЫКЛ */
    unsigned short bsiA1: 1; /* А1 БСИ БКОИ:  1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoUPK: 1; /* ФК УПК с выключенным источником:  1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoUPKtt: 1; /* ФК УПК с включенным источником (тест-таблица):  1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoSPK: 1; /* ФК ШПК с выключенным источником:  1-ВКЛ; 0-ВЫКЛ */
    unsigned short fkbaoSPKtt: 1; /* ФК ШПК с включенным источником (тест-таблица):  1-ВКЛ; 0-ВЫКЛ */
    unsigned short PN_UPK_K4: 1;  /* Переход от полного растра к фрагменту и его перенацеливание в пределах УПК по ЦПО (К4):,
       1- режим разрешен, 0- режим не разрешен */
    unsigned short PN_UPK_K3: 1;  /* Перенацеливание УПК по ЦПО с последующим возвратом в исходное положение  (К3):,
       1- режим разрешен, 0- режим не разрешен */
    unsigned short GeoUPK_K2: 1;  /* Отслеживание заданной ГЕО-точки с помощью УПК и фрагмента  (К2):,
       1- отслеживание задано, 0- отслеживание не задано */
    unsigned short rastrUPK_K1: 1;  /* Полный растр / фрагмент (К1):,
       1- полный растр с возможным переходом по ЦПО на фрагмент, 0- фрагмент постоянно */
    unsigned short SPN_UPK: 1;   /* Включение системы перенацеливания: 16ВСПН-ОК, 0/1 – отключена/Включена */
    /* 2 */
    unsigned short sostSZK: 1;   /* Состояние СЗК: 16ЗСЗК-ОК, 0/1 – Открыты/Закрыты */
    unsigned short p_sb_ok: 1;   /* Нарушение циклограммы проведения ФК */
    unsigned short P_po_0: 1;   /* Назначение НР ПО cam 1*/
    unsigned short P_po_1: 1;   /* Назначение НР ПО cam 2*/
    unsigned short p_new_fon_po_0: 1;   /* Назначение CР ПО  cam 1*/
    unsigned short p_new_fon_po_1: 1;   /* Назначение CР ПО  cam 2*/
    unsigned short p_no_kadr_0: 1;   /* Пропуск кадровой информации */
    unsigned short p_no_kadr_1: 1;   /* Пропуск кадровой информации */
    unsigned short p_no_sli: 1;   /* Отсутствие буфера СЛИ */
    unsigned short P_to_0: 1;   /* Назначение НР TО cam 1*/
    unsigned short P_to_1: 1;   /* Назначение НР TО cam 2*/
    unsigned short p_M32: 1;   /* Фиксация объектов типа 1 */
    unsigned short p_M33: 1;   /* Фиксация объектов типа 2 */
    unsigned short p_i16_OD: 1;   /* Формирование команд i16 по одиночному объекту */
    unsigned short p_i16_NGC: 1;   /* Формирование команд i16 по групповому объекту */
    unsigned short p_ok_per: 1;   /* Окончание режима перенацеливания */

    unsigned short state_i11: 3;  /* Код состояния обработки И11 */
    unsigned short p_i11_csum: 1; /* Контрольная сумма И11 корректна */
    unsigned short p_i11_0: 1;    /* И11 получен, к.сумма = 0 */
    unsigned short p_end_i11: 1;  /* И11 получен от МКП */
    unsigned short p_io_i11: 1;   /* Идет прием И11 с МКП */
    unsigned short p_i11_reserve: 9;

    unsigned short reserve[9];
}
Buf_zna4_sob_t;

typedef struct{
	double t_pr;
	int p_fk_bao_tt_s;
	int p_fk_bao_s;
	int p_fk_bao_tt_u;
	int p_fk_bao_u;
	int A1;
	int A2;
}
buf_cbk_fk_bao_t;

typedef struct
{
	int p_n, p_ok;
	int n, p_sb;
}
par_ok_fk_t;

typedef struct
{
#ifdef OLD_BAO_SLI01
	unsigned
#endif
    short psiY, psiZ;
	unsigned short x_ug_f, y_ug_f;
	unsigned char rastrUPK_K1, K2, K3, K4;
}
par_UPK_t;

typedef struct
{
	int sostSZK;
	int p_izm[3];
	double t_pr;
	double psi_Z, psi_Y;
	int psiZ, psiY;
	/* номер столбца, строки верхнего левого угла фрагмента */
    unsigned int x_ug_f, y_ug_f;
	int rastrUPK;
	int SPN_UPK;
	unsigned char rastrUPK_K1, K2, K3, K4;
}
buf_upr_UPK_t;

/* И18. Информация оперативного контроля СПО-БО */

typedef struct
{
/* 18.2.1 Результаты тестирования ВМ */
    unsigned short tests_run16: 16; /* 7/4-19 - Признаки прохождения тестов,
                                      «1» – отработал, «0» – не отработал */
    unsigned short tests_run8: 8; /* 8/4-11 */

    unsigned short tests_res8: 8; /* 8/12-19 - Результаты тестирования,
                                      «1» – норма, «0» – отказ */
    unsigned short tests_res16: 16; /* 9/4-19 */
}
OK_tests_BM_t;

/* И18.2 Массив результатов тестирования по включению */
typedef struct
{
    OK_tests_BM_t OK_tests_BMs[4]; /* 7 - 18 */
//    OK_tests_BM_t OK_tests_BMu[4]; /* 19 - 30 */
}
OK_OPO_t;

/* 18.3.10,11 Массив ПО ФК, «1» – сбой, «0» – норма */
typedef struct
{
    /* Результаты ПО-ФК2 БАО */
    unsigned short FK2pBAO_2: 2; /* 22/18-19 - Результат режима ФК2 ВМ2,
                                      «2» – сбой, «1» – норма, «0» – не определен */
    unsigned short FK2modeBAO_2: 1; /* 22/17 - Признак назначения режима ФК2 ВМ2,
                                      «1» – назначен, «0» – не назначен */
    unsigned short FK2pBAO_1: 2; /* 22/15-16 - Результат режима ФК2 ВМ1,
                                      «2» – сбой, «1» – норма, «0» – не определен */
    unsigned short FK2modeBAO_1: 1; /* 22/14 - Признак назначения режима ФК2 ВМ1,
                                      «1» – назначен, «0» – не назначен */
    unsigned short FK2pBAO_0: 2; /* 22/12-13 - Результат режима ФК2 ВМ0,
                                      «2» – сбой, «1» – норма, «0» – не определен */
    unsigned short FK2modeBAO_0: 1; /* 22/11 - Признак назначения режима ФК2 ВМ0,
                                      «1» – назначен, «0» – не назначен */
    unsigned short reserve: 1; /* 22/10 */
    /* Результаты ПО-ФК1 БАО */
    unsigned short vskodBAO: 1; /* 22/9 - Признак допускового контроля для выборочного СКО разности сигнала,
                                      «1» – норма, «0» – сбой */
    unsigned short vmdBAO: 1; /* 22/8 - Признак допускового контроля для выборочной средней разности сигнала,
                                      «1» – норма, «0» – сбой */
    unsigned short vskoBAO: 1; /* 22/7 - Признак допускового контроля для выборочного СКО,
                                      «1» – норма, «0» – сбой */
    unsigned short vmBAO: 1; /* 22/6 - Признак допускового контроля для выборочного среднего,
                                      «1» – норма, «0» – сбой */
    unsigned short FK1stateBAO: 1; /* 22/5 - Признак исправности БАО,
                                      «1» – исправен, «0» – неисправен */
    unsigned short FK1doneBAO: 1;  /* 22/4 - Признак проведения ФК1 БАО,
                                      «1» – проведен, «0» – не проведен */
}
stateFK_t;

/* 18.3.13 Результаты работы ФК БАО (предварительный функциональный контроль за закрытыми крышками по тест-таблицам) */
typedef struct
{
    unsigned short Cnt3KrS_0: 4; /* 28/16-19 */
    unsigned short Cnt2KrS: 4; /* 28/12-15 - Количество отрицательных результатов проверок для ШПК по 2-ому критерию
                                      от 0 до 10 */
    unsigned short Cnt1KrS: 3; /* 28/9-11 - Количество отрицательных результатов проверок для ШПК по 1-ому критерию
                                      от 0 до 4 */
    unsigned short Rez4KrS: 1; /* 28/8 - Признак отрицательного результата проверки вписывания растра для ШПК (4-ый критерий)
                                      «0» – положит. «1» – отрицат. */
    unsigned short Rez3KrS: 1; /* 28/7 - Признак отрицательного результата проверки координатных искажений для ШПК (3-ий критерий)
                                      «0» – положит. «1» – отрицат. */
    unsigned short Rez2KrS: 1; /* 28/6 - Признак отрицательного результата проверки сохранности разрешающей способности
                                      ФПУ ЛИ-489Е и электронного тракта для ШПК (2-ой критерий)
                                      «0» – положит. «1» – отрицат. */
    unsigned short Rez1KrS: 1; /* 28/5 - Признак отрицательного результата проверки сохранности чувствительности
                                      ФПУ ЛИ-489Е и электронного тракта для ШПК (1-ый критерий),
                                      «0» – положит. «1» – отрицат. */
    unsigned short ObschRezS: 1; /* 28/4 - Признак отрицательного результата ФК БАО для ШПК,
                                      «0» – положит. «1» – отрицат. */
    unsigned short Cnt2KrU_0: 1; /* 29/19 - Количество отрицательных результатов проверок для УПК по 2-ому критерию
                                      от 0 до 6 */
    unsigned short Cnt1KrU: 3; /* 29/16-18 - Количество отрицательных результатов проверок для УПК по 1-ому критерию
                                      от 0 до 4 */
    unsigned short Rez4KrU: 1; /* 29/15 - Признак отрицательного результата проверки вписывания растра для УПК (4-ый критерий)
                                      «0» – положит. «1» – отрицат. */
    unsigned short Rez3KrU: 1; /* 29/14 - Признак отрицательного результата проверки координатных искажений для УПК (3-ий критерий)
                                      «0» – положит. «1» – отрицат. */
    unsigned short Rez2KrU: 1; /* 29/13 - Признак отрицательного результата проверки сохранности разрешающей способности
                                      ФПУ ЛИ-489Е и электронного тракта для УПК (2-ой критерий)
                                      «0» – положит. «1» – отрицат. */
    unsigned short Rez1KrU: 1; /* 29/12 - Признак отрицательного результата проверки сохранности чувствительности
                                      ФПУ ЛИ-489Е и электронного тракта для УПК (1-ый критерий),
                                      «0» – положит. «1» – отрицат. */
    unsigned short ObschRezU: 1; /* 29/11 - Признак отрицательного результата ФК БАО для УПК,
                                      «0» – положит. «1» – отрицат. */
    unsigned short Cnt4KrS: 5; /* 29/6-10 - Количество отрицательных результатов проверок для ШПК по 4-ому критерию
                                      от 0 до 31 */
    unsigned short Cnt3KrS_1: 2; /* 29/4-5 - Количество отрицательных результатов проверок для ШПК по 3-ому критерию
                                      от 0 до 56 */
    unsigned short FK_VypolnenU: 1; /* 30/19 - 1 - выполнен контроль по УПК */
    unsigned short FK_VypolnenS: 1; /* 30/18 - 1 - выполнен контроль по ШПК */
    unsigned short reserve0: 1; /* 30/17 - Резерв */
    unsigned short Cnt4KrU: 5; /* 30/12-16 - Количество отрицательных результатов проверок для УПК по 4-ому критерию
                                      от 0 до 29 */
    unsigned short Cnt3KrU: 6; /* 30/6-11 - Количество отрицательных результатов проверок для УПК по 3-ому критерию
                                      от 0 до 40 */
    unsigned short Cnt2KrU_1: 2; /* 30/4-5 - Количество отрицательных результатов проверок для УПК по 2-ому критерию
                                      от 0 до 6 */
    unsigned short reserve1: 16; /* 31/4-19 - Резерв */
}
resFK_BAO_t;

typedef struct
{
/* 18.3.3 Результаты контроля обмена по МКО с УСУ БКОИ */
    unsigned short flagM_VIX: 1; /* 7/19 - Признак выдачи результатов работы СПО-БО в БС УФК,
                                      «1» – сбой, «0» – норма */
    unsigned short ioMKO1: 1; /* 7/18 - Признак обмена по МКО,
                                      «1» – сбой, «0» – норма */
    unsigned short flagOK_YCY: 1; /* 7/17 - наличия  информации ОК УСУ,
                                      «1» – нет ОК, «0» – есть ОК */
    unsigned short initMKO1: 1; /* 7/16 - Признак инициализации МКО,
                                      «1» – отказ, «0» – норма */

/* 18.3.2 Результаты контроля обмена по МКО с ЦБК БКУПИ */
    unsigned short vdMKO0: 1; /* 7/15 - Признак состояния временной диаграммы
                                обмена по МКО, «1» – сбой, «0» – норма */
    unsigned short ioMKO0: 1; /* 7/14 - Признак обмена по МКО,
                                      «1» – сбой, «0» – норма */
    unsigned short flag_i06: 1; /* 7/13 - Признак наличия массива И6,
                                      «1» – нет И6, «0» – есть И6 */
    unsigned short flag_i05: 1; /* 7/12 - Признак наличия массива И5,
                                      «1» – нет И5, «0» – есть И5 */
    unsigned short flag_i04: 1; /* 7/11 - Признак наличия массива И4,
                                      «1» – нет И4, «0» – есть И4 */
    unsigned short flag_i03: 1; /* 7/10 - Признак наличия массива И3,
                                      «1» – нет И3, «0» – есть И3 */
    unsigned short flag_i01: 1; /* 7/9 - Признак наличия массива И1,
                                      «1» – нет И1, «0» – есть И1 */
    unsigned short initMKO0: 1; /* 7/8 - Признак инициализации МКО,
                                      «1» – отказ, «0» – норма */

/* 18.3.1 Результаты контроля внешних прерываний */
    unsigned short ranoCM: 1; /* 7/7 - Признак раннего сигнала СМ,
                                      «1» – ранний СМ, «0» – норма */
    unsigned short netCM: 1; /* 7/6 - Признак сигнала СМ в заданное время,
                                      «1» – нет СМ, «0» – норма */
    unsigned short ranoHK: 1; /* 7/5 - Признак раннего сигнала НК,
                                      «1» – ранний НК, «0» – норма */
    unsigned short netHK: 1; /* 7/4 - Признак сигнала НК в заданное время,
                                      «1» – нет НК, «0» – норма */

/* 18.3.5 Результаты контроля обмена по каналу FC с БС БАО У */

/* 18.3.5.4	Нарушение структуры кадра (по заголовкам фреймов) */
    unsigned short num_strokFCu: 1; /* 8/19 - Сбой количества строк,
                                      «1» – сбой, «0» – норма */
    unsigned short faz_manipFCu: 1; /* 8/18 - Сбой фазовой манипуляции,
                                      «1» – сбой, «0» – норма */

    unsigned short ioFCu: 1; /* 8/17 - Признак обмена (интегральный по кадру на основе информации аппаратных регистров),
                                      «1» – сбой, «0» – норма */
    unsigned short infoFCu: 1; /* 8/16 - Признак наличия информации в канале FC,
                                      «1» – сбой, «0» – норма */
    unsigned short initFCu: 1; /* 8/15 - Признак инициализации FC (начальные установки),
                                      «1» – сбой, «0» – норма */

/* 18.3.4 Результаты контроля обмена по каналу FC с БС БАО Ш */

/* 18.3.4.4	Нарушение структуры кадра (по заголовкам фреймов) */
    unsigned short BC_BAO_FCs: 1; /* 8/14 - Сбой штатной работы БС БАО,
                                      «1» – сбой, «0» – норма */
    unsigned short num_vsigFCs: 1; /* 8/13 - Сбой количества ЦВС в строке,
                                      «1» – сбой, «0» – норма */
    unsigned short num_strokFCs: 1; /* 8/12 - Сбой количества строк,
                                      «1» – сбой, «0» – норма */
    unsigned short faz_manipFCs: 1; /* 8/11 - Сбой фазовой манипуляции,
                                      «1» – сбой, «0» – норма */

    unsigned short ioFCs: 1; /* 8/10 - Признак обмена (интегральный по кадру на основе информации аппаратных регистров),
                                      «1» – сбой, «0» – норма */
    unsigned short infoFCs: 1; /* 8/9 - Признак наличия информации в канале FC,
                                      «1» – сбой, «0» – норма */
    unsigned short initFCs: 1; /* 8/8 - Признак инициализации FC (начальные установки),
                                      «1» – сбой, «0» – норма */

/* 18.3.3 Результаты контроля обмена по МКО с УСУ БКОИ */
    unsigned short tio_cmdYCY: 1; /* 8/7 - Признак контроля длительности обмена по выдаче команд в УСУ,
                                      «1» – сбой, «0» – норма */
    unsigned short tioM_VIX: 1; /* 8/6 - Признак контроля длительности обмена по выдаче результатов работы СПО-БО в УСУ,
                                      «1» – сбой, «0» – норма */
    unsigned short tioOK_YCY: 1; /* 8/5 - Признак контроля длительности обмена по приему ОК УСУ,
                                      «1» – сбой, «0» – норма */
    unsigned short cmdYCY: 1; /* 8/4 - Признак выдачи команд в УСУ,
                                      «1» – сбой, «0» – норма */

/* 18.3.3.9	Результаты работы программы контроля и управления УСУ БКОИ (команда управления резервом) */
    unsigned short ctrlYCY[3]; /* 9 - 11, «1» в разрядах - сбой, «0» в разрядах  – норма */

/* 18.3.4.5	Количество пропущенных фреймов */
    unsigned short num_prop_fr: 14; /* 12/6-19 */

/* 18.3.5 Результаты контроля обмена по каналу FC с БС БАО У */
/* 18.3.5.4	Нарушение структуры кадра (по заголовкам фреймов) */
    unsigned short BC_BAO_FCu: 1; /* 12/5 - Сбой штатной работы БС БАО,
                                      «1» – сбой, «0» – норма */
    unsigned short num_vsigFCu: 1; /* 12/4 - Сбой количества ЦВС в строке,
                                      «1» – сбой, «0» – норма */

    unsigned short flag_i12: 1; /* 13/19 - Признак наличия массива И12,
                                      «1» – нет И12, «0» – есть И12 */

/* 18.3.5.5	Количество пропущенных фреймов */
    unsigned short num_prop_fr_u: 14; /* 13/5-18 */

    unsigned short regUPK: 1; /* 13/4 - Режим работы УПК БАО,
                                      «1» – РФС, «0» – полный кадр */

/* 18.3.6 Результаты контроля обмена по каналам Link между ВМ */
/* Признаки формирует ВМ0 БСО Ш, «1» – сбой, «0» – норма */

/* 18.3.6.3 Признак наличия  информации от ВМ первичной обработки: */
    unsigned short soBSOsBM2: 1; /* 14/19 - ВМ2 БСО Ш */
    unsigned short soBSOsBM1: 1; /* 14/18 - ВМ1 БСО Ш */

/* 18.3.6.2 Признак наличия  информации от ВМ вторичной (траекторной) обработки на: */
    unsigned short toBSOuBM3: 1; /* 14/17 - ВМ3 БСО У */
    unsigned short toBSOuBM2: 1; /* 14/16 - ВМ2 БСО У */
    unsigned short toBSOuBM1: 1; /* 14/15 - ВМ1 БСО У */
    unsigned short toBSOuBM0: 1; /* 14/14 - ВМ0 БСО У */
    unsigned short toBSOsBM3: 1; /* 14/13 - ВМ3 БСО Ш */
    unsigned short toBSOsBM2: 1; /* 14/12 - ВМ2 БСО Ш */
    unsigned short toBSOsBM1: 1; /* 14/11 - ВМ1 БСО Ш */

/* 18.3.6.1 Признак о выполнении распределения функций между ВМ */
    unsigned short rBSOuBM3: 1; /* 14/10 - ВМ3 БСО У */
    unsigned short rBSOuBM2: 1; /* 14/9 - ВМ2 БСО У */
    unsigned short rBSOuBM1: 1; /* 14/8 - ВМ1 БСО У */
    unsigned short rBSOuBM0: 1; /* 14/7 - ВМ0 БСО У */
    unsigned short rBSOsBM3: 1; /* 14/6 - ВМ3 БСО Ш */
    unsigned short rBSOsBM2: 1; /* 14/5 - ВМ2 БСО Ш */
    unsigned short rBSOsBM1: 1; /* 14/4 - ВМ1 БСО Ш */

/* 18.3.6.6 Признак искажения информации от ВМ вторичной (траекторной) обработки */
    unsigned short itoBSOuBM0: 1; /* 15/19 - ВМ0 БСО У */
    unsigned short itoBSOsBM3: 1; /* 15/18 - ВМ3 БСО Ш */
    unsigned short itoBSOsBM2: 1; /* 15/17 - ВМ2 БСО Ш */
    unsigned short itoBSOsBM1: 1; /* 15/16 - ВМ1 БСО Ш */

/* 18.3.6.5 Признак искажения информации о распределении между ВМ */
    unsigned short irBSOuBM3: 1; /* 15/15 - ВМ3 БСО У */
    unsigned short irBSOuBM2: 1; /* 15/14 - ВМ2 БСО У */
    unsigned short irBSOuBM1: 1; /* 15/13 - ВМ1 БСО У */
    unsigned short irBSOuBM0: 1; /* 15/12 - ВМ0 БСО У */
    unsigned short irBSOsBM3: 1; /* 15/11 - ВМ3 БСО Ш */
    unsigned short irBSOsBM2: 1; /* 15/10 - ВМ2 БСО Ш */
    unsigned short irBSOsBM1: 1; /* 15/9 - ВМ1 БСО Ш */

/* 18.3.6.4 Признак наличия информации от ВМ выдачи результатов работы СПО-БО */
    unsigned short mkoBSOuBM0: 1; /* 15/8 - ВМ0 БСО У */

/* 18.3.6.3 Признак наличия  информации от ВМ первичной обработки: */
    unsigned short soBSOuBM3: 1; /* 15/7 - ВМ3 БСО У */
    unsigned short soBSOuBM2: 1; /* 15/6 - ВМ2 БСО У */
    unsigned short soBSOuBM1: 1; /* 15/5 - ВМ1 БСО У */
    unsigned short soBSOsBM3: 1; /* 15/4 - ВМ3 БСО Ш */

/* 18.3.7 Признак контроля непредусмотренных аппаратных прерываний на: */
/* «1» – есть прерывание, «0» – нет прерывания */
    unsigned short npBSOuBM0: 1; /* 16/19 - ВМ0 БСО У */
    unsigned short npBSOsBM3: 1; /* 16/18 - ВМ3 БСО Ш */
    unsigned short npBSOsBM2: 1; /* 16/17 - ВМ2 БСО Ш */
    unsigned short reserve1: 1; /* 16/16 */
    unsigned short npBSOsBM1: 1; /* 16/15 - ВМ1 БСО Ш */
    unsigned short npBSOsBM0: 1; /* 16/14 - ВМ0 БСО Ш */

/* 18.3.6.4 Признак искажения информации от ВМ выдачи результатов работы СПО-БО */
    unsigned short imkoBSOuBM0: 1; /* 16/13 - ВМ0 БСО У */

/* 18.3.6.7 Признак искажения информации от ВМ первичной обработкии */
    unsigned short isoBSOuBM3: 1; /* 16/12 - ВМ3 БСО У */
    unsigned short isoBSOuBM2: 1; /* 16/11 - ВМ2 БСО У */
    unsigned short isoBSOuBM1: 1; /* 16/10 - ВМ1 БСО У */
    unsigned short isoBSOsBM3: 1; /* 16/9 - ВМ3 БСО Ш */
    unsigned short isoBSOsBM2: 1; /* 16/8 - ВМ2 БСО Ш */
    unsigned short isoBSOsBM1: 1; /* 16/7 - ВМ1 БСО Ш */

/* 18.3.6.6 Признак искажения информации от ВМ вторичной (траекторной) обработки */
    unsigned short itoBSOuBM3: 1; /* 16/6 - ВМ3 БСО У */
    unsigned short itoBSOuBM2: 1; /* 16/5 - ВМ2 БСО У */
    unsigned short itoBSOuBM1: 1; /* 16/4 - ВМ1 БСО У */

/* 18.3.8 Результаты текущего тестирования */
/*                                      «1» – сбой, «0» – норма */

/* 18.3.8.2 Результаты текущего тестирования ВМ1 БСО Ш */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-5 */
    unsigned short csum5sBM1: 1; /* 17/19 */
    unsigned short csum4sBM1: 1; /* 17/18 */
    unsigned short csum3sBM1: 1; /* 17/17 */
    unsigned short csum2sBM1: 1; /* 17/16 */
    unsigned short csum1sBM1: 1; /* 17/15 */

/* 18.3.8.1 Результаты текущего тестирования ВМ0 БСО Ш */
    unsigned short stOZUsBM0: 1; /* 17/14 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-7 */
    unsigned short csum7sBM0: 1; /* 17/13 */
    unsigned short csum6sBM0: 1; /* 17/12 */
    unsigned short csum5sBM0: 1; /* 17/11 */
    unsigned short csum4sBM0: 1; /* 17/10 */
    unsigned short csum3sBM0: 1; /* 17/9 */
    unsigned short csum2sBM0: 1; /* 17/8 */
    unsigned short csum1sBM0: 1; /* 17/7 */

/* 18.3.7 Признак контроля непредусмотренных аппаратных прерываний на: */
    unsigned short npBSOuBM3: 1; /* 17/6 - ВМ3 БСО У */
    unsigned short npBSOuBM2: 1; /* 17/5 - ВМ2 БСО У */
    unsigned short npBSOuBM1: 1; /* 17/4 - ВМ1 БСО У */

/* 18.3.8.4 Результаты текущего тестирования ВМ3 БСО Ш */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-5 */
    unsigned short csum5sBM3: 1; /* 18/19 */
    unsigned short csum4sBM3: 1; /* 18/18 */
    unsigned short csum3sBM3: 1; /* 18/17 */
    unsigned short csum2sBM3: 1; /* 18/16 */
    unsigned short csum1sBM3: 1; /* 18/15 */

/* 18.3.8.3 Результаты текущего тестирования ВМ2 БСО Ш */
    unsigned short stOZUsBM2: 1; /* 18/14 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-7 */
    unsigned short csum7sBM2: 1; /* 18/13 */
    unsigned short csum6sBM2: 1; /* 18/12 */
    unsigned short csum5sBM2: 1; /* 18/11 */
    unsigned short csum4sBM2: 1; /* 18/10 */
    unsigned short csum3sBM2: 1; /* 18/9 */
    unsigned short csum2sBM2: 1; /* 18/8 */
    unsigned short csum1sBM2: 1; /* 18/7 */

/* 18.3.8.2 Результаты текущего тестирования ВМ1 БСО Ш */
    unsigned short stOZUsBM1: 1; /* 18/6 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 6-7 */
    unsigned short csum7sBM1: 1; /* 18/5 */
    unsigned short csum6sBM1: 1; /* 18/4 */

/* 18.3.8.6 Результаты текущего тестирования ВМ1 БСО У */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-5 */
    unsigned short csum5uBM1: 1; /* 19/19 */
    unsigned short csum4uBM1: 1; /* 19/18 */
    unsigned short csum3uBM1: 1; /* 19/17 */
    unsigned short csum2uBM1: 1; /* 19/16 */
    unsigned short csum1uBM1: 1; /* 19/15 */

/* 18.3.8.5 Результаты текущего тестирования ВМ0 БСО У */
    unsigned short stOZUuBM0: 1; /* 19/14 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-7 */
    unsigned short csum7uBM0: 1; /* 19/13 */
    unsigned short csum6uBM0: 1; /* 19/12 */
    unsigned short csum5uBM0: 1; /* 19/11 */
    unsigned short csum4uBM0: 1; /* 19/10 */
    unsigned short csum3uBM0: 1; /* 19/9 */
    unsigned short csum2uBM0: 1; /* 19/8 */
    unsigned short csum1uBM0: 1; /* 19/7 */

/* 18.3.8.4 Результаты текущего тестирования ВМ3 БСО Ш */
    unsigned short stOZUsBM3: 1; /* 19/6 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 6-7 */
    unsigned short csum7sBM3: 1; /* 19/5 */
    unsigned short csum6sBM3: 1; /* 19/4 */

/* 18.3.8.8 Результаты текущего тестирования ВМ3 БСО У */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-5 */
    unsigned short csum5uBM3: 1; /* 20/19 */
    unsigned short csum4uBM3: 1; /* 20/18 */
    unsigned short csum3uBM3: 1; /* 20/17 */
    unsigned short csum2uBM3: 1; /* 20/16 */
    unsigned short csum1uBM3: 1; /* 20/15 */

/* 18.3.8.7 Результаты текущего тестирования ВМ2 БСО У */
    unsigned short stOZUuBM2: 1; /* 20/14 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 1-7 */
    unsigned short csum7uBM2: 1; /* 20/13 */
    unsigned short csum6uBM2: 1; /* 20/12 */
    unsigned short csum5uBM2: 1; /* 20/11 */
    unsigned short csum4uBM2: 1; /* 20/10 */
    unsigned short csum3uBM2: 1; /* 20/9 */
    unsigned short csum2uBM2: 1; /* 20/8 */
    unsigned short csum1uBM2: 1; /* 20/7 */

/* 18.3.8.6 Результаты текущего тестирования ВМ1 БСО У */
    unsigned short stOZUuBM1: 1; /* 20/6 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 6-7 */
    unsigned short csum7uBM1: 1; /* 20/5 */
    unsigned short csum6uBM1: 1; /* 20/4 */

/* 18.3.9 Признак режима работы СПО-БО */
    unsigned short stateSPO_BO: 1; /* 21/19 */
    unsigned short mapFCs: 4; /* 21/15-18 */
    unsigned short BSOu: 3; /* 21/12-14 - номер БСО УПК */
    unsigned short pBSOu: 1; /* 21/11 - есть БСО УПК */
    unsigned short BSOs: 3; /* 21/8-10 - номер БСО ШПК */
    unsigned short pBSOs: 1; /* 21/7 - есть БСО ШПК */

/* 18.3.8.8 Результаты текущего тестирования ВМ3 БСО У */
    unsigned short stOZUuBM3: 1; /* 21/6 - Контроль правильности функционирования свободной области в ОЗУ */
    /* Контроль контрольных сумм постоянных данных в ОЗУ: области 6-7 */
    unsigned short csum7uBM3: 1; /* 21/5 */
    unsigned short csum6uBM3: 1; /* 21/4 */

/* 18.3.10 Массив ПО ФК для УПК БАО */
    stateFK_t FK_UPK; /* 22 */

/* 18.3.11 Массив ПО ФК для ШПК БАО */
    stateFK_t FK_SPK; /* 23 */

    unsigned short reserve2[2]; /* 24-25 */

/* 18.3.12 Результаты программного контроля работы СПО-БО */
    unsigned short ctrlSPO_BO[2]; /* 26-27 */

/* 18.3.13 Результаты работы ФК БАО (предварительный функциональный
           контроль за закрытыми крышками по тест-таблицам) */
   resFK_BAO_t resFK_BAO; /* 28-31 */
}
OK_SPO_t;

typedef struct
{
    /* И18.1 Заголовок ОК СПО-БО */
    unsigned short ok_cnt: 14; /* 1/6-19 - Счетчик (циклический) итераций формирования
                                      обобщенного признака готовности (1 - 16384) */
    unsigned short flag_bo: 1; /* 1/5 - Этап работы (тип информации),
                                      «1» – ОК СПО-БО, «0» – результаты тестирования от ОПО */
    unsigned short ready: 1; /* 1/4 - Обобщенный признак готовности,
                                      «1» – норма, «0» – отказ */
    unsigned short nk_cnt: 16; /* 2/4-19 - Номер кадра (1 - 65535) */
    T_UTCp3_t  t_p;	/* 3-5 - Время UTC начала кадра */
    unsigned short reserve0: 10; /* 6/10-19 */
    unsigned short reg_st: 2; /* 6/8-9 - Состояние режима работы СПО-БО */
    unsigned short reg_bo: 4; /* 6/4-7 - Режим работы СПО-БО */
    union OK_ALL {
        OK_SPO_t OK_SPO;
        OK_OPO_t OK_OPO;
    } OK_BSO;
}
CBK_i18_t;

/* 18.1.6 Режим работы СПО-БО */
#define OK_OPO_BSO 0 /* Этап работы (тип информации) - результаты тестирования от ОПО */
#define OK_SPO_BO  1 /* Этап работы (тип информации) - ОК СПО-БО */
#define OK_OPO_BSO 0 /* Этап работы (тип информации) - результаты тестирования от ОПО */
#define READY_OK   1 /* Обобщенный признак готовности - норма */
#define READY_ERR  0 /* Обобщенный признак готовности - отказ */
#define REG_BO_OPO 0 /* ОПО – работа ОПО по включению */
#define REG_BO_RO 1 /* РО – режим ожидания (начальной активности ЦБК) */
#define REG_BO_PR 2 /* ПР – предварительный режим (до открытия СЗК) */
#define REG_BO_OR 3 /* ОР - основной режим (первичная и вторичная обработка ЦВИ) */
#define REG_BO_KK 4 /* КК – коррекция кода (на 2-х каналах БСО) */
#define REG_BO_VK 5 /* ВК – выравнивание кода */
#define REG_BO_TH 6 /* ТР – технологический режим */

/* 18.1.7 Состояние режима работы СПО-БО */
#define REG_STATE_PASS 0 /* норма */
#define REG_STATE_FAIL 1 /* завершен аварийно */
#define REG_STATE_PROC 2 /* не завершен */

/* И19. Информация для БРТК */

#define CBK_i19_DATA_SZ 46

typedef struct
{
    unsigned short kod; /* 1/4-19 - Код, ИБЦ1/ИБЦ2: 0x1ЕСF/0x21А0 */
    unsigned short length_ibc; /* 2/4-19 - Длина, ИБЦ1/ИБЦ2: 24-46/14-38 */
    unsigned short RNC; /* 3/4-19 - РНС - регистрационный номер */
    unsigned short data[CBK_i19_DATA_SZ]; /* 4-49/4-19 - данные ИБЦ */
}
CBK_i19_t;

/* И20. 4.7 Информация результатов обработки массива И8, И11 */

#define RES_I08_OK  0x00FF
#define RES_I08_ERR 0xFF00
#define RES_I11_OK  0xF0F0
#define RES_I11_ERR 0x0F0F
#define RES_I11_NONE 0

typedef struct
{
    unsigned short res_i08; /* 1/4-19 - Результат обработки массива И8
                             * 0000000011111111 – принят верно;
                             * 1111111100000000 – принят неверно
                             */
    unsigned short res_i11; /* 2/4-19 - Результат обработки массива И11
                             * 1111000011110000 – принят верно;
                             * 0000111100001111 – принят неверно
                             */
}
CBK_i20_t;

/* И21. Информация циркулярного возврата данных */

#define CBK_i21_DATA_SZ 32

typedef struct
{
    unsigned short data[CBK_i21_DATA_SZ]; /* п.4.4.1.4 ГОСТ Р 52070-2003 */
}
CBK_i21_t;

/* И23. Информация для ЦБК БКУПИ о И19 */

#define I19_PRESENT 0x00FF
#define I19_ABSENT  0xFF00

typedef struct
{
    unsigned short Pi19; /* 1/4-19 - Признак формирования массива И19, 0x00FF/0xFF00 сформирован/нет */
    unsigned short length_ibc; /* 2/4-19 - Длина информационного массива,
				                  Ожидаемые состояния: 17 - одно БСЦ2; 29 - два БСЦ2; 41 - три БСЦ2;
				                                       27 - одно БСЦ1; 49 - два БСЦ1.
                                */
}
CBK_i23_t;

/* JV */

#define N_M33_max 100
#define N_KJV_max (N_M33_max * 2)
#define N_buf_BAO_V_max 1000
#define Ntr_jv_max 150//6

/* Макс. число посекундных пакетов СИС-БАОВ за кадр */
#define Nsis_kadr 5
/* Макс. число блоков из 6 сообщений СИС-БАОВ за секунду */
#define Nsis_sec  3
#define Nsis_max  (Nsis_kadr * Nsis_sec)
#define Ns_max 6
#define Nbs_max 100
#define N_max_NB 50

#define aemax     1000//500
#define bemax     200//30

#define t_pred_sis 60//90

typedef struct {
    double t, I;
    int D, A, n;
    int pad; /* выравнивание на границу 8 байт */
}
par_otm_JV_t;

typedef struct {
    int nom_tr;
    int Notm;
    double t0;
    float Rka;
	int PrU;
	float C_Alpha, C_Beta;
	int p_sb, p_blag;
    par_otm_jv_t par_otm[Notm_jv_max];
	float sh;
	int mes, h;
    int pad; /* выравнивание на границу 8 байт */
#ifdef _TEST_TIME
	double t0_jv, tk_jv;
#endif
}
par_tr_jv_t;

typedef struct {
    int Ntr;
    par_tr_jv_t par_tr[N_KJV_max];
}
KJV_t;

typedef struct {
	double Tn;
	float P, Q, Qmin, Qmax, H, Hmin, Hmax;
	float alfa_jv, beta_jv, tnab;
	int Pr;
    int nom_tr;
#ifdef _TEST_TIME
	double t0_jv, tk_jv;
#endif
}
par_jv_z_t;

typedef struct {
	int Njv;
    int pad; /* выравнивание на границу 8 байт */
	par_jv_z_t par_jv[Ntr_jv_max];

}
BUF_JV_t;

typedef struct
{
    int Not, nom_tr;
    par_otm_JV_t par_otm[Notm_jv_max];
    double tn_c, B_Alpha, B_Beta;
}
Ktr_t;

typedef struct
{
    double t_n, nev;
    int net;
    int pad; /* выравнивание на границу 8 байт */
}
Vr_t;

#define PAR_M33_COM \
    int nom_jv, p_soob, p_bao;\
    double t_obn_s, tnab;\
    double shst, dlst;\
	float alfa, beta

typedef struct
{
    int nom_jv, p_soob, nn_jv, pr_k;
    double shst, dlst, ee, ae, be,
           t_obn_s, t_obn_ds, tnab;
    int p_ds, p_bao, nom_tr;
	float q_min, q_max, h_min, h_max;
	float alfa, beta;
    int p_cam, p_vosst, p_sb, p_blag;
//    int pad; /* выравнивание на границу 8 байт */
	int Pid;
//выравнивание размера, убрать когда не нужно будет
	//int p1, p2;
#ifdef _TEST_TIME
	double t0_jv, tk_jv;
	double t_pred_ono, t_itog_ono;
#endif
	
}
m33_t;

typedef struct
{
    BUF_TR_attr_t attr;
    m33_t par_33[N_M33_max];
}
M_33_t;

typedef struct
{
	double tsis_s;
	unsigned cl;
	int YY, XX, PrU, p_soob;
	float alfa_jv, beta_jv;
	float sh;
	int mes, h;
	m33_t par_33;
}
par_buf_v_t;

typedef struct
{
    int Nsis_b;
    int pad; /* выравнивание на границу 8 байт */
    par_buf_v_t par_buf_v[N_buf_BAO_V_max];
}
buf_bao_v_t;

#ifndef _PKOOI_O2
#define Ntip_obr_max 3
#else
#define Ntip_obr_max 4
#endif

typedef struct {
    double S, f[Kn], tn, tc, Z[K12_max], Z0,
           kappa, rs;
    double fi;
    double alfa0, beta0;
    struct{
          struct{double t;
                 int N;
                 int dz_min;
                 int tip;
                 int p_blag;
#ifdef HIST_CAN_TO
                 int p_cam;
                 hist_can_t hist_can;
                 int PAD; /* Выравнивание на границу 8 байт */
#endif
          }
          par[Ng_av_max];
          int n_b_z;
          int PAD; /* Выравнивание на границу 8 байт */
    }
    TN_z;
    int kb, pg, kc, n_min, n_max, pp, pc, NTR;
    int pr_pbl;
    int n32_blag;
    int R[K12_max];
    int it, tip_obr[Ntip_obr_max];

#ifdef HIST_CAN_TO
    hist_can_t hist_can_M32;
	int n_M32;
#endif
    hist_can_t hist_can_U10z;
    hist_can_t hist_can_U10;
    hist_can_t hist_can_K2[halfK2_max];
	int n_K2;
	int n_aM32;
//    int PAD; /* Выравнивание на границу 8 байт */
	hist_can_t sch_ngc_K1;
	double z1;
}
K1M_t;

typedef struct {
    int nsb, M_nn[N_B_max];
}
Nisk_t;

typedef struct {
    int Nbco;
    m32_t BCO[NBCO_max];
}
BCO_t;

typedef struct
{
    double azstoc, dazstoc,
    shstoc, dlstoc, aoc, boc;
    double toc, tminoc, tmaxoc;
}
Mpar_t;

typedef struct{
    int Ns, Nom_s;
    T_sev_t T_sev;
    struct _par_s{
        /* Класс события */
        unsigned int cl;
        /* Старшая часть времени события от начала секунды
           с шагом 0,25 мкс - 6 разрядов */
        unsigned char t;
        /* Младшая часть времени события от начала секунды
           с шагом 0,25 мкс - 16 разрядов */
        unsigned short dt;
        /* Относительные координаты YY, XX в диапазоне ± 10гр. с разрешением 5' */
        int YY, XX;
    }
    par_s[Ns_max];
}_par_sis_v;

typedef struct
{
    int Nsis;
    _par_sis_v par_sis_v[Nsis_max];
}
sis_bao_v_t;

typedef struct
{
    int N_nomb;
    struct
    {
        int Ntr, Nbs;
    }
    par_nomb[Nbs_max];
}
Nvi_t;

typedef struct
{
    float delta_i[Nzs_max][Nzo_max], delta_j[Nzs_max][Nzo_max];
    unsigned char Pz[Nzs_max * Nzo_max];
    int Tip_inf;
}
sdv_data_t;

/* Структура данных буфера для обмена фоном в области примыкания полос */
typedef struct {
    short joinFon[NUM_STR_dopFON * Nx_max];
} joinFon_t;

#ifdef _ZLIB_
#define Z_JOIN_FON_SZ (sizeof (joinFon_t) / 2)

typedef unsigned char z_joinFon_t[Z_JOIN_FON_SZ];
#endif

/* Расширение буферов первичной обработки при разбиении на несколько ВМ */
#define EXT_PO_PIXS(NumBM) ((NumBM - 1) * NUM_STR_dopFON * Nx_max * 2)

typedef struct
{
	double tsis_s;
	int P_NB, PrU;
	short imin, jmin, imax, jmax;
}
to_par_jv_t;

typedef struct
{
    int Nsis_b;
    to_par_jv_t par_jv[N_max_NB];
}
to_str_jv_t;

/* Состав данных покадрового взаимодействия ВМ ТО - СО */
typedef struct
{
    /* Номер ВМ */
    int NBM;
    int Tip_inf;
    double Tk;
    /* Номер кадра */
    int Nk;
    /* Признак сбоев СЛИ */
    int p_no_sli;
    int p_sdv_cam;   // признак сдвига камеры УПК
    /* Данные блика */
    Mb_t Mb;
    /* Данные сдвигов */
    sdv_data_t sdv;
    /* Карта НБУ */
	unsigned char NBU[Nzs_max][Nzo_max];
#ifdef PR_STROB_EXP
    /* Данные координат стробов */
	Pr_strobs_t Strobs;
#endif
#ifdef _PKOOI_O2
	int p_MRZ,Rezh, p_fr, p_dno, p_kbo; //Переменные для формирования признака запуска ДНО или КБО
#endif
#ifdef _PKOOI_CIM
	int p_cim;
#endif
#if defined _PKOOI_O2 || defined _PKOOI_CIM
#ifdef _RASTR
    /* Данные с борта для подмены в КБО или с ЦИМИТ по ИК-15*/
	koef_reg_t bij;
#endif
#endif

#ifndef _LOC_joinFon
    /* Признаки сбоев верхнего и нижнего доп. фона */
    int p_no_topFon, p_no_bottomFon;
    /* Строки карты фона примыкающих сверху и снизу полос кадра */
#ifndef _ZLIB_
    joinFon_t topFon;
    joinFon_t bottomFon;
#else
    z_joinFon_t z_topFon;
    z_joinFon_t z_bottomFon;
#endif
#endif

    buf_cbk_fk_bao_t buf_cbk_fk_bao;
	buf_upr_UPK_t buf_upr_UPK;

	/* строб JV */
	to_str_jv_t to_str_jv;

#ifndef _PKOOI_O2
    int p_i10;  /* признак наличия данных И10 */
    int p_i11;  /* признак наличия данных И11 */
	unsigned char buf_i10or_i11[CBK_i11_SZ];
#endif
    /* Контрольная сумма */
    unsigned int CSum;
}
buf_to_so_t;

#ifdef KBO_2D_SO
typedef struct
{
	int p_buf, cnt_all, cnt_skip, cnt_err;
	buf_to_so_t bts[3];
}
b3_to_so_t;
#endif

/* Состав данных пофрагментного взаимодействия ВМ ПО ФКП4 */
typedef struct
{
    /* Номер ВМ */
    int NBM;
    /* Номер кадра */
    int Nk;
    /* Номер фрагмента */
    int Nfr;
    /* Интерфейсные строки карты фона примыкающих сверху или снизу полос кадра */
#ifndef _ZLIB_
    joinFon_t bFon;
#else
    z_joinFon_t bFon;
#endif
    /* Контрольная сумма */
    unsigned int CSum;
}
buf_joinFon_t;

#ifdef _RASTR
/* Состав параметров детектированного реперного дефекта по результатам оценки ФЦО */
typedef struct
{
    /* Индекс репера в эталонном массиве */
    int ns;
    /* Взвешенные координаты */
    float is, js;
    /* Отклонение от эталонных координат */
    float dis, djs;
}
par_rdef_t;
#endif
#ifdef _RASTR
#define MAX_Nd2 250
#define MAX_Nd2_s 96 // Столько из D3 влезает в свободное поле M_VIX
#if MAX_BM_PO == 1
#define poMAX_Nd2 MAX_Nd2
#else
#define poMAX_Nd2 110 // max(Nd2_end[i] - Nd2_beg[i] + 1) i=1 УПК КА1
#endif
#endif
/* Состав данных покадрового взаимодействия ВМ СО - ТО */
typedef struct
{
    /* Номер БСО */
    short BSO;
    /* Номер ВМ ПО (модифицированный 0x4 для УПК) */
    short NBM;
    int Tip_inf;
    double Tk;
    /* Номер кадра */
    int Nk;
    int rastrUPKizm; /* Признак изменения растра УПК */
    int p_i10_proc;  /* Признак приема и отработки И10 */
    int state_i11;   /* Состояние обработки И11 */

    /* Начальная и количество зон по вертикали в обрабатываемой полосе */
    int BEG_ZONE_Y, NUM_ZONE_Y;
    /* Начальная и количество строк в обрабатываемой полосе */
    int beg_y_range, Ny_range;
    /* Данные точечных отметок */
    poR1_t R1;
    /* Данные порогов */
    poH_t H;
    poH_t H_p;
#ifdef _PKOOI_O2
    /* Данные точечных отметок */
    poR1_t R1_l;
    /* Данные порогов */
    poH_t H_l;
#endif
#ifdef _RASTR
	koef_reg_t bij;
    Dx_t D3[poMAX_Nd2];
#endif

#ifndef _LOC_joinFon
    /* Строки начала и конца карты фона полосы данного ВМ для примыкающих полос кадра */
#ifndef _ZLIB_
    joinFon_t startFon;
    joinFon_t endFon;
#else
    z_joinFon_t z_startFon;
    z_joinFon_t z_endFon;
#endif
    /* Признаки сбоев верхнего и нижнего доп. фона */
    int p_no_startFon, p_no_endFon;
#endif

    /* Признаки состояния ПО */
    pr_sboi_po_t P_sb_po;
#ifndef _WITHOUT_FK
	int p_PFK2;
	int UFK2;
    int PFK2;
    short Stlb_fk[poNy_max];
#endif
#ifdef _FK_BAO
    /* Результаты ФК-БАО (от ВМ ПО с индексом 0) */
    char buf_FK_BAO_ParOtUVP_Stru[72];
#endif
    /* Нарушение структуры кадра (по заголовкам фреймов), «1» – сбой, «0» – норма */
	unsigned short BC_BAO_FC; /*  Сбой штатной работы БС БАО */
	unsigned short num_vsigFC; /* Сбой количества ЦВС в строке */
	unsigned short num_strokFC; /* Сбой количества строк */
	unsigned short faz_manipFC; /* Сбой фазовой манипуляции */

	unsigned short ioFC; /* Признак обмена (интегральный по кадру на основе
	                            информации аппаратных регистров) */
	unsigned short infoFC; /* Признак  наличия информации в канале FC */
	unsigned short initFC; /* Признак инициализации FC (начальные установки) */
//	unsigned short reserve;

    /* Признак сбоя приема данных от ВМ ПО */
    short P_no_so_to;
    /* Контрольная сумма */
    unsigned int CSum;
}
buf_so_to_t;

typedef struct _par_okr
{
    int nom_tr;
    double t_obn, t_sopr;
    short x0, y0, xend, yend;
}
par_okr_t;

#define CNT_OKR_MAX 300

typedef struct _Cat_okr
{
    int n_okr;
    par_okr_t par_okr[CNT_OKR_MAX];
}
Cat_okr_t;

typedef struct _par_otm
{
    PAR_OTM_COM;
}
par_otm_t;

#define CNT_U10_MAX 3000

typedef struct _otm_U10
{
    int n_lb;
    par_otm_t Lb[CNT_U10_MAX];
}
otm_U10_t;

typedef struct
{
    PAR_M32_COM;
}
ot_m32_t;

typedef struct
{
    BUF_TR_attr_t attr;
    ot_m32_t par_32[N_M32_max];
}
otM_32_t;

typedef struct
{
    PAR_M33_COM;
}
ot_m33_t;

typedef struct
{
    BUF_TR_attr_t attr;
    ot_m33_t par_33[N_M33_max];
}
otM_33_t;

typedef struct
{
    Mb_COM;
}
otMb_t;

/* Состав данных покадрового взаимодействия ВМ ТО - ОТ (отображение) */
typedef struct
{
	double Tk;
    /* Номер кадра */
    int Nk;
    int Nka;
    /* Признак обработки обеих камер */
	int both_cam;
	int Tip_inf;
	int Tip_inf_u;
	int p_sdv_cam;
	buf_upr_UPK_t buf_upr_UPK;
    otMb_t Mb;
	otm_U10_t U10;
	otm_U10_t U10_u;
	Cat_okr_t Cat_okr;
	Cat_okr_t Cat_okr_u;
	otM_32_t M32;
	otM_33_t M33;
	d_pr_t D_pr;
	double t_po;
	double t_tr;
	/* Контрольная сумма */
    unsigned int CSum;
}
buf_to_ot_t;

typedef struct
{
	unsigned int sz;
	buf_to_ot_t bot;
}
mem_to_ot_t;

/* Структура описателя для раздельной первичной обработки полосы кадра по y */
typedef struct
{
	double Tk;
    double d_i[Nzs_max][Nzo_max], d_j[Nzs_max][Nzo_max];
    int kdelta_ti[Nzs_max][Nzo_max], kdelta_tj[Nzs_max][Nzo_max];
#ifdef _RASTR
    koef_reg_t bij;
	int Pd, Pdz;
    koef_reg_t bij_Pd;
	int Pd0;
#endif
    int Num_BM;
    int NBM;
    int n_k;
    int n_s;
	int NFK2;
	int NNFK2;
    int pbx_fk2;
#ifdef _PKOOI_O2
    int p_dno, p_zap_dno, p_kbo, p_zap_kbo;
#endif
#ifdef _PKOOI_CIM
	int p_cim;
#endif
    int pbx_po;
    int P_kf;
    int Tip_inf;
    int rastrUPKizm; // признак изменения растра УПК
    int i_fr;
    /* Признак не своего дополнения фона (брать от соседей) */
    int nesvoy_dopFon;
    /* Начальная и количество зон по вертикали в обрабатываемой полосе */
    int BEG_ZONE_Y, NUM_ZONE_Y;
    /* Начальная и количество строк в обрабатываемой полосе */
    int beg_y_range, Ny_range;
    /* Прямоугольник центрального блика */
    int i_c_min, i_c_max;
    int j_c_min, j_c_max;
    /* Границы центрального блика */
    scope_t Bl_sc;
    /* Границы предблика */
    scope_t PredBl_sc;
    buf_so_to_t buf_so_to;
    buf_to_so_t buf_to_so;
//#ifdef _LOC_joinFon
    /* Признаки сбоев верхнего и нижнего доп. фона */
    int p_no_topFon, p_no_bottomFon;
    joinFon_t topFon;
    joinFon_t bottomFon;
//#endif
#if !defined _ZLIB_ || defined _LOC_joinFon
    /* Строки начала и конца карты фона полосы данного ВМ для примыкающих полос кадра */
    joinFon_t startFon;
    joinFon_t endFon;
#else
    z_joinFon_t z_startFon;
    z_joinFon_t z_endFon;
#endif
#ifdef _MT_ENABLED
    /* Для накопления строк начала и конца карты фона полосы данного ВМ для примыкающих полос */
    joinFon_t loc_endFon;
    joinFon_t loc_startFon;
    /* Число фрагментов данного кадра, для которых готовы данные для примыкающих полос */
    volatile int cnt_end_fragm;
    volatile int cnt_start_fragm;
    /* Указатели на строки карты фона примыкающих полос */
    joinFon_t *prevVMloc_endFon;
    joinFon_t *nextVMloc_startFon;
    volatile int *prevVMcnt_end_fragm;
    volatile int *nextVMcnt_start_fragm;
    unsigned int wait_cnt[MAX_FRAGM_FKP4];
#endif
	pr_sboi_po_t P_sb_po;
	unsigned short M_struct[Num_frames_SPK];
    int p_i10;
	CBK_i10_t cbk_i10;
//	to_str_jv_t to_str_jv;
    int fOc_reg_init;
#ifndef _MultiCore
    int OUT_PO, cntOUT_PO;
#else
    /* Системное время сигнала НК */
    sysTime_t tnk_io;
    /* Системный номер кадра */
    int numk;
    /* Флаги трассировки и диагностики */
    unsigned trace_flag;
    unsigned diagn_flag;
    /* Для строк начала и конца карты фона полосы данного ВМ для примыкающих полос */
    buf_joinFon_t *loc_endFon;
    buf_joinFon_t *loc_startFon;
    /* Для строк начала и конца карты фона примыкающих полос */
    buf_joinFon_t *prevVMloc_endFon;
    buf_joinFon_t *nextVMloc_startFon;
    /* Следующий ВМ ПО канала БСО как абонент данного ВМ БСО */
    unsigned nextVMjFon_node;
    volatile unsigned send_nextVMjFonState;
    volatile unsigned recv_nextVMjFonState;
    unsigned cnt_send_nextVMjFon;
    unsigned cnt_recv_nextVMjFon;
    /* Предыдующий ВМ ПО канала БСО как абонент данного ВМ БСО */
    unsigned prevVMjFon_node;
    volatile unsigned send_prevVMjFonState;
    volatile unsigned recv_prevVMjFonState;
    unsigned cnt_send_prevVMjFon;
    unsigned cnt_recv_prevVMjFon;
    /* Статистика ошибок обмена по приему/передаче данных joinFon */
    unsigned cnt_err_send_nextVMjFon;
    unsigned cnt_err_send_prevVMjFon;
    unsigned cnt_err_recv_nextVMjFon;
    unsigned cnt_err_recv_prevVMjFon;
    unsigned flag_err_recv_nextVMjFon;
    unsigned flag_err_recv_prevVMjFon;
    unsigned cnt_err_sz_recv_nextVMjFon;
    unsigned cnt_err_sz_recv_prevVMjFon;
    unsigned cnt_err_recvState_nextVMjFon;
    unsigned cnt_err_recvState_prevVMjFon;
    unsigned cnt_err_csum_nextVMjFon;
    unsigned cnt_err_csum_prevVMjFon;
    unsigned flag_err_csum_nextVMjFon;
    unsigned flag_err_csum_prevVMjFon;
    unsigned cnt_err_vrd_nextVMjFon;
    unsigned cnt_err_vrd_prevVMjFon;
    unsigned flag_err_vrd_nextVMjFon;
    unsigned flag_err_vrd_prevVMjFon;
#endif
}
Desc_BM_PO_t;

#define size_BS 1876

#define M_VIX_ID_KEY 0xA5C35AC3

/* Служебные атрибуты ИК-15 (ИК-8) в байте 0 M_VIX */
typedef struct
{
    unsigned char Reserve: 5;
    /* Обработка по ВИ с подыгрышем ЦИМИТ-Е */
    unsigned char Pim_cimit: 1;
    /* Обработка по ВИ с выхода СПО ОБР-Е */
    unsigned char Pim_fon: 1;
    /* Обобщенный признак имитации - КДЗВ */
    unsigned char Pim: 1;
}  IK_attr_t;

/* Индекс байта атрибутов в ИК-15 и ИК-8 */
#define IK15_ATTR_BYTE 2592
#define IK8_ATTR_BYTE 799
#define size_1 57
#define size_2 30
#define size_Psb_fr (Ny_max + Ny_upk)

typedef struct
{
	short kod, length_ibc, RNC;
}zag_ibc_t;


/*информация для БРТК*/
typedef	struct
{
	zag_ibc_t zag_ibc;
	struct
	{
		short sl_ch;
		unsigned char buf_bs_nb_0[size_2 * 2];
		short KS;
	}inf_blok;

}ibc2_t;

typedef	struct
{
	zag_ibc_t zag_ibc;
	struct
	{
		short sl_ch;
		unsigned char buf_bs_nb_0[size_1 + 1];
		short KS;
	}inf_blok;

}ibc1_t;

#define IK15_Sm_vix 91
#define IK15_Bsi 2324
#define szM_VIX (IK15_Sm_vix * IK15_Bsi)
#define size_prPsb_to 86 /* Размер области признаков сбоев */
/* Размер области признаков сбоев с учетом выравнивания на 4-х байтную границу */
#define size_Psb_to (size_Psb_fr + 2 * size_prPsb_to + 2)
#define size_Pzn_sob (4128)

typedef struct
{
	//=====================БС(ИК8)=====================
    /* Байт атрибутов ИК-15 и ИК-8 */
    IK_attr_t IK_attr;
    unsigned char Reserve0;
    unsigned short Nsut;
    int Tsut_mls;

    struct                      /* SLI 224b */
    {
        int nz_tsut[2];		/*88b*/
        float M1_p[9];
        char dM[NorIK8max-1][3];
		int Psb_Pori, Pvosst_or;
    }
    par_or;
    struct		  /*44 * 2 b*/
    {
        int nz_tsut[2];
        fcoor_t Coor_KA, V_KA, sko_KA;
    }
    par_KA[2];
	struct		/*20 * 2b*/
	{
		int nz_tsut[2];
		fcoor_t Coor_S;
	}
	par_s[2];

	unsigned short psiZ, psiY, x_ug_f, y_ug_f;
	CBK_i18_t cbk_i18;
	unsigned char rastrUPK_K1, K2, K3, K4;
	unsigned char emp[6];
    unsigned int KS_SLI;

    int zag_BS[2];              /* Zag_BS 8b */
    unsigned char M32[size_BS]; /* BS 1876b */
    unsigned int KS_BS;

    int FK_BAO[6], Buf_zna4_sob[6];//SLI_BKOI[10];           /* Sli BKOI 60b */
    int FK_BM, FK_UPK, FK_SPK;
    unsigned int KS_BKOI;

	//============================================

    unsigned int id_key;        /* Ключ идентификации M_VIX в потоке данных */

    int rezerv[15];

    int ZagR1s;                 /* R1 shpk  25906*4  = 103624 */
    unsigned int R1s[25906];
    unsigned int KS_R1s;

    unsigned char R1_2[97644]; /* R1_2 97632 + 12*/
    unsigned int KS_R1u;

    unsigned char Psb_to[size_Psb_to]; /* массив признаков сбоев обработки и сбойных фреймов */
	unsigned int KS_Psb_to;

	unsigned char Pzn_sob[size_Pzn_sob]; /* коэффициенты регрессии ШПК, УПК (144 byte) + массив признаков значимых событий */
	unsigned int KS_Pzn_sob;

    unsigned int CSum;          /* Контрольная сумма всего M_VIX */
}
M_VIX_t;

#ifdef _MultiCore
#define MALLOC_ALIGN 4 /* Число битов выравнивания адреса */
#define free(addr)
#else
#define MALLOC_ALIGN 2
#endif

#define MALLOC_ALIGN_MASK ((1 << MALLOC_ALIGN) - 1)
#define MALLOC_ALIGN_SIZE(sz) (sz + MALLOC_ALIGN_MASK)
#define MALLOC_ALIGN_ADDR(addr) ((char*)((unsigned int)((char*)addr +\
    MALLOC_ALIGN_MASK) & (~MALLOC_ALIGN_MASK)))

#define RABALLOC(pobj, tobj, num) pobj = (tobj*)(Rab + Rab_len);\
        Rab_len += MALLOC_ALIGN_SIZE((num) * sizeof (tobj));\
        Rab_len = (unsigned int)MALLOC_ALIGN_ADDR(Rab_len)

#define RABALLOC_0(pobj, tobj, num) \
        RABALLOC(pobj, tobj, num);\
        memset(pobj, 0, num * sizeof (tobj))

#ifdef _FORM_IK15

#include "../pk_ooi_o1/struct_vosst_k.h"

#define  N_m_vix_max 2

typedef struct {
    int N_inter, N4s, N1_4[2], dlt;
    struct {
        int p_tip, t_n, t_k,  N4, p_pr[K_M], Nstr_int;
    } par_s[5];
}
par_inter_t;

#ifndef _UP2DATE_IK15
typedef struct {
    unsigned short p_ik15, spk_on, upk_on, fkp4_on;
    unsigned short p_szk_op, p_szk_cl, p_per2, p_per1, p_test_table, spn_on;
    unsigned short z_ug_per2, z_ug_per1, t_ug_per2, t_ug_per1;
	unsigned short p_bao_v;
    IK_attr_t IK_attr;
	unsigned char reserve[3];
}
OK_t;

typedef struct {
    T_sev_t T_sev;
    fcoor_t  Coor_KA, Coor_VKA;
    double sm;
    fcoor_t Coor_S, Coor_M;
    float M[9];
    fcoor_t  Coor_Om;
    int PSR;
    double Psi_Y, Psi_Z;
    int PUupk, iFR, jFR, PFupk, PR;
    fcoor_t Coor_Sigma;
}
MChI_t;

#else
#define dlt_str_pac 32
#define dlt_str_0 10
#define dlt_str_1 20

typedef struct {
	int p_dzap;
	int i_pak;
	int Nstr_n, K_str_dzap;
	int Nstr_max_intvl, Nstr_pred;
	int K_pak;
	int p[K_M];
}sost_pak_t;

typedef struct {
    unsigned short p_ik15;	/* 0/12/2 */
	unsigned short p_ik8;		/* 0/12/3 */
	unsigned short p_VTF; 	/* 0/12/4 */
	unsigned short pi_15;		/* 1/14/0 */
	unsigned short pi_8;		/* 1/14/1 */
	unsigned short pi_VTF;	/* 1/14/2 */
	unsigned short p_bao_v;	/* 2/20/15 */
	unsigned short spk_on;	/* 4/17/15 */
	unsigned short fkp4_on;	/* 4/24/13 */
	unsigned short upk_on;	/* 4/24/15 */
    short t_ug_per1;	/* 5/4/0-15 */
    short t_ug_per2;	/* 5/5/0-15 */
    unsigned short p_szk_op;	/* 5/7/6 */
    unsigned short p_szk_cl;	/* 5/7/7 */
    unsigned short spn_on;	/* 5/8/1 */
    unsigned short p_per1;	/* 5/8/4 */
    unsigned short p_per2;	/* 5/8/5 */
}
OK_t;

typedef struct {
	unsigned short PRW[2];
    T_sev_t T_sev;
  //  fcoor_t  Coor_KA, Coor_VKA;
	coor_t Coor_KA, Coor_VKA;
    double sm;
   // fcoor_t Coor_S, Coor_M;
	coor_t Coor_S, Coor_M;
    //float M[9];
	double M[9];
    //fcoor_t  Coor_Om;
	coor_t  Coor_Om;
    double Psi_Y, Psi_Z;
	unsigned short iFR, jFR;
	unsigned short PR;
    fcoor_t Coor_Sigma;
	
}
MChI_t;
//для отладки
typedef struct {
	unsigned short PRW[2];
    T_sev_t T_sev;
    fcoor_t  Coor_KA, Coor_VKA;
	double sm;
    fcoor_t Coor_S, Coor_M;
	float M[9];
	
    fcoor_t  Coor_Om;
	
    double Psi_Y, Psi_Z;
	unsigned short iFR, jFR;
	unsigned short PR;
    fcoor_t Coor_Sigma;
	
}
MChI_f_t;
#endif

typedef struct {
    T_sev_t T_sev;
    fcoor_t Coor_S, Coor_M;
}
m_sli_sm15_t;

typedef struct {
    double tk, ts;
    m_sli_sm15_t par_m_sli_sm;
}
buf_sli_sm15_t;

typedef struct {
    double tk, ts;
    T_sev_t T_sev;
    par_or_t par_or[Npar_or];
}
m_sli_or15_t;

typedef int L_buf_t[5][5][2];

#define Rab_IK15_len 20000000

typedef struct {
    /* Номер кадра */
    int Nk;
}
buf_to_cik_t;

#endif

#if defined _PKOOI_O1 || defined _PKOOI_O2 || defined _PKOOI_O3

typedef struct { /* соответствует структуре MRZ_PKOOI ПКУ-КП */
	unsigned int
        Nkou,    /* Номер направления КОУ [1-6]      */
        Nrius,   /* Номер РИУС  [0-7]  				 */
        Nka,     /* Номер КА  [0-15]  				 */
        Prr,     /* Признак режима работы (1 - НБР , 2 - ПБР  , 3 - БР)  */
        P_zad,   /* Признак задания  (1-снять, 2-корректировать, 3-установить) */
        Frr;     /* Функц. режим работы :  1 - СС    2 - ФКН1    3 - ФКН2    4 - КИКА    5 - ТФК  */
    double dtmod;/* Дельта модификации времени для роботы в режиме ФКН2  */
    unsigned int
        Nka_zav, /* Заводской номер изделия */
        tip_orb; /* тип орбиты */
	double
        t_obn,   /* Время обнуления в секундах */
        tn_pi,   /* Время начала режима ПИ с закрытыми крышками */
        tk_pi,   /* Время конца режима ПИ с закрытыми крышками */
        tn_bao_v;/* Время включения БАО-В в секундах */
	unsigned int
        pk_ik15, /* Признак приема кадра ИК 15 */
		pk_ik8,  /* Признак приёма кадра ИК 8 */
		P_nb,    /* Признак работы без борта */
		K2,      /* Отслеживание ГЕО-точки */
		K3,      /* Разрешение работы по ЦПО */
		K4,      /* Разрешение перехода в ФКПЧ */
		p_fr,    /* K1, Работа с ФКПЧ */
		Rezh,    /* Номер режима БСИ */
		p_szhat, /* Признак сжатия ШПК */
		Mlev_gr[Npol_max], /*  Массив левых границ ШПК  */
		rez,     /* bukvaFU == 0, 'e','b', 'n', 'd' */
		p_szhat1,/*  Признак сжатия УПК  */
		Mlev_gr1[Npol_max],/*  Массив левых границ УПК  */
		p_baz, /* Признак базового направления */
        CRC32;   /* контрольная сумма */
}
MRZ_t;

typedef struct {
	int Niun;
	int cmd;
	int CRC;
}
MKU_t;

typedef struct {
    int n_mrz, n_mku;
	MRZ_t MRZ;
	MKU_t MKU;
}
bufMRZ_t;

typedef struct {
    int n_mrz;
	MRZ_t MRZ[2];
}
buf2MRZ_t;

typedef struct
{
	unsigned char p_no_sli;
	unsigned char p_no_MRZ;
	unsigned char p_sb_Rezh;
	unsigned char p_no_buf;
}
p_obx_obr_t;

typedef struct{
	int p_MRZ, p_nazn, Pb, p_kom, p_k, f, p_parKA, ctrl_ik[2], ctrl_l93[2];
	p_obx_obr_t p_obx_obr;
	double t_mrz;
}
MCPP_t;

typedef struct{
	int Nnapr, Nka, P_n_sn, Pb;

}
komand_t;
#endif


#define NUM_PR_SB_IK15 18
#define NUM_SB_IK15 10

typedef struct {
    int Nzp;
    struct {
        double tk;
        int p_sb_od, p_sb_ust;
        int pr_sb_od[NUM_PR_SB_IK15], pr_sb_ust[NUM_PR_SB_IK15];
    } Xsb_k[NUM_SB_IK15];
}
k_pr_sb_t;

#ifdef _PKOOI_O1

#define L_str_zbk 2 * 32 //в байтах //  - 32 шестнадцатиразрядных слова

typedef struct {
	unsigned int cnt, all_cnt, diap_cnt, num_fr;
} stat_fr_t;

typedef struct {
    double tk;
    int nsb;
    int psb_ust;
    int Mid[25];
    int Sc_sb_oi[25];
#ifdef _UP2DATE_IK15
	unsigned char p_km1, p_km4, p_km8, p_km9, p_km14, p_km22, p_km23, p_km28;
#endif
}
xsb_zbk_t;

typedef struct {
    double t;
    int pr_n;
} k_pr_t;

typedef struct{
        double tpr;
        T_sev_t T_sev;
}T_t;

#ifndef _UP2DATE_IK15
typedef struct {
    int n;
    unsigned char M1[3][2*64];
}
K_m1_t;

typedef struct {
    int n;
    unsigned char M3[3][15*64];
}
K_m3_t;

typedef struct {
    int n;
#ifdef _SLI_OR_1x9
    unsigned char M7[3][15 * 64];
#else
    unsigned char M7[5][9 * 64];
#endif
}
K_m7_t;

typedef struct {
    int n;
    unsigned char M8[3][13*64];
}
K_m8_t;

typedef struct {
    int n;
    unsigned char M13[6][3*64];
}
K_m13_t;

typedef struct {
    int n;
    unsigned char M21[3][10*64];
}
K_m21_t;

typedef struct {
    int n;
    unsigned char M22[3][26*64];
} K_m22_t;
#else
#define Nstrok_m1 2
#define Nstrok_m4 8
#define Nstrok_m8 /*Nb2or_max * */9 
#define Nstrok_m9 13
#define Nstrok_m14 3 * 5
#define Nstrok_m28 32
#define Nstrok_m23 16
#define Nstrok_m22 1

typedef struct {
    int n, p_pm;
    unsigned char M[Nstrok_m1][L_str_zbk];
}
K_m1_t;

typedef struct {
    int n, p_pm;
    unsigned char M[Nstrok_m4][L_str_zbk];
}
K_m4_t;

typedef struct {
    int n, p_pm;
    unsigned char M[Nb2or_max][Nstrok_m8][L_str_zbk];
}
K_m8_t;

typedef struct {
    int n, p_pm;
    unsigned char M[Nb2p_max][Nstrok_m9][L_str_zbk];
}
K_m9_t;

typedef struct {
    int n, p_pm;
    unsigned char M[Nstrok_m14][L_str_zbk];
}
K_m14_t;

typedef struct {
    int n, p_pm;
    unsigned char M[L_str_zbk];
} 
K_m22_t;

typedef struct {
    int n, p_pm;
    unsigned char M[Nstrok_m28][L_str_zbk];
} 
K_m28_t;

typedef struct {
    int n, p_pm;
    unsigned char M[Nb2p_max][Nstrok_m23][L_str_zbk];
} K_m23_t;
#endif

typedef struct {
    double Tk;
    int psb_bn, psb_on, p_zag;
}
par_tek_k_t;

#define Napr_max 6	//число направлений

typedef struct{
		double Tk;
		int p_mrz, p_zap_obr, p_sn_obr, p_par_KA,
			p_ik8, p_ik15, p_sb_93, ctrlZipU, 
			ctrlZipS, p_sb_mrz, p_no_sli,
			p_prop_k, Rezh_93, Rezh_mrz,
			p_sb_KS, typeRes;
		int p_sb_sli_zbk;
}zna4_sob_o1_t;

typedef struct{
		double Tk;
		int p_mrz, p_zap_obr, p_sn_obr, p_par_KA,
			p_kbo, p_bort, Rezh,
			p_prop_s, p_prop_u, p_no_R1_s, p_no_R1_u,
			p_no_sli, p_sb_PO, p_sb_TO, p_sb_OP,
			p_m32, p_m33;
}zna4_sob_kbo_t;

typedef struct{
		double Tk;
		int p_mrz, p_zap_obr, p_sn_obr, p_par_KA,
			p_ono, p_bort, Rezh,
			p_no_U10, p_no_sli, p_NGC, 
			p_Cat_B_s, p_Cat_B_u, p_m32, p_m33;
}zna4_sob_ono_t;

typedef	struct{
		double Tk;
		int p_mrz, p_zap_obr, p_sn_obr, p_par_KA,
			p_dno, p_bort, Rezh, p_no_kadr,
			p_no_sli, p_NR_PO, p_Cat_B;
}zna4_sob_dno_t;

typedef	struct{
		double Tk;
		int p_mrz, p_mrz_all, p_ots_BD, p_par_KA_all,
			p_zap_obr, p_sn_obr, p_bort, Rezh,
			p_buf_kbo_obz, p_buf_ono_obz, p_buf_dno_obz, p_buf_01_obz,
			p_ik8, p_ik15, p_no_sli, p_osn, p_m32, p_m33,
			p_form_BUF_KA, typeRes;
}zna4_sob_o27_t;

typedef	struct{
		Buf_zna4_sob_t BORT;
		zna4_sob_o1_t O1;
		zna4_sob_kbo_t KBO;
		zna4_sob_dno_t DNO;
		zna4_sob_ono_t ONO;
		zna4_sob_o27_t O27;
}zna4_sob_o2_t;

typedef	struct{
		double Tk;
		int p_mrz, p_vid_Bnak, p_kv,
			p_sb_BD_Bnak, p_sb_BD_M32, p_sb_BD_M33, p_sb_BD_Bzs,
			n_napr, p_zap_obr, p_buf_obz_onn[Napr_max], p_no_obr, typeRes;
		int p_vid_kpi_upk, p_ok_pnc_et1, p_ok_pnc_et2, p_sb_pnc, p_vid_kpi_bsi, p_vid_kpi_bso,
			p_vid_kpi_edit_code, p_vid_kpi_diagn, p_vid_kpi_edit_par;
}zna4_sob_o3_t;

typedef struct{

	zna4_sob_o2_t sob_o1_o2[Napr_max];

	zna4_sob_o3_t O3;

}All_zna4_sob_t;

#define SZOF_Mzbk 3134 * 64 /* Szbk*Bzbk */

typedef struct {
    par_tek_k_t Par_tek_k;
    k_pr_sb_t K_pr_sb;
    k_pr_t Kpr_t[25];
#ifndef _UP2DATE_IK15
    K_m3_t K_m3;
    K_m7_t K_m7;
    K_m8_t K_m8;
    K_m13_t K_m13;
    K_m21_t K_m21;
    K_m22_t K_m22;
#else
    K_m1_t K_m1;
	K_m4_t K_m4;
    K_m8_t K_m8;
	K_m9_t K_m9;
    K_m14_t K_m14;
    K_m22_t K_m22;
	K_m23_t K_m23;
	K_m28_t K_m28;
	xsb_zbk_t Xsb_zbk;
#endif
    /* Для сохранения Mzbk на случай последующего формирования IK15 */
    unsigned char Mzbk[SZOF_Mzbk];
}
bvix_1_t;

#ifdef _UP2DATE_IK15
typedef struct{

    K_m1_t K_m1;
	K_m4_t K_m4;
    K_m8_t K_m8;
	K_m9_t K_m9;
    K_m14_t K_m14;
    K_m22_t K_m22;
	K_m23_t K_m23;
	K_m28_t K_m28;
}
K_m_prom_t;
#endif

//информация из M_VIX
typedef struct {
    k_pr_t Kpr_t[2];
    R1_t R1s;
    R1_t R1u;
    pr_sboi_to_t Psb_s;
    pr_sboi_to_t Psb_u;
    M_32_t M32;
    M_33_t M33;
    b2sli_t b2sli;
#ifndef _UP2DATE_IK15
    sis_bao_v_t SIS_BAO_V;
#else
    Buf_zna4_sob_t Buf_zna4_sob;
	int FK_BAO[6];
#endif
    int P_rej;
	struct{
		Res_fk_t Res_fk, Res_fk1;
	} FK;
	CBK_i18_t cbk_i18; /* Из M_VIX */
    IK_attr_t IK_attr;
}
bvix_2_t;

//информация из ZBK
typedef struct {
    double Tk, Tk_prev, Tk_prev2;
    k_pr_t Kpr_t_s, Kpr_t_u;
	out_vosst_k_t out_vosst_k;
	unsigned char Pzn_sob[size_Pzn_sob];
#ifndef _UP2DATE_IK15
	int FK_BAO[6];
	Buf_zna4_sob_t Buf_zna4_sob;
    CBK_i18_t cbk_i18; /* Из M_VIX */
#else	
	b2sli_t b2sli;
    CBK_i18_t cbk_i18; /*Из SLI IK-15 - M22  */
	CBK_i10_t cbk_i10;
	OK_t OK;
	MChI_t MChI[Nb2p_max]; //m_sli_p_sm
	sis_bao_v_t SIS_BAO_V;
#endif
}
bvix_3_t;

#ifndef _UP2DATE_IK15
typedef struct {
        int N[25], ID[25][73];
}
T_s_t;
#endif

typedef struct {
	unsigned x: 5;// для установки до нужной позиции
    unsigned p_fr_bk: 1;
    unsigned p_fr_bc: 1;
    unsigned tip_dl_k: 1;
    unsigned p_dl_k: 1;
    unsigned M_str1: 13;
    unsigned tip_str1: 1;
    unsigned osh_dl_str: 1;
    unsigned p_nk: 1;
	unsigned x1: 7;// // 5 int

}
par_osh_t;

typedef struct {
    int nzp;
    double t[11];
}
par_buf_t;

typedef struct {
    par_buf_t buf[18];
}
k_buf_sb_t;

typedef struct {
    Xszhat_t Xszhat;
    Mvos_t Mvos;
    Par_vos_t Par_vos[Npol_max];
}
par_k_neobr_t;

#define zX_BUF_SZ ((3042 + 400) * 2324) // 7069608 + 929600

typedef struct {
	par_k_neobr_t par_k_neobr[2];
#ifndef _ZLIB_
	short X[Ny_max * Nx_max];
	short X_u[Ny_upk * Nx_max];
#else
	unsigned int sz0_zX, sz1_zX;
	unsigned char zX[zX_BUF_SZ];
#endif
}
NSI_t;

//------------------  DNO --------------

typedef struct
{
    /* Номер кадра */
    int Nk;
	double Tk;

    /* Из bvix_1_t */
    par_tek_k_t Par_tek_k;
    k_pr_sb_t K_pr_sb;

    par_BSI_t par_BSI;
	buf_upr_UPK_t buf_upr_UPK;
    b2sli_t b2sli;
	k_pr_t Par_kadr;
	OK_t par_OK;
	int p_form, p_newMRZ;
	MRZ_t MRZ;
	MCPP_t MCPP;
	komand_t komand;
    NSI_t NSI;
	unsigned int CRC32;
}
buf_o1_dno_t;

//----------------- ONO ----------

typedef struct {
int p_ik15, p_ik8, p_BTf;
}
Tip_kadr_t;

typedef struct {
int p_ik8, p_sh_u, p_sh_f;
}
Rezh_SPO_BO_t;

typedef struct {
//	pasport_k_t Pasp_k;
    R1_t R1;
    pr_sboi_to_t Psb_to;
}
par_k_obr_t;

//----------------- ONO ----------
typedef struct
{
    /* Номер кадра */
    int Nk;
    double Tk;

    /* Из bvix_1_t */
    par_tek_k_t Par_tek_k;
    k_pr_sb_t K_pr_sb;

	par_BSI_t par_BSI[2];
    b2sli_t b2sli;
	buf_upr_UPK_t buf_upr_UPK;
    sis_bao_v_t SIS_BAO_V;
	k_pr_t Par_b_obr[2];
	par_k_obr_t par_k_obr[2];
	k_pr_t Par_kadr[2];
	OK_t par_OK;
	int P_rej, p_form, p_newMRZ;
	MRZ_t MRZ;
	MCPP_t MCPP;
	komand_t komand;
	unsigned int CRC32;
#ifdef _RASTR
	koef_reg_t bij_s[3];
	koef_reg_t bij_u[3];
#endif
	Buf_zna4_sob_t Buf_zna4_sob;
}
buf_o1_ono_t;

//----------------- KBO ----------
typedef struct
{
    /* Номер кадра */
    int Nk;
    double Tk;
	par_BSI_t par_BSI[2];

    /* Из bvix_1_t */
    par_tek_k_t Par_tek_k;
    k_pr_sb_t K_pr_sb;

    b2sli_t b2sli;
	buf_upr_UPK_t buf_upr_UPK;
    sis_bao_v_t SIS_BAO_V;
	M_32_t M32;
	M_33_t M33;
	k_pr_t Par_b_obr[2];
	par_k_obr_t par_k_obr[2];
	k_pr_t Par_kadr[2];
	OK_t par_OK;
	int p_form, p_newMRZ;
	MRZ_t MRZ;
	MCPP_t MCPP;
	komand_t komand;
    NSI_t NSI;
#ifdef _RASTR
	koef_reg_t bij_s[3];
	koef_reg_t bij_u[3];
#endif
	unsigned int CRC32;
}
buf_o1_kbo_t;

//----------------- CIM ----------
#define dop_zX_BUF_SZ_CIK (zX_BUF_SZ / 2)
#define zX_BUF_SZ_CIK (zX_BUF_SZ + dop_zX_BUF_SZ_CIK)

typedef struct
{
    /* Номер кадра */
    int Nk;
    double Tk;
    pasport_k_t Pasp_k[2];
	par_BSI_t par_BSI[2];

    b2sli_t b2sli;
	buf_upr_UPK_t buf_upr_UPK;
    CBK_i18_t cbk_i18;
    sis_bao_v_t SIS_BAO_V;
	int p_form;
	MRZ_t MRZ;
	MCPP_t MCPP;
    /* Не отрывать от dopNSI!!! */
    NSI_t NSI;
    /* Добавка к NSI для упаковки кадров, не прошедших БСИ */
	unsigned char dopNSI[dop_zX_BUF_SZ_CIK];
#ifdef _RASTR
	koef_reg_t bij_s[3];
	koef_reg_t bij_u[3];
#endif
//----------------- CIM ----------
	int P_rej;
	int  flag_SPK;      /* 1 - есть данные по ШПК, иначе не определено */
	int  flag_UPK;      /* 1 - есть данные по УПК, иначе  не определено */
	int  flag_FKP4;     /* 1 - УПК в режиме ФКП4, иначе полный растр */
    /* Для сохранения Mzbk на случай последующего формирования IK15 */
    unsigned char Mzbk[SZOF_Mzbk];
    M_VIX_t M_VIX;
	unsigned int CRC32;
}
buf_o1_cim_t;

//----------------- OBZ ----------
typedef struct
{
	m_sli_p_t M_SLI_p[Nb2p_max];
    m_sli_sm_t M_SLI_sm[Nb2sm_max];
    m_sli_or_t M_SLI_or[Nb2or_max];
    int nz_p, nz_or, nz_sm;

}
buf_sli_pi8_t;

typedef struct
	{
		double ts;
	    par_or_t par_or[2 * NorIK8max];
		int n_m;
	}
m_sli_orPi8_t;

/* Состав данных покадрового взаимодействия ПКООИ О1 - О2 */
typedef struct
{
    /* Номер кадра */
    int Nk;
    double Tk;
    /* Паспорт кадра */
//    pasport_k_t Pasp_k;

    /* Из bvix_1_t */
    par_tek_k_t Par_tek_k;
    k_pr_sb_t K_pr_sb;

    /* Из bvix_2_t */
    b2sli_t b2sli;
	buf_upr_UPK_t buf_upr_UPK;
	par_BSI_t BSI;
    sis_bao_v_t SIS_BAO_V;
	M_32_t M32;
	M_33_t M33;
	OK_t par_OK;
    int P_rej, Rezh[2];
	MRZ_t MRZ;
	MCPP_t MCPP;
	komand_t komand;
	struct{
		Res_fk_t Res_fk, Res_fk1;
	} FK;
	Buf_zna4_sob_t Buf_zna4_sob;
	zna4_sob_o1_t zna4_sob_o1;
	CBK_i18_t cbk_i18;
	int p_ru;
	unsigned int CRC32;
}
buf_o1_obz_t;

#endif

#if defined _PKOOI_O2 || defined _PKOOI_O3

#define Zr_sh 120
#define Zr_up 96
#define _Zc 256
#define Nr1 5
#define Nr2 11
#define dt_03 1

#define MaxNbuf_contr_OP 6

/* Формирование ТС */

#define Ntmp_max 2000
#define Nka_max 15
#define Nror_max 40
#define Nrb_max 11
#define Ktm32_max 2000
#define Ktm33_max 1000
#define Kts_max 12
#define Len_zgl 8


#define max_gr_tS	16 // количество граничных точек
#define max_gr_tU	5 // количество граничных точек УПК БАО
#define Ntm_max	8191	//
#define Nmax_tm32	200	//максимальное число сообщений ТМ32
#define Nmax_tm33	200	//максимальное число сообщений ТМ33
#define d_32	100	//размер сообщения TM32
#define d_33	100	//размер сообщения TM33
#define d_34	100	//размер сообщения TM34

typedef struct {
    short nom_b, nom_r, p_tr;
} bz_t;

typedef struct {
	int Pkto_s, Pkto_u, Pkop_s, Pkop_u, P_s, P_u; //Выход contrTO
	double p_1spo, p_2spo, p_3spo, p_1upo, p_2upo, p_3upo; //Выход contrPO
	int p_spo, p_upo; //Выход contrPO
}res_ctrl_kbo_t;

/* Состав данных покадрового взаимодействия основного канала ПКООИ-О2 с УО2 */
typedef struct
{
    int Nk;
	double Tk;
	MCPP_t MCPP;
	Buf_zna4_sob_t Buf_zna4_sob;
	zna4_sob_ono_t zna4_sob_ono;

	otm4ngc_U10_t ngcU10;
	otm_U10_t otU10_u;
	Cat_okr_t Cat_okr;
	Cat_okr_t Cat_okr_u;

	Cat_B_t CAT_B;
	//Cat_Bprit_t CAT_Bprit;
	Cat_B_t upkCAT_B;
	//Cat_Bprit_t upkCAT_Bprit;

	Cat_B_pix_t CAT_B_pix;
	Cat_B_pix_t upkCAT_B_pix;

	buf_upr_UPK_t buf_upr_UPK;

	M_32_t M32;
    M_33_t M33;
	int p_obr;
	unsigned int CRC32;
}
buf_ono_obz_t; /* от канала основной наземной обработки */

/* Состав данных покадрового взаимодействия детального канала ПКООИ-О2 с УО2 */
typedef struct
{
    int Nk;
    double Tk;
	Cat_B_t upkCAT_B;
	Cat_B_pix_t upkCAT_B_pix;
	buf_upr_UPK_t buf_upr_UPK;
	MCPP_t MCPP;
	Buf_zna4_sob_t Buf_zna4_sob;
	zna4_sob_dno_t zna4_sob_dno;

	otm_U10_t otU10_u;
	Cat_okr_t Cat_okr_u;

	int p_obr;
	unsigned int CRC32;
}
buf_dno_obz_t; /* от канала детальной наземной обработки */

typedef struct
{
	int N;
	struct {
	double Tk;
	Cat_B_t upkCAT_B;
	Cat_B_pix_t upkCAT_B_pix;
	}buf[4];
} buf_CAT_B_dno_t;

/* Состав данных покадрового взаимодействия канала ПКООИ-О2, ан.борт., с УО2 */
typedef struct
{
    int Nk;
    double Tk;
	MCPP_t MCPP;
	Buf_zna4_sob_t Buf_zna4_sob;
	zna4_sob_kbo_t zna4_sob_kbo;
	res_ctrl_kbo_t Res_ctrl_kbo;
    par_BSI_t BSI;

    M_32_t M32;
    M_33_t M33;
	b2sli_t b2sli;

	otm4ngc_U10_t ngcU10;
	otm_U10_t otU10_u;
	Cat_okr_t Cat_okr;
	Cat_okr_t Cat_okr_u;

	int p_obr;
	unsigned int CRC32;
}
buf_kbo_obz_t; /* от канала контороля бортовой обработки */

typedef struct{
	int err_cnt;
	int over_cnt;
	int nbuf;
}buf_io_stat_t;

typedef struct{
	buf_io_stat_t bst;
	buf_o1_obz_t bufs[2];
}b2_o1_obz_t;

typedef struct{
	buf_io_stat_t bst;
	buf_kbo_obz_t bufs[2];
}b2_kbo_obz_t;

typedef struct{
	buf_io_stat_t bst;
	buf_ono_obz_t bufs[2];
}b2_ono_obz_t;

typedef struct{
	buf_io_stat_t bst;
	buf_dno_obz_t bufs[2];
}b2_dno_obz_t;

/* Состав данных покадрового взаимодействия ПКООИ-О2 с О3 */

/* Структуры для расчета контролируемости */

#define MTP_max      1500  /* Максимальное количество внутренних точек прямоугольника */
#define MTR_max      600  /*максимальное количество внутренних точек района*/

typedef struct
{
	double sh, dl;
}
VnT_t;

typedef struct	/* Структура параметров РОР */
{
    int Type;            /* Тип задания РОР */
	int Nygl;            /* Количество угловых точек РОР */
    VnT_t YglT[100];     /* Координаты угловых точек в географической системе координат */
	double R;            /* Радиус района */
    VnT_t Cntr;          /* Центр РОР в географической системе координат */
    double shag;         /* Расстояние между внутренними точками РОР */

}
ROR_t;

typedef struct	/* Набор всех параметров РОР */
{
    int Nror;
    ROR_t ROR[Nror_max];
}
M_ROR_t;

typedef struct	/* Структура представления внутренних точек РОР */
{
	int M;               /* Количество внутренних точек РОР */
	int errMTP;          /* Количество неучтенных точек прямоугольника из-за ограничений */
	int errMTR;          /* Количество неучтенных точек РОР из-за ограничений */
	VnT_t VnT[MTR_max];  /* Координаты внутренних точек РОР в географической системе координат */
}
ParROR_t;

typedef struct	/* Набор всех VnT_ROR_t */
{
    int Nror;
    ParROR_t VnTR[Nror_max];
}
M_VnT_ROR_t;

typedef struct
{
	/* Структура показателей контролируемости РОР */

	double K1t;          /* Показтель контролируемости района КА в текущий момент времени */
	int M;               /* Количество внутренних точек РОР */
	int PrkonT[MTR_max];  /* Признак контролируемости внутренних точек РОР */
}
KontrROR_t;

typedef struct
{
	int Nror;
	ROR_t ROR[Nror_max];
	ParROR_t VnTR[Nror_max];
	KontrROR_t KontrROR[Nror_max];
	int KROR[Nror_max];
}
ROR_data_t;

typedef struct
{
	unsigned short p_k_s, p_k_u, p_sb_obz, p_fk1, p_fk2,
		p_sb_obz_u, p_fk1_u;

}spo_bo_t;

typedef struct
{
	short p_isp, czk, p_isp_u, p_rastr, p_upr_upk;
}bao_t;

typedef struct
{
	unsigned short p_ik8, p_ik15, pk_bosst_sh, pk_vosst_u, pM_sb, psb_R_sh, psb_R_u,
		R_sh, R_u, psb_spo_bo, psb_pks_i, psb_net, psb_d;

}obr_o1_t;

typedef struct
{
	unsigned short p_mrz, Pn_s, Pk_s, Pobz,
		psb_net_vx, psb_net_vix, psb_can, R, psb_d;

}obr_t;

typedef struct
{
	unsigned short psb_net_kbo, psb_net_ono, psb_net_o1, p_sm_kan, p_kan,
		p_dort, p_osn;

}obr_obz_t;

typedef struct
{
	obr_o1_t Obr_o1;
	obr_t Obr_kbo, Obr_ono, Obr_dno;
	obr_obz_t Obr_obz;
}
par_obr_po_napr_t;

typedef struct {
	unsigned short h, m;
	double s;
}t_sut_t;

typedef struct
{
	t_sut_t Tn, Tk;
}ry_t;

typedef struct
{
	int Niyn, NKA, Tip;
	ry_t RY;
	bao_t BAO;
	int BAO_V;
	par_BSI_t BSI;
	int BSO[4];
	spo_bo_t SPO_BO;
	int UFK, Pk_8_15, Priys, Pniyn, p_o1, p_o21, p_o23, p_o25, p_o27, b_z;
}trakt_t;

typedef struct
{
   int pr_obr, pr_PNC, NprC1, NprC2;
}bort_t;

typedef struct
{
   double timeIK;
   int CU, obrab, Tip, Ncel1, Ncel2, Nk;
   int PKU, PKD, Par, typeRes;
   res_ctrl_kbo_t Res_ctrl_kbo;
}nazem_t;

typedef struct {
	int Nka, p_mrz, pim, idet_sn_mrz, obz_cnt;
	int Nror, Nug;
	double Rk[3], M1[9], fi[max_gr_tS], lbd[max_gr_tS],
			Fug[max_gr_tU], Lug[max_gr_tU], fi_c[max_gr_tS], lbd_c[max_gr_tS], fi_n[max_gr_tS], lbd_n[max_gr_tS],
			Fun, Lun;
	KontrROR_t KontrROR[/*Nka_max * */Nror_max];    /* Массив характеристик показателей контролируемости РОР */
	int KROR[Nror_max];
	int	Pka, PbaoV, PbaoSh, PbaoU, BAO_V, Pkp, Pp, Pbl, Pr, PBR, PJV, Ppr;
	MRZ_t MRZ;
	MCPP_t MCPP;
    IK_attr_t IK_attr;
	par_obr_po_napr_t par_obr_po_napr;
	//spo_bo_t Par_spo_bo;
	bao_t Par_bao;
	int BSO[4];
	int Pisp_pk_oi[4];
	struct{
		Res_fk_t Res_fk, Res_fk1;
	} FK;
	resFK_BAO_t resFK_BAO;
	//int FK_BAO[2],FK1[2],FK2[2];
	bort_t bort;
	nazem_t nazem;
	int NprC1_napr, NprC2_napr;

	Buf_zna4_sob_t Buf_zna4_sob;

	trakt_t Trakt;

    buf_sli_t BUF_SLI;
}
Buf_napr_t;

typedef struct
{
	int Nkou;
	int Nka;
    /* Номер кадра */
    int Nk;
	double Tk;

	KontrROR_t KontrROR[Nror_max];
	int KROR[Nror_max];
	M_32_t M32;
	M_33_t M33;
	int tip_obr;
	int Ncel1_b, Ncel2_b;
	int Ncel1_z, Ncel2_z;
	Mb_t Mb;
	OK_t par_OK;

	par_obr_po_napr_t par_obr_po_napr;
	bao_t Par_bao;
	trakt_t Trakt;
	MCPP_t MCPP[5];
	res_ctrl_kbo_t Res_ctrl_kbo;
	struct{
		Res_fk_t Res_fk, Res_fk1;
	} FK;
	resFK_BAO_t resFK_BAO;

	int p_kv_o2_MRZ;

	Buf_zna4_sob_t Buf_zna4_sob[5];

	zna4_sob_o2_t zna4_sob_o2;

	int p_obr, p_obr_b;
	b2sli_t b2sli;

	unsigned int CRC32;
}
buf_obz_onn_t;

typedef struct
{
	int p;
	double Tk;
	buf_obz_onn_t Buf_obz_onn[2];
}
BUF_OBZ_ONN_t;

/* Сбои РО */
#define Nzp_ob_max 200
#define Nzp_k_max 5
typedef struct
{
    int Nk;
    int Nzp_k;
    int n[Nzp_k_max], m[Nzp_k_max], k_ns[Nzp_k_max];
}
par_ns_po_t;
typedef struct
{
    int Nzp_ob;
    par_ns_po_t  par_ns[Nzp_ob_max];
}
mns_po_t;

typedef struct{
	int n_o1;
	buf_o1_obz_t buf_o1_obz;
}Bvx_o1_t;

typedef struct{
	int n_kbo;
	buf_kbo_obz_t buf_kbo_obz[2];
}Bvx_kbo_t;

typedef struct{
	int n_ono;
	buf_ono_obz_t buf_ono_obz[2];
}Bvx_ono_t;

typedef struct{
	int n_dno;
	buf_dno_obz_t buf_dno_obz[2];
}Bvx_dno_t;

#endif

#ifdef _PKOOI_O3

typedef struct {
    unsigned int N, Piz, Piv, Pib, Nka;
}
par_ob_t;

typedef struct {
	unsigned int Tfi;
    unsigned int Pd, Pc, Pnv;
    par_ob_t par_obC1;
    unsigned int Ps, Pid;
	unsigned int Nror, Pt, Pgp;
    unsigned int Ntrs, Cn, Cv, tsn, tsv;
    unsigned int t_obn, t_sopr, dmin, dmax;
    int Frs, Lrs;
    unsigned int Ers, DBT;
	int BT;
    int Xk, Yk, Zk, Xs, Ys, Zs, Psxy, Psxz, Psyz;
    unsigned int SGkx, SGky, SGkz, SGsx, SGsy, SGsz;
    int Pkxy, Pkxz, Pkyz;
    unsigned int tfv;
    int Fcb, Lcb;
    unsigned int Dbmin, Dbmax, Erb, Pos, Pk;
}
Ktm32_t;

typedef struct {
	unsigned int Tfi;
    unsigned int Pd;
    par_ob_t par_obJv;
    unsigned int Psn, Pid, Pbao;
    unsigned int Nskv;
    unsigned int tobn;
    unsigned int tsn, tsv, tnab, Mn, Mv;
    int Fmv, Lmv;
    unsigned int dmax, dmin, Ev, Hn, Hv;
	unsigned int Ntrbr;
}
Ktm33_t;

typedef struct {
    unsigned int Tfi;
    unsigned int p_im, Pror[5], Pbr, Pjv, Pobr,
                 K_m34[Napr_max], K_m32, K_m33;
    /* Сдвиг от времени имитации*/
	int dTim;
	unsigned int rezerv[10];
}
Kmpo_t;

typedef struct {
    unsigned int Tfi;
    unsigned int Nka, Pka;
    unsigned int Pv, Ns, Kts, Pvo, NROR[2], Pbl, Pr, Ppr;
	int Fshg[max_gr_tS], Lshg[max_gr_tS];
	int Fug[max_gr_tU], Lug[max_gr_tU];
	int Fun, Lun;

}
Ktm34_t;

/* Состав данных взаимодействия ПКООИ-О3 с ПКС-КП */
typedef struct {

	Kmpo_t Kmpo;

	Ktm34_t KTM34[Napr_max][4];

	Ktm32_t KTM32[Nmax_tm32];

	Ktm33_t KTM33[Nmax_tm33];

   	unsigned int KS;
}
Bnak_t;

typedef struct
{
	int Nnapr;
	unsigned short NNnapr_o3, NNnapr_obr;
	int psb_d;

}
par_obm_t;

typedef struct {
	double K[Nror_max][Napr_max];
	int N;
	unsigned int Pror[Nror_max];
	double t_form_msrr, t_in_mrz, t_kv, spT, dTim;
	int Nkv, p_vix, pr_kv, PIM, PBR, PJV, pbx;
	par_obm_t Par_obm;
	int p_izm_mrz, p_msrr, p_mrz;
	int obm_VKP, PKU_MRZ, PKU_MCPP, PKD_C1, PKD_C2, IUN[6], NprC1/*Ц1*/, NprC2/*Ц2*/; //Для результатов обработки по системе на ПКООИ-о3
    int typeRes;
	int contrRORs, contrRORu;
}
Buf_syst_t;

typedef struct
{
	 int /*nom_b,*/ /*nom_M,*/ p_soob, p_tr, p_vosst, p_blag, n_aM32, p_pbl;
    double shst, dlst, ee, ae, be,
        t_obn, t_sopr, azst, dazst;
    int n_n, n_v;
    double tmin, tmax;
    int tip, kl, gos, R, n_st, p_sb;
	int Nsbkdr, Nsbfr, NsbPO, NB_SLI;
	int Pd, Poc, pnv;
	par_ob_t par_obC1;
	int Pid;
	par_ob_t par_ob1, par_ob2;
	double Xk, Yk, Zk, Xs, Ys, Zs, Tfv,
		Psxy, Psxz, Psyz,
		SGkx, SGky, SGkz, SGsx, SGsy, SGsz,
		Pkxy, Pkxz, Pkyz,
		Fcb, Lcb, Dbmin, Dbmax, Erb;

	//шестимерный вектор в инерциальной системе координат
	double Xk_i, Yk_i, Zk_i,
		Xs_i, Ys_i, Zs_i,
		SGkx_i, SGky_i, SGkz_i, SGsx_i, SGsy_i, SGsz_i,
		Psxy_i, Psxz_i, Psyz_i, Pkxy_i, Pkxz_i, Pkyz_i;

	int Ntr1, Ntr2, Ntrs;
	int un_KA[4], un_IUN[4]; //массивы номеров аппаратов и направлений соответственно
	double Vk, ugb;

	double fi[3], lbd[3]; //широта и долгота точки падения

#ifdef _TEST_TIME
	time_tr_sev_t time_tr_sev[2];
	double t_pred_ono[2], t_itog_ono[2];
	double t_27[2];
	double t_zav;
#endif

}
m32u_t;

typedef struct
{
    BUF_TR_attr_t attr;
    m32u_t par_32[N_M32_max];
}
M32u_t;

typedef struct
{
    int nom_jv, p_soob, Pd;
    double shst, dlst, ee, ae, be,
           t_obn_s, t_obn_ds, tnab;
    int p_ds, p_bao, un_KA[4], un_IUN[4];
	float alfa, beta, q_min, q_max, h_min, h_max;
	par_ob_t par_obC1;
	int Pid, p_cam, p_blag;
	par_ob_t par_ob1, par_ob2;
	int Ntr1, Ntr2, Nvskv, Ntrbr;
	par_ob_t par_br;
	int pr_k;
	int p_bao_d;

#ifdef _TEST_TIME
	double t0_jv[2], tk_jv[2];
	double t_pred_ono[2], t_itog_ono[2];
	double t_27[2];
	double t_zav;
#endif
}
m33u_t;

typedef struct
{
    BUF_TR_attr_t attr;
    m33u_t par_33[Ncel_max];
}
M33u_t;


//структуры для объединенияразных иун
//структура буферов Bnak и CO
typedef struct
{
	M_32_t m32[Napr_max];
	int N_bnak[Napr_max][N_M32_max]; //номер текущего сообщения в массиве Bnak
	int Nk[Napr_max][N_M32_max]; //запоминаем номер кадра, на котором пришло сообщение

}BUF_m32_t;

typedef struct
{
	M_33_t m33[Napr_max];
	int N_bnak[Napr_max][N_M33_max]; //номер текущего сообщения в массиве Bnak
	int Nk[Napr_max][N_M33_max]; //запоминаем номер кадра, на котором пришло сообщение

}BUF_m33_t;

//структура с результатами идентификации
typedef struct {
	//ID_napr_t ID[N_M32_max], ID0[N_M32_max];
	int ID[N_M32_max][2], ID0[N_M32_max][2], RA[N_M32_max], RB[N_M32_max], CA[N_M32_max], CB[N_M32_max], IDS[N_M32_max][2];
	int nid, nRA, nRB, nCA, nCB, nid0, nIDS;
}ID_t;

//Признаки наличия сообщений в СО
typedef struct
{
	int PS_pod, PS_png, PS_iod, PS_ing;
}PS_t;

#ifdef _TEST_TIME
typedef struct  
{
	time_tr_sev_t time_tr_sev[4];
	double t_pred_ono[4], t_itog_ono[4];
	double t_27[4];
}time_for_M32u_t;
#endif

//Буфер фиксации номеров и результатов объединения CO[idx_Napr] и CO[jdx] для проидентифицированных сообщений
typedef struct
{
	M_32_t m32;
	int N_Napr_idx[N_M32_max];
	int N_Napr_jdx[N_M32_max];
	int ID_idx[N_M32_max];
	int ID_jdx[N_M32_max];
	int N_bnak_idx/*[Napr_max]*/[N_M32_max], N_bnak_jdx[N_M32_max]; //номер проидентифицированного сообщения в массиве Bnak
	int kol; //количество записей которые необходимо удалить из bnak c 1ого и 2ого направления
#ifdef _TEST_TIME
	time_for_M32u_t timeM32u[N_M32_max];
#endif
}BUF_Rez_ID_CO_t;

//структуры для ЯВ, посчитанная 1_5 при объединении итоговых одиночных сообщений
typedef struct
{
	double fi[3], lbd[3], a[3], b[3], e[3];
	int d[3];
	double t[3];
	int Ntrs;
	int p_soob, p_tr, pnv;
	double t_obn;
}jv_t;


typedef struct
{
	jv_t jv[N_M32_max];
	int n; //количество par_jv
}Prognoz_jv_t;

typedef struct
{
	int N, N_zav, Tip_or, Tip_k;
	par_obr_po_napr_t par_obr_po_napr;
	MCPP_t MCPP[5];
}napr_o3_t;

typedef struct
{
	T_sev_t tmsrr;//St_ONTime
	int Nnapr;//
	unsigned short NNnapr_o3, NNnapr_obr, p_obm_27;//
	int psb_d, p_vix, p_sb_kv;//
	double t_kv;//
	int Nkv;//
	napr_o3_t napr_o3[6];

}msrr_o3_t;

/////////////////////////////////////////////////////////////////////////////////

#if !defined _SPO_KOY || defined WIN32
typedef struct
{
//    sp_ui32_t	vc;					/* Код версии формата структуры массива. Текущая версия = 1 */
//    sp_ui32_t	sa;					/* Системный адрес компоненты */
//    sp_f64_t	tform;					/* Время формирования МСРР в сек */
//    sp_f64_t	St_ONTime;                      	/* Время включения (исполнения первой функции - ф.инициализации). Сохраняется функцией инициализации в общей памяти О3, затем копируется в структуру */
//    sp_f64_t	St_RSTime;                      	/* Время последнего определения Рабочего состояния */
//    sp_ui32_t	St_RS;                  		/* Рабочее состояние. 1-исправно, 2-неисправно, 3-неполная исправность, 0 и др.зн.- не определено  */
//    sp_ui32_t	St_AccRS[4];				/* Аккумулятор рабочего состояния. В [i] заносится кол-во переходов в состояние i */
//    sp_f64_t	St_FKTime;                      	/* Время последнего ФК */
//    sp_ui32_t	St_RAFK;                        	/* Результат последнего ФК. 1-Норма, 2-Ненорма, 3-Неполная норма, 0 и др.- не определено */
//    sp_ui32_t	St_AccFK[4];				/* Аккумулятор результатов ФК. В [i] заносится кол-во переходов в состояние i */
//    sp_f64_t	St_PRezTime;                      	/* Время последнего определения Приоритета резервирования */
//    sp_ui32_t	St_PRez;                         	/* Приоритет в схеме резервирования. 1-основной, 2-рез1, 3-рез2, 0 и др. - не определено */
//    sp_f64_t	St_RS_ILVTime;                      	/* Время последнего определения Рабочего состояния ИЛВ*/
//    sp_ui32_t	St_RS_ILV;                          	/* Рабочее состояние ИЛВ. 1-исправно, 2-неисправно, 3-неполная исправность, 0 и др.зн.- не определено  */
//    sp_ui32_t	St_AccRS_ILV[4];			/* Аккумулятор рабочего состояния. В [i] заносится кол-во переходов в состояние i */
//    sp_f64_t	St_RRTime;                      	/* Время последнего определения Режима работы */
//    sp_ui32_t	St_RR;                              	/* Режим работы. 1-НБР, 2-ПБР, 3-БР, 0 и др. - Не определено  */
//    sp_f64_t	St_RUTime;                      	/* Время последнего определения Режима управления */
//    sp_ui32_t	St_RU;                              	/* Режим управления. 1-МУ, 2-ЦУ, 0 и др. - не определено  */
//    sp_f64_t	St_FRRTime;                      	/* Время последнего определения Функционального режима работы */
//    sp_ui32_t	St_FRR;                             	/* Функциональный режим работы. Код режима индивидуален для каждого объекта управления: 1,...N, 0 и др.  - не определено   */
//    sp_f64_t	Err_SETime;                         	/* Время последней системной ошибки	*/
//    sp_ui32_t	Err_SECode;                         	/* Код последней системной ошибки, который устанавливает функция ПК-СПО в случае неуспешного завершения внутри программы  */
//    sp_ui32_t	Err_AccSE;				/* Аккумулятор кол-ва системных ошибок. В него заносится общее кол-во системных ошибок */
//    sp_f64_t	Err_FETime;                         	/* Время последней функциональной ошибки  */
//    sp_ui32_t	Err_FECode;                         	/* Код последней функциональной ошибки, который устанавливает функция ПК (но не ПК-СПО) в случае неуспешного завершения внутри программы  */
//    sp_ui32_t	Err_AccFE;				/* Аккумулятор кол-ва системных ошибок. В него заносится общее кол-во системных ошибок */
//    sp_f64_t	St_MRZTime;                      	/* Время последнего определения МРЗ */
//    sp_ui32_t	St_MRZ;					/* Признак наличия МРЗ. 1- нет МРЗ, 2-установлено новое МРЗ, 3-коррекция МРЗ,  0 и др.зн.- не определено  */
//    sp_f64_t	St_ProcTime;                      	/* Время последнего определения режима работы по МРЗ */
//    sp_ui32_t	St_Proc;				/* Признак режима работы по МРЗ. 1- нет работы (холостой ход), 2- есть работа по МРЗ, 3- работа по  МРЗ приостановлена,  0 и др.зн.- не определено  */
//    sp_ui32_t	dsz;					/* Длина структуры индивидуальных данных по компоненте */
//    sp_ui32_t	HdrCRC32;                           	/* контрольная сумма  sp_msrr_t без последнего поля */

	double	tform;	/* Время формирования МСРР в сек */
	int		St_MRZ;  /* Признак наличия МРЗ. 1- нет МРЗ, 2-установлено новое МРЗ, 3-коррекция МРЗ,  0 и др.зн.- не определено  */
	double	St_MRZTime;  /* Время последнего определения МРЗ */
	int		St_Proc;  /* Признак режима работы по МРЗ. 1- нет работы (холостой ход), 2- есть работа по МРЗ, 3- работа по  МРЗ приостановлена,  0 и др.зн.- не определено  */

} sp_msrr_t;
/////////////////////////////////////////////////////////////////////////////////
#endif

//#if !defined _SPO_KOY || defined WIN32
typedef struct
{
 int	y;
 int	m;
 int	d;
 int	h;
 int	min;
 double	sec;

}DateDATA;
//#endif

enum STL_color {
	GREY,
	RED,
	YELLOW,
	GREEN,
	WHITE,
	GREY_HIDE,
	PURPLE,
	DEFAULT,
 };

typedef struct
{
	int nom_tr, p_tr, p_soob;
	DateDATA t_obn;
	int  t_sopr;
    double shst, dlst, azst;
    int ror, gos, pd, tip;
	DateDATA tmin, tmax;
	int n_n, n_v;
	int t_sopr_st[3];
	int p_cam, p_cam1, p_blag, no_SLI;
}
par_M32_otobr_t; //параметры Ц1 по УИН

typedef struct
{
	int nom_tr, p_soob;
	DateDATA t_obn;
	int tnab;
	double shst, dlst;
	float alfa, beta;
	float h_min, h_max, q_min, q_max;
	int p_ds, p_BAO;
	int p_cam, p_blag;
}
par_M33_otobr_t; //Параметры Ц2 по ИУН

typedef struct
{
	DateDATA Tk;						//Время
	int Ncel;							//Кол-во Ц1
	par_M32_otobr_t par_M32_otob27[10]; //параметры Ц1
	int Nka, Nn;						//Номер КА и номер ИУН

	int STL[32];
	int sound;
}
Otobr_M32_t; //Ц1 по ИУН

typedef struct
{
	DateDATA Tk;						//Время
	int Ncel;							//Кол-во Ц2
	par_M33_otobr_t par_M33_otob27[10]; //Параметры Ц2
	int Nka, Nn;						//Номер КА и номер ИУН

	int STL[12];
	int sound;
}
Otobr_M33_t; //Ц2 по ИУН

typedef struct
{
	int Nn, Nka, Nk;
	DateDATA Tk;
	int tip, vitok;

	DateDATA begin, end;
	int type_k, result_SPO;
	int RORs, RORu, blik_c, blik_gor, imit, num_film, Ncel1, Ncel2, Ncel_imit1, Ncel_imit2;
	int err_BSO, err_BKOI;
    int typeRes;
}
HeadResIUN_t;

typedef struct
{
	int Nbso, funk, inter, in_k;
}
BSO_tract_t;

typedef struct
{
	int FK_BAO, FK1, FK2;
}
FK_tract_t;

typedef struct
{
	int BAOs, BAOu, BAO_V;
	BSO_tract_t BSOs, BSOu;
	FK_tract_t FKs, FKu;
	int MKP[4], SPO_BO[3], status[2];
	int excnge_m_c, excnge_m_u;
	int stat_obr_s, stat_obr_u;
	int SLI;
}
stat_BO_t;

typedef struct
{
	int set;
	DateDATA time;
	int duration, district;
	double shst, dlst, radius;
}
targeting_t;

typedef struct
{
	int IK, line93;
}
ctrl_BSI_t;

typedef struct
{
	targeting_t targeting;
	ctrl_BSI_t BSIs, BSIu;
	int ctrl_BKOI[3];
	int kooi_o1[6], kooi_o21[7], kooi_o23[6], kooi_o25[7], kooi_o27[4], kooi_o3;
	int out_o27b, out_o27z;
}
stat_NO_t;

typedef struct
{
	int p_MRZ, blik_c, blik_gor, imit, Ncel1, Ncel2, Ncel_imit1, Ncel_imit2, err_BSO, err_BKOI;
	stat_BO_t stat_BO_tract;
	par_BSI_t stat_BSI;
	stat_NO_t stat_NO_tract;
    int typeRes;
}
STL_result_IUN_t;

typedef struct
{
	HeadResIUN_t HEADER;
	stat_BO_t stat_BO_tract;
	par_BSI_t stat_BSI;
	stat_NO_t stat_NO_tract;

	STL_result_IUN_t STL;
}
result_IUN_t;

typedef struct
{
	int sign, early_sign; // Прием сигнала; прием сигнала раньше
}
out_interrupt_t; //Внешние прерывания

typedef struct
{
	int avail_LINK, distr_LINK, ap_prer; //Наличие Link; искажение Link; аппаратные прерывания;
}
stat_BSO_t; //Состояние БСО

typedef struct
{
	int init, result; //Инициализация; результат
}
excnge_MKO_t; //Обмен МКО с

typedef struct
{
	int init, excnge, OK; //Инициализация; обмен; наличие ОК
}
excnge_FC_t; //Обмен FC с БС БАО

typedef struct
{
	excnge_MKO_t UFK,CBK;		//Обмен МКО с УФК и ЦБК
	excnge_FC_t SPK, UPK;		//Обмен FC с БС БАО ШПК и УПК
	int distr_spk, distr_upk;	//Нарушение структура кадра
}
excngeDATA; //Обмен

typedef struct
{
	 int correct, mode, result, result_BAO; //correct - ФК1;  mode, result - ФК2;  result_BAO - ФК БАО
}
FK_t; //ФК

typedef struct
{
	int no_SPO_BO, rdy, stat_mode;		//Стили готовности и состояния режима

	stat_BSO_t BSOS, BSOU;	//Стили состояния БСО
	out_interrupt_t NK, SM; //Стили прерываний
	excngeDATA Exchange;	//Стили обменов
	FK_t SPK, UPK;			//Стили ФК
}
STL_SPO_t; //Масив стилей для СПО БО(общее)

typedef struct
{
	DateDATA time;											//Время
	int cnt_i18, Nk, rdy, mode_SPO_BO, stat_mode, Nka, Niun;	//Параметры сис-мы

	stat_BSO_t BSOS, BSOU;										//Состояние БСО (ШПК и УПК)
	out_interrupt_t NK, SM;										//Внешние прерывания (НК и СМ)
	excngeDATA Exchange;										//Обмен по МКО и FC
	FK_t SPK, UPK;												//ФК (ШПК и УПК)

	STL_SPO_t STL;												//Стили для СПО БО(общее)
}
stat_SPO_BO_t;

typedef struct
{
	int inf_BO, distr_BO, inf_PO, distr_PO, inf_SPO, distr_SPO, ctrl_interrupt;
}
BM_BSO_t; //Параметры состояния ВМ

typedef struct
{
	BM_BSO_t BM1, BM2, BM3, BM4;
}
BSO_t; //Параметры состояния 4 ВМ

typedef struct
{
	BSO_t BSOS, BSOU; //Параметры состояния 4 ВМ (ШПК и УПК)
}
sost_BSO_t; //Состояние БСО

typedef struct
{
	int i1, i3, i4, i5, i6, i12, excnge, time_d;
}
excnge_MKO_CBK_t; // Обмен по МКО с ЦБК

typedef struct
{
	int init, delivery_complete, excnge_time;
}
excnge_MKO_UFK_t; //Обмен МКО с БС УФК

typedef struct
{
	int phase, N_str, N_cbk, BS_BAO, N_fr;
}
fault_str_k_t; //параметры нарушений структуры кадра

typedef struct
{
	fault_str_k_t SPK, UPK;	//Нарушения структуры кадра для ШПК и УПК
}
distr_str_k_t;	//Нарушение структуры кадра

typedef struct
{
	int in_inf, ctrl_MO, ctrl_SKO, dif_MO, dif_SKO;
}
FK1_t; //Параметры ФК1

typedef struct
{
	FK1_t SPK, UPK;
}
results_FK1_t; //Результаты ФК1

typedef struct
{
	int mode, result;
}
FK2_t; //параметры ФК2

typedef struct
{
	FK2_t SPK, UPK;
}
results_FK2_t; //Результаты ФК2

typedef struct
{
	int std1, std2, std3, std4;
}
std_FK_BAO_t; //Критериий результатов ФК БАО

typedef struct
{
	std_FK_BAO_t SPK[2], UPK[2];
}
results_FK_BAO_t; //Результаты ФК БАО


typedef struct
{
	int no, SPO_BO, rdy, stat_mode;					//Стили готовности и состояния режима

	sost_BSO_t sost_BSO;				//Стили Состояния БСО
	excnge_MKO_CBK_t MKO_CBK;			//Стили обмена по МКО с ЦБК
	excnge_MKO_UFK_t MKO_UFK;			//Стили обмена по МКО с УФК
	distr_str_k_t isk_str_k;			//Стили нарушения структуры кадра
	results_FK1_t results_FK1;			//Стили результатов ФК1
	results_FK2_t results_FK2;			//Стили результатов ФК2
	results_FK_BAO_t results_FK_BAO;	//Стили результатов ФК БАО
}
STL_SPOadv_t; //Массив стилей для СПО БО (подробное)



typedef struct
{
	DateDATA time;										//Время
	int cnt_i18, Nk, rdy, mode_SPO_BO, stat_mode, Nka, Niun;	//Параметры СПО БО

	sost_BSO_t sost_BSO;									//Состояние БСО
	excnge_MKO_CBK_t MKO_CBK;								//Обмен по МКО с ЦБК
	excnge_MKO_UFK_t MKO_UFK;								//Обмен по МКО с УФК
	distr_str_k_t isk_str_k;								//Искажение структуры кадра
	results_FK1_t results_FK1;								//результаты ФК1
	results_FK2_t results_FK2;								//Результаты ФК2
	results_FK_BAO_t results_FK_BAO;						//результаты ФК БАО

	STL_SPOadv_t STL;										//Массив стилей ждя СПО БО (подробное)
}
stat_SPO_BO_advanced_t;

typedef struct{
		struct
		{
			/**/unsigned int FK1: 1;/*Число непрохождений ФК1*/
			/**/unsigned int FK2: 1;/*Число непрохождений ФК2*/
			unsigned int p_no_kadr_0: 1;   /* Пропуск кадровой информации ШПК */
			unsigned int p_no_kadr_1: 1;   /* Пропуск кадровой информации УПК */
			unsigned int p_M32: 1;   /* Фиксация объектов типа 1 */
			unsigned int p_M33: 1;   /* Фиксация объектов типа 2 */
		}
		izm_bort;

		struct
		{
			/**/unsigned int p_no_sli: 1; /*Признак отсутствия СЛИ*/
			/**/unsigned int p_prop_s: 1; /*Пропуск кадра ШПК*/
			/**/unsigned int p_no_R1_s: 1; /*Признак отсутсвия R1 по ШПК*/
			/**/unsigned int p_prop_u: 1; /*Пропуск кадра УПК*/
			/**/unsigned int p_no_R1_u: 1; /*Признак отсутсвия R1 по УПК*/
			/**/unsigned int p_93_mrz: 1; /*Контроль строки 93 и МРЗ*/
			/**/unsigned int ctrl_szhat_s: 1; /*Контроль сжатия ШПК*/
			/**/unsigned int ctrl_szhat_u: 1; /*Контроль сжатия УПК*/
		}izm_o1;

		struct
		{
			/**/unsigned int p_no_U10_s: 1;	/*Признак недоставерности информации в каталоге И10 (ТО) ШПК: 1-инф-я не достоверна; 0-инф-я достоверна*/
			unsigned int p_Cat_B_s: 1;		/*Признак обнаружения объетов Ц1 камерой ШПК*/
			/**/unsigned int NGC: 1;		/*Признак обнаружения НГЦ*/
			/**/unsigned int p_no_U10_u: 1; /*Признак недоставерности информации в каталоге И10 (ТО) УПК*/
			unsigned int p_Cat_B_u: 1;		/*Признак обнаружения объетов Ц1 камерой УПК*/
			unsigned int p_m32: 1;			/*Признак обнаружения объетов Ц1*/
			unsigned int p_m33: 1;			/*Признак обнаружения объетов Ц2*/
		}izm_ono;

		struct
		{
			unsigned int p_prop_s: 1;  /*Пропуск кадра ШПК: 1 - пропущен; 0 - не пропущен */
			unsigned int p_no_R1_s: 1; /*Признак отсутсвия R1 по ШПК*/
			unsigned int p_prop_u: 1;  /*Пропуск кадра УПК: 1 - пропущен; 0 - не пропущен*/
			unsigned int p_no_R1_u: 1; /*Признак отсутсвия R1 по УПК*/
			unsigned int p_sb_PO: 1;   /*Контроль ПО*/
			unsigned int p_sb_TO: 1;   /*Контроль ТО*/
			unsigned int p_sb_OP: 1;   /*Контроль ОП*/
			unsigned int p_m32: 1;	   /*Признак обнаружения объетов Ц1*/
			unsigned int p_m33: 1;	   /*Признак обнаружения объетов Ц2*/				
		}izm_kbo;

		struct
		{
			unsigned int p_no_kadr: 1; /*Признак отсутствия кадра ФКПЧ*/
			/**/unsigned int p_no_U10_fkp4: 1; /*Признак недоставерности информации в каталоге И10 (ТО) ФКПЧ*/
			/**/unsigned int obnar_fkp4: 1; /*Обнаружение по ФКПЧ*/
		}izm_dno;

		struct
		{
			/**/unsigned int p_m32: 1;	   /*Признак обнаружения объетов Ц1*/
			/**/unsigned int p_m33: 1;	   /*Признак обнаружения объетов Ц2*/
		}izm_o27;

}izm_t;

typedef struct {
		
	struct {
			/**/unsigned int FK1;/*Число непрохождений ФК1*/
			/**/unsigned int FK2;/*Число непрохождений ФК2*/
			unsigned int p_no_kadr_0;   /* Пропуск кадровой информации ШПК */
			unsigned int p_no_kadr_1;   /* Пропуск кадровой информации УПК */
			unsigned int p_M32;   /* Фиксация объектов типа 1 */
			unsigned int p_M33;   /* Фиксация объектов типа 2 */
	} izm_bort;

		struct
		{
			/**/unsigned int p_no_sli; /*Признак отсутствия СЛИ*/
			/**/unsigned int p_prop_s; /*Пропуск кадра ШПК*/
			/**/unsigned int p_no_R1_s; /*Признак отсутсвия R1 по ШПК*/
			/**/unsigned int p_prop_u; /*Пропуск кадра УПК*/
			/**/unsigned int p_no_R1_u; /*Признак отсутсвия R1 по УПК*/
			/**/unsigned int p_93_mrz; /*Контроль строки 93 и МРЗ*/
			/**/unsigned int ctrl_szhat_s; /*Контроль сжатия ШПК*/
			/**/unsigned int ctrl_szhat_u; /*Контроль сжатия УПК*/
		}izm_o1;

		struct
		{
			/**/unsigned int p_no_U10_s;	/*Признак недоставерности информации в каталоге И10 (ТО) ШПК-инф-я не достоверна; 0-инф-я достоверна*/
			unsigned int p_Cat_B_s;		/*Признак обнаружения объетов Ц1 камерой ШПК*/
			/**/unsigned int NGC;		/*Признак обнаружения НГЦ*/
			/**/unsigned int p_no_U10_u; /*Признак недоставерности информации в каталоге И10 (ТО) УПК*/
			unsigned int p_Cat_B_u;		/*Признак обнаружения объетов Ц1 камерой УПК*/
			unsigned int p_m32;			/*Признак обнаружения объетов Ц1*/
			unsigned int p_m33;			/*Признак обнаружения объетов Ц2*/
		}izm_ono;

		struct
		{
			unsigned int p_prop_s;  /*Пропуск кадра ШПК - пропущен; 0 - не пропущен */
			unsigned int p_no_R1_s; /*Признак отсутсвия R1 по ШПК*/
			unsigned int p_prop_u;  /*Пропуск кадра УПК - пропущен; 0 - не пропущен*/
			unsigned int p_no_R1_u; /*Признак отсутсвия R1 по УПК*/
			unsigned int p_sb_PO;   /*Контроль ПО*/
			unsigned int p_sb_TO;   /*Контроль ТО*/
			unsigned int p_sb_OP;   /*Контроль ОП*/
			unsigned int p_m32;	   /*Признак обнаружения объетов Ц1*/
			unsigned int p_m33;	   /*Признак обнаружения объетов Ц2*/				
		}izm_kbo;

		struct
		{
			unsigned int p_no_kadr; /*Признак отсутствия кадра ФКПЧ*/
			/**/unsigned int p_no_U10_fkp4; /*Признак недоставерности информации в каталоге И10 (ТО) ФКПЧ*/
			/**/unsigned int obnar_fkp4; /*Обнаружение по ФКПЧ*/
		}izm_dno;

		struct
		{
			/**/unsigned int p_m32;	   /*Признак обнаружения объетов Ц1*/
			/**/unsigned int p_m33;	   /*Признак обнаружения объетов Ц2*/
		}izm_o27;

} sum_izm_t;

typedef struct {
					sum_izm_t sum_izm;	/*Массив сумм признаков с изменениями за последние 5 мин*/
					izm_t izm[75];  /*Массивы признаков с зафиксированными изменениями за последние 5 мин*/
}izm_5m_t;

/*----------------------------------------------------------------------------------------*/
//ЗНАЧИМЫЕ СОБЫТИЯ ОДНОГО ИУН
/*Заголовок*/
typedef struct
{
	DateDATA time;  //Дата и время кадра
	int tipIK;		//Тип кадра
	int Nk;			//Номер кадра
	int Rezh;		//Режим
	int no_SPO_BO;	//Работа без СПО-БО
}
header_events_iun_t;

/*БОРТ*/
typedef struct
{
	int fk_bao_spk, fk_bao_upk, PNC, SZK;							//ФК БАО ШПК, УПК, Система ПНЦ, СЗК					
	int rezh_UPK, GEO, PNC_go, FKP4_go;								//Назначен режим УПК, ГЕО-точки, Разрешение ПНЦ, Разрешение ФКПЧ
	int shtat_rezh_SPK, shtat_rezh_UPK, stac_PO_SPK, stac_PO_UPK;	//Штатный режим ШПК, УПК, Стационар ПО ШПК, УПК
	int FK1, FK2, SLI;												//ФК1, ФК2, СЛИ
	int prop_k_spk, prop_k_upk;											//Пропуск кадров ШПК, УПК
	int kadr_s_BS_C1, kadr_s_BS_C2;									//Кадры с БС с Ц1, с Ц2
	int beg_PNC, end_PNC;											//Начало ПНЦ, окончание ПНЦ
}
buf_events_bort_t;

/*Предварительная обработка кадра (о1)*/
typedef struct
{
	int obm_s_o27;			//Обмен с ПКООИ-о27
	int p_MRZ;				//МРЗ
	int netIK;				//Нет ИК
	int prop_SLI;			//Пропуск СЛИ
	int prop_k_spk;			//Пропуск кадра ШПК
	int R1_SPK;				//Прием R1 ШПК
	int prop_k_upk;			//Пропуск кадра УПК
	int R1_UPK;				//Прием R1 УПК
	int kontr_93_MRZ;		//Контроль строки 93 и МРЗ
	int kontr_szhat_SPK;	//Контроль сжатия ШПК
	int kontr_szhat_UPK;	//Контроль сжатия УПК
	//int errTime;			//Ошибка выдачи МСРР при смене даты и времени
}
buf_events_o1_t;

/*Основной канал (ОНО)*/
typedef struct
{
	int obm_s_o27;		//Обмен с ПКООИ-о27
	int p_MRZ;			//МРЗ
	int processing;		//Обработка
	int no_BUF_SLI;		//Нет BUF_SLI
	int R1_noU10_SPK;	//Есть R1 и нет U10 ШПК
	int obnar_SPK;		//Обнаружение по ШПК
	int obnar_NGC;		//Обнаружение НГЦ
	int R1_noU10_UPK;	//Есть R1 и нет U10 УПК
	int obnar_UPK;		//Обнаружение по ШПК
	int kadr_s_C1;		//Кадры с Ц1
	int kadr_s_C2;		//Кадры с Ц2
	//int errTime;		//Ошибка выдачи МСРР при смене даты и времени
}
buf_events_ono_t;

/*Канал аналогичный бортовому (КБО)*/
typedef struct
{
	int obm_s_o27;		//Обмен с ПКООИ-о27
	int p_MRZ;			//МРЗ
	int processing;		//Обработка
	int no_BUF_SLI;		//Нет BUF_SLI
	int stac_SPK;		//Стационар ШПК
	int prop_k_spk;		//Пропуск кадра ШПК
	int prop_R1_SPK;	//Пропуск R1 ШПК
	int prop_k_upk;		//Пропуск кадра УПК
	int prop_R1_UPK;	//Пропуск R1 УПК
	int kontr_PO;		//Контроль ПО
	int kontr_TO;		//Контроль ТО
	int kontr_OP;		//Контроль ОП
	int kadr_s_C1;		//Кадры с Ц1
	int kadr_s_C2;		//Кадры с Ц2
	//int errTime;		//Ошибка выдачи МСРР при смене даты и времени
}
buf_events_kbo_t;

/*Детальный канал (ДНО)*/
typedef struct
{
	int obm_s_o27;		//Обмен с ПКООИ-о27
	int p_MRZ;			//МРЗ
	int processing;		//Обработка
	int no_BUF_SLI;		//Нет BUF_SLI
	int stac_FKP4;		//Стационар ФКПЧ
	int prop_k_FKP4;	//Пропуск кадра ФКПЧ
	int R1_noU10_FKP4;	//Есть R1 и нет U10 ФКПЧ
	int obnar_FKP4;		//Обнаружение ФКПЧ
	//int errTime;		//Ошибка выдачи МСРР при смене даты и времени
}
buf_events_dno_t;

/*Объединение результатов ИУН (о27)*/
typedef struct
{
	int typeRes;		//Статус резервирования
	int ONO_enter;		//НОРМА входа ОНО
	int p_MRZ;			//МРЗ
	int p_MRZ_o2;		//МРЗ на ПКООИ-о2
	int processing;		//Обработка
	int no_BUF_SLI;		//Нет BUF_SLI
	int kadr_s_C1;		//Кадры с Ц1
	int kadr_s_C2;		//Кадры с Ц2
	//int errTime;		//Ошибка выдачи МСРР при смене даты и времени
}	
buf_events_o27_t;

/*Стили для значимых событий одного ИУН*/
typedef struct
{		
	int HEADER;		
	buf_events_bort_t BORT;			//Стили борт
	buf_events_o1_t O1;				//Стили предварительной обработки кадра
	buf_events_kbo_t KBO;			//Стили канала аналогичного бортовому (КБО)
	buf_events_dno_t DNO;			//Стили основного канала (ОНО)
	buf_events_ono_t ONO;			//Стили детального канала (ДНО)
	buf_events_o27_t O27;
}
stl_events_iun_t;

/*Значимые события однго ИУН*/
typedef struct
{
	header_events_iun_t HEADER;			//Заголовок
	buf_events_bort_t BORT;				//Борт
	buf_events_o1_t O1;					//Предварительная обработка кадра
	buf_events_kbo_t KBO;				//Канал аналогичный бортовому (КБО)
	buf_events_dno_t DNO;				//Основной канал (ОНО)
	buf_events_ono_t ONO;				//Детальный канал (ДНО)
	buf_events_o27_t O27;

	stl_events_iun_t stl_events_iun;	//Массив стилей для значимых событий одного ИУН
}
buf_events_iun_t;
/*----------------------------------------------------------------------------------------*/

typedef struct
{
	Otobr_M32_t M32_ot;
	Otobr_M33_t M33_ot;

	result_IUN_t result_IUN;

	stat_SPO_BO_t stat_SPO_BO;
	stat_SPO_BO_advanced_t stat_SPO_BO_advanced;
	
	buf_events_iun_t BufIUN;
	izm_5m_t izm_5m;

	int Nk, Ncel1, Ncel2;


}
buf_otobrO27_t;

typedef struct
{
	int nom_tr, p_tr, p_soob;
	int un_KA[4],un_ROR[4], ID, danger;
	DateDATA t_obn;
	int  t_sopr;
    double shst, dlst, azst, shp, dlp;
    int ror, gos, pd;
	DateDATA tmin, tmax;
	int tip, n_n, n_v;
	DateDATA Tfv;
	double Xk, Yk, Zk, Xs, Ys, Zs, SGkx, SGky, SGkz;
}
par_M32u_otobr_t; //параметры Ц1 по сис-ме

typedef struct
{
	int nom_tr, p_soob;
	int un_KA[4],un_ROR[4], ID, source;
	DateDATA t_obn;
	int tnab;
	double shst, dlst;
	float alfa, beta;
	float h_min, h_max, q_min, q_max;
	int p_ds, p_BAO;
	int p_cam, p_blag;
}
par_M33u_otobr_t; //Параметры Ц2 по сис-ме

typedef struct
{
	int un_KA[3], ID, Cel; // un_KA - смена цвета в ячейках объединение КА и ИУН; ID - мена цвета при отсутствии идентификации
}
STLcel_t;

typedef struct
{
	DateDATA Tk;						//Время
	int Ncel;							//Количество Ц1
	par_M32u_otobr_t par_M32_otob3[10]; //Параметры Ц1
	int Nk;								//Номер кадра


	int p_MRZ, Ncel_stl;
	STLcel_t STL[10];					//Стили для Ц1
	int sound;
}
Otobr_M32u_t; //Ц1 по системе

typedef struct
{
	DateDATA Tk;						//Время
	int Ncel;							//Количество Ц2
	par_M33u_otobr_t par_M33_otob3[10];	//Параметры Ц2
	int Nk;								//Номер Кадра

	int p_MRZ, Ncel_stl;
	STLcel_t STL[10];					//Стили для Ц2
	int sound;
}
Otobr_M33u_t; //Ц2 по системе

typedef struct
{
	int SPK, UPK;
}_IUN; //Контролируемость 1-го ИУН

typedef struct

{
	_IUN IUN[6]; //Контролируемость ИУН
	int ROR_union, KA2; //Общая контролируемость
}
ROR_ot_t;

typedef struct
{
	int IUN[6];						//Смена цвета при отсутствии ИУН
	int unROR, RORs[18], RORu[240];	//Смена цвета при неконтролируемости района (для ШПК и УПК)
	int ROR_union[4],p_2KA[40];		//Смена цвета при отсутствии контр-ти с 2-ух КА
}
STL_ROR_t; //Массив стилей для контр-ти РОР

typedef struct
{
	DateDATA Tk;									//Время
	int numbers_IUN;									//Количество ИУН
	int N_KA[6], N_ROR_s[6], N_ROR_u[6], N_ROR_un;	//Параметры ИУН
	ROR_ot_t ROR[40];								//Контролируемость РОР

	STL_ROR_t STL;									//Стили для контр-ти
}
Otobr_ROR_t; //Контродируемость по системе

/*РЕЗУЛЬТАТЫ ОБРАБОТКИ ПО СИСТЕМЕ НА ПОКООИ-О3*/
typedef struct
{
	int PKU_MRZ, PKU_MCPP, PKSKP_TC, PKSKP_KV, PKD_C1, PKD_C2;
	int IUN[6];
}
obmen_t;

typedef struct
{
	DateDATA time;
	int count_IUN, obm_VKP;
	int typeRes;
	int rezerv[5];
	int IUN[6];
	int RORs, RORu;
	int Ncel1, Ncel2;
}
HeadRes_o3_t;

typedef struct
{
	int rezh, szhat;
}
BSI_t;

typedef struct
{
		int Niun, Nka, tip_orb, Nvitka, BAO, BAO_V, BSO, K1, K2, K3, K4, obrab, PNC, Ncel1, Ncel2;
		int FK_BAO[2];
		int FK1[2];
		int FK2[2];
		BSI_t BSIs, BSIu;
}
BT_IUN_t;


typedef struct
{
	int PO, TO, OP;
}
contr_t;


typedef struct
{
	int IK, MRZ, PKU, PKD, Par;
}
exch_t;


typedef struct
{
		int Niun, baz_napr, CU, tipIK, SPOBO, obrab, Ncel1, Ncel2, Tip;
		DateDATA begRU, endRU, timeIK;
		contr_t contr;
		exch_t exch;
		int Nk, typeRes;
}
NT_IUN_t;

typedef struct
{
	int NKA;
	int upk_done, BSI_done, BSO_done;
}
uprBTO_t;


typedef struct
{
	int kontr, base;
}
BKOI_t;

typedef struct
{
  int N, Ntek;
}
cmd_SPO_t;

typedef struct
{
	int NKA;
	cmd_SPO_t par, code, test;

}
uprSPO_t;

typedef struct
{
 int Niun, SPOBO, CelUk;
}
uprNTO_t;


typedef struct
{
	int Prog, MKP, TC;
}
PNC_t;

typedef struct
{
	uprBTO_t uprBTO;
	BKOI_t BKOI;
	uprNTO_t uprNTO;
	PNC_t PNC;
}
count_cmd_t;


typedef struct
{
	count_cmd_t count_cmd[3];
	uprSPO_t uprSPO[2];
}
par_cmd_t;

typedef struct
{
		int Niun, baz_napr, CU, tipIK, SPOBO, obrab, Ncel1, Ncel2, Tip;
		int begRU, endRU, timeIK;
		contr_t contr;
		exch_t exch;
		int typeRes;
}
NT_IUNstl_t;

typedef struct
{
	int count_IUN, obm_VKP;
	int typeRes;
	int rezerv[5];
	int IUN[6];
	int RORs, RORu;
	int Ncel1, Ncel2;
	BT_IUN_t bort_tract_IUN[4];
	NT_IUNstl_t nazem_tract_IUN[4];
	par_cmd_t par_cmd;
}
STL_PKOOIo3_t;

typedef struct
{
	HeadRes_o3_t Header;
	BT_IUN_t bort_tract_IUN[4];
	NT_IUN_t nazem_tract_IUN[4];
	par_cmd_t par_cmd;

	STL_PKOOIo3_t STL;
}
result_PKOOIo3_t;

typedef struct
{
	Otobr_ROR_t	ROR;
	Otobr_M32u_t M32u_ot;
	Otobr_M33u_t M33u_ot;
	result_PKOOIo3_t result_PKOOIo3;

	int Nk, lost_buf[6];
}
buf_otobrO3_t;

typedef struct
{
	Ktm32_t KTM32[Nmax_tm32];
    int Nvid, Nzap;
}buf_nvidKTM32_t;

typedef struct
{
	Ktm33_t KTM33[Nmax_tm33];
    int Nvid, Nzap;
}buf_nvidKTM33_t;

typedef struct{
	unsigned int RetCode, MsgTime, RegNum;
	int KS;
}
kv_t;

typedef struct{
	kv_t kv;
	int p_kv;
	MRZ_t *MRZ;
}
out_MRZ_o3_t;

typedef struct{
	kv_t kv;
	int p_kv;

}
out_komand_t;



#endif
/*
 * В процессорах _MultiCore: обход прерывания "ошибка адреса"
 * при извлечении/сохранении double по указателю, не выравненному
 * на 8-байтную границу, реализует оператор
 *     *(dbl_pointer) = (dbl_value)
 */
#define STORE_BYTES(dst, src, num_bytes) \
    memcpy(dst, src, num_bytes)
#ifndef _MultiCore
#define STORE_DBL(dbl_dst, dbl_src) *(dbl_dst) = *(dbl_src)
#else
#define STORE_DBL(dbl_dst, dbl_src) \
    STORE_BYTES(dbl_dst, dbl_src, sizeof (double))
#endif

/*
 * В процессорах _MultiCore: обход проблемы некорректной
 * реализации команды TRUNC как ROUND в FPU сопроцессоре
 */
#ifndef _MultiCore
#define DBL2INT(dbl_val)    (int)(dbl_val)
#elif __MACHINE__ == __BSOR2__
#define DBL2INT(dbl_val)    (int)floor(dbl_val)
#else
#define DBL2INT(dbl_val)    (int)floor(dbl_val)
#endif
#define DBL2SHORT(dbl_val)    (short)DBL2INT(dbl_val)

/*
 * Обеспечивает косвенный доступ к значению double
 */
typedef union union_double_t
{
  double dbl;
  struct
  {
    unsigned int lsw;
    unsigned int msw;
  } parts;
} v_double_t;

/*
 * Возведение в степень 2 как квадрат аргумента
 */
#ifndef pow2
#define pow2(x) ((x) * (x))
#endif

#ifdef _SPO_KOY

#ifndef WIN32
#include "../uvp/uvp_errDef.h"

#define printf(args...) sp_outLog(sp_LOGINFO, ##args)
#endif

#endif

#ifdef PRNT2MEM

#ifndef DBG_SPO_BO
/* Перенаправление пофайловой печати в общую область вывода */
#define FPRNT2MEM
#define fopen(fname, mode) ((FILE *)1)
#define fseek(stream, offset, origin) (0)
#define fread(buf, num_el, len_el, f) (0)
#define fwrite(buf, num_el, len_el, f) (0)
#define fclose(f)
#endif

#include "../ifunc/mem_prnt.h"

#else
int snprintf(char *string, size_t length, const char * format, ...);

#endif

#if defined _ZLIB_ || defined _SPO_KOY

#ifndef _COMP4_

#ifdef LINUX

#ifndef _ZLIB_
#define _ZLIB_
#endif

#define zlib_deflateInit deflateInit
#define zlib_inflateInit inflateInit
#define zlib_deflate deflate
#define zlib_inflate inflate
#define zlib_deflateReset deflateReset
#define zlib_deflateEnd deflateEnd
#define zlib_inflateEnd inflateEnd

#include <zlib.h>

#else

#include <linux/zlib.h>

#endif

/* Размер рабочей памяти ZLIB */
#define ZLIB_MEM_SZ   0x42000 /* 0xB000 для распаковки */

#ifdef _GLOB_DEF
unsigned char *zlib_mem[ZLIB_MEM_SZ] ATTR_ALIGNED(4);
#else
extern unsigned char zlib_mem[];
#endif

unsigned int
compress_kadr(
    unsigned char       *kadr_mem,
    unsigned int        kadr_mem_sz,
    unsigned char       *zkadr_mem,
    unsigned int        zkadr_mem_sz,
    int                 level);

unsigned int
uncompress_kadr(
    unsigned char       *zkadr_mem,
    unsigned int        zkadr_mem_sz,
    unsigned char       *kadr_mem,
    unsigned int        kadr_mem_sz);

#else
/* Упаковка фрагмента */
/* возвращает значение занятого обьема буфера упаковки */
unsigned comp4all(
    unsigned p1, /* одноканальный режим */
    unsigned short *bfr, /* массив фрагмента */
    unsigned dd, /* число опросов */
    unsigned dk, /* число каналов  */
    unsigned char *bmem, /* буфер упаковки */
    unsigned sizebmem); /* размер буфера для упаковки */

/* Распаковка фрагмента */
unsigned rec4all(
    unsigned p1, /* одноканальный режим */
    unsigned short *bnewfr, /* массив буфера распакованного фрагмента */
    unsigned dd, /* число опросов */
    unsigned dk, /* число каналов  */
    unsigned char *bmem, /* буфер упаковки */
    unsigned sizebmem); /* размер буфера упаковки */

#endif

#endif

#define MALLOC_LIM 0xEF00000
#define MALLOC_NUM 320

#define MALLOC_START malloc_cnt = 0; malloc_all = 0;\
	malloc_pool = (void *)malloc(MALLOC_NUM * sizeof (void *))

#define MALLOC_FREE \
   while (malloc_cnt)\
       free(malloc_pool[--malloc_cnt]);\
   free(malloc_pool)

#ifdef _GLOB_DEF
unsigned int malloc_cnt = 0;
unsigned int malloc_all = 0;
unsigned int malloc_lim = MALLOC_LIM;
void **malloc_pool;
char *malloc_tmp;
#else
extern unsigned int malloc_cnt;
extern unsigned int malloc_all;
extern unsigned int malloc_lim;
extern void **malloc_pool;
extern char *malloc_tmp;
#endif

#ifdef STATIC_MEM_ALLOC

char *mem_buf; // [MALLOC_LIM];

#define MALLOC(pobj, tobj, num) \
    malloc_cnt++;\
    if (malloc_all + MALLOC_ALIGN_SIZE(num * sizeof (tobj)) > malloc_lim) {\
        printf ("Warn: malloc for %s (cnt %d), exceeded %d bytes\n", #pobj, malloc_cnt, malloc_lim);\
        EXIT_SIT(7);\
    }\
	malloc_pool[malloc_cnt - 1] = (void *)((char *)(&pobj) - mem_buf);\
    pobj = (tobj*)MALLOC_ALIGN_ADDR(mem_buf + malloc_all);\
    malloc_all = (char *)(pobj + num) - mem_buf

#define MALLOC_ADDR(pobj, tobj, num) \
    malloc_cnt++;\
    if (malloc_all + MALLOC_ALIGN_SIZE(num * sizeof (tobj)) > malloc_lim) {\
        printf ("Warn: malloc for %s (cnt %d), exceeded %d bytes\n", #pobj, malloc_cnt, malloc_lim);\
        EXIT_SIT(7);\
    }\
	malloc_pool[malloc_cnt - 1] = (void *)((char *)(pobj) - mem_buf);\
    *pobj = (tobj*)MALLOC_ALIGN_ADDR(mem_buf + malloc_all);\
    malloc_all = (char *)(*pobj + num) - mem_buf

/* To recover pointers in globals */
#define GLOBALS_P_INI(pobj, ils_obj) \
	malloc_pool[malloc_cnt++] = (void *)((char *)(&pobj) - mem_buf);\
    pobj = ils_obj

#define free(pobj)

#define UVP_CTRL_INI(mem, uvp_ctrl, uvp_ctrl_t) \
		uvp_ctrl = (uvp_ctrl_t *)(mem + sizeof (void *) * (MALLOC_NUM + 2))

#define MALLOC_INI(mem, uvp_ctrl, uvp_ctrl_t) \
	mem_buf = mem;\
	malloc_lim = sizeof (mem);\
	malloc_pool = (void **)mem_buf;\
	malloc_all = sizeof (void *) * (MALLOC_NUM + 2);\
	memset (malloc_pool, 0, malloc_all);\
	malloc_pool[malloc_cnt++] = (void *)mem_buf;\
	UVP_CTRL_INI(mem, uvp_ctrl, uvp_ctrl_t);\
	malloc_all += sizeof (uvp_ctrl_t)

#define MALLOC_FIX \
		malloc_pool[MALLOC_NUM] = malloc_all;\
		malloc_pool[MALLOC_NUM + 1] = malloc_cnt

#define MALLOC_RECOVER(mem) \
	malloc_lim = sizeof (mem);\
	malloc_pool = (void **)mem;\
	mem_buf = (char *)malloc_pool[0];\
	for (i = 1; i < MALLOC_NUM; i++) {\
		void **pobj, *addr_obj;\
		if (malloc_pool[i] == 0)\
			break;\
		if ((unsigned int)malloc_pool[i] > malloc_lim) {\
			sp_outLog(sp_LOGALERT, "%s(): malloc_pool[%d](0x%X) > malloc_lim(0x%X)",\
		__func__, i, (int)malloc_pool[i], malloc_lim);\
			return sp_ERR;\
		}\
		pobj = (void **)((mem) + (int)malloc_pool[i]);\
		addr_obj = *pobj;\
		*pobj = (void *)((mem) + ((char *)addr_obj - mem_buf));\
	}\
	malloc_all = malloc_pool[MALLOC_NUM];\
	malloc_cnt = malloc_pool[MALLOC_NUM + 1];\
	mem_buf = mem;\
	malloc_pool[0] = (void *)mem_buf

#else

#define MALLOC(pobj, tobj, num) \
    malloc_cnt++;\
    if (malloc_all + MALLOC_ALIGN_SIZE(num * sizeof (tobj)) > malloc_lim)\
        printf ("Warn: malloc for %s (cnt %d) in %d bytes exceeded %d bytes\n", #pobj,\
            malloc_cnt, num * sizeof (tobj), malloc_lim);\
    pobj = (tobj*)malloc(MALLOC_ALIGN_SIZE((num) * sizeof (tobj)));\
    if (pobj ==  NULL) {\
        printf ("Fatal: malloc for %s (cnt %d) in %d bytes (malloc_all %d) returns NULL\n", #pobj,\
            malloc_cnt, num * sizeof (tobj), malloc_all);\
        EXIT_SIT(7);\
    }\
	malloc_pool[malloc_cnt - 1] = (void *)pobj;\
    pobj = (tobj*)MALLOC_ALIGN_ADDR(pobj);\
    malloc_all += MALLOC_ALIGN_SIZE((num) * sizeof (tobj))

#define GLOBALS_P_INI(pobj, ils_obj) \
    pobj = ils_obj

#endif

#define MALLOC_0(pobj, tobj, num)   MALLOC(pobj, tobj, num);\
    memset(pobj, 0, (num) * sizeof (tobj))

#ifndef _MultiCore

#ifdef WIN32
#define is_finite(d) (_finite(d))
#else
#define is_finite(d) (__finite(d))
#endif

#ifdef WIN32
#define snprintf _snprintf
#endif

#else /* _MultiCore */

#ifdef DBG_SPO_BO
/* Эмуляция файловых операций */

#define MC_FPRINTF_BUF_LEN  0x80000
#define MC_FPRINTF_BUF_DEL 512

#define fopen mc_fopen
#define fseek mc_fseek
#define fread mc_fread
#define fwrite mc_fwrite
#define fclose mc_fclose

#ifndef FPRNT2MEM
#define fprintf mc_fprintf
#endif

#define fscanf mc_fscanf

void mc_fprintf_buf_init(char *buf, int len, int del);
FILE *mc_fopen(char *fname, char *mode);
int mc_fseek(FILE *stream, long offset, int origin);
size_t mc_fread(void *buf, size_t len_el, size_t num_el, FILE *f);
size_t mc_fwrite(void *buf, size_t len_el, size_t num_el, FILE *f);
int mc_fclose(FILE *f);
int mc_fprintf(FILE *f, char *frmt, ...);
int mc_fscanf(FILE *f,  char *frmt, ...);

#endif

#ifdef WIN32

#define is_finite(d) (_finite(d))
#else
#define IS_FINITE_SCALE (~((1 << FP_INFINITE) | (1 << FP_NAN)))
#define FP_CLASS __fpclassifyd
#define is_finite(d) ((1 << FP_CLASS(d)) & IS_FINITE_SCALE)
#endif

#endif

/*
 * Отладка операций с double на FPU MC-24RT2.
 * Определены два режима обработки:
 * - трассировка и сохранение трассированных при включенном кэше данных
 * - контроль по ранее трассированным данным, кэш выключен,
 */
#ifdef DBL_DEBUG

#define SAVE_DBL_LIM 100000
#define DBL_DEBUG_MODE_SAVE 0
#define DBL_DEBUG_MODE_CTRL 1

typedef struct save_dbl_el {
//    char fname[12];
//    int line;
    double dbl;
} SAVE_DBL_EL_t;

typedef struct save_dbl_all {
    int mode, cnt;
    v_double_t de[SAVE_DBL_LIM + 1];
} SAVE_DBL_t;

#ifdef _GLOB_DEF
SAVE_DBL_t SAVE_DBL_obj;
int SAVE_DBL_cnt;
v_double_t saved_dbl;
v_double_t dbl_for_chck;
void *dbl_dbg_gl = &SAVE_DBL_obj;
int dbl_dbg_sz = sizeof (SAVE_DBL_obj);

/* Заглушка для точки останова по контролю значений double */
void dbl_debug_break(void) {
    return;
}
char for_name[256];

char
*basename(char *path)
{
    char seps[] = "\\/";
    char *token, *fname;

    strncpy(for_name, path, sizeof (for_name));
    token = strtok(for_name, seps);
    do {
        fname = token;
        token = strtok(NULL, seps);
    } while (token != NULL);

    return fname;
}

void
dbl_debug_io(int inout /* 0 - out, 1 - in */)
{
    FILE *finout;
    size_t rval;

    if (inout == 0) {
        SAVE_DBL_obj.mode = DBL_DEBUG_MODE_CTRL;
        SAVE_DBL_obj.cnt = SAVE_DBL_cnt;
    }

#ifdef WIN32
    finout = fopen("dbl_dbg.bin", (inout == 0)? "wb": "rb");

    if (finout) {
        if (inout == 0)
            rval = fwrite(&SAVE_DBL_obj, 1, sizeof (SAVE_DBL_t), finout);
        else
            rval = fread(&SAVE_DBL_obj, 1, sizeof (SAVE_DBL_t), finout);
        if (rval != 0)
            dbl_debug_break();
        fclose(finout);
    }
#endif
}

#else
extern SAVE_DBL_t SAVE_DBL_obj;
extern int SAVE_DBL_cnt;
extern v_double_t saved_dbl;
extern v_double_t dbl_for_chck;
extern void dbl_debug_break(void);
extern char *basename(char *path);
#endif

#ifdef DBL_DEBUG_CHECK
#define SAVE_DBL4DBG_INIT \
    dbl_debug_io(1);\
    SAVE_DBL_cnt = -1;\
    SAVE_DBL_obj.mode = DBL_DEBUG_MODE_CTRL
#else
#define SAVE_DBL4DBG_INIT \
    SAVE_DBL_cnt = -1;\
    SAVE_DBL_obj.mode = DBL_DEBUG_MODE_SAVE
#endif

#define SAVE_DBL4DBG_FINI \
    if (SAVE_DBL_obj.mode == DBL_DEBUG_MODE_SAVE)\
        dbl_debug_io(0)

#if 0
#define SAVE_DBL4DBG(dd) \
    if (SAVE_DBL_cnt < SAVE_DBL_LIM) {\
        SAVE_DBL_cnt++;\
        if (SAVE_DBL_obj.mode == DBL_DEBUG_MODE_SAVE) {\
            strncpy(SAVE_DBL_obj.de[SAVE_DBL_cnt].fname,\
                basename(__FILE__), 12);\
            SAVE_DBL_obj.de[SAVE_DBL_cnt].line = __LINE__;\
            SAVE_DBL_obj.de[SAVE_DBL_cnt].dbl = dd;\
        } else {\
            dbl_for_chck.dbl = dd;\
            if (SAVE_DBL_cnt > SAVE_DBL_obj.cnt)\
                    dbl_debug_break();\
            else if (strncmp(SAVE_DBL_obj.de[SAVE_DBL_cnt].fname, __FILE__, 12) == 0 ||\
                SAVE_DBL_obj.de[SAVE_DBL_cnt].line != __LINE__  ||\
                SAVE_DBL_obj.de[SAVE_DBL_cnt].dbl != dbl_for_chck.dbl)\
                    dbl_debug_break();\
        }\
    }
#endif

#define SAVE_DBL4DBG(dd) \
    if (SAVE_DBL_cnt < SAVE_DBL_LIM) {\
        SAVE_DBL_cnt++;\
        if (SAVE_DBL_obj.mode == DBL_DEBUG_MODE_SAVE) {\
            SAVE_DBL_obj.de[SAVE_DBL_cnt].dbl = dd;\
        } else {\
            dbl_for_chck.dbl = dd;\
            if (SAVE_DBL_cnt > SAVE_DBL_obj.cnt)\
                dbl_debug_break();\
            else if (SAVE_DBL_obj.de[SAVE_DBL_cnt].dbl != dbl_for_chck.dbl) {\
                saved_dbl.dbl = SAVE_DBL_obj.de[SAVE_DBL_cnt].dbl;\
                dbl_debug_break();\
            }\
        }\
    }

#else

#define SAVE_DBL4DBG_INIT
#define SAVE_DBL4DBG_FINI
#define SAVE_DBL4DBG(dd)

#endif

#define PBL_ZONE_U10_NOTM 2
#define PBL_NCP_K 0.5

void EXIT_SIT(int err);

unsigned short checksum(void *mem, int len);

#define PATH_FILM_LEN 256

void SET_PATH(char *path, char *path_arg);

#define PO_Rab_len ((sizeof (double) * Nx_max * ZstrMax +\
        sizeof (int) * ZstrMax))

/* Реализация деления на целое в диапазоне 1-15 через умножение */
#ifndef _MultiCore
#define POW_DEL   16
#define MAX_DELIT 16
#define GET_PAR_DEL(a) ((1 << (POW_DEL + 1)) + a)/(a << 1)

/* z = x / y: ushort MULT_DEL(ushort x, ushort y, uint r) */
#define MULT_DEL(z, x, y, r) \
	r = (x) * (y);\
	(z) = (unsigned short)((r >> POW_DEL) + ((r >> (POW_DEL - 1)) & 0x1));

#ifdef _GLOB_DEF
int m_del[MAX_DELIT] = {
    0,
	GET_PAR_DEL(1),
	GET_PAR_DEL(2),
	GET_PAR_DEL(3),
	GET_PAR_DEL(4),
	GET_PAR_DEL(5),
	GET_PAR_DEL(6),
	GET_PAR_DEL(7),
	GET_PAR_DEL(8),
	GET_PAR_DEL(9),
	GET_PAR_DEL(10),
	GET_PAR_DEL(11),
	GET_PAR_DEL(12),
	GET_PAR_DEL(13),
	GET_PAR_DEL(14),
	GET_PAR_DEL(15),
};
#else
extern int m_del[MAX_DELIT];
#endif

#endif

#endif /* structsH */


