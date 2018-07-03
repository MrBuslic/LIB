/*
 * Процедуры функционально-программных модулей
 *
 * $Revision: 1.0 $
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#ifndef _MultiCore
#include <sys/stat.h>
//#define SAVE_ILS_UVP
#else
#define GLOB_DEF_FPM
#endif


//#define FPO_OUT_TSTAMP_UVP

#include "../ifunc/rt_serv.h"
#include "../ifunc/multythr.h"

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#ifdef _FK_BAO
#include "../FK/FK_BAO/FK_BAO_NadzorFunc.h"
#endif

#include "../tpo/ils_def.h"

#include "../uvp/uvp_glob.h"

#define WITHCONTR 0  /* с контролем параметров */

void formilstst(spec_iel_t*ils);

int32_t formifpmtst(spec_fpm_t *ifpm);

int32_t formilsDNO(spec_iel_t *ils);

int32_t formilsTO(spec_iel_t*ils);

int32_t formifpmTO(spec_fpm_t *ifpm);

int32_t formilsPO(spec_iel_t*ils);

int32_t formifpmPO(spec_fpm_t *ifpm);

#ifdef _FK_BAO
int32_t formilsFKB(spec_iel_t*ils);

int32_t formifpmFKB(spec_fpm_t *ifpm);
#endif

#ifdef _PKOOI_O1
int32_t formilsO1(spec_iel_t*ils);

int32_t formifpmO1(spec_fpm_t *ifpm);
#endif

#if defined _FORM_IK15 && !defined _PKOOI_O2 || defined _PKOOI_CIK
int32_t formilsCIK(spec_iel_t*ils);

int32_t formifpmCIK(spec_fpm_t *ifpm);
#endif

#ifdef _PKOOI_O2
int32_t formilsKBO(spec_iel_t*ils);

int32_t formifpmKBO(spec_fpm_t *ifpm);

int32_t formifpmTO_ONO(spec_fpm_t *ifpm);

int32_t formifpmTO_DNO(spec_fpm_t *ifpm);

int32_t formilsO2(spec_iel_t*ils);

int32_t formifpmO2(spec_fpm_t *ifpm);
#endif

#ifdef _PKOOI_O3
int32_t formilsO3(spec_iel_t*ils);

int32_t formifpmO3(spec_fpm_t *ifpm);
#endif

int32_t print_structILS(int8_t *path, int8_t *name, spec_iel_t*ils, uint16_t N_ILS);

int32_t print_structIFPM(
    int8_t              *path,
    int8_t              *name,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    uint16_t            N_FPM);

void form_num_ku(
    spec_iel_t          *ils,        /* ИНФ.-ЛОГ. схема */
    uint16_t            NUMEL_ILS,   /* число _iel*/
    spec_fpm_t          *ifpm,       /* ИНФ.-ЛОГ. схема  ФПМ */
    uint16_t            N_FPM);      /* число ФПМ */

#ifndef _MultiCore

int write_film_fpm(
    uvp_glob_t          *globals,
    uint16_t            numfpm);     /* номер ФПМ */

int32_t writefilmpasp(
    int8_t              *path,      /* путь */
    uint32_t            nk,         /* номер кадра */
    int8_t              *namepasp,  /* имя файла паспорта */
    uint32_t            nkmin);     /* минимальный номер кадра в фильме */

char                *pathfilm = "film"; /* Путь к каталогу сброса фильма */
char	            *patharch = "arch"; /* Путь к каталогу файлов archiv */
char	            *pathrez = "rez";   /* Путь к каталогу результатов */
char	            *namepasp = "/pasport.fil"; /* имя файла паспорта фильма */

#endif

int32_t
fpm_0(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */

    get_eils_kol(EL0_t, EL0, ukils, n_param0, ils);

    if (status )
        printf("FPM '0', error\n");

    /*  ======== здесь собственно фактура ФПМ ========= */

    //    fpm_0_impl(
    //       getp_eils(param0, ukils));

    /* запись новых размеров параметров ФПМ */

    set_eils(n_param0, EL0, ils);

    return status;
}

int32_t
fpm_1(
    piel_t				*ukils,	/* массив указателей */
    spec_iel_t	        *ils)	/* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */

    get_eils_kol(EL0_t, EL0, ukils, n_param0, ils);

    if (status )
        printf("FPM '1', error\n");

    /*  ======== здесь собственно фактура ФПМ ========= */

    //    fpm_0_impl(
    //       getp_eils(param0, ukils));

    /* запись новых размеров параметров ФПМ */

    set_eils(n_param0, EL0, ils);

    return status;
}

#ifndef _FM_O1

int32_t
fpm_TR(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_TR(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, SD, ukils),
        getp_eils(par_to_t, Par_to, ukils),
        getp_eils(Cat_B_t, CAT_B, ukils),
        getp_eils(Cat_B_pix_t, CAT_B_pix, ukils),
        getp_eils(R1_t, R1, ukils),
        getp_eils(H_t, H, ukils),
        getp_eils(Cat_tr_t, CAT_tr, ukils),
        getp_eils(Cat_tr_t, upkCAT_tr, ukils),
        getp_eils(U10_t, U10, ukils),
        getp_eils(d_pr_t, D_pr, ukils),
        getp_eils(Q_per_t, Q_per, ukils),
        getp_eils(par_com_t, Par_com, ukils),
        getp_eils(par_com_t, Par_com_spk, ukils),
        getp_eils(par_target_t, Par_target, ukils),
        getp_eils(Mb_t, Mb, ukils),
        getp_eils(par_gospr_t, Par_gospr, ukils),
        getp_eils(KJV_t, KJV, ukils),
        getp_eils(par_JV_z_t, Par_jv_z, ukils),
#ifdef _PKOOI_O2
        getp_eils(int16_t, toX, ukils),
        getp_eils(R1_t, upkR1, ukils),
        getp_eils(H_t, upkH, ukils),
        getp_eils(U10_t, upkU10, ukils),
#endif
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(buf_bao_v_t, BUF_BAO_V, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_CAT_B, CAT_B, ils);

    return status;
}

int32_t
fpm_upkTR(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_TR(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, upkSD, ukils),
        getp_eils(par_to_t, upkPar_to, ukils),
        getp_eils(Cat_B_t, upkCAT_B, ukils),
        getp_eils(Cat_B_pix_t, upkCAT_B_pix, ukils),
        getp_eils(R1_t, upkR1, ukils),
        getp_eils(H_t, upkH, ukils),
        getp_eils(Cat_tr_t, upkCAT_tr, ukils),
		getp_eils(Cat_tr_t, CAT_tr, ukils),
        getp_eils(U10_t, upkU10, ukils),
        getp_eils(d_pr_t, D_pr, ukils),
        getp_eils(Q_per_t, Q_per, ukils),
        getp_eils(par_com_t, upkPar_com, ukils),
        getp_eils(par_com_t, Par_com_spk, ukils),
        getp_eils(par_target_t, upkPar_target, ukils),
        getp_eils(Mb_t, Mb, ukils),
        getp_eils(par_gospr_t, Par_gospr, ukils),
        getp_eils(KJV_t, KJV, ukils),
        getp_eils(par_JV_z_t, Par_jv_z, ukils),
#ifdef _PKOOI_O2
        getp_eils(int16_t, toX, ukils),
        getp_eils(R1_t, R1, ukils),
        getp_eils(H_t, H, ukils),
        getp_eils(U10_t, U10, ukils),
#endif
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(buf_bao_v_t, BUF_BAO_V, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_CAT_B, CAT_B, ils);

    return status;
}

int32_t
fpm_OP(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    OPR_PAR(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(par_op_t, Par_op, ukils),
        getp_eils(par_gospr_t, Par_gospr, ukils),
        getp_eils(M_32_t, M32, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(Cat_B_t, CAT_B_ob, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}


int32_t
fpm_SLI(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_SLI(
        getp_eils(sd_ob_t, SD_ob, ukils),
		getp_eils(par_com_t, Par_com, ukils),
		getp_eils(par_com_t, upkPar_com, ukils),
        getp_eils(par_sli_t, Par_sli, ukils),
        getp_eils(b2sli_t, b2sli, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(Mb_t, Mb, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_SDV(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_sr_sdv(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, SD, ukils),
        getp_eils(par_com_t, Par_com, ukils),
#ifdef _BAO_PI2
        getp_eils(par_po_t, Par_po, ukils),
#else
        getp_eils(par_com_t, fkp4Par_com, ukils),
#endif
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(Mb_t, Mb, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_upkSDV(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_sr_sdv(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, upkSD, ukils),
        getp_eils(par_com_t, upkPar_com, ukils),
#ifdef _BAO_PI2
        getp_eils(par_po_t, upkPar_po, ukils),
#else
        getp_eils(par_com_t, fkp4Par_com, ukils),
#endif
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(Mb_t, Mb, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

#ifndef _WITHOUT_FK

int32_t
fpm_FK(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_FK(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, SD, ukils),
        getp_eils(par_com_t, Par_com, ukils),
        getp_eils(par_fk_t, Par_fk, ukils),
        getp_eils(short, X_f, ukils),
        getp_eils(short, Y_f, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_upkFK(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_FK(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, upkSD, ukils),
        getp_eils(par_com_t, upkPar_com, ukils),
        getp_eils(par_fk_t, upkPar_fk, ukils),
        getp_eils(short, upkX_f, ukils),
        getp_eils(short, upkY_f, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

#endif

#ifndef _WITHOUT_PER
int32_t
fpm_PER(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_Q_per(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, SD, ukils),
        getp_eils(par_per_t, Par_per, ukils),
        getp_eils(par_com_t, Par_com, ukils),
        getp_eils(par_com_t, upkPar_com, ukils),
        getp_eils(par_to_t, Par_to, ukils),
        getp_eils(Cat_B_pix_t, CAT_B_pix, ukils),
        getp_eils(Cat_tr_t, CAT_tr, ukils),
        getp_eils(Cat_tr_t, upkCAT_tr, ukils),
        getp_eils(Q_per_t, Q_per, ukils),
        getp_eils(K1M_t, K1M, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif

int32_t
fpm_ID(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_id(
        getp_eils(par_com_t, Par_com, ukils),
        getp_eils(par_com_t, upkPar_com, ukils),
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(Cat_Bprit_t, CAT_Bprit, ukils),
        getp_eils(Cat_Bprit_t, upkCAT_Bprit, ukils),
        getp_eils(Cat_B_pix_t, CAT_B_pix, ukils),
        getp_eils(Cat_B_pix_t, upkCAT_B_pix, ukils),
        getp_eils(Cat_B_t, CAT_B, ukils),
        getp_eils(Cat_B_t, upkCAT_B, ukils),
        getp_eils(Cat_B_t, CAT_B_ob, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_NGC(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_ngc(
        getp_eils(par_ngc_t, Par_ngc, ukils),
        getp_eils(par_com_t, Par_com, ukils),
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(M_32_t, M32, ukils),
        getp_eils(U10_t, U10, ukils),
        getp_eils(K1M_t, K1M, ukils),
        getp_eils(Nisk_t, Nisk, ukils),
        getp_eils(Mb_t, Mb, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_OPG(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_OP_ngc(
        getp_eils(par_ngc_t, Par_ngc, ukils),
        getp_eils(par_op_t, Par_op, ukils),
        getp_eils(par_com_t, Par_com, ukils),
        getp_eils(par_gospr_t, Par_gospr, ukils),
        getp_eils(Nisk_t, Nisk, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(M_32_t, M32, ukils),
        getp_eils(BCO_t, BCO, ukils),
        getp_eils(K1M_t, K1M, ukils),
        getp_eils(Mb_t, Mb, ukils),
        getp_eils(char, Rab_NGC, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_JV(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_JV(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(KJV_t, KJV, ukils),
        getp_eils(par_JV_z_t, Par_jv_z, ukils),
        getp_eils(par_op_t, Par_op, ukils),
        getp_eils(sis_bao_v_t, SIS_BAO_V, ukils),
        getp_eils(KJV_t, KJV_N, ukils),
        getp_eils(buf_bao_v_t, BUF_BAO_V, ukils),
        getp_eils(M_33_t, M33, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_DOST(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_dost(
        getp_eils(par_dost_t, Par_dost, ukils),
        getp_eils(M_32_t, M32, ukils),
        getp_eils(M_33_t, M33, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif /* !_FM_O1 */

#ifndef _WITHOUT_FVI
int32_t
fpm_FVI(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_FVI(
		getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(sd_t, SD, ukils),
        getp_eils(sd_t, upkSD, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(M_32_t, M32, ukils),
        getp_eils(M_33_t, M33, ukils),
        getp_eils(R1_t, R1, ukils),
        getp_eils(R1_t, upkR1, ukils),
        getp_eils(Nvi_t, Nvi1, ukils),
        getp_eils(Nvi_t, Nvi1g, ukils),
        getp_eils(Nvi_t, NviJv, ukils),
        getp_eils(M_VIX_t, M_VIX, ukils),
        getp_eils(BUF_BSnv_t, BUF_BSnv, ukils),
        getp_eils(BUF_BSnv_t, BUF_BSnvBRTK, ukils),
        getp_eils(char, Rab_FVI, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif

#ifdef _PO_ENABLED
int32_t
fpm_PO(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

#ifndef _MultiCore
    UPR_PO(
        getp_eils(Desc_BM_PO_t, BM_data, ukils),
        getp_eils(int16_t, Fon, ukils),
        getp_eils(int16_t, X, ukils),
        getp_eils(int16_t, X1, ukils),
        getp_eils(int16_t, Xp, ukils),
        getp_eils(int16_t, Y, ukils),
        getp_eils(int16_t, can, ukils),
        getp_eils(mtot_t, Mtot, ukils),
        getp_eils(Z_t, Z, ukils),
        getp_eils(int, Tnp, ukils),
        getp_eils(int, b_f, ukils),
#ifdef _PKOOI_O2
        getp_eils(int, Tlp, ukils),
#endif
        getp_eils(par_po_t, poPar_po, ukils),
        getp_eils(par_com_t, poPar_com, ukils),
        getp_eils(par_target_t, poPar_target, ukils),
        getp_eils(int16_t, PD, ukils),
        getp_eils(int8_t, poRab, ukils));
#endif
    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif

#ifdef _FK_BAO
/* Функциональный контроль БАО */
int32_t
fpm_FKB(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    FK_BAO_Nadzor(
        getp_eils(FK_BAO_ParOtUVP_StruType, UVP_StruPtr, ukils),
        getp_eils(char, MemPtr, ukils),
        getp_eils(char, VP_CharPtr, ukils),
        getp_eils(unsigned short, KadrShortPtr, ukils),
        getp_eils(unsigned char, SbFrPtr, ukils),
        getp_eils(par_target_t, MaskStruPtr, ukils),
        getp_eils(unsigned short, UsrTemKadrPtr, ukils),
        getp_eils(FK_BAO_UVP_NastrParStruType, NastrPar, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif

#if defined _FORM_IK15 && !defined _PKOOI_O2
int32_t
fpm_CIK(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    F_IK15(
        getp_eils(sd_o1_t, cikSD1, ukils),
        getp_eils(par_com_t, cikPar_com, ukils),
        getp_eils(par_com_t, upk_cikPar_com, ukils),
        getp_eils(int16_t, cikX, ukils),
        getp_eils(int16_t, upk_cikX, ukils),
        getp_eils(b2sli_t, cik_b2sli, ukils),
        getp_eils(par_IK15_t, cikPar_IK15, ukils),
        getp_eils(M_VIX_t, cikM_VIX, ukils),
        getp_eils(uint8_t, Buf_M_VIX, ukils),
        getp_eils(uint8_t, Mzbk, ukils),
        getp_eils(uint8_t, cik_kadr_IK15, ukils),
        getp_eils(sis_bao_v_t, cikSIS_BAO_V, ukils),
        getp_eils(buf_upr_UPK_t, cik_buf_upr_UPK, ukils),
		getp_eils(CBK_i10_t, cik_cbk_i10, ukils),
        getp_eils(CBK_i18_t, cik_cbk_i18, ukils),
        getp_eils(int8_t, cikRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

#ifdef _FORM_IK8
int32_t
fpm_CIK8(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    F_IK8(
        getp_eils(sd_o1_t, cikSD1, ukils),
        getp_eils(par_IK8_t, cikPar_IK8, ukils),
        getp_eils(M_VIX_t, cikM_VIX, ukils),
        getp_eils(uint8_t, cik_kadr_IK8, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif
#endif
#ifdef _PKOOI_O1
int32_t
fpm_O1(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_PKOOI_O1(
        getp_eils(bufMRZ_t, o1bufMRZ, ukils),
        getp_eils(sd_o1_t, SD1, ukils),
        getp_eils(int16_t, o1X, ukils),
        getp_eils(int16_t, upk_o1X, ukils),
        getp_eils(par_com_t, o1Par_com, ukils),
        getp_eils(par_po_t, o1Par_po, ukils),
        getp_eils(par_com_t, upk_o1Par_com, ukils),
        getp_eils(par_po_t, upk_o1Par_po, ukils),
        getp_eils(par_IK15_t, Par_IK15, ukils),
        getp_eils(uint8_t, kadr_IK15, ukils),
        getp_eils(par_IK8_t, Par_IK8, ukils),
        getp_eils(m_sli_orPi8_t, M_SLI_orPi8, ukils),
        getp_eils(bvix_1_t, Bvix_1, ukils),
        getp_eils(bvix_2_t, Bvix_2, ukils),
        getp_eils(bvix_3_t, Bvix_3, ukils),
        getp_eils(buf_o1_obz_t, buf_o1_obz, ukils),
        getp_eils(buf_o1_kbo_t, buf_o1_kbo, ukils),
        getp_eils(buf_o1_ono_t, buf_o1_ono, ukils),
        getp_eils(buf_o1_dno_t, buf_o1_dno, ukils),
#ifdef _PAR_KA_BD
		getp_eils(buf_par_ka_t, BUF_Par_KA_o1, ukils),
#endif
        getp_eils(int8_t, o1Rab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif

#ifdef _PKOOI_O2


int32_t
fpm_onoID(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_id(
        getp_eils(par_com_t, Par_com, ukils),
        getp_eils(par_com_t, upkPar_com, ukils),
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(Cat_Bprit_t, CAT_Bprit, ukils),
        getp_eils(Cat_Bprit_t, upkCAT_Bprit, ukils),
        getp_eils(Cat_B_pix_t, CAT_B_pix, ukils),
        getp_eils(Cat_B_pix_t, upkCAT_B_pix, ukils),
        getp_eils(Cat_B_t, CAT_B, ukils),
        getp_eils(Cat_B_t, upkCAT_B, ukils),
        getp_eils(Cat_B_t, CAT_B_ob, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_onoOP(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    XKO_OH_2_10(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(par_op_XKO_26_t, Par_op_XKO_26, ukils),
        getp_eils(par_gospr_t, Par_gospr, ukils),
	    getp_eils(par_gospr_2_7_t, Par_gospr_2_7, ukils),
        getp_eils(M_32_t, M32, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(Cat_B_t, CAT_B_ob, ukils)
#ifdef _OP_SPO
		,getp_eils(par_op_t, Par_op, ukils)
#endif
		);

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_onoOPG(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_OP_ngc(
        getp_eils(par_ngc_t, Par_ngc, ukils),
        getp_eils(par_op_t, Par_op, ukils),
        getp_eils(par_com_t, Par_com, ukils),
		getp_eils(par_gospr_2_7_t, Par_gospr_2_7, ukils),
        getp_eils(Nisk_t, Nisk, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(M_32_t, M32, ukils),
        getp_eils(BCO_t, BCO, ukils),
        getp_eils(K1M_t, K1M, ukils),
        getp_eils(Mb_t, Mb, ukils),
        getp_eils(char, Rab_NGC, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_onoJV(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_JV(
        getp_eils(sd_ob_t, SD_ob, ukils),
        getp_eils(buf_sli_t, BUF_SLI, ukils),
        getp_eils(KJV_t, KJV, ukils),
        getp_eils(par_JV_z_t, Par_jv_z, ukils),
        getp_eils(par_op_t, Par_op, ukils),
        getp_eils(sis_bao_v_t, SIS_BAO_V, ukils),
        getp_eils(KJV_t, KJV_N, ukils),
        getp_eils(buf_bao_v_t, BUF_BAO_V, ukils),
        getp_eils(M_33_t, M33, ukils),
        getp_eils(char, toRab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_CPO(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_contr_PO(
        getp_eils(sd_o2_kbo_t, kboSD, ukils),
        getp_eils(par_contr_PO_t, Par_contr_PO, ukils),
        getp_eils(buf_o1_kbo_t, buf_o1_kbo_in, ukils),
        getp_eils(R1_t, BufR1s, ukils),
        getp_eils(R1_t, BufR1u, ukils),
        getp_eils(R1_t, kboR1s, ukils),
        getp_eils(R1_t, kboR1u, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_CTR(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_contr_TR(
        getp_eils(sd_o2_kbo_t, kboSD, ukils),
        getp_eils(par_contr_TR_t, Par_contr_TR, ukils),
        getp_eils(par_contr_OP_t, Par_contr_OP, ukils),
        getp_eils(buf_o1_kbo_t, buf_o1_kbo_in, ukils),
        getp_eils(M_32_t, kboM32, ukils),
        getp_eils(M_33_t, kboM33, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#if 0
int32_t
fpm_COP(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_contr_OP(
        getp_eils(sd_o2_kbo_t, kboSD, ukils),
        getp_eils(par_contr_OP_t, Par_contr_OP, ukils),
        getp_eils(buf_o1_kbo_t, buf_o1_kbo_in, ukils),
        getp_eils(M_32_t, BufM32b, ukils),
        getp_eils(M_32_t, kboM32, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif

int32_t
fpm_O2(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_PKOOI_O27(
		getp_eils(bufMRZ_t, o2bufMRZ, ukils),
		getp_eils(sd_ob_t, o2SD, ukils),
		getp_eils(ROR_data_t, ROR_data, ukils),
		getp_eils(buf_sli_t, o2BUF_SLI, ukils),
		getp_eils(par_sli_t, o2Par_sli, ukils),
		getp_eils(par_com_t, o2Par_com_shpk, ukils),
		getp_eils(par_com_t, o2Par_com_upk, ukils),
		getp_eils(par_op_XKO_26_t, o2Par_op_XKO_26, ukils),
		getp_eils(par_gospr_t, o2Par_gospr, ukils),
		getp_eils(par_gospr_2_7_t, o2Par_gospr_2_7, ukils),
		getp_eils(par_dost_t, o2Par_dost, ukils),
		getp_eils(par_comb_IN_t, Par_comb_IN, ukils),
		getp_eils(par_ngc_t, o2Par_ngc, ukils),
		getp_eils(par_op_t, o2Par_op, ukils),
		getp_eils(Cat_Bprit_t, o2spkCAT_Bprit, ukils),
		getp_eils(Cat_Bprit_t, o2upkCAT_Bprit, ukils),
		getp_eils(Cat_B_t, o2CAT_B, ukils),
		getp_eils(U10_t, o2_spkU10, ukils),
		getp_eils(BCO_t, o2BCO, ukils),
        getp_eils(K1M_t, o2K1M, ukils),
        getp_eils(Nisk_t, o2Nisk, ukils),
		getp_eils(b2_o1_obz_t, b2_o1_obz, ukils),
		getp_eils(b2_kbo_obz_t, b2_kbo_obz, ukils),
		getp_eils(b2_ono_obz_t, b2_ono_obz, ukils),
		getp_eils(b2_dno_obz_t, b2_dno_obz, ukils),
		getp_eils(Bvx_o1_t, Bvx_o1, ukils),
		getp_eils(Bvx_kbo_t, Bvx_kbo, ukils),
		getp_eils(Bvx_ono_t, Bvx_ono, ukils),
		getp_eils(Bvx_dno_t, Bvx_dno, ukils),
		getp_eils(buf_obz_onn_t, Buf_obz_onn, ukils),
		getp_eils(buf_otobrO27_t, buf_otobr27, ukils),
		getp_eils(buf_to_ot_t, Buf_to_ot, ukils),
		getp_eils(bz_t, BZ_os, ukils),
		getp_eils(bz_t, BZ_b, ukils),
		getp_eils(bz_t, BZ_jv_os, ukils),
		getp_eils(bz_t, BZ_jv_b, ukils),
		getp_eils(par_target_t, o2Par_target, ukils),
		getp_eils(buf_CAT_B_dno_t,buf_CAT_B_dno,ukils),
#ifdef _PAR_KA_BD
		getp_eils(buf_par_ka_t, BUF_Par_KA_o2, ukils),
#endif
		getp_eils(int8_t, o2Rab, ukils));

    /* запись новых размеров параметров ФПМ */

	//    set_eils(n_SD, SD, ils);

    return status;
}
#ifdef old
int32_t
fpm_o2SLI(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_SLI(
        getp_eils(sd_t, o2SD, ukils),
		getp_eils(sd_t, o2upkSD, ukils),
		getp_eils(par_com_t, o2Par_com, ukils),
        getp_eils(par_sli_t, o2Par_sli, ukils),
        getp_eils(b2sli_t, o2b2sli, ukils),
        getp_eils(buf_sli_t, o2BUF_SLI, ukils),
        getp_eils(Mb_t, o2Mb, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_o2onoID(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_id(
        getp_eils(par_com_t, o2Par_com, ukils),
        getp_eils(sd_t, o2SD, ukils),
        getp_eils(Cat_Bprit_t, o2spkCAT_Bprit, ukils),
        getp_eils(Cat_Bprit_t, o2upkCAT_Bprit, ukils),
        getp_eils(Cat_B_pix_t, o2spkCAT_B_pix, ukils),
        getp_eils(Cat_B_pix_t, o2upkCAT_B_pix, ukils),
        getp_eils(Cat_B_t, o2spkCAT_B, ukils),
        getp_eils(Cat_B_t, o2upkCAT_B, ukils),
        getp_eils(Cat_B_t, o2CAT_B, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_o2onoOP(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    XKO_OH_2_10(
        getp_eils(sd_t, o2SD, ukils),
        getp_eils(par_op_XKO_26_t, o2Par_op_XKO_26, ukils),
        getp_eils(par_gospr_t, o2Par_gospr, ukils),
        getp_eils(M_32_t, M32os, ukils),
        getp_eils(buf_sli_t, o2BUF_SLI, ukils),
        getp_eils(Cat_B_t, o2CAT_B, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}

int32_t
fpm_ROR(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */

    UPR_ZAP_KONTR(
        getp_eils(sd_o2_t, SD2, ukils),
        getp_eils(M_ROR_t, M_ROR, ukils),
        getp_eils(M_VnT_ROR_t, M_VnTR, ukils),
        getp_eils(KontrROR_t, KontrROR, ukils),
        getp_eils(int, KROR, ukils),
        getp_eils(Mb_t, o2Mb, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif
#endif

#ifdef _PKOOI_O3
int32_t
fpm_O3(
    piel_t				*ukils, /* массив указателей */
    spec_iel_t	        *ils)   /* ИНФ.-ЛОГ. схема */
{
    int32_t             status = 0;

    /* приведение параметров ФПМ к их реальному формату */
/*
    get_eils(*SD, n_SD, sd_t, SD, ukils, ils);
    if (status )
        printf("\n ФПМ '0'  ошибка ");
*/

    /*  ======== здесь собственно фактура ФПМ ========= */
    UPR_PKOOI_O3(
        getp_eils(sd_o3_t, SD3, ukils),
        getp_eils(bufMRZ_t, bufMRZ, ukils),
        getp_eils(Bnak_t, Bnak, ukils),
        getp_eils(Buf_napr_t, Buf_napr, ukils),
        getp_eils(Buf_syst_t, Buf_syst, ukils),
        getp_eils(Nvi_t, o3Nvi2, ukils),
        getp_eils(Nvi_t, o3Nvi1, ukils),
        getp_eils(Nvi_t, o3Nvi1g, ukils),
        getp_eils(Nvi_t, o3NviJv, ukils),
        getp_eils(M32u_t, M32u, ukils),
        getp_eils(M33u_t, M33u, ukils),
        getp_eils(All_zna4_sob_t, All_zna4_sob, ukils),
		getp_eils(par_dost_t, o3Par_dost, ukils),
		getp_eils(par_op_t, o3Par_op, ukils),
		getp_eils(par_gospr_2_7_t, o3Par_gospr_2_7, ukils),
		getp_eils(par_ob_IUN_t, par_ob_IUN, ukils),
        getp_eils(buf_nvidKTM32_t, Buf_nvidKTM32, ukils),
        getp_eils(buf_nvidKTM33_t, Buf_nvidKTM33, ukils),
        getp_eils(BUF_OBZ_ONN_t, BUF_OBZ_ONN, ukils),
        getp_eils(msrr_o3_t, MCPP_O3, ukils),
        getp_eils(buf_otobrO3_t, buf_otobr3, ukils),
		getp_eils(char, o3Rab, ukils));

    /* запись новых размеров параметров ФПМ */

//    set_eils(n_SD, SD, ils);

    return status;
}
#endif

void getpamils(
    piel_t              *ukils,
    spec_iel_t          *ils,
    uint16_t            NUMEL_ILS)
{
    uint32_t            lmem = 0l;
    uint32_t            sz;
    uint16_t            i;

    /* ---------  выделение памяти  */
    for (i = 0; i < NUMEL_ILS; i++) {
        if (strcmp(ils[i].name_iel, NAME_ERROR) == 0) {
            printf("Error: element %d of ILS not specified!\n", i);
            ukils[i].mem_iel = NULL;
            continue;
        }
        if (ils[i].valueram_iel > 0) {
        	sz = ils[i].valueram_iel * ils[i].maxkolel;
           	sz = MALLOC_ALIGN_SIZE(sz);
#ifndef STATIC_MEM_ALLOC
            ukils[i].mem_iel =
                (uint8_t *)malloc(sz);
            if (ukils[i].mem_iel == NULL) {
                printf("!!!!! NO MEMORY FOR ind %d (%s)\n", i, ils[i].name_iel);
            } else {
#else
                MALLOC(ukils[i].mem_iel, uint8_t, sz);
#endif
                /* инициализация нулем */
                memset(ukils[i].mem_iel, 0, sz);

                /* суммирование количества выделенной памяти */
                lmem += sz;
#ifndef STATIC_MEM_ALLOC
            }
#endif
#ifdef   CONTROL_RW
#ifndef STATIC_MEM_ALLOC
            ukils[i].ukaz2_iel =    /* указатель на копию ИЭ */
                (uint8_t *)calloc(ils[i].valueram_iel* ils[i].maxkolel, sizeof(uint8_t));
            if (ukils[i].ukaz2_iel == NULL) {
                printf("!!!!! NO MEMORY FOR ind %d (%s)\n", i, ils[i].name_iel);
            }
#else
                MALLOC(ukils[i].ukaz2_iel, uint8_t, ils[i].valueram_iel* ils[i].maxkolel);
#endif
            for (ii = 0; ii < N_FPM_BR; ii++)
                ukils[i].modif_iel[ii] = 0;

#endif

        }
    }

    printf("Total FPO memory %9u bytes\n", lmem);

} /*  конец процедуры >>>>>>>>>>>>>>>> getpamils */

void
freepamils(
    piel_t              *ukils,
    spec_iel_t          *ils,
    uint16_t            N_EL_ILS,
    spec_fpm_t          *ifpm,
    uint16_t            N_FPM)
{
    uint16_t            i;

    /* ============  возврат памяти ============== */
    for (i = 0; i < N_EL_ILS; i++) {
        if (ils[i].valueram_iel> 0) {
            if (ukils[i].mem_iel == NULL) {
                printf("!!!!! NULL %s\n", ils[i].name_iel);
            } else {
                printf("free  %s\n", ils[i].name_iel);
                free(ukils[i].mem_iel);
                ukils[i].mem_iel = NULL;
            }
        }
    }

    for (i = 0; i < N_FPM; i++) {
        if (ifpm[i].setofiel_fpm == NULL) {}
        else {
            free(ifpm[i].setofiel_fpm);
            ifpm[i].setofiel_fpm = NULL;
        }

        if (ifpm[i].access2iel_fpm == NULL) {
            printf("!!!!! NULL %s\n", ifpm[i].name_fpm);
        } else {
            free(ifpm[i].access2iel_fpm);
            ifpm[i].access2iel_fpm = NULL;
        }
    }
} /*  конец процедуры >>>>>>>>>>>>>>>> freepamils */

/* ЗАПУСК  ФПМ */
int32_t
RUN_fpm(
    piel_t              *ukils,  /* массив указателей */
    spec_iel_t          *ils,    /* ИНФ.-ЛОГ. схема */
    spec_fpm_t          *ifpm,   /* ИНФ.-ЛОГ. схема  ФПМ */
    uint16_t            numfpm,  /* номер ФПМ */
    uint32_t            nk,      /* номер кадра */
    RT_STAMP_t          tn)      /* время начала кадра  */
{
    int32_t             status = 0;
    uint64_t            tbeg, tend;
    int32_t              trun;
#ifdef   CONTROL_RW
    uint32_t            ipar, ib;
#endif

#ifdef   CONTROL_RW
    for (ipar = 0; ipar < ifpm[numfpm].numberofiel_fpm; ipar++) {
        i = ifpm[numfpm].setofiel_fpm[ipar];
        memcpy(ukils[i].mem2_iel, ukils[i].mem_iel,
               ils[i].valueram_iel* ils[i].maxkolel);
    }
#endif

    tbeg = rt_get_usec_timer();

    status = (ifpm[numfpm].label_fpm)(ukils, ils);

    tend = rt_get_usec_timer();

    trun = (int32_t)((int64_t)tend - (int64_t)tbeg);

    if (trun > ifpm[numfpm].tmax_fpm) {
        ifpm[numfpm].tmax_fpm = trun;
        ifpm[numfpm].nk_tmax_fpm = nk;
    }

#ifdef FPO_OUT_TSTAMP_UVP
    printf("%s \t%6d usec, max %6d usec on nk %3d\n", ifpm[numfpm].name_fpm,
    		trun, ifpm[numfpm].tmax_fpm, ifpm[numfpm].nk_tmax_fpm);
#endif

#ifdef   CONTROL_RW

    for (ipar = 0; ipar < ifpm[numfpm].numberofiel_fpm; ipar++) {
        i = ifpm[numfpm].setofiel_fpm[ipar];
        for (ib = 0; ib < ils[i].valueram_iel* ils[i].maxkolel; ib++) {
            if (ukils[i].mem2_iel[ib] != ukils[i].mem_iel[ib]) {
                if (ifpm[numfpm].access2iel_fpm[ipar].readonly_acc)
                    printf("%s modify %s, ib=%d\n", ifpm[numfpm].namefpm, ils[i].name_iel, ib);
                else
                    ukils[i].modif_iel[numfpm] = 1;

                break;
            }
        }
    }
#endif

    return status;

}

int
KadrDataProcessing(uvp_glob_t *globals)
{
    uint16_t            numfpm; /* номер ФПМ */
    int32_t             d, m, y, hh, mm, ss;
    uint64_t            tbeg, tend;
//    uint32_t            nkmin = 1; /* минимальный номер кадра в фильме */
    char                rt_str[12];

    strip_time(globals->tnk, &y, &m, &d, &hh, &mm, &ss);
	printf("%s: kadr N%d, TNK %02d.%02d.%04d  %02d:%02d:%02d\n",
			 globals->key_name, globals->nk, d, m, y, hh, mm, ss);

    tbeg = rt_get_usec_timer();
    for (numfpm = 0; numfpm < globals->N_FPM; numfpm++) {
        /* по всем ФПМ */
        if (globals->ctrls & CHECK_RUN) {
        	/* Режим запуска с пропуском части ФПМ */
            if (!globals->ifpm[numfpm].prrun_fpm)
            	continue;
        }
#if 0
        if (globals->input1_mode == from_ils_film) {
            printf("Cycle %ld\n", globals->numciclf);
        }

        Input_film_fpm(globals, numfpm );
#endif

        /* ================ вызов ФПМ ============== */
        if (RUN_fpm(
                    globals->ukils,      /* массив указателей     */
                    globals->ils,        /* ИНФ.-ЛОГ. схема       */
                    globals->ifpm,       /* ИНФ.-ЛОГ. схема  ФПМ  */
                    numfpm,              /* номер ФПМ             */
                    globals->nk,         /* номер кадра */
                    globals->tnk))       /* время начала кадра  */
        {
            printf("Error returned by RUN_fpm()\n");
        }

#ifndef _MultiCore
        if (globals->ctrls & WRITE_FILM) {
            write_film_fpm(globals, numfpm);
        }
#endif
    } /*  цикл по всем ФПМ */
    tend = rt_get_usec_timer();

    onlytime(rt_stamp(), rt_str);
	printf( "   %s: kadr processed for %d mls\n", rt_str, (int)(tend - tbeg) / 1000);

#if 0
    writefilmpasp(
        patharch, /* путь */
        globals->nk, /* номер кадра */
        namepasp, /* имя файла паспорта фильма */
        globals->nkmin);
#endif

    //   for(i=0; i<N_ILS; i++)
    //        ils[i ].kolel = ils[i ].maxkolel;

#ifdef   WIN32
    //   sleep(3000 );
#else
    // sleep(3.0 );
#endif

#ifdef   CONTROL_RW

    for (numfpm = 0; numfpm < globals->N_FPM; numfpm++) {
        for (numpar = 0; numpar < globals->ifpm[numfpm].numberofiel_fpm; numpar++) {
            if (!globals->ifpm[numfpm].access2iel_fpm[numpar].onlyreadtu_iel) {
                i = globals->ifpm[numfpm].setofiel_fpm[numpar];
                if (globals->ukils[i].modif_iel[numfpm] == 0)
                    printf("%s not modify %s\n", globals->ifpm[numfpm].name_fpm, globals->ils[i].name_iel);
            }
        }
    }
#endif

    return (0);
}

int
uvp_init_ils(
    uvp_glob_t *globals, uint16_t N_ILS, uint16_t N_FPM, int8_t *key_name,
    formils_proc_t *formils_proc, formifpm_proc_t *formifpm_proc)
{
    /*   ====== СТРУКТУРЫ УПРАВЛЕНЧЕСКИЕ ======= */
//    uint16_t            N_ILS, N_FPM;
    spec_iel_t          *ils;   /* информационно-логическая схема */
    extspec_iel_t       *extils;/* ext илс */
    piel_t              *ukils; /* массив указателей на ИЭ */
    spec_fpm_t          *ifpm;  /* массив спецификаций ФПМ */
    uint16_t            ind;
    uint32_t            n_fpm, n_ils;


#ifdef SAVE_ILS_UVP
	CHK_MK_DIR(patharch, "ILS arch");
#endif

//    globals->input1_mode = from_ils_film;
//    globals->input1_mode = from_spec_film;
//      globals->ctrls = WRITE_FILM;

    strncpy(globals->key_name, key_name, _UVP_KEY_LEN);
    globals->nk = 0;
    globals->ctrls = 0;
    globals->sost_obr = NOsobr;

#ifndef STATIC_MEM_ALLOC
    globals->ukils = (piel_t *) malloc(N_ILS_MAX * sizeof (piel_t));
    if (globals->ukils == NULL) {
        printf("Can't alloc ukils\n");
        return 1;
    }
#else
    MALLOC(globals->ukils, piel_t, N_ILS_MAX);
#endif

#ifndef STATIC_MEM_ALLOC
    globals->extils = (extspec_iel_t *) malloc(N_ILS_MAX * sizeof (extspec_iel_t));
    if (globals->extils == NULL) {
        printf("Can't alloc extils\n");
        return 1;
    }
#else
    MALLOC(globals->extils, extspec_iel_t, N_ILS_MAX);
#endif

#ifndef STATIC_MEM_ALLOC
    globals->ilstst = (spec_iel_t *) malloc(N_ILS_TST * sizeof (spec_iel_t));
    if (globals->ilstst == NULL) {
        printf("Can't alloc ilstst\n");
        return 1;
    }
#else
    MALLOC(globals->ilstst, spec_iel_t, N_ILS_TST);
#endif

#ifndef STATIC_MEM_ALLOC
    globals->ifpmtst = (spec_fpm_t *) malloc(N_FPM_TST * sizeof (spec_fpm_t));
    if (globals->ifpmtst == NULL) {
        printf("\nCan't alloc ifpmtst\n");
        return 1;
    }
#else
    MALLOC(globals->ifpmtst, spec_fpm_t, N_FPM_TST);
#endif

    /*  формирование информационно-логической схемы */
    formilstst(globals->ilstst);

    /* формирование ИФПМ */
    formifpmtst(globals->ifpmtst);

#ifndef STATIC_MEM_ALLOC
    globals->ils = (spec_iel_t *) malloc(N_ILS * sizeof (spec_iel_t));
    if (globals->ils == NULL) {
        printf("Can't alloc ils\n");
        return 1;
    }
#else
    MALLOC(globals->ils, spec_iel_t, N_ILS);
#endif

#ifndef STATIC_MEM_ALLOC
    globals->ifpm = (spec_fpm_t *) malloc(N_FPM * sizeof (spec_fpm_t));
    if (globals->ifpm == NULL) {
        printf("Can't alloc ifpm\n");
        return 1;
    }
#else
    MALLOC(globals->ifpm, spec_fpm_t, N_FPM);
#endif

    /* формирование информационно-логической схемы */
    n_ils = formils_proc(globals->ils);


    if ((n_ils + 1) != N_ILS) {
        printf("Error: n_ils + 1 (%d) != N_ILS (%d)\n", n_ils + 1, N_ILS);
        return -1;
    }

#ifdef _PKOOI_O2
    /* Для канала ДНО - установка размера элемента toX */
    if ((strcmp(key_name, "DNO") == 0))
        for (ind = 0; ind < N_ILS; ind++)
            if (strcmp(globals->ils[ind].name_iel, NAME_toX) == 0) {
                globals->ils[ind].maxkolel = Npix_fkp4_buf * 3;
                printf("Warn: sz of element %s [%d] of ILS updated to %d\n",
                    globals->ils[ind].name_iel, ind, globals->ils[ind].maxkolel);
                break;
            }
#endif

    /* проверка заполненности ils */
    for (ind = 0; ind < N_ILS; ind++) {
        if (strcmp(globals->ils[ind].name_iel, NAME_ERROR) == 0)
            printf("Error: element %d of ILS not specified!\n", ind);
    }

    /* формирование ИФПМ */
    n_fpm = formifpm_proc(globals->ifpm);

    if ((n_fpm + 1) != N_FPM) {
        printf("Error: n_fpm + 1 (%d) != N_FPM (%d)\n", n_fpm + 1, N_FPM);
        return -1;
    }

    globals->N_ILS = N_ILS;
    globals->N_FPM = N_FPM;

    ils = globals->ils;
    ukils = globals->ukils;
    extils = globals->extils;
    ifpm = globals->ifpm;

    form_num_ku(
        ils,         /* ИНФ.-ЛОГ. схема       */
        N_ILS,       /* число _iel            */
        ifpm,        /* ИНФ.-ЛОГ. схема  ФПМ  */
        N_FPM);      /* число ФПМ             */

    /* выделение памяти */
    getpamils(ukils, ils, N_ILS);

#ifdef SAVE_ILS_UVP
    writeils(patharch, ils, N_ILS);

    /* Печать ИЛС */

    /* Печать структуры Информационно-логической схемы */
    print_structILS(patharch, key_name, ils, N_ILS);

    /* Печать содержимого ИФПМ */
    print_structIFPM(patharch, key_name, ils, ifpm, N_FPM);
#endif

#ifdef SAVE_ILS_UVP
    if (globals->input1_mode == from_ils_film) {
		CHK_MK_DIR(patharch, "FPO film");

        if (compareils(pathfilm, ils, N_ILS) != 0) {
            printf("Ils don't edual film ils\n");
            exit(EXIT_FAILURE);
        }
        init_film(globals);
    }
#endif

    return (0);
}

int
alloc_bufs_stat_to(uvp_glob_t *globals)
{
    int                 res = 0;

#ifndef STATIC_MEM_ALLOC
        globals->buf_m32 = (buf_m32_t *) calloc(1, sizeof (buf_m32_t));
        if (globals->buf_m32 == NULL) {
            printf("Can't alloc buf_m32\n");
            res = 1;
        }
		printf("malloc_lim = %u\n", malloc_lim);
#else
        MALLOC(globals->buf_m32, buf_m32_t, 1);
#endif
    return (res);
}

int
uvp_init_to(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_TO, N_FPM_TO, "TO", formilsTO, formifpmTO);

    if (res == 0)
    	res = alloc_bufs_stat_to(globals);

    return (res);
}

int
uvp_init_so(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_PO, N_FPM_PO, "PO", formilsPO, formifpmPO);

    return (res);
}

#ifdef _FK_BAO
int
uvp_init_fkb(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_FKB, N_FPM_FKB, "FKB", formilsFKB, formifpmFKB);

    return (res);
}
#endif

#ifdef _PKOOI_O1
int
uvp_init_o1(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_O1, N_FPM_O1, "O1", formilsO1, formifpmO1);

    if (res == 0)
    	res = alloc_bufs_stat_to(globals);

    return (res);
}
#endif

#ifdef _PKOOI_O2
int
uvp_init_o2(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_O2, N_FPM_O2, "O2", formilsO2, formifpmO2);

    if (res == 0)
    	res = alloc_bufs_stat_to(globals);

    return (res);
}

int
uvp_init_kbo(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_KBO, N_FPM_KBO, "KBO", formilsKBO, formifpmKBO);

    return (res);
}

int
uvp_init_ono(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_TO, N_FPM_onoTO, "ONO", formilsTO, formifpmTO_ONO);

    if (res == 0)
    	res = alloc_bufs_stat_to(globals);

    return (res);
}

int
uvp_init_dno(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_TO, N_FPM_dnoTO, "DNO", formilsTO, formifpmTO_DNO);

    if (res == 0)
    	res = alloc_bufs_stat_to(globals);

    return (res);
}
#endif

#ifdef _PKOOI_O3
int
uvp_init_o3(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_O3, N_FPM_O3, "O3", formilsO3, formifpmO3);

    if (res == 0)
    	res = alloc_bufs_stat_to(globals);

    return (res);
}
#endif

#if defined _FORM_IK15 && !defined _PKOOI_O2 || defined _PKOOI_CIK
int
uvp_init_cik(uvp_glob_t *globals)
{
    int                 res;

    res = uvp_init_ils(globals, N_ILS_CIK, N_FPM_CIK, "CIK", formilsCIK, formifpmCIK);

    return (res);
}
#endif

#ifndef _MultiCore
int32_t
init_film(uvp_glob_t *globals)
{
    int                 i;
    uint16_t            maxkf, kf;
    uint8_t             numf;

    /* обнуление перед чтением фильма */
    globals->minkadrf = 0;
    globals->maxkadrf = 0;

    /*  чтение и разбор паспорта фильма */

    if (!readfilmpasp(
            pathfilm,           /* путь к архивному каталогу */
            namepasp,           /* имя файла паспорта */
            &globals->minkadrf, /* номер кадра минимальный */
            &globals->maxkadrf, /* номер кадра максимальный */
            &numf,              /* номер файла */
            &maxkf))            /* макс.число кадров в фильме */
    {
        /* файл паспорта существует и прочитан */
        kf = (globals->maxkadrf >= maxkf ) ? 2 : 1;
        printf("======= Параметры фильма ");
        printf("Максимальное число кадров %5d\n", maxkf);
        printf("Первый номер кадра        %5d\n", globals->minkadrf);
        printf("Последний номер кадра     %5d\n", globals->maxkadrf);
        printf("Последний номер файла     %5d\n", numf);
        printf("Всего файлов              %5d\n", kf);
    } else {
        printf("\nFile '%s' with pas of the film isn't open", namepasp);
        return (1);
    }

    /* ================  ОБРАБОТКА ФИЛЬМА ============== */
    globals->begkadr = globals->minkadrf;
    globals->endkadr = globals->maxkadrf;

    for (i = 0; i < globals->N_ILS ; i++) {
        if (globals->ils[i].numctrlpoint_iel== 0 ||
                globals->ils[i].numctrlpoint_iel== 2) {
            readfilmils(globals->ukils, globals->ils, globals->extils,
                        pathfilm, globals->minkadrf, &globals->tn, (uint16_t)i, PRED_KADR);
        }

        if (globals->begkadr > globals->minkadrf &&
                globals->ils[i].numctrlpoint_iel== 2) {
            readfilmils(globals->ukils, globals->ils, globals->extils,
                        pathfilm, globals->begkadr - 1, &globals->tn, (uint16_t)i,
                        globals->ils[i].numfpmmod);
        }
    }
    globals->nk = globals->begkadr - 1;

    return (0);

}

int input_film(uvp_glob_t *globals)
{
    int                 i;

    if (globals->nk > globals->endkadr) {
        globals->nk = globals->begkadr;
#ifdef WIN32

        exit(0);
#else

        ++(globals->numciclf);
#endif

    }

    for (i = 0; i < globals->N_ILS ; i++) {
        if (globals->ils[i].termact_iel.beforekadr_act ||
                globals->ils[i].numctrlpoint_iel == 1 ||
                globals->ils[i].numctrlpoint_iel == 0) {
            readfilmils(globals->ukils, globals->ils, globals->extils,
                        pathfilm, globals->minkadrf, &globals->tn, (uint16_t)i, PRED_KADR);
        }
    }
    return (0);
}

int input_film_fpm(
    uvp_glob_t          *globals,
    uint16_t            numfpm)     /* номер ФПМ */
{
    uint16_t            numpar;     /* индекс */
    uint16_t            i;

    for (numpar = 0; numpar < globals->ifpm[numfpm].numberofiel_fpm; numpar++) {
        /* ========  по всем параметрам  - чтение */
        if (!globals->ifpm[numfpm].access2iel_fpm[numpar].fromscratch_acc)
            if (!readfilmparamfpm(
                        globals->ukils, globals->ils, globals->ifpm,
                        patharch,       /* путь      */
                        numfpm,         /* номер ФПМ */
                        numpar,         /* индекс */
                        globals->nk,    /* номер кадра */
                        &globals->tn))  /* время начала кадра  */
            {
                /* кадр не прочитан */

                /* индекс по массиву инф.-лог. схемы */
                i = globals->ifpm[numfpm].setofiel_fpm[numpar];
                printf("ФИЛЬМ Кадр No. %u не прочитан параметр %s(%s)\n",
                       globals->nk, globals->ifpm[numfpm].name_fpm,
                       globals->ils[i].name_iel);
            }
    } /* цикл по параметрам ФПМ */
    return (0);
}

int write_film_fpm(
    uvp_glob_t          *globals,
    uint16_t            numfpm)     /* номер ФПМ */
{
    uint16_t            numpar;    /* индекс    */
    double              T_nk;     /* время начала кадра  */
    uint16_t            i;

    for (numpar = 0; numpar < globals->ifpm[numfpm].numberofiel_fpm; numpar++) {
        /*  по всем параметрам - запись */
        if (!globals->ifpm[numfpm].access2iel_fpm[numpar].readonly_acc) {
            /*  параметр модифицируется данным ФПМ - запись */
            if (globals->ils[globals->ifpm[numfpm].setofiel_fpm[numpar]].numfpmmod == numfpm)
                writefilmils(
                    globals->ukils, globals->ils, patharch,
                    globals->ifpm[numfpm].setofiel_fpm[numpar],
                    globals->nk, globals->tn, &globals->nkmin, numfpm);
        }

        if (globals->input1_mode != from_ils_film)
            /* контрольного фильма нет */
            continue;
        if (!globals->ils[globals->ifpm[numfpm].setofiel_fpm[numpar]].termact_iel.workingram_act)
            if (!checkfilmparamfpm(
                        globals->ukils, globals->ils, globals->ifpm,
                        pathfilm, numfpm, numpar, globals->nk, &T_nk)) { /*  кадр не прочитан */
                /* индекс по массиву инф.-лог. схемы */
                i = globals->ifpm[numfpm].setofiel_fpm[numpar];
                printf("ФИЛЬМ Кадр No. %u не прочитан параметр %s(%s)\n",
                       globals->nk, globals->ifpm[numfpm].name_fpm,
                       globals->ils[i].name_iel);
            }
    }
    return (0);
}
#endif
