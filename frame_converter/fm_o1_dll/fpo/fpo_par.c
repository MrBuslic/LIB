/*
 * СПО-БО, Сегмент параметров функциональных ПРА
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"


#ifndef _PAR_KA_BD

par_po_t Par_po_spk_obj =
#if defined _BAO_PI2
#include "../fpo/par_po_spk_PI2.h"
#elif defined _BAO_KA1
#include "../fpo/par_po_spk_ka1.h"
#elif defined _BAO_KA2
#include "../fpo/par_po_spk_ka2.h"
#else
#include "../fpo/par_po_spk.h"
#endif
;
par_po_t Par_po_upk_obj =
#if defined _BAO_PI2
#include "../fpo/par_po_upk_PI2.h"
#elif defined _BAO_KA1
#include "../fpo/par_po_upk_ka1.h"
#elif defined _BAO_KA2
#include "../fpo/par_po_upk_ka2.h"
#else
#include "../fpo/par_po_upk.h"
#endif
;
par_po_t Par_po_fkp4_obj =
#if defined _BAO_PI2
#include "../fpo/par_po_fkp4_PI2.h"
#elif defined _BAO_KA1
#include "../fpo/par_po_fkp4_ka1.h"
#elif defined _BAO_KA2
#include "../fpo/par_po_fkp4_ka1.h"
#else
#include "../fpo/par_po_fkp4.h"
#endif
;
par_op_t Par_op_obj =
#include "../fpo/par_op.h"
;
par_to_t Par_to_spk_obj =
#include "../fpo/par_to_spk.h"
;
par_to_t Par_to_upk_obj =
#include "../fpo/par_to_upk.h"
;
par_to_t Par_to_fkp4_obj =
#include "../fpo/par_to_fkp4.h"
;
par_com_t Par_com_spk_obj ATTR_ALIGNED(8) =
#ifdef _BAO_PI2
#include "../fpo/par_com_spk_PI2.h"
#else
#include "../fpo/par_com_spk.h"
#endif
;
par_com_t Par_com_upk_obj ATTR_ALIGNED(8) =
#if defined _BAO_PI2
#include "../fpo/par_com_upk_PI2.h"
#else
#include "../fpo/par_com_upk.h"
#endif
;
par_com_t Par_com_fkp4_obj ATTR_ALIGNED(8) =
#ifdef _BAO_PI2
#include "../fpo/par_com_fkp4_PI2.h"
#else
#include "../fpo/par_com_fkp4.h"
#endif
;
par_ngc_t Par_ngc_obj =
#include "../fpo/par_ngc.h"
;
par_gospr_t Par_gospr_obj =
#include "../fpo/par_gospr.h"
;

#ifdef _PKOOI_O2
par_gospr_2_7_t Par_gospr_2_7_obj =
#include "../fpo/par_gospr_2_7.h"
;
par_op_XKO_26_t Par_op_XKO_26_obj =
#include "../pk_ooi/par_op_ONO.h"
;
#endif

#ifdef _PKOOI_O3
par_ob_IUN_t Par_ob_IUN_obj = 
#include "../pk_ooi/par_ob_IUN.h"
;
#endif


#ifndef _WITHOUT_PER
par_per_t Par_per_obj =
#include "../fpo/par_per.h"
;
#endif

par_dost_t Par_dost_obj =
#include "../fpo/par_dost.h"
;
par_sli_t Par_sli_obj =
#include "../fpo/par_sli.h"
;

#ifndef _WITHOUT_FK

par_fk_t Par_fk_spk_obj =
{	/* par_fkbao */
#include "../fpo/par1_fk.h"
#include "../fpo/par_fkbao.h"
};

par_fk_t Par_fk_upk_obj =
{	/* par_fkbao */
#include "../fpo/par1_fk_upk.h"
};

par_fk_t Par_fk_fkp4_obj =
{	/* par_fkbao */
#include "../fpo/par1_fk_fkp4.h"
};

#endif /* _WITHOUT_FK */

void
FPO_par_init(addrFPO_par_t *FPO_par)
{
	FPO_par->po_spk_obj = &Par_po_spk_obj;
	FPO_par->po_upk_obj = &Par_po_upk_obj;
	FPO_par->po_fkp4_obj = &Par_po_fkp4_obj;
	FPO_par->to_spk_obj = &Par_to_spk_obj;
	FPO_par->to_upk_obj = &Par_to_upk_obj;
	FPO_par->to_fkp4_obj = &Par_to_fkp4_obj;
	FPO_par->com_spk_obj = &Par_com_spk_obj;
	FPO_par->com_upk_obj = &Par_com_upk_obj;
	FPO_par->com_fkp4_obj = &Par_com_fkp4_obj;
	FPO_par->ngc_obj = &Par_ngc_obj;
	FPO_par->op_obj = &Par_op_obj;
	FPO_par->gospr_obj = &Par_gospr_obj;
#ifdef _PKOOI_O2
	FPO_par->op_XKO_26_obj = &Par_op_XKO_26_obj;
	FPO_par->gospr_2_7_obj = &Par_gospr_2_7_obj;
#endif
#ifdef _PKOOI_O3
	FPO_par->ob_IUN_obj = &Par_ob_IUN_obj;
#endif
#ifndef _WITHOUT_PER
	FPO_par->per_obj = &Par_per_obj;
#endif
	FPO_par->dost_obj = &Par_dost_obj;
	FPO_par->sli_obj = &Par_sli_obj;
#ifndef _WITHOUT_FK
	FPO_par->fk_spk_obj = &Par_fk_spk_obj;
	FPO_par->fk_upk_obj = &Par_fk_upk_obj;
	FPO_par->fk_fkp4_obj = &Par_fk_fkp4_obj;
#endif
}

#else

//*******************************************************************************************
void
From_FPO_to_addrFPO(FPO_par_t *FPO_par, addrFPO_par_t *addrFPO_par);

//*******************************************************************************************
void
FPO_par_init_BD(addrFPO_par_t *FPO_par)
{
	FPO_par->po_spk_obj = (par_po_t*)calloc(1,  sizeof(par_po_t));
	FPO_par->po_upk_obj = (par_po_t*)calloc(1,  sizeof(par_po_t));
	FPO_par->po_fkp4_obj = (par_po_t*)calloc(1,  sizeof(par_po_t));
	FPO_par->to_spk_obj = (par_to_t*)calloc(1,  sizeof(par_to_t));
	FPO_par->to_upk_obj = (par_to_t*)calloc(1,  sizeof(par_to_t));
	FPO_par->to_fkp4_obj = (par_to_t*)calloc(1,  sizeof(par_to_t));
	FPO_par->com_spk_obj = (par_com_t*)calloc(1,  sizeof(par_com_t));
	FPO_par->com_upk_obj = (par_com_t*)calloc(1,  sizeof(par_com_t));
	FPO_par->com_fkp4_obj = (par_com_t*)calloc(1,  sizeof(par_com_t));
	FPO_par->ngc_obj = (par_ngc_t*)calloc(1,  sizeof(par_ngc_t));
	FPO_par->op_obj = (par_op_t*)calloc(1,  sizeof(par_op_t));
	FPO_par->gospr_obj = (par_gospr_t*)calloc(1,  sizeof(par_gospr_t));
	FPO_par->jv_z_obj = (par_JV_z_t*)calloc(1,  sizeof(par_JV_z_t));
	FPO_par->target_spk_obj = (par_target_t*)calloc(1,  sizeof(par_target_t));
	FPO_par->target_upk_obj = (par_target_t*)calloc(1,  sizeof(par_target_t));

	FPO_par->par_op_XKO_26 = (par_op_XKO_26_t*)calloc(1,  sizeof(par_op_XKO_26_t));
	FPO_par->gospr_2_7_obj = (par_gospr_2_7_t*)calloc(1,  sizeof(par_gospr_2_7_t));
	FPO_par->ob_IUN_obj = (par_ob_IUN_t*)calloc(1,  sizeof(par_ob_IUN_t));
	FPO_par->per_obj = (par_per_t*)calloc(1,  sizeof(par_per_t));
	FPO_par->dost_obj = (par_dost_t*)calloc(1,  sizeof(par_dost_t));
	FPO_par->sli_obj = (par_sli_t*)calloc(1,  sizeof(par_sli_t));
	FPO_par->fk_spk_obj = (par_fk_t*)calloc(1,  sizeof(par_fk_t));
	FPO_par->fk_upk_obj = (par_fk_t*)calloc(1,  sizeof(par_fk_t));
	FPO_par->fk_fkp4_obj = (par_fk_t*)calloc(1,  sizeof(par_fk_t));
}

void
saveFPO_par_Nka(int Nka, addrFPO_par_t *addrFPO_par)
{
	char s[2];
	char name[256];
	FPO_par_t FPO_par;
	FILE *f;
	
	strcpy(name, "FPO_par_");
	
	itoa(Nka, s, 10);
	strcat(name, s);

	memset(&FPO_par, 0, sizeof(FPO_par_t));
	
	memcpy(&FPO_par.po_spk_obj, addrFPO_par->po_spk_obj, sizeof(par_po_t));
	memcpy(&FPO_par.po_upk_obj, addrFPO_par->po_upk_obj, sizeof(par_po_t));
	memcpy(&FPO_par.po_fkp4_obj, addrFPO_par->po_fkp4_obj, sizeof(par_po_t));
	memcpy(&FPO_par.to_spk_obj, addrFPO_par->to_spk_obj, sizeof(par_to_t));
	memcpy(&FPO_par.to_upk_obj, addrFPO_par->to_upk_obj, sizeof(par_to_t));
	memcpy(&FPO_par.to_fkp4_obj, addrFPO_par->to_fkp4_obj, sizeof(par_to_t));
	memcpy(&FPO_par.com_spk_obj, addrFPO_par->com_spk_obj, sizeof(par_com_t));
	memcpy(&FPO_par.com_upk_obj, addrFPO_par->com_upk_obj, sizeof(par_com_t));
	memcpy(&FPO_par.com_fkp4_obj, addrFPO_par->com_fkp4_obj, sizeof(par_com_t));
	memcpy(&FPO_par.target_spk_obj, addrFPO_par->target_spk_obj, sizeof(par_target_t));
	memcpy(&FPO_par.target_upk_obj, addrFPO_par->target_upk_obj, sizeof(par_target_t));
	memcpy(&FPO_par.ngc_obj, addrFPO_par->ngc_obj, sizeof(par_ngc_t));
	memcpy(&FPO_par.op_obj, addrFPO_par->op_obj, sizeof(par_op_t));
	memcpy(&FPO_par.gospr_obj, addrFPO_par->gospr_obj, sizeof(par_gospr_t));
	
	memcpy(&FPO_par.gospr_2_7_obj, addrFPO_par->gospr_2_7_obj, sizeof(par_gospr_2_7_t));
	memcpy(&FPO_par.par_op_XKO_26, addrFPO_par->par_op_XKO_26, sizeof(par_op_XKO_26_t));
	memcpy(&FPO_par.ob_IUN_obj, addrFPO_par->ob_IUN_obj, sizeof(par_ob_IUN_t));
	memcpy(&FPO_par.per_obj, addrFPO_par->per_obj, sizeof(par_per_t));
	memcpy(&FPO_par.jv_z_obj, addrFPO_par->jv_z_obj, sizeof(par_dost_t));
	memcpy(&FPO_par.dost_obj, addrFPO_par->dost_obj, sizeof(par_dost_t));
	memcpy(&FPO_par.sli_obj, addrFPO_par->sli_obj, sizeof(par_sli_t));
	memcpy(&FPO_par.fk_spk_obj, addrFPO_par->fk_spk_obj, sizeof(par_fk_t));
	memcpy(&FPO_par.fk_upk_obj, addrFPO_par->fk_upk_obj, sizeof(par_fk_t));
	memcpy(&FPO_par.fk_fkp4_obj, addrFPO_par->fk_fkp4_obj, sizeof(par_fk_t));

	f = fopen(name, "wb");
	if(f != NULL)
	{
		fwrite(&FPO_par, sizeof(FPO_par_t), 1, f);
		fclose(f);
	}

}

void
readFPO_par_Nka(int Nka, FPO_par_t *FPO_par)
{
	char s[2];
	char name[256];

	FILE *f;
	
	strcpy(name, "FPO_par_");
	
	itoa(Nka, s, 10);
	strcat(name, s);

	memset(FPO_par, 0, sizeof(FPO_par_t));
	
	if((f = fopen(name, "rb")) != NULL)
		fread(FPO_par, sizeof(FPO_par_t), 1, f);
	else 
		printf("FPO_par_%d isn't created", Nka, f);
	fclose(f);

	//From_FPO_to_addrFPO(&FPO_par, addrFPO_par);

}

void
From_FPO_to_addrFPO(FPO_par_t *FPO_par, addrFPO_par_t *addrFPO_par)
{
	memset(addrFPO_par, 0, sizeof(addrFPO_par_t));
	
	addrFPO_par->po_spk_obj = &FPO_par->po_spk_obj;
	addrFPO_par->po_upk_obj = &FPO_par->po_upk_obj;
	addrFPO_par->po_fkp4_obj = &FPO_par->po_fkp4_obj;
	addrFPO_par->to_spk_obj = &FPO_par->to_spk_obj;
	addrFPO_par->to_upk_obj = &FPO_par->to_upk_obj;
	addrFPO_par->to_fkp4_obj = &FPO_par->to_fkp4_obj;
	addrFPO_par->com_spk_obj = &FPO_par->com_spk_obj;
	addrFPO_par->com_upk_obj = &FPO_par->com_upk_obj;
	addrFPO_par->com_fkp4_obj = &FPO_par->com_fkp4_obj;
	addrFPO_par->target_spk_obj = &FPO_par->target_spk_obj;
	addrFPO_par->target_upk_obj = &FPO_par->target_upk_obj;
	addrFPO_par->ngc_obj = &FPO_par->ngc_obj;
	addrFPO_par->op_obj = &FPO_par->op_obj;
	addrFPO_par->gospr_obj = &FPO_par->gospr_obj;
	
	addrFPO_par->par_op_XKO_26 = &FPO_par->par_op_XKO_26;
	addrFPO_par->gospr_2_7_obj = &FPO_par->gospr_2_7_obj;
	addrFPO_par->ob_IUN_obj = &FPO_par->ob_IUN_obj;
	addrFPO_par->per_obj = &FPO_par->per_obj;
	addrFPO_par->jv_z_obj = &FPO_par->jv_z_obj;
	addrFPO_par->dost_obj = &FPO_par->dost_obj;
	addrFPO_par->sli_obj = &FPO_par->sli_obj;
	addrFPO_par->fk_spk_obj = &FPO_par->fk_spk_obj;
	addrFPO_par->fk_upk_obj = &FPO_par->fk_upk_obj;
	addrFPO_par->fk_fkp4_obj = &FPO_par->fk_fkp4_obj;
}


void 
Init_PAR_KA_BD_27(addrFPO_par_t *FPO_par, par_sli_t *Par_sli, par_com_t *Par_com_shpk, par_com_t *Par_com_upk,
    par_op_XKO_26_t *Par_op_XKO_26, par_gospr_2_7_t *PAR_gospr_2_7, par_comb_IN_t *Par_comb_IN, 
	par_gospr_t *PAR_gospr, par_target_t *Par_target_spk,
	par_dost_t *Par_dost, par_ngc_t *Par_ngc, par_op_t *Par_op)
{
	
	memcpy(Par_sli, FPO_par->sli_obj, sizeof (par_sli_t));
	memcpy(Par_com_shpk, FPO_par->com_spk_obj, sizeof (par_com_t));
	memcpy(Par_com_upk, FPO_par->com_upk_obj, sizeof (par_com_t));
	memcpy(Par_op_XKO_26, FPO_par->par_op_XKO_26, sizeof (par_op_XKO_26_t));
	memcpy(PAR_gospr_2_7, FPO_par->gospr_2_7_obj, sizeof (par_gospr_2_7_t));
	memcpy(Par_comb_IN, FPO_par->ob_IUN_obj, sizeof (par_comb_IN_t));
	memcpy(PAR_gospr, FPO_par->gospr_obj, sizeof (par_gospr_t));
	memcpy(Par_dost, FPO_par->dost_obj, sizeof (par_dost_t));
	memcpy(Par_ngc, FPO_par->ngc_obj, sizeof (par_ngc_t));
	memcpy(Par_op, FPO_par->op_obj, sizeof (par_op_t));
	memcpy(Par_target_spk, FPO_par->target_spk_obj, sizeof (par_target_t));
	
}

void 
Init_PAR_KA_BD_TO(addrFPO_par_t *FPO_par, 
	par_sli_t *Par_sli, par_com_t *Par_com_shpk, par_com_t *Par_com_upk, par_com_t *Par_com_fkp4,
    par_op_XKO_26_t *Par_op_XKO_26, par_gospr_2_7_t *PAR_gospr_2_7, 
	par_gospr_t *PAR_gospr, par_dost_t *Par_dost, par_ngc_t *Par_ngc, par_op_t *Par_op,
	par_target_t *Par_target, par_target_t *upkPar_target, par_po_t *Par_po, par_po_t *upkPar_po, 
	par_to_t *Par_to, par_to_t *upkPar_to, par_JV_z_t *Par_jv_z 
	,par_per_t *Par_per
    ,par_fk_t *Par_fk, par_fk_t *upkPar_fk
	)
{
	memcpy(Par_sli, FPO_par->sli_obj, sizeof (par_sli_t));
	memcpy(Par_com_shpk, FPO_par->com_spk_obj, sizeof (par_com_t));
	memcpy(Par_com_upk, FPO_par->com_upk_obj, sizeof (par_com_t));
	memcpy(Par_com_fkp4, FPO_par->com_fkp4_obj, sizeof (par_com_t));
	memcpy(Par_op_XKO_26, FPO_par->par_op_XKO_26, sizeof (par_op_XKO_26_t));
	memcpy(PAR_gospr_2_7, FPO_par->gospr_2_7_obj, sizeof (par_gospr_2_7_t));
	memcpy(PAR_gospr, FPO_par->gospr_obj, sizeof (par_gospr_t));
	memcpy(Par_dost, FPO_par->dost_obj, sizeof (par_dost_t));
	memcpy(Par_ngc, FPO_par->ngc_obj, sizeof (par_ngc_t));
	memcpy(Par_op, FPO_par->op_obj, sizeof (par_op_t));

	memcpy(Par_target, FPO_par->target_spk_obj, sizeof (par_target_t));
	memcpy(upkPar_target, FPO_par->target_upk_obj, sizeof (par_target_t));
	memcpy(Par_po, FPO_par->po_spk_obj, sizeof (par_po_t));
	memcpy(upkPar_po, FPO_par->po_upk_obj, sizeof (par_po_t));
	memcpy(Par_to, FPO_par->to_spk_obj, sizeof (par_to_t));
	memcpy(upkPar_to, FPO_par->to_upk_obj, sizeof (par_to_t));
	memcpy(Par_jv_z, FPO_par->jv_z_obj, sizeof (par_JV_z_t));

	memcpy(Par_per, FPO_par->per_obj, sizeof(par_per_t));
	memcpy(Par_fk, FPO_par->fk_spk_obj, sizeof(par_fk_t));
	memcpy(upkPar_fk, FPO_par->fk_upk_obj, sizeof(par_fk_t));
}

#endif
