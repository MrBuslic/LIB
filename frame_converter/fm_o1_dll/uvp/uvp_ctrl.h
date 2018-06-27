/*
 * UVP_CTRL.h
 */

#ifndef UVP_CTRL_H
#define UVP_CTRL_H


#ifdef _SPO_KOY
#ifndef WIN32
#include "../lib/kspo_Def.h"
#endif
#endif

/*
 * Конфигурация БКОИ
 */
#define MAX_BSO           3        /* максимальный номер БСО (0-3) */
#define MAX_VM_BSO        3        /* максимальный номер ВМ в БСО (0-3) */

struct _uvp_so_ctrl;
struct _uvp_to_ctrl;
#ifdef _PKOOI_CIK
struct _uvp_cik_ctrl;
#endif
#ifdef _PKOOI_O1
struct _uvp_o1_ctrl;
#endif
#ifdef _PKOOI_O2
struct _uvp_o2_ctrl;
#endif
#ifdef _PKOOI_O3
struct _uvp_o3_ctrl;
#endif

#ifdef _MT_ENABLED
typedef struct _uvp_mt_ctrl {
    int                 Num_BM;
    int                 nendkadr;
    mutex_t             main_mutex;
    mutex_t             nendkadr_mutex;
} UVP_MT_CTRL_t;
#endif    /* _MT_ENABLED */

#ifdef _MultiCore
/* Определения кодов состояний обработки ПМЗ на отдельных ВМ */
#define NONE_PMZ_I11  0 /* нет обработки ПМЗ */
#define GOT_PMZ_I11   1 /* есть непрошитый ПМЗ */
#define FAIL_COM_I11  2 /* отрицательный результат прошивки */
#define LUCK_MOD_COM_I11  3 /* положительный результат прошивки ПМЗ */
#define LUCK_USE_COM_I11  4 /* положительный результат прошивки ТопСег */
#define LUCK_DIS_COM_I11  5 /* положительный результат отказа от прошивки */
#define LUCK_COM_I11(st) (st == LUCK_MOD_COM_I11 ||\
	st == LUCK_USE_COM_I11 || st == LUCK_DIS_COM_I11)

/* Структура для управления процессом коррекции СПО-БО на отдельных ВМ */
typedef struct _uvp_i11_ctrl {
	int state; /* состояниe обработки ПМЗ */
	/* Программный массив замены */
	unsigned char PMZ[CBK_i11_SZ];
} UVP_I11_CTRL_t;
#endif    /* _MultiCore */

/*
 * Структура для управления состоянием данного узла в составе УОИ
 */
typedef struct _uvp_ctrl {
    unsigned int        bso;    /* номер БСО УОИ, 0-3 */
    unsigned int        vm;     /* номер ВМ МС-24, 0-3 */
    int                 nvm_po; /* число ВМ МС-24, выделенных для первичной обр. */
    unsigned int        role;   /* роль: УТО, УСО */
    char                *Film_dir;
    char                *Film_dir_u;
    char                *Dcim_dir;
    char                *Dcim_dir_u;
    FCOupr_t            *FCOupr;
    int                 nk1;
    int                 numk4inp;
	int                 create_film_dirs;
	unsigned int        print_scale;
    struct _uvp_so_ctrl *uvp_so_ctrl;
    struct _uvp_to_ctrl *uvp_to_ctrl;

#ifdef _MultiCore
    UVP_I11_CTRL_t      *i11_ctrl;
#else
#ifdef _PKOOI_O2
    int                 Nkou;
#ifdef KBO_2D_SO
    int                 pSO_UPK;
#endif
#endif
    /* Расширение для автономной работы в рамках одного приложения */
    struct _uvp_so_ctrl *uvp_so_ctrl_s[MAX_VM_BSO];
    struct _uvp_so_ctrl *uvp_so_ctrl_u[MAX_VM_BSO];
#ifdef _PKOOI_O1
    struct _uvp_o1_ctrl *uvp_o1_ctrl;
#endif
#ifdef _PKOOI_O2
    struct _uvp_o2_ctrl *uvp_o2_ctrl;
#endif
#ifdef _PKOOI_O3
    struct _uvp_o3_ctrl *uvp_o3_ctrl;
#endif
#ifdef _PKOOI_CIK
    struct _uvp_cik_ctrl *uvp_cik_ctrl;
#endif
    struct _finddata_t  s1_fileinfo[3];
#ifdef RAND_MOD_FON 
    int                 pSeed;                
    unsigned int        Seed;                
    double              rand_fon_sko;
    char                *addSeed;
    unsigned int        shift_addSeed;                
    unsigned int        len_addSeed;                
    unsigned int        mod_addSeed;                
#endif
#endif
    FILE                *flog;
    FILE                *ioflog;

    int                 both_cam;
    int                 tinf;
    int                 tinf_u;
    enum input_mode_t   input_mode;
    char                *s2;
    char                *s2_u;
#ifdef _MT_ENABLED
    UVP_MT_CTRL_t       mt_cntl_s;
    UVP_MT_CTRL_t       mt_cntl_u;
#endif    /* _MT_ENABLED */

#ifdef _SPO_KOY
#ifndef WIN32
    sp_f64_t            bd_t_msrr;
#endif
#endif
} UVP_CTRL_t;

/*
 * Структура для управления вычислительным процессом УСО
 */
typedef struct _uvp_so_ctrl {
    int                 tinf;
    int                 i_vm;
    UVP_CTRL_t          *uvp_ctrl;
    int                 kadrs_from_files; /* Задает автономную работу УСО без УИС */

#ifndef _MultiCore
    /* Управление покадровым приемом от УИС (R1) */
    char                *BufKadr;
    int                 szBufKadr;
    int                 n_BufKadr;
#ifndef _SPO_KOY
    int                 broadcast_kadr;
    BUF_CTRL_t          *buf_ctrl;
#endif
#endif

    /* Управление покадровой выдачей результатов в УТО */
    buf_so_to_t         *buf_so_to;
#if !defined _MultiCore && !defined _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_so_to;
#endif

    /* Управление покадровым приемом параметров селекции от УТО */
    buf_to_so_t         *buf_to_so;
    int                 n_buf_to_so;
#if !defined _MultiCore && !defined _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_to_so;
#endif

#if defined _PKOOI_O1 || defined _PKOOI_O2
    int                 noKadr; /* Признак сбоя получения данных кадра */
#endif
#ifdef _PKOOI_O2
    int                 p_MRZ;
#endif

    /* Область связи с ФПО */
    uvp_glob_t          *globals;
#ifdef _FK_BAO
    uvp_glob_t          *globals_fkb;
#endif

#ifdef _MT_ENABLED
    thread_t            tid;
    mutex_t             kadr_mutex;

    UVP_MT_CTRL_t       *mt_cntl;

#ifdef POSIX_THREADS
    pthread_attr_t        attr;
#endif

#endif    /* _MT_ENABLED */

} UVP_SO_CTRL_t;

#if !defined _MultiCore && defined _FM_PKOOI
/* Тип интерфейсной процедуры мониторинга обработки */
typedef int ext_proc_t(buf_to_ot_t *buf_to_ot);
#endif
/*
 * Структура для управления вычислительным процессом УТО
 */
typedef struct _uvp_to_ctrl {
    UVP_CTRL_t          *uvp_ctrl;

    /* Режим экземпляра УТО */
    int                 mode;

    /* Управление покадровым приемом результатов от УСО в режиме FM */
    buf_so_to_t         *buf_so_to_s[MAX_VM_BSO + 1];
#if !defined _MultiCore && !defined _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_so_to_s[MAX_VM_BSO + 1];
#endif
    buf_so_to_t         *buf_so_to_u[MAX_VM_BSO + 1];
#if !defined _MultiCore && !defined _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_so_to_u[MAX_VM_BSO + 1];
    /* Управление покадровым приемом данных от ЦБК (СЛИ) в режиме FM */
    char                *buf_sli;
    BUF_CTRL_t          *buf_ctrl_sli;
#endif

    /* Управление покадровой выдачей параметров селекции в УСО в режиме FM */
    buf_to_so_t         *buf_to_so_s[MAX_VM_BSO + 1];
#if !defined _MultiCore && !defined _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_to_so_s[MAX_VM_BSO + 1];
#endif
    buf_to_so_t         *buf_to_so_u[MAX_VM_BSO + 1];
#if !defined _MultiCore && !defined _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_to_so_u[MAX_VM_BSO + 1];
#endif

#ifdef _PKOOI_O2
    /* Управление покадровым приемом данных от УО1 */
    int                 p_buf_o1_o2;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o1_o2;
#endif
    char                *buf_o1_o2;
    size_t              sizeOf_o1_o2;

    /* Управление покадровой выдачей результатов в УО2 ОБЗ */
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o2_obz;
#endif
    char                *buf_o2_obz;
    size_t              sizeOf_o2_obz;

    int                 p_MRZ;
#endif

#ifndef _MultiCore
    /* Управление покадровой выдачей данных для отображения */
    buf_to_ot_t         *buf_to_ot;
#ifdef KBO_PIX_OT
    NSI_t               *NSI;
#endif
#ifdef _FM_PKOOI
    ext_proc_t          *ext_proc;
#endif
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_to_ot;
#endif
#endif

#ifdef _PKOOI_CIK
    /* Управление покадровой выдачей данных для формирования ИК-15 */
    buf_o1_cim_t        *buf_abo_cik;
    BUF_CTRL_t          *buf_ctrl_fmbo_cik;
#endif

    /* Область связи с ФПО */
    uvp_glob_t          *globals;

#ifdef _PKOOI_O2
    uvp_glob_t          *globals_kbo;
#endif

#ifndef _MultiCore
    char                *R1_Hdir;
    char                *R1_Hdir_u;
#endif
} UVP_TO_CTRL_t;

#ifdef _PKOOI_CIK
/*
 * Структура для управления вычислительным процессом КИК
 */
typedef struct _uvp_cik_ctrl {
    UVP_CTRL_t          *uvp_ctrl;
    int                 kadrs_from_files; /* Задает автономную работу КИК без УТО */

    /* Управление покадровым приемом от УТО */
    buf_o1_cim_t        *buf_abo_cik;
    BUF_CTRL_t          *buf_ctrl_fmbo_cik;

    /* Управление покадровой выдачей результатов на ПКООИ-О1 */
    char                *buf_cik_o1;
    BUF_CTRL_t          *buf_ctrl_cik_o1;

    /* Область связи с ФПО */
    uvp_glob_t          *globals;

} UVP_CIK_CTRL_t;
#endif

#ifdef _PKOOI_O1
/*
 * Структура для управления вычислительным процессом УО1
 */
typedef struct _uvp_o1_ctrl {
    UVP_CTRL_t          *uvp_ctrl;
    int                 kadrs_from_files; /* Задает автономную работу УО1 без УИС */

    bufMRZ_t            *bufMRZ;
#ifdef _SPO_KOY
    buf_par_ka_t		*buf_FPOpar;
#endif
    /* Управление покадровым приемом от УИС (IK15) */
    int                 p_buf_ik;
    char                *buf_ik;
    int                 buf_ik_sz;
#ifndef _SPO_KOY
    int                 broadcast_kadr;
    BUF_CTRL_t          *buf_ctrl;
#endif

    /* Управление покадровой выдачей результатов в ONO УО2 */
    buf_o1_ono_t        *buf_o1_ono;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_1ono;
#endif

    /* Управление покадровой выдачей результатов в DNO УО2 */
    buf_o1_dno_t        *buf_o1_dno;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_1dno;
#endif

    /* Управление покадровой выдачей результатов в KBO УО2 */
    buf_o1_kbo_t        *buf_o1_kbo;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_1kbo;
#endif

#ifdef _PKOOI_CIM
    /* Управление покадровой выдачей результатов в ПК ЦИМИТ */
    buf_o1_cim_t        *buf_o1_cim;
    BUF_CTRL_t          *buf_ctrl_1cim;
#endif

    /* Управление покадровой выдачей результатов в OBZ УО2 */
    buf_o1_obz_t        *buf_o1_obz;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_1obz;
#endif

    int                 p_MRZ;
#ifdef _SPO_KOY
    int                 p_IK15;
    int                 p_KBO;
#endif

    /* Область связи с ФПО */
    uvp_glob_t          *globals;

} UVP_O1_CTRL_t;
#endif

#ifdef _PKOOI_O2

#define BUF_O2_KT_MAX_SZ 100000

/*
 * Структура для управления вычислительным процессом УО2
 */
typedef struct _uvp_o2_ctrl {
    UVP_CTRL_t          *uvp_ctrl;
    int                 kadrs_from_files; /* Задает автономную работу УО2 без O1&KBO&ONO&DNO */

    bufMRZ_t            *bufMRZ;
#ifdef _SPO_KOY
    buf_par_ka_t		*buf_FPOpar;
#endif

    /* Управление покадровым приемом от канала ПКООИ-О1 */
    b2_o1_obz_t         *b2_o1_obz;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o1_obz;
#endif

    /* Управление покадровым приемом от канала ПКООИ-О2, ан.бортовому (KBO) */
    b2_kbo_obz_t        *b2_kbo_obz;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o2_kbo;
#endif

    /* Управление покадровым приемом от основного канала ПКООИ-О2 (ONO) */
    b2_ono_obz_t        *b2_ono_obz;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o2_ono;
#endif

    /* Управление покадровым приемом от детального канала ПКООИ-О2 (DNO) */
    b2_dno_obz_t        *b2_dno_obz;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o2_dno;
#endif

    /* Управление покадровой выдачей результатов в УО3 */
    buf_obz_onn_t         *buf_obz_onn;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o2_o3;
#endif

#ifndef _MultiCore
    /* Управление покадровой выдачей данных для отображения */
    buf_to_ot_t         *buf_o2_ot;
#ifdef _FM_PKOOI
    ext_proc_t          *ext_proc;
#endif
#endif

    char                *buf_o2_kt;
    int                 buf_o2_kt_sz;

    int                 p_MRZ;
	int                 allMrzTaken;
    int                 typeRes;

    /* Область связи с ФПО */
    uvp_glob_t          *globals;

} UVP_O2_CTRL_t;
#endif

#ifdef _PKOOI_O3

#define BUF_O3_KT_MAX_SZ 100000

/*
 * Структура для управления вычислительным процессом УО3
 */
typedef struct _uvp_o3_ctrl {
    UVP_CTRL_t          *uvp_ctrl;
    int                 kadrs_from_files; /* Задает автономную работу УО3 без УО2 */

    bufMRZ_t            *bufMRZ;
    /* Управление приемом от нескольких ПКООИ-О2 каждые 5 секунд */
    BUF_OBZ_ONN_t       *BUF_OBZ_ONN; // [Napr_max]
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o2_o3;
#endif

    /* Управление выдачей результатов в ПКС-КП */
    Bnak_t              *Bnak;
#ifndef _SPO_KOY
    BUF_CTRL_t          *buf_ctrl_o3_kskp;
#endif

    char                *buf_o3_kt;
    int                 buf_o3_kt_sz;

    msrr_o3_t           *MCPP_O3;
    int                 Nnapr_obr; /* ~ Buf_syst.N */
    int                 typeRes;
    double              Tk;
    double              spT;
    unsigned            Nkou, Nkou_u; /* Номера имитируемых направлений */
    unsigned            nk, nk_u; /* Текущие номера кадров имитируемых направлений */
    int                 pr_kvPKS_KP;

    /* Область связи с ФПО */
    uvp_glob_t          *globals;

} UVP_O3_CTRL_t;

int UVP_o3_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip_o2);
void UVP_o3_proc_kadr(UVP_O3_CTRL_t *uvp_o3_ctrl);
#endif

/*
 * Роль узла
 */
#define UVP_TO            1        /* УТО */
#define UVP_SO            2        /* УСО */
#ifdef _PKOOI_O1
#define UVP_O1            3        /* УО1 */
#endif
#ifdef _PKOOI_O2
#define UVP_O2            4        /* УО2 */
#endif
#ifdef _PKOOI_O3
#define UVP_O3            5        /* УО3 */
#endif
#ifdef _PKOOI_CIK
#define UVP_CIK           6        /* КИК */
#endif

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

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _PKOOI_O1
int UVP_o1_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip,
    int                 broadcast_kadr);
void UVP_o1_proc_kadr(UVP_O1_CTRL_t *uvp_o1_ctrl);
#endif

int uvp_init_to(uvp_glob_t *globals);
int uvp_init_so(uvp_glob_t *globals);
#ifdef _FK_BAO
int uvp_init_fkb(uvp_glob_t *globals);
#endif
#ifdef _PKOOI_CIK
void UVP_cik_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip_fmbo);
int uvp_init_cik(uvp_glob_t *globals);
void UVP_cik_proc_kadr(UVP_CIK_CTRL_t *uvp_cik_ctrl);
#endif
#ifdef _PKOOI_O1
void Read_ooi_buf(char *films_dir, char *key_syms1, char *key_syms2, int Nk, void *Buf, int SizeBuf, int *stop);
int uvp_init_o1(uvp_glob_t *globals);
#endif
#ifdef _PKOOI_O2
int uvp_init_ono(uvp_glob_t *globals);
int uvp_init_dno(uvp_glob_t *globals);
int uvp_init_kbo(uvp_glob_t *globals);
int uvp_init_o2(uvp_glob_t *globals);
#endif
#ifdef _PKOOI_O3
int uvp_init_o3(uvp_glob_t *globals);
#endif

void UVP_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    unsigned char       bso,
    unsigned char       vm,
    unsigned char       role,
    unsigned char       nvm_po,
    int                 iolog_flag,
    char                *Film_dir,
    char                *Film_dir_u,
    int                 nk1,
	int                 create_film_dirs,
	int                 print_scale);

int UVP_so_ctrl_init(
	UVP_CTRL_t          *uvp_ctrl,
    UVP_SO_CTRL_t       **_uvp_so_ctrl,
    int                 tinf,
    int                 i_vm,
    char                *ip,
    int                 broadcast_kadr,
    char                *ip_to);

void IniActionsSO(int reinit, UVP_SO_CTRL_t *uvp_so_ctrl);

int UVP_to_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    int                 mode,
    char                *ip,
    char                *R1_Hdir,
    char                *R1_Hdir_u
#ifdef _MultiCore
    /* Пул буферов ВМ ТО для приема данных so_to от ВМ ПО*/
    ,buf_so_to_t *memBuf_so_to[],
    buf_so_to_t *memBuf_so_to2[],

    /* Пул буферов ВМ ТО для выдачи данных to_so в ВМ ПО*/
    buf_to_so_t *memBuf_to_so[],
    buf_to_so_t *memBuf_to_so2[]
#endif
    );

void UVP_so_proc_kadr(UVP_SO_CTRL_t *uvp_so_ctrl);

void UVP_to_proc_kadr(UVP_TO_CTRL_t *uvp_to_ctrl);

void UVP_to_exec_so(UVP_TO_CTRL_t *uvp_to_ctrl);

void UVP_get_so_to(UVP_TO_CTRL_t *uvp_to_ctrl);

void UVP_so_ctrl_fini(UVP_SO_CTRL_t **_uvp_so_ctrl);

void UVP_to_ctrl_fini(UVP_TO_CTRL_t **_uvp_to_ctrl);

void kooiSIGinit(void);

#ifdef _PKOOI_O2
int UVP_o2_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip_o1,
    char                *ip_kbo,
    char                *ip_ono,
    char                *ip_dno);

void UVP_o2_proc_kadr(UVP_O2_CTRL_t *uvp_o2_ctrl);

void UVP_o2_ctrl_fini(UVP_O2_CTRL_t **_uvp_o2_ctrl);
#endif

#ifdef _PKOOI_O1

void UVP_o1_ctrl_fini(UVP_O1_CTRL_t **_uvp_o1_ctrl);

void UVP_cik_ctrl_fini(UVP_CIK_CTRL_t **_uvp_cik_ctrl);

void UVP_Dcim_init(UVP_CTRL_t *uvp_ctrl, char *Dcim_dir, char *Dcim_dir_u);

void BeforeKadrActionsO1(UVP_O1_CTRL_t *uvp_o1_ctrl);

int KadrDataProcessing(uvp_glob_t *globals);

void AfterKadrActionsO1(UVP_O1_CTRL_t *uvp_o1_ctrl);

#endif

#ifdef __cplusplus
}
#endif


#if 0 //def _SPO_KOY

/* Types of messages between PK KOY */

#define KOOI_O1_O2_MsgType 96001
#define KOOI_O1_KBO_MsgType 96002
#define KOOI_O1_ONO_MsgType 96003
#define KOOI_O1_DNO_MsgType 96004

#define KOOI_KBO_OBZ_MsgType 97001

#define KOOI_ONO_OBZ_MsgType 99001

#define KOOI_DNO_OBZ_MsgType 101001

#define KOOI_O2_O3_MsgType     103001
#define KOOI_O2_O1_MRZ_MsgType 103002

#define KOOI_O3_PKS_KP_MsgType 106001
#define KOOI_O3_O2_MRZ_MsgType 106003
#define KOOI_O3_PKU_KP_msrrMsg 106009
#define KOOI_O3_PKU_KP_kv_mrz  106010

#define uvp_iniPtrIO3(out3, out_fio3, sp_fCtrl)\
	out_fio3 = (sp_fIO3_t *)out3;\
	sp_fCtrl->n_out3 = 0;

#define uvp_mkPtrIO3(out_fio3, sp_fCtrl, _p, _sz)\
    out_fio3->p = (sp_b8_t *)_p;\
    out_fio3->sz = _sz;\
    out_fio3->pwr = sp_OFF;\
    sp_fCtrl->n_out3++;\
    out_fio3++;\

#define	 uvp_retSTR(ret) ((ret == sp_OK)? "OK": "Error")

// to kspo_bd_msrr.h
// #---------------------------------------kooi_kbo-----------------------------------------------
#define		sp_bd_id_kooi_kbo_msrr_msrr		2098901 	//Len=220   sp_msrr_t       //
#define		sp_bd_id_kooi_kbo_msrr_data		2098902 	//Len=4   kooi_kbo_msrr_t   //
#define		sp_bd_id_kooi_kbo_msrr__		2098900 	//NS=2 Len=224
// #---------------------------------------kooi_ono-----------------------------------------------
#define		sp_bd_id_kooi_ono_msrr_msrr		2099901 	//Len=220   sp_msrr_t       //
#define		sp_bd_id_kooi_ono_msrr_data		2099902 	//Len=4   kooi_ono_msrr_t   //
#define		sp_bd_id_kooi_ono_msrr__		2099900 	//NS=2 Len=224
// #---------------------------------------kooi_dno-----------------------------------------------
#define		sp_bd_id_kooi_dno_msrr_msrr		2101901 	//Len=220   sp_msrr_t       //
#define		sp_bd_id_kooi_dno_msrr_data		2101902 	//Len=4   kooi_dno_msrr_t   //
#define		sp_bd_id_kooi_dno_msrr__		2101900 	//NS=2 Len=224

#endif

#endif
