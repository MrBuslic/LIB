/*
 *
 * Общие определения управления вычислительным процессом (УВП)
 *
 * $Revision: 1.0 $
 *
 */

#ifndef _ILS_DEF_H_
#define _ILS_DEF_H_

#include "../ifunc/rt_serv.h"

#define N_ILS_MAX       100 /* число элементов инф.-лог. схемы (ИЛС) max */
//#define N_FPM_TO        2   /* число ФПМ TO */
//#define N_ILS_TO        10  /* число элементов ИЛС TO */

#define INI_PROC        -2
#define PRED_KADR       -1
#define END_PROC        999

#define PREFIX_NULL

#define MIN(a, b)       ((a < b)? (a): (b))

enum FPM_TST_NUM
{
    FPM_0,       /* номер блока 0 */
    FPM_1,       /* номер блока 1 */
    N_FPM_TST    /* число ФПМ TST */
};

/* ИМЕНА параметров */
#define NAME_ERROR      "ERROR !!!"
#define NAME_EL0        "el0"
#define NAME_EL1        "el1"
#define NAME_toX        "toX"

#define N_EL1           1000

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_TST
{
    ind_EL0,
    ind_EL1,
    N_ILS_TST   /* число элементов ИЛС TST */
};

#define EL0_t   uint8_t
#define EL1_t   uint8_t

/* Траекторная обработка */

enum FPM_TO_NUM
{
    FPM_SLI,    /* номер FPM SLI */
#ifndef _WITHOUT_FK
    FPM_FK,     /* номер FPM FK */
    FPM_upkFK,  /* номер FPM FK */
#endif
    FPM_upkSDV, /* номер FPM upkSDV */
    FPM_upkTR,  /* номер FPM upkTR */
    FPM_SDV,    /* номер FPM SDV */
    FPM_TR,     /* номер FPM TR */
#ifndef _WITHOUT_PER
	FPM_PER,    /* номер FPM PER */
#endif
    FPM_ID,     /* номер FPM ID */
    FPM_OP,     /* номер FPM OP */
    FPM_NGC,    /* номер FPM NGC */
    FPM_OPG,    /* номер FPM OPG */
	FPM_JV,     /* номер FPM JV */
#ifndef _WITHOUT_FVI
    FPM_FVI,    /* номер FPM FVI */
#endif
    FPM_DOST,   /* номер FPM DOST */
#ifdef _PKOOI_O2
    FPM_onoID,  /* номер FPM ID ONO */
    FPM_onoOP,  /* номер FPM OP ONO */
	FPM_onoOPG, /* номер FPM OPG ONO */
#endif
};

#define N_FPM_TO      (FPM_DOST + 1)    /* число ФПМ ТО */
#ifdef _PKOOI_O2
#define N_FPM_onoTO   N_FPM_TO
#endif

#define N_FPM_dnoTO    3

/* ИМЕНА параметров */
#define NAME(par)       "NAME_"#par

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_TO
{
    ind_SD_ob,
    ind_SD,
    ind_Par_com,
	ind_Par_com_spk,
    ind_Par_target,
    ind_Par_po,
    ind_Par_to,
    ind_Par_op,
    ind_Par_gospr,
#ifdef _PKOOI_O2
	ind_Par_gospr_2_7,
#endif
#if !defined _WITHOUT_PER || defined _PAR_KA_BD
    ind_Par_per,
#endif
    ind_Par_dost,
    ind_Par_ngc,
    ind_Par_sli,
    ind_b2sli,
    ind_b2i01,
    ind_BUF_SLI,
    ind_Mb,
    ind_R1,
    ind_H,
    ind_U10,
    ind_CAT_tr,
    ind_CAT_B_ob,
    ind_CAT_B,
    ind_CAT_B_pix,
    ind_CAT_Bprit,
    ind_M32,
    ind_Q_per,
    ind_D_pr,
    ind_K1M,
    ind_Nisk,
    ind_BCO,
    ind_Rab_NGC,
    ind_Par_jv_z,
    ind_KJV,
    ind_M33,
    ind_SIS_BAO_V,
    ind_KJV_N,
    ind_BUF_BAO_V,
    ind_upkSD,
    ind_upkPar_com,
    ind_upkPar_target,
    ind_fkp4Par_com,
    ind_upkPar_po,
    ind_upkPar_to,
    ind_upkR1,
    ind_upkH,
    ind_upkU10,
    ind_upkCAT_tr,
    ind_upkCAT_B,
    ind_upkCAT_B_pix,
    ind_upkCAT_Bprit,
    ind_toRab,
    ind_toX,
/* Фиктивные элементы, реально используются upkR1, upkH, upkU10 */
//    ind_R1_l,
//    ind_H_l,
//    ind_U10_l,
#ifndef _WITHOUT_FVI
    ind_Nvi1,
    ind_Nvi1g,
    ind_NviJv,
    ind_M_VIX,
    ind_BUF_BSnv,
    ind_BUF_BSnvBRTK,
    ind_Rab_FVI,
#endif
#if !defined _WITHOUT_FK  || defined _PAR_KA_BD
    ind_Par_fk,
#endif
#ifndef _WITHOUT_FK
    ind_X_f,
    ind_Y_f,
    ind_upkPar_fk,
    ind_upkX_f,
    ind_upkY_f,
#endif
#ifdef _PKOOI_O2
    ind_Par_op_XKO_26,
#endif
    N_ILS_TO   /* число элементов ИЛС TO */
};

/* Первичная обработка */

enum FPM_PO_NUM
{
    FPM_PO,     /* номер FPM PO */
    N_FPM_PO    /* число ФПМ PО */
};

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_PO
{
    ind_BM_data,
    ind_poPar_po,
    ind_poPar_com,
    ind_poPar_target,
#ifndef _MultiCore
    ind_X,
    ind_Fon,
    ind_Y,
    ind_X1,
    ind_Xp,
    ind_can,
    ind_PD,
    ind_Mtot,
    ind_Z,
    ind_Tnp,
    ind_b_f,
#ifdef _PKOOI_O2
    ind_Tlp,
#endif
    ind_poRab,
#endif /* _MultiCore */
    N_ILS_PO   /* число элементов ИЛС PO */
};

#ifdef _FK_BAO
/* Функциональный контроль БАО */

enum FPM_FKB_NUM
{
    FPM_FKB,     /* номер FPM FKB */
    N_FPM_FKB    /* число ФПМ PFKB */
};

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_FKB
{
    ind_UVP_StruPtr,
    ind_MemPtr,
    ind_VP_CharPtr,
    ind_KadrShortPtr,
    ind_SbFrPtr,
    ind_MaskStruPtr,
    ind_UsrTemKadrPtr,
    ind_NastrPar,
    N_ILS_FKB   /* число элементов ИЛС FKB */
};

#endif

#ifdef _FORM_IK15
/* СПО-СОИ КИК-15 - компиляция кадра ИК-15 */

enum FPM_CIK_NUM
{
    FPM_CIK,     /* номер FPM CIK */
    FPM_CIK8,     /* номер FPM CIK8 */
    N_FPM_CIK    /* число ФПМ CIK */
};

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_CIK
{
    ind_cikSD1,
    ind_cikPar_com,
    ind_upk_cikPar_com,
    ind_cikX,
    ind_upk_cikX,
    ind_cik_b2sli,
    ind_cikPar_IK15,
    ind_cikPar_IK8,
    ind_cikM_VIX,
    ind_Buf_M_VIX,
    ind_Mzbk,
    ind_cik_kadr_IK15,
    ind_cik_kadr_IK8,
    ind_cikSIS_BAO_V,
    ind_cik_buf_upr_UPK,
	ind_cik_cbk_i10,
    ind_cik_cbk_i18,
    ind_cikRab,
    N_ILS_CIK   /* число элементов ИЛС КИК */
};
#endif

#ifdef _PKOOI_O1
/* ПКООИ-О1 - распаковка кадра ИК-15 */

enum FPM_O1_NUM
{
    FPM_O1,     /* номер FPM O1 */
    N_FPM_O1    /* число ФПМ O1 */
};

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_O1
{
    ind_SD1,
    ind_o1bufMRZ,
    ind_o1Par_com,
    ind_upk_o1Par_com,
    ind_o1Par_po,
    ind_upk_o1Par_po,
    ind_Par_IK15,
    ind_Par_IK8,
    ind_kadr_IK15,
    ind_M_SLI_orPi8,
    ind_o1X,
    ind_upk_o1X,
    ind_Bvix_1,
    ind_Bvix_2,
    ind_Bvix_3,
    ind_buf_o1_obz,
    ind_buf_o1_kbo,
    ind_buf_o1_ono,
    ind_buf_o1_dno,
#ifdef _PAR_KA_BD
	ind_BUF_Par_KA_o1,
#endif
    ind_o1Rab,
    N_ILS_O1   /* число элементов ИЛС O1 */
};
#endif

#ifdef _PKOOI_O2


enum FPM_DNO_NUM
{
    FPM_O25,    /* номер FPM DNO */
    N_FPM_DNO   /* число ФПМ DNO */
};
/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_DNO
{
	ind_o25BM_data,
    ind_o25MRZ,
    ind_o25SD_ob,
    ind_o25SD1,
    ind_o25BUF_SLI,
    ind_o25Par_com_upk,
    ind_o25Par_com_spk,
    ind_o25Par_po,
    ind_o25Par_to,
    ind_o25Par_gospr,
    ind_o25Par_sli,
#ifndef _WITHOUT_FK
    ind_o25Par_fk,
#endif
    ind_o25buf_o1_dno,
	ind_o25buf_dno_obz,
	ind_o25Rab,
    N_ILS_DNO   /* число элементов ИЛС AB */
};


/* канал ПКООИ-О2 контроля ботровой обработки (аналогичный бортовому) */

enum FPM_KBO_NUM
{
    FPM_CPO,    /* номер FPM контроля первичной обработки */
    FPM_CTR,    /* номер FPM контроля траекторной обработки */
    /*FPM_COP,*/    /* номер FPM контроля определения параметров */
    N_FPM_KBO   /* число ФПМ AB */
};

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_KBO
{
    ind_kboSD,
    ind_Par_contr_PO,
    ind_Par_contr_TR,
    ind_Par_contr_OP,
    ind_buf_o1_kbo_in,
    ind_BufR1s,
    ind_BufR1u,
    ind_kboR1s,
    ind_kboR1u,
    ind_kboM32,
    ind_kboM33,
    N_ILS_KBO   /* число элементов ИЛС AB */
};

/* ПКООИ-О2 - объединение результатов каналов обработки одного ИУН */

enum FPM_O2_NUM
{
    //FPM_o2SLI,  /* номер FPM SLI */
    //FPM_o2onoID,/* номер FPM ID ONO */
    //FPM_o2onoOP,/* номер FPM OP ONO */
    //FPM_ROR,    /* номер FPM ROR */
    FPM_O2,     /* номер FPM O2 */
    N_FPM_O2    /* число ФПМ O2 */
};

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_O2
{
    ind_o2bufMRZ,
	ind_o2SD,
	ind_ROR_data,
	ind_o2BUF_SLI,
	ind_o2Par_sli,
	ind_o2Par_com_shpk,
	ind_o2Par_com_upk,
    ind_o2Par_target,
	ind_o2Par_op_XKO_26,
	ind_o2Par_op,
	ind_o2Par_gospr,
	ind_o2Par_gospr_2_7,
	ind_o2Par_dost,
    ind_Par_comb_IN,
	ind_o2Par_ngc,
	ind_o2spkCAT_Bprit,
    ind_o2upkCAT_Bprit,
	ind_o2CAT_B,
	ind_o2_spkU10,
    ind_o2K1M,
    ind_o2Nisk,
	ind_o2BCO,
	/*ind_o2Par_JV,
	ind_o2KJV,
	ind_o2SIS_BAO_V,*/
	ind_b2_o1_obz,
	ind_b2_kbo_obz,
    ind_b2_ono_obz,
	ind_b2_dno_obz,
	ind_Bvx_o1,
	ind_Bvx_kbo,
	ind_Bvx_ono,
	ind_Bvx_dno,
    ind_Buf_obz_onn,
    ind_buf_otobr27,
    ind_Buf_to_ot,
	ind_BZ_os,
	ind_BZ_b,
	ind_BZ_jv_os,
	ind_BZ_jv_b,
	ind_buf_CAT_B_dno,
#ifdef _PAR_KA_BD
	ind_BUF_Par_KA_o2,
#endif
	ind_o2Rab,
	N_ILS_O2   /* число элементов ИЛС O2 */
};
#endif

#ifdef _PKOOI_O3
/* ПКООИ-О3 - объединение результатов обработки нескольких ИУН */

enum FPM_O3_NUM
{
    FPM_O3,     /* номер FPM O3 */
    N_FPM_O3    /* число ФПМ O3 */
};

/* ИНДЕКСЫ параметров в ИЛС */
enum INDILS_O3
{
    ind_SD3,
    ind_Bnak,
    ind_Buf_napr,
    ind_Buf_syst,
    ind_o3Nvi1,
    ind_o3Nvi1g,
    ind_o3Nvi2,
    ind_o3NviJv,
    ind_BUF_OBZ_ONN,
    ind_bufMRZ,
    ind_M32u,
    ind_M33u,
    ind_All_zna4_sob,
	ind_o3Par_dost,
	ind_o3Par_op,
	ind_o3Par_gospr_2_7,
	ind_par_ob_IUN,
    ind_Buf_nvidKTM32,
    ind_Buf_nvidKTM33,
    ind_buf_otobr3,
    ind_MCPP_O3,
	ind_o3Rab,
    N_ILS_O3   /* число элементов ИЛС O3 */
};
#endif

/* =========== макросы доступа к элементам ИЛС  ============ */

#define getpi_eils(uk, ind) MALLOC_ALIGN_ADDR(uk[ind].mem_iel)

#define getp_eils(T, name, uk) (T *) MALLOC_ALIGN_ADDR(uk[ind_##name].mem_iel)

#define get_eils(T, name, uk) \
    T *name = getp_eils(T, name, uk)

#define get_eils_kol(T, name, uk, kol, ILS) \
    uint32_t kol = ILS[ind_##name].kolel

/* Макросы записи размера элемента ИЛС */

#define set_eils(nm, XX, ILS) \
    ILS[ind_##XX].kolel = nm

#define VXOD   0x01   /* признак - параметр входной  */
#define VIXOD  0x02   /* признак - параметр выходной */

/*   =============== СТРУКТУРЫ управленческие ============= */
/*  Информационно-логическая схема модулей  */

/*  массив структур размером  N_FPM
typedef struct {
    uint8_t             *namefpo;         // ключ (имя) ФПО
    uint8_t             indparam[N_ILS];  // массив индексов элементов ИЛС
} fpo_ils_t;
*/

typedef struct _use_iel {
    /* характеристику срока актуальности (времени жизни) информации: */

    /* межкадровая - МК - актуальна на все время обработки, */
    int                 betweenkadr_act: 1;

    /* предкадровая - ПК - обновляется на момент начала кадра, */
    int                 beforekadr_act: 1;

    /* внутрикадровая - ВК - формируется заново по ходу обработки кадра */
    int                 insidekadr_act: 1;

    /* В МК данных выделяются предрежимная (МКПР - не модифицируемая при
     * обработке) и модифицируемая вне ФПО (в ОВ - МКОВ), например, по приказу
     * оператора;
     *
     * межкадровая предрежимная - МКПР - не модифицируемая во время обработки
     */
    int                 betweenkadrconst_act: 1;

    /* рабочая память - РП - используется для временного хранения данных
     * (не актуальных по завершению соответствующего модуля ФПО)
     */
    int                 workingram_act: 1;
} termact_iel_t;

#define BETWEENKADR         1
#define NOTBETWEENKADR      0
#define BETWEENKADRCONST    1
#define NOTBETWEENKADRCONST 0
#define BEFOREKADR          1
#define NOTBEFOREKADR       0
#define INTOKADR            1
#define NOTINTOKADR         0
#define WORKING             1
#define NOTWORKING          0

/* характеристика способа инициализации */

enum en_typeinit_iel
{
    en_no_init,
    en_uint8_init,
    en_uint16_init,
    en_uint32_init,
    en_float_init,
    en_double_init,
    en_array_init,
    en_file_init
};

typedef struct _howinit_iel {
    uint8_t             type_init;
    union {
        uint8_t             uint8_init[9];
        uint16_t            uint16_init;
        uint32_t            uint32_init;
        float               float_init;
        double              double_init;
    }                   uthat_init;
} howinit_iel_t;

/* Спецификации ИЭ
 * массив структур размером  N_ILS
 */
typedef struct _spec_iel {
    int8_t              name_iel[16];   /* ключ (имя) ИЭ; */
    uint32_t            valueram_iel;   /* объём ОП под ИЭ; (в байтах) */
    uint32_t            maxkolel;       /* максимальное число заполненных элементов */
    uint32_t            kolel;          /* число заполненных элементов */
    /* характеристика способа инициализации:
       - не требуется (например, ПК, ВК),
       - константой (в частности, нулем),
       - массивом констант,
       - из файла;
    */
    howinit_iel_t       typeofinit_iel;
    int8_t             numctrlpoint_iel;   /* номер контрольной точки */
    int8_t             numfpmmod;          /* номер FPM модификации */
    /* характеристика срока актуальности информации */
    termact_iel_t       termact_iel;
} spec_iel_t;

typedef struct _extspec_iel {
    uint16_t            numf;       /* number of the file */
    uint32_t            curposf;    /* current position for the reading */
    uint32_t            curnk;      /* current nk for the reading */
#ifdef SGNT

    uint8_t             *sgnt;      /* signature for unix fread ИЭ; */
#endif
} extspec_iel_t;

/* массив структур размером  N_ILS */
typedef struct {
    uint8_t             *mem_iel;   /* указатель на элемент ИЛС (ИЭ) */
#ifdef   CONTROL_RW
    uint8_t             *mem2_iel;    /* указатель на копия ИЭ */
    uint8_t             modif_iel[N_FPM_BR];    /* признак */
#endif
} piel_t;

/* характеристика использования (доступа к) ИЭ в конкретных модулях ФПО: */
typedef struct _access2iel {
    /*       - только читается, */
	uint8_t             readonly_acc: 1;

    /*       - формируется с нуля (не определена перед запуском модуля), */
	uint8_t             fromscratch_acc: 1;

    /*       - модифицируется; */
	uint8_t             update_acc: 1;
} access2iel_t;

#define READONLY        1
#define READWRITE       0
#define FROMSCRATCH     1
#define NOTFROMSCR      0
#define UPDATE          1
#define NOTUPDATE       0

/* Спецификации модулей ФПМ  */

typedef int32_t fpm_exec_t (
    piel_t *,           /* массив указателей */
    spec_iel_t *);      /* ИНФ.-ЛОГ. схема */

typedef struct _spec_fpm {
    int8_t              *name_fpm;  /* ключ (имя) ФПМ */
    fpm_exec_t          *label_fpm; /* метка модуля; */
    /* перечисление ИЭ - параметров модуля; */
    uint16_t            *setofiel_fpm;
    /* тип доступа к ИЭ*/
    access2iel_t        *access2iel_fpm;
    /* число ИЭ-параметров модуля  */
    uint8_t            numberofiel_fpm;
    /* признак возможности  пропуска  модуля
     * при  пропуске  обработки сбойного кадра
     */
    uint8_t             prskip_fpm;
    /* признак возможности повторного запуска модуля
     * при возникновении программной ошибки;
     */
    uint8_t             prrepeate_fpm;
    /* признак точки взаимодействия с абонентами и вид действий
     * по его реализации после отработки модуля;
     */
    /* признак запуска ФПМ в текущем состоянии обработки */
    uint8_t             prrun_fpm;
    uint8_t             prpointca_fpm;
    uint8_t             typepointca_fpm;
    /* номер контролируемого участка и признак фиксации контрольной точки */
    uint8_t             prcontrolpoint_fpm;
    uint8_t             numbercontrolpoint_fpm;

    /* ограничения на время работы; (в секундах) */
    int32_t              tlimit_fpm;

    /* текущая статистика ФПМ */

    /* время работы на кадре с его максимумом; (в микросекундах) */
    int32_t             tmax_fpm;
    /* номер кадра максимума времени работы */
    uint32_t            nk_tmax_fpm;

} spec_fpm_t;

/* Шапка записи данных в файл */
typedef struct _shapkaf {
    /* - номер кадра */
    uint32_t            nk;
    /* - Время начала кадра */
    double              tn;
    /* - размер записи (байт ) */
    uint32_t            razmb;
} shapkaf_t;

enum input_mode_t
{
    from_src,           /* input from HW */
    from_film,          /* input from film UVP */
    from_ils_film,      /* input from film ILS */
    from_FCO_film,      /* input from FCO film */
#ifndef _MultiCore
    from_IK15_film,     /* input from IK15 film */
    from_IK8_film,      /* input from IK8 film */
    from_R1_H_film,     /* input from R1&H film */
#endif
};

int32_t writeils(
    int8_t              *path,      /* путь к архивному каталогу */
    spec_iel_t          *ils,       /* ИЛС */
    uint16_t            N_ILS);     /* число элементов */

int32_t compareils(
    int8_t              *path,      /* путь к архивному каталогу */
    spec_iel_t          *ils,       /* ИЛС */
    uint16_t            N_ILS);     /* число элементов */

int32_t readfilmpasp(
    int8_t              *path,      /* путь к архивному каталогу */
    int8_t              *namepasp,  /* имя файла паспорта */
    uint32_t            *nkmin,     /* номер кадра минимальный */
    uint32_t            *nkmax,     /* номер кадра максимальный */
    uint8_t             *numf,      /* номер файла */
    uint16_t            *maxkf);    /* макс.число кадров в фильме */

int32_t readfilmils(
    piel_t              *ukils,
    spec_iel_t          *ils,
    extspec_iel_t       *extils,
    int8_t              *path,
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra,   /* время начала кадра */
    uint16_t            numpar,     /* индекс */
    uint16_t            numfpm);    /* номер ФПМ */

int32_t readfilmparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,     /* номер ФПМ */
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra);  /* время начала кадра */

int32_t writefilmils(
    piel_t              *ukils,
    spec_iel_t          *ils,
    int8_t              *path,
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              tnkadra,    /* время начала кадра */
    uint32_t            *nkmin,     /* минимальный номер кадра в фильме */
    uint16_t            numfpm);    /* номер ФПМ */

int32_t checkfilmparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,     /* номер ФПМ */
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra);  /* время начала кадра */

typedef int32_t formils_proc_t(spec_iel_t *ils);
typedef int32_t formifpm_proc_t(spec_fpm_t *ifpm);

#endif /* _ILS_DEF_H_ */
