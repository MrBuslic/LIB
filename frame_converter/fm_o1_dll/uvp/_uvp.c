/*
 * Программа реализует общую схему управления вычислительным процессом
 * программных комплексов обработки ЕКС, в т.ч. СПО-БО. Функционирование
 * экземпляра программы на отдельном вычислительном узле (вычислительном
 * модуле МС24-Р для БСО) определяется ролью:
 * - УТО: узел объединения результатов сигнальной фильтрации, траекторная
 *   обработка, взаимодействие с ЦБК и УФК;
 * - УСО: узел сигнальной обработка заданной части кадра, взаимодействие
 *   с БС БАО и УТО;
 * - УО1: узел ПКООИ-О1 распаковки кадра ИК-15, взаимодействие с ПКС по приему
 *   кадров ИК-15 и УО2 по выдаче распакованной информации;
 * - УО2: узел ПКООИ-О2 наземной обработки данных одного УИН, взаимодействие
 *   с УО1 по приему покадровых данных и УО3 по выдаче результатов обработки;
 * - УО3: узел ПКООИ-О3 объединения результатов обработки нескольких УИН,
 *   взаимодействие с УО2 по приему покадровых результатов обработки и ПКС
 *   по выдаче объединенных результатов обработки;
 * Взаимодействие между узлами реализуется в рамках клиент-серверной модели
 * на ресурсах локальной вычислительной сети. Для генерации входных покадровых
 * данных может применяться дополнительный узел, поддерживающий модель информационного
 * взаимодействия с ПКС - УИС.
 */

/*
 * Интерфейс взаимодействия между узлами - на основе операций с сокетами.
 * Режим взаимодействия УИС<=>УСО: УИС - сервер, УСО - клиент.
 * Режим взаимодействия УТО<=>УСО: УТО - сервер, УСО - клиент.
 * Режим взаимодействия УТО<=>ЦБК: ЦБК - сервер, УТО - клиент.
 * Режим взаимодействия УТО<=>УФК: УТО - сервер, УФК - клиент.
 */

/* Внимание, при GCC-компиляции задается опция -fpack-struct */

/* Компиляция для БСО БКОИ */
//#define _MultiCore

/*
 * Задает явное определение глобалов, иначе будут ссылки через extern
 */
#define _GLOB_DEF

#define FPO_OUT_TSTAMP_UVP

/* To ignore max(), min() on MSVC */
#ifdef _MSC_VER
#define NOMINMAX
#endif
#if defined WIN32 && defined _MT_ENABLED
#include <process.h>
#endif

#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#ifndef _MultiCore
#include "../ifunc/multythr.h"
#include "../ifunc/rt_serv.h"
#include "../ifunc/stst.h"

#ifdef _BUF_CTRL
#include "../ifunc/ipbuf.h"
void print_last_stat(void);
#else
#define BUF_CTRL_t unsigned
#define init_buf_ctrl_ipio(ip, nport, sock_type, server_mode, num_clients, to0from1, nbuf, buflen, event_delay, flog) (BUF_CTRL_t *) (~0)
#define fini_buf_ctrl_ipio(b, s)
#endif

#endif

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

//#include "../uvp/kadr_def.h"

#include "../tpo/ils_def.h"

#include "../uvp/uvp_glob.h"
#include "../uvp/uvp_ctrl.h"

/*
 * Перевычисление параметров ФК по эталонному кадру
 */
//#define PAR_FK_RECULC

addrFPO_par_t FPO_par_obj, *FPO_par = &FPO_par_obj;

#ifndef _PKOOI_O2
#if defined _FORM_IK15 || defined _FORM_IK8
MRZ_t MRZ_obj =
#include "../spo_soi/MRZ.h"
;
#endif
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

//par_op_XKO_26_t Par_op_XKO_26_obj =
//#include "../pk_ooi/par_op_ONO.h"
//;
#endif

/*
 * Номера портов для взаимодействия с серверами прототипа УВП БКОИ.
 * Ports < IPPORT_RESERVED are reserved for privileged processes(e.g. root).
 */
#define IPRT_PORT_BASE  (512 * 12 + 10)    /* базовый номер порта */
#define IPRT_PORT_GKs0  (IPRT_PORT_BASE + 0)    /* УИС s0 */
#define IPRT_PORT_GKs1  (IPRT_PORT_BASE + 1)    /* УИС s1 */
#define IPRT_PORT_GKs2  (IPRT_PORT_BASE + 2)    /* УИС s2 */
#define IPRT_PORT_GKs3  (IPRT_PORT_BASE + 3)    /* УИС s3 */
#define IPRT_PORT_GKs   IPRT_PORT_GKs0
#define IPRT_PORT_GKu0  (IPRT_PORT_BASE + 4)    /* УИС u0 */
#define IPRT_PORT_GKu1  (IPRT_PORT_BASE + 5)    /* УИС u1 */
#define IPRT_PORT_GKu2  (IPRT_PORT_BASE + 6)    /* УИС u2 */
#define IPRT_PORT_GKu3  (IPRT_PORT_BASE + 7)    /* УИС u3 */
#define IPRT_PORT_GKu   IPRT_PORT_GKu0
#define IPRT_PORT_TOs0  (IPRT_PORT_BASE + 8)    /* УТО-объединение s0 */
#define IPRT_PORT_TOs1  (IPRT_PORT_BASE + 9)    /* УТО-объединение s1 */
#define IPRT_PORT_TOs2  (IPRT_PORT_BASE + 10)   /* УТО-объединение s2 */
#define IPRT_PORT_TsO3  (IPRT_PORT_BASE + 11)   /* УТО-объединение s3 */
#define IPRT_PORT_TOs   IPRT_PORT_TOs0
#define IPRT_PORT_TOu0  (IPRT_PORT_BASE + 12)   /* УТО-объединение u0 */
#define IPRT_PORT_TOu1  (IPRT_PORT_BASE + 13)   /* УТО-объединение u1 */
#define IPRT_PORT_TOu2  (IPRT_PORT_BASE + 14)   /* УТО-объединение u2 */
#define IPRT_PORT_TOu3  (IPRT_PORT_BASE + 15)   /* УТО-объединение u3 */
#define IPRT_PORT_TOu    IPRT_PORT_TOu0
#define IPRT_PORT_MBs0  (IPRT_PORT_BASE + 16)   /* УТО-параметры s0 */
#define IPRT_PORT_MBs1  (IPRT_PORT_BASE + 17)   /* УТО-параметры s1 */
#define IPRT_PORT_MBs2  (IPRT_PORT_BASE + 18)   /* УТО-параметры s2 */
#define IPRT_PORT_MBs3  (IPRT_PORT_BASE + 19)   /* УТО-параметры s3 */
#define IPRT_PORT_MBs   IPRT_PORT_MBs0
#define IPRT_PORT_MBu0  (IPRT_PORT_BASE + 20)   /* УТО-параметры u0 */
#define IPRT_PORT_MBu1  (IPRT_PORT_BASE + 21)   /* УТО-параметры u1 */
#define IPRT_PORT_MBu2  (IPRT_PORT_BASE + 22)   /* УТО-параметры u2 */
#define IPRT_PORT_MBu3  (IPRT_PORT_BASE + 23)   /* УТО-параметры u3 */
#define IPRT_PORT_MBu   IPRT_PORT_MBu0
#define IPRT_PORT_FK    (IPRT_PORT_BASE + 24)   /* УТО-результаты */
#define IPRT_PORT_BK    (IPRT_PORT_BASE + 25)   /* ЦБК */
#define IPRT_PORT_UI    (IPRT_PORT_BASE + 26)   /* GUI клиент */

#define IPRT_PORT_1ONO  (IPRT_PORT_BASE + 27)   /* УO1 ONO */
#define IPRT_PORT_1DNO  (IPRT_PORT_BASE + 28)   /* УO1 DNO */
#define IPRT_PORT_1KBO  (IPRT_PORT_BASE + 29)   /* УO1 KBO */
#define IPRT_PORT_1CIM  (IPRT_PORT_BASE + 30)   /* УO1 CIMIT */
#define IPRT_PORT_1OBZ  (IPRT_PORT_BASE + 31)   /* УO1 OBZ */
#define IPRT_PORT_ONO   (IPRT_PORT_BASE + 32)   /* УO2 ONO */
#define IPRT_PORT_DNO   (IPRT_PORT_BASE + 33)   /* УO2 DNO */
#define IPRT_PORT_KBO   (IPRT_PORT_BASE + 34)   /* УO2 KBO */
#define IPRT_PORT_ABO   (IPRT_PORT_BASE + 35)   /* УO2 ABO */
#define IPRT_PORT_O2    (IPRT_PORT_BASE + 36)   /* УO2 (OBZ) */
#define IPRT_PORT_O3    (IPRT_PORT_BASE + 37)   /* УO3 */
#define IPRT_PORT_CIK   (IPRT_PORT_BASE + 38)   /* КИК */
#define IPRT_PORT_TBO   (IPRT_PORT_BASE + 39)   /* тест БО */

char *TO_KEYS[] = {"NO", "FM", "ONO", "DNO", "KBO", "ABO"};

int KadrDataProcessing(uvp_glob_t *globals);

#if !defined _MultiCore || defined DBG_SPO_BO
void InputSLI_SYS(UVP_TO_CTRL_t *uvp_to_ctrl);
#endif

char *f_time_C(double T);
double kds2000(T_sev_t *T_sev);

char    path_kadr[240];

#define SO_NUM_BUF      2    /* число буферов */
#define SO_EVENT_DELAY  5    /* время контроля взаимодействия */
#define TO_NUM_BUF      2
#define TO_EVENT_DELAY  5
#define MB_NUM_BUF      2
#define MB_EVENT_DELAY  5
#define SLI_NUM_BUF     2
#define SLI_EVENT_DELAY 5
#define GUI_NUM_BUF     2
#define GUI_EVENT_DELAY 5

#define UIS_NUM_BUF     2
#define UIS_EVENT_DELAY 5
#define O1_NUM_BUF      2
#define O1_EVENT_DELAY  5
#define ONO_NUM_BUF     2
#define ONO_EVENT_DELAY 5
#define DNO_NUM_BUF     2
#define DNO_EVENT_DELAY 5
#define KBO_NUM_BUF     2
#define KBO_EVENT_DELAY 5
#define ABO_NUM_BUF     2
#define ABO_EVENT_DELAY 5
#define O2_NUM_BUF      2
#define O2_EVENT_DELAY  5
#define O3_NUM_BUF      2
#define O3_EVENT_DELAY  5
#define CIK_NUM_BUF     2
#define CIK_EVENT_DELAY 5

#define	KADR_SIZE_BUF	(sizeof (short) * Nx_max * Ny_max)
//                            sizeof (pasport_k_t))
#define SLI_SIZE_BUF    (1 + 11 * sizeof (m_sli_t) + sizeof (pasport_s_t))

#define TBO_SIZE_BUF    (sizeof (double) + sizeof (b2sli_t) + sizeof (b2i01_t) + sizeof (short) * Nx_max * Ny_max)

UVP_CTRL_t   *p_uvp_ctrl;

#define	I15_SIZE_BUF	(IK15_S * IK15_B)
#define	I8_L_str	684
#define	I8_n_strok	6
#define	I8_SIZE_BUF	(I8_L_str * I8_n_strok)

void doc_rez_M32(buf_m32_t *buf_m32);
#ifdef _PKOOI_O1
void Print_M33_O1(sd_o1_t *SD1, M_33_t *m33, int i);
#endif
void Print_M33(sd_ob_t *SD_ob, M_33_t *m33, int i);
void collect_M32(M_32_t *M32, buf_m32_t *buf_m32);
void stat_M32(stat_obn_t *stat_obn, M_32_t *M32);
void stat_M33(stat_obn_t *stat_obn, M_33_t *M33);

 #ifdef _PAR_KA_BD
void saveFPO_par_Nka(int Nka, addrFPO_par_t *addrFPO_par);
void FPO_par_init_BD(addrFPO_par_t *FPO_par);
void readFPO_par_Nka(int Nka, FPO_par_t *FPO_par);

void From_FPO_to_addrFPO(FPO_par_t *FPO_par, addrFPO_par_t *addrFPO_par);
void 

Init_PAR_KA_BD_TO(addrFPO_par_t *FPO_par,
		par_sli_t *Par_sli, par_com_t *Par_com_shpk, par_com_t *Par_com_upk, par_com_t *Par_com_fkp4,
		par_op_XKO_26_t *Par_op_XKO_26, par_gospr_2_7_t *PAR_gospr_2_7,
		par_gospr_t *PAR_gospr, par_dost_t *Par_dost, par_ngc_t *Par_ngc, par_op_t *Par_op,
		par_target_t *Par_target, par_target_t *upkPar_target, par_po_t *Par_po, par_po_t *upkPar_po,
		par_to_t *Par_to, par_to_t *upkPar_to, par_JV_z_t *Par_jv_z
		,par_per_t *Par_per, par_fk_t *Par_fk, par_fk_t *upkPar_fk );
#endif

#ifdef _PKOOI_CIK
int IniActionsCIK(UVP_CIK_CTRL_t *uvp_cik_ctrl);
void BeforeKadrActionsCIK(UVP_CIK_CTRL_t *uvp_cik_ctrl);
void AfterKadrActionsCIK(uvp_glob_t *globals);
#endif

#ifndef _SPO_KOY
int UVP_to_get_kadr_data(UVP_TO_CTRL_t *uvp_to_ctrl);
int UVP_to_proc_kadr_data(UVP_TO_CTRL_t *uvp_to_ctrl);
int fm_ctrl_fini(void);
#endif

#ifdef _FM_PKOOI
UVP_CTRL_t uvp_ctrl_loc, *uvp_ctrl = &uvp_ctrl_loc;
#endif

#ifndef _MultiCore
void
timeRead(sysTime_t *tb)
{
    uint64_t cusec = rt_get_usec_timer();

    tb->time_sec = (unsigned int)(cusec / 1000000);
    tb->time_msec = (unsigned int)(cusec % 1000000);
}
#endif

#ifdef _MT_ENABLED
void
BM_PO_thread(UVP_SO_CTRL_t *BM_cb)
{
    int endkadr = 0;

	MUTEX_LOCK(BM_cb->kadr_mutex);

		/* Сигнальная обработка кадра */
		UVP_so_proc_kadr(BM_cb);

	MUTEX_LOCK(BM_cb->mt_cntl->nendkadr_mutex);

	(BM_cb->mt_cntl->nendkadr)++;
	if (BM_cb->mt_cntl->nendkadr == BM_cb->mt_cntl->Num_BM) {
		BM_cb->mt_cntl->nendkadr = 0;
		MUTEX_UNLOCK(BM_cb->mt_cntl->main_mutex);
		endkadr = 1;
	} else
		endkadr = 0;

    if (!endkadr)
        MUTEX_UNLOCK(BM_cb->mt_cntl->nendkadr_mutex);

//    pthread_exit(NULL);
}

void
BM_POcam__threads_fini(UVP_MT_CTRL_t *mt_cntl, int nvm_po, UVP_SO_CTRL_t *uvp_so_ctrl[])
{
    int i;
#ifndef WIN32
    int ret;
#endif

    for (i = 0; i < nvm_po; i++) {
        if (uvp_so_ctrl[i]->tid) {
#ifndef WIN32
        	ret = pthread_join(uvp_so_ctrl[i]->tid, NULL);
        	if (ret)
            	printf("BM_POcam__threads_fini, pthread_join(%d) ret: %d\n", i, ret);
#endif
            uvp_so_ctrl[i]->tid = 0;
        }
#ifndef WIN32
        pthread_attr_destroy(&uvp_so_ctrl[i]->attr);
#endif
        uvp_so_ctrl[i]->mt_cntl = NULL;
        MUTEX_FINI(uvp_so_ctrl[i]->kadr_mutex);
    }

    MUTEX_FINI(mt_cntl->main_mutex);
    MUTEX_FINI(mt_cntl->nendkadr_mutex);
}

void
BM_POcam__threads_init(UVP_MT_CTRL_t *mt_cntl, int nvm_po, UVP_SO_CTRL_t *uvp_so_ctrl[])
{
    int i;
#ifndef WIN32
    int ret, k;
    size_t size = 0x80000;
#endif

    MUTEX_INIT(mt_cntl->main_mutex, USYNC_THREAD, NULL);
    MUTEX_INIT(mt_cntl->nendkadr_mutex, USYNC_THREAD, NULL);
    MUTEX_LOCK(mt_cntl->main_mutex);

    mt_cntl->nendkadr = 0;
    mt_cntl->Num_BM = nvm_po;

    for (i = 0; i < nvm_po; i++)
    {
        uvp_so_ctrl[i]->mt_cntl = mt_cntl;

        MUTEX_INIT((uvp_so_ctrl[i]->kadr_mutex), USYNC_THREAD, NULL);

        MUTEX_LOCK((uvp_so_ctrl[i]->kadr_mutex));

#ifdef WIN32
        uvp_so_ctrl[i]->tid = (HANDLE)
            _beginthread((start_address)(&BM_PO_thread), 0, uvp_so_ctrl[i]);
#else
        if ((ret = pthread_attr_init(&uvp_so_ctrl[i]->attr)) !=0)
        {
            printf("BM_POcam__threads_init, pthread_attr_init(%d) error: %d\n",
            	i, ret);
            exit(-1);
        };
//        ret = pthread_attr_setstacksize(&uvp_so_ctrl[i]->attr, size);
//        if (ret)
//            printf("BM_POcam__threads_init, pthread_attr_setstacksize(%d) ret: %d, size %d\n",
//            	i, ret, size);

        ret = pthread_attr_setdetachstate(&uvp_so_ctrl[i]->attr, PTHREAD_CREATE_JOINABLE);
        if (ret)
            printf("BM_POcam__threads_init, pthread_attr_detachstate(%d) ret: %d\n",
            	i, ret);

        if ((ret = pthread_attr_setschedpolicy(&uvp_so_ctrl[i]->attr,
                        SCHED_RR)) != 0)
        {
            printf("BM_POcam__threads_init, pthread_attr_setschedpolicy(%d) error: %d\n",
            		i, ret);
            exit(-1);
        }

        k = 0;
        do {
        	k++;
        	ret = pthread_create(&uvp_so_ctrl[i]->tid, &uvp_so_ctrl[i]->attr,
                        (start_address)BM_PO_thread, uvp_so_ctrl[i]);
        	if (ret == EAGAIN)
        		usleep(3000);
        } while (ret == EAGAIN && k < 10);
        if (ret) {
            printf("BM_POcam__threads_init, pthread_create(%d) error %d, k %d\n",
            	i, ret, k);
            exit(-1);
        } else if (k > 1)
            printf("BM_POcam__threads_init, pthread_create(%d) error %d, k %d\n",
            	i, ret, k);
#endif /* WIN32 */
    }
}

void
UVPcam_mt_init(UVP_MT_CTRL_t *mt_cntl, int nvm_po, UVP_SO_CTRL_t *uvp_so_ctrl[])
{
    int i;

    for (i = 0; i < nvm_po; i++) {

    	if (i > 0) {
    		uvp_so_ctrl[i - 1]->globals->BM_data->nextVMloc_startFon =
    				&uvp_so_ctrl[i]->globals->BM_data->loc_startFon;
    		uvp_so_ctrl[i - 1]->globals->BM_data->nextVMcnt_start_fragm =
    				&uvp_so_ctrl[i]->globals->BM_data->cnt_start_fragm;
    	}
    	if (i < nvm_po - 1) {
    		uvp_so_ctrl[i + 1]->globals->BM_data->prevVMloc_endFon =
    				&uvp_so_ctrl[i]->globals->BM_data->loc_endFon;
    		uvp_so_ctrl[i + 1]->globals->BM_data->prevVMcnt_end_fragm =
    				&uvp_so_ctrl[i]->globals->BM_data->cnt_end_fragm;
    	}
    }

    BM_POcam__threads_init(mt_cntl, nvm_po, uvp_so_ctrl);
}

#endif    /* _MT_ENABLED */

#if defined _ZLIB_ && (defined _PKOOI_O1 || defined _PKOOI_O2)
/* Возвращает 0 при успешной распаковке НСИ */
unsigned int
unpackNSI(int tip_inf, char *BufKadr, int szBufKadr, NSI_t *NSI)
{
    unsigned char       *zX;
    unsigned int        sz, res = 0, Nx = Nx_max, Ny = Ny_max;
#ifdef _COMP4_
   	DEF_TSTAMP();
#endif
    
    zX = NSI->zX;
    sz = NSI->sz0_zX;
    if (tip_inf != SPK_TINF) {
        zX += sz;
        sz = NSI->sz1_zX;
        if (tip_inf == UPK_TINF) {
            Ny = Ny_upk;
        } else {
            Nx = Nx_fkp4;
            Ny = Ny_fkp4 * MAX_FRAGM_FKP4;
        }
    }
#ifndef _COMP4_

    res = uncompress_kadr(zX, sz, (unsigned char *)BufKadr, szBufKadr);
    if (res == sizeof (short) * Nx * Ny)
        res = 0;
#else
    GET_TSTAMP();
    res = rec4all(1, (unsigned short *)BufKadr, Nx, Ny, zX, sz);
    OUT_TSTAMP("ReComp4 ", "NSI");
    printf("Inflate '%c' kdr from %u bytes\n", LETTER_TINF(tip_inf), sz);
    if (res) {
        printf("unpackNSI: rec4all() %d errors\n", res);
    }
#endif
    return res;
}
#endif

#if !defined _MultiCore && defined _PKOOI_CIM

#include "../pk_ooi_o1/int4cimit.h"

#define DEF_DIR_IK15 "./filmIK15"
#define DEF_DIR_IK8 "./filmIK8"

short *BufX_io[2];
int4cimit_t *int4cimit_bo;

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
initBO_IK15orQ10(modeI4C_t mode_int4cimit,
    char *dirIK15orQ10, int4cimit_t *int4cimit,
    char *save_dirIK15, char *dirQ10_2)
{
    int role = UVP_TO;
    int mode_to = UVP_TO_FM;
    int ret = 0;
    int pnodes = MAX_BM_PO;
    int pnode = 0;
    int nk1 = 1;
    int iolog_flag = 0;
    int print_scale = ~0;
    int create_film_dirs = 1;
    char *Film_dir = dirIK15orQ10;
    char *Film_dir_u = dirQ10_2;
    char *ip = NULL;
    UVP_TO_CTRL_t *uvp_to_ctrl;
    piel_t *ukils;

    rt_init();

    malloc_lim *= 2;

    memset(int4cimit, 0, sizeof (int4cimit_t));

    int4cimit_bo = int4cimit;

    int4cimit->mode_int4cimit = mode_int4cimit;

    if (mode_int4cimit == rtlCimit_modeI4C) {
        int4cimit->kadr_Q10_spk = (void *) malloc(sizeof (short) * Nx_max * Ny_max);
        int4cimit->kadr_Q10_upk = (void *) malloc(sizeof (short) * Nx_max * Ny_upk);
        return 0;
    }

    if (mode_int4cimit == rtlO1_modeI4C)
        role = UVP_O1;
    else if (mode_int4cimit == rtlIK15_modeI4C)
        role = UVP_CIK;

    /*
     * Задание каталога фильма ИК15 и получение указателей буферов
     * видеосигналов в формате Q10, СЛИ, СИС-БАО-В и паспорта кадра.
     */
    UVP_ctrl_init(uvp_ctrl, (unsigned char)(role == UVP_TO),
        (unsigned char)pnode, (unsigned char)role, (unsigned char)pnodes, iolog_flag,
        Film_dir, Film_dir_u, nk1, create_film_dirs, print_scale);

    if (Film_dir_u)
    	uvp_ctrl->both_cam = 1;
    uvp_ctrl->tinf = SPK_TINF;
    uvp_ctrl->tinf_u = UPK_TINF;

    if (mode_int4cimit == rtlO1_modeI4C) {
        UVP_o1_ctrl_init(uvp_ctrl, NULL, 0);
        int4cimit->flag_IK15 = 1;
        int4cimit->buf_o1_cim = uvp_ctrl->uvp_o1_ctrl->buf_o1_cim;
        int4cimit->sz_buf_o1_cim = sizeof (buf_o1_cim_t);
        int4cimit->kadr_IK15 = uvp_ctrl->uvp_o1_ctrl->buf_ik;
    } else if (mode_int4cimit == rtlIK15_modeI4C) {
        UVP_cik_ctrl_init(uvp_ctrl, NULL);
        {
            piel_t *ukils_cik = uvp_ctrl->uvp_cik_ctrl->globals->ukils;
            get_eils(uint8_t, cik_kadr_IK15, ukils_cik);

            int4cimit->kadr_IK15 = cik_kadr_IK15;
        }
    } else {

    UVP_to_ctrl_init(uvp_ctrl, mode_to, ip, NULL, NULL);
    uvp_to_ctrl = uvp_ctrl->uvp_to_ctrl;
    ukils = uvp_to_ctrl->globals->ukils;
    {
//        get_eils(sd_ob_t, SD_ob, ukils);
        get_eils(sd_t, SD, ukils);
        get_eils(sd_t, upkSD, ukils);
        get_eils(b2sli_t, b2sli, ukils);
        get_eils(sis_bao_v_t, SIS_BAO_V, ukils);
#ifdef _PKOOI_O1
    if (uvp_ctrl->uvp_o1_ctrl) {
        piel_t *ukils_o1 = uvp_ctrl->uvp_o1_ctrl->globals->ukils;
        get_eils(sd_o1_t, SD1, ukils_o1);
        get_eils(bvix_2_t, Bvix_2, ukils_o1);
        get_eils(bvix_3_t, Bvix_3, ukils_o1);
        get_eils(int8_t, kadr_IK15, ukils_o1);
//        get_eils(short, o1X, ukils_o1);
//        get_eils(short, upk_o1X, ukils_o1);

        if (uvp_to_ctrl->uvp_ctrl->input_mode == from_IK15_film) {
            int4cimit->flag_IK15 = 1;
            int4cimit->buf_o1_cim = uvp_ctrl->uvp_o1_ctrl->buf_o1_cim;
            int4cimit->sz_buf_o1_cim = sizeof (buf_o1_cim_t);
        }

        if (uvp_ctrl->both_cam) {
			if (SD->Tip_inf == SPK_TINF)
                int4cimit->pasp_kadr_spk = &SD1->Pasp_k_spk;
            if (upkSD->Tip_inf == UPK_TINF)
                int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;
            else
                int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;

			int4cimit->par_vos_spk = &Bvix_3->out_vosst_k.Par_vos_s;
			int4cimit->par_vos_upk = &Bvix_3->out_vosst_k.Par_vos_u;
        } else if (SD->Tip_inf == SPK_TINF) {
            int4cimit->par_vos_spk = &Bvix_3->out_vosst_k.Par_vos_s;
            int4cimit->pasp_kadr_spk = &SD1->Pasp_k_spk;
        } else if (SD->Tip_inf == UPK_TINF) {
            int4cimit->par_vos_upk = &Bvix_3->out_vosst_k.Par_vos_u;
            int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;
        } else if (SD->Tip_inf == FKP4_TINF) {
            int4cimit->par_vos_upk = &Bvix_3->out_vosst_k.Par_vos_u;
            int4cimit->pasp_kadr_upk = &SD1->Pasp_k_upk;
        }
        int4cimit->b2sli = &Bvix_2->b2sli;
        int4cimit->bBAO_V = &Bvix_2->SIS_BAO_V;
        int4cimit->kadr_IK15 = kadr_IK15;

//        BufX_io[0] = o1X;
//        if (uvp_ctrl->both_cam)
//            BufX_io[1] = upk_o1X;
    } //else {
//#else
#endif
        BufX_io[0] = (short *)uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr;
        if (uvp_ctrl->both_cam)
            BufX_io[1] = (short *)uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr;
//#ifdef _PKOOI_O1
//    }
//#endif


        if (uvp_ctrl->both_cam) {
			int4cimit->flag_SPK = 1;
			int4cimit->kadr_Q10_spk = BufX_io[0];
			int4cimit->kadr_Q10_upk = BufX_io[1];
#ifdef _PKOOI_O1
          if (!int4cimit->flag_IK15)
#endif
			int4cimit->pasp_kadr_spk = &SD->Pasp_k;

            if (upkSD->Tip_inf == UPK_TINF) {
				int4cimit->flag_UPK = 1;
				int4cimit->flag_FKP4 = 0;
#ifdef _PKOOI_O1
              if (!int4cimit->flag_IK15)
#endif
                int4cimit->pasp_kadr_upk = &upkSD->Pasp_k;
            } else {
				int4cimit->flag_UPK = 1;
				int4cimit->flag_FKP4 = 1;
#ifdef _PKOOI_O1
                if (!int4cimit->flag_IK15)
#endif
                    int4cimit->pasp_kadr_upk = &upkSD->Pasp_k;
            }
		} else if (SD->Tip_inf == SPK_TINF) {
			int4cimit->flag_SPK = 1;
			int4cimit->flag_UPK = 0;
			int4cimit->flag_FKP4 = 0;
			int4cimit->kadr_Q10_spk = BufX_io[0];
#ifdef _PKOOI_O1
              if (!int4cimit->flag_IK15)
#endif
            int4cimit->pasp_kadr_spk = &SD->Pasp_k;
		} else if (SD->Tip_inf == UPK_TINF) {
			int4cimit->flag_SPK = 0;
			int4cimit->flag_UPK = 1;
			int4cimit->flag_FKP4 = 0;
			int4cimit->kadr_Q10_upk = BufX_io[0];
#ifdef _PKOOI_O1
              if (!int4cimit->flag_IK15)
#endif
            int4cimit->pasp_kadr_upk = &SD->Pasp_k;
		} else if (SD->Tip_inf == FKP4_TINF) {
			int4cimit->flag_SPK = 0;
			int4cimit->flag_UPK = 1;
			int4cimit->flag_FKP4 = 1;
			int4cimit->kadr_Q10_upk = BufX_io[0];
#ifdef _PKOOI_O1
              if (!int4cimit->flag_IK15)
#endif
                int4cimit->pasp_kadr_upk = &SD->Pasp_k;
        }

#ifdef _PKOOI_O1
        if (!int4cimit->flag_IK15) {
#endif
            int4cimit->b2sli = b2sli;
            int4cimit->bBAO_V = SIS_BAO_V;
#ifdef _PKOOI_O1
        }
#endif
        /* Отключение вывода в файлы результатов */
//        memset(&(SD[1]->fout_ctrl), 0, sizeof (fout_ctrl_t));
    }
    }

    if ((mode_int4cimit == reIK15_modeI4C || mode_int4cimit == rtlIK15_modeI4C) &&
            uvp_ctrl->uvp_cik_ctrl) {
        piel_t *ukils_cik = uvp_ctrl->uvp_cik_ctrl->globals->ukils;
        get_eils(sd_o1_t, cikSD1, ukils_cik);

		if (save_dirIK15 != NULL) {
			cikSD1->save_dirIK15 = save_dirIK15;
            CHK_MK_DIR(cikSD1->save_dirIK15, "output IK15");
        } else
			cikSD1->save_dirIK15 = DEF_DIR_IK15;
    }

    return ret;
}

int
nextKadrVosst(void)
{
    if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlO1_modeI4C) {
        uvp_ctrl->uvp_o1_ctrl->p_buf_ik = 1;
        /* Распаковка кадра ИК-15 */
        UVP_o1_proc_kadr(uvp_ctrl->uvp_o1_ctrl);
        return 0;
    } else if (uvp_ctrl->uvp_to_ctrl) {
        return UVP_to_get_kadr_data(uvp_ctrl->uvp_to_ctrl);
    } else {
        return 1;
    }
}

/* Сохранение данных очередного кадра фильма с подыгрышем ЦИМИТ для Q10 */
int
nextKadrSaveQ10(int4cimit_t *int4cimit)
{
    UVP_TO_CTRL_t *uvp_to_ctrl = uvp_ctrl->uvp_to_ctrl;
    piel_t *ukils = uvp_to_ctrl->globals->ukils;
	get_eils(sd_ob_t, SD_ob, ukils);
	get_eils(sd_t, SD, ukils);
	get_eils(sd_t, upkSD, ukils);

    if (uvp_ctrl->both_cam)
#ifdef _PKOOI_O1
    if (int4cimit_bo && int4cimit_bo->flag_IK15 &&
            (void *)int4cimit_bo->pasp_kadr_spk != (void *)&SD->Pasp_k) {
        memcpy(&SD->Pasp_k, int4cimit_bo->pasp_kadr_spk, sizeof (SD->Pasp_k));
        if (int4cimit_bo->flag_UPK || int4cimit_bo->flag_FKP4)
            memcpy(&upkSD->Pasp_k, int4cimit_bo->pasp_kadr_upk, sizeof (upkSD->Pasp_k));
    }
#endif
    write_SIS(int4cimit->bBAO_V, ".");
    if (int4cimit->flag_SPK)
        SaveKadrQ10(SD->Tip_inf, SD_ob->Nk, &SD->Pasp_k, "./cimSPK", (short *)int4cimit->kadr_Q10_spk);
    if (int4cimit->flag_UPK)
        SaveKadrQ10(upkSD->Tip_inf, SD_ob->Nk, &upkSD->Pasp_k, "./cimUPK", (short *)int4cimit->kadr_Q10_upk);
    if (int4cimit->flag_FKP4)
        SaveKadrQ10(upkSD->Tip_inf, SD_ob->Nk, &upkSD->Pasp_k, "./cimFKP4", (short *)int4cimit->kadr_Q10_upk);

    return 0;
}

int
nextKadrBO(void)
{
    int res;

    res = UVP_to_proc_kadr_data(uvp_ctrl->uvp_to_ctrl);

    memcpy(int4cimit_bo->buf_o1_cim, uvp_ctrl->uvp_to_ctrl->buf_abo_cik, sizeof (buf_o1_cim_t));

    return res;
}

int
nextKadrBOreFormIK15(void)
{
    return nextKadrBO();
}

int
nextKadrFormIK15(void)
{
#ifdef _PKOOI_CIK
    UVP_cik_proc_kadr(uvp_ctrl->uvp_cik_ctrl);
#endif

    return 0;
}

int
buf_o1_cim2int4cim(int4cimit_t *int4cimit, char* data)
{
    int res = 0;
#ifdef _PKOOI_O1
    buf_o1_cim_t *buf_o1_cim;
    int res2 = 0;

    if (data)
        int4cimit->buf_o1_cim = data;
    buf_o1_cim = (buf_o1_cim_t *) int4cimit->buf_o1_cim;
  if (buf_o1_cim) {
    int4cimit->flag_IK15 = 1;
    int4cimit->flag_SPK = buf_o1_cim->flag_SPK;
    int4cimit->flag_UPK = buf_o1_cim->flag_UPK;
    int4cimit->flag_FKP4 = buf_o1_cim->flag_FKP4;

    int4cimit->b2sli = &buf_o1_cim->b2sli;
    int4cimit->bBAO_V = &buf_o1_cim->SIS_BAO_V;
    if (int4cimit->flag_SPK) {
        int4cimit->pasp_kadr_spk = &buf_o1_cim->Pasp_k[0];
	    int4cimit->par_vos_spk = &buf_o1_cim->par_k_neobr[0].Par_vos;
    }
    if (int4cimit->flag_UPK || int4cimit->flag_FKP4) {
        int4cimit->pasp_kadr_upk = &buf_o1_cim->Pasp_k[1];
	    int4cimit->par_vos_upk = &buf_o1_cim->par_k_neobr[1].Par_vos;
    }
    if (int4cimit_bo && int4cimit_bo->mode_int4cimit == rtlSPO_BO_modeI4C)
        memcpy(uvp_ctrl->uvp_to_ctrl->buf_abo_cik, buf_o1_cim, sizeof (buf_o1_cim_t));
    else if (int4cimit_bo && int4cimit_bo->mode_int4cimit == rtlIK15_modeI4C)
        memcpy(uvp_ctrl->uvp_cik_ctrl->buf_abo_cik, buf_o1_cim, sizeof (buf_o1_cim_t));
    else {
#ifdef _ZLIB_
    if (int4cimit->flag_SPK) {
        res = unpackNSI(SPK_TINF, int4cimit->kadr_Q10_spk,
            sizeof (short) * Nx_max * Ny_max, &buf_o1_cim->NSI);
    }
    if (int4cimit->flag_UPK || int4cimit->flag_FKP4) {
        res2 = unpackNSI((int4cimit->flag_UPK)? UPK_TINF: FKP4_TINF, int4cimit->kadr_Q10_upk,
            sizeof (short) * Nx_max * Ny_upk, &buf_o1_cim->NSI);
    }
#endif
    }
    res += res2;
#endif
  }
    return res;
}

int
int4cim2buf_o1_cim(int4cimit_t *int4cimit)
{
    if (int4cimit_bo && int4cimit_bo->mode_int4cimit == rtlSPO_BO_modeI4C)
        memcpy(int4cimit_bo->buf_o1_cim, uvp_ctrl->uvp_to_ctrl->buf_abo_cik, sizeof (buf_o1_cim_t));
    else
        reForm_Buf_cik(NULL,
            (short *)int4cimit->kadr_Q10_spk, (short *)int4cimit->kadr_Q10_upk,
            int4cimit->buf_o1_cim);
    return 0;
}

void
finiBO_IK15orQ10(void)
{
	fm_ctrl_fini();
}

void
incKadrCnt(void)
{
    if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlO1_modeI4C)
        uvp_ctrl->uvp_o1_ctrl->globals->nk++;
    else if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlSPO_BO_modeI4C)
		uvp_ctrl->uvp_to_ctrl->globals->nk++;
    else if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlIK15_modeI4C)
		uvp_ctrl->uvp_cik_ctrl->globals->nk++;
}
void decKadrCnt(void)
{
    if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlO1_modeI4C)
        uvp_ctrl->uvp_o1_ctrl->globals->nk--;
    else if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlSPO_BO_modeI4C)
		uvp_ctrl->uvp_to_ctrl->globals->nk--;
    else if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlIK15_modeI4C)
		uvp_ctrl->uvp_cik_ctrl->globals->nk--;
}

void nthKadrCnt(int n)
{
    if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlO1_modeI4C)
        uvp_ctrl->uvp_o1_ctrl->globals->nk = n;
    else if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlSPO_BO_modeI4C)
		uvp_ctrl->uvp_to_ctrl->globals->nk = n;
    else if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlIK15_modeI4C)
		uvp_ctrl->uvp_cik_ctrl->globals->nk = n;
}

#endif /* _MultiCore */

void
IniActionsSO(int reinit, UVP_SO_CTRL_t *uvp_so_ctrl)
{
	UVP_CTRL_t       *uvp_ctrl = uvp_so_ctrl->uvp_ctrl;
    uvp_glob_t *globals = uvp_so_ctrl->globals;
    int                 Num_BM;
    int                 dzy;
    piel_t              *ukils = uvp_so_ctrl->globals->ukils;
    get_eils(Desc_BM_PO_t, BM_data, ukils);
    get_eils(par_com_t, poPar_com, ukils);
    get_eils(par_po_t, poPar_po, ukils);
    get_eils(par_target_t, poPar_target, ukils);
#ifdef _PKOOI_O2
	get_eils(int16_t, PD, ukils);
	int i;
#endif

    if (uvp_so_ctrl->uvp_ctrl->nvm_po < DEF_BM_PO) {
#ifndef _MultiCore
        printf("Error: nvm_po < DEF_BM_PO (%d < %d)\n",
        	uvp_so_ctrl->uvp_ctrl->nvm_po, DEF_BM_PO);
        exit(-1);
#else
        printf("Warn: для ПО восстанавливаем nvm_po (%d) до DEF_BM_PO (%d)\n",
        	uvp_so_ctrl->uvp_ctrl->nvm_po, DEF_BM_PO);
        uvp_so_ctrl->uvp_ctrl->nvm_po = DEF_BM_PO;
#endif
    }

    Num_BM = uvp_so_ctrl->uvp_ctrl->nvm_po;

    BM_data->Tip_inf = uvp_so_ctrl->tinf;
    BM_data->P_sb_po.P_no_to_so = 1;

#ifndef _MultiCore
    BM_data->OUT_PO = ((fout_ctrl_t *)&uvp_so_ctrl->uvp_ctrl->print_scale)->OUT_PO;
    BM_data->cntOUT_PO = 0;
#endif

#ifdef _PKOOI_O2
    if (uvp_so_ctrl->uvp_ctrl->uvp_to_ctrl &&
            uvp_so_ctrl->uvp_ctrl->uvp_to_ctrl->mode == UVP_TO_DNO) {
        BM_data->p_dno = 1;
	}
	if (uvp_so_ctrl->uvp_ctrl->uvp_to_ctrl &&
            uvp_so_ctrl->uvp_ctrl->uvp_to_ctrl->mode == UVP_TO_KBO) {
        BM_data->p_kbo = 1;
	}
#endif
#ifdef _PKOOI_CIM
	if (uvp_so_ctrl->uvp_ctrl->uvp_to_ctrl &&
        uvp_so_ctrl->uvp_ctrl->uvp_to_ctrl->mode == UVP_TO_FM &&
            (uvp_so_ctrl->uvp_ctrl->input_mode == from_IK15_film)) {
        BM_data->p_cim = 1;
	}
#endif

#ifndef _PAR_KA_BD

    if (BM_data->Tip_inf == SPK_TINF) {
        memcpy(poPar_po, FPO_par->po_spk_obj, sizeof (par_po_t));
        memcpy(poPar_com, FPO_par->com_spk_obj, sizeof (par_com_t));
        memcpy(poPar_target, FPO_par->target_spk_obj, sizeof (par_target_t));
    } else if (BM_data->Tip_inf == UPK_TINF) {
        memcpy(poPar_po, FPO_par->po_upk_obj, sizeof (par_po_t));
        memcpy(poPar_com, FPO_par->com_upk_obj, sizeof (par_com_t));
        memcpy(poPar_target, FPO_par->target_upk_obj, sizeof (par_target_t));
    } else if (BM_data->Tip_inf == FKP4_TINF) {
        memcpy(poPar_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
        memcpy(poPar_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
        memcpy(poPar_target, FPO_par->target_upk_obj, sizeof (par_target_t));
    }

    BM_data->Num_BM = Num_BM;
    BM_data->NBM = uvp_so_ctrl->i_vm;

    dzy = (poPar_com->par_kadr.Nzs + Num_BM - 1) / Num_BM;

    BM_data->BEG_ZONE_Y = uvp_so_ctrl->i_vm * dzy;
    BM_data->beg_y_range = BM_data->BEG_ZONE_Y * poPar_po->Zstr;
    if (BM_data->BEG_ZONE_Y + dzy < poPar_com->par_kadr.Nzs)
        BM_data->Ny_range = dzy * poPar_po->Zstr;
    else
        BM_data->Ny_range = poPar_com->par_kadr.ny - BM_data->beg_y_range;

	BM_data->NUM_ZONE_Y = (BM_data->Ny_range + poPar_po->Zstr - 1) / poPar_po->Zstr;

#endif

#ifdef _MultiCore
    globals->Par_com = poPar_com;
    globals->Par_po = poPar_po;
    globals->Par_target = poPar_target;
#endif

  if (reinit == 0) {
	/* Не выполнять при изменении растра */
#if defined _MultiCore || defined _MT_ENABLED || defined _PKOOI_O2
    GLOBALS_P_INI(globals->BM_data, BM_data);
#endif

    /* Установка счетчика кадров */
	BM_data->n_k = uvp_ctrl->nk1;
  }

#ifdef _PKOOI_O2
	/* Получение подложки кадров - массивов априорной структурной помехи */
    for (i = 0; i < poNum_pixs; i++)
        PD[i] = poPar_po->X0;
#endif
}

void
BeforeKadrActionsSO(UVP_SO_CTRL_t *uvp_so_ctrl)
{
    piel_t              *ukils = uvp_so_ctrl->globals->ukils;
    get_eils(Desc_BM_PO_t, BM_data, ukils);
    get_eils(par_com_t, poPar_com, ukils);
    get_eils(par_po_t, poPar_po, ukils);
#ifdef _PAR_KA_BD
    int                 dzy;
	get_eils(par_target_t, poPar_target, ukils);
#endif
    double              Tk_prev, Tk;
#ifndef _MultiCore
    get_eils(int16_t, X, ukils);
	int                 i, i_fr, N_fr_max, sz_frBM;
    int                 pixs_joinFon = sizeof (joinFon_t) / sizeof (short);
    int                 nx , ny;
	short               *X_fr, *BufX_fr, *BufX;
#endif 

#ifdef _PAR_KA_BD

    if (BM_data->Tip_inf == SPK_TINF) {
        memcpy(poPar_po, FPO_par->po_spk_obj, sizeof (par_po_t));
        memcpy(poPar_com, FPO_par->com_spk_obj, sizeof (par_com_t));
        memcpy(poPar_target, FPO_par->target_spk_obj, sizeof (par_target_t));
    } else if (BM_data->Tip_inf == UPK_TINF) {
        memcpy(poPar_po, FPO_par->po_upk_obj, sizeof (par_po_t));
        memcpy(poPar_com, FPO_par->com_upk_obj, sizeof (par_com_t));
        memcpy(poPar_target, FPO_par->target_upk_obj, sizeof (par_target_t));
    } else if (BM_data->Tip_inf == FKP4_TINF) {
        memcpy(poPar_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
        memcpy(poPar_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
        memcpy(poPar_target, FPO_par->target_upk_obj, sizeof (par_target_t));
    }
    BM_data->Num_BM = uvp_so_ctrl->uvp_ctrl->nvm_po;
    BM_data->NBM = uvp_so_ctrl->i_vm;

    dzy = (poPar_com->par_kadr.Nzs + BM_data->Num_BM - 1) / BM_data->Num_BM;

    BM_data->BEG_ZONE_Y = uvp_so_ctrl->i_vm * dzy;
    BM_data->beg_y_range = BM_data->BEG_ZONE_Y * poPar_po->Zstr;
    if (BM_data->BEG_ZONE_Y + dzy < poPar_com->par_kadr.Nzs)
        BM_data->Ny_range = dzy * poPar_po->Zstr;
    else
        BM_data->Ny_range = poPar_com->par_kadr.ny - BM_data->beg_y_range;

	BM_data->NUM_ZONE_Y = (BM_data->Ny_range + poPar_po->Zstr - 1) / poPar_po->Zstr;

#endif//_PAR_KA_BD

#ifndef _MultiCore
	nx = poPar_com->par_kadr.nx;
    ny = poPar_com->par_kadr.ny;

    memcpy(&BM_data->buf_to_so, uvp_so_ctrl->buf_to_so, sizeof (buf_to_so_t));

    i = BM_data->NBM;
	sz_frBM = BM_data->Ny_range * nx +
        ((i > 0) + (i < BM_data->Num_BM - 1)) * pixs_joinFon;
	BufX = (short *)uvp_so_ctrl->BufKadr;
	N_fr_max = (BM_data->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;
	for (i_fr = 0; i_fr < N_fr_max; i_fr++) {
		X_fr = X + i_fr * sz_frBM;
		BufX_fr = BufX + i_fr * ny * nx + BM_data->beg_y_range * nx -
            (i > 0) * pixs_joinFon;
		memcpy(X_fr, BufX_fr, sizeof (short) * sz_frBM);
		WriteKadrQ10_fr(BM_data, NULL, "./filmX0/", X_fr, i_fr);
	}
#endif
    Tk_prev = BM_data->Tk;
    Tk = BM_data->buf_to_so.Tk;

    if (Tk_prev > 0) {
        if ((Tk - Tk_prev) > 5.0) {
            /* Потеря кадра ? */
            printf("SO: warning: kadr %d, dTk=%d, at least 1 kadr lost!\n",
                BM_data->n_k, (int)(Tk - Tk_prev));
        } else if ((Tk - Tk_prev) < 4.0) {
            /* Повтор кадра? */
            printf("SO: warning: kadr %d, dTk=%d, duplication?\n",
                BM_data->n_k, (int)(Tk - Tk_prev));
        }
    }
    BM_data->Tk = BM_data->buf_to_so.Tk;

    RT_SECS(uvp_so_ctrl->globals->tnk) =(uint32_t)BM_data->Tk;
    RT_USEC(uvp_so_ctrl->globals->tnk) =(uint32_t)((BM_data->Tk -
       RT_SECS(uvp_so_ctrl->globals->tnk)) * 1000000);

#ifdef _FK_BAO
    if (uvp_so_ctrl->globals->FK_BAOvyp && uvp_so_ctrl->globals->sostSZK &&
            !BM_data->buf_to_so.buf_upr_UPK.sostSZK)
        uvp_so_ctrl->globals->FK_BAOvyp = 0;
#endif

    uvp_so_ctrl->globals->sostSZK = BM_data->buf_to_so.buf_upr_UPK.sostSZK;

#ifdef _PKOOI_O2
	BM_data->p_zap_dno = ((BM_data->buf_to_so.p_dno == BM_data->p_dno) && BM_data->buf_to_so.p_MRZ
		         && (BM_data->buf_to_so.Rezh == 2) && BM_data->buf_to_so.p_fr) ? 1 : 0;
	BM_data->p_zap_kbo = ((BM_data->buf_to_so.p_kbo == BM_data->p_kbo) && BM_data->buf_to_so.p_MRZ
		         && !(BM_data->buf_to_so.Rezh == 2 && BM_data->buf_to_so.p_fr)) ? 1 : 0;
#endif
//-----------

#ifndef _PKOOI_O2
    if (BM_data->buf_to_so.p_i10) {
        memcpy(&BM_data->cbk_i10, &BM_data->buf_to_so.buf_i10or_i11, sizeof (CBK_i10_t));
        BM_data->p_i10 = 1;
        Set_nastr_par_so(&BM_data->cbk_i10,
            FPO_par->po_spk_obj, FPO_par->po_upk_obj, FPO_par->po_fkp4_obj,
            FPO_par->com_spk_obj, FPO_par->com_upk_obj, FPO_par->com_fkp4_obj);
        Set_RotXYZ(FPO_par->com_spk_obj, FPO_par->com_upk_obj, FPO_par->com_fkp4_obj);

        if (BM_data->Tip_inf == SPK_TINF) {
            memcpy(poPar_po, FPO_par->po_spk_obj, sizeof (par_po_t));
            memcpy(poPar_com, FPO_par->com_spk_obj, sizeof (par_com_t));
        } else if (BM_data->Tip_inf == UPK_TINF) {
            memcpy(poPar_po, FPO_par->po_upk_obj, sizeof (par_po_t));
            memcpy(poPar_com, FPO_par->com_upk_obj, sizeof (par_com_t));
        } else if (BM_data->Tip_inf == FKP4_TINF) {
            memcpy(poPar_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
            memcpy(poPar_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
        }

		printf("Warn: Set_nastr_po()\n");
    }
#endif
	/*if (BM_data->Tip_inf == UPK_TINF)
		Print_XL(poPar_com->nx, BM_data->Ny_range, X_fr, BM_data->n_k,BM_data->Tk);*/
}

void
AfterKadrActionsSO(UVP_SO_CTRL_t *uvp_so_ctrl)
{
#ifndef _MultiCore
    uvp_glob_t *globals = uvp_so_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(Desc_BM_PO_t, BM_data, ukils);
    get_eils(par_com_t, poPar_com, ukils);
    char *name_ext;

    name_ext = (BM_data->Tip_inf == SPK_TINF)? "": "_2";
    memcpy(uvp_so_ctrl->buf_so_to, &BM_data->buf_so_to, sizeof (buf_so_to_t));
    if (BM_data->OUT_PO && globals->sostSZK) {
        Print_SDV_PO(BM_data, name_ext, poPar_com);
        Print_H_PO(BM_data, poPar_com->par_kadr.Nzo, name_ext);
        Print_R1_PO(BM_data, name_ext);
        BM_data->cntOUT_PO++;
    }
#endif
}

int
R1_check_order(R1_t *R1, int Notm)
{
	int k, i, beg_i = 0, end_i, bug0 = 0, bug1 = 0, bug2 = 0;

	if (Notm != R1->n_r) {
		printf("Error: expected Notm (%d) != n_r (%d)\n", Notm, R1->n_r);
		return (1);
	}

for (k = 0; k < MAX_FRAGM_FKP4; k++) {
    end_i = beg_i + R1->fr_n_r[k];
	for (i = beg_i + 1; i < end_i; i++) {
		if (R1->pix[i].y < R1->pix[i - 1].y) {
			if (bug0 < 3) printf("Error: %d-th out of order for R1[%d]\n", bug0, i);
			bug0++;
		} else if (R1->pix[i].y == R1->pix[i - 1].y) {
			if (R1->pix[i].x < R1->pix[i - 1].x) {
				if (bug1 < 3) printf("Error: %d-th out of order 2 for R1[%d]\n", bug1, i);
				bug1++;
			} else if (R1->pix[i].x == R1->pix[i - 1].x) {
				if (bug2 < 3) printf("Error: %d-th out of order 3 for R1[%d]\n", bug2, i);
				bug2++;
			}
		}
	}
    beg_i = end_i;
}

	return (bug0 + bug1 + bug2);
}

#ifdef _PKOOI_O2
void
IniActionsBO(uvp_glob_t *globals)
{
    piel_t              *ukils = globals->ukils;
    get_eils(sd_ob_t, SD_ob, ukils);
    get_eils(sd_t, SD, ukils);
    get_eils(par_com_t, Par_com, ukils);
    get_eils(par_po_t, Par_po, ukils);
    get_eils(par_to_t, Par_to, ukils);
    get_eils(par_op_t, Par_op, ukils);
    get_eils(par_ngc_t, Par_ngc, ukils);
    get_eils(par_gospr_t, Par_gospr, ukils);
    get_eils(par_JV_z_t, Par_jv_z, ukils);
#ifndef _WITHOUT_PER
    get_eils(par_per_t, Par_per, ukils);
#endif
    get_eils(M_32_t, M32, ukils);
    get_eils(M_33_t, M33, ukils);

    GLOBALS_P_INI(globals->M32, M32);
    GLOBALS_P_INI(globals->M33, M33);

  //  SD_ob->Nka = 1;
    SD->Tip_inf = SPK_TINF;
    strncpy(SD->name_ext, "_bo", sizeof (SD->name_ext));

  /*  memcpy(Par_op, FPO_par->op_obj, sizeof (*Par_op));
    memcpy(Par_gospr, FPO_par->gospr_obj, sizeof (*Par_gospr));
    memcpy(Par_jv_z, FPO_par->jv_z_obj, sizeof (*Par_jv_z));
#ifndef _WITHOUT_PER
    memcpy(Par_per, FPO_par->per_obj, sizeof (*Par_per));
#endif
    if (SD->Tip_inf == SPK_TINF) {
        memcpy(Par_po, FPO_par->po_spk_obj, sizeof (*Par_po));
        memcpy(Par_to, FPO_par->to_spk_obj, sizeof (*Par_to));
        memcpy(Par_com, FPO_par->com_spk_obj, sizeof (*Par_com));
        memcpy(Par_ngc, FPO_par->ngc_obj, sizeof (*Par_ngc));
    }*/
}

void
IniActionsKBO(uvp_glob_t *globals)
{
    piel_t              *ukils = globals->ukils;
    get_eils(par_contr_PO_t, Par_contr_PO, ukils);
    get_eils(par_contr_TR_t, Par_contr_TR, ukils);
    get_eils(par_contr_OP_t, Par_contr_OP, ukils);
    get_eils(R1_t, kboR1s, ukils);
    get_eils(R1_t, kboR1u, ukils);

    memcpy(Par_contr_PO, &Par_contr_PO_obj, sizeof (*Par_contr_PO));
    memcpy(Par_contr_TR, &Par_contr_TR_obj, sizeof (*Par_contr_TR));
    memcpy(Par_contr_OP, &Par_contr_OP_obj, sizeof (*Par_contr_OP));
    GLOBALS_P_INI(globals->R1s, kboR1s);
    GLOBALS_P_INI(globals->R1u, kboR1u);
}
#endif

int
IniActionsTO(UVP_CTRL_t *uvp_ctrl)
{
    UVP_TO_CTRL_t *uvp_to_ctrl = uvp_ctrl->uvp_to_ctrl;
    uvp_glob_t *globals = uvp_to_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_ob_t, SD_ob, ukils);
    get_eils(sd_t, SD, ukils);
    get_eils(sd_t, upkSD, ukils);
#ifdef _MultiCore
    get_eils(M_VIX_t, M_VIX, ukils);
#endif
    get_eils(R1_t, R1, ukils);
    get_eils(R1_t, upkR1, ukils);
    get_eils(par_com_t, Par_com, ukils);
	get_eils(par_com_t, Par_com_spk, ukils);
    get_eils(par_target_t, Par_target, ukils);
    get_eils(par_po_t, Par_po, ukils);
    get_eils(par_to_t, Par_to, ukils);
    get_eils(par_op_t, Par_op, ukils);
#ifdef _PKOOI_O2
    get_eils(par_op_XKO_26_t, Par_op_XKO_26, ukils);
#endif
    get_eils(par_ngc_t, Par_ngc, ukils);
    get_eils(par_gospr_t, Par_gospr, ukils);
#ifdef _PKOOI_O2
	get_eils(par_gospr_2_7_t, Par_gospr_2_7, ukils);
#endif
    get_eils(par_dost_t, Par_dost, ukils);
    get_eils(par_sli_t, Par_sli, ukils);
    get_eils(par_JV_z_t, Par_jv_z, ukils);
#ifndef _WITHOUT_PER
    get_eils(par_per_t, Par_per, ukils);
#endif
    get_eils(par_com_t, upkPar_com, ukils);
    get_eils(par_target_t, upkPar_target, ukils);
    get_eils(par_com_t, fkp4Par_com, ukils);
    get_eils(par_po_t, upkPar_po, ukils);
    get_eils(par_to_t, upkPar_to, ukils);
#ifndef _WITHOUT_FK
    get_eils(par_fk_t, Par_fk, ukils);
    get_eils(par_fk_t, upkPar_fk, ukils);
#endif

    memset(SD_ob, 0, sizeof (sd_ob_t));
    strncpy(SD_ob->comp_date, __DATE__, sizeof (SD_ob->comp_date));
    strncpy(SD_ob->comp_time, __TIME__, sizeof (SD_ob->comp_time));
    SD_ob->cbk_i16.PS = 1;
#ifndef _WITHOUT_FVI
    SD_ob->cbk_i23.Pi19 = I19_ABSENT;
#endif
    memset(SD, 0, sizeof (sd_t));

    globals->sost_obr = INIsobr;
    GLOBALS_P_INI(globals->R1s, R1);
    GLOBALS_P_INI(globals->R1u, upkR1);
    R1->n_r = 0;
    memset(R1->fr_n_r, 0, sizeof (R1->fr_n_r));
    upkR1->n_r = 0;
    memset(upkR1->fr_n_r, 0, sizeof (upkR1->fr_n_r));

#ifdef _PKOOI_O2
    if (uvp_to_ctrl->mode == UVP_TO_ONO) {
        SD_ob->p_ono = 1;
	
    } else 
		if (uvp_to_ctrl->mode == UVP_TO_DNO) {
			SD_ob->p_dno = 1;
			
    } else 
		if (uvp_to_ctrl->mode == UVP_TO_KBO) {
			SD_ob->p_kbo = 1;
	   }

#endif

    SD_ob->fout_ctrl = SD->fout_ctrl = upkSD->fout_ctrl = *(fout_ctrl_t *)&uvp_ctrl->print_scale;

#if !defined _MultiCore || defined DBG_SPO_BO
  if ((uvp_to_ctrl->mode == UVP_TO_FM &&
      ((uvp_to_ctrl->uvp_ctrl->input_mode == from_FCO_film)
#ifndef _MultiCore
        || (uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)
#endif
        ))
#ifdef _PKOOI_O2
        || (uvp_to_ctrl->mode == UVP_TO_ABO)
#endif
       ) {

#ifndef _MultiCore
	short frame_type = 8;
    SD->Tip_inf = CalcFCOattr(&uvp_ctrl->both_cam, uvp_ctrl->Film_dir, uvp_ctrl->Film_dir_u,
        uvp_ctrl->s1_fileinfo, &uvp_ctrl->tinf_u, &uvp_ctrl->s2, &uvp_ctrl->s2_u, &frame_type);
#ifdef _PKOOI_O1
    if (uvp_ctrl->s2 && strstr(uvp_ctrl->s2, ".i15") != NULL)
        uvp_to_ctrl->uvp_ctrl->input_mode = from_IK15_film;
    else if (SD->Tip_inf == NONE_TINF) {
        printf("Error: none any kadr in %s\n", uvp_ctrl->Film_dir);
        return (-1);
    }
#endif
#else
    SD->Tip_inf = SPK_TINF;
    uvp_ctrl->tinf_u = UPK_TINF;
#endif

    uvp_ctrl->tinf = SD->Tip_inf;

  if (uvp_to_ctrl->mode == UVP_TO_FM
#ifdef _PKOOI_O1
      && ((uvp_to_ctrl->uvp_ctrl->input_mode == from_FCO_film) || (uvp_ctrl->input_mode == from_R1_H_film))
#endif
      ) {
    if ((uvp_ctrl->FCOupr = (FCOupr_t *) malloc( sizeof (FCOupr_t))) == NULL) {
        perror("Error: malloc FCOupr");
        return (-2);
    }

    InitFCOupr(uvp_ctrl->both_cam, uvp_ctrl->nk1, uvp_ctrl->numk4inp, uvp_ctrl->Film_dir, SD->Tip_inf,
                uvp_ctrl->Film_dir_u, uvp_ctrl->tinf_u, (uvp_ctrl->Dcim_dir)? uvp_ctrl->Dcim_dir: uvp_ctrl->Film_dir, uvp_ctrl->FCOupr);
    if (uvp_ctrl->FCOupr->nkadrs == 0) {
        printf("Error: none kadr %d in %s\n", uvp_ctrl->FCOupr->nk1, uvp_ctrl->Film_dir);
        return (-3);
    }
#ifndef _MultiCore
    SD_ob->bukvaFU = uvp_ctrl->FCOupr->bukvaFU;
  } else {
    SD_ob->bukvaFU = 'e';
#endif
  }

  } else {
#ifdef _PKOOI_O2
    if (SD_ob->p_dno)
		SD->Tip_inf = (uvp_ctrl->both_cam)? uvp_ctrl->tinf_u: uvp_ctrl->tinf;
    else
#endif
    SD->Tip_inf = uvp_ctrl->tinf;
  }
#else
    SD->Tip_inf = uvp_ctrl->tinf;
#endif

    //SD_ob->Nka = 1; // Номер КА должен браться из МРЗ или буфера обмена.

    /* Установка счетчика кадров */
    SD_ob->Nk = uvp_ctrl->nk1;
    Form_str_Nk(SD_ob);
    memcpy(SD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));

    strncpy(SD->name_ext, "", sizeof (SD->name_ext));


#ifndef _PAR_KA_BD
    init_par(SD->Tip_inf, FPO_par, Par_com, Par_target, Par_to, Par_po, Par_op, Par_ngc, Par_gospr,
#ifdef _PKOOI_O2
        Par_op_XKO_26, Par_gospr_2_7,
#endif
        Par_jv_z, Par_dost, Par_sli
#ifndef _WITHOUT_FK
        ,Par_fk
#endif
#ifndef _WITHOUT_PER
        ,Par_per
#endif
        );

	memcpy(Par_com_spk,FPO_par->com_spk_obj,sizeof (par_com_t));
#ifdef _PKOOI_O2
    if ((uvp_to_ctrl->mode == UVP_TO_KBO) || (uvp_to_ctrl->mode == UVP_TO_FM))
        Par_to->LOC_MAX_U10 = 0;

    if (uvp_to_ctrl->mode == UVP_TO_DNO)
        memcpy(upkPar_com, FPO_par->com_spk_obj, sizeof (par_com_t));
#endif

#ifdef _BAO_PI2
    SD->Nx_cen_sh = Par_com_spk_obj.Nx_cen;
    SD->Ny_cen_sh = Par_com_spk_obj.Ny_cen;
    SD->d_alfa_sh = Par_com_spk_obj.d_alfa;
    SD->d_beta_sh = Par_com_spk_obj.d_beta;
#endif

    if (uvp_ctrl->both_cam
#ifdef _PKOOI_O2
         && !SD_ob->p_dno
#endif
         ) {
        /* Установки обработки ШПК дублируем для УПК */
        memcpy(upkSD, SD, sizeof (sd_t));

        upkSD->Tip_inf = uvp_ctrl->tinf_u;

        strncpy(upkSD->name_ext, "_2", sizeof (upkSD->name_ext));
        init_par_tip(upkSD->Tip_inf, FPO_par,
            upkPar_com, upkPar_target, upkPar_to, upkPar_po
#ifndef _WITHOUT_FK
            ,upkPar_fk
#endif
        );
#ifdef _PKOOI_O2
        if ((uvp_to_ctrl->mode == UVP_TO_KBO) || (uvp_to_ctrl->mode == UVP_TO_FM))
            upkPar_to->LOC_MAX_U10 = 0;
#endif
    }
    memcpy(fkp4Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));

#endif

#ifndef _MultiCore
    if (SD_ob->fout_ctrl.OUT_UVP) {
        Print_Buf_zna4_sob(SD_ob->Nk, &SD_ob->Buf_zna4_sob, 1);
        Print_i18(NULL, 0, &SD_ob->diagn_i18, 1);
    }
#endif

#ifndef _PAR_KA_BD
#if !defined _MultiCore || defined DBG_SPO_BO
    if (SD_ob->fout_ctrl.OUT_UVP) {
        Print_Par(SD_ob, SD, Par_po, Par_to, Par_com, Par_ngc, uvp_ctrl->Film_dir, uvp_ctrl->Dcim_dir);
        if (uvp_ctrl->both_cam)
            Print_Par(SD_ob, upkSD, upkPar_po, upkPar_to, upkPar_com, Par_ngc, uvp_ctrl->Film_dir_u, uvp_ctrl->Dcim_dir_u);
    }
#endif
#endif

    GLOBALS_P_INI(globals->SD_ob, SD_ob);

#ifdef _MultiCore
    /* Отладочная переменная */
    globals->Pasp_k_so = &SD->Pasp_k_prev;
    globals->M_VIX = M_VIX;
#endif

#if defined PKOOI_O2 && !defined _SPO_KOY
    /* Имитация обработки по прерывнию по 5-секундной метке */
    if (uvp_to_ctrl->mode != UVP_TO_FM)
        UVP_to_proc_kadr(uvp_to_ctrl);
#endif

    return 0;
}

void
BeforeKadrActionsTO(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    UVP_CTRL_t *uvp_ctrl = uvp_to_ctrl->uvp_ctrl;
    uvp_glob_t *globals = uvp_to_ctrl->globals;
    int                 mode = uvp_to_ctrl->mode;
    int                 i;
    piel_t              *ukils = globals->ukils;
    int                 bugs;
    int                 N_fr_max;
    get_eils(sd_ob_t, SD_ob, ukils);
    get_eils(sd_t, SD, ukils);
    get_eils(R1_t, R1, ukils);
    get_eils(H_t, H, ukils);
    get_eils(par_po_t, Par_po, ukils);
    get_eils(par_com_t, Par_com, ukils);
    get_eils(sd_t, upkSD, ukils);
    get_eils(R1_t, upkR1, ukils);
    get_eils(H_t, upkH, ukils);
    get_eils(par_po_t, upkPar_po, ukils);
    get_eils(par_com_t, upkPar_com, ukils);
    get_eils(buf_sli_t, BUF_SLI, ukils);
    get_eils(b2sli_t, b2sli, ukils);
    get_eils(b2i01_t, b2i01, ukils);
    get_eils(sis_bao_v_t, SIS_BAO_V, ukils);
    get_eils(par_target_t, Par_target, ukils);
    get_eils(par_target_t, upkPar_target, ukils);
    get_eils(par_to_t, upkPar_to, ukils);
#ifndef _PKOOI_O2
    get_eils(par_to_t, Par_to, ukils);
    get_eils(par_op_t, Par_op, ukils);
    get_eils(par_ngc_t, Par_ngc, ukils);
    get_eils(par_gospr_t, Par_gospr, ukils);
    get_eils(par_dost_t, Par_dost, ukils);
    get_eils(par_sli_t, Par_sli, ukils);
    get_eils(par_JV_z_t, Par_jv_z, ukils);
#ifndef _WITHOUT_PER
    get_eils(par_per_t, Par_per, ukils);
    get_eils(Q_per_t, Q_per, ukils);
#endif
    get_eils(par_com_t, fkp4Par_com, ukils);
#else
	get_eils(par_gospr_2_7_t, Par_gospr_2_7, ukils);
 	get_eils(par_op_XKO_26_t, Par_op_XKO_26, ukils);
#endif
#ifndef _WITHOUT_FK
    get_eils(par_fk_t, Par_fk, ukils);
    get_eils(short, X_f, ukils);
    get_eils(short, Y_f, ukils);
    get_eils(par_fk_t, upkPar_fk, ukils);
    get_eils(short, upkX_f, ukils);
    get_eils(short, upkY_f, ukils);
#endif
#ifdef _PKOOI_CIM
    buf_o1_cim_t         *buf_o1_cim;
#endif
#ifdef _PKOOI_O2
    get_eils(buf_bao_v_t, BUF_BAO_V, ukils);
    get_eils(KJV_t, KJV, ukils);
    get_eils(KJV_t, KJV_N, ukils);
    get_eils(BCO_t, BCO, ukils);
    get_eils(Cat_Bprit_t, CAT_Bprit, ukils);
    get_eils(Cat_Bprit_t, upkCAT_Bprit, ukils);
    MRZ_t *MRZ;
    MCPP_t *MCPP;
    buf_upr_UPK_t *buf_upr_UPK;
    unsigned int res;
    int stop = 0;
    get_eils(int16_t, toX, ukils);
    R1_t *R1_l = NULL;
    H_t *H_l = NULL;
    buf_o1_ono_t         *buf_o1_ono = NULL;
    buf_o1_kbo_t         *buf_o1_kbo = NULL;
    buf_o1_dno_t         *buf_o1_dno = NULL;
    buf_o1_cim_t         *buf_o1_abo = NULL;
	p_obx_obr_t			 *p_obx = &SD_ob->MCPP.p_obx_obr;
    int p_newMRZ = 0;
#ifdef _COMP4_
   	DEF_TSTAMP();
#endif
#endif

#ifdef _PKOOI_O2
    if (mode == UVP_TO_DNO) {
        R1_l = upkR1;
        H_l = upkH;
    }

if (mode != UVP_TO_FM) {

    p_obx->p_no_buf = !uvp_to_ctrl->p_buf_o1_o2;

    SD_ob->MCPP.p_k = p_obx->p_no_buf;
    if (mode != UVP_TO_ONO)
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++)
            SD_ob->MCPP.p_k &= !uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[i]->noKadr;

    memset(&SD_ob->Buf_zna4_sob, 0, sizeof (SD_ob->Buf_zna4_sob));

if (uvp_to_ctrl->p_buf_o1_o2) {
  if (mode == UVP_TO_ONO) {
    buf_o1_ono = (buf_o1_ono_t *)uvp_to_ctrl->buf_o1_o2;
	MRZ = &buf_o1_ono->MRZ;
	MCPP = &buf_o1_ono->MCPP;
	buf_upr_UPK = &buf_o1_ono->buf_upr_UPK;
	p_newMRZ = buf_o1_ono->p_newMRZ;
  } else if (mode == UVP_TO_DNO) {
    buf_o1_dno = (buf_o1_dno_t *)uvp_to_ctrl->buf_o1_o2;
	MRZ = &buf_o1_dno->MRZ;
	MCPP = &buf_o1_dno->MCPP;
	buf_upr_UPK = &buf_o1_dno->buf_upr_UPK;
	p_newMRZ = buf_o1_dno->p_newMRZ;
  } else if (mode == UVP_TO_KBO) {
    buf_o1_kbo = (buf_o1_kbo_t *)uvp_to_ctrl->buf_o1_o2;
	MRZ = &buf_o1_kbo->MRZ;
	MCPP = &buf_o1_kbo->MCPP;
	buf_upr_UPK = &buf_o1_kbo->buf_upr_UPK;
	p_newMRZ = buf_o1_kbo->p_newMRZ;
  } else if (mode == UVP_TO_ABO) {
    buf_o1_abo = (buf_o1_cim_t *)uvp_to_ctrl->buf_o1_o2;
	MRZ = &buf_o1_abo->MRZ;
	MCPP = &buf_o1_abo->MCPP;
	buf_upr_UPK = &buf_o1_abo->buf_upr_UPK;
  }
    if (MCPP->p_MRZ && p_newMRZ) {
        /* БР назначен - инициализация и обнуление накопленного */
//        memset(SD_ob, 0, sizeof (sd_ob_t));
        memcpy(&SD_ob->MRZ, MRZ, sizeof (MRZ_t));
        memcpy(&SD_ob->MCPP, MCPP, sizeof (MCPP_t));
        memset(&SD_ob->stat_obn, 0, sizeof (stat_obn_t));
        SD_ob->bukvaFU = SD_ob->MRZ.rez;
        /* СЛИ */
        BUF_SLI->sboi.pbx_sb = 0;
        /* ТО */
        SD_ob->nom_tr = 0;
        SD_ob->nom_Mtek = 0;
        SD->pbx_to = 0;
        CAT_Bprit->N_b = 0;
        if (uvp_ctrl->both_cam) {
            upkSD->pbx_to = 0;
            upkCAT_Bprit->N_b = 0;
        }
        /* НГЦ */
        SD_ob->pbx_stat = 0;
        SD_ob->rm = 0;
        BCO->Nbco = 0;
        /* ЯВ */
        SD_ob->count_nk_cel2 = 0;
        BUF_BAO_V->Nsis_b = 0;
        KJV->Ntr = 0;
        KJV_N->Ntr = 0;
#ifndef _WITHOUT_PER
        memset(Q_per, 0, sizeof(Q_per_t));
#endif
        /* ПО */
#ifdef KBO_2D_SO
      if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK)
#endif
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++)
            uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[i]->globals->BM_data->pbx_po = 0;
#ifdef KBO_2D_SO
      if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && uvp_ctrl->pSO_UPK)
#endif
        if (uvp_ctrl->both_cam) {
            for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++)
                uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[i]->globals->BM_data->pbx_po = 0;
        }
    }
	p_obx->p_no_MRZ = !SD_ob->MCPP.p_MRZ;

	memcpy(&SD_ob->buf_upr_UPK_p2, &SD_ob->buf_upr_UPK_p,  sizeof (buf_upr_UPK_t));
	memcpy(&SD_ob->buf_upr_UPK_p, &SD_ob->buf_upr_UPK,  sizeof (buf_upr_UPK_t));
	memcpy(&SD_ob->buf_upr_UPK, buf_upr_UPK,  sizeof (buf_upr_UPK_t));

    /* Для основного канала используем результаты ПО СПО-БО из ИК-15 */
  if (mode == UVP_TO_ONO) {
//	SD_ob->p_zap_ono = (buf_o1_ono->p_form && buf_o1_ono->MCPP.p_MRZ)  ? 1 : 0;

	SD_ob->Nk = buf_o1_ono->Nk;
	proc_Tk(SD_ob, buf_o1_ono->Tk/* + 2 * dT_k */);
	Form_str_Nk(SD_ob);
    memcpy(SD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
    memcpy(&SD_ob->K_pr_sb, &buf_o1_ono->K_pr_sb, sizeof (k_pr_sb_t));
    memcpy(R1, &buf_o1_ono->par_k_obr[0].R1, sizeof (R1_t));
    memcpy(&SD->P_sb_to, &buf_o1_ono->par_k_obr[0].Psb_to, sizeof (pr_sboi_to_t));
	memcpy(&SD->bij, &buf_o1_ono->bij_s, sizeof (koef_reg_t) * 3);
	if (uvp_ctrl->both_cam && !(buf_o1_ono->MRZ.p_fr && buf_o1_ono->MRZ.Rezh == A2_bsi)) {
        memcpy(upkSD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
        memcpy(upkR1, &buf_o1_ono->par_k_obr[1].R1, sizeof (R1_t));
        memcpy(&upkSD->P_sb_to, &buf_o1_ono->par_k_obr[1].Psb_to, sizeof (pr_sboi_to_t));
        memcpy(&upkSD->bij, &buf_o1_ono->bij_u, sizeof (koef_reg_t) * 3);
    }
    memcpy(b2sli, &buf_o1_ono->b2sli, sizeof (b2sli_t));
    //memcpy(SIS_BAO_V, &buf_o1_ono->SIS_BAO_V, sizeof (sis_bao_v_t));
	p_obx->p_no_buf = !buf_o1_ono->p_form;

    if (SD_ob->MCPP.p_MRZ && uvp_ctrl->both_cam) {
        SD_ob->p_izm_rastrUPK = 0;
        if ((SD_ob->MRZ.p_fr || buf_o1_ono->par_BSI[1].p_fr) && upkSD->Tip_inf != FKP4_TINF) {
            upkSD->Tip_inf = FKP4_TINF;
            SD_ob->p_izm_rastrUPK = 1;
//        } else if (!buf_o1_ono->par_BSI[1].p_fr && upkSD->Tip_inf != UPK_TINF) {
//            SD_ob->p_izm_rastrUPK = 1;
//            upkSD->Tip_inf = UPK_TINF;
        }
        if (SD_ob->p_izm_rastrUPK) {
            init_par_tip(upkSD->Tip_inf, FPO_par, upkPar_com, upkPar_target,
                upkPar_to, upkPar_po
#ifndef _WITHOUT_FK
                ,upkPar_fk
#endif
            );
            upkSD->pbx_to = 0;
            printf("Reset TO to %s!\n", (upkSD->Tip_inf == FKP4_TINF)? "FKP4": "UPK");
        }
    }

	//SD_ob->p_obx_obr.p_sb_Rezh = !(buf_o1_ono->p_form && buf_o1_ono->MCPP.p_MRZ)  ? 1 : 0;

	//memcpy(SIS_BAO_V,&buf_o1_ono->SIS_BAO_V,sizeof(sis_bao_v_t));
		//-------Для перенацеливания-------------------
	Form_pr_UPK(SD_ob);
	SD_ob->p_sdvUPK = SD_ob->buf_upr_UPK_p2.p_izm[0];

	memcpy(&SD_ob->Buf_zna4_sob, &buf_o1_ono->Buf_zna4_sob, sizeof(Buf_zna4_sob_t));
	//-----------------------------------
	//if(buf_o1_ono->SIS_BAO_V.Nsis != 0)
	//{//формирование буфера сообщений о ЯВ
	//	Form_buf_baov(&buf_o1_ono->SIS_BAO_V, BUF_BAO_V/*, Par_JV*/);
	//}

	//buf_o1_ono->p_ru =
	//	(SD_ob->Tk >= SD_ob->MRZ.tn_pi && SD_ob->Tk <= SD_ob->MRZ.tk_pi && (SD_ob->MRZ.pk_ik8 || SD_ob->MRZ.pk_ik15)) ? 1 : 0;
	//buf_o1_ono->p_obr = SD_ob->p_zap_ono && buf_o1_ono->p_ru;

#ifdef _PAR_KA_BD	
	From_FPO_to_addrFPO(&buf_o1_ono->FPO_par, FPO_par);
	SD_ob->p_par_KA = 1;
#endif

  } else
	  if (mode == UVP_TO_DNO) {

    /* Для дополнительного канала используем распакованный кадр ФКП4 из ИК-15 */

//	SD_ob->p_zap_dno = (buf_o1_dno->p_form && buf_o1_dno->MCPP.p_MRZ
	//	&& (buf_o1_dno->MRZ.Rezh == A2_bsi) && buf_o1_dno->MRZ.p_fr) ? 1 : 0;
    SD_ob->Nk = buf_o1_dno->Nk;
	p_obx->p_sb_Rezh = ((SD_ob->MRZ.Rezh == A2_bsi) && SD_ob->MRZ.p_fr) ? 0 : 1;
	p_obx->p_no_buf = !buf_o1_dno->p_form;

	memcpy(b2sli, &buf_o1_dno->b2sli, sizeof(b2sli_t));
//	memcpy(M32, &buf_o1_dno->M32,sizeof(M_32_t));
//	memcpy(M33, &buf_o1_dno->M33,sizeof(M_33_t));
	proc_Tk(SD_ob, buf_o1_dno->Tk/* + 4 * dT_k*/);
//	SD_ob->Tk = buf_o1_dno->Tk - 3*dT_k;
	Form_str_Nk(SD_ob);
    memcpy(SD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
    memcpy(&SD_ob->K_pr_sb, &buf_o1_dno->K_pr_sb, sizeof (k_pr_sb_t));
    if (buf_o1_dno->par_BSI.p_fr)
        SD->Tip_inf = FKP4_TINF;
    else
        SD->Tip_inf = UPK_TINF;

    if (SD->Tip_inf == FKP4_TINF)
        /* Сохраняем кадр в одну из 3-х копий*/
#ifndef _ZLIB_
		 memcpy(toX + (SD_ob->Nk % 3) * Npix_fkp4_buf,
            &buf_o1_dno->par_k_neobr.X, Npix_fkp4_buf * sizeof (int16_t));
#else
	 {
        res = unpackNSI(FKP4_TINF, (unsigned char *)(toX + (SD_ob->Nk % 3) * Npix_fkp4_buf),
            Npix_fkp4_buf * sizeof (int16_t), &buf_o1_dno->NSI);
        SD->noKadr = (res != 0);
    }
#endif
    SD_ob->MCPP.p_k &= !SD->noKadr;
    R1_l = upkR1;
    H_l = upkH;

#ifdef _PAR_KA_BD
	From_FPO_to_addrFPO(&buf_o1_dno->FPO_par, FPO_par);
	SD_ob->p_par_KA = 1;
#endif


  } else if (mode == UVP_TO_KBO) {
    /* Для канала КВО используем все данные из ИК-15 */
//	SD_ob->p_zap_kbo = (buf_o1_kbo->p_form && buf_o1_kbo->MCPP.p_MRZ
//		&& !(buf_o1_kbo->MRZ.Rezh == A2_bsi && buf_o1_kbo->MRZ.p_fr)) ? 1 : 0;
    SD_ob->Nk = buf_o1_kbo->Nk;
	Form_str_Nk(SD_ob);
//    if (buf_o1_kbo->MRZ.P_nb)
        proc_Tk(SD_ob, buf_o1_kbo->Tk);
//    else
//        proc_Tk(SD_ob, buf_o1_kbo->Tk - 2 * dT_k);
    memcpy(SD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
//	memcpy(&SD->Pasp_k, &buf_o1_kbo->par_k_neobr[0].Pasp_k, sizeof (pasport_k_t));
	memcpy(&SD->bij, &buf_o1_kbo->bij_s, sizeof (koef_reg_t) * 3);
    if (uvp_ctrl->both_cam) {
        memcpy(upkSD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
		 memcpy(&upkSD->bij, &buf_o1_kbo->bij_u, sizeof (koef_reg_t) * 3);
    }
    memcpy(b2sli, &buf_o1_kbo->b2sli, sizeof (b2sli_t));
   // memcpy(SIS_BAO_V, &buf_o1_kbo->SIS_BAO_V, sizeof (sis_bao_v_t));
	p_obx->p_sb_Rezh = (SD_ob->MRZ.Rezh == A2_bsi && SD_ob->MRZ.p_fr) ? 1 : 0;
	p_obx->p_no_buf = !buf_o1_kbo->p_form;
	//-------Для перенацеливания-------------------
	Form_pr_UPK(SD_ob);
	SD_ob->p_sdvUPK = SD_ob->buf_upr_UPK.p_izm[0];

#ifdef _PAR_KA_BD
	From_FPO_to_addrFPO(&buf_o1_kbo->FPO_par, FPO_par);
	SD_ob->p_par_KA = 1;
#endif

  } else if (mode == UVP_TO_ABO) {
    /* Для канала AВО используем все данные из ИК-15 */
    SD_ob->Nk = buf_o1_abo->Nk;
    Form_str_Nk(SD_ob);
    memcpy(SD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));

//    memcpy(&SD->Pasp_k, &buf_o1_abo->par_k_neobr[0].Pasp_k, sizeof (pasport_k_t));
    if (uvp_ctrl->both_cam) {
        memcpy(upkSD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));

//        memcpy(&upkSD->Pasp_k, &buf_o1_abo->par_k_neobr[1].Pasp_k, sizeof (pasport_k_t));
    }
    memcpy(b2sli, &buf_o1_abo->b2sli, sizeof (b2sli_t));
    memcpy(SIS_BAO_V, &buf_o1_abo->SIS_BAO_V, sizeof (sis_bao_v_t));
 }
} // uvp_to_ctrl->p_buf_o1_o2
}
#endif /* _PKOOI_O2 */
  if (mode == UVP_TO_FM) {
#ifdef _PKOOI_CIM
    if (uvp_ctrl->input_mode == from_IK15_film ||
            (int4cimit_bo && int4cimit_bo->mode_int4cimit == rtlSPO_BO_modeI4C)) {
        if (uvp_ctrl->input_mode == from_IK15_film)
            buf_o1_cim = uvp_to_ctrl->uvp_ctrl->uvp_o1_ctrl->buf_o1_cim;
        else
            buf_o1_cim = (buf_o1_cim_t *)int4cimit_bo->buf_o1_cim;
        SD_ob->tnkUTC = buf_o1_cim->Tk;
        SD_ob->Nk = buf_o1_cim->Nk;
        Form_str_Nk(SD_ob);
        memcpy(SD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
        if (uvp_ctrl->both_cam)
            memcpy(upkSD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
	    memcpy(&SD_ob->buf_upr_UPK_p2, &SD_ob->buf_upr_UPK_p,  sizeof (buf_upr_UPK_t));
	    memcpy(&SD_ob->buf_upr_UPK_p, &SD_ob->buf_upr_UPK,  sizeof (buf_upr_UPK_t));
	    memcpy(&SD_ob->buf_upr_UPK, &buf_o1_cim->buf_upr_UPK,  sizeof (buf_upr_UPK_t));
        memcpy(&SD_ob->b2sli, &buf_o1_cim->b2sli, sizeof (b2sli_t));
        memcpy(SIS_BAO_V, &buf_o1_cim->SIS_BAO_V, sizeof (sis_bao_v_t));
    }
#endif
    if (globals->nk > 2)
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
        	if (uvp_to_ctrl->buf_so_to_s[i]->P_no_so_to)
        		continue;
			if (SD_ob->Tk_prev != uvp_to_ctrl->buf_so_to_s[i]->Tk) {
				printf("\nError: VM%d Tk(%u) differs from the TO one(%u)\n", i,
					(unsigned int)uvp_to_ctrl->buf_so_to_s[i]->Tk, (unsigned int)SD_ob->Tk_prev);
#ifndef _MultiCore
//                exit(1);
#endif
            }
        }

#if !defined _MultiCore || defined DBG_SPO_BO
    if ((uvp_ctrl->input_mode == from_FCO_film)
#ifndef _MultiCore
        || (uvp_ctrl->input_mode == from_R1_H_film)
#endif
    		)
        nach_vosst_k(SD_ob, SD, Par_com, FPO_par->com_spk_obj, &uvp_to_ctrl->globals->stop,
        	uvp_ctrl->FCOupr, 0, uvp_ctrl->Film_dir, &uvp_ctrl->s2, uvp_ctrl->Dcim_dir, NULL, NULL);
#endif

    if (uvp_ctrl->both_cam) {
        if (globals->nk > 2)
            for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            	if (uvp_to_ctrl->buf_so_to_u[i]->P_no_so_to)
            		continue;
    			if (SD_ob->Tk_prev != uvp_to_ctrl->buf_so_to_u[i]->Tk) {
    				printf("\nError: UPK VM%d Tk(%u) differs from the TO one(%u)\n", i,
    					(unsigned int)uvp_to_ctrl->buf_so_to_u[i]->Tk, (unsigned int)SD_ob->Tk_prev);
    #ifndef _MultiCore
//                    exit(1);
    #endif
                }
            }
#if !defined _MultiCore || defined DBG_SPO_BO
        if ((uvp_ctrl->input_mode == from_FCO_film)
#ifndef _MultiCore
            || (uvp_ctrl->input_mode == from_R1_H_film)
#endif
    		    )
		    nach_vosst_k(SD_ob, upkSD, upkPar_com, Par_com, &uvp_to_ctrl->globals->stop,
		    	uvp_ctrl->FCOupr, 1, uvp_ctrl->Film_dir_u, &uvp_ctrl->s2_u, uvp_ctrl->Dcim_dir_u, NULL,
#ifndef _MultiCore
			    uvp_ctrl->s1_fileinfo + 2
#else
			    NULL
#endif
			);
#endif
    }
  }
#ifdef _PKOOI_O2
//  } // uvp_to_ctrl->p_buf_o1_o2

#ifdef _PAR_KA_BD

  if(SD_ob->Nka != SD_ob->MRZ.Nka)
  {
	Init_PAR_KA_BD_TO(FPO_par, Par_sli, Par_com, upkPar_com, fkp4Par_com,
    Par_op_XKO_26, Par_gospr_2_7, Par_gospr, Par_dost, Par_ngc, Par_op,
    Par_target, upkPar_target, Par_po, upkPar_po, Par_to, upkPar_to, Par_jv_z
	,Par_per, Par_fk, upkPar_fk);

	memcpy(Par_com_spk, FPO_par->com_spk_obj, sizeof (par_com_t));

#ifdef _PKOOI_O2
    if ((mode == UVP_TO_KBO) || (mode == UVP_TO_FM))
        Par_to->LOC_MAX_U10 = 0;

    if (mode == UVP_TO_DNO)
        memcpy(upkPar_com, FPO_par->com_spk_obj, sizeof (par_com_t));

#endif

#ifdef _BAO_PI2
    SD->Nx_cen_sh = Par_com_spk_obj.Nx_cen;
    SD->Ny_cen_sh = Par_com_spk_obj.Ny_cen;
    SD->d_alfa_sh = Par_com_spk_obj.d_alfa;
    SD->d_beta_sh = Par_com_spk_obj.d_beta;
#endif

    if (uvp_ctrl->both_cam
#ifdef _PKOOI_O2
         && !SD_ob->p_dno
#endif
         ) {
  
			 upkSD->Tip_inf = uvp_ctrl->tinf_u;

        strncpy(upkSD->name_ext, "_2", sizeof (upkSD->name_ext));

#ifdef _PKOOI_O2
        if ((mode == UVP_TO_KBO) || (mode == UVP_TO_FM))
            upkPar_to->LOC_MAX_U10 = 0;
#endif
    }

	
/////печать параметров
	 if (SD_ob->fout_ctrl.OUT_UVP && SD_ob->Nk == 1)
	 {
        Print_Par(SD_ob, SD, Par_po, Par_to, Par_com, Par_ngc, uvp_ctrl->Film_dir, uvp_ctrl->Dcim_dir);
        if (uvp_ctrl->both_cam)
            Print_Par(SD_ob, upkSD, upkPar_po, upkPar_to, upkPar_com, Par_ngc, uvp_ctrl->Film_dir_u, uvp_ctrl->Dcim_dir_u);
     }
  }
#endif  /// _PAR_KA_BD

    SD_ob->Nka = SD_ob->MRZ.Nka;

  if (mode == UVP_TO_KBO || mode == UVP_TO_ONO)
	FormBufSIS(mode, SD_ob->Tk, uvp_to_ctrl->buf_o1_o2, SIS_BAO_V);
#endif

#ifndef _MultiCore
    /* Предкадровая очистка буфера значимых событий */
  //  memset(&SD_ob->Buf_zna4_sob, 0, sizeof (SD_ob->Buf_zna4_sob));
#endif

#ifndef _PKOOI_O2

  if (SD_ob->p_buf_cbk_i10) {
#ifndef _MultiCore
	Ctrl_nastr_par(SD_ob);
#endif

	if (SD_ob->p_cbk_i10) {
	    Set_nastr_par_so(&SD_ob->cbk_i10,
	    	FPO_par->po_spk_obj, FPO_par->po_upk_obj, FPO_par->po_fkp4_obj,
	    	FPO_par->com_spk_obj, FPO_par->com_upk_obj, FPO_par->com_fkp4_obj);
		Set_nastr_par(&SD_ob->cbk_i10,
			FPO_par->to_spk_obj, FPO_par->to_upk_obj, FPO_par->to_fkp4_obj,
			FPO_par->ngc_obj, FPO_par->sli_obj, FPO_par->jv_z_obj,
			FPO_par->gospr_obj,
#ifndef _WITHOUT_FK
            FPO_par->fk_spk_obj, FPO_par->fk_upk_obj,
#endif
			FPO_par->op_obj);
	}

    Set_RotXYZ(FPO_par->com_spk_obj, FPO_par->com_upk_obj, FPO_par->com_fkp4_obj);
    memcpy(fkp4Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));

    if (SD_ob->p_cbk_i10) {
        init_par(SD->Tip_inf, FPO_par, Par_com, Par_target,
            Par_to, Par_po, Par_op, Par_ngc, Par_gospr,
#ifdef _PKOOI_O2
            Par_op_XKO_26, Par_gospr_2_7,
#endif
            Par_jv_z, Par_dost, Par_sli
#ifndef _WITHOUT_FK
            ,Par_fk
#endif
#ifndef _WITHOUT_PER
            ,Par_per
#endif
            );
        if (uvp_ctrl->both_cam)
            init_par_tip(upkSD->Tip_inf, FPO_par,
                upkPar_com, upkPar_target, upkPar_to, upkPar_po
#ifndef _WITHOUT_FK
                ,upkPar_fk
#endif
            );

    }
	printf("Info: Set_nastr_par(), p_i10_CBK %d, p_i10_0 %d, p_i10_csum %d\n",
		(int)SD_ob->Buf_zna4_sob.p_i10_CBK, (int)SD_ob->Buf_zna4_sob.p_i10_0, (int)SD_ob->Buf_zna4_sob.p_i10_csum);
  }

#endif

    if (mode == UVP_TO_FM) {
#if !defined _MultiCore || defined DBG_SPO_BO
        if ((uvp_ctrl->input_mode == from_FCO_film)
#ifndef _MultiCore
        || (uvp_ctrl->input_mode == from_R1_H_film)
#endif
    		) {
        	proc_Tk(SD_ob, kds2000(&SD->Pasp_k.T_sev));
        	InputSLI_SYS(uvp_to_ctrl);
        } else
#endif
        {
        	proc_Tk(SD_ob, SD_ob->tnkUTC);
        	memcpy(b2sli, &SD_ob->b2sli, sizeof (b2sli_t));
        	memcpy(b2i01, &SD_ob->b2i01, sizeof (b2i01_t));
#ifdef _MultiCore
        	memcpy(SIS_BAO_V, &SD_ob->SIS_BAO_V, sizeof (sis_bao_v_t));
#endif
        }
#ifdef _PKOOI_O1
      if (uvp_ctrl->input_mode != from_IK15_film)
#endif
        OBR_inf_cbk(SD_ob, b2i01);
    }
        if (!SD_ob->buf_upr_UPK_p.sostSZK && globals->sost_obr != shutSZKsobr) {
        	/* За закрытыми крышками запускать только ПРА СЛИ и ФВИ */
            globals->sost_obr = shutSZKsobr;
            globals->ctrls |= CHECK_RUN;
            for (i = 0; i < globals->N_FPM; i++)
            	globals->ifpm[i].prrun_fpm = 0;
            globals->ifpm[FPM_SLI].prrun_fpm = 1;
#ifndef _WITHOUT_FVI
            if (FPM_FVI < globals->N_FPM)
                globals->ifpm[FPM_FVI].prrun_fpm = 1;
#endif
        }
        if (SD_ob->buf_upr_UPK_p.sostSZK && globals->sost_obr != openSZKsobr) {
            globals->sost_obr = openSZKsobr;
            globals->ctrls &= ~CHECK_RUN;
        }

    if ((mode == UVP_TO_FM
#ifndef _MultiCore
        && !(uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)
#endif
        )
#ifdef _PKOOI_O2
            || (mode == UVP_TO_DNO && SD->Tip_inf == FKP4_TINF && uvp_to_ctrl->R1_Hdir == NULL) ||
            mode == UVP_TO_KBO || mode == UVP_TO_ABO
#endif
            ) {
        R1->n_r = 0;
        memset(R1->fr_n_r, 0, sizeof (R1->fr_n_r));
        memset(&SD->P_sb_to, 0, sizeof (SD->P_sb_to));
		N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;
#ifdef _MultiCore
        if (uvp_to_ctrl->globals->nk > 1)
#endif
        so_to_conv(SD_ob->Tk_prev2, uvp_to_ctrl->uvp_ctrl->nvm_po, N_fr_max, Par_po, Par_com,
            &uvp_to_ctrl->buf_so_to_s[0], R1, H,
#ifdef _PKOOI_O2
	        R1_l, H_l,
#endif
#ifdef _RASTR
            SD->bij,
			SD->D3,
			Par_target,
#endif
	        &SD->P_sb_to);
        SD->P_sb_to.P_b_sli = BUF_SLI->p_no_sli;
        SD->P_sb_to.P_no_rez2 = BUF_SLI->p_no_sli;

#ifndef _WITHOUT_FK
        if (SD_ob->buf_upr_UPK_p2.sostSZK) {
        	fk_so_to_merge(uvp_to_ctrl->uvp_ctrl->nvm_po, SD_ob, SD, Par_fk,
        		&uvp_to_ctrl->buf_so_to_s[0], X_f, Y_f);
        }
#endif


      if (uvp_ctrl->both_cam && mode != UVP_TO_DNO) {
        SD_ob->p_izm_rastrUPK = 0;
        if (globals->nk > 1) {
            for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po ; i++) {
            	if (uvp_to_ctrl->buf_so_to_u[i]->P_no_so_to)
            		continue;
                SD_ob->p_izm_rastrUPK |= uvp_to_ctrl->buf_so_to_u[i]->rastrUPKizm;
            }
        }
        if (SD_ob->p_izm_rastrUPK) {
            upkSD->Tip_inf = FKP4_TINF;

            init_par_tip(upkSD->Tip_inf, FPO_par, upkPar_com, upkPar_target,
                upkPar_to, upkPar_po
#ifndef _WITHOUT_FK
                ,upkPar_fk
#endif
            );
            upkSD->pbx_to = 0;
            printf("Reset TO to FKP4!\n");
        }
		upkR1->n_r = 0;
        memset(upkR1->fr_n_r, 0, sizeof (upkR1->fr_n_r));
        memset(&upkSD->P_sb_to, 0, sizeof (upkSD->P_sb_to));
		N_fr_max = (upkSD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;
#ifdef _MultiCore
        if (globals->nk > 1)
#endif
        so_to_conv(SD_ob->Tk_prev2, uvp_to_ctrl->uvp_ctrl->nvm_po, N_fr_max, upkPar_po, upkPar_com,
            &uvp_to_ctrl->buf_so_to_u[0], upkR1, upkH,
#ifdef _PKOOI_O2
	        NULL, NULL,
#endif
#ifdef _RASTR
            upkSD->bij,
			upkSD->D3,
			upkPar_target,
#endif
	        &upkSD->P_sb_to);
        upkSD->P_sb_to.P_b_sli = BUF_SLI->p_no_sli;
        upkSD->P_sb_to.P_no_rez2 = BUF_SLI->p_no_sli;

#ifndef _WITHOUT_FK
		if (SD_ob->buf_upr_UPK_p2.sostSZK) {
			fk_so_to_merge(uvp_to_ctrl->uvp_ctrl->nvm_po, SD_ob, upkSD, upkPar_fk,
				&uvp_to_ctrl->buf_so_to_u[0], upkX_f, upkY_f);
		}
#endif
      }
#ifndef _MultiCore
    } else if ((mode == UVP_TO_FM && (uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film))) {
        Form_R_file(Par_po, uvp_to_ctrl->R1_Hdir, R1, H, &SD->P_sb_to, SD->bij, SD->str_Nk, &uvp_to_ctrl->globals->stop);
        if (uvp_to_ctrl->globals->stop)
            return;

        if (uvp_ctrl->both_cam) {
            Form_R_file(upkPar_po, uvp_to_ctrl->R1_Hdir_u, upkR1, upkH, &upkSD->P_sb_to, upkSD->bij, upkSD->str_Nk, &uvp_to_ctrl->globals->stop);
            if (uvp_to_ctrl->globals->stop)
                return;
        }
#endif
#ifdef _PKOOI_O2
    } else if (mode == UVP_TO_DNO) {
        if (SD->Tip_inf != FKP4_TINF) {
            R1->n_r = 0;
            R1_l->n_r = 0;
        } else if (uvp_to_ctrl->R1_Hdir != NULL) {
            Form_R_file(Par_po, "./R1_inp", R1, H, &SD->P_sb_to, SD->bij, SD->str_Nk, &stop);
            Form_R_file(Par_po, "./R1_l_inp", R1_l, H_l, NULL, NULL, SD->str_Nk, &stop);
            if (stop)
                exit(1);
        }
#endif
    }

    if (R1->n_r > 0) {
		bugs = R1_check_order(R1, R1->n_r);
		if (bugs) {
			printf("Error: %d out of order bugs for R1\n", bugs);
		}
    }
#ifdef _PKOOI_O2
    if (mode == UVP_TO_DNO) {
        bugs = R1_check_order(R1_l, R1_l->n_r);
        if (bugs) {
            printf("Error: %d out of order bugs for R1_l\n", bugs);
        }
    }
#endif

    if (SD_ob->Tk_prev > 1 && (SD_ob->Tk - SD_ob->Tk_prev) > 5.0) {
        /* Потеря кадра ? */
        printf("TO: warning, kadr %d, dTk=%d, at least 1 kadr lost!\n",
            SD_ob->Nk, (int)(SD_ob->Tk - SD_ob->Tk_prev));
    }

    RT_SECS(uvp_to_ctrl->globals->tnk) =(uint32_t)SD_ob->Tk;
    RT_USEC(uvp_to_ctrl->globals->tnk) =(uint32_t)((SD_ob->Tk -
       RT_SECS(uvp_to_ctrl->globals->tnk)) * 1000000);

#if defined _FK_BAO && !defined _MultiCore
    if (uvp_to_ctrl->globals->sostSZK && !SD_ob->buf_upr_UPK.sostSZK) {
        /* Очистка признаков печати при закрытии SZK */
        SD_ob->pFKB_S = 0;
        SD_ob->pFKB_U = 0;
    }
#endif

    uvp_to_ctrl->globals->sostSZK = SD_ob->buf_upr_UPK.sostSZK;

#ifndef _MultiCore
    if (SD->Tip_inf == FKP4_TINF) {
        Form_R_file_fr("./R1_out_fr", R1, SD->str_Nk);
    }

    Form_R_file(NULL, "./R1_out", R1, H, &SD->P_sb_to, SD->bij, SD->str_Nk, NULL);
    if (uvp_ctrl->both_cam)
		Form_R_file(NULL, "./R1_out_2", upkR1, upkH, &upkSD->P_sb_to, upkSD->bij, upkSD->str_Nk, NULL);
#endif
#ifdef _PKOOI_O2
    if (mode == UVP_TO_DNO) {
        Form_R_file_fr("./R1_l_out_fr", R1_l, SD->str_Nk);
		Form_R_file(NULL, "./R1_l_out", R1_l, H_l, NULL, NULL, SD->str_Nk, NULL);
    }

    if (uvp_to_ctrl->p_buf_o1_o2 && mode == UVP_TO_KBO &&
            !SD_ob->MRZ.P_nb) { //работа с бортом
        /* Для контроля ТО используется результат первичной обработки СПО-БО */
		memcpy(uvp_to_ctrl->globals_kbo->R1s, R1, sizeof(R1_t));
		memcpy(uvp_to_ctrl->globals_kbo->R1u, upkR1, sizeof(R1_t));
		memcpy(R1, &buf_o1_kbo->par_k_obr[0].R1, sizeof(R1_t));
		memcpy(upkR1, &buf_o1_kbo->par_k_obr[1].R1, sizeof(R1_t));
    }
#endif

}

#if defined _FK_BAO && !defined _PKOOI_O2
void
IniActionsFKB(uvp_glob_t *globals, FK_BAO_CameraEnumType eFK_BAO)
{
    piel_t              *ukils = globals->ukils;
    get_eils(FK_BAO_ParOtUVP_StruType, UVP_StruPtr, ukils);
    get_eils(unsigned short, KadrShortPtr, ukils);
    get_eils(unsigned char, SbFrPtr, ukils);
    get_eils(par_target_t, MaskStruPtr, ukils);

    UVP_StruPtr->ParPeredan = 0;
    UVP_StruPtr->PriznakCamerEn = eFK_BAO;

    if (eFK_BAO == eFK_BAO_SHPK)
        memcpy(MaskStruPtr, FPO_par->target_spk_obj, sizeof (par_target_t));
    else
        memcpy(MaskStruPtr, FPO_par->target_upk_obj, sizeof (par_target_t));

    memset(SbFrPtr, 0, Ny_max);

    globals->KadrShortPtr = KadrShortPtr;
    globals->SbFrPtr = SbFrPtr;
    globals->UVP_StruPtr = UVP_StruPtr;
    globals->FK_BAOvyp = 0;
    memset(&globals->UVP_Stru, 0, sizeof (globals->UVP_Stru));
}

void
Get_par_fk_bao(uvp_glob_t *globals, buf_cbk_fk_bao_t **buf_cbk_fk_bao,
    double *Tk, FK_BAO_UVP_NastrParStruType *NastrPar, int *ParPeredan,
    FK_BAO_CameraEnumType PriznakCamerEn)
{
    piel_t              *ukils = globals->ukils;
    get_eils(Desc_BM_PO_t, BM_data, ukils);

    *buf_cbk_fk_bao = &BM_data->buf_to_so.buf_cbk_fk_bao;

    *Tk = BM_data->Tk;

    *ParPeredan = BM_data->p_i10;

    if (*ParPeredan) {
        if (PriznakCamerEn == eFK_BAO_SHPK) {
            memcpy(NastrPar, &((par_IN_t *)&BM_data->cbk_i10)->FK_BAO_UVP_NastrPar_S,
                sizeof (FK_BAO_UVP_SHPK_NastrParStruType));
        } else {
            memcpy(NastrPar, &((par_IN_t *)&BM_data->cbk_i10)->FK_BAO_UVP_NastrPar_U,
                sizeof (FK_BAO_UVP_UPK_NastrParStruType));
        }
    }
}

void
BeforeKadrActionsFKB(uvp_glob_t *globals, uvp_glob_t *globals_bo)
{
    double Tk = 0;
    piel_t              *ukils = globals->ukils;
    get_eils(FK_BAO_ParOtUVP_StruType, UVP_StruPtr, ukils);
    get_eils(FK_BAO_UVP_NastrParStruType, NastrPar, ukils);
    buf_cbk_fk_bao_t    *buf_cbk_fk_bao;

    UVP_StruPtr->ParPeredan = 0;

    Get_par_fk_bao(globals_bo, &buf_cbk_fk_bao,
        &Tk, NastrPar, &UVP_StruPtr->ParPeredan, UVP_StruPtr->PriznakCamerEn);

    if (UVP_StruPtr->PriznakCamerEn == eFK_BAO_SHPK) {

        if (buf_cbk_fk_bao->A1 && buf_cbk_fk_bao->p_fk_bao_tt_s)
            UVP_StruPtr->PriznakKadraEn = eFK_BAO_Tabl;
        else if (buf_cbk_fk_bao->A1 && buf_cbk_fk_bao->p_fk_bao_s)
            UVP_StruPtr->PriznakKadraEn = eFK_BAO_Temn;
        else
            UVP_StruPtr->PriznakKadraEn = eFK_BAO_Obych;
    } else {

        if (buf_cbk_fk_bao->A2 && buf_cbk_fk_bao->p_fk_bao_tt_u)
            UVP_StruPtr->PriznakKadraEn = eFK_BAO_Tabl;
        else if (buf_cbk_fk_bao->A2 && buf_cbk_fk_bao->p_fk_bao_u)
            UVP_StruPtr->PriznakKadraEn = eFK_BAO_Temn;
        else
            UVP_StruPtr->PriznakKadraEn = eFK_BAO_Obych;
    }

    RT_SECS(globals->tnk) =(uint32_t)Tk;
    RT_USEC(globals->tnk) =(uint32_t)((Tk - RT_SECS(globals->tnk)) * 1000000);
}

void
AfterKadrActionsFKB(uvp_glob_t *globals)
{
    piel_t              *ukils = globals->ukils;
    get_eils(FK_BAO_ParOtUVP_StruType, UVP_StruPtr, ukils);

    if (UVP_StruPtr->SostFK.FK_Vypolnen && !globals->FK_BAOvyp) {
        globals->FK_BAOvyp = 1;
        memcpy(&globals->UVP_Stru, UVP_StruPtr, sizeof (globals->UVP_Stru));
        PrintRezFK_BAO(UVP_StruPtr);
    }
}

#endif /* _FK_BAO */

#ifdef _PKOOI_O2
void
BeforeKadrActionsKBO(uvp_glob_t *globals, buf_o1_kbo_t *in_buf_o1_kbo,
                    uvp_glob_t *globals_po, uvp_glob_t *globals_bo)
{
    piel_t              *ukils = globals->ukils;
	piel_t              *ukils_bo = globals_po->ukils;
    get_eils(sd_o2_kbo_t, kboSD, ukils);
	get_eils(sd_ob_t, SD_ob, ukils_bo);
    get_eils(buf_o1_kbo_t, buf_o1_kbo_in, ukils);
    get_eils(M_32_t, kboM32, ukils);
    get_eils(M_33_t, kboM33, ukils);

    memcpy(buf_o1_kbo_in, in_buf_o1_kbo, sizeof (buf_o1_kbo_t));

    kboSD->Nk = buf_o1_kbo_in->Nk;
    kboSD->Tk = buf_o1_kbo_in->Tk;
	kboSD->p_obx_obr = SD_ob->MCPP.p_obx_obr;
	kboSD->p_sis_s = SD_ob->to_str_jv_s.Nsis_b;
	kboSD->p_sis_u = SD_ob->to_str_jv_u.Nsis_b;
	kboSD->p_upk = ((buf_o1_kbo_in->MRZ.Rezh == A1_bsi) || (buf_o1_kbo_in->MRZ.Rezh == A4_bsi && buf_o1_kbo_in->MRZ.p_fr)) ? 0 : 1;
	kboSD->p_ob_ctrl  = !buf_o1_kbo_in->MCPP.Pb;
	kboSD->Rezh = buf_o1_kbo_in->MRZ.Rezh;

    memcpy(kboM32, globals_bo->M32, sizeof (M_32_t));
    memcpy(kboM33, globals_bo->M33, sizeof (M_33_t));

    RT_SECS(globals->tnk) =(uint32_t)kboSD->Tk;
    RT_USEC(globals->tnk) =(uint32_t)((kboSD->Tk -
       RT_SECS(globals->tnk)) * 1000000);
}

void
AfterKadrActionsKBO(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    piel_t              *ukils = uvp_to_ctrl->globals_kbo->ukils;
    get_eils(sd_o2_kbo_t, kboSD, ukils);
    buf_kbo_obz_t *buf_kbo_obz = (buf_kbo_obz_t *)uvp_to_ctrl->buf_o2_obz;

	memcpy(&buf_kbo_obz->Res_ctrl_kbo, &kboSD->Res_ctrl_kbo, sizeof(res_ctrl_kbo_t));

}
#endif

#ifdef _PKOOI_O1
/*
 * Сохранение буфера результатов некоторого комплекса обработки
 * в файле с именем вида 'filmXX_YY/b_CCCC.bin', где
 *    XX   - код комплекса обработки (O1, KBO, DNO, ONO, O2, O3),
 *    YY   - код комплекса потребителя (KBO, DNO, ONO, O2, O3),
 *    CCCC - 4 цифры номера кадра.
 */
void
Save_ooi_buf(int create_film_dirs, char *key_syms1, char *key_syms2,
	int Nk, void *Buf, int SizeBuf)
{
    char fname[256];
    FILE *f;

    (void) snprintf(fname, sizeof (fname) - 1, "film%s_%s/b_%.4d.bin", key_syms1, key_syms2, Nk);
    if ((f = fopen(fname, "wb")) == NULL) {
		if (create_film_dirs) {
			(void) snprintf(fname, sizeof (fname) - 1, "./film%s_%s", key_syms1, key_syms2);
			CHK_MK_DIR(fname, "Output film");
		}
		(void) snprintf(fname, sizeof (fname) - 1, "film%s_%s/b_%.4d.bin", key_syms1, key_syms2, Nk);
		if ((f = fopen(fname, "wb")) == NULL)
			return;
	}

    fwrite(Buf, sizeof (char), SizeBuf, f);
	fclose(f);
}

void
Read_ooi_buf(char *films_dir, char *key_syms1, char *key_syms2, int Nk, void *Buf, int SizeBuf, int *stop)
{
    char fname[256];
    FILE *f;
    size_t rsz;
    long fsz;

    (void) snprintf(fname, sizeof (fname) - 1, "%s/film%s_%s/b_%.4d.bin",
        films_dir, key_syms1, key_syms2, Nk);

    *stop = 0;
    if ((f = fopen(fname, "rb")) != NULL) {
        fseek(f, 0, SEEK_END);
        fsz = ftell(f);
        if (fsz != SizeBuf) {
            printf("Error in Read_ooi_buf: %s fsz (%d) != SizeBuf (%d)\n",
                fname, (int)fsz, SizeBuf);
            *stop = 1;
        } else {
            fseek(f, 0, SEEK_SET);
            rsz = fread(Buf, sizeof (char), SizeBuf, f);
        }
        fclose(f);
    } else {
        printf("Read_ooi_buf: %s not opened!\n", fname);
        *stop = 1;
    }
}
#endif

void
AfterKadrActionsTO(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    piel_t              *ukils = uvp_to_ctrl->globals->ukils;
    get_eils(sd_ob_t, SD_ob, ukils);
    get_eils(sd_t, SD, ukils);
    get_eils(buf_sli_t, BUF_SLI, ukils);
    get_eils(R1_t, R1, ukils);
    get_eils(Cat_tr_t, CAT_tr, ukils);
    get_eils(Mb_t, Mb, ukils);
    get_eils(R1_t, upkR1, ukils);
    get_eils(M_32_t, M32, ukils);
    get_eils(M_33_t, M33, ukils);
    get_eils(sd_t, upkSD, ukils);
	get_eils(Cat_B_t, CAT_B, ukils);
    get_eils(Cat_tr_t, upkCAT_tr, ukils);
    get_eils(Cat_B_t, upkCAT_B, ukils);
    get_eils(Cat_B_t, CAT_B_ob, ukils);
#ifndef _MultiCore
    get_eils(par_com_t, Par_com, ukils);
    get_eils(par_ngc_t, Par_ngc, ukils);
    get_eils(K1M_t, K1M, ukils);
#if defined _PKOOI_O2 || defined _PKOOI_CIK
    get_eils(b2sli_t, b2sli, ukils);
#endif
#ifdef _PKOOI_CIK
    get_eils(sis_bao_v_t, SIS_BAO_V, ukils);
#endif
    get_eils(H_t, H, ukils);
    get_eils(U10_t, U10, ukils);
	get_eils(Cat_B_pix_t, CAT_B_pix, ukils);
    get_eils(d_pr_t, D_pr, ukils);
    get_eils(par_com_t, upkPar_com, ukils);
    get_eils(H_t, upkH, ukils);
    get_eils(U10_t, upkU10, ukils);
    get_eils(Cat_B_pix_t, upkCAT_B_pix, ukils);
#ifndef _WITHOUT_FVI
    get_eils(M_VIX_t, M_VIX, ukils);
#endif
#endif
#ifdef _PKOOI_O2
    buf_kbo_obz_t *buf_kbo_obz;
    int p_ru;
#endif
    int i;

    if (uvp_to_ctrl->globals->sostSZK) {
#ifndef _MultiCore
        Print_H(SD, H, Par_com->par_kadr.Nzo, Par_com->par_kadr.Nzs);

        Print_sr_SDV(SD, Par_com);

        if (SD->Tip_inf != FKP4_TINF)
            Print_allU10(SD, Par_com, U10, 0);

        Print_CAT_B_ml(SD_ob, SD, CAT_B, CAT_B_pix);

        if (uvp_to_ctrl->uvp_ctrl->both_cam) {
            Print_H(upkSD, upkH, upkPar_com->par_kadr.Nzo, upkPar_com->par_kadr.Nzs);
            Print_sr_SDV(upkSD, upkPar_com);
            if (upkSD->Tip_inf != FKP4_TINF)
                Print_allU10(upkSD, upkPar_com, upkU10, 0);
            Print_CAT_B_ml(SD_ob, upkSD, upkCAT_B, upkCAT_B_pix);
        }
		if (CAT_B_ob->N_b != 0) {
			Print_CAT_B_ml_ob(SD_ob, CAT_B_ob);
			D_pr->Ncat_b = 0;
		}

        Print_Mb_new(SD_ob, Mb);

        Print_K1M(SD, Par_com->par_kadr.Nzo * Par_com->par_kadr.Nzs, Par_ngc->K12, K1M);
#ifdef DBG_SPO_BO
        Print_Buf_zna4_sob(SD_ob->Nk, &SD_ob->Buf_zna4_sob, 0);
        Print_i16(SD_ob, FPO_par->com_upk_obj);
#endif
#endif
        if (BUF_SLI->p_no_sli) {
            printf("Note: p_no_sli, P %d, OR %d, SM %d\n",
                BUF_SLI->zp_p, BUF_SLI->zp_or, BUF_SLI->zp_sm);
        }

        stat_M32(&SD_ob->stat_obn, M32);
        collect_M32(M32, uvp_to_ctrl->globals->buf_m32);

        stat_M33(&SD_ob->stat_obn, M33);
        if (M33->attr.Ncel)
            Print_M33(SD_ob, M33, uvp_to_ctrl->globals->numk_m33++);
    }

#ifndef _MultiCore
    if (uvp_to_ctrl->buf_to_ot) {
        /* Подготовка данных для отображения в GUI клиенте */
        Form_buf_to_ot(uvp_to_ctrl->buf_to_ot, uvp_to_ctrl->uvp_ctrl->both_cam,
            SD_ob, SD->Tip_inf, upkSD->Tip_inf,
	        U10, upkU10, CAT_tr, upkCAT_tr,
#ifdef _PKOOI_O2
	        (SD_ob->p_dno)? CAT_B:
#endif
            CAT_B_ob, Mb, M32, M33, D_pr, 0, 0);
#ifdef _PKOOI_O2
        Save_ooi_buf(uvp_to_ctrl->uvp_ctrl->create_film_dirs,
        	uvp_to_ctrl->globals->key_name, "OT", SD_ob->Nk,
            (char *)uvp_to_ctrl->buf_to_ot, sizeof (buf_to_ot_t)
#ifdef KBO_PIX_OT
            + sizeof(NSI_t)
#endif
            );
#endif
        Save_ot_data(uvp_to_ctrl->globals->key_name, uvp_to_ctrl->buf_to_ot);
#ifdef KBO_PIX_OT
    	if (uvp_to_ctrl->mode == UVP_TO_KBO && uvp_to_ctrl->buf_o1_o2) {
    		memcpy(uvp_to_ctrl->buf_to_ot + 1, &(((buf_o1_kbo_t *)(uvp_to_ctrl->buf_o1_o2))->NSI), sizeof(NSI_t));
    	}
#endif
    }
#endif

#ifndef _MultiCore
    if (SD_ob->fout_ctrl.OUT_UVP)
        Print_i18(&SD_ob->cbk_i18, SD_ob->Nk, &SD_ob->diagn_i18, 0);
#endif
#ifdef _PKOOI_O2
  if (uvp_to_ctrl->mode != UVP_TO_ONO) {
#endif
    /*
     * Подготовка данных для выдачи параметров селекции в ВМ СО
     * (необходимость в заданном режиме ТО определяется числом nvm_po)
     */
    for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
        Form_buf_to_so(SD_ob, SD, uvp_to_ctrl->buf_to_so_s[i], i + 1, Mb);
        uvp_to_ctrl->buf_to_so_s[i]->p_no_sli = BUF_SLI->p_no_sli;
		uvp_to_ctrl->buf_to_so_s[i]->Tip_inf = SD->Tip_inf;
    }
    if (uvp_to_ctrl->uvp_ctrl->both_cam)
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            Form_buf_to_so(SD_ob, upkSD, uvp_to_ctrl->buf_to_so_u[i], i + 1 + 0x4, Mb);
            uvp_to_ctrl->buf_to_so_u[i]->p_no_sli = BUF_SLI->p_no_sli;
            uvp_to_ctrl->buf_to_so_u[i]->Tip_inf = upkSD->Tip_inf;
        }
    /* "Гашение" признака актуальности данных И10 */
#ifndef _PKOOI_O2
    if (SD_ob->p_cbk_i10) {
        SD_ob->p_cbk_i10 = 0;
    }
#endif
#ifdef _PKOOI_O2
  }

 	p_ru = 	(SD_ob->Tk >= SD_ob->MRZ.tn_pi && SD_ob->Tk <= SD_ob->MRZ.tk_pi && (SD_ob->MRZ.pk_ik8 || SD_ob->MRZ.pk_ik15)) ? 1 : 0;

    /* Подготовка данных для выдачи результатов основного канала ПКООИ-О2 в УО2 */
    if (uvp_to_ctrl->mode == UVP_TO_ONO) {
        Form_Buf_ono_obz(p_ru, SD_ob, (buf_ono_obz_t *)uvp_to_ctrl->buf_o2_obz,
            M32, M33, U10, upkU10, CAT_B,  upkCAT_B, CAT_B_pix, upkCAT_B_pix, uvp_to_ctrl->buf_to_ot);
    }

    if (uvp_to_ctrl->mode == UVP_TO_DNO) {
        Form_Buf_dno_obz(p_ru, SD_ob, (buf_dno_obz_t *)uvp_to_ctrl->buf_o2_obz, U10,
            CAT_B, CAT_B_pix, uvp_to_ctrl->buf_to_ot);
    }

    /* Подготовка данных для выдачи результатов канала ПКООИ-О2, ан.борт., в УО2 */
    if (uvp_to_ctrl->mode == UVP_TO_KBO) {
        buf_kbo_obz = (buf_kbo_obz_t *)uvp_to_ctrl->buf_o2_obz;
        buf_kbo_obz->Nk = SD_ob->Nk;
        buf_kbo_obz->Tk = SD_ob->Tk;
//        buf_kbo_obz->Par_tek_k = uvp_to_ctrl->buf_o1_ono->Par_tek_k;

        Form_cat_otm4ngc(U10, &buf_kbo_obz->ngcU10);
        Form_cat_otm_ot(upkU10, &buf_kbo_obz->otU10_u);
        memcpy(&buf_kbo_obz->Cat_okr, &uvp_to_ctrl->buf_to_ot->Cat_okr, sizeof (Cat_okr_t));
        memcpy(&buf_kbo_obz->Cat_okr_u, &uvp_to_ctrl->buf_to_ot->Cat_okr_u, sizeof (Cat_okr_t));

		memcpy(&buf_kbo_obz->M32, M32, sizeof (M_32_t));
		memcpy(&buf_kbo_obz->M33, M33, sizeof (M_33_t));
		memcpy(&buf_kbo_obz->MCPP, &SD_ob->MCPP, sizeof(MCPP_t));
		memcpy(&buf_kbo_obz->Buf_zna4_sob, &SD_ob->Buf_zna4_sob, sizeof(Buf_zna4_sob_t));

	    memcpy(&buf_kbo_obz->b2sli, b2sli, sizeof (b2sli_t));

		//Print_R1_ONO(R1,SD_ob->Nk,0);

	    buf_kbo_obz->p_obr = SD_ob->p_zap_kbo && p_ru;

        AfterKadrActionsKBO(uvp_to_ctrl);

		buf_kbo_obz->zna4_sob_kbo.p_mrz = SD_ob->MCPP.p_MRZ;
		buf_kbo_obz->zna4_sob_kbo.p_bort = !SD_ob->MRZ.P_nb;
		if(SD_ob->MRZ.P_zad > 1)
			buf_kbo_obz->zna4_sob_kbo.p_zap_obr = 1;
		else
			buf_kbo_obz->zna4_sob_kbo.p_sn_obr = 1;
		buf_kbo_obz->zna4_sob_kbo.Rezh = SD_ob->MRZ.Rezh;
		buf_kbo_obz->zna4_sob_kbo.p_kbo = SD_ob->p_zap_kbo;
		buf_kbo_obz->zna4_sob_kbo.Tk = SD_ob->Tk;

		if((buf_kbo_obz->Res_ctrl_kbo.p_spo == -1) && (buf_kbo_obz->Res_ctrl_kbo.p_upo == -1))
			buf_kbo_obz->zna4_sob_kbo.p_sb_PO = -1;
		else
		{
			if((buf_kbo_obz->Res_ctrl_kbo.p_spo == 0) || (buf_kbo_obz->Res_ctrl_kbo.p_upo == 0))
				buf_kbo_obz->zna4_sob_kbo.p_sb_PO = 0;
			else
				buf_kbo_obz->zna4_sob_kbo.p_sb_PO = 1;
		}

		if(buf_kbo_obz->Res_ctrl_kbo.Pkto_s == -1)
			buf_kbo_obz->zna4_sob_kbo.p_sb_TO = -1;
		else
			if(buf_kbo_obz->Res_ctrl_kbo.Pkto_s == 0)
				buf_kbo_obz->zna4_sob_kbo.p_sb_TO = 0;
			else
				buf_kbo_obz->zna4_sob_kbo.p_sb_TO = 1;

		if(buf_kbo_obz->Res_ctrl_kbo.Pkop_s == -1)
			buf_kbo_obz->zna4_sob_kbo.p_sb_OP = -1;
		else
			if(buf_kbo_obz->Res_ctrl_kbo.Pkop_s == 0)
				buf_kbo_obz->zna4_sob_kbo.p_sb_OP = 0;
			else
				buf_kbo_obz->zna4_sob_kbo.p_sb_OP = 1;

		buf_kbo_obz->zna4_sob_kbo.p_no_sli = buf_kbo_obz->Buf_zna4_sob.p_no_sli;
		buf_kbo_obz->zna4_sob_kbo.p_prop_s = buf_kbo_obz->Buf_zna4_sob.p_no_kadr_0;
		buf_kbo_obz->zna4_sob_kbo.p_prop_u = buf_kbo_obz->Buf_zna4_sob.p_no_kadr_1;
		buf_kbo_obz->zna4_sob_kbo.p_no_R1_s = (R1->n_r == 0);
		buf_kbo_obz->zna4_sob_kbo.p_no_R1_u = (upkR1->n_r == 0);
		buf_kbo_obz->zna4_sob_kbo.p_m32 = buf_kbo_obz->Buf_zna4_sob.p_M32;
		buf_kbo_obz->zna4_sob_kbo.p_m33 = buf_kbo_obz->Buf_zna4_sob.p_M33;
		buf_kbo_obz->zna4_sob_kbo.p_par_KA = SD_ob->p_par_KA;

    }

  if (uvp_to_ctrl->mode != UVP_TO_FM)
    Save_ooi_buf(uvp_to_ctrl->uvp_ctrl->create_film_dirs,
        (uvp_to_ctrl->mode == UVP_TO_KBO)?
            uvp_to_ctrl->globals_kbo->key_name: uvp_to_ctrl->globals->key_name,
        "O2", SD_ob->Nk,
        uvp_to_ctrl->buf_o2_obz, uvp_to_ctrl->sizeOf_o2_obz);
#endif

#ifndef _MultiCore
#ifndef _WITHOUT_FVI
    if (uvp_to_ctrl->mode == UVP_TO_FM && SD->fout_ctrl.M_VIX_file)
        Save2file(SD_ob->Nk, "./FVI/", "kdr0000.bin", (char *)M_VIX, sizeof (M_VIX_t));
#endif
#endif

#if 0 //def _PKOOI_CIK
#ifndef _WITHOUT_FVI
    if (uvp_to_ctrl->mode == UVP_TO_FM) {
        if (uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl) {
            Form_Buf_cik(SD_ob, M_VIX, b2sli, SIS_BAO_V,
                uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr,
                uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr,
                uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[0]->tinf == FKP4_TINF,
                uvp_to_ctrl->buf_abo_cik);
        } else {
            memcpy(&uvp_to_ctrl->buf_abo_cik->M_VIX, M_VIX, sizeof (M_VIX_t));
        }
    }
#endif
#endif

    printf("Kadr %s n_r %d, N_tr %d/%d/%d, N_b %d, N_b_ob %d:"
        " Od(c2/bo)/Gr(lt)/Sgr(lt) %d(%d/%d)/%d(%d)/%d(%d)\n",
        SD->str_Nk, R1->n_r,
        CAT_tr->N_tr, CAT_tr->N_tr_s, SD->lost_tr.cur_cnt,
        CAT_B->N_b, CAT_B_ob->N_b,
        SD_ob->stat_obn.num_od, SD_ob->stat_obn.num_c2, SD_ob->stat_obn.num_c2bao, SD_ob->stat_obn.num_gr,
        SD_ob->stat_obn.num_lgr, SD_ob->stat_obn.sum_gr, SD_ob->stat_obn.sum_lgr);
    if (uvp_to_ctrl->uvp_ctrl->both_cam) {
        printf(" UPK %s n_r %d, N_tr %d/%d/%d, N_b %d\n",
            upkSD->str_Nk, upkR1->n_r,
            upkCAT_tr->N_tr, upkCAT_tr->N_tr_s, upkSD->lost_tr.cur_cnt,
            upkCAT_B->N_b);
    }

#ifndef _MultiCore
    if (uvp_to_ctrl->mode == UVP_TO_FM && (uvp_to_ctrl->uvp_ctrl->input_mode == from_FCO_film ||
            (uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film))) {
#endif
        SD_ob->Nk++;
        Form_str_Nk(SD_ob);
        memcpy(SD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
        if (uvp_to_ctrl->uvp_ctrl->both_cam)
            memcpy(upkSD->str_Nk, SD_ob->str_Nk, sizeof (SD_ob->str_Nk));
#ifndef _MultiCore
    }
#endif

#ifdef _PKOOI_O2
    if (uvp_to_ctrl->p_buf_o1_o2) {
        uvp_to_ctrl->p_buf_o1_o2 = 0;
    }
#endif

#ifdef _PKOOI_O2
	Form_zna4_sob_obr_PKOOI(SD_ob, SD, BUF_SLI, M32, M33);
#endif
}

#if 0
int
Prep_data_TO(UVP_CTRL_t *uvp_ctrl)
{
	 UVP_TO_CTRL_t *uvp_to_ctrl = uvp_ctrl->uvp_to_ctrl;
	 uvp_glob_t *globals = uvp_to_ctrl->globals;
	 piel_t              *ukils = uvp_to_ctrl->globals->ukils;
	 buf_o1_dno_t		 *buf_o1_dno;
	 buf_o1_ono_t		 *buf_o1_ono;
	 buf_o1_kbo_t		 *buf_o1_kbo;

	int p_zap;
	get_eils(sd_ob_t,SD_ob,ukils);

	if (uvp_to_ctrl->mode == UVP_TO_DNO)
	{
		buf_o1_dno = (buf_o1_dno_t *)uvp_to_ctrl->buf_o1_o2;

		p_zap = ((buf_o1_dno->p_dno == SD_ob->p_dno) && buf_o1_dno->MCPP.p_MRZ
		&& (buf_o1_dno->MRZ.Rezh == A2_bsi) && buf_o1_dno->MRZ.p_fr) ? 1 : 0;

		return p_zap;

}
	else if (uvp_to_ctrl->mode == UVP_TO_ONO)
	{
		buf_o1_ono = (buf_o1_ono_t *)uvp_to_ctrl->buf_o1_o2;

		p_zap = ((buf_o1_ono->p_ono == SD_ob->p_ono) && buf_o1_ono->MCPP.p_MRZ)  ? 1 : 0;
		return p_zap;
	}
	else if (uvp_to_ctrl->mode == UVP_TO_KBO)
	{
		buf_o1_kbo = (buf_o1_kbo_t *)uvp_to_ctrl->buf_o1_o2;

		SD_ob->p_zap_kbo = ((buf_o1_kbo->p_kbo == SD_ob->p_kbo) && buf_o1_kbo->MCPP.p_MRZ
		&& (buf_o1_kbo->MRZ.Rezh == A2_bsi || buf_o1_kbo->MRZ.Rezh == A4_bsi)) ? 1 : 0;
		return SD_ob->p_zap_kbo;
	}
	return 0;
}
#endif

#if !defined _MultiCore || defined DBG_SPO_BO

void
AfterFilmActionsTO(uvp_glob_t *globals)
{
    if (globals->buf_m32)
        doc_rez_M32(globals->buf_m32);
}

void
/* Пополнение буферов СЛИ и СисБАО */
InputSLI_SYS(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    UVP_CTRL_t *uvp_ctrl = uvp_to_ctrl->uvp_ctrl;
    uvp_glob_t *globals = uvp_to_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_ob_t, SD_ob, ukils);
    get_eils(sd_t, SD, ukils);
    get_eils(buf_sli_t, BUF_SLI, ukils);
    get_eils(b2sli_t, b2sli, ukils);
    get_eils(b2i01_t, b2i01, ukils);
    get_eils(sis_bao_v_t, SIS_BAO_V, ukils);
    double dTforward = 0;

    if (BUF_SLI->B_pr.off_p_sm == 0) {
        /* Пропуск СЛИ вплоть до текущего кадра */
        do {
            read_SLI(SD_ob->Tk - dT_k, dTforward, &BUF_SLI->B_pr, b2sli, b2i01, uvp_ctrl->FCOupr);
        } while (b2sli->nz_p || b2sli->nz_or || b2i01->nz_i01);
    }
    read_SLI(SD_ob->Tk, dTforward, &BUF_SLI->B_pr, b2sli, b2i01, uvp_ctrl->FCOupr);

    if (b2sli->nz_p == 0 || b2sli->nz_or == 0 || b2i01->nz_i01 == 0)
        printf("Warn: nz_p %d, nz_or %d, nz_i01 %d\n", b2sli->nz_p, b2sli->nz_or, b2i01->nz_i01);

    if (SD->Tip_inf == SPK_TINF)
        read_SIS(SD_ob->Tk, SIS_BAO_V, uvp_ctrl->FCOupr);
}

#endif

#ifndef _MultiCore
void
InputR1_H_FilmTO(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    UVP_CTRL_t *uvp_ctrl = uvp_to_ctrl->uvp_ctrl;
    uvp_glob_t *globals = uvp_to_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(par_com_t, Par_com, ukils);
    get_eils(par_po_t, Par_po, ukils);
    get_eils(sd_ob_t, SD_ob, ukils);
    get_eils(sd_t, SD, ukils);
    get_eils(R1_t, R1, ukils);
    get_eils(H_t, H, ukils);
    get_eils(par_com_t, upkPar_com, ukils);
    get_eils(par_po_t, upkPar_po, ukils);
    get_eils(sd_t, upkSD, ukils);
    get_eils(R1_t, upkR1, ukils);
    get_eils(H_t, upkH, ukils);
    nach_vosst_k(SD_ob, SD, Par_com, NULL, &globals->stop, uvp_ctrl->FCOupr, 0, uvp_ctrl->Film_dir, &uvp_ctrl->s2, uvp_ctrl->Dcim_dir, NULL, NULL);

    if (!globals->stop)
        Form_R_file(Par_po, uvp_to_ctrl->R1_Hdir, R1, H, &SD->P_sb_to, SD->bij, SD->str_Nk, &globals->stop);

    if (!globals->stop && uvp_ctrl->both_cam) {
        nach_vosst_k(SD_ob, upkSD, upkPar_com, Par_com, &globals->stop, uvp_ctrl->FCOupr, 1, uvp_ctrl->Film_dir_u, &uvp_ctrl->s2_u, uvp_ctrl->Dcim_dir_u, NULL,
#ifndef _MultiCore
			uvp_ctrl->s1_fileinfo + 2
#else
			NULL
#endif
            );

        if (!globals->stop)
            Form_R_file(upkPar_po, uvp_to_ctrl->R1_Hdir_u, upkR1, upkH, &upkSD->P_sb_to, upkSD->bij, upkSD->str_Nk, &globals->stop);

    }
    if (globals->stop)
        return;

    proc_Tk(SD_ob, kds2000(&SD->Pasp_k.T_sev));

    InputSLI_SYS(uvp_to_ctrl);
}
#endif

#ifdef _PKOOI_O1
int
IniActionsO1(UVP_CTRL_t *uvp_ctrl)
{
    UVP_O1_CTRL_t       *uvp_o1_ctrl = uvp_ctrl->uvp_o1_ctrl;
    uvp_glob_t          *globals = uvp_o1_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_o1_t, SD1, ukils);
    get_eils(bufMRZ_t, o1bufMRZ, ukils);
    get_eils(par_com_t, o1Par_com, ukils);
    get_eils(par_po_t, o1Par_po, ukils);
    get_eils(par_com_t, upk_o1Par_com, ukils);
    get_eils(par_po_t, upk_o1Par_po, ukils);
    get_eils(par_IK15_t, Par_IK15, ukils);
    get_eils(par_IK8_t, Par_IK8, ukils);
#ifdef _PAR_KA_BD
	get_eils(buf_par_ka_t, BUF_Par_KA_o1, ukils);
#endif

  if (uvp_o1_ctrl->kadrs_from_files) {
    uvp_ctrl->tinf = CalcFCOattr(&uvp_ctrl->both_cam, uvp_ctrl->Film_dir, uvp_ctrl->Film_dir_u,
        uvp_ctrl->s1_fileinfo, &uvp_ctrl->tinf_u, &uvp_ctrl->s2, &uvp_ctrl->s2_u);

    if (uvp_ctrl->s2 == NULL) {
        printf("В заданном каталоге '%s' кадров фильма\n", uvp_ctrl->Film_dir);
        return -1;
    }
    if (IO_mrz(uvp_ctrl->Film_dir, &o1bufMRZ->MRZ, 0) != 0) {
        printf("В заданном фильме '%s' нет MRZ\n", uvp_ctrl->Film_dir);
        return -2;
    }

    if (strstr(uvp_ctrl->s2, ".i15") != NULL) {
        if (o1bufMRZ->MRZ.pk_ik15 != 1) {
            printf("В заданном фильме i15 '%s' bufMRZ->MRZ.pk_ik15 != 1\n", uvp_ctrl->Film_dir);
            return -3;
        }
        SD1->flagIK15 = 1;
    } else if (strstr(uvp_ctrl->s2, ".i8") != NULL) {
        if (o1bufMRZ->MRZ.pk_ik8 != 1) {
            printf("В заданном фильме i8 '%s' bufMRZ->MRZ.pk_ik8 != 1\n", uvp_ctrl->Film_dir);
            return -4;
        }
    } else {
        printf("В заданном фильме '%s' нет кадров '.i15/.i8'\n", uvp_ctrl->Film_dir);
        return -5;
    }

    uvp_o1_ctrl->uvp_ctrl->input_mode = from_IK15_film;

    o1bufMRZ->n_mrz = 1;
    IO_mrz(".", &o1bufMRZ->MRZ, 1);
    uvp_o1_ctrl->bufMRZ = o1bufMRZ;
  } else {
    uvp_ctrl->both_cam = 1;
    uvp_ctrl->tinf = SPK_TINF;
    uvp_ctrl->tinf_u = UPK_TINF;
#ifdef _PKOOI_CIM
    if (!int4cimit_bo || int4cimit_bo->mode_int4cimit == rtlO1_modeI4C) {
        if (IO_mrz("./", &o1bufMRZ->MRZ, 0) != 0) {
            printf("В рабочем каталоге нет MRZ, будет по-умолчанию\n");
            memcpy(&o1bufMRZ->MRZ, &MRZ_obj, sizeof (MRZ_t));
        }
        o1bufMRZ->n_mrz = 1;
    }
#endif
  }

#ifdef _PAR_KA_BD

#ifndef _SPO_KOY 
 	memcpy(&BUF_Par_KA_o1->MRZ, &o1bufMRZ->MRZ, sizeof(MRZ_t));
	readFPO_par_Nka(o1bufMRZ->MRZ.Nka, &BUF_Par_KA_o1->FPO_par);
	BUF_Par_KA_o1->p_form = 1;
#endif

//	From_FPO_to_addrFPO(&BUF_Par_KA_o1->FPO_par, FPO_par);

//#else
     /////////для записи пар-в в файл из текстовых данных
//	saveFPO_par_Nka(o1bufMRZ->MRZ.Nka, FPO_par);
	 /////////
#endif

    SD1->tinf = uvp_ctrl->tinf;
    SD1->tinf_u = uvp_ctrl->tinf_u;
    /* Установка счетчика кадров */
    SD1->Nk = uvp_ctrl->nk1;

    if (uvp_ctrl->tinf == SPK_TINF) {
        memcpy(o1Par_com, FPO_par->com_spk_obj, sizeof (par_com_t));
        memcpy(o1Par_po, FPO_par->po_spk_obj, sizeof (par_po_t));
    } else if (uvp_ctrl->tinf == UPK_TINF) {
        memcpy(o1Par_com, FPO_par->com_upk_obj, sizeof (par_com_t));
        memcpy(o1Par_po, FPO_par->po_upk_obj, sizeof (par_po_t));
    } else if (uvp_ctrl->tinf == FKP4_TINF) {
        memcpy(o1Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
        memcpy(o1Par_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
    }

  if (uvp_ctrl->both_cam) {
    if (uvp_ctrl->tinf_u == UPK_TINF) {
        memcpy(upk_o1Par_com, FPO_par->com_upk_obj, sizeof (par_com_t));
        memcpy(upk_o1Par_po, FPO_par->po_upk_obj, sizeof (par_po_t));
    } else if (uvp_ctrl->tinf_u == FKP4_TINF) {
        memcpy(upk_o1Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
        memcpy(upk_o1Par_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
    }
  }

    memcpy(Par_IK15, &Par_IK15_obj, sizeof (par_IK15_t));
    memcpy(Par_IK8, &Par_IK8_obj, sizeof (par_IK8_t));

	SD1->fout_ctrl = *(fout_ctrl_t *)&uvp_ctrl->print_scale;

	/* Исключение восстановления ВИ для ОНО */
	if (uvp_ctrl->uvp_to_ctrl && (uvp_ctrl->uvp_to_ctrl->mode == UVP_TO_ONO ||
            (uvp_ctrl->uvp_to_ctrl->mode == UVP_TO_DNO &&
                (uvp_ctrl->uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film))))
		SD1->whithout_vosst_bsi = 1;

    if (SD1->fout_ctrl.OUT_UVP) {
        Print_Buf_zna4_sob(SD1->Nk, NULL, 1);
        Print_i18(NULL, 0, &SD1->diagn_i18, 1);
    }

    // Имитация пропуска кадра
//    UVP_o1_proc_kadr(uvp_ctrl->uvp_o1_ctrl);

    return 0;
}

void
BeforeKadrActionsO1(UVP_O1_CTRL_t *uvp_o1_ctrl)
{
    piel_t              *ukils = uvp_o1_ctrl->globals->ukils;
    double              Tk_prev = 0, Tk = 0;
    get_eils(sd_o1_t, SD1, ukils);
    get_eils(int8_t, kadr_IK15, ukils);
	get_eils(par_com_t, o1Par_com, ukils);
    get_eils(par_po_t, o1Par_po, ukils);
    get_eils(par_com_t, upk_o1Par_com, ukils);
    get_eils(par_po_t, upk_o1Par_po, ukils);
    get_eils(par_IK15_t, Par_IK15, ukils);
    get_eils(par_IK8_t, Par_IK8, ukils);
    M_VIX_t *M_VIX;
	get_eils(bufMRZ_t, o1bufMRZ, ukils);
#ifdef _PAR_KA_BD
	get_eils(buf_par_ka_t, BUF_Par_KA_o1, ukils);
#endif
#ifdef _PM_BTO
    unsigned char *cM;
#endif
	
#ifdef _SPO_KOY
    if (uvp_o1_ctrl->bufMRZ->n_mrz != 0) {
        memcpy(&o1bufMRZ->MRZ, &uvp_o1_ctrl->bufMRZ->MRZ, sizeof (MRZ_t));
        o1bufMRZ->n_mrz = 1;
        IO_mrz(".", &o1bufMRZ->MRZ, 1);
        uvp_o1_ctrl->bufMRZ->n_mrz = 0;
    }

#ifdef _PAR_KA_BD
    if (uvp_o1_ctrl->buf_FPOpar->p_form == 1)
    {
    	memcpy(BUF_Par_KA_o1, uvp_o1_ctrl->buf_FPOpar, sizeof (buf_par_ka_t));
    	uvp_o1_ctrl->buf_FPOpar->p_form = 0;

    	printf("O27 : ******** nx = %d, ny = %d **********",
    					BUF_Par_KA_o1->FPO_par.com_spk_obj.par_kadr.nx, BUF_Par_KA_o1->FPO_par.com_spk_obj.par_kadr.ny);
    }
#endif
#endif

#ifdef _PAR_KA_BD
	if(BUF_Par_KA_o1->p_form)
	{
		memcpy(FPO_par->com_spk_obj, &BUF_Par_KA_o1->FPO_par.com_spk_obj, sizeof(par_com_t));
        memcpy(FPO_par->com_upk_obj, &BUF_Par_KA_o1->FPO_par.com_upk_obj, sizeof(par_com_t));
        memcpy(FPO_par->com_fkp4_obj, &BUF_Par_KA_o1->FPO_par.com_fkp4_obj, sizeof(par_com_t));
       
		memcpy(FPO_par->po_spk_obj, &BUF_Par_KA_o1->FPO_par.po_spk_obj, sizeof(par_po_t));
        memcpy(FPO_par->po_upk_obj, &BUF_Par_KA_o1->FPO_par.po_upk_obj, sizeof(par_po_t));
        memcpy(FPO_par->po_fkp4_obj, &BUF_Par_KA_o1->FPO_par.po_fkp4_obj, sizeof(par_po_t));

		if (uvp_o1_ctrl->uvp_ctrl->tinf == SPK_TINF) {
			 memcpy(o1Par_com, FPO_par->com_spk_obj, sizeof (par_com_t));
			memcpy(o1Par_po, FPO_par->po_spk_obj, sizeof (par_po_t));
		 } else if (uvp_o1_ctrl->uvp_ctrl->tinf == UPK_TINF) {
				memcpy(o1Par_com, FPO_par->com_upk_obj, sizeof (par_com_t));
				memcpy(o1Par_po, FPO_par->po_upk_obj, sizeof (par_po_t));
			} else if (uvp_o1_ctrl->uvp_ctrl->tinf == FKP4_TINF) {
				memcpy(o1Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
				 memcpy(o1Par_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
			}

		 if (uvp_o1_ctrl->uvp_ctrl->both_cam) {
			if (uvp_o1_ctrl->uvp_ctrl->tinf_u == UPK_TINF) {
				 memcpy(upk_o1Par_com, FPO_par->com_upk_obj, sizeof (par_com_t));
				 memcpy(upk_o1Par_po, FPO_par->po_upk_obj, sizeof (par_po_t));
				} else if (uvp_o1_ctrl->uvp_ctrl->tinf_u == FKP4_TINF) {
					 memcpy(upk_o1Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
					memcpy(upk_o1Par_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
					}
			}
		 BUF_Par_KA_o1->p_form = 0;

	}
#endif

	if (o1bufMRZ->n_mrz) {
        /* Настройки при получении МРЗ */
        if (o1bufMRZ->MRZ.pk_ik8)
            uvp_o1_ctrl->buf_ik_sz = I8_SIZE_BUF;
        else {
            uvp_o1_ctrl->buf_ik_sz = I15_SIZE_BUF;
        	if ((o1bufMRZ->MRZ.Rezh == A2_bsi || o1bufMRZ->MRZ.Rezh == A4_bsi) &&
			        o1bufMRZ->MRZ.p_fr) {
				if (uvp_o1_ctrl->uvp_ctrl->tinf_u != FKP4_TINF) {
					uvp_o1_ctrl->uvp_ctrl->tinf_u = FKP4_TINF;
					SD1->tinf_u = uvp_o1_ctrl->uvp_ctrl->tinf_u;
					memcpy(upk_o1Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
					memcpy(upk_o1Par_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
				}
        	} else {
				if (uvp_o1_ctrl->uvp_ctrl->tinf_u != UPK_TINF) {
					uvp_o1_ctrl->uvp_ctrl->tinf_u = UPK_TINF;
					SD1->tinf_u = uvp_o1_ctrl->uvp_ctrl->tinf_u;
					memcpy(upk_o1Par_com, FPO_par->com_upk_obj, sizeof (par_com_t));
					memcpy(upk_o1Par_po, FPO_par->po_upk_obj, sizeof (par_po_t));
				}
			}
        }
    }
  if (SD1->MCPP.p_MRZ && uvp_o1_ctrl->p_buf_ik) {
	  if (SD1->MRZ.pk_ik15)
	  {
		M_VIX = (M_VIX_t *)(uvp_o1_ctrl->buf_ik + Par_IK15->B + Par_IK15->Bnach_si);
#ifndef _PM_BTO
		Tk = M_VIX->Nsut * Nss + M_VIX->Tsut_mls * k10_3_1/*+ 4 * dT_k*/;
#else
        cM = (unsigned char *)M_VIX;
		Tk = (cM[2] * 256 + cM[3]) * Nss + (cM[4] * 256 + cM[5] + (cM[6] * 256 + cM[7]) * 256 * 256) * k10_3_1;
        Tk_prev = SD1->Tk;
#endif
	  }
	  else
	  {
		   M_VIX = (M_VIX_t *)(uvp_o1_ctrl->buf_ik + Par_IK8->L_str * (0 + 1) + Par_IK8->Bnach);
		   Tk = M_VIX->Nsut * Nss + M_VIX->Tsut_mls * k10_3_1;
	  }

   /* Tk_prev = RT_SECS(uvp_o1_ctrl->globals->tnk) + RT_USEC(uvp_o1_ctrl->globals->tnk) / 1000000.0;
	if (SD1->MRZ.pk_ik15)
        memcpy(&Tk, uvp_o1_ctrl->buf_ik + Par_IK15->B * 92 + IK15_PAR93_SPK_TK_BEG, sizeof (double));
    else {
        M_VIX = (M_VIX_t *)(uvp_o1_ctrl->buf_ik + Par_IK8->L_str * (0 + 1) + Par_IK8->Bnach);
        Tk = M_VIX->Nsut * Nss + M_VIX->Tsut_mls * k10_3_1;
    }*/
  }
    if (Tk_prev > 0 && (Tk - Tk_prev) > 5.0) {
        /* Потеря кадра ? */
        printf("O1: warning: kadr %d, dTk=%d, at least 1 kadr lost!\n",
            SD1->Nk, (int)(Tk - Tk_prev));
    }

    RT_SECS(uvp_o1_ctrl->globals->tnk) =(uint32_t)Tk;
    RT_USEC(uvp_o1_ctrl->globals->tnk) =(uint32_t)((Tk -
       RT_SECS(uvp_o1_ctrl->globals->tnk)) * 1000000);

    if (uvp_o1_ctrl->p_buf_ik) {
    	uvp_o1_ctrl->p_buf_ik = 0;
    	SD1->p_buf_ik = 1;
    	memcpy(kadr_IK15, uvp_o1_ctrl->buf_ik, uvp_o1_ctrl->buf_ik_sz);
    }
}

void
AfterKadrActionsO1(UVP_O1_CTRL_t *uvp_o1_ctrl)
{
    uvp_glob_t *globals = uvp_o1_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_o1_t, SD1, ukils);
    get_eils(buf_o1_ono_t, buf_o1_ono, ukils);
    get_eils(buf_o1_dno_t, buf_o1_dno, ukils);
    get_eils(buf_o1_kbo_t, buf_o1_kbo, ukils);
    get_eils(buf_o1_obz_t, buf_o1_obz, ukils);
	get_eils(short, o1X, ukils);
	get_eils(short, upk_o1X, ukils);
	get_eils(bvix_1_t, Bvix_1, ukils);
	get_eils(bvix_2_t, Bvix_2, ukils);
	get_eils(bvix_3_t, Bvix_3, ukils);

#ifdef _PKOOI_O1
    if (SD1->fout_ctrl.OUT_UVP) {
        Print_Buf_zna4_sob(SD1->Nk, &Bvix_2->Buf_zna4_sob, 0);
        Print_i18(&Bvix_3->cbk_i18, SD1->Nk, &SD1->diagn_i18, 0);
    }

    if (SD1->MRZ.pk_ik15 && !SD1->whithout_vosst_bsi) {
        SaveKadrQ10(SD1->tinf, SD1->Nk, NULL, "filmX", o1X);
        SaveKadrQ10(SD1->tinf_u, SD1->Nk, NULL, "filmX", upk_o1X);
        if ((Bvix_2->Buf_zna4_sob.sostSZK == 0) &&
                (Bvix_2->Buf_zna4_sob.bsiA1 || Bvix_2->Buf_zna4_sob.bsiA2)) {
            if (Bvix_2->Buf_zna4_sob.bsiA1) {
                CHK_MK_DIR("filmFKBAOspk", "ПК ТБВ");
                CHK_MK_DIR("filmFKBAOspk_tt", "ПК ТБВ");
                if (Bvix_2->Buf_zna4_sob.fkbaoSPK) {
                    SaveKadrQ10(SPK_TINF, SD1->Nk, NULL, "filmFKBAOspk", o1X);
                } else if (Bvix_2->Buf_zna4_sob.fkbaoSPKtt) {
                    SaveKadrQ10(SPK_TINF, SD1->Nk, NULL, "filmFKBAOspk_tt", o1X);
               }
            } else {
                CHK_MK_DIR("filmFKBAOupk", "ПК ТБВ");
                CHK_MK_DIR("filmFKBAOupk_tt", "ПК ТБВ");
                if (Bvix_2->Buf_zna4_sob.fkbaoUPK) {
                    SaveKadrQ10(UPK_TINF, SD1->Nk, NULL, "filmFKBAOupk", upk_o1X);
                } else if (Bvix_2->Buf_zna4_sob.fkbaoUPKtt) {
                    SaveKadrQ10(UPK_TINF, SD1->Nk, NULL, "filmFKBAOupk_tt", upk_o1X);
                }
            }
        }
    }

  if (SD1->MRZ.pk_ik15) {
    memcpy(uvp_o1_ctrl->buf_o1_ono, buf_o1_ono, sizeof (buf_o1_ono_t));
    Save_ooi_buf(uvp_o1_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "ONO", SD1->Nk,
        uvp_o1_ctrl->buf_o1_ono, sizeof (*uvp_o1_ctrl->buf_o1_ono));

  if (!SD1->whithout_vosst_bsi) {
   if (SD1->MRZ.p_fr && SD1->MRZ.Rezh == A2_bsi) {
    memcpy(uvp_o1_ctrl->buf_o1_dno, buf_o1_dno, sizeof (buf_o1_dno_t));
    Save_ooi_buf(uvp_o1_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "DNO", SD1->Nk,
        uvp_o1_ctrl->buf_o1_dno, sizeof (*uvp_o1_ctrl->buf_o1_dno));
   } else {
    memcpy(uvp_o1_ctrl->buf_o1_kbo, buf_o1_kbo, sizeof (buf_o1_kbo_t));
    Save_ooi_buf(uvp_o1_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "KBO", SD1->Nk,
        uvp_o1_ctrl->buf_o1_kbo, sizeof (*uvp_o1_ctrl->buf_o1_kbo));
   }
#ifdef _PKOOI_CIM
    Form_Buf_cim(Bvix_1, Bvix_2, Bvix_3, SD1, o1X, upk_o1X, uvp_o1_ctrl->buf_o1_cim);
    Save_ooi_buf(uvp_o1_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "CIM", SD1->Nk,
        uvp_o1_ctrl->buf_o1_cim, sizeof (*uvp_o1_ctrl->buf_o1_cim));
#endif
    }
  }
  if(buf_o1_obz->M32.attr.Ncel!=0)
	  collect_M32(&buf_o1_obz->M32, globals->buf_m32);

#ifdef _PKOOI_O2
  if(buf_o1_obz->M33.attr.Ncel!=0)
	  Print_M33_O1(SD1, &buf_o1_obz->M33, SD1->count_nk_cel2++);
#endif

  //Print_R1_ONO(&buf_o1_ono->par_k_obr[0].R1,SD1->Nk,0);
  //Print_R1_ONO(&buf_o1_ono->par_k_obr[1].R1,SD1->Nk,1);

    memcpy(uvp_o1_ctrl->buf_o1_obz, buf_o1_obz, sizeof (buf_o1_obz_t));
    Save_ooi_buf(uvp_o1_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "O2", SD1->Nk,
        uvp_o1_ctrl->buf_o1_obz, sizeof (*uvp_o1_ctrl->buf_o1_obz));
#endif

	if (SD1->p_buf_ik) {
        SD1->p_buf_ik = 0;
        SD1->Nk++;
    }
}

void
get_next_ik(UVP_O1_CTRL_t *uvp_o1_ctrl)
{
    uvp_glob_t          *globals = uvp_o1_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_o1_t, SD1, ukils);

    read_IK(SD1->Nk, uvp_o1_ctrl->uvp_ctrl->Film_dir, uvp_o1_ctrl->uvp_ctrl->s2,
        (unsigned char *)uvp_o1_ctrl->buf_ik, uvp_o1_ctrl->buf_ik_sz, &uvp_o1_ctrl->globals->stop);
    if (!uvp_o1_ctrl->globals->stop)
        uvp_o1_ctrl->p_buf_ik = 1;
}
#endif

#ifdef _PKOOI_O2
int
IniActionsO2(UVP_CTRL_t *uvp_ctrl)
{
    UVP_O2_CTRL_t *uvp_o2_ctrl = uvp_ctrl->uvp_o2_ctrl;
    uvp_glob_t *globals = uvp_o2_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    /*get_eils(sd_o2_t, SD2, ukils);*/
	get_eils(par_comb_IN_t, Par_comb_IN, ukils);
	get_eils(par_sli_t, o2Par_sli, ukils);
	get_eils(par_op_XKO_26_t, o2Par_op_XKO_26, ukils);
	get_eils(par_op_t, o2Par_op, ukils);
	get_eils(par_gospr_t, o2Par_gospr, ukils);
	get_eils(par_gospr_2_7_t, o2Par_gospr_2_7, ukils);
	get_eils(par_dost_t, o2Par_dost, ukils);
	get_eils(par_ngc_t, o2Par_ngc, ukils);
	get_eils(par_com_t, o2Par_com_shpk, ukils);
	get_eils(par_com_t, o2Par_com_upk, ukils);
	get_eils(par_target_t, o2Par_target, ukils);
    get_eils(sd_ob_t, o2SD, ukils);
    get_eils(bufMRZ_t, o2bufMRZ, ukils);
    get_eils(Bvx_o1_t, Bvx_o1, ukils);
    get_eils(Bvx_kbo_t, Bvx_kbo, ukils);
    get_eils(Bvx_ono_t, Bvx_ono, ukils);
    get_eils(Bvx_dno_t, Bvx_dno, ukils);
#ifdef _PAR_KA_BD
	get_eils(buf_par_ka_t, BUF_Par_KA_o2, ukils);
#endif

    Bvx_o1->n_o1 = 0;
    Bvx_kbo->n_kbo = 0;
    Bvx_ono->n_ono = 0;
    Bvx_dno->n_dno = 0;

#ifdef _SPO_KOY
    o2bufMRZ->n_mrz = 0;
#else
    if (uvp_o2_ctrl->kadrs_from_files) {
        /* Чтение МРЗ */
        if (IO_mrz(uvp_ctrl->Film_dir, &o2bufMRZ->MRZ, 0) != 0) {
            printf("В заданном фильме '%s' нет MRZ\n", uvp_ctrl->Film_dir);
            return -1;
        }
        o2bufMRZ->n_mrz = 1;
        uvp_ctrl->Nkou = o2bufMRZ->MRZ.Nkou;
    } else
        uvp_ctrl->Nkou = 1;
#endif

#ifdef _PAR_KA_BD
#ifndef _SPO_KOY

	readFPO_par_Nka(o2bufMRZ->MRZ.Nka, &BUF_Par_KA_o2->FPO_par);
	From_FPO_to_addrFPO(&BUF_Par_KA_o2->FPO_par, FPO_par);
#endif
#else
    memcpy(Par_comb_IN, &Par_comb_IN_obj, sizeof (par_comb_IN_t));
	memcpy(o2Par_op_XKO_26, FPO_par->op_XKO_26_obj, sizeof(par_op_XKO_26_t));
	memcpy(o2Par_op, FPO_par->op_obj, sizeof(par_op_t));
    memcpy(o2Par_com_shpk, FPO_par->com_spk_obj, sizeof (par_com_t));
	memcpy(o2Par_com_upk, FPO_par->com_upk_obj, sizeof (par_com_t));
	memcpy(o2Par_target, FPO_par->target_spk_obj, sizeof (par_target_t));
	memcpy(o2Par_gospr, FPO_par->gospr_obj, sizeof (par_gospr_t));
	memcpy(o2Par_gospr_2_7, FPO_par->gospr_2_7_obj, sizeof (par_gospr_2_7_t));
    memcpy(o2Par_dost, FPO_par->dost_obj, sizeof (par_dost_t));
    memcpy(o2Par_sli, FPO_par->sli_obj, sizeof (par_sli_t));
    memcpy(o2Par_ngc, FPO_par->ngc_obj, sizeof (par_ngc_t));
#endif
    memset(o2SD, 0, sizeof (sd_ob_t));
    o2SD->fout_ctrl = *(fout_ctrl_t *)&uvp_ctrl->print_scale;
    o2SD->Nkou = uvp_ctrl->Nkou;

//#ifdef _SPO_KOY
	o2SD->countWaitingMRZ = -1;
	//uvp_o2_ctrl->allMrzTaken = 0;
//#endif

    return 0;
}

void
BeforeKadrActionsO2(UVP_O2_CTRL_t *uvp_o2_ctrl)
{
    piel_t              *ukils = uvp_o2_ctrl->globals->ukils;
    double              Tk_prev, Tk;

    get_eils(sd_ob_t, o2SD, ukils);
	get_eils(b2_o1_obz_t, b2_o1_obz, ukils);
	get_eils(b2_kbo_obz_t, b2_kbo_obz, ukils);
	get_eils(b2_ono_obz_t, b2_ono_obz, ukils);
	get_eils(b2_dno_obz_t, b2_dno_obz, ukils);
    get_eils(bufMRZ_t, o2bufMRZ, ukils);
#ifdef _PAR_KA_BD
    get_eils(buf_par_ka_t, BUF_Par_KA_o2, ukils);
#endif
    MRZ_t *MRZ = NULL;

    time_t ltime;

#ifdef _SPO_KOY

    if (uvp_o2_ctrl->bufMRZ->n_mrz != 0) {
        memcpy(&o2bufMRZ->MRZ, &uvp_o2_ctrl->bufMRZ->MRZ, sizeof (MRZ_t));
        o2bufMRZ->n_mrz = 1;
        IO_mrz(".", &o2bufMRZ->MRZ, 1);
        uvp_o2_ctrl->bufMRZ->n_mrz = 0;
    }
#endif

    time(&ltime);
#ifdef LINUX
    localtime_r(&ltime, &o2SD->_Tm);
#else
    memcpy(&o2SD->_Tm, localtime(&ltime), sizeof (o2SD->_Tm));
#endif

    o2SD->typeRes = uvp_o2_ctrl->typeRes;

    if (o2SD->MCPP.p_MRZ)
        MRZ = &o2SD->MRZ;
    else if (o2bufMRZ->n_mrz)
        MRZ = &o2bufMRZ->MRZ;

    Tk_prev = o2SD->Tk;
    if (!uvp_o2_ctrl->b2_o1_obz->bst.nbuf) {
        Tk = Tk_prev + dT_k;
    } else {
        Tk = uvp_o2_ctrl->b2_o1_obz->bufs[0].Tk;
    }
	    proc_Tk(o2SD, Tk);

    if (Tk_prev > 0 && (Tk - Tk_prev) > 5.0) {
        /* Потеря кадра ? */
        printf("O2: warning: kadr %d, dTk=%d, at least 1 kadr lost!\n",
            o2SD->Nk, (int)(Tk - Tk_prev));
    }

    RT_SECS(uvp_o2_ctrl->globals->tnk) =(uint32_t)Tk;
    RT_USEC(uvp_o2_ctrl->globals->tnk) =(uint32_t)((Tk -
    RT_SECS(uvp_o2_ctrl->globals->tnk)) * 1000000);

	memcpy(b2_o1_obz, uvp_o2_ctrl->b2_o1_obz, sizeof (b2_o1_obz_t));
	if (MRZ && MRZ->pk_ik15) {
		if (!(MRZ->Rezh == A2_bsi && MRZ->p_fr)) {
			memcpy(b2_kbo_obz, uvp_o2_ctrl->b2_kbo_obz, sizeof (b2_kbo_obz_t));
			memcpy(b2_ono_obz, uvp_o2_ctrl->b2_ono_obz, sizeof (b2_ono_obz_t));
		}
		else
		{
			memcpy(b2_dno_obz, uvp_o2_ctrl->b2_dno_obz, sizeof(b2_dno_obz_t));
			memcpy(b2_ono_obz, uvp_o2_ctrl->b2_ono_obz, sizeof (b2_ono_obz_t));
		}
	}
#ifdef _SPO_KOY
#ifdef _PAR_KA_BD
	if(uvp_o2_ctrl->buf_FPOpar->p_form == 1)
	{
		memcpy(BUF_Par_KA_o2, uvp_o2_ctrl->buf_FPOpar, sizeof(buf_par_ka_t));
		uvp_o2_ctrl->buf_FPOpar->p_form = 0;
	//BUF_Par_KA_o2 = uvp_o2_ctrl->bufFPO_par;
	//printf("O27 : ******** nx = %d, ny = %d **********",
	//		uvp_o2_ctrl->bufFPO_par->FPO_par.com_spk_obj.par_kadr.nx, uvp_o2_ctrl->bufFPO_par->FPO_par.com_spk_obj.par_kadr.ny);

		printf("O27 : ******** nx = %d, ny = %d **********",
				BUF_Par_KA_o2->FPO_par.com_spk_obj.par_kadr.nx, BUF_Par_KA_o2->FPO_par.com_spk_obj.par_kadr.ny);
	}
#endif
#endif

	o2SD->Nk = uvp_o2_ctrl->globals->nk;
    if (MRZ)
        o2SD->Nka = MRZ->Nka;
    else
        o2SD->Nka = 0;
    if (uvp_o2_ctrl->b2_o1_obz->bst.nbuf) {
        o2SD->Pbort = uvp_o2_ctrl->b2_o1_obz->bufs[0].Par_tek_k.psb_bn;
        o2SD->Posn = uvp_o2_ctrl->b2_o1_obz->bufs[0].Par_tek_k.psb_on;
    } else {
        o2SD->Pbort = 0;
        o2SD->Posn = 0;
    }
    if (MRZ)
        o2SD->Pbort = !(MRZ->P_nb); // 1 - есть борт, 0 - нет
    else
        o2SD->Pbort = 0;

    if (MRZ)
	    o2SD->Posn = (MRZ->pk_ik15 == 1);
	else
		o2SD->Posn = 0;

    Form_str_Nk(o2SD);
}

void
AfterKadrActionsO2(UVP_O2_CTRL_t *uvp_o2_ctrl)
{
    uvp_glob_t *globals = uvp_o2_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_ob_t, o2SD, ukils);
   	get_eils(buf_obz_onn_t, Buf_obz_onn, ukils);
    get_eils(buf_otobrO27_t, buf_otobr27, ukils);
    get_eils(buf_to_ot_t, Buf_to_ot, ukils);
    get_eils(Cat_Bprit_t, o2spkCAT_Bprit, ukils);
    get_eils(Cat_Bprit_t, o2upkCAT_Bprit, ukils);
	get_eils(Cat_B_t, o2CAT_B, ukils);
	get_eils(U10_t, o2_spkU10, ukils);

    stat_M32(&o2SD->stat_obn, &Buf_obz_onn->M32);
    stat_M33(&o2SD->stat_obn, &Buf_obz_onn->M33);

    printf("Kadr %d N_b_prit %d/%d, Od(c2/bo)/Gr(lt)/Sgr(lt) %d(%d/%d)/%d(%d)/%d(%d)\n",
        Buf_obz_onn->Nk, o2spkCAT_Bprit->N_b, o2upkCAT_Bprit->N_b,
        o2SD->stat_obn.num_od, o2SD->stat_obn.num_c2, o2SD->stat_obn.num_c2bao, o2SD->stat_obn.num_gr,
        o2SD->stat_obn.num_lgr, o2SD->stat_obn.sum_gr, o2SD->stat_obn.sum_lgr);

	memcpy(uvp_o2_ctrl->buf_obz_onn, Buf_obz_onn, sizeof(buf_obz_onn_t));

	if (o2SD->modTypeRes)
	    uvp_o2_ctrl->typeRes = -1;

   /* Print_Mb(o2SD, o2Mb, o2b2sli);

    Print_CAT_B_ml(o2SD, o2spkCAT_B, o2spkCAT_B_pix);*/

    collect_M32(&uvp_o2_ctrl->buf_obz_onn->M32, uvp_o2_ctrl->globals->buf_m32);
    if (o2SD->MCPP.p_MRZ && (o2SD->Tk + 30 > o2SD->MRZ.tk_pi) &&
            !uvp_o2_ctrl->globals->p_out_rezM32) {
        doc_rez_M32(uvp_o2_ctrl->globals->buf_m32);
        uvp_o2_ctrl->globals->p_out_rezM32 = 1;
    }
	if (uvp_o2_ctrl->buf_obz_onn->M33.attr.Ncel!=0)
		Print_M33(o2SD, &uvp_o2_ctrl->buf_obz_onn->M33, o2SD->count_nk_cel2++);
//#ifdef _SPO_KOY
	if (o2SD->countWaitingMRZ == 1 || o2SD->countWaitingMRZ == 0)
	{
		uvp_o2_ctrl->allMrzTaken = (!o2SD->countWaitingMRZ) ? -1 : 1;
		if(uvp_o2_ctrl->allMrzTaken == -1) {
			o2SD->MCPP.p_obx_obr.p_no_MRZ = 1;
			o2SD->MCPP.p_MRZ = 0;
		}
		o2SD->countWaitingMRZ = -1;
	}
//#endif

    Save_ooi_buf(uvp_o2_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "O3", o2SD->Nk,
        uvp_o2_ctrl->buf_obz_onn, sizeof (*uvp_o2_ctrl->buf_obz_onn));

#if defined LINUX && !defined _FM_PKOOI
    /* Отображение на АРМ ГОР */
	uvp_o2_ctrl->buf_o2_kt_sz = sizeof(buf_otobrO27_t) - (sizeof(int) * 3);
    memcpy(uvp_o2_ctrl->buf_o2_kt, (char*)buf_otobr27, uvp_o2_ctrl->buf_o2_kt_sz);

#endif

#ifndef _MultiCore
    if (uvp_o2_ctrl->buf_o2_ot) {
        /* Подготовка данных для отображения в GUI клиенте */
        Form_buf_to_ot(uvp_o2_ctrl->buf_o2_ot,
            uvp_o2_ctrl->uvp_ctrl->both_cam,
            o2SD, SPK_TINF, UPK_TINF,
	        o2_spkU10, NULL, NULL, NULL,
            o2CAT_B, &Buf_obz_onn->Mb, &Buf_obz_onn->M32, &Buf_obz_onn->M33, NULL, 0, 0);
        memcpy(&uvp_o2_ctrl->buf_o2_ot->U10_u, &Buf_to_ot->U10_u, sizeof (otm_U10_t));
        memcpy(&uvp_o2_ctrl->buf_o2_ot->Cat_okr, &Buf_to_ot->Cat_okr, sizeof (Cat_okr_t));
        memcpy(&uvp_o2_ctrl->buf_o2_ot->Cat_okr_u, &Buf_to_ot->Cat_okr_u, sizeof (Cat_okr_t));
        Save_ooi_buf(uvp_o2_ctrl->uvp_ctrl->create_film_dirs,
        	uvp_o2_ctrl->globals->key_name, "OT", o2SD->Nk,
            (char *)uvp_o2_ctrl->buf_o2_ot, sizeof (buf_to_ot_t));
    }
#endif
}
#endif

#ifdef _PKOOI_O3

#ifndef _SPO_KOY
void UVP_o3_next_kadr(char *Film_dir, char *key_name,
    BUF_OBZ_ONN_t *BOO, unsigned *nk, int *stop, double Tk);
#endif

int
IniActionsO3(UVP_CTRL_t *uvp_ctrl)
{
    UVP_O3_CTRL_t *uvp_o3_ctrl = uvp_ctrl->uvp_o3_ctrl;
    uvp_glob_t *globals = uvp_o3_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_o3_t, SD3, ukils);
	get_eils(par_dost_t, o3Par_dost, ukils);
    get_eils(par_op_t, o3Par_op, ukils);
    get_eils(par_gospr_2_7_t, o3Par_gospr_2_7, ukils);
    get_eils(par_ob_IUN_t, par_ob_IUN, ukils);
    get_eils(bufMRZ_t, bufMRZ, ukils);
    get_eils(M32u_t, M32u, ukils);
    get_eils(M33u_t, M33u, ukils);
    get_eils(All_zna4_sob_t, All_zna4_sob, ukils);

    GLOBALS_P_INI(globals->M32u, M32u);
    GLOBALS_P_INI(globals->M33u, M33u);
    GLOBALS_P_INI(globals->All_zna4_sob, All_zna4_sob);

    memset(SD3, 0, sizeof (sd_ob_t));

#ifndef _PAR_KA_BD
	memcpy(o3Par_op, FPO_par->op_obj, sizeof (par_op_t));
	memcpy(o3Par_dost, FPO_par->dost_obj, sizeof (par_dost_t));
	memcpy(o3Par_gospr_2_7, FPO_par->gospr_2_7_obj, sizeof (par_gospr_2_7_t));
	memcpy(par_ob_IUN, FPO_par->ob_IUN_obj, sizeof (par_ob_IUN_t));

#endif
    memset(uvp_o3_ctrl->BUF_OBZ_ONN, 0, sizeof (BUF_OBZ_ONN_t) * Napr_max);

#ifdef _SPO_KOY
    bufMRZ->n_mrz = 0;
#else
    if (uvp_o3_ctrl->kadrs_from_files) {
        /* Чтение МРЗ */
        if (IO_mrz(uvp_ctrl->Film_dir, &bufMRZ->MRZ, 0) != 0) {
            printf("В заданном фильме '%s' нет MRZ\n", uvp_ctrl->Film_dir);
            return -1;
        }
        if (bufMRZ->MRZ.Nkou >= Napr_max) {
            printf("В заданном фильме '%s' bufMRZ->MRZ.Nkou(%d) >= Napr_max(%d)\n",
                uvp_ctrl->Film_dir, bufMRZ->MRZ.Nkou, Napr_max);
            return -2;
        }
        bufMRZ->n_mrz = 1;
        uvp_o3_ctrl->Nkou = bufMRZ->MRZ.Nkou;

        uvp_o3_ctrl->nk = uvp_ctrl->nk1;
        uvp_o3_ctrl->Tk = bufMRZ->MRZ.tn_pi;

        /* пропуск кадров не из интервала РУ */
        do {
            UVP_o3_next_kadr(uvp_o3_ctrl->uvp_ctrl->Film_dir, uvp_o3_ctrl->globals->key_name,
                &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1],
                &uvp_o3_ctrl->nk, &uvp_o3_ctrl->globals->stop, uvp_o3_ctrl->Tk);
            uvp_o3_ctrl->Tk += 5.0;
            if (uvp_o3_ctrl->globals->stop) {
                printf("В фильме 1-го направления '%s' нет начального кадра %d\n",
                    uvp_ctrl->Film_dir, uvp_ctrl->nk1);
                return -3;
            }
        } while ((uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].p == 0) ||
            (uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].Buf_obz_onn[0].Tk > bufMRZ->MRZ.tk_pi));
        while (uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].Buf_obz_onn[0].Tk > uvp_o3_ctrl->Tk)
            uvp_o3_ctrl->Tk += 5.0;
        uvp_o3_ctrl->nk -= uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].p;
        uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].p = 0;

#ifdef _PAR_KA_BD
		memcpy(o3Par_op, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].Buf_obz_onn->FPO_par.op_obj, sizeof (par_op_t));
		memcpy(o3Par_dost, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].Buf_obz_onn->FPO_par.dost_obj, sizeof (par_dost_t));
		memcpy(o3Par_gospr_2_7, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].Buf_obz_onn->FPO_par.gospr_2_7_obj, sizeof (par_gospr_2_7_t));
		memcpy(par_ob_IUN, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1].Buf_obz_onn->FPO_par.ob_IUN_obj, sizeof (par_ob_IUN_t));
#endif

        /* Имитация обработки по прерывнию по 5-секундной метке */
        UVP_o3_proc_kadr(uvp_o3_ctrl);

        /* МРЗ для 2-го направления, если задано */
        if (uvp_ctrl->Film_dir_u) {
            if (IO_mrz(uvp_ctrl->Film_dir_u, &bufMRZ->MRZ, 0) != 0) {
                printf("В фильме 2-го направления '%s' нет MRZ\n", uvp_ctrl->Film_dir_u);
                return -4;
            }

            if (bufMRZ->MRZ.Nkou >= Napr_max) {
                printf("В фильме 2-го направления '%s' bufMRZ->MRZ.Nkou(%d) >= Napr_max(%d)\n",
                    uvp_ctrl->Film_dir_u, bufMRZ->MRZ.Nkou, Napr_max);
                return -5;
            }
            if (uvp_o3_ctrl->Nkou == bufMRZ->MRZ.Nkou) {
                printf("В фильмах '%s' и '%s' Nkou(%d) совпадают\n",
                    uvp_ctrl->Film_dir,  uvp_ctrl->Film_dir_u, bufMRZ->MRZ.Nkou, Napr_max);
                bufMRZ->MRZ.Nkou = uvp_o3_ctrl->Nkou + 1; // Отладочное
            }
            bufMRZ->n_mrz = 1;
            uvp_o3_ctrl->Nkou_u = bufMRZ->MRZ.Nkou;

            uvp_o3_ctrl->nk_u = 0;
            uvp_o3_ctrl->Tk = max(uvp_o3_ctrl->Tk, bufMRZ->MRZ.tn_pi);

#ifdef _PAR_KA_BD
		memcpy(o3Par_op, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou_u - 1].Buf_obz_onn->FPO_par.op_obj, sizeof (par_op_t));
		memcpy(o3Par_dost, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou_u - 1].Buf_obz_onn->FPO_par.dost_obj, sizeof (par_dost_t));
		memcpy(o3Par_gospr_2_7, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou_u - 1].Buf_obz_onn->FPO_par.gospr_2_7_obj, sizeof (par_gospr_2_7_t));
		memcpy(par_ob_IUN, &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou_u - 1].Buf_obz_onn->FPO_par.ob_IUN_obj, sizeof (par_ob_IUN_t));
#endif

            /* Имитация обработки по прерывнию по 5-секундной метке */
            UVP_o3_proc_kadr(uvp_o3_ctrl);
        }
    }
#endif

    return 0;
}

void
BeforeKadrActionsO3(UVP_O3_CTRL_t *uvp_o3_ctrl)
{
    piel_t              *ukils = uvp_o3_ctrl->globals->ukils;
    double              Tk;
    int                 Nkou;
    get_eils(sd_o3_t, SD3, ukils);
    get_eils(BUF_OBZ_ONN_t, BUF_OBZ_ONN, ukils);
    get_eils(bufMRZ_t, bufMRZ, ukils);
    get_eils(Buf_syst_t, Buf_syst, ukils);
    time_t ltime;

#ifdef _SPO_KOY
    if (uvp_o3_ctrl->bufMRZ->n_mrz != 0) {
	    IO_mrz(".", &uvp_o3_ctrl->bufMRZ->MRZ, 1);
        memcpy(&bufMRZ->MRZ, &uvp_o3_ctrl->bufMRZ->MRZ, sizeof (MRZ_t));
        bufMRZ->n_mrz = 1;
        uvp_o3_ctrl->bufMRZ->n_mrz = 0;
    }
#endif
    time(&ltime);
#ifdef LINUX
    localtime_r(&ltime, &SD3->_Tm);
#else
    memcpy(&SD3->_Tm, localtime(&ltime), sizeof (SD3->_Tm));
#endif

    SD3->Ts = uvp_o3_ctrl->Tk;
    SD3->Niter = uvp_o3_ctrl->globals->nk;

    Buf_syst->typeRes = uvp_o3_ctrl->typeRes;
    Buf_syst->spT = uvp_o3_ctrl->spT;
    Buf_syst->pr_kv = uvp_o3_ctrl->pr_kvPKS_KP;
    uvp_o3_ctrl->pr_kvPKS_KP = 0;

    memcpy(BUF_OBZ_ONN, uvp_o3_ctrl->BUF_OBZ_ONN, sizeof (BUF_OBZ_ONN_t) * Napr_max);
    for (Nkou = 0; Nkou < Napr_max; Nkou++)
        uvp_o3_ctrl->BUF_OBZ_ONN[Nkou].p = 0;

    // collect_M32(&uvp_o3_ctrl->buf_obz_onn->M32, uvp_o3_ctrl->globals->buf_m32);

    Tk = SD3->Ts;

    RT_SECS(uvp_o3_ctrl->globals->tnk) =(uint32_t)Tk;
    RT_USEC(uvp_o3_ctrl->globals->tnk) =(uint32_t)((Tk -
       RT_SECS(uvp_o3_ctrl->globals->tnk)) * 1000000);
}

void
AfterKadrActionsO3(UVP_O3_CTRL_t *uvp_o3_ctrl)
{
    uvp_glob_t *globals = uvp_o3_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_o3_t, SD3, ukils);
    get_eils(Bnak_t, Bnak, ukils);
    get_eils(buf_otobrO3_t, buf_otobr3, ukils);
    get_eils(msrr_o3_t, MCPP_O3, ukils);
    get_eils(Buf_syst_t, Buf_syst, ukils);

    uvp_o3_ctrl->Nnapr_obr = Buf_syst->N;

    memcpy(uvp_o3_ctrl->Bnak, Bnak, sizeof (Bnak_t));

    Save_ooi_buf(uvp_o3_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "KSKP", globals->nk,
        uvp_o3_ctrl->Bnak, sizeof (Bnak_t));

    Save_ooi_buf(uvp_o3_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "GOR", globals->nk,
        buf_otobr3, sizeof (buf_otobrO3_t));

    uvp_o3_ctrl->MCPP_O3 = MCPP_O3;
    Save_ooi_buf(uvp_o3_ctrl->uvp_ctrl->create_film_dirs,
    	globals->key_name, "PKU", globals->nk,
    	MCPP_O3, sizeof (msrr_o3_t));

    printf("Kadr %d Od(c2/bo)/Gr(lt)/Sgr(lt) %d(%d/%d)/%d(%d)/%d(%d)\n",
        globals->nk, SD3->stat_obn.num_od,
        SD3->stat_obn.num_c2, SD3->stat_obn.num_c2bao, SD3->stat_obn.num_gr,
        SD3->stat_obn.num_lgr, SD3->stat_obn.sum_gr, SD3->stat_obn.sum_lgr);

    if (uvp_o3_ctrl->Nnapr_obr == 0)
    	uvp_o3_ctrl->Tk = 0;
#if defined LINUX && !defined _FM_PKOOI
    /* Отображение на АРМ ГОР */
	uvp_o3_ctrl->buf_o3_kt_sz = sizeof(buf_otobrO3_t) - (sizeof(int) * 7);
    memcpy(uvp_o3_ctrl->buf_o3_kt, (char*)buf_otobr3, uvp_o3_ctrl->buf_o3_kt_sz);

#endif
}
#endif

#ifndef _MultiCore

void procIZP(int Nk, char *s_dc, short *X, unsigned int num_pixs, unsigned int nx);

#ifdef RAND_MOD_FON 

unsigned int gen_seed(void)
{
    uint64_t cusec = rt_get_usec_timer();

    return (unsigned int)cusec;
}

#define FON_SKO_INI 0.75
#define FON_MO_INI 0.0

////////////////////////////////////////////////////////////////////////////////////
// ГСЧ с нормальным законом распределения
double rand_norm(double m, double s)
{
    double fran = 0.0;
    int i;

    for (i=0; i<12; i++) 
	{
		fran += ((double)rand())/RAND_MAX;
    }
    fran=fran-6.0;

    return fran*s+m; 
}
//
#endif

void
get_next_kadr(UVP_SO_CTRL_t *uvp_so_ctrl, int su)
{
    FILE                *f;
    char                name[256], nk[16];
    long                f_sz;
    char                *s1, *s2, *s_dc;
    pasport_k_t         pasp_k;
    int                 Nk = uvp_so_ctrl->buf_to_so->Nk;

    if (su == 0) {
        s1 = uvp_so_ctrl->uvp_ctrl->Film_dir;
        s2 = uvp_so_ctrl->uvp_ctrl->s2;
        s_dc = uvp_so_ctrl->uvp_ctrl->Dcim_dir;
    } else {
        s1 = uvp_so_ctrl->uvp_ctrl->Film_dir_u;
        s2 = uvp_so_ctrl->uvp_ctrl->s2_u;
        s_dc = uvp_so_ctrl->uvp_ctrl->Dcim_dir_u;
    }

   (void) sprintf(nk, "%d", Nk);
    strcpy(name, s1);
    strcat(name, "/");
    strcat(name, s2);
    memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));

    if ((f = fopen(name, "rb")) != NULL) {
        fseek(f, 0, SEEK_END);
        f_sz = ftell(f) - sizeof (pasport_k_t);

        fseek(f, 0, SEEK_SET);
        fread(&pasp_k, sizeof (char), sizeof (pasport_k_t), f);

        if (f_sz > uvp_so_ctrl->szBufKadr)
            f_sz = uvp_so_ctrl->szBufKadr;

        fread(uvp_so_ctrl->BufKadr, sizeof (char), f_sz, f);

        if (s_dc) {
            /* Задан каталог результатов выделения подыгрыша ЦИМИТ */
            procIZP(Nk, s_dc, (short *)uvp_so_ctrl->BufKadr, f_sz / (sizeof (short)), pasp_k.Coor_frag.N);
        }
        fclose(f);
#ifdef RAND_MOD_FON 
        if (uvp_so_ctrl->uvp_ctrl->pSeed) {
            int i, j, k;
            int lenX = pasp_k.Coor_frag.M * pasp_k.Coor_frag.N;
            short *X = (short *)uvp_so_ctrl->BufKadr, *endX = X + lenX;
            char *add, *end;
#ifdef RAND_MOD_FON_GIST 
            int zadd, gist[14] = {0};
#endif

            add = uvp_so_ctrl->uvp_ctrl->addSeed + uvp_so_ctrl->uvp_ctrl->shift_addSeed;
            end = uvp_so_ctrl->uvp_ctrl->addSeed + uvp_so_ctrl->uvp_ctrl->len_addSeed;
            uvp_so_ctrl->uvp_ctrl->shift_addSeed = (uvp_so_ctrl->uvp_ctrl->shift_addSeed +
                uvp_so_ctrl->uvp_ctrl->mod_addSeed) % uvp_so_ctrl->uvp_ctrl->len_addSeed;

            do {
#ifdef RAND_MOD_FON_GIST 
                gist[1]++;
                zadd = *add;
                if (abs(zadd) < 6) {
                    gist[2 * abs(zadd) + (zadd < 0)]++;
                } else {
                    gist[12 + (zadd < 0)]++;
                }
#endif
                *X += *add++;
                if (*X < 0) *X = 0;
                else if (*X > Q1) *X = Q1;
                if (add >= end)
                    add = uvp_so_ctrl->uvp_ctrl->addSeed;
            } while (++X < endX);
#ifdef RAND_MOD_FON_GIST 
            printf("Nk %d, gist rand %.4f %.4f/%.4f %.4f/%.4f %.4f/%.4f %.4f/%.4f %.4f/%.4f %.4f/%.4f\n", Nk,
                gist[0] / (float) gist[1], gist[2] / (float) gist[1], gist[3] / (float) gist[1], gist[4] / (float) gist[1], gist[5] / (float) gist[1], gist[6] / (float) gist[1], gist[7] / (float) gist[1],
                gist[8] / (float) gist[1], gist[9] / (float) gist[1], gist[10] / (float) gist[1], gist[11] / (float) gist[1], gist[12] / (float) gist[1], gist[13] / (float) gist[1]);
#endif
        }
#endif
    } else {
        uvp_so_ctrl->globals->stop = 1;
    }
}

void
UVP_Dcim_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *Dcim_dir,
    char                *Dcim_dir_u)
{
    uvp_ctrl->Dcim_dir = Dcim_dir;
    uvp_ctrl->Dcim_dir_u = Dcim_dir_u;
}
#endif

void
UVP_ctrl_init(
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
    int                 print_scale)
{
    rt_init();

    memset(uvp_ctrl, 0, sizeof (UVP_CTRL_t));
    uvp_ctrl->bso = bso;
    uvp_ctrl->vm = vm;
    uvp_ctrl->nvm_po = nvm_po;//1;
    uvp_ctrl->flog = stdout;
    uvp_ctrl->ioflog = (iolog_flag)? stdout: NULL;
    uvp_ctrl->role = role;
	uvp_ctrl->create_film_dirs = create_film_dirs;
    uvp_ctrl->print_scale = print_scale;

    uvp_ctrl->Film_dir = Film_dir;
    uvp_ctrl->Film_dir_u = Film_dir_u;

    if (Film_dir == NULL || Film_dir_u != NULL)
        uvp_ctrl->both_cam = 1;
#if defined _MultiCore || defined _SPO_KOY
    uvp_ctrl->tinf = SPK_TINF;
    if (uvp_ctrl->both_cam)
    	uvp_ctrl->tinf_u = UPK_TINF;
#endif

    uvp_ctrl->nk1 = nk1;
    uvp_ctrl->s2 = NULL;
    uvp_ctrl->s2_u = NULL;
    uvp_ctrl->Dcim_dir = NULL;
    uvp_ctrl->Dcim_dir_u = NULL;

#ifndef _PAR_KA_BD
    allFPO_par_init(FPO_par);
#else

	FPO_par_init_BD(FPO_par);

#endif

	

}

void
UVP_so_ctrl_fini(UVP_SO_CTRL_t **_uvp_so_ctrl)
{
    UVP_SO_CTRL_t       *uvp_so_ctrl = *_uvp_so_ctrl;

    if (!uvp_so_ctrl)
        return;
#ifndef _MultiCore
    if (uvp_so_ctrl->BufKadr)
        free(uvp_so_ctrl->BufKadr);
#ifndef _SPO_KOY
    if (uvp_so_ctrl->buf_ctrl)
        fini_buf_ctrl_ipio(uvp_so_ctrl->buf_ctrl, stdout);
#endif
    if (uvp_so_ctrl->buf_so_to)
        free(uvp_so_ctrl->buf_so_to);
#ifndef _SPO_KOY
    if (uvp_so_ctrl->buf_ctrl_so_to)
        fini_buf_ctrl_ipio(uvp_so_ctrl->buf_ctrl_so_to, stdout);
#endif
    if (uvp_so_ctrl->buf_to_so)
        free(uvp_so_ctrl->buf_to_so);
#ifndef _SPO_KOY
    if (uvp_so_ctrl->buf_ctrl_to_so)
        fini_buf_ctrl_ipio(uvp_so_ctrl->buf_ctrl_to_so, stdout);
#endif
#endif

    free(uvp_so_ctrl);
    *_uvp_so_ctrl = NULL;
}

int
UVP_so_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    UVP_SO_CTRL_t       **_uvp_so_ctrl,
    int                 tinf,
    int                 i_vm,
    char                *ip,
    int                 broadcast_kadr,
    char                *ip_to)
{
    UVP_SO_CTRL_t       *uvp_so_ctrl;
#if !defined _MultiCore && !defined _SPO_KOY
    BUF_CTRL_t          *pbuf_ctrl;
    int                 nport;
    int                 nport_to;
    int                 nport_to_so;
#endif
    int                 res;

    *_uvp_so_ctrl = NULL;
#ifndef STATIC_MEM_ALLOC
    if ((uvp_so_ctrl = (UVP_SO_CTRL_t *) malloc(sizeof (UVP_SO_CTRL_t))) ==
        NULL) {
        perror("malloc uvp_so_ctrl");
        goto Err_exit;
    }
    *_uvp_so_ctrl = uvp_so_ctrl;
#else
    MALLOC_ADDR(_uvp_so_ctrl, UVP_SO_CTRL_t, 1);
    uvp_so_ctrl = *_uvp_so_ctrl;
#endif
    memset(uvp_so_ctrl, 0, sizeof (UVP_SO_CTRL_t));

    uvp_so_ctrl->uvp_ctrl = uvp_ctrl;
    uvp_so_ctrl->i_vm = i_vm;
    uvp_so_ctrl->tinf = tinf;
#if !defined _MultiCore && !defined _SPO_KOY
    if (tinf == SPK_TINF) {
        nport = IPRT_PORT_GKs + i_vm;
        nport_to = IPRT_PORT_TOs + i_vm;
        nport_to_so = IPRT_PORT_MBs + i_vm;
    } else {
        nport = IPRT_PORT_GKu + i_vm;
        nport_to = IPRT_PORT_TOu + i_vm;
        nport_to_so = IPRT_PORT_MBu + i_vm;
    }
#endif

    /* Инициализация управления обработкой */
#ifndef STATIC_MEM_ALLOC
    if ((uvp_so_ctrl->globals =(uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
        perror("SO: malloc globals");
        goto Err_exit;
    }
#else
    MALLOC_0(uvp_so_ctrl->globals, uvp_glob_t, 1);
#endif
    if ((res = uvp_init_so(uvp_so_ctrl->globals))) {
        puts("SO: uvp_init_so error");
        goto Err_exit;
    }

#if defined _FK_BAO && !defined _PKOOI_O2
    if (uvp_so_ctrl->i_vm == 0) {
#ifndef STATIC_MEM_ALLOC
        if ((uvp_so_ctrl->globals_fkb = (uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
    	    printf("SO: malloc globals_fkb\n");
            goto Err_exit;
        }
#else
        MALLOC_0(uvp_so_ctrl->globals_fkb, uvp_glob_t, 1);
#endif
        res = uvp_init_fkb(uvp_so_ctrl->globals_fkb);

        if (res) {
    	    printf("SO: uvp_init_fkb error");
            goto Err_exit;
        }
        IniActionsFKB(uvp_so_ctrl->globals_fkb,
            (uvp_so_ctrl->tinf == SPK_TINF)? eFK_BAO_SHPK: eFK_BAO_UPK);
    }
#endif

#ifndef _MultiCore
    uvp_so_ctrl->szBufKadr = KADR_SIZE_BUF;
#ifndef STATIC_MEM_ALLOC
    if ((uvp_so_ctrl->BufKadr =
            (char *) malloc(uvp_so_ctrl->szBufKadr)) == NULL) {
        perror("SO: malloc buf_mem");
        goto Err_exit;
    }
#else
    MALLOC(uvp_so_ctrl->BufKadr, char, uvp_so_ctrl->szBufKadr);
#endif
    uvp_so_ctrl->n_BufKadr = 0;

    /*
     * Инициализация асинхронного процесса сетевого обмена с УИС
     */
#ifndef _SPO_KOY
    if (ip == NULL) {
        uvp_so_ctrl->kadrs_from_files = 1;
        pbuf_ctrl = NULL;
    } else if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip, nport,
            broadcast_kadr? SOCK_DGRAM: SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            SO_NUM_BUF, uvp_so_ctrl->szBufKadr,
            SO_EVENT_DELAY, uvp_so_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("SO: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_so_ctrl->buf_ctrl = pbuf_ctrl;
    uvp_so_ctrl->broadcast_kadr = broadcast_kadr;
#endif
#endif

#ifndef _MultiCore
#ifndef STATIC_MEM_ALLOC
    if ((uvp_so_ctrl->buf_so_to = (buf_so_to_t *) malloc(sizeof (buf_so_to_t))) == NULL) {
        perror("SO: malloc buf_so_to");
        goto Err_exit;
    }
#else
    MALLOC(uvp_so_ctrl->buf_so_to, buf_so_to_t, 1);
#endif
    uvp_so_ctrl->buf_so_to->P_no_so_to = 1;

    /*
     * Инициализация асинхронного процесса сетевого обмена с УТО
     * для покадровой выдачи результатов обработки (R1)
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
    if (ip_to && (pbuf_ctrl =
        init_buf_ctrl_ipio(ip_to, nport_to, SOCK_STREAM, 0,
            1, 0 /* to0from1 */,
            TO_NUM_BUF, sizeof (buf_so_to_t),
            TO_EVENT_DELAY, uvp_so_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("SO: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_so_ctrl->buf_ctrl_so_to = pbuf_ctrl;
#endif
#endif

#ifndef _MultiCore
#ifndef STATIC_MEM_ALLOC
    if ((uvp_so_ctrl->buf_to_so = (buf_to_so_t *) malloc(sizeof (buf_to_so_t))) == NULL) {
        perror("SO: malloc buf_to_so");
        goto Err_exit;
    }
#else
    MALLOC(uvp_so_ctrl->buf_to_so, buf_to_so_t, 1);
#endif

    /*
     * Инициализация асинхронного процесса сетевого обмена с УТО
     * для покадрового приема параметров селекции
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
    if (ip_to && (pbuf_ctrl =
        init_buf_ctrl_ipio(ip_to, nport_to_so, SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            MB_NUM_BUF, sizeof (buf_to_so_t),
            MB_EVENT_DELAY, uvp_so_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("SO: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_so_ctrl->buf_ctrl_to_so = pbuf_ctrl;
#endif
#endif

    IniActionsSO(0, uvp_so_ctrl);

    return 0;

Err_exit:
    UVP_so_ctrl_fini(_uvp_so_ctrl);
    return 1;
}

void
UVP_so_proc_kadr(UVP_SO_CTRL_t *uvp_so_ctrl)
{
    BeforeKadrActionsSO(uvp_so_ctrl);

#ifndef _MultiCore
    KadrDataProcessing(uvp_so_ctrl->globals);

    /* Подготовка выдачи результатов */
    AfterKadrActionsSO(uvp_so_ctrl);
#endif

#if defined _FK_BAO && !defined _PKOOI_O2
    if (uvp_so_ctrl->i_vm == 0 &&
    		uvp_so_ctrl->globals->sostSZK == 0) {
        uvp_so_ctrl->globals_fkb->nk++;

#ifndef _MultiCore
        memcpy(uvp_so_ctrl->globals_fkb->KadrShortPtr, uvp_so_ctrl->BufKadr, uvp_so_ctrl->szBufKadr);
#endif
        BeforeKadrActionsFKB(uvp_so_ctrl->globals_fkb, uvp_so_ctrl->globals);
        KadrDataProcessing(uvp_so_ctrl->globals_fkb);
        AfterKadrActionsFKB(uvp_so_ctrl->globals_fkb);
#ifndef _MultiCore
        memcpy(uvp_so_ctrl->buf_so_to->buf_FK_BAO_ParOtUVP_Stru, &uvp_so_ctrl->globals_fkb->UVP_Stru,
            sizeof (uvp_so_ctrl->buf_so_to->buf_FK_BAO_ParOtUVP_Stru));
#endif
    }
#endif

    return;
}

#if !defined _MultiCore && !defined _SPO_KOY
void
UVP_so_ctrl_kadr(
    UVP_SO_CTRL_t *uvp_so_ctrl)
{
#ifdef _BUF_CTRL
    BUF_CTRL_t          *buf_ctrl = uvp_so_ctrl->buf_ctrl;
    BUF_CTRL_t          *buf_ctrl_so_to = uvp_so_ctrl->buf_ctrl_so_to;
    int                 nokadr_count;
    int                 sizeOf_so_to;
    unsigned int        ret;
    RT_STAMP_t          nktime;
#endif
    RT_STAMP_t          rt0, rt1, dt;
    char                rt_str[10];

  //  uvp_so_ctrl->globals->nk = 0;

    while(1) {
        uvp_so_ctrl->globals->nk++;

        rt0 = rt_stamp();

        if (!uvp_so_ctrl->kadrs_from_files) {
        /*
         * Извлечение данных очередного кадра из очереди готовности
         * и инициация асинхронного приема данных следующего кадра
         */
            printf("SO %s: checking for kadr %d\n",
                onlytime(rt0, rt_str), uvp_so_ctrl->globals->nk);
#ifdef _BUF_CTRL
            nokadr_count = 0;
            do {
                sizeOf_so_to = uvp_so_ctrl->szBufKadr;

                ret = buf_io_v(buf_ctrl, uvp_so_ctrl->BufKadr,
                    &sizeOf_so_to, uvp_so_ctrl->uvp_ctrl->ioflog);

                nktime = rt_stamp();

                SET_EVENT(buf_ctrl->event);

                if (ret != 0) {
                    nokadr_count++;
                    if ((nokadr_count % 7) == 7) {
                        printf("SO %s: %d secs no data for kadr %d\n",
                            onlytime(nktime, rt_str), nokadr_count, uvp_so_ctrl->globals->nk);
                    }
                    fflush(stdout);
                    rt_sleep(1 * TIME_FACTOR);
                }
            } while(ret != 0);
            SET_EVENT(buf_ctrl->event);

            /*
             * Печать статистики процесса приема
             */
//            print_state_stat(&buf_ctrl->iprt_stst, "send IPC", stdout);
//            print_buf_ctrl_stat(buf_ctrl, stdout);

            /*
             * Прием параметров селекции,
             * берем все, что есть, и не ждем, если нет
             */
            nokadr_count = 0;
            buf_ctrl = uvp_so_ctrl->buf_ctrl_to_so;
            do {
                sizeOf_so_to = sizeof (buf_to_so_t);
                ret = buf_io_v(buf_ctrl, (char *)uvp_so_ctrl->buf_to_so,
                    &sizeOf_so_to, uvp_so_ctrl->uvp_ctrl->ioflog);
//                    stdout);

                nktime = rt_stamp();
                SET_EVENT(buf_ctrl->event);

                if (ret != 0) break;

                nokadr_count++;
            } while(ret != 0);
            if (nokadr_count == 0) {
                printf("SO, warning: buf_io_v error %d for Mb at the kadr %d\n",
                    ret, uvp_so_ctrl->globals->nk);
                memset(uvp_so_ctrl->buf_to_so, 0, sizeof (buf_to_so_t)); /* empty buffer */
            } else if (nokadr_count > 1) {
                printf("SO, warning: %d Mb data portions are lost at the kadr %d\n",
                    nokadr_count - 1, uvp_so_ctrl->globals->nk);
            }
            SET_EVENT(buf_ctrl->event);
#endif
        } else {
			//uvp_so_ctrl->buf_to_so->Nk=uvp_so_ctrl->globals->nk;
            get_next_kadr(uvp_so_ctrl, 0);
            if (uvp_so_ctrl->globals->stop)
                break;
        }


        rt1 = rt_stamp();
        dt = rt_stamp_minus(rt1, rt0);
        printf("SO %s: kadr %d waited for %d mls\n",
            onlytime(rt1, rt_str), uvp_so_ctrl->globals->nk, RT2MLS(dt));

        /*
         * Обработка кадра
         */
        UVP_so_proc_kadr(uvp_so_ctrl);

#ifdef _BUF_CTRL
        if (buf_ctrl_so_to) {
            sizeOf_so_to = sizeof (buf_so_to_t);
            ret = buf_io_v(buf_ctrl_so_to, (char *)uvp_so_ctrl->buf_so_to,
                &sizeOf_so_to, uvp_so_ctrl->uvp_ctrl->ioflog);

            if (ret) {
                puts("SO: buf_io_v error");
                exit(1);
            }

            SET_EVENT(buf_ctrl_so_to->event);
        }
#endif
        fflush(stdout);
    }
}
#endif

void
UVP_to_ctrl_fini(UVP_TO_CTRL_t **_uvp_to_ctrl)
{
    UVP_TO_CTRL_t       *uvp_to_ctrl = *_uvp_to_ctrl;
    int                 i;

    if (!uvp_to_ctrl)
        return;
#ifndef _MultiCore
    AfterFilmActionsTO(uvp_to_ctrl->globals);
#endif
    if (uvp_to_ctrl->globals)
        free(uvp_to_ctrl->globals);
    for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
#ifndef _MultiCore
        if (uvp_to_ctrl->buf_so_to_s[i]) {
            UVP_so_ctrl_fini(&uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[i]);
            free(uvp_to_ctrl->buf_so_to_s[i]);
        }
#ifndef _SPO_KOY
        if (uvp_to_ctrl->buf_ctrl_so_to_s[i])
            fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_so_to_s[i], stdout);
#endif
        if (uvp_to_ctrl->buf_to_so_s[i])
            free(uvp_to_ctrl->buf_to_so_s[i]);
#ifndef _SPO_KOY
        if (uvp_to_ctrl->buf_ctrl_to_so_s[i])
            fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_to_so_s[i], stdout);
#endif
#endif
    }
    for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
#ifndef _MultiCore
        if (uvp_to_ctrl->buf_so_to_u[i]) {
            UVP_so_ctrl_fini(&uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[i]);
            free(uvp_to_ctrl->buf_so_to_u[i]);
        }
#ifndef _SPO_KOY
        if (uvp_to_ctrl->buf_ctrl_so_to_u[i])
            fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_so_to_u[i], stdout);
#endif
        if (uvp_to_ctrl->buf_to_so_u[i])
            free(uvp_to_ctrl->buf_to_so_u[i]);
#ifndef _SPO_KOY
        if (uvp_to_ctrl->buf_ctrl_to_so_u[i])
            fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_to_so_u[i], stdout);
#endif
#endif
    }
#if !defined _MultiCore && !defined _SPO_KOY
    if (uvp_to_ctrl->buf_sli)
        free(uvp_to_ctrl->buf_sli);
    if (uvp_to_ctrl->buf_ctrl_sli)
        fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_sli, stdout);
#endif
#ifndef _MultiCore
#ifndef _SPO_KOY
    if (uvp_to_ctrl->buf_ctrl_to_ot)
        fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_to_ot, stdout);
#endif
#ifndef STATIC_MEM_ALLOC
    if (uvp_to_ctrl->buf_to_ot)
        free(uvp_to_ctrl->buf_to_ot);
#endif
#endif

#ifdef _PKOOI_O2
    if (uvp_to_ctrl->buf_o1_o2)
        free(uvp_to_ctrl->buf_o1_o2);
#ifndef _SPO_KOY
    if (uvp_to_ctrl->buf_ctrl_o1_o2)
        fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_o1_o2, stdout);
#endif

    if (uvp_to_ctrl->buf_o2_obz)
        free(uvp_to_ctrl->buf_o2_obz);
#ifndef _SPO_KOY
    if (uvp_to_ctrl->buf_ctrl_o2_obz)
        fini_buf_ctrl_ipio(uvp_to_ctrl->buf_ctrl_o2_obz, stdout);
#endif
#endif

#ifdef _PKOOI_CIK
    if (uvp_to_ctrl->buf_abo_cik)
        free(uvp_to_ctrl->buf_abo_cik);
#endif

    free(uvp_to_ctrl);
    *_uvp_to_ctrl = NULL;
}

int
UVP_to_ctrl_init(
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
    )
{
    UVP_TO_CTRL_t       *uvp_to_ctrl = NULL;
#ifndef _MultiCore
#ifndef _SPO_KOY
    BUF_CTRL_t          *pbuf_ctrl;
    int                 base_nport_to;
    int                 base_nport_to_so;
#endif
    int                 so_ctrl_flag = 1;
#endif
#ifdef _PKOOI_O2
    int                 sizeOf_o1_o2 = 0;
    int                 sizeOf_o2_obz = 0;
#ifndef _SPO_KOY
    int                 nport_o1_o2;
    int                 nport_o2_obz;
    int                 nbuf_o2_obz;
    int                 delay_o2_obz;
#endif
#endif
    int                 i;
    int                 res;
    size_t              sz;

    if (!(mode > 0 && mode <= UVP_TO_NUM)) {
        printf("TO: !(mode > 0 && mode <= UVP_TO_NUM\n");
        goto Err_exit;
    }

#ifndef STATIC_MEM_ALLOC
    if ((uvp_to_ctrl = (UVP_TO_CTRL_t *) malloc(sizeof (UVP_TO_CTRL_t))) ==
            NULL) {
    	printf("TO: malloc uvp_to_ctrl\n");
        goto Err_exit;
    }
    uvp_ctrl->uvp_to_ctrl = uvp_to_ctrl;
#else
    MALLOC(uvp_ctrl->uvp_to_ctrl, UVP_TO_CTRL_t, 1);
    uvp_to_ctrl = uvp_ctrl->uvp_to_ctrl;
#endif
    memset(uvp_to_ctrl, 0, sizeof (UVP_TO_CTRL_t));

    uvp_to_ctrl->uvp_ctrl = uvp_ctrl;
    uvp_to_ctrl->mode = mode;

    /* Инициализация управления обработкой */

#ifndef STATIC_MEM_ALLOC
    if ((uvp_to_ctrl->globals = (uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
    	printf("TO: malloc globals\n");
        goto Err_exit;
    }
#else
    MALLOC_0(uvp_to_ctrl->globals, uvp_glob_t, 1);
#endif

#ifdef _PKOOI_O2
  if (mode == UVP_TO_ONO) {
    res = uvp_init_ono(uvp_to_ctrl->globals);
  } else if (mode == UVP_TO_DNO) {
    res = uvp_init_dno(uvp_to_ctrl->globals);
#ifdef KBO_2D_SO
  } else if (mode == UVP_TO_KBO && uvp_ctrl->pSO_UPK) {
    res = 0;
#endif
  } else
#endif
    res = uvp_init_to(uvp_to_ctrl->globals);

    if (res) {
    	printf("TO: uvp_init_to error");
        goto Err_exit;
    }

    if (uvp_to_ctrl->uvp_ctrl->Film_dir)
        /* Работа по фильму FCO */
        uvp_to_ctrl->uvp_ctrl->input_mode = from_FCO_film;
    else
        uvp_to_ctrl->uvp_ctrl->input_mode = from_src;
    uvp_to_ctrl->globals->pnk1 = 0;

#ifndef _MultiCore
    if ((mode == UVP_TO_FM || mode == UVP_TO_DNO) && R1_Hdir &&
            (uvp_to_ctrl->uvp_ctrl->nvm_po == 0)) {
        /* Работа по фильму R1 */
        if (ip) {
            fprintf(stderr, "Error: IP for SLI (%s) specified when pnodes == 0\n",
                ip);
            goto Err_exit;
        }
        if (uvp_to_ctrl->uvp_ctrl->Film_dir == NULL) {
            fprintf(stderr, "Error: not specified Film_dir when pnodes == 0\n");
            goto Err_exit;
        }
        uvp_to_ctrl->uvp_ctrl->input_mode = from_R1_H_film;
        uvp_to_ctrl->R1_Hdir = R1_Hdir? R1_Hdir: ".\\R1_inp";
        uvp_to_ctrl->R1_Hdir_u = R1_Hdir_u? R1_Hdir_u: ".\\R1_inp_2";
    }
#endif

#ifdef _PKOOI_O2
  if (mode == UVP_TO_KBO) {
#ifdef KBO_2D_SO
    if (!uvp_ctrl->pSO_UPK) {
#endif
    /* Инициализация управления ФПМ канала КБО ПКООИ-О2 */
#ifndef STATIC_MEM_ALLOC
    if ((uvp_to_ctrl->globals_kbo =(uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
        perror("TO: malloc globals_kbo");
        goto Err_exit;
    }
#else
    MALLOC_0(uvp_to_ctrl->globals_kbo, uvp_glob_t, 1);
#endif
    if ((res = uvp_init_kbo(uvp_to_ctrl->globals_kbo))) {
        puts("TO: uvp_init_kbo() error");
        goto Err_exit;
    }
#ifdef KBO_2D_SO
    }
#endif
  }
#endif

#ifdef _PKOOI_O1
    if (uvp_to_ctrl->uvp_ctrl->input_mode == from_FCO_film) {
        /* Работа по фильму I15 с автономным выполнением ПКООИ-О1? */
        if (UVP_o1_ctrl_init(uvp_ctrl, NULL, 0)) {
          if (mode != UVP_TO_FM) {
            /* Работа по фильму результатов ПКООИ-О1 - следует сделать настройку по первому кадру */
            uvp_to_ctrl->uvp_ctrl->input_mode = from_film;
            uvp_to_ctrl->globals->nk = uvp_ctrl->nk1-1;
			if (mode != UVP_TO_DNO) {
                uvp_to_ctrl->uvp_ctrl->tinf = SPK_TINF;
                uvp_to_ctrl->uvp_ctrl->tinf_u = UPK_TINF;
                uvp_to_ctrl->uvp_ctrl->both_cam = 1;
            } else {
                uvp_to_ctrl->uvp_ctrl->tinf = FKP4_TINF;
                uvp_to_ctrl->uvp_ctrl->both_cam = 0;
            }
          }
        } else if (uvp_to_ctrl->uvp_ctrl->input_mode != from_R1_H_film) {
            uvp_to_ctrl->uvp_ctrl->input_mode = from_IK15_film;
            if (mode == UVP_TO_DNO) {
                uvp_to_ctrl->uvp_ctrl->tinf = FKP4_TINF;
                uvp_to_ctrl->uvp_ctrl->both_cam = 0;
            }
       }
    }
#endif

#ifdef _PKOOI_O2
    if (mode == UVP_TO_KBO
#ifdef KBO_2D_SO
        && !uvp_ctrl->pSO_UPK
#endif
    		) {
        IniActionsBO(uvp_to_ctrl->globals);
        IniActionsKBO(uvp_to_ctrl->globals_kbo);
    }

    if (mode == UVP_TO_ONO) {
        sizeOf_o1_o2 = sizeof (buf_o1_ono_t);
    } else if (mode == UVP_TO_DNO) {
        sizeOf_o1_o2 = sizeof (buf_o1_dno_t);
    } else if (mode == UVP_TO_KBO) {
        sizeOf_o1_o2 = sizeof (buf_o1_kbo_t);
    } else if (mode == UVP_TO_ABO) {
        sizeOf_o1_o2 = sizeof (buf_o1_cim_t);
    }
    uvp_to_ctrl->sizeOf_o1_o2 = sizeOf_o1_o2;
#ifndef _SPO_KOY
    if (mode == UVP_TO_ONO) {
        nport_o1_o2 = IPRT_PORT_1ONO;
    } else if (mode == UVP_TO_DNO) {
        nport_o1_o2 = IPRT_PORT_1DNO;
    } else if (mode == UVP_TO_KBO) {
        nport_o1_o2 = IPRT_PORT_1KBO;
    } else if (mode == UVP_TO_ABO) {
        nport_o1_o2 = IPRT_PORT_1CIM;
    }
    pbuf_ctrl = NULL;
    if (ip) {
        /*
         * Инициализация асинхронного процесса сетевого обмена с УO1
         * для покадрового приема результатов распаковки кадра ИК-15
         */
        if ((pbuf_ctrl =
            init_buf_ctrl_ipio(ip, nport_o1_o2, SOCK_STREAM, 0,
                1, 1 /* to0from1 */,
                O1_NUM_BUF, sizeOf_o1_o2,
                O1_EVENT_DELAY, uvp_to_ctrl->uvp_ctrl->ioflog))
                == NULL) {
            puts("TO: init_buf_ctrl_ipio(O1) error");
            goto Err_exit;
        }
    } else if (uvp_to_ctrl->uvp_ctrl->Film_dir == NULL) {
            puts("TO: both IP & Film_dir not specified");
            goto Err_exit;
    }
    uvp_to_ctrl->buf_ctrl_o1_o2 = pbuf_ctrl;
#endif
  if (sizeOf_o1_o2 > 0) {
#ifndef STATIC_MEM_ALLOC
    if ((uvp_to_ctrl->buf_o1_o2 = (char *) malloc(sizeOf_o1_o2)) == NULL) {
        perror("TO: malloc buf_o1_o2");
        goto Err_exit;
    }
#else
    MALLOC(uvp_to_ctrl->buf_o1_o2, char, sizeOf_o1_o2);
#endif
  } else
	  uvp_to_ctrl->buf_o1_o2 = NULL;

    /*
     * Инициализация асинхронного процесса сетевого обмена с УО2
     * для покадровой выдачи результатов обработки канала ПКООИ-О2
     */
    if (mode == UVP_TO_ONO) {
        sizeOf_o2_obz = sizeof (buf_ono_obz_t);
    } else if (mode == UVP_TO_DNO) {
        sizeOf_o2_obz = sizeof (buf_dno_obz_t);
    } else if (mode == UVP_TO_KBO
#ifdef KBO_2D_SO
        && !uvp_ctrl->pSO_UPK
#endif
    		) {
        sizeOf_o2_obz = sizeof (buf_kbo_obz_t);
    } else if (mode == UVP_TO_ABO) {
        sizeOf_o2_obz = sizeof (buf_o1_cim_t);
    }
    uvp_to_ctrl->sizeOf_o2_obz = sizeOf_o2_obz;
#ifndef _SPO_KOY
  if (mode == UVP_TO_FM) {
    pbuf_ctrl = NULL;
  } else {
    if (mode == UVP_TO_ONO) {
        nport_o2_obz = IPRT_PORT_ONO;
        nbuf_o2_obz = ONO_NUM_BUF;
        delay_o2_obz = ONO_EVENT_DELAY;
    } else if (mode == UVP_TO_DNO) {
        nport_o2_obz = IPRT_PORT_DNO;
        nbuf_o2_obz = DNO_NUM_BUF;
        delay_o2_obz = DNO_EVENT_DELAY;
    } else if (mode == UVP_TO_KBO
#ifdef KBO_2D_SO
        && !uvp_ctrl->pSO_UPK
#endif
    		) {
        nport_o2_obz = IPRT_PORT_KBO;
        nbuf_o2_obz = KBO_NUM_BUF;
        delay_o2_obz = KBO_EVENT_DELAY;
        sizeOf_o2_obz = sizeof (buf_kbo_obz_t);
    } else if (mode == UVP_TO_ABO) {
        nport_o2_obz = IPRT_PORT_ABO;
        nbuf_o2_obz = ABO_NUM_BUF;
        delay_o2_obz = ABO_EVENT_DELAY;
    }
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, nport_o2_obz, SOCK_STREAM, 1,
            1, 0 /* to0from1 */,
            nbuf_o2_obz, sizeOf_o2_obz,
            delay_o2_obz, uvp_to_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("TO: init_buf_ctrl_ipio error for O2 OBZ server");
        goto Err_exit;
    }
  }
    uvp_to_ctrl->buf_ctrl_o2_obz = pbuf_ctrl;
#endif
  if (sizeOf_o2_obz > 0) {
#ifndef STATIC_MEM_ALLOC
    if ((uvp_to_ctrl->buf_o2_obz =(char *) malloc(sizeOf_o2_obz)) == NULL) {
        perror("TO: malloc for buf_o2_obz");
        goto Err_exit;
    }
#else
    MALLOC(uvp_to_ctrl->buf_o2_obz, char, sizeOf_o2_obz);
#endif
	memset(uvp_to_ctrl->buf_o2_obz, 0, sizeOf_o2_obz);
  } else
	  uvp_to_ctrl->buf_o2_obz = NULL;
#endif

#ifdef _PKOOI_O2
  if (mode != UVP_TO_ONO
#ifdef KBO_2D_SO
      || mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK
#endif
		  ) {
#endif
#ifndef _MultiCore
    if (uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)
            so_ctrl_flag = 0;
    else {
        /*
         * Инициализация сервера асинхронного процесса сетевого обмена с ВМ УСО
         */
#ifndef _SPO_KOY
            base_nport_to = IPRT_PORT_TOs;
            base_nport_to_so = IPRT_PORT_MBs;
#endif
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            /* Обеспечение приема R1 */
#ifndef STATIC_MEM_ALLOC
            if ((uvp_to_ctrl->buf_so_to_s[i] = (buf_so_to_t *) malloc(sizeof (buf_so_to_t))) == NULL) {
                perror("malloc for buf_so_to");
                goto Err_exit;
            }
#else
            MALLOC(uvp_to_ctrl->buf_so_to_s[i], buf_so_to_t, 1);
#endif
            uvp_to_ctrl->buf_so_to_s[i]->P_no_so_to = 1;
#ifndef _SPO_KOY
            pbuf_ctrl = NULL;
            if (uvp_to_ctrl->uvp_ctrl->input_mode == from_src &&
                so_ctrl_flag == 1 && (pbuf_ctrl =
                init_buf_ctrl_ipio(NULL, base_nport_to + i, SOCK_STREAM, 1,
                    1, 1 /* to0from1 */,
                    TO_NUM_BUF, sizeof (buf_so_to_t),
                    TO_EVENT_DELAY, uvp_to_ctrl->uvp_ctrl->ioflog))
                    == NULL) {
                puts("TO: init_buf_ctrl_ipio error for R1 server");
                goto Err_exit;
            }
            uvp_to_ctrl->buf_ctrl_so_to_s[i] = pbuf_ctrl;

            /* Обеспечение выдачи Mb */
            pbuf_ctrl = NULL;
            if (uvp_to_ctrl->uvp_ctrl->input_mode == from_src &&
                so_ctrl_flag == 1 && (pbuf_ctrl =
                init_buf_ctrl_ipio(NULL, base_nport_to_so + i, SOCK_STREAM, 1,
                    1, 0 /* to0from1 */,
                    MB_NUM_BUF, sizeof (buf_to_so_t),
                    MB_EVENT_DELAY, uvp_to_ctrl->uvp_ctrl->ioflog))
                    == NULL) {
                puts("TO: init_buf_ctrl_ipio error for MB server");
                goto Err_exit;
            }
            uvp_to_ctrl->buf_ctrl_to_so_s[i] = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
            if ((uvp_to_ctrl->buf_to_so_s[i] = (buf_to_so_t *) malloc(sizeof (buf_to_so_t))) == NULL) {
                perror("TO: malloc for buf_to_so");
                goto Err_exit;
            }
#else
            MALLOC(uvp_to_ctrl->buf_to_so_s[i], buf_to_so_t, 1);
#endif
        }

      if (uvp_to_ctrl->uvp_ctrl->both_cam && mode != UVP_TO_DNO) {
#ifndef _SPO_KOY
        base_nport_to = IPRT_PORT_TOu;
        base_nport_to_so = IPRT_PORT_MBu;
#endif
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            /* Обеспечение приема R1 */
#ifndef STATIC_MEM_ALLOC
            if ((uvp_to_ctrl->buf_so_to_u[i] =(buf_so_to_t *) malloc(sizeof (buf_so_to_t))) == NULL) {
                perror("malloc for buf_so_to");
                goto Err_exit;
            }
#else
            MALLOC(uvp_to_ctrl->buf_so_to_u[i], buf_so_to_t, 1);
#endif
            uvp_to_ctrl->buf_so_to_u[i]->P_no_so_to = 1;
#ifndef _SPO_KOY
            pbuf_ctrl = NULL;
            if (uvp_to_ctrl->uvp_ctrl->input_mode == from_src &&
                so_ctrl_flag == 1 && (pbuf_ctrl =
                init_buf_ctrl_ipio(NULL, base_nport_to + i, SOCK_STREAM, 1,
                    1, 1 /* to0from1 */,
                    TO_NUM_BUF, sizeof (buf_so_to_t),
                    TO_EVENT_DELAY, uvp_to_ctrl->uvp_ctrl->ioflog))
                    == NULL) {
                puts("TO: init_buf_ctrl_ipio error for R1 server");
                goto Err_exit;
            }
            uvp_to_ctrl->buf_ctrl_so_to_u[i] = pbuf_ctrl;

            /* Обеспечение выдачи Mb */
            pbuf_ctrl = NULL;
            if (uvp_to_ctrl->uvp_ctrl->input_mode == from_src &&
                so_ctrl_flag == 1 && (pbuf_ctrl =
                init_buf_ctrl_ipio(NULL, base_nport_to_so + i, SOCK_STREAM, 1,
                    1, 0 /* to0from1 */,
                    MB_NUM_BUF, sizeof (buf_to_so_t),
                    MB_EVENT_DELAY, uvp_to_ctrl->uvp_ctrl->ioflog))
                    == NULL) {
                puts("TO: init_buf_ctrl_ipio error for MB server");
                goto Err_exit;
            }
            uvp_to_ctrl->buf_ctrl_to_so_u[i] = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
            if ((uvp_to_ctrl->buf_to_so_u[i] = (buf_to_so_t *) malloc(sizeof (buf_to_so_t))) == NULL) {
                perror("TO: malloc for buf_to_so");
                goto Err_exit;
            }
#else
            MALLOC(uvp_to_ctrl->buf_to_so_u[i], buf_to_so_t, 1);
#endif
        }
      }
    }
#else
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            /* Обеспечение приема R1 */
            uvp_to_ctrl->buf_so_to_s[i] = memBuf_so_to[i];
		    /* Обеспечение выдачи Mb */
            uvp_to_ctrl->buf_to_so_s[i] = memBuf_to_so[i];
        }
        if (uvp_to_ctrl->uvp_ctrl->both_cam)
            for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
                /* Обеспечение приема R1 */
                uvp_to_ctrl->buf_so_to_u[i] = memBuf_so_to2[i];
    		    /* Обеспечение выдачи Mb */
                uvp_to_ctrl->buf_to_so_u[i] = memBuf_to_so2[i];
            }
#endif
#ifdef _PKOOI_O2
  }
#endif

#if !defined _MultiCore && !defined _SPO_KOY
      if (uvp_to_ctrl->uvp_ctrl->input_mode != from_FCO_film && ip != NULL) {
        /*
         * Инициализация асинхронного процесса сетевого обмена с ЦБК
         */
        if ((uvp_to_ctrl->buf_sli =(char *) malloc(TBO_SIZE_BUF)) == NULL) {
            perror("malloc for sli");
            goto Err_exit;
        }
        if ((pbuf_ctrl =
            init_buf_ctrl_ipio(ip, IPRT_PORT_TBO, SOCK_STREAM, 0,
                1, 1 /* to0from1 */,
                SLI_NUM_BUF, TBO_SIZE_BUF,
                SLI_EVENT_DELAY, uvp_to_ctrl->uvp_ctrl->ioflog))
                == NULL) {
            puts("TO: init_buf_ctrl_ipio error for sli client");
            goto Err_exit;
        }
        uvp_to_ctrl->buf_ctrl_sli = pbuf_ctrl;
      }
#endif

#ifdef _PKOOI_CIK
    if ((uvp_to_ctrl->buf_abo_cik =(buf_o1_cim_t *) malloc(sizeof (buf_o1_cim_t))) == NULL) {
        perror("CIK: malloc buf_abo_cik");
        goto Err_exit;
    }
#endif

    /*
     * Инициализация асинхронного процесса сетевого обмена с GUI
     */
#ifndef _MultiCore
#ifndef _SPO_KOY
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_UI, SOCK_STREAM, 1,
            1, 0 /* to0from1 */,
            GUI_NUM_BUF, sizeof (buf_to_ot_t),
            GUI_EVENT_DELAY, uvp_to_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("TO: init_buf_ctrl_ipio error for gui server");
        goto Err_exit;
    }
    uvp_to_ctrl->buf_ctrl_to_ot = pbuf_ctrl;
#endif
#ifdef KBO_2D_SO
  if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK) {
#endif
#ifndef STATIC_MEM_ALLOC
    sz = sizeof (buf_to_ot_t);
#ifdef KBO_PIX_OT
    sz += sizeof (NSI_t);
#endif
    if ((uvp_to_ctrl->buf_to_ot = (buf_to_ot_t *) malloc(sz)) == NULL) {
        perror("malloc for gui");
        goto Err_exit;
    }
#ifdef KBO_PIX_OT
    uvp_to_ctrl->NSI = (NSI_t *)(uvp_to_ctrl->buf_to_ot + 1);
#endif
#else
    MALLOC(uvp_to_ctrl->buf_to_ot, buf_to_ot_t, 1);
#ifdef KBO_PIX_OT
	if (mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK) {
	    MALLOC(uvp_to_ctrl->NSI, NSI_t, 1);
	}
#endif
#endif
#ifdef KBO_2D_SO
  }
#endif
#endif

#ifdef KBO_2D_SO
  if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK)
#endif
    if (IniActionsTO(uvp_to_ctrl->uvp_ctrl)) {
        puts("TO: IniActionsTO() error");
        goto Err_exit;
    }

#if defined _FORM_IK15 && !defined _PKOOI_O2
  if ((mode == UVP_TO_FM) && !(uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)) {
#ifdef _PKOOI_CIM
    if (!int4cimit_bo || int4cimit_bo->mode_int4cimit != rtlSPO_BO_modeI4C)
#endif
      UVP_cik_ctrl_init(uvp_to_ctrl->uvp_ctrl, NULL);
  }
#endif

#ifndef _MultiCore
    if (mode == UVP_TO_ONO || uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)
            so_ctrl_flag = 0;
        /* Автономное выполнение ФПМ ПО на УВБ ТО */
//        if (!(mode == UVP_TO_DNO) || uvp_to_ctrl->R1_Hdir == NULL)
//            uvp_ctrl->nvm_po = 1;
    if (so_ctrl_flag) {
#ifdef KBO_2D_SO
      if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK)
#endif
        for (i = 0; i < uvp_ctrl->nvm_po; i++)
            UVP_so_ctrl_init(uvp_ctrl, &uvp_ctrl->uvp_so_ctrl_s[i],
            	(mode == UVP_TO_DNO && uvp_ctrl->both_cam)? uvp_ctrl->tinf_u: uvp_ctrl->tinf,
                i, NULL, 0, NULL);
        if (uvp_ctrl->both_cam)
#ifdef KBO_2D_SO
          if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && uvp_ctrl->pSO_UPK)
#endif
            for (i = 0; i < uvp_ctrl->nvm_po; i++)
                UVP_so_ctrl_init(uvp_ctrl, &uvp_ctrl->uvp_so_ctrl_u[i],
                	uvp_ctrl->tinf_u, i, NULL, 0, NULL);
    }
#endif /* !_MultiCore */

    return 0;

Err_exit:
    UVP_to_ctrl_fini(&uvp_ctrl->uvp_to_ctrl);
    return 1;
}

#ifdef _PKOOI_CIK
#ifndef _WITHOUT_FVI
Form_Buf_to_cik(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    piel_t              *ukils = uvp_to_ctrl->globals->ukils;
    get_eils(sd_ob_t, SD_ob, ukils);
    get_eils(b2sli_t, b2sli, ukils);
    get_eils(sis_bao_v_t, SIS_BAO_V, ukils);
    get_eils(M_VIX_t, M_VIX, ukils);

    if (uvp_to_ctrl->mode == UVP_TO_FM) {
        if (uvp_to_ctrl->uvp_ctrl->uvp_o1_ctrl) {
            reForm_Buf_cik(M_VIX,
                (short *)uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr,
                (short *)uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr,
                uvp_to_ctrl->buf_abo_cik);
        } else if (uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl && SD_ob->Nk > 1) {
            Form_Buf_cik(SD_ob, M_VIX, b2sli, SIS_BAO_V,
                (short *)uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr,
                (short *)uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr,
                uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[0]->tinf == FKP4_TINF,
                uvp_to_ctrl->buf_abo_cik);
        } else {
            memcpy(&uvp_to_ctrl->buf_abo_cik->M_VIX, M_VIX, sizeof (M_VIX_t));
        }
    }
}
#endif
#endif

void
UVP_to_proc_kadr(UVP_TO_CTRL_t *uvp_to_ctrl)
{
#ifdef _PKOOI_CIK
    if (!uvp_to_ctrl->uvp_ctrl->uvp_o1_ctrl) {
        Form_Buf_to_cik(uvp_to_ctrl);
#ifdef _PKOOI_CIM
      if (!int4cimit_bo || int4cimit_bo->mode_int4cimit != rtlSPO_BO_modeI4C) {
#endif
    if (++uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl->globals->nk > 1) {
        memcpy(uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl->buf_abo_cik, uvp_to_ctrl->buf_abo_cik, sizeof (buf_o1_cim_t));
        UVP_cik_proc_kadr(uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl);
    }
#ifdef _PKOOI_CIM
      }
#endif
    }
#endif

    BeforeKadrActionsTO(uvp_to_ctrl);

#if defined _FK_BAO && !defined _PKOOI_O2
#ifndef _MultiCore
  if ((uvp_to_ctrl->mode == UVP_TO_FM) && !(uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)) {
#endif
    if (!uvp_to_ctrl->buf_so_to_s[0]->P_no_so_to)
        OK_FormRezFK_BAO_S(&uvp_to_ctrl->globals->SD_ob->cbk_i18.OK_BSO.OK_SPO.resFK_BAO,
            (FK_BAO_ParOtUVP_StruType *)&uvp_to_ctrl->buf_so_to_s[0]->buf_FK_BAO_ParOtUVP_Stru);
    if (uvp_to_ctrl->uvp_ctrl->both_cam && !uvp_to_ctrl->buf_so_to_u[0]->P_no_so_to)
        OK_FormRezFK_BAO_U(&uvp_to_ctrl->globals->SD_ob->cbk_i18.OK_BSO.OK_SPO.resFK_BAO,
            (FK_BAO_ParOtUVP_StruType *)&uvp_to_ctrl->buf_so_to_u[0]->buf_FK_BAO_ParOtUVP_Stru);
#ifndef _MultiCore
  }
#endif
#endif
    KadrDataProcessing(uvp_to_ctrl->globals);

#ifdef _PKOOI_O2
    if (uvp_to_ctrl->mode == UVP_TO_KBO) {
        uvp_to_ctrl->globals_kbo->nk++;
        BeforeKadrActionsKBO(uvp_to_ctrl->globals_kbo, (buf_o1_kbo_t *)uvp_to_ctrl->buf_o1_o2,
            uvp_to_ctrl->globals, uvp_to_ctrl->globals);
        KadrDataProcessing(uvp_to_ctrl->globals_kbo);
    }
#endif

    AfterKadrActionsTO(uvp_to_ctrl);

#ifdef _PKOOI_CIK
    if (uvp_to_ctrl->uvp_ctrl->uvp_o1_ctrl && uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl) {
        Form_Buf_to_cik(uvp_to_ctrl);
        memcpy(uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl->buf_abo_cik, uvp_to_ctrl->buf_abo_cik, sizeof (buf_o1_cim_t));
        UVP_cik_proc_kadr(uvp_to_ctrl->uvp_ctrl->uvp_cik_ctrl);
    }
#endif
}

#ifndef _MultiCore

#ifdef _BUF_CTRL
#ifndef _SPO_KOY
void
UVP_to_getkadr_rt(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    BUF_CTRL_t          *buf_ctrl;
    int                 nokadr_count;
    int                 nokadr_limit = 7;
    int                 num_buf_sli = 0;
    int                 sizeOf_so_to;
//    int                 i;
    unsigned int        ret;
    RT_STAMP_t          nktime;

    /*
     * Извлечение данных очередного кадра из очереди готовности
     * и инициация асинхронного приема данных следующего кадра
     */

    /*
     * Прием СЛИ, берем первое из того, что есть, имея ввиду,
     * что первичная обработка буферизует кадр, и ждем 1 секунду,
     * если нет ничего. На первом кадре ждем 7 секунд.
     */
    nokadr_count = 0;
    if (uvp_to_ctrl->globals->nk == 1)
        nokadr_limit = 7;
    buf_ctrl = uvp_to_ctrl->buf_ctrl_sli;
    uvp_to_ctrl->buf_sli[0] = 0; /* empty buffer */
    do {
        sizeOf_so_to = TBO_SIZE_BUF;

        ret = buf_io_v(buf_ctrl, uvp_to_ctrl->buf_sli,
            &sizeOf_so_to, uvp_to_ctrl->uvp_ctrl->ioflog);

        nktime = rt_stamp();

        SET_EVENT(buf_ctrl->event);

        if (ret != 0) {
            nokadr_count++;
            if (uvp_to_ctrl->buf_sli[0] || nokadr_count > nokadr_limit)
                break;
            rt_sleep(1 * TIME_FACTOR);
        } else {
            num_buf_sli++;
        }
    } while (ret != 0);

    if (nokadr_count > 1) {
        printf("TO, warning: buf_io_v error %d for SLI at the kadr %d\n",
            ret, uvp_to_ctrl->globals->nk);
        uvp_to_ctrl->buf_sli[0] = 0; /* empty buffer */
    }
    if (num_buf_sli > 1) {
        printf("TO, warning: %d SLI data portions are lost at the kadr %d\n",
            num_buf_sli - 1, uvp_to_ctrl->globals->nk);
    }

    SET_EVENT(buf_ctrl->event);
#if 0
    /* Прием результатов первичной обработки */
    for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
        nokadr_count = 0;
        buf_ctrl = uvp_to_ctrl->buf_ctrl_so_to_s[i];
        do {
            sizeOf_so_to = sizeof (buf_so_to_t);
            ret = buf_io_v(buf_ctrl, (char *)uvp_to_ctrl->buf_so_to_s[i],
                &sizeOf_so_to, uvp_to_ctrl->uvp_ctrl->ioflog);

            nktime = rt_stamp();

            SET_EVENT(buf_ctrl->event);

            if (ret != 0) {
                nokadr_count++;
                if ((nokadr_count % 7) == 0)
                    printf("TO: buf_io_v errors for R1 kadr %d (%d secs)\n",
                        uvp_to_ctrl->globals->nk, nokadr_count);
                rt_sleep(1 * TIME_FACTOR);
            }
        } while(ret != 0);

        SET_EVENT(buf_ctrl->event);
    }
#endif
}
#endif
#endif

int input_film(uvp_glob_t *globals);

void
UVP_to_exec_so(UVP_TO_CTRL_t *uvp_to_ctrl)
{
	UVP_CTRL_t          *uvp_ctrl = uvp_to_ctrl->uvp_ctrl;
    int                 mode = uvp_to_ctrl->mode;
    int                 i;
#ifndef _ZLIB_
	 short               *BufX;
#endif
    UVP_SO_CTRL_t       *uvp_so_ctrl;
    buf_so_to_t         *buf_so_to;
#if defined _PKOOI_O1 || defined _PKOOI_O2
    UVP_SO_CTRL_t       *uvp_so_ctrl0;
    NSI_t               *NSI;
    unsigned int        res, p_fr;
#endif
#ifdef _COMP4_
   	DEF_TSTAMP();
#endif

#ifdef KBO_2D_SO
  if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK) {
#endif
#ifdef _MT_ENABLED
    if (uvp_to_ctrl->globals->pnk1)
        UVPcam_mt_init(&uvp_ctrl->mt_cntl_s, uvp_ctrl->nvm_po, uvp_ctrl->uvp_so_ctrl_s);
#endif

    for (i = 0; i < uvp_ctrl->nvm_po; i++) {
    	uvp_so_ctrl = uvp_ctrl->uvp_so_ctrl_s[i];
        buf_so_to = uvp_to_ctrl->buf_so_to_s[i];

    	uvp_so_ctrl->globals->nk++;

    	if (uvp_to_ctrl->globals->pnk1) {
#ifndef _LOC_joinFon
            Fon2buf_to_so(uvp_to_ctrl->buf_to_so_s[i],
                (i > 0) && !uvp_to_ctrl->buf_so_to_s[i - 1]->P_no_so_to && !uvp_to_ctrl->buf_so_to_s[i - 1]->p_no_endFon?
#ifndef _ZLIB_
                &(uvp_to_ctrl->buf_so_to_s[i - 1]->endFon): NULL,
#else
                &(uvp_to_ctrl->buf_so_to_s[i - 1]->z_endFon): NULL,
#endif
            (i < uvp_ctrl->nvm_po - 1) && !uvp_to_ctrl->buf_so_to_s[i + 1]->P_no_so_to && !uvp_to_ctrl->buf_so_to_s[i + 1]->p_no_startFon?
#ifndef _ZLIB_
                &(uvp_to_ctrl->buf_so_to_s[i + 1]->startFon): NULL);
#else
                &(uvp_to_ctrl->buf_so_to_s[i + 1]->z_startFon): NULL);
#endif
#endif
            memcpy(uvp_so_ctrl->buf_to_so, uvp_to_ctrl->buf_to_so_s[i], sizeof (buf_to_so_t));
            if (mode == UVP_TO_FM) {
                 if (i == 0 && uvp_ctrl->input_mode == from_FCO_film) {
                     if (uvp_so_ctrl->uvp_ctrl->Film_dir)
                         get_next_kadr(uvp_so_ctrl, 0);
                 } else if (i > 0) {
                    memcpy(uvp_so_ctrl->BufKadr, uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr, uvp_so_ctrl->szBufKadr);
#if defined _PKOOI_O1 || defined _PKOOI_O2
                    uvp_so_ctrl->noKadr = uvp_ctrl->uvp_so_ctrl_s[0]->noKadr;
#endif
                 }
            }
#ifndef _MT_ENABLED
    		/* Сигнальная обработка кадра */
            UVP_so_proc_kadr(uvp_so_ctrl);
#else
            MUTEX_UNLOCK(uvp_so_ctrl->kadr_mutex);
#endif /* _MT_ENABLED */
        }
    }
#ifdef _MT_ENABLED
    if (uvp_to_ctrl->globals->pnk1) {
        MUTEX_LOCK(uvp_ctrl->mt_cntl_s.main_mutex);
        BM_POcam__threads_fini(&uvp_ctrl->mt_cntl_s, uvp_ctrl->nvm_po, uvp_ctrl->uvp_so_ctrl_s);
    }
#endif /* _MT_ENABLED */

#ifdef _PKOOI_CIK
    if (mode == UVP_TO_FM) {
        if (uvp_ctrl->Film_dir &&
            uvp_ctrl->input_mode == from_IK15_film &&
                uvp_ctrl->uvp_o1_ctrl) {
            piel_t *ukils_o1 = uvp_ctrl->uvp_o1_ctrl->globals->ukils;
            get_eils(short, o1X, ukils_o1);

            memcpy(uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr, o1X, uvp_ctrl->uvp_so_ctrl_s[0]->szBufKadr);
        } else if (!uvp_ctrl->Film_dir) {
            uvp_ctrl->uvp_so_ctrl_s[0]->noKadr = 0;
#ifndef _ZLIB_
            memcpy(uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr,
                uvp_to_ctrl->buf_abo_cik->par_k_neobr[0].X,
                uvp_ctrl->uvp_so_ctrl_s[0]->szBufKadr);
#else
            res = unpackNSI(SPK_TINF, (unsigned char *)uvp_ctrl->uvp_so_ctrl_s[0]->BufKadr,
                uvp_ctrl->uvp_so_ctrl_s[0]->szBufKadr, &uvp_to_ctrl->buf_abo_cik->NSI);
            uvp_ctrl->uvp_so_ctrl_s[0]->noKadr = (res != 0);
#endif
        }
    }
#endif
#ifdef _PKOOI_O2
    if (mode != UVP_TO_FM) {
#ifndef _ZLIB_
		for (i = 0; i < uvp_ctrl->nvm_po; i++) {
    	    uvp_so_ctrl = uvp_ctrl->uvp_so_ctrl_s[i];
            if (mode == UVP_TO_DNO) {
        	    BufX = ((buf_o1_dno_t *)(uvp_to_ctrl->buf_o1_o2))->par_k_neobr.X;
            } else if (mode == UVP_TO_KBO) {
        	    BufX = ((buf_o1_kbo_t *)(uvp_to_ctrl->buf_o1_o2))->par_k_neobr[0].X;
            } else if (mode == UVP_TO_ABO) {
        	    BufX = ((buf_o1_cim_t *)(uvp_to_ctrl->buf_o1_o2))->par_k_neobr[0].X;
            }
            memcpy(uvp_so_ctrl->BufKadr, BufX, uvp_so_ctrl->szBufKadr);
            uvp_so_ctrl->noKadr = 0;
        }
#else
        if (mode == UVP_TO_DNO) {
        	NSI = &((buf_o1_dno_t *)(uvp_to_ctrl->buf_o1_o2))->NSI;
        } else if (mode == UVP_TO_KBO) {
        	NSI = &((buf_o1_kbo_t *)(uvp_to_ctrl->buf_o1_o2))->NSI;
        } else if (mode == UVP_TO_ABO) {
        	NSI = &((buf_o1_cim_t *)(uvp_to_ctrl->buf_o1_o2))->NSI;
        }
        uvp_so_ctrl0 = NULL;
        for (i = 0; i < uvp_ctrl->nvm_po; i++) {
    	    uvp_so_ctrl = uvp_ctrl->uvp_so_ctrl_s[i];
            if (uvp_so_ctrl0 == NULL) {
                res = unpackNSI((mode != UVP_TO_DNO)? SPK_TINF: FKP4_TINF, (unsigned char *)uvp_so_ctrl->BufKadr,
                    uvp_so_ctrl->szBufKadr, NSI);
                uvp_so_ctrl->noKadr = (res != 0);
                if (!uvp_so_ctrl->noKadr)
                    uvp_so_ctrl0 = uvp_so_ctrl;
            } else {
                memcpy(uvp_so_ctrl->BufKadr, uvp_so_ctrl0->BufKadr, uvp_so_ctrl->szBufKadr);
                uvp_so_ctrl->noKadr = uvp_so_ctrl0->noKadr;
            }
        }
#endif
    }
#endif
#ifdef KBO_2D_SO
  }
#endif

    if (uvp_ctrl->both_cam) {
#ifdef KBO_2D_SO
      if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && uvp_ctrl->pSO_UPK) {
#endif
#ifdef _MT_ENABLED
    	if (uvp_to_ctrl->globals->pnk1)
    		UVPcam_mt_init(&uvp_ctrl->mt_cntl_u, uvp_ctrl->nvm_po, uvp_ctrl->uvp_so_ctrl_u);
#endif
    	for (i = 0; i < uvp_ctrl->nvm_po; i++) {
    		uvp_so_ctrl = uvp_ctrl->uvp_so_ctrl_u[i];
            buf_so_to = uvp_to_ctrl->buf_so_to_u[i];

    		uvp_so_ctrl->globals->nk++;

            if (uvp_to_ctrl->globals->pnk1) {
#ifndef _LOC_joinFon
                Fon2buf_to_so(uvp_to_ctrl->buf_to_so_u[i],
                    (i > 0) && !uvp_to_ctrl->buf_so_to_u[i - 1]->P_no_so_to && !uvp_to_ctrl->buf_so_to_u[i - 1]->p_no_endFon?
#ifndef _ZLIB_
                    &(uvp_to_ctrl->buf_so_to_u[i - 1]->endFon): NULL,
#else
                    &(uvp_to_ctrl->buf_so_to_u[i - 1]->z_endFon): NULL,
#endif
                    (i < uvp_ctrl->nvm_po - 1) && !uvp_to_ctrl->buf_so_to_u[i + 1]->P_no_so_to && !uvp_to_ctrl->buf_so_to_u[i + 1]->p_no_startFon?
#ifndef _ZLIB_
                    &(uvp_to_ctrl->buf_so_to_u[i + 1]->startFon): NULL);
#else
                    &(uvp_to_ctrl->buf_so_to_u[i + 1]->z_startFon): NULL);
#endif
#endif
                memcpy(uvp_so_ctrl->buf_to_so, uvp_to_ctrl->buf_to_so_u[i], sizeof (buf_to_so_t));
                if (mode == UVP_TO_FM) {
                     if (i == 0 && uvp_ctrl->input_mode == from_FCO_film) {
                         if (uvp_so_ctrl->uvp_ctrl->Film_dir_u)
                             get_next_kadr(uvp_so_ctrl, 1);
                     } else if (i > 0) {
                        memcpy(uvp_so_ctrl->BufKadr, uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr, uvp_so_ctrl->szBufKadr);
#if defined _PKOOI_O1 || defined _PKOOI_O2
                        uvp_so_ctrl->noKadr = uvp_ctrl->uvp_so_ctrl_u[0]->noKadr;
#endif
                     }
                }
#ifndef _MT_ENABLED
				/* Сигнальная обработка кадра */
				UVP_so_proc_kadr(uvp_so_ctrl);
#else
                MUTEX_UNLOCK(uvp_so_ctrl->kadr_mutex);
#endif /* _MT_ENABLED */
            }
        }
#ifdef _MT_ENABLED
        if (uvp_to_ctrl->globals->pnk1) {
            MUTEX_LOCK(uvp_ctrl->mt_cntl_u.main_mutex);
            BM_POcam__threads_fini(&uvp_ctrl->mt_cntl_u, uvp_ctrl->nvm_po, uvp_ctrl->uvp_so_ctrl_u);
        }
#endif /* _MT_ENABLED */
#ifdef _PKOOI_CIK
    if (mode == UVP_TO_FM) {
        if (uvp_ctrl->Film_dir &&
            uvp_ctrl->input_mode == from_IK15_film &&
                uvp_ctrl->uvp_o1_ctrl) {
            piel_t *ukils_o1 = uvp_ctrl->uvp_o1_ctrl->globals->ukils;
            get_eils(short, upk_o1X, ukils_o1);

            memcpy(uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr, upk_o1X, uvp_ctrl->uvp_so_ctrl_u[0]->szBufKadr);
        } else if (!uvp_ctrl->Film_dir) {
            uvp_ctrl->uvp_so_ctrl_u[0]->noKadr = 0;
#ifndef _ZLIB_
            memcpy(uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr,
                uvp_to_ctrl->buf_abo_cik->par_k_neobr[1].X,
                uvp_ctrl->uvp_so_ctrl_u[0]->szBufKadr);
#else
            res = unpackNSI(UPK_TINF, (unsigned char *)uvp_ctrl->uvp_so_ctrl_u[0]->BufKadr,
                uvp_ctrl->uvp_so_ctrl_u[0]->szBufKadr, &uvp_to_ctrl->buf_abo_cik->NSI);
            uvp_ctrl->uvp_so_ctrl_u[0]->noKadr = (res != 0);
#endif
        }
    }
#endif
#ifdef _PKOOI_O2
        if (mode != UVP_TO_FM) {
#ifndef _ZLIB_
			 for (i = 0; i < uvp_ctrl->nvm_po; i++) {
                uvp_so_ctrl = uvp_ctrl->uvp_so_ctrl_u[i];

                if (mode == UVP_TO_KBO) {
                    BufX = ((buf_o1_kbo_t *)(uvp_to_ctrl->buf_o1_o2))->par_k_neobr[1].X;
                } else if (mode == UVP_TO_ABO) {
                    BufX = ((buf_o1_cim_t *)(uvp_to_ctrl->buf_o1_o2))->par_k_neobr[1].X;
                }
                memcpy(uvp_so_ctrl->BufKadr, BufX, uvp_so_ctrl->szBufKadr);
                uvp_so_ctrl->noKadr = 0;
            }
#else
            if (mode == UVP_TO_KBO) {
                NSI = &((buf_o1_kbo_t *)(uvp_to_ctrl->buf_o1_o2))->NSI;
            	p_fr = ((buf_o1_kbo_t *)(uvp_to_ctrl->buf_o1_o2))->MRZ.p_fr;
            } else if (mode == UVP_TO_ABO) {
                NSI = &((buf_o1_cim_t *)(uvp_to_ctrl->buf_o1_o2))->NSI;
            	p_fr = ((buf_o1_cim_t *)(uvp_to_ctrl->buf_o1_o2))->MRZ.p_fr;
            }
            uvp_so_ctrl0 = NULL;
     	    for (i = 0; i < uvp_ctrl->nvm_po; i++) {
                uvp_so_ctrl = uvp_ctrl->uvp_so_ctrl_u[i];
                if (uvp_so_ctrl0 == NULL) {
                    res = unpackNSI((p_fr)? FKP4_TINF: UPK_TINF, (unsigned char *)uvp_so_ctrl->BufKadr,
                        uvp_so_ctrl->szBufKadr, NSI);
                    uvp_so_ctrl->noKadr = (res != 0);
                    if (!uvp_so_ctrl->noKadr)
                        uvp_so_ctrl0 = uvp_so_ctrl;
                } else {
                    memcpy(uvp_so_ctrl->BufKadr, uvp_so_ctrl0->BufKadr, uvp_so_ctrl->szBufKadr);
                    uvp_so_ctrl->noKadr = uvp_so_ctrl0->noKadr;
                }
            }
#endif
        }
#endif
#ifdef KBO_2D_SO
      }
#endif
    }
#ifdef _MT_ENABLED
    if (uvp_to_ctrl->globals->sostSZK && uvp_ctrl->nvm_po > 1) {
    	unsigned int *wait_cnt, s_used = 0;
#define s_LEN 64
    	char s_[s_LEN];

    	s_used += snprintf(s_ + s_used, s_LEN - s_used, "BM: wait_cnt SPK/UPK - ");
        for (i = 0; i < uvp_ctrl->nvm_po; i++) {
#ifdef KBO_2D_SO
          if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_ctrl->pSO_UPK)
#endif
    	    s_used += snprintf(s_ + s_used, s_LEN - s_used, "%d: %d", i,
            	uvp_ctrl->uvp_so_ctrl_s[i]->globals->BM_data->wait_cnt[0]);
#ifdef KBO_2D_SO
          if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && uvp_ctrl->pSO_UPK)
#endif
            if (uvp_ctrl->both_cam && uvp_ctrl->uvp_so_ctrl_u[i]->globals->BM_data->Tip_inf == UPK_TINF)
            	s_used += snprintf(s_ + s_used, s_LEN - s_used, "/%d",
            		uvp_ctrl->uvp_so_ctrl_u[i]->globals->BM_data->wait_cnt[0]);
            s_used += snprintf(s_ + s_used, s_LEN - s_used, ", ");
        }
        s_[s_used] = 0;
        printf("%s\n", s_);
#ifdef KBO_2D_SO
    if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && uvp_ctrl->pSO_UPK)
#endif
      if (uvp_ctrl->both_cam && uvp_ctrl->uvp_so_ctrl_u[0]->globals->BM_data->Tip_inf == FKP4_TINF)
        for (i = 0; i < uvp_ctrl->nvm_po; i++) {
    	    wait_cnt = uvp_ctrl->uvp_so_ctrl_u[i]->globals->BM_data->wait_cnt;
            printf("УПК BM%d wait_cnt: %d %d %d %d %d %d %d %d\n", i,
                wait_cnt[0], wait_cnt[1], wait_cnt[2], wait_cnt[3],
                wait_cnt[4], wait_cnt[5], wait_cnt[6], wait_cnt[7]);
        }
    }
#endif
}

void
UVP_get_so_to(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    int i;
    buf_so_to_t         *buf_so_to;

#ifdef KBO_2D_SO
  if (uvp_to_ctrl->mode != UVP_TO_KBO || uvp_to_ctrl->mode == UVP_TO_KBO && !uvp_to_ctrl->uvp_ctrl->pSO_UPK)
#endif
    for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
        buf_so_to = uvp_to_ctrl->buf_so_to_s[i];
    	if (uvp_to_ctrl->globals->pnk1)
            memcpy(buf_so_to, uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[i]->buf_so_to, sizeof (buf_so_to_t));
    	else {
            memset(buf_so_to, 0, sizeof (buf_so_to_t));
            buf_so_to->P_no_so_to = 1;
    	}
    }
#ifdef KBO_2D_SO
  if (uvp_to_ctrl->mode != UVP_TO_KBO || uvp_to_ctrl->mode == UVP_TO_KBO && uvp_to_ctrl->uvp_ctrl->pSO_UPK)
#endif
    if (uvp_to_ctrl->uvp_ctrl->both_cam) {
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            buf_so_to = uvp_to_ctrl->buf_so_to_u[i];
    	    if (uvp_to_ctrl->globals->pnk1)
                memcpy(buf_so_to, uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[i]->buf_so_to, sizeof (buf_so_to_t));
    	    else {
                memset(buf_so_to, 0, sizeof (buf_so_to_t));
                buf_so_to->P_no_so_to = 1;
    	    }
        }
    }
}

#ifndef _SPO_KOY

int
UVP_to_get_kadr_data(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    int                 stop = 0;
#ifdef _PKOOI_O1
    UVP_O1_CTRL_t       *uvp_o1_ctrl = uvp_to_ctrl->uvp_ctrl->uvp_o1_ctrl;
#endif
#ifdef _PKOOI_O2
#ifdef _BUF_CTRL
    int                 ret;
    BUF_CTRL_t          *buf_ctrl;
    int                 sizeOf_o1_o2;
    int                 nokadr_count;
    RT_STAMP_t          nktime, rt0;
    char                rt_str[10];
#endif
    int                 mode = uvp_to_ctrl->mode;
#endif

#ifdef _PKOOI_O2
        if (mode == UVP_TO_ONO || mode == UVP_TO_DNO || mode == UVP_TO_KBO || mode == UVP_TO_ABO) {
#ifdef _BUF_CTRL
          if (uvp_to_ctrl->buf_ctrl_o1_o2) {
            /*
             * Извлечение данных очередного кадра из очереди готовности
             * и инициация асинхронного приема данных следующего кадра

             */
            rt0 = rt_stamp();
            printf("TO %s: checking for kadr %d\n",
                onlytime(rt0, rt_str), uvp_to_ctrl->globals->nk);
            nokadr_count = 0;
            buf_ctrl = uvp_to_ctrl->buf_ctrl_o1_o2;
            do {
                sizeOf_o1_o2 = uvp_to_ctrl->sizeOf_o1_o2;

                ret = buf_io_v(buf_ctrl, uvp_to_ctrl->buf_o1_o2,
                    &sizeOf_o1_o2, uvp_to_ctrl->uvp_ctrl->ioflog);

                nktime = rt_stamp();

                SET_EVENT(buf_ctrl->event);

                if (ret != 0) {
                    nokadr_count++;
                    if ((nokadr_count % 7) == 6) {
                        printf("TO %s: %d secs no data for kadr %d\n",
                            onlytime(nktime, rt_str), nokadr_count, uvp_to_ctrl->globals->nk);
                    }
                    fflush(stdout);
                }
            } while(ret != 0);
            SET_EVENT(buf_ctrl->event);

            /*
             * Печать статистики процесса приема
             */
//            print_state_stat(&buf_ctrl->iprt_stst, "send IPC", stdout);
//            print_buf_ctrl_stat(buf_ctrl, stdout);
          } else
#endif
          if (uvp_to_ctrl->uvp_ctrl->input_mode == from_film) {
              Read_ooi_buf(uvp_to_ctrl->uvp_ctrl->Film_dir, "O1",
                  (mode == UVP_TO_KBO)? "KBO": // для отладки, uvp_to_ctrl->globals_kbo->key_name:
                      uvp_to_ctrl->globals->key_name,
                  uvp_to_ctrl->globals->nk, uvp_to_ctrl->buf_o1_o2, uvp_to_ctrl->sizeOf_o1_o2,
                  &stop);
              uvp_to_ctrl->p_buf_o1_o2 = (stop)? 0: 1;
          } else {
              /* Автономные чтение и распаковка кадра ИК-15 */
            uvp_o1_ctrl->globals->nk++;
            get_next_ik(uvp_o1_ctrl);
            stop = uvp_o1_ctrl->globals->stop;
            if (!stop) {
                /* Распаковка кадра ИК-15 */
                UVP_o1_proc_kadr(uvp_o1_ctrl);

                uvp_to_ctrl->p_buf_o1_o2 = 1;

                if (mode == UVP_TO_ONO)
                    memcpy(uvp_to_ctrl->buf_o1_o2, uvp_o1_ctrl->buf_o1_ono, sizeof (buf_o1_ono_t));
                else if (mode == UVP_TO_DNO)
                    memcpy(uvp_to_ctrl->buf_o1_o2, uvp_o1_ctrl->buf_o1_dno, sizeof (buf_o1_dno_t));
                else if (mode == UVP_TO_KBO)
                    memcpy(uvp_to_ctrl->buf_o1_o2, uvp_o1_ctrl->buf_o1_kbo, sizeof (buf_o1_kbo_t));
#ifdef _PKOOI_CIK
                else if (mode == UVP_TO_ABO)
                    memcpy(uvp_to_ctrl->buf_o1_o2, uvp_o1_ctrl->buf_o1_cim, sizeof (buf_o1_cim_t));
#endif
            }
		  }
        } else if (mode == UVP_TO_FM) {
#endif /* _PKOOI_O2 */
        if (uvp_to_ctrl->uvp_ctrl->input_mode == from_film) {
            input_film(uvp_to_ctrl->globals);
        } else if (uvp_to_ctrl->uvp_ctrl->input_mode == from_FCO_film
#ifdef _PKOOI_O1
                || uvp_to_ctrl->uvp_ctrl->input_mode == from_IK15_film
#endif
            ) {

#ifdef _PKOOI_O1
          if (uvp_to_ctrl->uvp_ctrl->input_mode == from_IK15_film) {
            uvp_o1_ctrl->globals->nk++;
            get_next_ik(uvp_o1_ctrl);
            stop = uvp_o1_ctrl->globals->stop;
            if (!stop) {
                /* Распаковка кадра ИК-15 */
                UVP_o1_proc_kadr(uvp_o1_ctrl);
#ifdef _PKOOI_CIM
#ifdef _PKOOI_CIK
                memcpy(uvp_to_ctrl->buf_abo_cik, uvp_o1_ctrl->buf_o1_cim, sizeof (buf_o1_cim_t));
#endif
#endif
            }
          }
#endif
#ifdef _BUF_CTRL
        } else if (uvp_to_ctrl->uvp_ctrl->input_mode == from_src) {
            UVP_to_getkadr_rt(uvp_to_ctrl);

            printf("TO: step %d, kadr recieved", uvp_to_ctrl->globals->nk);

            /*
             * Печать статистики процесса приема
            for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
                buf_ctrl = uvp_to_ctrl->buf_ctrl_so_to[i];
                print_state_stat(&uvp_to_ctrl->buf_ctrl_so_to[i]->iprt_stst,
                    "send IPC", stdout);
                print_buf_ctrl_stat(uvp_to_ctrl->buf_ctrl_so_to[i], stdout);
            }
             */
#endif
        }
#ifdef _PKOOI_O2
        }
#endif
        return stop;
}

int
UVP_to_proc_kadr_data(UVP_TO_CTRL_t *uvp_to_ctrl)
{
#ifdef _FM_PKOOI
#ifdef _BUF_CTRL
    int                 sizeOfGui;
#endif
#endif
#ifdef _BUF_CTRL
    int                 sizeOf_to_so;
    int                 i;
    int                 ret;
#endif
    int                 stop = 0, stop_so = 0;
    int                 so_flag = 1;
#ifdef _PKOOI_O2
#ifdef _BUF_CTRL
    int                 sizeOf_o2_obz;
#endif
    int                 mode = uvp_to_ctrl->mode;
#endif

    if (
#ifdef _PKOOI_O2
        mode == UVP_TO_ONO ||
#endif
        uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)
        so_flag = 0;

        if (so_flag) {
        	UVP_to_exec_so(uvp_to_ctrl);
#ifdef KBO_2D_SO
          if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_to_ctrl->uvp_ctrl->pSO_UPK)
#endif
            stop_so = stop_so || uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_s[0]->globals->stop;
#ifdef KBO_2D_SO
          if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && uvp_to_ctrl->uvp_ctrl->pSO_UPK)
#endif
            stop_so = stop_so || uvp_to_ctrl->uvp_ctrl->uvp_so_ctrl_u[0]->globals->stop;
        }

		/*
		* Обработка кадра
		*/
#ifdef KBO_2D_SO
      if (mode != UVP_TO_KBO || mode == UVP_TO_KBO && !uvp_to_ctrl->uvp_ctrl->pSO_UPK)
#endif
		UVP_to_proc_kadr(uvp_to_ctrl);

        stop = stop || uvp_to_ctrl->globals->stop;
        stop = stop || stop_so;

        if (so_flag)
            UVP_get_so_to(uvp_to_ctrl);

#ifdef _PKOOI_O2
#ifdef _BUF_CTRL
        /*
         * Выдача данных в УО2
         */
        if (mode == UVP_TO_ONO || mode == UVP_TO_DNO || mode == UVP_TO_KBO) {
            sizeOf_o2_obz = uvp_to_ctrl->sizeOf_o2_obz;
            ret = buf_io_v(uvp_to_ctrl->buf_ctrl_o2_obz, (char *)uvp_to_ctrl->buf_o2_obz,
                &sizeOf_o2_obz, uvp_to_ctrl->uvp_ctrl->ioflog);
            if (ret != 0) {
                printf("TO: kadr %d, buf_io_v error %d for o2_kbo\n",
                    uvp_to_ctrl->globals->nk, ret);
            }
            SET_EVENT(uvp_to_ctrl->buf_ctrl_o2_obz->event);
        }
#endif
#endif

#ifdef _FM_PKOOI
      if (uvp_to_ctrl->ext_proc)
        stop = stop || uvp_to_ctrl->ext_proc(uvp_to_ctrl->buf_to_ot);

#ifdef _BUF_CTRL
      if (uvp_to_ctrl->buf_ctrl_to_ot) {
        /*
         * Выдача данных для отображения
         */
		sizeOfGui = sizeof (buf_to_ot_t);
                ret = buf_io_v(uvp_to_ctrl->buf_ctrl_to_ot, (char *)uvp_to_ctrl->buf_to_ot,
                    &sizeOfGui, uvp_to_ctrl->uvp_ctrl->ioflog);
		if (ret != 0) {
			printf("TO: kadr %d, buf_io_v error %d for GUI\n",
                uvp_to_ctrl->globals->nk, ret);
		}

		SET_EVENT(uvp_to_ctrl->buf_ctrl_to_ot->event);
      }
#endif
#endif

#ifdef _BUF_CTRL
        /*
         * Выдача параметров селекции в ВМ СО
         */
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            if (uvp_to_ctrl->buf_ctrl_to_so_s[i] == NULL)
                continue;
		    sizeOf_to_so = sizeof (buf_to_so_t);
                    ret = buf_io_v(uvp_to_ctrl->buf_ctrl_to_so_s[i], (char *)uvp_to_ctrl->buf_to_so_s[i],
                        &sizeOf_to_so, uvp_to_ctrl->uvp_ctrl->ioflog);
		    if (ret != 0) {
			    printf("TO: kadr %d, buf_io_v error %d for Mb to BM%d\n",
                    uvp_to_ctrl->globals->nk, ret, i);
		    }

		    SET_EVENT(uvp_to_ctrl->buf_ctrl_to_so_s[i]->event);
        }

      if (uvp_to_ctrl->uvp_ctrl->both_cam)
        for (i = 0; i < uvp_to_ctrl->uvp_ctrl->nvm_po; i++) {
            if (uvp_to_ctrl->buf_ctrl_to_so_u[i] == NULL)
                continue;
		    sizeOf_to_so = sizeof (buf_to_so_t);
                    ret = buf_io_v(uvp_to_ctrl->buf_ctrl_to_so_u[i],
			    (char *)uvp_to_ctrl->buf_to_so_u[i], &sizeOf_to_so, uvp_to_ctrl->uvp_ctrl->ioflog);
		    if (ret != 0) {
			    printf("TO: kadr %d, buf_io_v error %d for Mb to ВМ%d\n",
                    uvp_to_ctrl->globals->nk, ret, i);
		    }

		    SET_EVENT(uvp_to_ctrl->buf_ctrl_to_so_u[i]->event);
        }
#endif
        fflush(stdout);

        if (!uvp_to_ctrl->globals->pnk1)
            uvp_to_ctrl->globals->pnk1 = 1;

        return stop;
}

void
UVP_to_ctrl_kadr(UVP_TO_CTRL_t *uvp_to_ctrl)
{
    piel_t              *ukils = uvp_to_ctrl->globals->ukils;
#ifndef KBO_2D_SO
    get_eils(sd_ob_t, SD_ob, ukils);
#endif
#ifndef _PKOOI_O2
    FILE                *data_file;
#endif
    int                 stop = 0;
    int                 so_flag = 1;
#ifdef _PKOOI_O2
    int                 mode = uvp_to_ctrl->mode;
#endif

#ifndef KBO_2D_SO
#ifndef _PKOOI_O2
    /* Подыгрыш приема от ЦБК массива И10 */

    if((data_file = fopen("i10.bin", "rb")) == NULL) {
        printf("Ошибка открытия файла i10.bin\n");
        // return -1;
        SD_ob->p_buf_cbk_i10 = 0;
    } else {
        fread(&SD_ob->buf_cbk_i10, sizeof (CBK_i10_t), 1, data_file);
        fclose(data_file);
        SD_ob->p_buf_cbk_i10 = 1;
    }
#endif
#endif

    if (
#ifdef _PKOOI_O2
        mode == UVP_TO_ONO ||
#endif
        uvp_to_ctrl->uvp_ctrl->input_mode == from_R1_H_film)
        so_flag = 0;

    while(1) {
        uvp_to_ctrl->globals->nk++;

        stop = UVP_to_get_kadr_data(uvp_to_ctrl);

        stop = stop || UVP_to_proc_kadr_data(uvp_to_ctrl);

        if (stop) break;

        /* Emulate time spending for processing */
//        if (uvp_to_ctrl->uvp_ctrl->input_mode == from_spec_film) {
//            rt_sleep(3 * TIME_FACTOR);
//        }
    }

#ifndef KBO_2D_SO
#ifdef _PKOOI_O2
	if (mode != UVP_TO_ONO)
#endif
		doc_rez_M32(uvp_to_ctrl->globals->buf_m32);
#endif

#ifdef _FM_PKOOI
  if (uvp_to_ctrl->buf_ctrl_to_ot) {
    /*
     * Задержка для возможности продвижения очереди выдачи
     */
    printf("delay for 7 seconds to empty the out queue\n");
    rt_sleep(7 * TIME_FACTOR);
  }
#endif

    AfterFilmActionsTO(uvp_to_ctrl->globals);

}
#endif /* !_SPO_KOY */

#endif /* !_MultiCore */

#ifdef _PKOOI_O1
void
UVP_o1_ctrl_fini(UVP_O1_CTRL_t **_uvp_o1_ctrl)
{
    UVP_O1_CTRL_t       *uvp_o1_ctrl = *_uvp_o1_ctrl;

    if (!uvp_o1_ctrl)
        return;
    if (uvp_o1_ctrl->buf_ik)
        free(uvp_o1_ctrl->buf_ik);
#ifndef _SPO_KOY
    if (uvp_o1_ctrl->buf_ctrl)
        fini_buf_ctrl_ipio(uvp_o1_ctrl->buf_ctrl, stdout);
#endif

#ifndef _SPO_KOY
    if (uvp_o1_ctrl->buf_ctrl_1ono)
        fini_buf_ctrl_ipio(uvp_o1_ctrl->buf_ctrl_1ono, stdout);
#endif
    if (uvp_o1_ctrl->buf_o1_ono)
        free(uvp_o1_ctrl->buf_o1_ono);

#ifndef _SPO_KOY
    if (uvp_o1_ctrl->buf_ctrl_1dno)
        fini_buf_ctrl_ipio(uvp_o1_ctrl->buf_ctrl_1dno, stdout);
#endif
    if (uvp_o1_ctrl->buf_o1_dno)
        free(uvp_o1_ctrl->buf_o1_dno);

#ifndef _SPO_KOY
    if (uvp_o1_ctrl->buf_ctrl_1kbo)
        fini_buf_ctrl_ipio(uvp_o1_ctrl->buf_ctrl_1kbo, stdout);
#endif
    if (uvp_o1_ctrl->buf_o1_kbo)
        free(uvp_o1_ctrl->buf_o1_kbo);

#ifndef _SPO_KOY
    if (uvp_o1_ctrl->buf_ctrl_1obz)
        fini_buf_ctrl_ipio(uvp_o1_ctrl->buf_ctrl_1obz, stdout);
#endif
    if (uvp_o1_ctrl->buf_o1_obz)
        free(uvp_o1_ctrl->buf_o1_obz);

    if (uvp_o1_ctrl->globals) {
        if (uvp_o1_ctrl->globals->ukils)
            free(uvp_o1_ctrl->globals->ukils);
        if (uvp_o1_ctrl->globals->extils)
            free(uvp_o1_ctrl->globals->extils);
        if (uvp_o1_ctrl->globals->ils)
            free(uvp_o1_ctrl->globals->ils);
        if (uvp_o1_ctrl->globals->ifpm)
            free(uvp_o1_ctrl->globals->ifpm);
        if (uvp_o1_ctrl->globals->ilstst)
            free(uvp_o1_ctrl->globals->ilstst);
        if (uvp_o1_ctrl->globals->ifpmtst)
            free(uvp_o1_ctrl->globals->ifpmtst);
        free(uvp_o1_ctrl->globals);
    }

    free(uvp_o1_ctrl);
    *_uvp_o1_ctrl = NULL;
}


int
UVP_o1_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip,
    int                 broadcast_kadr)
{
    UVP_O1_CTRL_t       *uvp_o1_ctrl;
#ifndef _SPO_KOY
    BUF_CTRL_t          *pbuf_ctrl;
    int                 nport = IPRT_PORT_GKs;
#endif
    int                 res = -1;

#ifndef STATIC_MEM_ALLOC
    if ((uvp_o1_ctrl = (UVP_O1_CTRL_t *) malloc(sizeof (UVP_O1_CTRL_t))) ==
        NULL)
    {
        perror("malloc uvp_o1_ctrl");
        goto Err_exit;
    }
    memset(uvp_o1_ctrl, 0, sizeof (UVP_O1_CTRL_t));
    uvp_ctrl->uvp_o1_ctrl = uvp_o1_ctrl;
#else
    MALLOC_0(uvp_ctrl->uvp_o1_ctrl, UVP_O1_CTRL_t, 1);
    uvp_o1_ctrl = uvp_ctrl->uvp_o1_ctrl;
#endif

    uvp_o1_ctrl->uvp_ctrl = uvp_ctrl;

    /* Инициализация управления обработкой */
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o1_ctrl->globals =(uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
        perror("O1: malloc globals");
        goto Err_exit;
    }
#else
    MALLOC_0(uvp_o1_ctrl->globals, uvp_glob_t, 1);
#endif
    if ((res = uvp_init_o1(uvp_o1_ctrl->globals))) {
        puts("O1: uvp_init_so error");
        goto Err_exit;
    }

    uvp_o1_ctrl->buf_ik_sz = I15_SIZE_BUF;
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o1_ctrl->buf_ik =
            (char *) malloc(uvp_o1_ctrl->buf_ik_sz)) == NULL) {
         perror("O1: malloc buf_mem");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o1_ctrl->buf_ik, char, uvp_o1_ctrl->buf_ik_sz);
#endif

    /*
     * Инициализация асинхронного процесса сетевого обмена с УИС
     */
    if (uvp_o1_ctrl->uvp_ctrl->Film_dir != NULL)
        uvp_o1_ctrl->kadrs_from_files = 1;
#ifndef _SPO_KOY
    if (ip == NULL) {
        /* Работа по фильму IK15 */
#ifdef _PKOOI_CIM
      if (!int4cimit_bo || int4cimit_bo->mode_int4cimit != rtlO1_modeI4C)
#endif
        uvp_o1_ctrl->kadrs_from_files = 1;
        if (uvp_o1_ctrl->kadrs_from_files && uvp_o1_ctrl->uvp_ctrl->Film_dir == NULL) {
            puts("O1: when ip == NULL, Film_dir == NULL too error");
            goto Err_exit;
        }
        pbuf_ctrl = NULL;
    } else if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip, nport,
            broadcast_kadr? SOCK_DGRAM: SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            UIS_NUM_BUF, I15_SIZE_BUF,
            UIS_EVENT_DELAY, uvp_o1_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O1: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_o1_ctrl->buf_ctrl = pbuf_ctrl;
    uvp_o1_ctrl->broadcast_kadr = broadcast_kadr;
#endif
    /*
     * Инициализация асинхронного процесса сетевого обмена с УO2
     * для покадровой выдачи результатов распаковки кадра ИК-15
     */

#ifndef _SPO_KOY
   if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_1ONO, SOCK_STREAM, 1,
            2, 0 /* to0from1 */,
            O1_NUM_BUF, sizeof (buf_o1_ono_t),
            O1_EVENT_DELAY, uvp_o1_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("1ONO: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_o1_ctrl->buf_ctrl_1ono = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o1_ctrl->buf_o1_ono =(buf_o1_ono_t *) malloc(sizeof (buf_o1_ono_t))) == NULL) {
        perror("1ONO: malloc buf_o1_ono");
        goto Err_exit;
    }
#else
#ifndef _SPO_KOY
    MALLOC(uvp_o1_ctrl->buf_o1_ono, buf_o1_ono_t, 1);
#else
    // The pointer should be set in kooi_O1_proc()
#endif
#endif

#ifndef _SPO_KOY
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_1DNO, SOCK_STREAM, 1,
            2, 0 /* to0from1 */,
            O1_NUM_BUF, sizeof (buf_o1_dno_t),
            O1_EVENT_DELAY, uvp_o1_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("1DNO: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_o1_ctrl->buf_ctrl_1dno = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o1_ctrl->buf_o1_dno =(buf_o1_dno_t *) malloc(sizeof (buf_o1_dno_t))) == NULL) {
        perror("1DNO: malloc buf_o1_dno");
        goto Err_exit;
    }
#else
#ifndef _SPO_KOY
    MALLOC(uvp_o1_ctrl->buf_o1_dno, buf_o1_dno_t, 1);
#else
    // The pointer should be set in kooi_O1_proc()
#endif
#endif

#ifndef _SPO_KOY
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_1KBO, SOCK_STREAM, 1,
            2, 0 /* to0from1 */,
            O1_NUM_BUF, sizeof (buf_o1_kbo_t),
            O1_EVENT_DELAY, uvp_o1_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("1KBO: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_o1_ctrl->buf_ctrl_1kbo = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o1_ctrl->buf_o1_kbo =(buf_o1_kbo_t *) malloc(sizeof (buf_o1_kbo_t))) == NULL) {
        perror("1KBO: malloc buf_o1_kbo");
        goto Err_exit;
    }
#else
#ifndef _SPO_KOY
    MALLOC(uvp_o1_ctrl->buf_o1_kbo, buf_o1_kbo_t, 1);
#else
    // The pointer should be set in kooi_O1_proc()
#endif
#endif

#ifndef _SPO_KOY
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_1OBZ, SOCK_STREAM, 1,
            2, 0 /* to0from1 */,
            O1_NUM_BUF, sizeof (buf_o1_obz_t),
            O1_EVENT_DELAY, uvp_o1_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("1OBZ: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_o1_ctrl->buf_ctrl_1obz = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o1_ctrl->buf_o1_obz =(buf_o1_obz_t *) malloc(sizeof (buf_o1_obz_t))) == NULL) {
        perror("1OBZ: malloc buf_o1_obz");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o1_ctrl->buf_o1_obz, buf_o1_obz_t, 1);
#endif

#ifdef _PKOOI_CIM
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_1CIM, SOCK_STREAM, 1,
            2, 0 /* to0from1 */,
            O1_NUM_BUF, sizeof (buf_o1_cim_t),
            O1_EVENT_DELAY, uvp_o1_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("1CIM: init_buf_ctrl_ipio error");
        goto Err_exit;
    }
    uvp_o1_ctrl->buf_ctrl_1cim = pbuf_ctrl;
    if ((uvp_o1_ctrl->buf_o1_cim =(buf_o1_cim_t *) malloc(sizeof (buf_o1_cim_t))) == NULL) {
        perror("1CIM: malloc buf_o1_kbo");
        goto Err_exit;
    }
#endif

    if ((res = IniActionsO1(uvp_o1_ctrl->uvp_ctrl))) {
        puts("O1: IniActionsO1() failed");
        goto Err_exit;
    }

    return 0;

Err_exit:
#ifndef _SPO_KOY
    UVP_o1_ctrl_fini(&uvp_ctrl->uvp_o1_ctrl);
#endif
    return res;
}


void
UVP_o1_proc_kadr(UVP_O1_CTRL_t *uvp_o1_ctrl)
{
    BeforeKadrActionsO1(uvp_o1_ctrl);

    KadrDataProcessing(uvp_o1_ctrl->globals);

    /* Подготовка выдачи результатов */
    AfterKadrActionsO1(uvp_o1_ctrl);

    return;
}

#ifndef _SPO_KOY
void
UVP_o1_ctrl_kadr(
    UVP_O1_CTRL_t *uvp_o1_ctrl)
{
#ifdef _BUF_CTRL
    BUF_CTRL_t          *buf_ctrl = uvp_o1_ctrl->buf_ctrl;
    BUF_CTRL_t          *buf_ctrl_o1_o2;
    int                 nokadr_count;
    int                 sizeBuf;
    int                 sizeOf_o1_o2;
    unsigned int        ret;
    RT_STAMP_t          nktime;
#endif
    RT_STAMP_t          rt0, rt1, dt;
    char                rt_str[10];
#ifdef _EMULATE_RT
    int                 t_delay;
#endif

	while(1) {
        uvp_o1_ctrl->globals->nk++;

        rt0 = rt_stamp();

        if (!uvp_o1_ctrl->kadrs_from_files) {
        /*
         * Извлечение данных очередного кадра из очереди готовности
         * и инициация асинхронного приема данных следующего кадра
         */
            printf("O1 %s: checking for kadr %d\n",
                onlytime(rt0, rt_str), uvp_o1_ctrl->globals->nk);
#ifdef _BUF_CTRL
            nokadr_count = 0;
            do {
                sizeBuf = uvp_o1_ctrl->buf_ik_sz;

                ret = buf_io_v(buf_ctrl,
                    uvp_o1_ctrl->buf_ik, &sizeBuf, uvp_o1_ctrl->uvp_ctrl->ioflog);

                nktime = rt_stamp();

                SET_EVENT(buf_ctrl->event);

                if (ret != 0) {
                    nokadr_count++;
                    if ((nokadr_count % 7) == 7) {
                        printf("O1 %s: %d secs no data for kadr %d\n",
                            onlytime(nktime, rt_str), nokadr_count, uvp_o1_ctrl->globals->nk);
                    }
                    fflush(stdout);
                    rt_sleep(1 * TIME_FACTOR);
                }
            } while(ret != 0);
            SET_EVENT(buf_ctrl->event);

            /*
             * Печать статистики процесса приема
             */
//            print_state_stat(&buf_ctrl->iprt_stst, "send IPC", stdout);
//            print_buf_ctrl_stat(buf_ctrl, stdout);
#endif
        } else {
            get_next_ik(uvp_o1_ctrl);
            if (uvp_o1_ctrl->globals->stop)
                break;
        }

        rt1 = rt_stamp();
        dt = rt_stamp_minus(rt1, rt0);
        printf("O1 %s: kadr %d waited for %d mls\n",
            onlytime(rt1, rt_str), uvp_o1_ctrl->globals->nk, RT2MLS(dt));

        /*
         * Обработка кадра
         */
        UVP_o1_proc_kadr(uvp_o1_ctrl);

#ifdef _BUF_CTRL
        buf_ctrl_o1_o2 = uvp_o1_ctrl->buf_ctrl_1ono;
        if (buf_ctrl_o1_o2) {
            sizeOf_o1_o2 = sizeof (buf_o1_ono_t);
            ret = buf_io_v(buf_ctrl_o1_o2,
                (char *)uvp_o1_ctrl->buf_o1_ono, &sizeOf_o1_o2, uvp_o1_ctrl->uvp_ctrl->ioflog);

            if (ret) {
                puts("1ONO: buf_io_v error");
                exit(1);
            }

            SET_EVENT(buf_ctrl_o1_o2->event);
        }

        buf_ctrl_o1_o2 = uvp_o1_ctrl->buf_ctrl_1dno;
        if (buf_ctrl_o1_o2) {
            sizeOf_o1_o2 = sizeof (buf_o1_dno_t);
            ret = buf_io_v(buf_ctrl_o1_o2,
                (char *)uvp_o1_ctrl->buf_o1_dno, &sizeOf_o1_o2, uvp_o1_ctrl->uvp_ctrl->ioflog);

            if (ret) {
                puts("1DNO: buf_io_v error");
                exit(1);
            }

            SET_EVENT(buf_ctrl_o1_o2->event);
        }

        buf_ctrl_o1_o2 = uvp_o1_ctrl->buf_ctrl_1kbo;
        if (buf_ctrl_o1_o2) {
            sizeOf_o1_o2 = sizeof (buf_o1_kbo_t);
            ret = buf_io_v(buf_ctrl_o1_o2,
                (char *)uvp_o1_ctrl->buf_o1_kbo, &sizeOf_o1_o2, uvp_o1_ctrl->uvp_ctrl->ioflog);

            if (ret) {
                puts("1KBO: buf_io_v error");
                exit(1);
            }

            SET_EVENT(buf_ctrl_o1_o2->event);
        }

#ifdef _PKOOI_CIK
        buf_ctrl_o1_o2 = uvp_o1_ctrl->buf_ctrl_1cim;
        if (buf_ctrl_o1_o2) {
            sizeOf_o1_o2 = sizeof (buf_o1_cim_t);
            ret = buf_io_v(buf_ctrl_o1_o2,
                (char *)uvp_o1_ctrl->buf_o1_cim, &sizeOf_o1_o2, uvp_o1_ctrl->uvp_ctrl->ioflog);

            if (ret) {
                puts("1KBO: buf_io_v error");
                exit(1);
            }

            SET_EVENT(buf_ctrl_o1_o2->event);
        }
#endif

        buf_ctrl_o1_o2 = uvp_o1_ctrl->buf_ctrl_1obz;
        if (buf_ctrl_o1_o2) {
            sizeOf_o1_o2 = sizeof (buf_o1_obz_t);
            ret = buf_io_v(buf_ctrl_o1_o2,
                (char *)uvp_o1_ctrl->buf_o1_obz, &sizeOf_o1_o2, uvp_o1_ctrl->uvp_ctrl->ioflog);

            if (ret) {
                puts("1OBZ: buf_io_v error");
                exit(1);
            }

            SET_EVENT(buf_ctrl_o1_o2->event);
        }
#endif
        /*
         * Задержка для эмуляции работы в РВ
         */
#ifdef _EMULATE_RT
        if (uvp_o1_ctrl->kadrs_from_files) {
            rt1 = rt_stamp();
            dt = rt_stamp_minus(rt1, rt0);
            t_delay = RT_SECS(dt);
            if (t_delay < 4) {
                printf("delay for %d seconds to emulate RT\n", (4 - t_delay));
                rt_sleep((4 - t_delay) * TIME_FACTOR);
            }
        }
#endif

        fflush(stdout);
    }
	doc_rez_M32(uvp_o1_ctrl->globals->buf_m32);
}
#endif
#endif

#ifdef _PKOOI_O2
void
UVP_o2_ctrl_fini(UVP_O2_CTRL_t **_uvp_o2_ctrl)
{
    UVP_O2_CTRL_t       *uvp_o2_ctrl = *_uvp_o2_ctrl;

    if (!uvp_o2_ctrl)
        return;
    if (uvp_o2_ctrl->globals->buf_m32)
        doc_rez_M32(uvp_o2_ctrl->globals->buf_m32);

#ifndef _SPO_KOY
    if (uvp_o2_ctrl->buf_ctrl_o2_o3)
        fini_buf_ctrl_ipio(uvp_o2_ctrl->buf_ctrl_o2_o3, stdout);
#endif
    if (uvp_o2_ctrl->buf_obz_onn)
        free(uvp_o2_ctrl->buf_obz_onn);
#ifndef _SPO_KOY
    if (uvp_o2_ctrl->buf_ctrl_o2_ono)
        fini_buf_ctrl_ipio(uvp_o2_ctrl->buf_ctrl_o2_ono, stdout);
#endif
    if (uvp_o2_ctrl->b2_ono_obz)
        free(uvp_o2_ctrl->b2_ono_obz);
#ifndef _SPO_KOY
    if (uvp_o2_ctrl->buf_ctrl_o2_dno)
        fini_buf_ctrl_ipio(uvp_o2_ctrl->buf_ctrl_o2_dno, stdout);
#endif
    if (uvp_o2_ctrl->b2_dno_obz)
        free(uvp_o2_ctrl->b2_dno_obz);
#ifndef _SPO_KOY
    if (uvp_o2_ctrl->buf_ctrl_o2_kbo)
        fini_buf_ctrl_ipio(uvp_o2_ctrl->buf_ctrl_o2_kbo, stdout);
#endif
    if (uvp_o2_ctrl->b2_kbo_obz)
        free(uvp_o2_ctrl->b2_kbo_obz);
#ifndef _SPO_KOY
    if (uvp_o2_ctrl->buf_ctrl_o1_obz)
        fini_buf_ctrl_ipio(uvp_o2_ctrl->buf_ctrl_o1_obz, stdout);
#endif
   if (uvp_o2_ctrl->b2_o1_obz)
        free(uvp_o2_ctrl->b2_o1_obz);
#if !defined _MultiCore && defined _FM_PKOOI
    if (uvp_o2_ctrl->buf_o2_ot)
        free(uvp_o2_ctrl->buf_o2_ot);
#endif

    free(uvp_o2_ctrl);
    *_uvp_o2_ctrl = NULL;
}

int
UVP_o2_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip_o1,
    char                *ip_kbo,
    char                *ip_ono,
    char                *ip_dno)
{
    UVP_O2_CTRL_t       *uvp_o2_ctrl;
#ifndef _SPO_KOY
    BUF_CTRL_t          *pbuf_ctrl;
#endif
    int                 res;

#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl = (UVP_O2_CTRL_t *) malloc(sizeof (UVP_O2_CTRL_t))) ==
        NULL)
    {
        perror("malloc uvp_o2_ctrl");
        goto Err_exit;
    }
    uvp_ctrl->uvp_o2_ctrl = uvp_o2_ctrl;
#else
    MALLOC(uvp_ctrl->uvp_o2_ctrl, UVP_O2_CTRL_t, 1);
    uvp_o2_ctrl = uvp_ctrl->uvp_o2_ctrl;
#endif
    memset(uvp_o2_ctrl, 0, sizeof (UVP_O2_CTRL_t));

    uvp_o2_ctrl->uvp_ctrl = uvp_ctrl;

    /* Инициализация управления обработкой */
#ifndef STATIC_MEM_ALLOC
   if ((uvp_o2_ctrl->globals =(uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
        perror("O2: malloc globals");
        goto Err_exit;
    }
#else
    MALLOC_0(uvp_o2_ctrl->globals, uvp_glob_t, 1);
#endif
    if ((res = uvp_init_o2(uvp_o2_ctrl->globals))) {
        puts("O2: uvp_init_o2 error");
        goto Err_exit;
    }

    uvp_o2_ctrl->globals->nk = 0;

#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl->buf_o2_kt = (char *)malloc(BUF_O2_KT_MAX_SZ)) == NULL) {
        perror("O2: malloc buf_o2_kt");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o2_ctrl->buf_o2_kt, char, BUF_O2_KT_MAX_SZ);
#endif

    /*
     * Инициализация асинхронного процесса сетевого обмена с УO3
     * для покадровой выдачи результатов ПКООИ-О2
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_O2, SOCK_STREAM, 1,
            1, 0 /* to0from1 */,
            O2_NUM_BUF, sizeof (buf_obz_onn_t),
            O2_EVENT_DELAY, uvp_o2_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O2: init_buf_ctrl_ipio(O2) error");
        goto Err_exit;
    }
    uvp_o2_ctrl->buf_ctrl_o2_o3 = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl->buf_obz_onn =(buf_obz_onn_t *) malloc(sizeof (buf_obz_onn_t))) == NULL) {
        perror("O2: malloc buf_obz_onn");
        goto Err_exit;
    }
#else
    MALLOC_0(uvp_o2_ctrl->buf_obz_onn, buf_obz_onn_t, 1);
#endif

    /*
     * Инициализация асинхронного процесса сетевого обмена с УO1
     * для покадрового приема результатов распаковки очередного кадра
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
  if (ip_o1) {
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip_o1, IPRT_PORT_1OBZ, SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            O1_NUM_BUF, sizeof (buf_ono_obz_t),
            O1_EVENT_DELAY, uvp_o2_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O2: init_buf_ctrl_ipio(O1) error");
        goto Err_exit;
    }
  } else {
      if (ip_kbo || ip_ono || ip_dno) {
        puts("O2: ip_o1 == NULL when (ip_kbo || ip_ono || ip_dno) != NULL error");
        goto Err_exit;
      }
      if (uvp_o2_ctrl->uvp_ctrl->Film_dir == NULL) {
        puts("O2: all ip_... == NULL  but Film_dir == NULL too error");
        goto Err_exit;
      }
      uvp_o2_ctrl->kadrs_from_files = 1;
      uvp_o2_ctrl->globals->nk = uvp_o2_ctrl->uvp_ctrl->nk1 - 1;
  }
    uvp_o2_ctrl->buf_ctrl_o1_obz = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl->b2_o1_obz =(b2_o1_obz_t *) malloc(sizeof (b2_o1_obz_t))) == NULL) {
        perror("O2: malloc b2_o1_obz");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o2_ctrl->b2_o1_obz, b2_o1_obz_t, 1);
#endif
    memset(&uvp_o2_ctrl->b2_o1_obz->bst, 0, sizeof (buf_io_stat_t));

    /*
     * Инициализация асинхронного процесса сетевого обмена с УO2 KBO
     * для покадрового приема результатов канала КБО ПКООИ-О2
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
  if (ip_kbo) {
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip_kbo, IPRT_PORT_KBO, SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            KBO_NUM_BUF, sizeof (buf_kbo_obz_t),
            KBO_EVENT_DELAY, uvp_o2_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O2: init_buf_ctrl_ipio(KBO) error");
        goto Err_exit;
    }
  } else if (ip_o1 || ip_ono || ip_dno) {
        puts("O2: ip_kbo == NULL when (ip_o1 || ip_ono || ip_dno) != NULL error");
        goto Err_exit;
  }
    uvp_o2_ctrl->buf_ctrl_o2_kbo = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl->b2_kbo_obz =(b2_kbo_obz_t *) malloc(sizeof (b2_kbo_obz_t))) == NULL) {
        perror("O2: malloc b2_kbo_obz");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o2_ctrl->b2_kbo_obz, b2_kbo_obz_t, 1);
#endif
    memset(&uvp_o2_ctrl->b2_kbo_obz->bst, 0, sizeof (buf_io_stat_t));

    /*
     * Инициализация асинхронного процесса сетевого обмена с УO2 ONO
     * для покадрового приема результатов канала ОНО ПКООИ-О2
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
  if (ip_ono) {
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip_ono, IPRT_PORT_ONO, SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            ONO_NUM_BUF, sizeof (buf_ono_obz_t),
            ONO_EVENT_DELAY, uvp_o2_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O2: init_buf_ctrl_ipio(ONO) error");
        goto Err_exit;
    }
  } else if (ip_o1 || ip_kbo || ip_dno) {
        puts("O2: ip_ono == NULL when (ip_o1 || ip_kbo || ip_dno) != NULL error");
        goto Err_exit;
  }
    uvp_o2_ctrl->buf_ctrl_o2_ono = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl->b2_ono_obz =(b2_ono_obz_t *) malloc(sizeof (b2_ono_obz_t))) == NULL) {
        perror("O2: malloc b2_ono_obz");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o2_ctrl->b2_ono_obz, b2_ono_obz_t, 1);
#endif
    memset(&uvp_o2_ctrl->b2_ono_obz->bst, 0, sizeof (buf_io_stat_t));

    /*
     * Инициализация асинхронного процесса сетевого обмена с УO2 ONO
     * для покадрового приема результатов канала ОНО ПКООИ-О2
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
  if (ip_dno) {
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip_dno, IPRT_PORT_DNO, SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            DNO_NUM_BUF, sizeof (buf_dno_obz_t),
            DNO_EVENT_DELAY, uvp_o2_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O2: init_buf_ctrl_ipio(DNO) error");
        goto Err_exit;
    }
  } else if (ip_o1 || ip_kbo || ip_ono) {
        puts("O2: ip_dno == NULL when (ip_o1 || ip_kbo || ip_ono) != NULL error");
        goto Err_exit;
  }
    uvp_o2_ctrl->buf_ctrl_o2_dno = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl->b2_dno_obz = (b2_dno_obz_t *) malloc(sizeof (b2_dno_obz_t))) == NULL) {
        perror("O2: malloc b2_dno_obz");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o2_ctrl->b2_dno_obz, b2_dno_obz_t, 1);
#endif
    memset(&uvp_o2_ctrl->b2_dno_obz->bst, 0, sizeof (buf_io_stat_t));

#ifndef _MultiCore
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o2_ctrl->buf_o2_ot = (buf_to_ot_t *) malloc(sizeof (buf_to_ot_t))) == NULL) {
        perror("malloc for gui");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o2_ctrl->buf_o2_ot, buf_to_ot_t, 1);
#endif
#endif

    if (IniActionsO2(uvp_o2_ctrl->uvp_ctrl)) {
        puts("O2: IniActionsO2() failed");
        goto Err_exit;
    }

    return 0;

Err_exit:
#ifndef _SPO_KOY
    UVP_o2_ctrl_fini(&uvp_o2_ctrl);
#endif
    return -1;
}

void
UVP_o2_proc_kadr(UVP_O2_CTRL_t *uvp_o2_ctrl)
{
    BeforeKadrActionsO2(uvp_o2_ctrl);

    KadrDataProcessing(uvp_o2_ctrl->globals);

    AfterKadrActionsO2(uvp_o2_ctrl);

    return;
}

#ifndef _SPO_KOY
void
UVP_o2_ctrl_kadr(
    UVP_O2_CTRL_t *uvp_o2_ctrl)
 {
#ifdef _BUF_CTRL
    int                 nokadr_count;
    int                 sizeOf_o2;
    unsigned int        ret, ret_ono, ret_kbo;
    RT_STAMP_t          nktime, rt1, dt;
#endif
    RT_STAMP_t          rt0;
    char                rt_str[10];

    while(1) {
        uvp_o2_ctrl->globals->nk++;

      if (uvp_o2_ctrl->kadrs_from_files) {

          Read_ooi_buf(uvp_o2_ctrl->uvp_ctrl->Film_dir, "ONO", uvp_o2_ctrl->globals->key_name, uvp_o2_ctrl->globals->nk,
              &uvp_o2_ctrl->b2_ono_obz->bufs[0], sizeof (buf_ono_obz_t),
              &uvp_o2_ctrl->globals->stop);
          uvp_o2_ctrl->b2_ono_obz->bst.nbuf = (uvp_o2_ctrl->globals->stop)? 0: 1;

          Read_ooi_buf(uvp_o2_ctrl->uvp_ctrl->Film_dir, "KBO", uvp_o2_ctrl->globals->key_name, uvp_o2_ctrl->globals->nk,
              &uvp_o2_ctrl->b2_kbo_obz->bufs[0], sizeof (buf_kbo_obz_t),
              &uvp_o2_ctrl->globals->stop);
          uvp_o2_ctrl->b2_kbo_obz->bst.nbuf = (uvp_o2_ctrl->globals->stop)? 0: 1;

          Read_ooi_buf(uvp_o2_ctrl->uvp_ctrl->Film_dir, "DNO", uvp_o2_ctrl->globals->key_name, uvp_o2_ctrl->globals->nk,
              &uvp_o2_ctrl->b2_dno_obz->bufs[0], sizeof (buf_dno_obz_t),
              &uvp_o2_ctrl->globals->stop);
          uvp_o2_ctrl->b2_dno_obz->bst.nbuf = (uvp_o2_ctrl->globals->stop)? 0: 1;

          Read_ooi_buf(uvp_o2_ctrl->uvp_ctrl->Film_dir, "O1", uvp_o2_ctrl->globals->key_name, uvp_o2_ctrl->globals->nk,
              &uvp_o2_ctrl->b2_o1_obz->bufs[0], sizeof (buf_o1_obz_t),
              &uvp_o2_ctrl->globals->stop);
          uvp_o2_ctrl->b2_o1_obz->bst.nbuf = (uvp_o2_ctrl->globals->stop)? 0: 1;
          if (uvp_o2_ctrl->globals->stop)
              break;
      } else {

        rt0 = rt_stamp();

        /*
         * Извлечение данных очередного кадра из очереди готовности
         * и инициация асинхронного приема данных следующего кадра
         */
		printf("O2 %s: checking for kadr %d\n",
			onlytime(rt0, rt_str), uvp_o2_ctrl->globals->nk);
#ifdef _BUF_CTRL
		nokadr_count = 0;
		ret_ono = -1;
		ret_kbo = -1;
		do {
			if (ret_ono) {
				sizeOf_o2 = sizeof (buf_ono_obz_t);

                                ret_ono = buf_io_v(uvp_o2_ctrl->buf_ctrl_o2_ono,
					(char *)&uvp_o2_ctrl->b2_ono_obz->bufs[0], &sizeOf_o2, uvp_o2_ctrl->uvp_ctrl->ioflog);

				SET_EVENT(uvp_o2_ctrl->buf_ctrl_o2_ono->event);
			}

			if (ret_kbo) {
				sizeOf_o2 = sizeof (buf_kbo_obz_t);

                                ret_kbo = buf_io_v(uvp_o2_ctrl->buf_ctrl_o2_kbo,
					(char *)&uvp_o2_ctrl->b2_kbo_obz->bufs[0], &sizeOf_o2, uvp_o2_ctrl->uvp_ctrl->ioflog);

				SET_EVENT(uvp_o2_ctrl->buf_ctrl_o2_kbo->event);
			}
			nktime = rt_stamp();

			if (ret_ono || ret_kbo) {
				nokadr_count++;
				if ((nokadr_count % 7) == 6) {
					printf("O2 %s: %d secs no data for kadr %d\n",
						onlytime(nktime, rt_str), nokadr_count, uvp_o2_ctrl->globals->nk);
				}
				fflush(stdout);
//				rt_sleep(1 * TIME_FACTOR);
			}
		} while (ret_ono /*|| ret_kbo*/);

		/*
		 * Печать статистики процесса приема
		 */
//        print_state_stat(&uvp_o2_ctrl->buf_ctrl_o2_obz->iprt_stst, "send IPC", stdout);
//        print_buf_ctrl_stat(uvp_o2_ctrl->buf_ctrl_o2_obz, stdout);

        rt1 = rt_stamp();
        dt = rt_stamp_minus(rt1, rt0);
        printf("O2 %s: kadr %d waited for %d mls\n",
            onlytime(rt1, rt_str), uvp_o2_ctrl->globals->nk, RT2MLS(dt));
#endif
      }

        /*
         * Обработка кадра
         */
        UVP_o2_proc_kadr(uvp_o2_ctrl);

#ifdef _BUF_CTRL
        /*
         * Выдача объединенных результатов одного ИУН
         */

		sizeOf_o2 = sizeof (buf_obz_onn_t);
                ret = buf_io_v(uvp_o2_ctrl->buf_ctrl_o2_o3,
			(char *)uvp_o2_ctrl->buf_obz_onn, &sizeOf_o2, uvp_o2_ctrl->uvp_ctrl->ioflog);

		if (ret) {
			puts("O2: buf_io_v(o2_o3) error");
			exit(1);
		}

		SET_EVENT(uvp_o2_ctrl->buf_ctrl_o2_o3->event);
#endif
        /* Emulate time spending for RT */
//        if (uvp_o2_ctrl->kadrs_from_files) {
//            rt_sleep(3 * TIME_FACTOR);
//        }
	}

	fflush(stdout);
}
#endif
#endif

#ifdef _PKOOI_O3
void
UVP_o3_ctrl_fini(UVP_O3_CTRL_t **_uvp_o3_ctrl)
{
    UVP_O3_CTRL_t       *uvp_o3_ctrl = *_uvp_o3_ctrl;

    if (!uvp_o3_ctrl)
        return;
    /*if (uvp_o3_ctrl->globals->buf_m32)
        doc_rez_M32(uvp_o3_ctrl->globals->buf_m32);*/

#ifndef _SPO_KOY
    if (uvp_o3_ctrl->buf_ctrl_o2_o3)
        fini_buf_ctrl_ipio(uvp_o3_ctrl->buf_ctrl_o2_o3, stdout);
#endif
    if (uvp_o3_ctrl->BUF_OBZ_ONN)
        free(uvp_o3_ctrl->BUF_OBZ_ONN);
#ifndef _SPO_KOY
    if (uvp_o3_ctrl->buf_ctrl_o3_kskp)
        fini_buf_ctrl_ipio(uvp_o3_ctrl->buf_ctrl_o3_kskp, stdout);
#endif
    if (uvp_o3_ctrl->Bnak)
        free(uvp_o3_ctrl->Bnak);

    free(uvp_o3_ctrl);
    *_uvp_o3_ctrl = NULL;
}

int
UVP_o3_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip_o2)
{
    UVP_O3_CTRL_t       *uvp_o3_ctrl;
#ifndef _SPO_KOY
    BUF_CTRL_t          *pbuf_ctrl;
#endif
    int                 res;

#ifndef STATIC_MEM_ALLOC
    if ((uvp_o3_ctrl = (UVP_O3_CTRL_t *) malloc(sizeof (UVP_O3_CTRL_t))) ==
        NULL)
    {
        perror("malloc uvp_o3_ctrl");
        goto Err_exit;
    }
    uvp_ctrl->uvp_o3_ctrl = uvp_o3_ctrl;
#else
    MALLOC(uvp_ctrl->uvp_o3_ctrl, UVP_O3_CTRL_t, 1);
    uvp_o3_ctrl = uvp_ctrl->uvp_o3_ctrl;
#endif
    memset(uvp_o3_ctrl, 0, sizeof (UVP_O3_CTRL_t));

    uvp_o3_ctrl->uvp_ctrl = uvp_ctrl;

    /* Инициализация управления обработкой */
#ifndef STATIC_MEM_ALLOC
   if ((uvp_o3_ctrl->globals =(uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
        perror("O3: malloc globals");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o3_ctrl->globals, uvp_glob_t, 1);
#endif
    if ((res = uvp_init_o3(uvp_o3_ctrl->globals))) {
        puts("O3: uvp_init_o3 error");
        goto Err_exit;
    }

    uvp_o3_ctrl->globals->nk = 0;

    /*
     * Инициализация асинхронного процесса сетевого обмена с ПК-С
     * для покадровой выдачи результатов ПКООИ-О3
     */
#ifndef _SPO_KOY
    pbuf_ctrl = NULL;
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_O3, SOCK_STREAM, 1,
            1, 0 /* to0from1 */,
            O3_NUM_BUF, sizeof (Bnak_t),
            O3_EVENT_DELAY, uvp_o3_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O3: init_buf_ctrl_ipio(O3) error");
        goto Err_exit;
    }
    uvp_o3_ctrl->buf_ctrl_o3_kskp = pbuf_ctrl;
#endif
#ifndef STATIC_MEM_ALLOC
    if ((uvp_o3_ctrl->Bnak = (Bnak_t *)malloc(sizeof (Bnak_t))) == NULL) {
        perror("O3: malloc Bnak");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o3_ctrl->Bnak, Bnak_t, 1);
#endif

#ifndef STATIC_MEM_ALLOC
    if ((uvp_o3_ctrl->buf_o3_kt = (char *)malloc(BUF_O3_KT_MAX_SZ)) == NULL) {
        perror("O3: malloc buf_o3_kt");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o3_ctrl->buf_o3_kt, char, BUF_O3_KT_MAX_SZ);
#endif
    /*
     * Инициализация асинхронного процесса сетевого обмена с УO2
     * для покадрового приема результатов ПКООИ-О2
     */
#ifndef _SPO_KOY
   pbuf_ctrl = NULL;
  if (ip_o2) {
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip_o2, IPRT_PORT_O2, SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            O2_NUM_BUF, sizeof (buf_obz_onn_t),
            O2_EVENT_DELAY, uvp_o3_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("O3: init_buf_ctrl_ipio(O3) error");
        goto Err_exit;
    }
  } else {
      if (uvp_o3_ctrl->uvp_ctrl->Film_dir == NULL) {
        puts("O3: ip_o2 == NULL but Film_dir == NULL error");
        goto Err_exit;
      }
      uvp_o3_ctrl->kadrs_from_files = 1;
      uvp_o3_ctrl->globals->nk = uvp_o3_ctrl->uvp_ctrl->nk1 - 1;
  }
    uvp_o3_ctrl->buf_ctrl_o2_o3 = pbuf_ctrl;
#endif

#ifndef STATIC_MEM_ALLOC
    if ((uvp_o3_ctrl->BUF_OBZ_ONN = (BUF_OBZ_ONN_t *)malloc(sizeof (BUF_OBZ_ONN_t) * Napr_max)) == NULL) {
        perror("O3: malloc BUF_OBZ_ONN");
        goto Err_exit;
    }
#else
    MALLOC(uvp_o3_ctrl->BUF_OBZ_ONN, BUF_OBZ_ONN_t, Napr_max);
#endif

    if (IniActionsO3(uvp_o3_ctrl->uvp_ctrl)) {
        puts("O3: IniActionsO3() failed");
        goto Err_exit;
    }

	return 0;

Err_exit:
#ifndef _SPO_KOY
    UVP_o3_ctrl_fini(&uvp_o3_ctrl);
#endif
    return -1;
}

void
UVP_o3_proc_kadr(UVP_O3_CTRL_t *uvp_o3_ctrl)
{
    BeforeKadrActionsO3(uvp_o3_ctrl);

    KadrDataProcessing(uvp_o3_ctrl->globals);

    /* Выдача объединенных результатов нескольких ИУН */
    AfterKadrActionsO3(uvp_o3_ctrl);

    return;
}

#ifndef _SPO_KOY

void
UVP_o3_next_kadr(char *Film_dir, char *key_name, BUF_OBZ_ONN_t *BOO, unsigned *nk, int *stop, double Tk)
{
    BOO->p = 0;
    do {
        Read_ooi_buf(Film_dir, "O2", key_name, ++(*nk),
            &BOO->Buf_obz_onn[BOO->p], sizeof (buf_obz_onn_t), stop);
    } while (!*stop && BOO->Buf_obz_onn[BOO->p].Tk < Tk);
    if (*stop)
        return;
    ++BOO->p;

    Read_ooi_buf(Film_dir, "O2", key_name, *nk + 1,
        &BOO->Buf_obz_onn[BOO->p], sizeof (buf_obz_onn_t), stop);
    if (!*stop && BOO->Buf_obz_onn[BOO->p].Tk < Tk + 5) {
        ++BOO->p;
        ++(*nk);
    } else if (*stop)
        *stop = 0;
}

void
UVP_o3_ctrl_kadr(
    UVP_O3_CTRL_t *uvp_o3_ctrl)
{
#ifdef _BUF_CTRL
    int                 nokadr_count;
    int                 sizeOf_o2_o3;
    int                 sizeOf_o3_cs;
    unsigned int        ret;
    RT_STAMP_t          nktime, rt1, dt;
#endif
    RT_STAMP_t          rt0;
    char                rt_str[10];

    while(1) {
        uvp_o3_ctrl->globals->nk++;

      if (uvp_o3_ctrl->kadrs_from_files) {
          UVP_o3_next_kadr(uvp_o3_ctrl->uvp_ctrl->Film_dir, uvp_o3_ctrl->globals->key_name,
              &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou - 1],
              &uvp_o3_ctrl->nk, &uvp_o3_ctrl->globals->stop, uvp_o3_ctrl->Tk);
          if (uvp_o3_ctrl->globals->stop)
              break;
          if (uvp_o3_ctrl->uvp_ctrl->Film_dir_u) {
              /* 2-е направление */
              UVP_o3_next_kadr(uvp_o3_ctrl->uvp_ctrl->Film_dir_u, uvp_o3_ctrl->globals->key_name,
                  &uvp_o3_ctrl->BUF_OBZ_ONN[uvp_o3_ctrl->Nkou_u - 1],
                  &uvp_o3_ctrl->nk_u, &uvp_o3_ctrl->globals->stop, uvp_o3_ctrl->Tk);
              if (uvp_o3_ctrl->globals->stop)
                  break;
          }
          uvp_o3_ctrl->Tk += 5;
          uvp_o3_ctrl->spT = uvp_o3_ctrl->Tk;
      } else {
        rt0 = rt_stamp();

        /*
         * Извлечение данных очередного кадра из очереди готовности
         * и инициация асинхронного приема данных следующего кадра
         */
		printf("O3 %s: checking for kadr %d\n",
			onlytime(rt0, rt_str), uvp_o3_ctrl->globals->nk);
#ifdef _BUF_CTRL
		nokadr_count = 0;
		ret = -1;
		do {
            sizeOf_o2_o3 = sizeof (buf_obz_onn_t);

            ret = buf_io_v(uvp_o3_ctrl->buf_ctrl_o2_o3,
                (char *)&uvp_o3_ctrl->BUF_OBZ_ONN[0].Buf_obz_onn[0], &sizeOf_o2_o3, uvp_o3_ctrl->uvp_ctrl->ioflog);

            SET_EVENT(uvp_o3_ctrl->buf_ctrl_o2_o3->event);
			nktime = rt_stamp();

			if (ret) {
				nokadr_count++;
				if ((nokadr_count % 7) == 6) {
					printf("O3 %s: %d secs no data for kadr %d\n",
						onlytime(nktime, rt_str), nokadr_count, uvp_o3_ctrl->globals->nk);
				}
				fflush(stdout);
//				rt_sleep(1 * TIME_FACTOR);
			}
		} while (ret);

		/*
		 * Печать статистики процесса приема
		 */
//        print_state_stat(&uvp_o3_ctrl->buf_ctrl_o2_o3->iprt_stst, "send IPC", stdout);
//        print_buf_ctrl_stat(uvp_o3_ctrl->buf_ctrl_o2_o3, stdout);

        rt1 = rt_stamp();
        dt = rt_stamp_minus(rt1, rt0);
        printf("O3 %s: kadr %d waited for %d mls\n",
            onlytime(rt1, rt_str), uvp_o3_ctrl->globals->nk, RT2MLS(dt));
#endif
      }

        /*
         * Обработка кадра
         */
        UVP_o3_proc_kadr(uvp_o3_ctrl);

#ifdef _BUF_CTRL
		sizeOf_o3_cs = sizeof (Bnak_t);
                ret = buf_io_v(uvp_o3_ctrl->buf_ctrl_o3_kskp,
			(char *)uvp_o3_ctrl->Bnak, &sizeOf_o3_cs, uvp_o3_ctrl->uvp_ctrl->ioflog);

		if (ret) {
			puts("O3: buf_io_v(o3_cs) error");
			exit(1);
		}
        /* Имитация РВ при работе по фильму */
//        if (uvp_o3_ctrl->kadrs_from_files)
//            rt_sleep(4 * TIME_FACTOR);

		SET_EVENT(uvp_o3_ctrl->buf_ctrl_o3_kskp->event);
#endif
	}

	fflush(stdout);
}
#endif
#endif

#ifndef _PKOOI_O2
#if defined _FORM_IK15 || defined _FORM_IK8

#define DEF_DIR_IK15 "./filmIK15"
#define DEF_DIR_IK8 "./filmIK8"

int
IniActionsCIK(UVP_CIK_CTRL_t *uvp_cik_ctrl)
{
    uvp_glob_t *globals = uvp_cik_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    get_eils(sd_o1_t, cikSD1, ukils);
    get_eils(par_com_t, cikPar_com, ukils);
    get_eils(par_com_t, upk_cikPar_com, ukils);
    get_eils(par_IK15_t, cikPar_IK15, ukils);
    get_eils(par_IK8_t, cikPar_IK8, ukils);
    get_eils(uint8_t, cikRab, ukils);
    bufMRZ_t bufMRZ_obj, *bufMRZ = &bufMRZ_obj;
    pasport_s_t *Pasp_s = (pasport_s_t *)cikRab;

    cikSD1->Nk = 0;
	cikSD1->save_dirIK15 = DEF_DIR_IK15;
	cikSD1->save_dirIK8 = DEF_DIR_IK8;

    memcpy(cikPar_com, FPO_par->com_spk_obj, sizeof (par_com_t));
    if (uvp_cik_ctrl->uvp_ctrl->tinf_u == UPK_TINF)
        memcpy(upk_cikPar_com, FPO_par->com_upk_obj, sizeof (par_com_t));
    else
        memcpy(upk_cikPar_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
    memcpy(cikPar_IK15, &Par_IK15_obj, sizeof (par_IK15_t));
    memcpy(cikPar_IK8, &Par_IK8_obj, sizeof (par_IK8_t));

    if (uvp_cik_ctrl->uvp_ctrl->input_mode == from_FCO_film) {
        nach_vosst(Pasp_s, uvp_cik_ctrl->uvp_ctrl->Film_dir);

        CHK_MK_DIR(cikSD1->save_dirIK15, "output IK15");
        FormMRZ(1, &MRZ_obj, bufMRZ, Pasp_s, uvp_cik_ctrl->uvp_ctrl->FCOupr);
        IO_mrz(cikSD1->save_dirIK15, &bufMRZ->MRZ, 1);

	    memcpy(&cikSD1->MRZ, &bufMRZ->MRZ, sizeof (MRZ_t));

        CHK_MK_DIR(cikSD1->save_dirIK8, "output IK8");
        FormMRZ(0, &MRZ_obj, bufMRZ, Pasp_s, uvp_cik_ctrl->uvp_ctrl->FCOupr);
        IO_mrz(cikSD1->save_dirIK8, &bufMRZ->MRZ, 1);
        cikSD1->flagIK15 = 0;
        cikSD1->MCPP.p_MRZ = 1;
    } else if (uvp_cik_ctrl->uvp_ctrl->input_mode == from_IK15_film) {
        CHK_MK_DIR(cikSD1->save_dirIK15, "output IK15");
        IO_mrz(cikSD1->save_dirIK15, &uvp_cik_ctrl->uvp_ctrl->uvp_o1_ctrl->bufMRZ->MRZ, 1);
	    memcpy(&cikSD1->MRZ, &uvp_cik_ctrl->uvp_ctrl->uvp_o1_ctrl->bufMRZ->MRZ, sizeof (MRZ_t));
        cikSD1->flagIK15 = 1;
        cikSD1->MCPP.p_MRZ = 1;
    }
	cikSD1->fout_ctrl = *(fout_ctrl_t *)&uvp_ctrl->print_scale;
    return 0;
}

void
BeforeKadrActionsCIK(UVP_CIK_CTRL_t *uvp_cik_ctrl)
{
    buf_o1_cim_t        *buf_o1_cik = uvp_cik_ctrl->buf_abo_cik;
    uvp_glob_t          *globals = uvp_cik_ctrl->globals;
    piel_t              *ukils = globals->ukils;
    double              Tk_prev, Tk;
    int                 res = 0, res2 = 0;
    get_eils(sd_o1_t, cikSD1, ukils);
    get_eils(int16_t, cikX, ukils);
    get_eils(int16_t, upk_cikX, ukils);
    get_eils(b2sli_t, cik_b2sli, ukils);
    get_eils(M_VIX_t, cikM_VIX, ukils);
    get_eils(sis_bao_v_t, cikSIS_BAO_V, ukils);
    get_eils(buf_upr_UPK_t, cik_buf_upr_UPK, ukils);
    get_eils(CBK_i18_t, cik_cbk_i18, ukils);
    get_eils(uint8_t, Mzbk, ukils);

    cikSD1->Nk = buf_o1_cik->Nk;
    cikSD1->Tk = buf_o1_cik->Tk;
    Tk_prev = RT_SECS(globals->tnk) + RT_USEC(globals->tnk) / 1000000.0;
    Tk = cikSD1->Tk;

    if (Tk_prev > 0 && (Tk - Tk_prev) > 5.0) {
        /* Потеря кадра ? */
        printf("CIK: warning: kadr %d, dTk=%d, at least 1 kadr lost!\n",
            cikSD1->Nk, (int)(Tk - Tk_prev));
    }

    RT_SECS(globals->tnk) = (uint32_t)Tk;
    RT_USEC(globals->tnk) = (uint32_t)((Tk - RT_SECS(globals->tnk)) * 1000000);

    if (cikSD1->MCPP.p_MRZ == 0)
        memcpy(&cikSD1->MRZ, &buf_o1_cik->MRZ, sizeof (MRZ_t));

    memcpy(cik_b2sli, &buf_o1_cik->b2sli, sizeof (b2sli_t));
    memcpy(cikM_VIX, &buf_o1_cik->M_VIX, sizeof (M_VIX_t));
    memcpy(cikSIS_BAO_V, &buf_o1_cik->SIS_BAO_V, sizeof (sis_bao_v_t));
    memcpy(cik_buf_upr_UPK, &buf_o1_cik->buf_upr_UPK, sizeof (buf_upr_UPK_t));
    memcpy(cik_cbk_i18, &buf_o1_cik->M_VIX.cbk_i18, sizeof (CBK_i18_t));
    memcpy(Mzbk, &buf_o1_cik->Mzbk, SZOF_Mzbk);

//    memcpy(cikX, uvp_so_ctrl_s->BufKadr, uvp_so_ctrl_s->szBufKadr);
//    if (uvp_so_ctrl_u)
//        memcpy(upk_cikX, uvp_so_ctrl_u->BufKadr, uvp_so_ctrl_u->szBufKadr);
#ifdef _ZLIB_
    if (buf_o1_cik->flag_SPK) {
        res = unpackNSI(SPK_TINF, cikX,
            sizeof (short) * Nx_max * Ny_max, &buf_o1_cik->NSI);
        SaveKadrQ10(SPK_TINF, cikSD1->Nk, NULL, "filmXc", cikX);
    }
    if (buf_o1_cik->flag_UPK || buf_o1_cik->flag_FKP4) {
        res2 = unpackNSI((buf_o1_cik->flag_UPK)? UPK_TINF: FKP4_TINF, upk_cikX,
            sizeof (short) * Nx_max * Ny_upk, &buf_o1_cik->NSI);
        SaveKadrQ10((buf_o1_cik->flag_UPK)? UPK_TINF: FKP4_TINF, cikSD1->Nk, NULL, "filmXc", upk_cikX);
    }
#endif
}

void
AfterKadrActionsCIK(uvp_glob_t *globals)
{
    piel_t              *ukils = globals->ukils;
    get_eils(sd_o1_t, cikSD1, ukils);
    get_eils(par_IK15_t, cikPar_IK15, ukils);
    get_eils(uint8_t, cik_kadr_IK15, ukils);
    get_eils(par_IK8_t, cikPar_IK8, ukils);
    get_eils(uint8_t, cik_kadr_IK8, ukils);

    Save_ik(cikSD1->Nk, cik_kadr_IK15, cikPar_IK15->S, cikPar_IK15->B, cikSD1->save_dirIK15, "i15");
    Save_ik(cikSD1->Nk, cik_kadr_IK8, cikPar_IK8->n_strok, cikPar_IK8->L_str, cikSD1->save_dirIK8, "i8");
}

#endif

#ifdef _PKOOI_CIK
void
UVP_cik_ctrl_fini(UVP_CIK_CTRL_t **_uvp_cik_ctrl)
{
    UVP_CIK_CTRL_t       *uvp_cik_ctrl = *_uvp_cik_ctrl;

    if (!uvp_cik_ctrl)
        return;
    if (uvp_cik_ctrl->buf_ctrl_fmbo_cik)
        fini_buf_ctrl_ipio(uvp_cik_ctrl->buf_ctrl_fmbo_cik, stdout);
    if (uvp_cik_ctrl->buf_abo_cik)
        free(uvp_cik_ctrl->buf_abo_cik);
    if (uvp_cik_ctrl->buf_ctrl_cik_o1)
        fini_buf_ctrl_ipio(uvp_cik_ctrl->buf_ctrl_cik_o1, stdout);
    if (uvp_cik_ctrl->buf_cik_o1)
        free(uvp_cik_ctrl->buf_cik_o1);

    free(uvp_cik_ctrl);
    *_uvp_cik_ctrl = NULL;
}

void
UVP_cik_ctrl_init(
    UVP_CTRL_t          *uvp_ctrl,
    char                *ip_fmbo)
{
    UVP_CIK_CTRL_t      *uvp_cik_ctrl;
    BUF_CTRL_t          *pbuf_ctrl;
    int                 res;

    if ((uvp_cik_ctrl = (UVP_CIK_CTRL_t *) malloc(sizeof (UVP_CIK_CTRL_t))) ==
        NULL)
    {
        perror("malloc uvp_cik_ctrl");
        goto Err_exit;
    }
    memset(uvp_cik_ctrl, 0, sizeof (UVP_CIK_CTRL_t));
    uvp_ctrl->uvp_cik_ctrl = uvp_cik_ctrl;
    uvp_cik_ctrl->uvp_ctrl = uvp_ctrl;

    /* Инициализация управления обработкой */
    if ((uvp_cik_ctrl->globals =(uvp_glob_t *)calloc(1, sizeof (uvp_glob_t))) == NULL) {
        perror("CIK: malloc globals");
        goto Err_exit;
    }
    if (res = uvp_init_cik(uvp_cik_ctrl->globals)) {
        puts("CIK: uvp_init_cik error");
        goto Err_exit;
    }

    uvp_cik_ctrl->globals->nk = 0;

    /*
     * Инициализация асинхронного процесса сетевого обмена с ПКООИ-О1
     * для покадровой выдачи результатов КИК (ПК формирования ИК-15)
     */
    pbuf_ctrl = NULL;
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(NULL, IPRT_PORT_CIK, SOCK_STREAM, 1,
            1, 0 /* to0from1 */,
            CIK_NUM_BUF, sizeof (buf_o1_cim_t),
            CIK_EVENT_DELAY, uvp_cik_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("CIK: init_buf_ctrl_ipio(CIK) error");
        goto Err_exit;
    }
    uvp_cik_ctrl->buf_ctrl_cik_o1 = pbuf_ctrl;

    if ((uvp_cik_ctrl->buf_cik_o1 = (char *)malloc(IK15_SZ)) == NULL) {
        perror("CIK: malloc buf_cik_o1");
        goto Err_exit;
    }

    /*
     * Инициализация асинхронного процесса сетевого обмена с УO2
     * для покадрового приема результатов ПКООИ-О2
     */
    pbuf_ctrl = NULL;
  if (ip_fmbo) {
    if ((pbuf_ctrl =
        init_buf_ctrl_ipio(ip_fmbo, IPRT_PORT_ABO, SOCK_STREAM, 0,
            1, 1 /* to0from1 */,
            ABO_NUM_BUF, sizeof (buf_o1_cim_t),
            ABO_EVENT_DELAY, uvp_cik_ctrl->uvp_ctrl->ioflog))
            == NULL) {
        puts("CIK: init_buf_ctrl_ipio(CIK) error");
        goto Err_exit;
    }
  } else {
#ifdef _PKOOI_CIM
    if (!int4cimit_bo || int4cimit_bo->mode_int4cimit != rtlIK15_modeI4C)
#endif
      uvp_cik_ctrl->kadrs_from_files = 1;
      if (uvp_cik_ctrl->kadrs_from_files && uvp_cik_ctrl->uvp_ctrl->Film_dir == NULL) {
        puts("CIK: ip_fmbo == NULL but Film_dir == NULL error");
        goto Err_exit;
      }
  }
    uvp_cik_ctrl->buf_ctrl_fmbo_cik = pbuf_ctrl;

    if ((uvp_cik_ctrl->buf_abo_cik =(buf_o1_cim_t *) malloc(sizeof (buf_o1_cim_t))) == NULL) {
        perror("CIK: malloc buf_abo_cik");
        goto Err_exit;
    }

	IniActionsCIK(uvp_cik_ctrl);

    return;

Err_exit:
    UVP_cik_ctrl_fini(&uvp_cik_ctrl);
    exit(1);
}

void
UVP_cik_proc_kadr(UVP_CIK_CTRL_t *uvp_cik_ctrl)
{
    BeforeKadrActionsCIK(uvp_cik_ctrl);

    KadrDataProcessing(uvp_cik_ctrl->globals);

    AfterKadrActionsCIK(uvp_cik_ctrl->globals);

    return;
}

void
UVP_cik_ctrl_kadr(
    UVP_CIK_CTRL_t *uvp_cik_ctrl)
{
#ifdef _BUF_CTRL
    int                 sizeOf_fmbo_cik;
    int                 sizeOf_cik_o1;
    int                 nokadr_count;
    unsigned int        ret;
    RT_STAMP_t          nktime, rt1, dt;
#endif
    RT_STAMP_t          rt0;
    char                rt_str[10];

    while(1) {
        uvp_cik_ctrl->globals->nk++;

      if (uvp_cik_ctrl->kadrs_from_files) {
          Read_ooi_buf(uvp_cik_ctrl->uvp_ctrl->Film_dir, "FMBO", uvp_cik_ctrl->globals->key_name,
              uvp_cik_ctrl->globals->nk,
              uvp_cik_ctrl->buf_abo_cik, sizeof (*uvp_cik_ctrl->buf_abo_cik),
              &uvp_cik_ctrl->globals->stop);
          if (uvp_cik_ctrl->globals->stop)
              break;
      } else {
        rt0 = rt_stamp();

        /*
         * Извлечение данных очередного кадра из очереди готовности
         * и инициация асинхронного приема данных следующего кадра
         */
		printf("CIK %s: checking for kadr %d\n",
			onlytime(rt0, rt_str), uvp_cik_ctrl->globals->nk);
#ifdef _BUF_CTRL
		nokadr_count = 0;
		ret = -1;
		do {
            sizeOf_fmbo_cik = sizeof (buf_o1_cim_t);

            ret = buf_io_v(uvp_cik_ctrl->buf_ctrl_fmbo_cik,
                (char *)uvp_cik_ctrl->buf_abo_cik, &sizeOf_fmbo_cik, uvp_cik_ctrl->uvp_ctrl->ioflog);

            SET_EVENT(uvp_cik_ctrl->buf_ctrl_fmbo_cik->event);
			nktime = rt_stamp();

			if (ret) {
				nokadr_count++;
				if ((nokadr_count % 7) == 6) {
					printf("CIK %s: %d secs no data for kadr %d\n",
						onlytime(nktime, rt_str), nokadr_count, uvp_cik_ctrl->globals->nk);
				}
				fflush(stdout);
				rt_sleep(1 * TIME_FACTOR);
			}
		} while (ret);

		/*
		 * Печать статистики процесса приема
		 */
//        print_state_stat(&uvp_cik_ctrl->buf_ctrl_fmbo_cik->iprt_stst, "send IPC", stdout);
//        print_buf_ctrl_stat(uvp_cik_ctrl->buf_ctrl_fmbo_cik, stdout);

        rt1 = rt_stamp();
        dt = rt_stamp_minus(rt1, rt0);
        printf("CIK %s: kadr %d waited for %d mls\n",
            onlytime(rt1, rt_str), uvp_cik_ctrl->globals->nk, RT2MLS(dt));
#endif
      }

        /*
         * Обработка кадра
         */
        UVP_cik_proc_kadr(uvp_cik_ctrl);

        /*
         * Выдача результатов
         */
#ifdef _BUF_CTRL
		sizeOf_cik_o1 = IK15_SZ;
                ret = buf_io_v(uvp_cik_ctrl->buf_ctrl_cik_o1,
			(char *)uvp_cik_ctrl->buf_cik_o1, &sizeOf_cik_o1, uvp_cik_ctrl->uvp_ctrl->ioflog);

		if (ret) {
			puts("CIK: buf_io_v(cik_o1) error");
			exit(1);
		}

		SET_EVENT(uvp_cik_ctrl->buf_ctrl_cik_o1->event);
#endif
	}

	fflush(stdout);
}
#endif
#endif

#ifndef _MultiCore
#ifndef _SPO_KOY
#ifdef _BUF_CTRL
/*
 * Печать статистики процесса выдачи
 */
void
print_last_stat(void)
{
    int                 i;

    if (p_uvp_ctrl->role == UVP_TO) {
        for (i = 0; i < p_uvp_ctrl->nvm_po; i++) {
            if (p_uvp_ctrl->uvp_to_ctrl->buf_ctrl_so_to_s[i]) {
                print_state_stat(&p_uvp_ctrl->uvp_to_ctrl->buf_ctrl_so_to_s[i]->iprt_stst,
                    "recv R1", stdout);
                print_buf_ctrl_stat(p_uvp_ctrl->uvp_to_ctrl->buf_ctrl_so_to_s[i], stdout);
            }
        }
        if (p_uvp_ctrl->uvp_to_ctrl->buf_ctrl_sli) {
            print_state_stat(&p_uvp_ctrl->uvp_to_ctrl->buf_ctrl_sli->iprt_stst,
                "recv Sli", stdout);
            print_buf_ctrl_stat(p_uvp_ctrl->uvp_to_ctrl->buf_ctrl_sli, stdout);
        }
		if (p_uvp_ctrl->role == UVP_TO_ONO)
		 AfterFilmActionsTO(p_uvp_ctrl->uvp_to_ctrl->globals);
    } else if (p_uvp_ctrl->role == UVP_SO) {
        if (p_uvp_ctrl->uvp_so_ctrl->buf_ctrl) {
            print_state_stat(&p_uvp_ctrl->uvp_so_ctrl->buf_ctrl->iprt_stst, "recv Kadr", stdout);
            print_buf_ctrl_stat(p_uvp_ctrl->uvp_so_ctrl->buf_ctrl, stdout);
        }
        if (p_uvp_ctrl->uvp_so_ctrl->buf_ctrl_so_to) {
            print_state_stat(&p_uvp_ctrl->uvp_so_ctrl->buf_ctrl_so_to->iprt_stst, "send R1", stdout);
            print_buf_ctrl_stat(p_uvp_ctrl->uvp_so_ctrl->buf_ctrl_so_to, stdout);
        }
    }
    exit(0);
}
#endif
#endif

#include <signal.h>

static int    SIGPIPE_count;
void
SIGPIPEhandler(int sig)
{
    SIGPIPE_count++;
    printf("\nSIGPIPEhandler: %d-th time got %d(SIGPIPE)\n",
        SIGPIPE_count, sig);
}

void
SIGTERMhandler(int sig)
{
    printf("\nUVP: terminated\n");
    fflush(stdout);
    exit(0);
}

void
SIGINThandler(int sig)
{
    printf("\nUVP: interrupted\n");
//    print_last_stat();
    fflush(stdout);
    exit(0);
}

void
kooiSIGinit(void) {
    signal(SIGTERM, SIGTERMhandler);
    signal(SIGINT, SIGINThandler);
#ifndef WIN32
    signal(SIGPIPE, SIGPIPEhandler);
#endif
}

#ifndef _SPO_KOY

struct _opt_ctrl {
    int                 err;
    int                 ind;
    char                *arg;
};

/*
 * Process the command line arguments like POSIX getopts() does
 */
int
uvp_get_opt(
    int                 argc,
    char                **argv,
    char                *opts,
    struct _opt_ctrl    *opt_ctrl)
{
    static int              curr_char_ind = 1;
    int                     curr_char;
    char                    *opts_p;
#define OPT_ERR(simb, cval)        if (opt_ctrl->err) { \
    fprintf(stderr, "%s%s%c\n", argv[0], simb, cval);}


    if (curr_char_ind == 1)
    {
        if (opt_ctrl->ind >= argc ||
            argv[opt_ctrl->ind][0] != '-' ||
            argv[opt_ctrl->ind][1] == '\0')
        {
            return(EOF);
        }
        else if (strcmp(argv[opt_ctrl->ind], "--") == 0)
        {
            opt_ctrl->ind++;
            return(EOF);
        }
    }

    /* Выделить очередной символ опции */
    curr_char = argv[opt_ctrl->ind][curr_char_ind];

    /* Проверить, что опция с данным символом определена */

    if (curr_char == ':' ||
      (opts_p = strchr(opts, curr_char)) == NULL)
    {
        OPT_ERR(": illegal option -- ", curr_char);

        if (argv[opt_ctrl->ind][++curr_char_ind] == '\0')
        {
            opt_ctrl->ind++;
            curr_char_ind = 1;
        }

        return('?');
    }

    /* Опция с аргументом? */
    if (*++opts_p == ':')
    {
        if (argv[opt_ctrl->ind][curr_char_ind+1] != '\0')
        {
            opt_ctrl->arg = &argv[opt_ctrl->ind++][curr_char_ind+1];
        }
        else if (++opt_ctrl->ind >= argc)
        {
            OPT_ERR(": option requires an argument -- ", curr_char);

            curr_char_ind = 1;
            return('?');
        }
        else
        {
            opt_ctrl->arg = argv[opt_ctrl->ind++];
        }

        curr_char_ind = 1;
    }

    /* Есть символ дополнительной опции? */
    else if (*opts_p == '^')
    {
        if (argv[opt_ctrl->ind][curr_char_ind+1] != '\0')
        {
            opt_ctrl->arg = &argv[opt_ctrl->ind][curr_char_ind+1];
        }
        else
        {
            opt_ctrl->arg = "^";
        }

        opt_ctrl->ind++;
        curr_char_ind = 1;
    }

    /* Опция без аргументов */
    else
    {
        if (argv[opt_ctrl->ind][++curr_char_ind] == '\0')
        {
            curr_char_ind = 1;
            opt_ctrl->ind++;
        }

        opt_ctrl->arg = NULL;
    }

    return(curr_char);
}

static void
usage(char *arg0)
{
    printf("Usage: %s [Options]\n\n", arg0);

    printf("Where:\n");
    printf("   -?                  Display usage\n");
    printf("   -r                  Specify the role (p, t, 1, 2, 3, 4)\n");
    printf("   -m                  Specify the TO mode (m, o, d, k or a)\n");
    printf("   -s <IP>             IP of the first server (f.e. Kadr generator)\n");
    printf("   -u <IP>             IP of the second server\n");
    printf("   -k <IP>             IP of the KBO server\n");
    printf("   -o <IP>             IP of the ONO server\n");
    printf("   -d <IP>             IP of the DNO server\n");
    printf("   -b                  Broadcast mode of the Kadr generator server\n");
    printf("   -n <nodes>          number of SO nodes (1-4)\n");
    printf("   -v <node>           SO node number (from 1)\n");
    printf("   -w                  additional i/o diagnostics\n");
    printf("   -f <path>           path to server's film (FCO, IK15, etc.)\n");
    printf("   -1 <path>           path to R1&H data film to use TO without SO\n");
    printf("   -p <scale>          bits' scale of TO print flags\n");
    printf("   -c                  create directories for output films if not exist\n");
}

#ifndef _FM_PKOOI
int
main
#else
gupr_t  Gupr_loc, *Gupr = &Gupr_loc;
int
fm_ctrl_init
#endif
(int argc, char *argv[])
{
#ifndef _FM_PKOOI
    UVP_CTRL_t uvp_ctrl_loc, *uvp_ctrl = &uvp_ctrl_loc;
    gupr_t  Gupr_loc, *Gupr = &Gupr_loc;
#endif
	int     role = UVP_TO;
    char    *ip = NULL, *ip2 = NULL;
    char    *ip_kbo = NULL, *ip_ono = NULL, *ip_dno = NULL;
    int     broadcast_kadr = 0;
    int     pnodes = 0;
    int     pnode = 0;
    int     nk1 = 0;
    int     iolog_flag = 0;
    int     create_film_dirs = 0;
    int     mode_to = UVP_TO_FM;
    unsigned int print_scale = 0xFFFFFFFF;

    struct _opt_ctrl opt_ctrl = {1, 1, NULL};
    int     cur_opt, cnt_opt = 0;
    char    *Film_dir = NULL, *Film_dir_u = NULL,
            *Dcim_dir = NULL, *Dcim_dir_u = NULL,
            *R1_Hdir = NULL, *R1_Hdir_u = NULL;
    FILE    *f_gupr;

    while((cur_opt = uvp_get_opt(argc, argv, "?r:m:s:u:bn:v:wf:g:1:2:cp:k:o:d:K:", &opt_ctrl)) != EOF) {
        cnt_opt++;
        switch(cur_opt) {
        case 'r':
            switch(opt_ctrl.arg[0]) {
            case 'p':
                role = UVP_SO;
                break;
            case 't':
                role = UVP_TO;
                pnode = 3;
                break;
#ifdef _PKOOI_O1
            case '1':
                role = UVP_O1;
                pnode = 3;
                break;
#endif
#ifdef _PKOOI_O2
            case '2':
                role = UVP_O2;
                pnode = 3;
                break;
#endif
#ifdef _PKOOI_O3
            case '3':
                role = UVP_O3;
                pnode = 3;
                break;
#endif
#ifdef _PKOOI_CIK
            case '4':
                role = UVP_CIK;
                pnode = 3;
                break;
#endif
            default:
                fprintf(stderr, "Option r_ole should be set to 'p|t|1|2|3|4', but not %s\n",
                    opt_ctrl.arg);
                exit(1);
                break;
            }
            break;
        case 'm':
            role = UVP_TO;
            switch(opt_ctrl.arg[0]) {
            case 'm':
                mode_to = UVP_TO_FM;
                pnode = 1;
                break;
#ifdef _PKOOI_O2
            case 'o':
                mode_to = UVP_TO_ONO;
                pnode = 0;
                break;
            case 'd':
                mode_to = UVP_TO_DNO;
                pnode = 0;
                break;
            case 'k':
                mode_to = UVP_TO_KBO;
                pnode = 1;
                break;
            case 'a':
                mode_to = UVP_TO_ABO;
                pnode = 1;
                break;
#endif
            default:
                fprintf(stderr, "Option m_ode TO should be set to 'm', 'o', 'd', 'k' or 'a', but not %s\n",
                    opt_ctrl.arg);
                exit(1);
                break;
            }
            break;
        case 's':
            ip = opt_ctrl.arg;
            break;
        case 'u':
            ip2 = opt_ctrl.arg;
            break;
        case 'k':
            ip_kbo = opt_ctrl.arg;
            break;
        case 'o':
            ip_ono = opt_ctrl.arg;
            break;
        case 'd':
            ip_dno = opt_ctrl.arg;
            break;
        case 'b':
            broadcast_kadr = 1;
            break;
        case 'n':
            pnodes = (int) strtoul (opt_ctrl.arg, NULL, 0);
            if (pnodes < 0 || pnodes > (MAX_VM_BSO + 1)) {
                fprintf(stderr, "Number of p nodes (%d) out of range 0-%d\n",
                    pnodes, MAX_VM_BSO + 1);
                exit(1);
            }
            break;
        case 'v':
            pnode = (int) strtoul (opt_ctrl.arg, NULL, 0);
            break;
        case 'w':
            iolog_flag = 1;
            break;
        case 'f':
            Film_dir = opt_ctrl.arg;
            if (Film_dir[strlen(Film_dir) - 1] == ' ')
                Film_dir[strlen(Film_dir) - 1] = 0;
            if (Film_dir[strlen(Film_dir) - 1] == '"')
                Film_dir[strlen(Film_dir) - 1] = 0;
//            pnodes = DEF_BM_PO;
            break;
        case 'g':
            Film_dir_u = opt_ctrl.arg;
            break;
        case 'K':
            nk1 = (int) strtoul (opt_ctrl.arg, NULL, 0);
            break;
        case '1':
            R1_Hdir = opt_ctrl.arg;
            break;
        case '2':
            R1_Hdir_u = opt_ctrl.arg;
            break;
        case 'c':
            create_film_dirs = 1;
            break;
        case 'p':
            print_scale = (int) strtoul (opt_ctrl.arg, NULL, 0);
            break;
        case '?':
        default:
            usage(argv[0]);
            return -1;
        }
    }

    if (cnt_opt == 0 && argc <= 1) {
        if ((f_gupr = fopen("data_gupr", "rb")) != NULL) {
            fread(Gupr, sizeof(gupr_t), 1, f_gupr);
            fclose(f_gupr);
            Film_dir = Gupr->last_path;
            if (Gupr->both_cam)
                Film_dir_u = Gupr->last_path2;
            if (Gupr->p_dcim) {
                Dcim_dir = Gupr->last_dcim;
                if (Gupr->both_cam)
                   Dcim_dir_u = Gupr->last_dcim2;
            }
		    if (!Gupr->p_vkl_po) {
                pnodes = 0;
                R1_Hdir = "R1_inp/";
                if (Gupr->both_cam)
                R1_Hdir_u = "R1_inp_2/";
            } else
                pnodes = MAX_BM_PO;
		    nk1 = Gupr->nk1;
            create_film_dirs = 1;
        } else {
            usage(argv[0]);
            return -1;
        }
    } else if (cnt_opt == 0 && argc > 1) {
        nk1 = 1;
        create_film_dirs = 1;
        pnodes = MAX_BM_PO;
        Film_dir = argv[1];
        if ( argc > 2) Film_dir_u = argv[2];
        if ( argc > 3) Dcim_dir = argv[3];
        if ( argc > 4) Dcim_dir_u = argv[4];
    }

    if ((role == UVP_SO) && (pnode < 0 || pnode >= pnodes)) {
        fprintf(stderr, "P node number (%d) out of range 0-%d\n",
            pnode, pnodes - 1);
        exit(1);
    }
    if ((role == UVP_TO) && (mode_to != UVP_TO_ONO) && pnodes > 0 && pnodes != MAX_BM_PO) {
        fprintf(stderr, "pnodes > 0 && pnodes (%d) != MAX_BM_PO (%d)\n",
            pnodes, MAX_BM_PO);
        exit(1);
    }
    if ((role == UVP_TO) && (mode_to == UVP_TO_KBO) && (pnodes == 0)) {
        fprintf(stderr, "mode_to == UVP_TO_KBO, pnodes = 0, set to %d\n",
            MAX_BM_PO);
        pnodes = MAX_BM_PO;
    }
    if ((role == UVP_TO) && (mode_to == UVP_TO_ONO) && pnodes > 0) {
        fprintf(stderr, "mode_to == UVP_TO_ONO, pnodes (%d) > 0, set to 0 \n",
            MAX_BM_PO);
        pnodes = 0;
    }

    UVP_ctrl_init(uvp_ctrl, (unsigned char)(role == UVP_TO),
        (unsigned char)pnode, (unsigned char)role, (unsigned char)pnodes, iolog_flag,
        Film_dir, Film_dir_u, nk1, create_film_dirs, print_scale);
    p_uvp_ctrl = uvp_ctrl;

    UVP_Dcim_init(uvp_ctrl, Dcim_dir, Dcim_dir_u);


#ifdef RAND_MOD_FON 
    // подыгрыш случайной шумовой составляющей фона
    if ((f_gupr = fopen("pSeed.ini", "rt")) != NULL) {
        if (fscanf(f_gupr, "%d", &uvp_ctrl->pSeed) != 1) {
            fclose(f_gupr);
            puts("Не считывается значение pSeed из pSeed.ini!");
            return -1;
        }
        if (uvp_ctrl->pSeed && (fscanf(f_gupr, "%lf", &uvp_ctrl->rand_fon_sko) != 1)) {
            uvp_ctrl->rand_fon_sko = FON_SKO_INI;
            puts("Не считывается значение rand_fon_sko из pSeed.ini, будет по-умолчанию");
        }
        fclose(f_gupr);
        if (uvp_ctrl->pSeed) {
            char *add, *end;
            if ((f_gupr = fopen("Seed.bin", "rb")) != NULL) {
                fread(&uvp_ctrl->Seed, sizeof (unsigned int), 1, f_gupr);
                fclose(f_gupr);
            } else {
                uvp_ctrl->Seed = gen_seed();
                if ((f_gupr = fopen("Seed.bin", "wb")) != NULL) {
                    fwrite(&uvp_ctrl->Seed, sizeof (unsigned int), 1, f_gupr);
                    fclose(f_gupr);
                    puts("Значение Seed сохранено в файле Seed.bin!");
                } else {
                    puts("Не открывается для записи файл Seed.bin!");
                    return -1;
                }
            }
            srand(uvp_ctrl->Seed);
            printf("Задан подыгрыш случайной шумовой составляющей фона, Seed 0x%X, fon_sko %lf\n",
                uvp_ctrl->Seed, uvp_ctrl->rand_fon_sko);
            /* Инициализация массива шумов */
            uvp_ctrl->len_addSeed = sizeof (char) * Nx_max * (Ny_max + Ny_upk);
            uvp_ctrl->addSeed = (void *) malloc(uvp_ctrl->len_addSeed);
            uvp_ctrl->shift_addSeed = 0;
            uvp_ctrl->mod_addSeed = Nx_max * 11 + 23;
            add = uvp_ctrl->addSeed;
            end = uvp_ctrl->addSeed + uvp_ctrl->len_addSeed;
            do {
                *add++ = (char)floor(rand_norm(FON_MO_INI, uvp_ctrl->rand_fon_sko) + 0.5);
            } while (add < end);
        } else {
            puts("pSeed == 0!");
        }
    } else {
        puts("Нет файла pSeed.ini!");
    }
#endif

    kooiSIGinit();

    /*
     * Инициализация взаимодействия
     */
    switch (uvp_ctrl->role) {
    case UVP_SO:
        if (UVP_so_ctrl_init(uvp_ctrl, &uvp_ctrl->uvp_so_ctrl,
        	    SPK_TINF, pnode - 1, ip, broadcast_kadr, ip2))
        	return -1;
        break;
    case UVP_TO:
#ifdef KBO_2D_SO
      if (mode_to == UVP_TO_KBO)
          uvp_ctrl->pSO_UPK = 1; // для отладки
#endif
        if (UVP_to_ctrl_init(uvp_ctrl, mode_to, ip, R1_Hdir, R1_Hdir_u))
        	return -1;
        break;
#ifdef _PKOOI_O1
    case UVP_O1:
        if (UVP_o1_ctrl_init(uvp_ctrl, ip, broadcast_kadr))
        	return -1;
        break;
#endif
#ifdef _PKOOI_O2
    case UVP_O2:
        if (UVP_o2_ctrl_init(uvp_ctrl, ip, ip_kbo, ip_ono, ip_dno))
        	return -1;
        break;
#endif
#ifdef _PKOOI_O3
    case UVP_O3:
        if (UVP_o3_ctrl_init(uvp_ctrl, ip))
        	return -1;
        break;
#endif
#ifdef _PKOOI_CIK
    case UVP_CIK:
        UVP_cik_ctrl_init(uvp_ctrl, ip);
        break;
#endif
    }

#ifdef _FM_PKOOI
    return 0;
}

int
fm_ctrl_kadr(void)
{
#endif
    /*
     * Покадровая обработка
     */
    switch (uvp_ctrl->role) {
    case UVP_SO:
        UVP_so_ctrl_kadr(uvp_ctrl->uvp_so_ctrl);
        break;
    case UVP_TO:
        UVP_to_ctrl_kadr(uvp_ctrl->uvp_to_ctrl);
        break;
#ifdef _PKOOI_O1
    case UVP_O1:
        UVP_o1_ctrl_kadr(uvp_ctrl->uvp_o1_ctrl);
        break;
#endif
#ifdef _PKOOI_O2
    case UVP_O2:
        UVP_o2_ctrl_kadr(uvp_ctrl->uvp_o2_ctrl);
        break;
#endif
#ifdef _PKOOI_O3
    case UVP_O3:
        UVP_o3_ctrl_kadr(uvp_ctrl->uvp_o3_ctrl);
        break;
#endif
#ifdef _PKOOI_CIK
    case UVP_CIK:
        UVP_cik_ctrl_kadr(uvp_ctrl->uvp_cik_ctrl);
        break;
#endif
    }

#ifdef _FM_PKOOI
    return 0;
}

int
fm_ctrl_fini(void)
{
#endif
    /*
     * Возврат ресурсов и завершение работы
     */
    switch (uvp_ctrl->role) {
    case UVP_SO:
        UVP_so_ctrl_fini(&uvp_ctrl->uvp_so_ctrl);
        break;
    case UVP_TO:
        UVP_to_ctrl_fini(&uvp_ctrl->uvp_to_ctrl);
        break;
#ifdef _PKOOI_O1
    case UVP_O1:
        UVP_o1_ctrl_fini(&uvp_ctrl->uvp_o1_ctrl);
        break;
#endif
#ifdef _PKOOI_O2
    case UVP_O2:
        UVP_o2_ctrl_fini(&uvp_ctrl->uvp_o2_ctrl);
        break;
#endif
#ifdef _PKOOI_O3
    case UVP_O3:
        UVP_o3_ctrl_fini(&uvp_ctrl->uvp_o3_ctrl);
        break;
#endif
#ifdef _PKOOI_CIK
    case UVP_CIK:
        UVP_cik_ctrl_fini(&uvp_ctrl->uvp_cik_ctrl);
        break;
#endif
    }

    puts("End work of BM");

    /* выход из задачи */
    return 0;
}

#ifdef _FM_PKOOI

int
lib_main(int argc, char *argv[ ])
{
    int res;

    res = fm_ctrl_init(argc, argv);
    if (res == 0) {
        res = fm_ctrl_kadr();
        fm_ctrl_fini();
    }
    return res;
}

void
fmUPR(ext_proc_t *ext_proc)
{
    int argc = 1;
    char *argv[] = {"fmUPR"};
    int res;

    if (fm_ctrl_init(argc, argv)) {
        fprintf(stderr, "fmUPR: fm_ctrl_init() fail\n");
        return;
    }

    if (uvp_ctrl->role != UVP_TO) {
        fprintf(stderr, "fmUPR: uvp_ctrl->role (%d) != UVP_TO (%d)\n",
            uvp_ctrl->role, UVP_TO);
        return;
    }
    uvp_ctrl->uvp_to_ctrl->ext_proc = ext_proc;

    res = fm_ctrl_kadr();

    fm_ctrl_fini();
}
#endif

#endif /* !_SPO_KOY */
#endif /* !_MultiCore */
