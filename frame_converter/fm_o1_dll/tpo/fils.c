/*
 * Формирование информационно-логической схемы
 *
 * $Revision: 1.0 $
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "../uvp/kadr_def.h"

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#include "../tpo/ils_def.h"

#include "../uvp/uvp_glob.h"

#ifdef _FK_BAO
#include "../FK/FK_BAO/FK_BAO_ConstMaxDef.h"
#endif

#ifdef SGNT
extern uint32_t     msz; /* for signature */
#endif

/* процедура сравнения строк на равенство */
uint16_t
strravn(int8_t *c1, int8_t *c2)
{
    uint16_t            i, l;

    if (strlen(c1) == strlen(c2)) {
        l = MIN(strlen(c1), strlen(c2));
        if (l < 1)
            return 0; /* одна из строк нулевой длины */
        for (i = 0; i < l; i++)
            if (c1[i] != c2[i])
                return 0; /* есть несличение */
    } else
        return 0;
    return 1; /* нет  несличений */
}

/*
 * Производит поиск имени параметра,
 * заданного параметром name в ИЛС
 * возвращаемое значение - индекс по ИЛС (удачный поиск)
 *             N_ILS+1   - при неудавшемся поиске
 */
uint16_t getnumparam(
    spec_iel_t          *ils,
    uint16_t            numel,
    int8_t              *name)
{
    uint16_t            i;

    for (i = 0; i < numel; i++) {
        if (strravn(ils[i].name_iel, name))
            return i;
    }
    return numel + 1; /* не найдено */
}

void
form_num_ku(
    spec_iel_t          *ils,   /* ИНФ.-ЛОГ. схема */
    uint16_t            numel,  /* число iel*/
    spec_fpm_t          *ifpm,  /* ИНФ.-ЛОГ. схема  ФПМ */
    uint16_t            N_FPM)  /* число ФПМ */
{
    uint16_t            i, ipar;
    uint8_t             numfpm;
    int32_t             yesread;

    for (i = 0; i < numel; i++) {
        ils[i].numfpmmod = - 1;
        if (ils[i].termact_iel.beforekadr_act)
            ils[i].numctrlpoint_iel = 1;
        else if (ils[i].termact_iel.betweenkadr_act)
            ils[i].numctrlpoint_iel = 0;
        else
            ils[i].numctrlpoint_iel = -1;
    }

    for (numfpm = 0; numfpm < N_FPM; numfpm++)
        for (ipar = 0; ipar < ifpm[numfpm].numberofiel_fpm; ipar++) {
            i = ifpm[numfpm].setofiel_fpm[ipar];
            if (ils[i].termact_iel.workingram_act)
                continue;
            /* if (ils[i].termact_iel.beforekadr_act) continue; */

            if (!ifpm[numfpm].access2iel_fpm[ipar].readonly_acc) {
                if (ils[i].termact_iel.beforekadr_act)
                    printf("beforekadr '%s' mod by FPM_%s\n", ils[i].name_iel, ifpm[numfpm].name_fpm);
                if (ils[i].numctrlpoint_iel == 2)
                    printf("FPM_%s modify '%s', after FPM_%s\n",
                    	ifpm[numfpm].name_fpm,
                    	ils[i].name_iel,
                    	ifpm[(int)ils[i].numfpmmod].name_fpm);
                ils[i].numctrlpoint_iel = 2;
                ils[i].numfpmmod = numfpm;
            } else
                if (ils[i].numctrlpoint_iel == -1) {
                    ils[i].termact_iel.betweenkadr_act = BETWEENKADR;
                    ils[i].numctrlpoint_iel = 0;
                }
        }

    for (i = 0; i < numel; i++) {
        if (ils[i].numctrlpoint_iel> 1) {
            yesread = 0;
            for (numfpm = ils[i].numfpmmod + 1; numfpm < N_FPM; numfpm++) {
                for (ipar = 0; ipar < ifpm[numfpm].numberofiel_fpm; ipar++)
                    if (i == ifpm[numfpm].setofiel_fpm[ipar]
                            && ifpm[numfpm].access2iel_fpm[ipar].readonly_acc) {
                        yesread = 1;
                        break;
                    }
                if (yesread)
                    break;
            }
            if (!yesread) {
                if (!ils[i].termact_iel.betweenkadr_act) {
                    ils[i].termact_iel.betweenkadr_act = BETWEENKADR;
//                    printf("after %s modify not betweenkadr '%s', no reading, set betweenkadr for OB\n"
//                           , ifpm[ils[i].numfpmmod].name_fpm, ils[i].name_iel);
                }
            }
        }
        if (ils[i].termact_iel.betweenkadr_act && ils[i].numfpmmod == -1 && !ils[i].termact_iel.betweenkadrconst_act) {
            ils[i].termact_iel.beforekadr_act = BEFOREKADR;
            ils[i].numctrlpoint_iel = 1;
            printf("betweenkadr '%s' not modify by FPM, set beforekadr for OB\n"
                   , ils[i].name_iel);
        }
    }
}

/* ========= МАКРОСЫ ФОРМИРОВАНИЯ ЭЛЕМЕНТОВ ИЛС =========== */

#ifdef SGNT

#ifndef PRAGMA_4
#define	sizeoft4	sizeoft = 8 * (int)((sizeoft + 7) / 8)
#else
#define	sizeoft4	sizeoft = 4 * (int)((sizeoft + 3) / 4)
#endif

#define form_eils(TT, XX, mk, ttu1, ttu2, ttu3, ttu4)\
    ind=ind_##XX; \
    memset((char*)(ils+ind), 0, sizeof (spec_iel_t)); \
    strcpy(ils[ind].name_iel, #XX); \
    ils[ind].valueram_iel = sizeof (TT); \
    ils[ind].sgnt = sgnt_##TT; \
    i = 0; sizeoft = 0; izt4 = 0; izt3= 0 ; izt2 = 0; \
    while ((sgnt_curt = ils[ind].sgnt[i]) != 0) { \
	if (sgnt_curt>4) {numt = sgnt_curt; sgnt_curt = ils[ind].sgnt[++i];} else numt = 1; \
    if (sgnt_curt==4) /* double */      {izt4=1; sizeoft4;} \
    if (sgnt_curt==3) /* float, long */ {izt3=1; sizeoft= 4*(int)((sizeoft+3)/4);} \
    if (sgnt_curt==2) /* short */       {izt2=1; sizeoft= 2*(int)((sizeoft+1)/2);} \
    sizeoft+=(pmsz[sgnt_curt-1]*numt); i++;} \
         	if (izt4==1) sizeoft4; \
	else if (izt3==1) sizeoft=4*(int)((sizeoft+3)/4); \
	else if (izt2==1) sizeoft=2*(int)((sizeoft+1)/2); \
	if (sizeoft!=ils[ind].valueram_iel) \
		return; \
    ils[ind].maxkolel     = mk; \
    ils[ind].kolel        = mk; \
    ils[ind].numctrlpoint_iel = 0; \
    ils[ind].typeofinit_iel.typeinit_iel = enuint8_tinit_iel; \
    memset(ils[ind].typeofinit_iel.uthatinit_iel.uint8_tinit_iel, '\0', 8); \
    ils[ind].termact_iel.betweenkadrconst_act = NOTBETWEENKADRCONST; \
    ils[ind].termact_iel.betweenkadr_act = ttu1; \
	ils[ind].termact_iel.beforekadr_act = ttu2; \
    ils[ind].termact_iel.insidekadr_act = ttu3; \
    ils[ind].termact_iel.workingram_act = ttu4;

#else

#define form_eils(TT, XX, mk, ttu1, ttu2, ttu3, ttu4) \
    ind=ind_##XX; \
    memset((char*)(ils+ind), 0, sizeof (spec_iel_t)); \
    strcpy(ils[ind].name_iel, #XX); \
    ils[ind].valueram_iel = sizeof (TT); \
    ils[ind].maxkolel     = mk; \
    ils[ind].kolel        = mk; \
    ils[ind].numctrlpoint_iel = 0; \
    ils[ind].typeofinit_iel.type_init = en_uint8_init; \
    memset(ils[ind].typeofinit_iel.uthat_init.uint8_init, '\0', 8); \
    ils[ind].termact_iel.betweenkadrconst_act = NOTBETWEENKADRCONST; \
    ils[ind].termact_iel.betweenkadr_act = ttu1; \
	ils[ind].termact_iel.beforekadr_act = ttu2; \
    ils[ind].termact_iel.insidekadr_act = ttu3; \
    ils[ind].termact_iel.workingram_act = ttu4;

#endif

#define SETBETWEENKADRCONST \
    if (ils[ind].termact_iel.betweenkadr_act)\
        ils[ind].termact_iel.betweenkadrconst_act = BETWEENKADRCONST

#define  formparfpm(fpm, parils, onlyread, found, modify)\
   if (numfpm != FPM_##fpm)\
	{printf("Spec 2 fpm on FPM_%s\n",ifpm[indfpm].name_fpm);\
	return 0;}\
   if (ipar == ifpm[indfpm].numberofiel_fpm)\
	{printf("Many param FPM_%s\n",ifpm[indfpm].name_fpm);\
	return 0;}\
   ifpm[indfpm].setofiel_fpm[ipar] = ind_##parils;\
   ifpm[indfpm].access2iel_fpm[ipar].readonly_acc = onlyread;\
   ifpm[indfpm].access2iel_fpm[ipar].fromscratch_acc = found;\
   ifpm[indfpm].access2iel_fpm[ipar].update_acc = modify;\
   ++ipar;

#define  formfpmdefaultes(fpm, kolpar, tlimit)\
   indfpm++; ipar = 0; numfpm = FPM_##fpm;\
   ifpm[indfpm].name_fpm = #fpm;\
   ifpm[indfpm].label_fpm = &fpm_##fpm;\
   ifpm[indfpm].numberofiel_fpm = kolpar;\
   ifpm[indfpm].setofiel_fpm\
	= (uint16_t *) calloc(kolpar, sizeof (uint16_t));\
           ifpm[indfpm].access2iel_fpm\
	= (access2iel_t*) calloc(kolpar, sizeof (access2iel_t));\
   ifpm[indfpm].tlimit_fpm = tlimit * 1000000;\
   ifpm[indfpm].tmax_fpm = 0;\
   ifpm[indfpm].nk_tmax_fpm = 0;\
   ifpm[indfpm].prskip_fpm = 0;\
   ifpm[indfpm].prrepeate_fpm = 1;\
   ifpm[indfpm].prpointca_fpm = 0;\
   ifpm[indfpm].typepointca_fpm = 0;\
   ifpm[indfpm].prcontrolpoint_fpm = 0;\
   ifpm[indfpm].numbercontrolpoint_fpm = 0

#define  controlfpmkolpar\
   if (ipar < ifpm[indfpm].numberofiel_fpm) {\
	   printf("Little param FPM_%s - параметров %5d (%5d)\n", ifpm[indfpm].name_fpm, ipar\
           ,ifpm[indfpm].numberofiel_fpm);\
	   return 0;\
   }

/* Формирование информационно-логической схемы TST */
int32_t
formilstst(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0;ind < N_ILS_TST; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);


    /* ============ EL0 ================= */
    form_eils(EL0_t, EL0, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ EL1 ================= */
    form_eils(EL1_t, EL1, N_EL1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    return ind;
}

fpm_exec_t fpm_0, fpm_1;

/* Формирование cпецификации модулей ФПМ TST */
int32_t
formifpmtst(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ 0 */

    formfpmdefaultes(0, 2, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(0, EL0, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(0, EL1, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;



    /*      ===================== ФПМ 1 */

    formfpmdefaultes(1, 2, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(1, EL0, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(1, EL1, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

    return indfpm;
}

#ifndef _FM_O1

/* Формирование информационно-логической схемы TO */
int32_t
formilsTO(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /* заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_TO; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

    /* ============ SD_ob ================= */
    form_eils(sd_ob_t, SD_ob, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ SD ================= */
    form_eils(sd_t, SD, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_com ================= */
    form_eils(par_com_t, Par_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	 /* ============ Par_com ================= */
    form_eils(par_com_t, Par_com_spk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_target ================= */
    form_eils(par_target_t, Par_target, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_to ================= */
    form_eils(par_to_t, Par_to, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_po ================= */
    form_eils(par_po_t, Par_po, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_op ================= */
    form_eils(par_op_t, Par_op, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

#if !defined _WITHOUT_PER || defined _PAR_KA_BD
    /* ============ Par_per ================= */
    form_eils(par_per_t, Par_per, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif

    /* ============ BUF_SLI ================= */
    form_eils(buf_sli_t, BUF_SLI, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ b2sli ================= */
    form_eils(b2sli_t, b2sli, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ b2i01 ================= */
    form_eils(b2i01_t, b2i01, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Mb ================= */
    form_eils(Mb_t, Mb, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ R1 ================= */
    form_eils(R1_t, R1, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ H ================= */
    form_eils(H_t, H, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ U10 ================= */
    form_eils(U10_t, U10, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ CAT_tr ================= */
    form_eils(Cat_tr_t, CAT_tr, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ CAT_B ================= */
    form_eils(Cat_B_t, CAT_B, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ CAT_B_pix ================= */
    form_eils(Cat_B_pix_t, CAT_B_pix, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	/* ============ CAT_Bprit ================= */
    form_eils(Cat_Bprit_t, CAT_Bprit, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ M32 ================= */
    form_eils(M_32_t, M32, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Q_per ================= */
    form_eils(Q_per_t, Q_per, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ D_pr ================= */
    form_eils(d_pr_t, D_pr, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_gospr ================= */
    form_eils(par_gospr_t, Par_gospr, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

#ifdef _PKOOI_O2
	/* ============ Par_gospr_2_7 ================= */
    form_eils(par_gospr_2_7_t, Par_gospr_2_7, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif

    /* ============ Par_dost ================= */
    form_eils(par_dost_t, Par_dost, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_sli ================= */
    form_eils(par_sli_t, Par_sli, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_ngc ================= */
    form_eils(par_ngc_t, Par_ngc, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ K1M ================= */
    form_eils(K1M_t, K1M, Nzk_max, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Nisk ================= */
    form_eils(Nisk_t, Nisk, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ BCO ================= */
    form_eils(BCO_t, BCO, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Rab_NGC ================= */
    form_eils(char, Rab_NGC, sizeof (Mpar_t) * Ng_av_max,
        NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, WORKING)

    /* ============ CAT_B_ob ================= */
    form_eils(Cat_B_t, CAT_B_ob, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_jv_z ================= */
    form_eils(par_JV_z_t, Par_jv_z, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ KJV ================= */
    form_eils(KJV_t, KJV, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ KJV_N ================= */
    form_eils(KJV_t, KJV_N, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ BUF_BAO_V ================= */
    form_eils(buf_bao_v_t, BUF_BAO_V, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ M33 ================= */
    form_eils(M_33_t, M33, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ SIS_BAO_V ================= */
    form_eils(sis_bao_v_t, SIS_BAO_V, 4, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkSD ================= */
    form_eils(sd_t, upkSD, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkPar_com ================= */
    form_eils(par_com_t, upkPar_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkPar_target ================= */
    form_eils(par_target_t, upkPar_target, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ fkp4Par_com ================= */
    form_eils(par_com_t, fkp4Par_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkPar_to ================= */
    form_eils(par_to_t, upkPar_to, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkPar_po ================= */
    form_eils(par_po_t, upkPar_po, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkR1 ================= */
    form_eils(R1_t, upkR1, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkU10 ================= */
    form_eils(U10_t, upkU10, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ upkH ================= */
    form_eils(H_t, upkH, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkCAT_tr ================= */
    form_eils(Cat_tr_t, upkCAT_tr, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkCAT_B ================= */
    form_eils(Cat_B_t, upkCAT_B, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ upkCAT_B_pix ================= */
    form_eils(Cat_B_pix_t, upkCAT_B_pix, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ upkCAT_Bprit ================= */
    form_eils(Cat_Bprit_t, upkCAT_Bprit, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ toRab ================= */
    form_eils(char, toRab, toRab_len, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, WORKING)

    /* ============ toX ================= */
   form_eils(int16_t, toX, 0 /* see uvp_init_ils()*/, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

#ifndef _WITHOUT_FVI
    /* ============ Nvi1 ================= */
    form_eils(Nvi_t, Nvi1, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Nvi1g ================= */
    form_eils(Nvi_t, Nvi1g, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ NviJv ================= */
    form_eils(Nvi_t, NviJv, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ M_VIX ================= */
    form_eils(M_VIX_t, M_VIX, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ BUF_BSnv ================= */
    form_eils(BUF_BSnv_t, BUF_BSnv, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ BUF_BSnvBRTK ================= */
    form_eils(BUF_BSnv_t, BUF_BSnvBRTK, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Rab_FVI ================= */
    form_eils(char, Rab_FVI, Rab_FVI_len, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, WORKING)
#endif

#if !defined _WITHOUT_FK  || defined _PAR_KA_BD
    /* ============ Par_fk ================= */
    form_eils(par_fk_t, Par_fk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif

#ifndef _WITHOUT_FK
    /* ============ X_f ================= */
    form_eils(short, X_f, Ny_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Y_f ================= */
    form_eils(short, Y_f, Ny_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkPar_fk ================= */
    form_eils(par_fk_t, upkPar_fk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkX_f ================= */
    form_eils(short, upkX_f, Ny_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upkY_f ================= */
    form_eils(short, upkY_f, Ny_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif

#ifdef _PKOOI_O2
    /* ============ Par_op_XKO_26 ================= */
    form_eils(par_op_XKO_26_t, Par_op_XKO_26, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif

    return ind;
}

#ifndef _WITHOUT_FK
fpm_exec_t fpm_FK, fpm_upkFK;
#endif

fpm_exec_t fpm_TR, fpm_OP, fpm_SLI, fpm_SDV,
#ifndef _WITHOUT_PER
	fpm_PER,
#endif
	fpm_ID, fpm_NGC, fpm_OPG,
    fpm_JV, fpm_JVB, fpm_GOS, fpm_DOST,
#ifndef _WITHOUT_FVI
	fpm_FVI,
#endif
#ifndef _WITHOUT_FK
	fpm_FK,
#endif
	fpm_upkTR, fpm_upkOP, fpm_upkSDV;

#ifdef _PKOOI_O2
fpm_exec_t fpm_onoOP, fpm_onoID, fpm_onoOPG;
#endif

/* Формирование cпецификации модулей ФПМ TO */
int32_t
formifpmTO(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar, npar;

    /*      ===================== ФПМ SLI */

    formfpmdefaultes(SLI, 7, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(SLI, SD_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, upkPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, Par_sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, b2sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, BUF_SLI, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(SLI, Mb, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;


#ifndef _WITHOUT_FK

    /*      ===================== ФПМ FK */

    formfpmdefaultes(FK, 7, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(FK, SD_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(FK, SD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(FK, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FK, Par_fk, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FK, X_f, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(FK, Y_f, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FK, toRab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ upkFK */

    formfpmdefaultes(upkFK, 7, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(upkFK, SD_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkFK, upkSD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkFK, upkPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkFK, upkPar_fk, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkFK, upkX_f, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(upkFK, upkY_f, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkFK, toRab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

#endif

    /*      ===================== ФПМ upkSDV */

    formfpmdefaultes(upkSDV, 6, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(upkSDV, SD_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, upkSD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, upkPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, upkPar_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


   /*      ===================== ФПМ upkTR */
    npar = 21;
#ifdef _PKOOI_O2
    npar += 4;
#endif

    formfpmdefaultes(upkTR, npar, 2.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(upkTR, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkSD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkPar_to, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkCAT_B, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, upkCAT_B_pix, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, upkR1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkH, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkCAT_tr, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(upkTR, CAT_tr, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(upkTR, upkU10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, D_pr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, Q_per, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, upkPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkPar_target, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(upkTR, Par_jv_z, READONLY, NOTFROMSCR, NOTUPDATE);

#ifdef _PKOOI_O2
    /* Фиктивные параметры для линейной фильтрации */

    formparfpm(upkTR, toX, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, R1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, H, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, U10, READWRITE, FROMSCRATCH, NOTUPDATE);
#endif

    formparfpm(upkTR, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, BUF_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ SDV */

    formfpmdefaultes(SDV, 6, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(SDV, SD_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, SD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Par_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


   /*      ===================== ФПМ TR */
    npar = 21;
#ifdef _PKOOI_O2
    npar += 4;
#endif

    formfpmdefaultes(TR, npar, 2.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(TR, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, SD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_to, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, CAT_B, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, CAT_B_pix, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, R1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, H, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, CAT_tr, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(TR, upkCAT_tr, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(TR, U10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, D_pr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, Q_per, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_target, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(TR, Par_jv_z, READONLY, NOTFROMSCR, NOTUPDATE);

#ifdef _PKOOI_O2
    /* Фиктивные параметры для линейной фильтрации */

    formparfpm(TR, toX, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkR1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkH, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkU10, READWRITE, FROMSCRATCH, NOTUPDATE);
#endif

    formparfpm(TR, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, BUF_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;

#ifndef _WITHOUT_PER
    /*      ===================== ФПМ PER */

    formfpmdefaultes(PER, 12, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(PER, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, upkSD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, Par_per, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, upkPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, Par_to, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, CAT_B_pix, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, CAT_tr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, upkCAT_tr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, Q_per, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PER, K1M, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(PER, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;
#endif

    /*      ===================== ФПМ ID */

    formfpmdefaultes(ID, 9, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(ID, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, CAT_Bprit, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, upkCAT_Bprit, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, CAT_B_pix, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, upkCAT_B_pix, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, CAT_B, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, upkCAT_B, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, CAT_B_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ OP */

    formfpmdefaultes(OP, 6, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(OP, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OP, Par_op, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OP, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OP, M32, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(OP, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OP, CAT_B_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ NGC */

    formfpmdefaultes(NGC, 10, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(NGC, Par_ngc, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, BUF_SLI, READONLY, NOTFROMSCR, UPDATE);

    formparfpm(NGC, M32, READONLY, NOTFROMSCR, UPDATE);

    formparfpm(NGC, U10, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, K1M, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, Nisk, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(NGC, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ OPG */

    formfpmdefaultes(OPG, 12, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(OPG, Par_ngc, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, Par_op, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, Nisk, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, BUF_SLI, READONLY, NOTFROMSCR, UPDATE);

    formparfpm(OPG, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, M32, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(OPG, BCO, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, K1M, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(OPG, Rab_NGC, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ JV */

    formfpmdefaultes(JV, 9, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(JV, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(JV, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(JV, KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, Par_jv_z, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(JV, SIS_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, KJV_N, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, BUF_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, M33, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ DOST */

    formfpmdefaultes(DOST, 3, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(DOST, Par_dost, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(DOST, M32, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(DOST, M33, READWRITE, NOTFROMSCR, UPDATE);

    controlfpmkolpar;

#ifndef _WITHOUT_FVI
    /*      ===================== ФПМ FVI */

    formfpmdefaultes(FVI, 17, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(FVI, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, SD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, upkSD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, b2sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, M32, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, M33, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, R1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, H, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, upkR1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, upkH, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FVI, Nvi1, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(FVI, Nvi1g, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(FVI, NviJv, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(FVI, M_VIX, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FVI, BUF_BSnv, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FVI, BUF_BSnvBRTK, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FVI, Rab_FVI, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;
#endif

    return indfpm;
}


#else
int32_t formifpmTO(spec_fpm_t *ifpm) {return -1;}
int32_t formilsTO(spec_iel_t *ils) {return -1;}
#endif /* !_FM_O1 */

#ifdef _PKOOI_O2
/* Формирование cпецификации модулей ФПМ TO канала ДНО ПКООИ-О2 */
int32_t
formifpmTO_DNO(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar, npar;

    /*      ===================== ФПМ SLI */

    formfpmdefaultes(SLI, 6, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(SLI, SD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, Par_sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, b2sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, BUF_SLI, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(SLI, Mb, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ SDV */

    formfpmdefaultes(SDV, 5, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(SDV, SD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Par_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


   /*      ===================== ФПМ TR */
    npar = 25;

    formfpmdefaultes(TR, npar, 2.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(TR, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, SD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_to, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, CAT_B, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, CAT_B_pix, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, R1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, H, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, CAT_tr, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(TR, CAT_tr, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(TR, U10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, D_pr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, Q_per, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_target, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(TR, Par_jv_z, READONLY, NOTFROMSCR, NOTUPDATE);

    /* Фиктивные параметры для линейной фильтрации */

    formparfpm(TR, toX, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkR1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkH, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkU10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, BUF_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, toRab, READWRITE, FROMSCRATCH, UPDATE);

#if 0
    /*      ===================== ФПМ onoOP */

    formfpmdefaultes(onoOP, 6, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(onoOP, SD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, Par_op_XKO_26, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, M32, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(onoOP, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, CAT_B, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;
#endif
    return indfpm;
}

/* Формирование cпецификации модулей ФПМ TO канала ОНО ПКООИ-О2 */
int32_t
formifpmTO_ONO(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar, npar;

    /*      ===================== ФПМ SLI */

    formfpmdefaultes(SLI, 6, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(SLI, SD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, Par_sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, b2sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SLI, BUF_SLI, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(SLI, Mb, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ upkSDV */

    formfpmdefaultes(upkSDV, 5, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(upkSDV, upkSD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, upkPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, upkPar_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkSDV, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


   /*      ===================== ФПМ upkTR */
    npar = 25;

    formfpmdefaultes(upkTR, npar, 2.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(upkTR, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkSD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkPar_to, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkCAT_B, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, upkCAT_B_pix, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, upkR1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkH, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkCAT_tr, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(upkTR, CAT_tr, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(upkTR, upkU10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, D_pr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, Q_per, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, upkPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, upkPar_target, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(upkTR, Par_jv_z, READONLY, NOTFROMSCR, NOTUPDATE);

    /* Фиктивные параметры для линейной фильтрации */

    formparfpm(upkTR, toX, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, R1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, H, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, U10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(upkTR, BUF_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(upkTR, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ SDV */

    formfpmdefaultes(SDV, 5, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(SDV, SD, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Par_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(SDV, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


   /*      ===================== ФПМ TR */
    npar = 25;

    formfpmdefaultes(TR, npar, 2.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(TR, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, SD, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_to, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, CAT_B, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, CAT_B_pix, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, R1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, H, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, CAT_tr, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(TR, upkCAT_tr, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(TR, U10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, D_pr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, Q_per, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_target, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(TR, Par_jv_z, READONLY, NOTFROMSCR, NOTUPDATE);

    /* Фиктивные параметры для линейной фильтрации */

    formparfpm(TR, toX, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkR1, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkH, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, upkU10, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(TR, BUF_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(TR, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


#if 1
    /*      ===================== ФПМ ID */

    formfpmdefaultes(ID, 9, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(ID, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, CAT_Bprit, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, upkCAT_Bprit, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, CAT_B_pix, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, upkCAT_B_pix, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(ID, CAT_B, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, upkCAT_B, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(ID, CAT_B_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;

    /*      ===================== ФПМ onoOP */

    formfpmdefaultes(onoOP, 6, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(onoOP, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, Par_op_XKO_26, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, Par_gospr_2_7, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, M32, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(onoOP, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOP, CAT_B_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ NGC */

    formfpmdefaultes(NGC, 10, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(NGC, Par_ngc, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, BUF_SLI, READONLY, NOTFROMSCR, UPDATE);

    formparfpm(NGC, M32, READONLY, NOTFROMSCR, UPDATE);

    formparfpm(NGC, U10, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, K1M, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, Nisk, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(NGC, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(NGC, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ onoOPG */

    formfpmdefaultes(onoOPG, 12, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(onoOPG, Par_ngc, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, Par_op, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, Par_gospr_2_7, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, Nisk, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, BUF_SLI, READONLY, NOTFROMSCR, UPDATE);

    formparfpm(onoOPG, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, M32, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(onoOPG, BCO, READWRITE, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, K1M, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, Mb, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(onoOPG, Rab_NGC, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;

#endif
    /*      ===================== ФПМ JV */

    formfpmdefaultes(JV, 9, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(JV, SD_ob, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(JV, BUF_SLI, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(JV, KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, Par_jv_z, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(JV, SIS_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, KJV_N, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, BUF_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, M33, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(JV, toRab, READWRITE, FROMSCRATCH, UPDATE);

    controlfpmkolpar;


    /*      ===================== ФПМ DOST */

    formfpmdefaultes(DOST, 3, 0.1);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(DOST, Par_dost, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(DOST, M32, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(DOST, M33, READWRITE, NOTFROMSCR, UPDATE);

    controlfpmkolpar;


    return indfpm;
}
#endif /* _PKOOI_O2 */

#ifdef _PO_ENABLED

/* Формирование информационно-логической схемы первичной обработки */
int32_t
formilsPO(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_PO; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

    /* ============ BM_data ================= */
    form_eils(Desc_BM_PO_t, BM_data, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ poPar_po ================= */
    form_eils(par_po_t, poPar_po, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ poPar_com ================= */
    form_eils(par_com_t, poPar_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ poPar_target ================= */
    form_eils(par_target_t, poPar_target, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

#ifndef _MultiCore
    /* ============ X ================= */
    form_eils(int16_t, X, poNum_pixs, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Fon ================= */
    form_eils(int16_t, Fon, poNum_pixs, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ X1 ================= */
    form_eils(int16_t, X1, poNum_pixs, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Xp ================= */
    form_eils(int16_t, Xp, poNum_pixs, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Y ================= */
    form_eils(int16_t, Y, poNum_pixs, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ can ================= */
    form_eils(int16_t, can, poNum_pixs, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ PD ================= */
    form_eils(int16_t, PD, poNum_pixs, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Mtot ================= */
    form_eils(mtot_t, Mtot, poNtot, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Z ================= */
    form_eils(z_t, Z, 306, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Tnp ================= */
    form_eils(int32_t, Tnp, 9 * 8 * 1024, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ b_f ================= */
    form_eils(int32_t, b_f, 8 * 3 * 11, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

#ifdef _PKOOI_O2
    /* ============ Tlp ================= */
    form_eils(int32_t, Tlp, 9 * 1024, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif

    /* ============ poRab ================= */
    form_eils(int8_t, poRab, PO_Rab_len,
        NOTBETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, WORKING)

#endif /* _MultiCore */

    return ind;
}

fpm_exec_t fpm_PO;

/* Формирование cпецификации модулей ФПМ первичной обработки */
int32_t
formifpmPO(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ PO */

#ifdef _MultiCore
    formfpmdefaultes(PO, 0, 3.5);
#else

#ifndef _PKOOI_O2
    formfpmdefaultes(PO, 16, 3.5);
#else
    formfpmdefaultes(PO, 17, 3.5);
#endif

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(PO, BM_data, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PO, Fon, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, X, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PO, X1, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, Xp, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, Y, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, can, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, Mtot, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, Z, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, Tnp, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, b_f, READWRITE, FROMSCRATCH, NOTUPDATE);

#ifdef _PKOOI_O2
    formparfpm(PO, Tlp, READWRITE, FROMSCRATCH, NOTUPDATE);
#endif

    formparfpm(PO, poPar_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PO, poPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PO, poPar_target, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(PO, PD, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(PO, poRab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;
#endif /* _MultiCore */

    return indfpm;
}

#else
int32_t formifpmPO(spec_fpm_t *ifpm) {return -1;}
int32_t formilsPO(spec_iel_t *ils) {return -1;}
#endif

#ifdef _FK_BAO
/* Функциональный контроль БАО */
/* Формирование информационно-логической схемы */
int32_t
formilsFKB(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_FKB; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

    /* ============ UVP_StruPtr ================= */
    form_eils(FK_BAO_ParOtUVP_StruType, UVP_StruPtr, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ MemPtr ================= */
    form_eils(char, MemPtr, FK_BAO_CONST_INT_SIZE_SHPK_MAX, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ VP_CharPtr ================= */
    form_eils(char, VP_CharPtr, FK_BAO_CONST_INP_PAR_SIZE_SHPK_MAX, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ KadrShortPtr ================= */
    form_eils(unsigned short, KadrShortPtr, Ny_max * Nx_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ SbFrPtr ================= */
    form_eils(unsigned char, SbFrPtr, Ny_max, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ MaskStruPtr ================= */
    form_eils(par_target_t, MaskStruPtr, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ UsrTemKadrPtr ================= */
    form_eils(unsigned short, UsrTemKadrPtr, Ny_max * Nx_max, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ NastrPar ================= */
    form_eils(FK_BAO_UVP_NastrParStruType, NastrPar, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    return ind;
}

fpm_exec_t fpm_FKB;

/* Формирование cпецификации модулей ФПМ первичной обработки */
int32_t
formifpmFKB(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ FKB */

    formfpmdefaultes(FKB, 8, 5.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(FKB, UVP_StruPtr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FKB, MemPtr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FKB, VP_CharPtr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FKB, KadrShortPtr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FKB, SbFrPtr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FKB, MaskStruPtr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(FKB, UsrTemKadrPtr, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(FKB, NastrPar, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;

    return indfpm;
}
#endif

#if defined _FORM_IK15 && !defined _PKOOI_O2 || defined _PKOOI_CIK
/* Формирование информационно-логической схемы СПО-СОИ КИК */
int32_t
formilsCIK(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_CIK; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

    /* ============ cikSD1 ================= */
    form_eils(sd_t, cikSD1, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cikPar_com ================= */
    form_eils(par_com_t, cikPar_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upk_cikPar_com ================= */
    form_eils(par_com_t, upk_cikPar_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cikX ================= */
    form_eils(int16_t, cikX, Ny_max * Nx_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upk_cikX ================= */
    form_eils(int16_t, upk_cikX, Ny_max * Nx_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cik_b2sli ================= */
    form_eils(b2sli_t, cik_b2sli, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cikPar_IK15 ================= */
    form_eils(par_IK15_t, cikPar_IK15, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cikPar_IK8 ================= */
    form_eils(par_IK8_t, cikPar_IK8, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cikM_VIX ================= */
    form_eils(M_VIX_t, cikM_VIX, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Buf_M_VIX ================= */
    form_eils(uint8_t, Buf_M_VIX, sizeof (M_VIX_t) * N_m_vix_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Mzbk ================= */
    form_eils(uint8_t, Mzbk, SZOF_Mzbk * 2, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cik_kadr_IK15 ================= */
    form_eils(uint8_t, cik_kadr_IK15, IK15_SZ, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cik_kadr_IK8 ================= */
    form_eils(uint8_t, cik_kadr_IK8, IK8_SZ, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cikSIS_BAO_V ================= */
    form_eils(sis_bao_v_t, cikSIS_BAO_V, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cik_buf_upr_UPK ================= */
    form_eils(buf_upr_UPK_t, cik_buf_upr_UPK, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cik_cbk_i18 ================= */
    form_eils(CBK_i18_t, cik_cbk_i18, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ cik_cbk_i18 ================= */
    form_eils(CBK_i10_t, cik_cbk_i10, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ cikRab ================= */
    form_eils(int8_t, cikRab, Rab_IK15_len,
        NOTBETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, WORKING)

    return ind;
}

fpm_exec_t fpm_CIK, fpm_CIK8;

/* Формирование cпецификации модулей ФПМ СПО-СОИ КИК */
int32_t
formifpmCIK(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ КИК15 */

    formfpmdefaultes(CIK, 16, 3.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(CIK, cikSD1, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(CIK, cikPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, upk_cikPar_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, cikX, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(CIK, upk_cikX, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(CIK, cik_b2sli, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, cikPar_IK15, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, cikM_VIX, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, Buf_M_VIX, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(CIK, Mzbk, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, cik_kadr_IK15, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(CIK, cikSIS_BAO_V, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, cik_buf_upr_UPK, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(CIK, cik_cbk_i10, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, cik_cbk_i18, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK, cikRab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;


   /*      ===================== ФПМ КИК8 */

    formfpmdefaultes(CIK8, 4, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(CIK8, cikSD1, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(CIK8, cikPar_IK8, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK8, cikM_VIX, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CIK8, cik_kadr_IK8, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

    return indfpm;
}
#endif

#ifdef _PKOOI_O1
/* Формирование информационно-логической схемы ПКООИ-О1 */
int32_t
formilsO1(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_O1; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

    /* ============ SD1 ================= */
    form_eils(sd_o1_t, SD1, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o1bufMRZ ================= */
    form_eils(bufMRZ_t, o1bufMRZ, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o1Par_po ================= */
    form_eils(par_po_t, o1Par_po, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upk_o1Par_po ================= */
    form_eils(par_po_t, upk_o1Par_po, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o1Par_com ================= */
    form_eils(par_com_t, o1Par_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ upk_o1Par_com ================= */
    form_eils(par_com_t, upk_o1Par_com, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_IK15 ================= */
    form_eils(par_IK15_t, Par_IK15, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_IK8 ================= */
    form_eils(par_IK8_t, Par_IK8, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ kadr_IK15 ================= */
    form_eils(int8_t, kadr_IK15, IK15_S * IK15_B, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ M_SLI_orPi8 ================= */
    form_eils(m_sli_orPi8_t, M_SLI_orPi8, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ o1X ================= */
    form_eils(int16_t, o1X, Ny_max * Nx_max, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ upk_o1X ================= */
    form_eils(int16_t, upk_o1X, Ny_max * Nx_max, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Bvix_1 ================= */
    form_eils(bvix_1_t, Bvix_1, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Bvix_2 ================= */
    form_eils(bvix_2_t, Bvix_2, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Bvix_3 ================= */
    form_eils(bvix_3_t, Bvix_3, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ buf_o1_obz ================= */
    form_eils(buf_o1_obz_t, buf_o1_obz, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ buf_o1_ono ================= */
    form_eils(buf_o1_ono_t, buf_o1_ono, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ buf_o1_dno ================= */
    form_eils(buf_o1_dno_t, buf_o1_dno, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ buf_o1_kbo ================= */
    form_eils(buf_o1_kbo_t, buf_o1_kbo, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

#ifdef _PAR_KA_BD
    /* ============ BUF_Par_KA_o1 ================= */
	form_eils(buf_par_ka_t, BUF_Par_KA_o1, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif

    /* ============ o1Rab ================= */
    form_eils(int8_t, o1Rab, Rab_IK15_len,
        NOTBETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, WORKING)

    return ind;
}

fpm_exec_t fpm_O1;

/* Формирование cпецификации модулей ФПМ ПКООИ-О1 */
int32_t
formifpmO1(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ О1 */

#ifdef _PAR_KA_BD
    formfpmdefaultes(O1, 21, 3.5);
#else
    formfpmdefaultes(O1, 20, 3.5);
#endif

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(O1, o1bufMRZ, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, SD1, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(O1, o1X, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, upk_o1X, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, o1Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, o1Par_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, upk_o1Par_com, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, upk_o1Par_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, Par_IK15, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, kadr_IK15, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, Par_IK8, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, M_SLI_orPi8, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O1, Bvix_1, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, Bvix_2, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, Bvix_3, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, buf_o1_obz, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, buf_o1_kbo, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, buf_o1_ono, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O1, buf_o1_dno, READWRITE, FROMSCRATCH, NOTUPDATE);

#ifdef _PAR_KA_BD
	formparfpm(O1, BUF_Par_KA_o1, READWRITE, FROMSCRATCH, NOTUPDATE);
#endif

    formparfpm(O1, o1Rab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

    return indfpm;
}
#endif

#ifdef _PKOOI_O2

/* Формирование информационно-логической схемы ПКООИ-О2 */
int32_t
formilsO2(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_O2; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

	/* ============ o2bufMRZ ================= */
    form_eils(bufMRZ_t, o2bufMRZ, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o2SD ================= */
    form_eils(sd_ob_t, o2SD, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ ROR_data ================= */
    form_eils(ROR_data_t, ROR_data, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o2BUF_SLI ================= */
    form_eils(buf_sli_t, o2BUF_SLI, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o2Par_sli ================= */
    form_eils(par_sli_t, o2Par_sli, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o2Par_com_shpk ================= */
    form_eils(par_com_t, o2Par_com_shpk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o2Par_com_upk ================= */
    form_eils(par_com_t, o2Par_com_upk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o2Par_target ================= */
    form_eils(par_target_t, o2Par_target, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o2Par_op_XKO_26 ================= */
    form_eils(par_op_XKO_26_t, o2Par_op_XKO_26, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o2Par_op ================= */
    form_eils(par_op_t, o2Par_op, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o2Par_gospr ================= */
    form_eils(par_gospr_t, o2Par_gospr, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	 /* ============ o2Par_gospr27 ================= */
    form_eils(par_gospr_2_7_t, o2Par_gospr_2_7, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ Par_dost ================= */
    form_eils(par_dost_t, o2Par_dost, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_comb_IN ================= */
    form_eils(par_comb_IN_t, Par_comb_IN, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_ngc ================= */
    form_eils(par_ngc_t, o2Par_ngc, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o2spkCAT_Bprit ================= */
    form_eils(Cat_Bprit_t, o2spkCAT_Bprit, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ o2upkCAT_Bprit ================= */
    form_eils(Cat_Bprit_t, o2upkCAT_Bprit, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ o2CAT_B ================= */
    form_eils(Cat_B_t, o2CAT_B, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ o2_spkU10 ================= */
    form_eils(U10_t, o2_spkU10, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ o2K1M ================= */
    form_eils(K1M_t, o2K1M, Nzk_max, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o2Nisk ================= */
    form_eils(Nisk_t, o2Nisk, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	/* ============ o2BCO ================= */
    form_eils(BCO_t, o2BCO, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	/* ============ Par_JV_z ================= */
//    form_eils(par_JV_z_t, o2Par_JV, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ KJV ================= */
//    form_eils(KJV_t, o2KJV, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ SIS_BAO_V ================= */
//    form_eils(sis_bao_v_t, o2SIS_BAO_V, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	 /* ============ b2_o1_obz ================= */
    form_eils(b2_o1_obz_t, b2_o1_obz, 1, NOTBETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ buf_kbo_obz ================= */
    form_eils(b2_kbo_obz_t, b2_kbo_obz, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ b2_ono_obz ================= */
    form_eils(b2_ono_obz_t, b2_ono_obz, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ b2_dno_obz ================= */
    form_eils(b2_dno_obz_t, b2_dno_obz, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ Bvx_o1 ================= */
    form_eils(Bvx_o1_t, Bvx_o1, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Bvx_kbo ================= */
    form_eils(Bvx_kbo_t, Bvx_kbo, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Bvx_ono ================= */
    form_eils(Bvx_ono_t, Bvx_ono, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ Bvx_dno ================= */
    form_eils(Bvx_dno_t, Bvx_dno, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ buf_obz_onn ================= */
    form_eils(buf_obz_onn_t, Buf_obz_onn, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Buf_otobr27 ================= */
    form_eils(buf_otobrO27_t, buf_otobr27, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Buf_to_ot ================= */
    form_eils(buf_to_ot_t, Buf_to_ot, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ BZ ================= */
    form_eils(bz_t, BZ_os, N_M32_max, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)
    form_eils(bz_t, BZ_b, N_M32_max, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)
	form_eils(bz_t, BZ_jv_os, N_M33_max, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)
    form_eils(bz_t, BZ_jv_b, N_M33_max, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	/* ============ buf_CAT_B_dno ================= */
	form_eils(buf_CAT_B_dno_t, buf_CAT_B_dno, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

#ifdef _PAR_KA_BD
	/* ============ BUF_Par_KA_o2 ================= */
	form_eils(buf_par_ka_t, BUF_Par_KA_o2, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)
#endif

   	/* ============ o2Rab ================= */
    form_eils(char, o2Rab, 10000000, NOTBETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, WORKING)

    return ind;
}

fpm_exec_t fpm_O2;

/* Формирование cпецификации модулей ФПМ ПКООИ-О2 */
int32_t
formifpmO2(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

       /*      ===================== ФПМ О2 */

#ifdef _PAR_KA_BD
    formfpmdefaultes(O2, 40, 3.5);
#else
    formfpmdefaultes(O2, 39, 3.5);
#endif

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

	formparfpm(O2, o2bufMRZ, READWRITE, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2SD, READWRITE, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, ROR_data, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(O2, o2BUF_SLI, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(O2, o2Par_sli, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_com_shpk, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_com_upk, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_op_XKO_26, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_gospr_2_7, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_dost, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, Par_comb_IN, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_ngc, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2Par_op, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, o2spkCAT_Bprit, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(O2, o2upkCAT_Bprit, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(O2, o2CAT_B, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(O2, o2_spkU10, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(O2, o2BCO, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(O2, o2K1M, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O2, o2Nisk, READONLY, NOTFROMSCR, NOTUPDATE);

//	formparfpm(O2, o2Par_JV, READONLY, NOTFROMSCR, NOTUPDATE);

//	formparfpm(O2, o2KJV, READWRITE, FROMSCRATCH, NOTUPDATE);

//	formparfpm(O2, o2SIS_BAO_V, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O2, b2_o1_obz, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O2, b2_kbo_obz, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, b2_ono_obz, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O2, b2_dno_obz, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, Bvx_o1, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, Bvx_kbo, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, Bvx_ono, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, Bvx_dno, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, Buf_obz_onn, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, buf_otobr27, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, Buf_to_ot, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, BZ_os, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, BZ_b, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, BZ_jv_os, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, BZ_jv_b, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O2, o2Par_target, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O2, buf_CAT_B_dno, READWRITE, NOTFROMSCR, UPDATE);

#ifdef _PAR_KA_BD
	formparfpm(O2, BUF_Par_KA_o2, READWRITE, NOTFROMSCR, UPDATE);
#endif

	formparfpm(O2, o2Rab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

    return indfpm;
}

#if 0
/* Формирование информационно-логической схемы канала DNO ПКООИ-О2 */
int32_t
formilsDNO(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_DNO; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

	/* ============ o25bufMRZ ================= */
    form_eils(Desc_BM_PO_t, o25BM_data, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o25bufMRZ ================= */
    form_eils(/*buf*/MRZ_t, o25MRZ, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25SD_ob ================= */
    form_eils(sd_ob_t, o25SD_ob, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25SD1 ================= */
    form_eils(sd_t, o25SD1, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25BUF_SLI ================= */
    form_eils(buf_sli_t, o25BUF_SLI, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25Par_com ================= */
    form_eils(par_com_t, o25Par_com_upk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25Par_com ================= */
    form_eils(par_com_t, o25Par_com_spk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25Par_po ================= */
    form_eils(par_po_t, o25Par_po, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25Par_to ================= */
    form_eils(par_to_t, o25Par_to, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25Par_gospr ================= */
    form_eils(par_gospr_t, o25Par_gospr, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o25Par_sli ================= */
    form_eils(par_sli_t, o25Par_sli, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#ifndef _WITHOUT_FK
    /* ============ o25Par_fk ================= */
    form_eils(par_fk_t, o25Par_fk, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
#endif
    /* ============ buf_o1_dno ================= */
    form_eils(buf_o1_dno_t, o25buf_o1_dno, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ buf_dno_obz ================= */
    form_eils(buf_dno_obz_t, o25buf_dno_obz, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o2Rab ================= */
    form_eils(char, o25Rab, 100000000, NOTBETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, WORKING)

    return ind;
}


#if 0
fpm_exec_t fpm_O25;

/* Формирование cпецификации модулей ФПМ DNO ПКООИ-О2 */
int32_t
formifpmDNO(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ O25 */

    formfpmdefaultes(O25, 15, 3.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(O25, o25BM_data, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O25, o25MRZ, READWRITE, NOTFROMSCR, NOTUPDATE);

	formparfpm(O25, o25SD_ob, READWRITE, NOTFROMSCR, NOTUPDATE);

	formparfpm(O25, o25SD1, READWRITE, NOTFROMSCR, NOTUPDATE);

	formparfpm(O25, o25BUF_SLI, READWRITE, NOTFROMSCR, UPDATE);

	formparfpm(O25, o25Par_com_upk, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O25, o25Par_com_spk, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O25, o25Par_po, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O25, o25Par_to, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O25, o25Par_gospr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O25, o25Par_sli, READONLY, NOTFROMSCR, NOTUPDATE);

#ifndef _WITHOUT_FK

    formparfpm(O25, o25Par_fk, READONLY, NOTFROMSCR, NOTUPDATE);

#endif

    formparfpm(O25, o25buf_o1_dno, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O25, o25buf_dno_obz, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O25, o25Rab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

    return indfpm;
}
#endif
#endif

/* Формирование информационно-логической схемы канала KBO ПКООИ-О2 */
int32_t
formilsKBO(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_KBO; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

    /* ============ kboSD ================= */
    form_eils(sd_o2_kbo_t, kboSD, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_contr_PO ================= */
    form_eils(par_contr_PO_t, Par_contr_PO, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_contr_TR ================= */
    form_eils(par_contr_TR_t, Par_contr_TR, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Par_contr_OP ================= */
    form_eils(par_contr_OP_t, Par_contr_OP, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ buf_o1_kbo_in ================= */
    form_eils(buf_o1_kbo_t, buf_o1_kbo_in, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ BufR1s ================= */
    form_eils(R1_t, BufR1s, N_m_vix_max + 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ BufR1u ================= */
    form_eils(R1_t, BufR1u, N_m_vix_max + 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ kboR1s ================= */
    form_eils(R1_t, kboR1s, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ kboR1u ================= */
    form_eils(R1_t, kboR1u, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ kboM32 ================= */
    form_eils(M_32_t, kboM32, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ kboM33 ================= */
    form_eils(M_33_t, kboM33, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    return ind;
}

fpm_exec_t fpm_CPO, fpm_CTR, fpm_COP;

/* Формирование cпецификации модулей ФПМ KBO ПКООИ-О2 */
int32_t
formifpmKBO(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ CPO */

    formfpmdefaultes(CPO, 7, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(CPO, kboSD, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(CPO, Par_contr_PO, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CPO, buf_o1_kbo_in, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CPO, BufR1s, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CPO, BufR1u, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CPO, kboR1s, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(CPO, kboR1u, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

   /*      ===================== ФПМ CTR */

    formfpmdefaultes(CTR, 6, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(CTR, kboSD, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(CTR, Par_contr_TR, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CTR, Par_contr_OP, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CTR, buf_o1_kbo_in, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CTR, kboM32, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(CTR, kboM33, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;

#if 0
   /*      ===================== ФПМ COP */

    formfpmdefaultes(COP, 5, 0.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(COP, kboSD, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(COP, Par_contr_OP, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(COP, buf_o1_kbo_in, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(COP, BufM32b, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(COP, kboM32, READONLY, NOTFROMSCR, NOTUPDATE);

    controlfpmkolpar;
#endif
    return indfpm;
}

#endif /* _PKOOI_O2 */

#ifdef _PKOOI_O3
/* Формирование информационно-логической схемы ПКООИ-О3 */
int32_t
formilsO3(spec_iel_t *ils)
{
    uint16_t            ind;

#ifdef SGNT
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            i, sgnt_curt, sizeoft, numt, izt4, izt3, izt2;
#endif

    /*  заполнение ils  признаком ошибки */
    for (ind = 0; ind < N_ILS_O3; ind++)
        strcpy(ils[ind].name_iel, NAME_ERROR);

    /* ============ SD3 ================= */
    form_eils(sd_o3_t, SD3, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Bnak ================= */
    form_eils(Bnak_t, Bnak, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	 /* ============ Buf_napr ================= */
    form_eils(Buf_napr_t, Buf_napr, Napr_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)
    /* ============ Buf_syst ================= */

    form_eils(Buf_syst_t, Buf_syst, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o3Nvi1 ================= */
    form_eils(Nvi_t, o3Nvi1, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ o3Nvi1g ================= */
    form_eils(Nvi_t, o3Nvi1g, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	 /* ============ o3Nvi2 ================= */
    form_eils(Nvi_t, o3Nvi2, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	 /* ============ o3NviJv ================= */
    form_eils(Nvi_t, o3NviJv, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	 /* ============ BUF_OBZ_ONN ================= */
    form_eils(BUF_OBZ_ONN_t, BUF_OBZ_ONN, Napr_max, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ bufMRZ ================= */
    form_eils(bufMRZ_t, bufMRZ, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ M32u ================= */
    form_eils(M32u_t, M32u, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ M33u ================= */
    form_eils(M33u_t, M33u, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ All_zna4_sob ================= */
    form_eils(All_zna4_sob_t, All_zna4_sob, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

	/* ============ o3Par_dost ================= */
    form_eils(par_dost_t, o3Par_dost, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

	/* ============ o3Par_op ================= */
    form_eils(par_op_t, o3Par_op, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o3Par_gospr_2_7 ================= */
    form_eils(par_gospr_2_7_t, o3Par_gospr_2_7, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ par_ob_IUN ================= */
    form_eils(par_ob_IUN_t, par_ob_IUN, 1, NOTBETWEENKADR, BEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ Buf_nvidKTM32 ================= */
    form_eils(buf_nvidKTM32_t, Buf_nvidKTM32, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ Buf_nvidKTM33 ================= */
    form_eils(buf_nvidKTM33_t, Buf_nvidKTM33, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ buf_otobr3 ================= */
    form_eils(buf_otobrO3_t, buf_otobr3, 1, NOTBETWEENKADR, NOTBEFOREKADR, INTOKADR, NOTWORKING)

    /* ============ MCPP_O3 ================= */
    form_eils(msrr_o3_t, MCPP_O3, 1, BETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, NOTWORKING)

    /* ============ o3Rab ================= */
    form_eils(char, o3Rab, 10000000, NOTBETWEENKADR, NOTBEFOREKADR, NOTINTOKADR, WORKING)

    return ind;
}

fpm_exec_t fpm_O3;

/* Формирование cпецификации модулей ФПМ ПКООИ-О3 */
int32_t
formifpmO3(spec_fpm_t *ifpm)
{
    uint16_t            indfpm = -1, numfpm = 0, ipar;

   /*      ===================== ФПМ О3 */

    formfpmdefaultes(O3, 22, 3.5);

    /*  формирование номеров индексов по таблице ИЛС */
    /*  и признаков использования параметров (способа доступа) */

    formparfpm(O3, SD3, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(O3, bufMRZ, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O3, Bnak, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, Buf_napr, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O3, Buf_syst, READWRITE, NOTFROMSCR, UPDATE);

    formparfpm(O3, o3Nvi2, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, o3Nvi1, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, o3Nvi1g, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, o3NviJv, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, M32u, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, M33u, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, All_zna4_sob, READWRITE, FROMSCRATCH, NOTUPDATE);

	formparfpm(O3, o3Par_dost, READONLY, NOTFROMSCR, NOTUPDATE);

	formparfpm(O3, o3Par_op, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O3, o3Par_gospr_2_7, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O3, par_ob_IUN, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O3, Buf_nvidKTM32, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, Buf_nvidKTM33, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, BUF_OBZ_ONN, READONLY, NOTFROMSCR, NOTUPDATE);

    formparfpm(O3, MCPP_O3, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, buf_otobr3, READWRITE, FROMSCRATCH, NOTUPDATE);

    formparfpm(O3, o3Rab, READWRITE, FROMSCRATCH, NOTUPDATE);

    controlfpmkolpar;

    return indfpm;
}
#endif

/*  Печать структуры  Информационно-логической схемы */
int32_t
print_structILS(int8_t *path, int8_t *name, spec_iel_t*ils, uint16_t N_ILS)
{
#define   LINE73 "_________________________________________________________________________"
#define   LINE74 "|_______________|_________________|_______________|______________|_______|"

    uint16_t            i;
    uint32_t            sum = 0;
    FILE                *f;         /* указатель файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(strcat(nf, path), name), "_ils.txt");

    /*  открытие файла на запись */
    f = fopen(nf, "wb");
    if (f == NULL) {
        printf("Error: ФАЙЛ %s !!! НЕ открыт по записи\n", nf);
        return 1;
    }

    /*  файл открыт по записи */

    fprintf(f, "     Информационно-логическая схема, состав и атрибуты элементов\n");
    fprintf(f, "%s\n", LINE73);
    fprintf(f, "|    Каталог    | размер эл. байт | макс.число эл.|  all  байт   |  Nku  |\n");
    fprintf(f, "%s\n", LINE74);

    for (i = 0; i < N_ILS; i++) {
        if (ils[i].valueram_iel) {
            fprintf(f, "|  %11s  |    %9d    |   %9d   |   %9d  | %4d  |\n",
                ils[i].name_iel, ils[i].valueram_iel,
                ils[i].maxkolel, (ils[i].valueram_iel * ils[i].maxkolel),
                ils[i].numctrlpoint_iel);
            sum += ils[i].valueram_iel * ils[i].maxkolel;
        }
    }
    fprintf(f, "%s\n", LINE74);
    fprintf(f, "Суммарный объем (байт) %9d\n", (int)sum);

    /* закрытие файла */
    fclose(f);

    return 0;
}

/*  Печать структуры  ИФПМ */
int32_t
print_structIFPM(
    int8_t              *path,
    int8_t              *name,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    uint16_t            N_FPM)
{
#define   LINE63  "_______________________________________________________________"
#define   LINE64  "|______________|_______________|_______________|_______________|"
#define   LINE64L "|______________________________________________________________|"

    uint16_t            i , ii;
    FILE                *f;         /* указатель файла */
    int8_t              nf[240];
    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(strcat(nf, path), name), "_fpm.txt");

    /*  открытие файла на запись */
    f = fopen(nf, "wb");
    if (f == NULL) {
        return 1;
        printf("Error: ФАЙЛ %s !!! НЕ открыт по записи\n", nf);
    }

    /*  файл открыт по записи */
    fprintf(f, "     Линейка ФПМ и атрибуты их параметров (элементов ИЛС)\n");

    for (i = 0; i < N_FPM; i++) {
        fprintf(f, "%s\n", LINE63);
        fprintf(f, "|  имя ФПМ :  %10s  число параметров  %8d           |\n",
            ifpm[i].name_fpm, ifpm[i].numberofiel_fpm);
        fprintf(f, "| лимит времени(млс)  %4d   пропуск : %3s    повтор : %3s   |\n",
            ifpm[i].tlimit_fpm / 1000, (ifpm[i].prskip_fpm)? " да": "нет",
            (ifpm[i].prrepeate_fpm)? " да": "нет");

        fprintf(f, "%s\n", LINE64L);
        fprintf(f, "|    Каталог   | только чтение |  формирование |     запись    |\n");
        fprintf(f, "%s\n", LINE64);
        for (ii = 0;ii < ifpm[i].numberofiel_fpm;ii++) {
            fprintf(f, "|  %10s  |      %3s      |      %3s      |      %3s      |\n",
                ils[ifpm[i].setofiel_fpm[ ii]].name_iel,
                (ifpm[i].access2iel_fpm[ii].readonly_acc) ? " да" : "нет",
                (ifpm[i].access2iel_fpm[ii].fromscratch_acc) ? " да" : "нет",
                (ifpm[i].access2iel_fpm[ii].update_acc) ? " да" : "нет");
        }
        fprintf(f, "%s\n", LINE64);
    }

    /* закрытие файла */
    fclose(f);

    return 0;
}
