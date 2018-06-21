/*
 * СПО-БО, ПРА Корректировки настраиваемых параметров
 *
 */

#include <stdlib.h>

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#ifndef _MultiCore
unsigned
_crc32(
    unsigned crc,      /*исходное значение контрольной суммы*/
    const void *vbuf,  /*адрес массива*/
    unsigned size);      /*размер массива в байтах*/
#else
void crc32initDSP(void);
unsigned crcXORor32(
	unsigned flag32,// признак расчета по алгоритму CRC32
	unsigned crc, 	// исходное значение контрольной суммы
	void *ADDR_X, 	// адрес массива
	unsigned size);	// размер массива в байтах (кратно 4)
#endif

/* Установка настраиваемых параметров обработки */
void
Set_nastr_par(CBK_i10_t *cbk_i10,
	par_to_t *par_to_spk, par_to_t *par_to_upk, par_to_t *par_to_fkp4,
    par_ngc_t *par_ngc, par_sli_t *par_sli, par_JV_z_t *par_JV,
	par_gospr_t *par_gospr,
#ifndef _WITHOUT_FK
    par_fk_t *par_fk_spk, par_fk_t *par_fk_upk,
#endif
    par_op_t *par_op)
{
    par_IN_t *par_IN = (par_IN_t *)cbk_i10->data;
    int i;

	// Параметры par_to_spk
	par_to_spk->c11_min = (double)par_IN->to_spk.c11_min;
	par_to_spk->dstr[0].x = (int)par_IN->to_spk.dstr[0].x;
	par_to_spk->dstr[0].y = (int)par_IN->to_spk.dstr[0].y;
	par_to_spk->dstr[1].x = (int)par_IN->to_spk.dstr[1].x;
	par_to_spk->dstr[1].y = (int)par_IN->to_spk.dstr[1].y;
	par_to_spk->dstr[2].x = (int)par_IN->to_spk.dstr[2].x;
	par_to_spk->dstr[2].y = (int)par_IN->to_spk.dstr[2].y;
	par_to_spk->dstr_12[0].x = (int)par_IN->to_spk.dstr_12[0].x;
	par_to_spk->dstr_12[0].y = (int)par_IN->to_spk.dstr_12[0].y;
	par_to_spk->dstr_12[1].x = (int)par_IN->to_spk.dstr_12[1].x;
	par_to_spk->dstr_12[1].y = (int)par_IN->to_spk.dstr_12[1].y;
	par_to_spk->dstr_12[2].x = (int)par_IN->to_spk.dstr_12[2].x;
	par_to_spk->dstr_12[2].y = (int)par_IN->to_spk.dstr_12[2].y;
	par_to_spk->dstr_per[0].x = (int)par_IN->to_spk.dstr_per[0].x;
	par_to_spk->dstr_per[0].y = (int)par_IN->to_spk.dstr_per[0].y;
	par_to_spk->dstr_per[1].x = (int)par_IN->to_spk.dstr_per[1].x;
	par_to_spk->dstr_per[1].y = (int)par_IN->to_spk.dstr_per[1].y;
	par_to_spk->dstr_per[2].x = (int)par_IN->to_spk.dstr_per[2].x;
	par_to_spk->dstr_per[2].y = (int)par_IN->to_spk.dstr_per[2].y;
	par_to_spk->K_CELEPOD_1BU = (int)par_IN->to_spk.K_CELEPOD_1BU;
	par_to_spk->K_CELEPOD_1NBU = (int)par_IN->to_spk.K_CELEPOD_1NBU;
	par_to_spk->n2 = (double)par_IN->to_spk.n2;
	par_to_spk->n3 = (double)par_IN->to_spk.n3;
	par_to_spk->Ncan_min = (int)par_IN->to_spk.Ncan_min;
	par_to_spk->Nsb_pdr_max = (int)par_IN->to_spk.Nsb_pdr_max;
	par_to_spk->Nmin[0] = (int)par_IN->to_spk.Nmin[0];
	par_to_spk->Nmin[1] = (int)par_IN->to_spk.Nmin[1];
	par_to_spk->Nmin[2] = (int)par_IN->to_spk.Nmin[2];
	par_to_spk->Npr_max[0] = (int)par_IN->to_spk.Npr_max[0];
	par_to_spk->Npr_max[1] = (int)par_IN->to_spk.Npr_max[1];
	par_to_spk->Npr_max[2] = (int)par_IN->to_spk.Npr_max[2];
	par_to_spk->Nsb_max = (int)par_IN->to_spk.Nsb_max;
	par_to_spk->SigmX = (double)par_IN->to_spk.SigmX;
	par_to_spk->SigmY = (double)par_IN->to_spk.SigmY;
	par_to_spk->Tmax[0] = (double)par_IN->to_spk.Tmax[0];
	par_to_spk->Tmax[1] = (double)par_IN->to_spk.Tmax[1];
	par_to_spk->Tmax[2] = (double)par_IN->to_spk.Tmax[2];
	par_to_spk->Wprop[0] = par_IN->to_spk.Wprop[0];
	par_to_spk->Wprop[1] = par_IN->to_spk.Wprop[1];
	par_to_spk->Wprop[2] = par_IN->to_spk.Wprop[2];
	par_to_spk->Wsopr[0] = par_IN->to_spk.Wsopr[0];
	par_to_spk->Wsopr[1] = par_IN->to_spk.Wsopr[1];
	par_to_spk->Wsopr[2] = par_IN->to_spk.Wsopr[2];
	par_to_spk->Wzav[0] = par_IN->to_spk.Wzav[0];
	par_to_spk->Wzav[1] = par_IN->to_spk.Wzav[1];
	par_to_spk->Wzav[2] = par_IN->to_spk.Wzav[2];
	par_to_spk->z = (double)par_IN->to_spk.z;
	par_to_spk->za = (double)par_IN->to_spk.za;
	par_to_spk->c01_min = (double)par_IN->to_spk.c01_min;
	par_to_spk->Ntr_max = (int)par_IN->to_spk.Ntr_max;

	//Параметры par_to_upk
	par_to_upk->c11_min = (double)par_IN->to_upk.c11_min;
	par_to_upk->dstr[0].x = (int)par_IN->to_upk.dstr[0].x;
	par_to_upk->dstr[0].y = (int)par_IN->to_upk.dstr[0].y;
	par_to_upk->dstr[1].x = (int)par_IN->to_upk.dstr[1].x;
	par_to_upk->dstr[1].y = (int)par_IN->to_upk.dstr[1].y;
	par_to_upk->dstr[2].x = (int)par_IN->to_upk.dstr[2].x;
	par_to_upk->dstr[2].y = (int)par_IN->to_upk.dstr[2].y;
	par_to_upk->dstr_12[0].x = (int)par_IN->to_upk.dstr_12[0].x;
	par_to_upk->dstr_12[0].y = (int)par_IN->to_upk.dstr_12[0].y;
	par_to_upk->dstr_12[1].x = (int)par_IN->to_upk.dstr_12[1].x;
	par_to_upk->dstr_12[1].y = (int)par_IN->to_upk.dstr_12[1].y;
	par_to_upk->dstr_12[2].x = (int)par_IN->to_upk.dstr_12[2].x;
	par_to_upk->dstr_12[2].y = (int)par_IN->to_upk.dstr_12[2].y;
	par_to_upk->dstr_per[0].x = (int)par_IN->to_upk.dstr_per[0].x;
	par_to_upk->dstr_per[0].y = (int)par_IN->to_upk.dstr_per[0].y;
	par_to_upk->dstr_per[1].x = (int)par_IN->to_upk.dstr_per[1].x;
	par_to_upk->dstr_per[1].y = (int)par_IN->to_upk.dstr_per[1].y;
	par_to_upk->dstr_per[2].x = (int)par_IN->to_upk.dstr_per[2].x;
	par_to_upk->dstr_per[2].y = (int)par_IN->to_upk.dstr_per[2].y;
	par_to_upk->K_CELEPOD_1BU = (int)par_IN->to_upk.K_CELEPOD_1BU;
	par_to_upk->K_CELEPOD_1NBU = (int)par_IN->to_upk.K_CELEPOD_1NBU;
	par_to_upk->n2 = (double)par_IN->to_upk.n2;
	par_to_upk->n3 = (double)par_IN->to_upk.n3;
	par_to_upk->Ncan_min = (int)par_IN->to_upk.Ncan_min;
	par_to_upk->Nsb_pdr_max = (int)par_IN->to_upk.Nsb_pdr_max;
	par_to_upk->Nmin[0] = (int)par_IN->to_upk.Nmin[0];
	par_to_upk->Nmin[1] = (int)par_IN->to_upk.Nmin[1];
	par_to_upk->Nmin[2] = (int)par_IN->to_upk.Nmin[2];
	par_to_upk->Npr_max[0] = (int)par_IN->to_upk.Npr_max[0];
	par_to_upk->Npr_max[1] = (int)par_IN->to_upk.Npr_max[1];
	par_to_upk->Npr_max[2] = (int)par_IN->to_upk.Npr_max[2];
	par_to_upk->Nsb_max = (int)par_IN->to_upk.Nsb_max;
	par_to_upk->SigmX = (double)par_IN->to_upk.SigmX;
	par_to_upk->SigmY = (double)par_IN->to_upk.SigmY;
	par_to_upk->Tmax[0] = (double)par_IN->to_upk.Tmax[0];
	par_to_upk->Tmax[1] = (double)par_IN->to_upk.Tmax[1];
	par_to_upk->Tmax[2] = (double)par_IN->to_upk.Tmax[2];
	par_to_upk->Wprop[0] = par_IN->to_upk.Wprop[0];
	par_to_upk->Wprop[1] = par_IN->to_upk.Wprop[1];
	par_to_upk->Wprop[2] = par_IN->to_upk.Wprop[2];
	par_to_upk->Wsopr[0] = par_IN->to_upk.Wsopr[0];
	par_to_upk->Wsopr[1] = par_IN->to_upk.Wsopr[1];
	par_to_upk->Wsopr[2] = par_IN->to_upk.Wsopr[2];
	par_to_upk->Wzav[0] = par_IN->to_upk.Wzav[0];
	par_to_upk->Wzav[1] = par_IN->to_upk.Wzav[1];
	par_to_upk->Wzav[2] = par_IN->to_upk.Wzav[2];
	par_to_upk->z = (double)par_IN->to_upk.z;
	par_to_upk->za = (double)par_IN->to_upk.za;
	par_to_upk->c01_min = (double)par_IN->to_upk.c01_min;
	par_to_upk->Ntr_max = (int)par_IN->to_upk.Ntr_max;

	//Параметры par_to_fkp4
	par_to_fkp4->c11_min = (double)par_IN->to_fkp4.c11_min;
	par_to_fkp4->dstr[0].x = (int)par_IN->to_fkp4.dstr[0].x;
	par_to_fkp4->dstr[0].y = (int)par_IN->to_fkp4.dstr[0].y;
	par_to_fkp4->dstr[1].x = (int)par_IN->to_fkp4.dstr[1].x;
	par_to_fkp4->dstr[1].y = (int)par_IN->to_fkp4.dstr[1].y;
	par_to_fkp4->dstr[2].x = (int)par_IN->to_fkp4.dstr[2].x;
	par_to_fkp4->dstr[2].y = (int)par_IN->to_fkp4.dstr[2].y;
	par_to_fkp4->dstr_12[0].x = (int)par_IN->to_fkp4.dstr_12[0].x;
	par_to_fkp4->dstr_12[0].y = (int)par_IN->to_fkp4.dstr_12[0].y;
	par_to_fkp4->dstr_12[1].x = (int)par_IN->to_fkp4.dstr_12[1].x;
	par_to_fkp4->dstr_12[1].y = (int)par_IN->to_fkp4.dstr_12[1].y;
	par_to_fkp4->dstr_12[2].x = (int)par_IN->to_fkp4.dstr_12[2].x;
	par_to_fkp4->dstr_12[2].y = (int)par_IN->to_fkp4.dstr_12[2].y;
	par_to_fkp4->dstr_per[0].x = (int)par_IN->to_fkp4.dstr_per[0].x;
	par_to_fkp4->dstr_per[0].y = (int)par_IN->to_fkp4.dstr_per[0].y;
	par_to_fkp4->dstr_per[1].x = (int)par_IN->to_fkp4.dstr_per[1].x;
	par_to_fkp4->dstr_per[1].y = (int)par_IN->to_fkp4.dstr_per[1].y;
	par_to_fkp4->dstr_per[2].x = (int)par_IN->to_fkp4.dstr_per[2].x;
	par_to_fkp4->dstr_per[2].y = (int)par_IN->to_fkp4.dstr_per[2].y;
	par_to_fkp4->K_CELEPOD_1BU = (int)par_IN->to_fkp4.K_CELEPOD_1BU;
	par_to_fkp4->K_CELEPOD_1NBU= (int)par_IN->to_fkp4.K_CELEPOD_1NBU;
	par_to_fkp4->n2 = (double)par_IN->to_fkp4.n2;
	par_to_fkp4->n3 = (double)par_IN->to_fkp4.n3;
	par_to_fkp4->Ncan_min = (int)par_IN->to_fkp4.Ncan_min;
	par_to_fkp4->Nsb_pdr_max = (int)par_IN->to_fkp4.Nsb_pdr_max;
	par_to_fkp4->Nmin[0] = (int)par_IN->to_fkp4.Nmin[0];
	par_to_fkp4->Nmin[1] = (int)par_IN->to_fkp4.Nmin[1];
	par_to_fkp4->Nmin[2] = (int)par_IN->to_fkp4.Nmin[2];
	par_to_fkp4->Npr_max[0] = (int)par_IN->to_fkp4.Npr_max[0];
	par_to_fkp4->Npr_max[1] = (int)par_IN->to_fkp4.Npr_max[1];
	par_to_fkp4->Npr_max[2] = (int)par_IN->to_fkp4.Npr_max[2];
	par_to_fkp4->Nsb_max = (int)par_IN->to_fkp4.Nsb_max;
	par_to_fkp4->SigmX = (double)par_IN->to_fkp4.SigmX;
	par_to_fkp4->SigmY = (double)par_IN->to_fkp4.SigmY;
	par_to_fkp4->Tmax[0] = (double)par_IN->to_fkp4.Tmax[0];
	par_to_fkp4->Tmax[1] = (double)par_IN->to_fkp4.Tmax[1];
	par_to_fkp4->Tmax[2] = (double)par_IN->to_fkp4.Tmax[2];
	par_to_fkp4->Wprop[0] = par_IN->to_fkp4.Wprop[0];
	par_to_fkp4->Wprop[1] = par_IN->to_fkp4.Wprop[1];
	par_to_fkp4->Wprop[2] = par_IN->to_fkp4.Wprop[2];
	par_to_fkp4->Wsopr[0] = par_IN->to_fkp4.Wsopr[0];
	par_to_fkp4->Wsopr[1] = par_IN->to_fkp4.Wsopr[1];
	par_to_fkp4->Wsopr[2] = par_IN->to_fkp4.Wsopr[2];
	par_to_fkp4->Wzav[0] = par_IN->to_fkp4.Wzav[0];
	par_to_fkp4->Wzav[1] = par_IN->to_fkp4.Wzav[1];
	par_to_fkp4->Wzav[2] = par_IN->to_fkp4.Wzav[2];
	par_to_fkp4->z = (double)par_IN->to_fkp4.z;
	par_to_fkp4->za = (double)par_IN->to_fkp4.za;
	par_to_fkp4->c01_min = (double)par_IN->to_fkp4.c01_min;
	par_to_fkp4->Ntr_max = (int)par_IN->to_fkp4.Ntr_max;

	//Параметры par_op
	par_op->SRVRPOLK[0] = (int)par_IN->SRVRPOLK[0];
	par_op->SRVRPOLK[1] = (int)par_IN->SRVRPOLK[1];
	par_op->SRVRPOLK[2] = (int)par_IN->SRVRPOLK[2];
	par_op->SRVRPOLK[3] = (int)par_IN->SRVRPOLK[3];

	//Параметры par_ngc
	par_ngc->delta[0] = (double)par_IN->ngc.delta[0];
	par_ngc->delta[1] = (double)par_IN->ngc.delta[1];
	par_ngc->delta[2] = (double)par_IN->ngc.delta[2];
	par_ngc->delta[3] = (double)par_IN->ngc.delta[3];
	par_ngc->Gamma[0] = (double)par_IN->ngc.Gamma[0];
	par_ngc->Gamma[1] = (double)par_IN->ngc.Gamma[1];
	par_ngc->it1_H_z2 = (double)par_IN->ngc.it1_H_z2;
	par_ngc->it1_h_z2 = (double)par_IN->ngc.it1_h_z2;
	par_ngc->it1_z1_h = (double)par_IN->ngc.it1_z1_h;
	par_ngc->it2_z2 = (double)par_IN->ngc.it2_z2;
	par_ngc->it3_z2 = (double)par_IN->ngc.it3_z2;
	par_ngc->P0 = (int)par_IN->ngc.P0;
	par_ngc->P0_blag_t = (int)par_IN->ngc.P0_blag_t;
	par_ngc->P0_blag_kadr = (int)par_IN->ngc.P0_blag_kadr;

	//Параметры SLI
	par_sli->C1 = (double)par_IN->par_sli.C1;
	par_sli->C2 = (double)par_IN->par_sli.C2;
	par_sli->C3 = (double)par_IN->par_sli.C3;
	par_sli->C4 = (double)par_IN->par_sli.C4;
	par_sli->C5 = (double)par_IN->par_sli.C5;

	//Параметры JV
	par_JV->h = par_IN->par_JV.h;
	par_JV->lbd = par_IN->par_JV.lbd;
	par_JV->dalfa = par_IN->par_JV.dalfa;
	par_JV->dbeta = par_IN->par_JV.dbeta;

	//Параметры gospr
	par_gospr->pk = (double)par_IN->par_gospr.pk;
    for (i = 0; i < z_max - p_max; i++)
        par_gospr->R[i] = (double)par_IN->par_gospr.R[i];

#ifndef _WITHOUT_FK
	//Параметры fk ШПК
	par_fk_spk->Par0.NS = (int)par_IN->par_fk_spk.NS;
	par_fk_spk->Par0.H1n1 = (double)par_IN->par_fk_spk.H1n1;
	par_fk_spk->Par0.H1v1 = (double)par_IN->par_fk_spk.H1v1;
	par_fk_spk->Par0.H2n1 = (double)par_IN->par_fk_spk.H2n1;
	par_fk_spk->Par0.H2v1 = (double)par_IN->par_fk_spk.H2v1;
	par_fk_spk->Par0.H3n1 = (double)par_IN->par_fk_spk.H3n1;
	par_fk_spk->Par0.H3v1 = (double)par_IN->par_fk_spk.H3v1;
	par_fk_spk->Par0.H4n1 = (double)par_IN->par_fk_spk.H4n1;
	par_fk_spk->Par0.H4v1 = (double)par_IN->par_fk_spk.H4v1;

	//Параметры fk УПК
	par_fk_upk->Par0.NS = (int)par_IN->par_fk_upk.NS;
	par_fk_upk->Par0.H1n1 = (double)par_IN->par_fk_upk.H1n1;
	par_fk_upk->Par0.H1v1 = (double)par_IN->par_fk_upk.H1v1;
	par_fk_upk->Par0.H2n1 = (double)par_IN->par_fk_upk.H2n1;
	par_fk_upk->Par0.H2v1 = (double)par_IN->par_fk_upk.H2v1;
	par_fk_upk->Par0.H3n1 = (double)par_IN->par_fk_upk.H3n1;
	par_fk_upk->Par0.H3v1 = (double)par_IN->par_fk_upk.H3v1;
	par_fk_upk->Par0.H4n1 = (double)par_IN->par_fk_upk.H4n1;
	par_fk_upk->Par0.H4v1 = (double)par_IN->par_fk_upk.H4v1;
#endif
}
