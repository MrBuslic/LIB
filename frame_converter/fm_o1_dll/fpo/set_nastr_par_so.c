/*
 * СПО-БО, ПРА Корректировки настраиваемых параметров
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

/* Установка настраиваемых параметров первичной обработки */
void
Set_nastr_par_so(CBK_i10_t *cbk_i10,
    par_po_t *par_po_spk, par_po_t *par_po_upk, par_po_t *par_po_fkp4,
	par_com_t *par_com_spk, par_com_t *par_com_upk, par_com_t *par_com_fkp4)
{
    par_IN_t *par_IN = (par_IN_t *)cbk_i10->data;

	// Параметры par_po_spk
	par_po_spk->c1 = (double)par_IN->po_spk.c1;
	par_po_spk->h1 = (double)par_IN->po_spk.h1;
	par_po_spk->p1 = (double)par_IN->po_spk.p1;
	par_po_spk->C = (double)par_IN->po_spk.C;
	par_po_spk->Ns = (int)par_IN->po_spk.Ns;
	par_po_spk->hmax = (int)par_IN->po_spk.hmax;
#ifdef _RASTR
	par_po_spk->d_i = (int)par_IN->po_spk.d_i;
	par_po_spk->d_j = (int)par_IN->po_spk.d_j;
	par_po_spk->d_i1 = (int)par_IN->po_spk.d_i1;
	par_po_spk->d_j1 = (int)par_IN->po_spk.d_j1;
	par_po_spk->d_i2 = (int)par_IN->po_spk.d_i2;
	par_po_spk->d_j2 = (int)par_IN->po_spk.d_j2;
	par_po_spk->h_1 = (int)par_IN->po_spk.h_1;
	par_po_spk->h_2 = (int)par_IN->po_spk.h_2;
	par_po_spk->h_di = (double)par_IN->po_spk.h_di;
	par_po_spk->h_dj = (double)par_IN->po_spk.h_dj;
	par_po_spk->h_s = (int)par_IN->po_spk.h_s;
#endif
	par_com_spk->K2_pbl = (double)par_IN->po_spk.K2_pbl;
	par_com_spk->k_min = (int)par_IN->po_spk.k_min;
	par_po_spk->Npor1 = (int)par_IN->po_spk.Npor1;
	par_po_spk->Npor2 = (int)par_IN->po_spk.Npor2;
	par_po_spk->Npor3 = (int)par_IN->po_spk.Npor3;
	par_po_spk->Nbad_fr = par_IN->po_spk.Nbad_fr;
	memcpy(par_po_spk->Ndef_min, par_IN->po_spk.Ndef_min, 10 * sizeof (short));
	par_po_spk->kr1 = par_IN->po_spk.kr1;
	par_po_spk->kr2 = par_IN->po_spk.kr2;
	par_po_spk->krb = par_IN->po_spk.krb;
	par_po_spk->kR = par_IN->po_spk.kR;
	par_po_spk->kr = par_IN->po_spk.kr;
	par_po_spk->hr = par_IN->po_spk.hr;
	par_po_spk->P_d = par_IN->po_spk.P_d;
#ifdef _RASTR
	par_com_spk->iRastr = (int)par_IN->po_spk.iRastr;
	par_com_spk->a1s = par_IN->po_spk.a1s;
	par_com_spk->a2s = par_IN->po_spk.a2s;
	par_com_spk->a3s = par_IN->po_spk.a3s;
	par_com_spk->a4s = par_IN->po_spk.a4s;
	par_com_spk->a5s = par_IN->po_spk.a5s;
	par_com_spk->a6s = par_IN->po_spk.a6s;
	par_com_spk->a7s = par_IN->po_spk.a7s;
	par_com_spk->k1s = par_IN->po_spk.k1s;
	par_com_spk->k2s = par_IN->po_spk.k2s;
	par_com_spk->k3s = par_IN->po_spk.k3s;
	par_com_spk->k4s = par_IN->po_spk.k4s;
#endif

	//Параметры par_po_upk
	par_po_upk->c1 = (double)par_IN->po_upk.c1;
	par_po_upk->h1 = (double)par_IN->po_upk.h1;
	par_po_upk->p1 = (double)par_IN->po_upk.p1;
	par_po_upk->C = (double)par_IN->po_upk.C;
	par_po_upk->Ns = (int)par_IN->po_upk.Ns;
	par_po_upk->hmax = (int)par_IN->po_upk.hmax;
#ifdef _RASTR
	par_po_upk->d_i = (int)par_IN->po_upk.d_i;
	par_po_upk->d_j = (int)par_IN->po_upk.d_j;
	par_po_upk->d_i1 = (int)par_IN->po_upk.d_i1;
	par_po_upk->d_j1 = (int)par_IN->po_upk.d_j1;
	par_po_upk->d_i2 = (int)par_IN->po_upk.d_i2;
	par_po_upk->d_j2 = (int)par_IN->po_upk.d_j2;
	par_po_upk->h_1 = (int)par_IN->po_upk.h_1;
	par_po_upk->h_2 = (int)par_IN->po_upk.h_2;
	par_po_upk->h_di = (double)par_IN->po_upk.h_di;
	par_po_upk->h_dj = (double)par_IN->po_upk.h_dj;
	par_po_upk->h_s = (int)par_IN->po_upk.h_s;
#endif
	par_com_upk->K2_pbl = (double)par_IN->po_upk.K2_pbl;
	par_com_upk->k_min = (int)par_IN->po_upk.k_min;
	par_po_upk->Npor1 = (int)par_IN->po_upk.Npor1;
	par_po_upk->Npor2 = (int)par_IN->po_upk.Npor2;
	par_po_upk->Npor3 = (int)par_IN->po_upk.Npor3;
	par_po_upk->Nbad_fr = par_IN->po_upk.Nbad_fr;
	memcpy(par_po_upk->Ndef_min, par_IN->po_upk.Ndef_min, 10 * sizeof (short));
	par_po_upk->kr1 = par_IN->po_upk.kr1;
	par_po_upk->kr2 = par_IN->po_upk.kr2;
	par_po_upk->krb = par_IN->po_upk.krb;
	par_po_upk->kR = par_IN->po_upk.kR;
	par_po_upk->kr = par_IN->po_upk.kr;
	par_po_upk->hr = par_IN->po_upk.hr;
	par_po_upk->P_d = par_IN->po_upk.P_d;
#ifdef _RASTR
	par_com_upk->iRastr = (int)par_IN->po_upk.iRastr;
	par_com_upk->a1s = par_IN->po_upk.a1s;
	par_com_upk->a2s = par_IN->po_upk.a2s;
	par_com_upk->a3s = par_IN->po_upk.a3s;
	par_com_upk->a4s = par_IN->po_upk.a4s;
	par_com_upk->a5s = par_IN->po_upk.a5s;
	par_com_upk->a6s = par_IN->po_upk.a6s;
	par_com_upk->a7s = par_IN->po_upk.a7s;
	par_com_upk->k1s = par_IN->po_upk.k1s;
	par_com_upk->k2s = par_IN->po_upk.k2s;
	par_com_upk->k3s = par_IN->po_upk.k3s;
	par_com_upk->k4s = par_IN->po_upk.k4s;
#endif

	//Параметры par_po_fkp4
	par_po_fkp4->c1 = (double)par_IN->po_fkp4.c1;
	par_po_fkp4->h1 = (double)par_IN->po_fkp4.h1;
	par_po_fkp4->p1 = (double)par_IN->po_fkp4.p1;
	par_po_fkp4->C = (double)par_IN->po_fkp4.C;
	par_po_fkp4->Ns = (int)par_IN->po_fkp4.Ns;
	par_po_fkp4->hmax = (int)par_IN->po_fkp4.hmax;
#ifdef _RASTR
	par_po_fkp4->d_i = (int)par_IN->po_fkp4.d_i;
	par_po_fkp4->d_j = (int)par_IN->po_fkp4.d_j;
	par_po_fkp4->d_i1 = (int)par_IN->po_fkp4.d_i1;
	par_po_fkp4->d_j1 = (int)par_IN->po_fkp4.d_j1;
	par_po_fkp4->d_i2 = (int)par_IN->po_fkp4.d_i2;
	par_po_fkp4->d_j2 = (int)par_IN->po_fkp4.d_j2;
	par_po_fkp4->h_1 = (int)par_IN->po_fkp4.h_1;
	par_po_fkp4->h_2 = (int)par_IN->po_fkp4.h_2;
	par_po_fkp4->h_di = (double)par_IN->po_fkp4.h_di;
	par_po_fkp4->h_dj = (double)par_IN->po_fkp4.h_dj;
	par_po_fkp4->h_s = (int)par_IN->po_fkp4.h_s;
#endif
	par_com_fkp4->K2_pbl = (double)par_IN->po_fkp4.K2_pbl;
	par_com_fkp4->k_min = (int)par_IN->po_fkp4.k_min;
	par_po_fkp4->Npor1 = (int)par_IN->po_fkp4.Npor1;
	par_po_fkp4->Npor2 = (int)par_IN->po_fkp4.Npor2;
	par_po_fkp4->Npor3 = (int)par_IN->po_fkp4.Npor3;
	par_po_fkp4->Nbad_fr = par_IN->po_fkp4.Nbad_fr;
	memcpy(par_po_fkp4->Ndef_min, par_IN->po_fkp4.Ndef_min, 10 * sizeof (short));
	par_po_fkp4->kr1 = par_IN->po_fkp4.kr1;
	par_po_fkp4->kr2 = par_IN->po_fkp4.kr2;
	par_po_fkp4->krb = par_IN->po_fkp4.krb;
	par_po_fkp4->kR = par_IN->po_fkp4.kR;
	par_po_fkp4->kr = par_IN->po_fkp4.kr;
	par_po_fkp4->hr = par_IN->po_fkp4.hr;
	par_po_fkp4->P_d = par_IN->po_fkp4.P_d;
#ifdef _RASTR
	par_com_fkp4->iRastr = (int)par_IN->po_fkp4.iRastr;
	par_com_fkp4->a1s = par_IN->po_fkp4.a1s;
	par_com_fkp4->a2s = par_IN->po_fkp4.a2s;
	par_com_fkp4->a3s = par_IN->po_fkp4.a3s;
	par_com_fkp4->a4s = par_IN->po_fkp4.a4s;
	par_com_fkp4->a5s = par_IN->po_fkp4.a5s;
	par_com_fkp4->a6s = par_IN->po_fkp4.a6s;
	par_com_fkp4->a7s = par_IN->po_fkp4.a7s;
	par_com_fkp4->k1s = par_IN->po_fkp4.k1s;
	par_com_fkp4->k2s = par_IN->po_fkp4.k2s;
	par_com_fkp4->k3s = par_IN->po_fkp4.k3s;
	par_com_fkp4->k4s = par_IN->po_fkp4.k4s;
#endif

	//Параметры par_com
	par_com_spk->di = (double)par_IN->com_spk.di;
	par_com_spk->dj = (double)par_IN->com_spk.dj;
	par_com_spk->i0 = (double)par_IN->com_spk.i0;
	par_com_spk->j0 = (double)par_IN->com_spk.j0;
	par_com_spk->ux = (double)par_IN->com_spk.ux;
	par_com_spk->uy = (double)par_IN->com_spk.uy;
	par_com_spk->uz = (double)par_IN->com_spk.uz;
	par_com_spk->psiZ_max = (double)par_IN->com_spk.psiZ_max;
	par_com_spk->psiZ_min = (double)par_IN->com_spk.psiZ_min;
	par_com_spk->psiY_max = (double)par_IN->com_spk.psiY_max;
	par_com_spk->psiY_min = (double)par_IN->com_spk.psiY_min;

	par_com_upk->di = (double)par_IN->com_upk.di;
	par_com_upk->dj = (double)par_IN->com_upk.dj;
	par_com_upk->i0 = (double)par_IN->com_upk.i0;
	par_com_upk->j0 = (double)par_IN->com_upk.j0;
	par_com_upk->ux = (double)par_IN->com_upk.ux;
	par_com_upk->uy = (double)par_IN->com_upk.uy;
	par_com_upk->uz = (double)par_IN->com_upk.uz;
	par_com_upk->psiZ_max = (double)par_IN->com_upk.psiZ_max;
	par_com_upk->psiZ_min = (double)par_IN->com_upk.psiZ_min;
	par_com_upk->psiY_max = (double)par_IN->com_upk.psiY_max;
	par_com_upk->psiY_min = (double)par_IN->com_upk.psiY_min;

	//Параметры par_com_upk
	par_com_upk->etta0 = (double)par_IN->com_upk_koef.etta0;
	par_com_upk->etta1 = (double)par_IN->com_upk_koef.etta1;
	par_com_upk->etta2 = (double)par_IN->com_upk_koef.etta2;
	par_com_upk->etta3 = (double)par_IN->com_upk_koef.etta3;
	par_com_upk->etta4 = (double)par_IN->com_upk_koef.etta4;
	par_com_upk->etta5 = (double)par_IN->com_upk_koef.etta5;
	par_com_upk->etta6 = (double)par_IN->com_upk_koef.etta6;
	par_com_upk->etta7 = (double)par_IN->com_upk_koef.etta7;
}
