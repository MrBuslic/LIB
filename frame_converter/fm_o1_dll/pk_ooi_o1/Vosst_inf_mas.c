/*
 * ПКООИ-О1, модуль ПРА конвертации данных кадров ИК-15
 * к формату, потребляемому функциональными модулями
 *
 * $Revision: 1.0 $
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#ifdef _PKOOI_O1

void TransMatr(float *M, float *MT);
void UmnMatr(float *M, float *MT, float *ME);
int	ProvOrtMatr(float *M);

void TsevToUTC(unsigned short *UTC_3h, int p_sokr, int p_nach,
               int *Nsl, T_sev_t T_sev);

void SKD2000(int Nsut, double tsut, T_sev_t *D);
double norm(double *c);

//*************************************************************************************************

void UTCToTsev(unsigned short *UTC_3h, int p_sokr, int p_nach, T_sev_t *T_sev)
{
    unsigned short g_nach[2] = {2000, 1990}, Mp, h_st, h_ml;


    T_sev->Y = (UTC_3h[0] >> 10) + g_nach[p_nach];
    Mp = UTC_3h[0] >> 6;
    T_sev->M = Mp & 0x000F;
    Mp = UTC_3h[0] >> 1;
    T_sev->D = Mp & 0x001F;
    h_st = UTC_3h[0] << 4;
    h_ml = UTC_3h[1] >> 12;
    T_sev->h = (h_st & 0x001F) + h_ml;
    Mp = UTC_3h[1] >> 6;
    T_sev->m = Mp & 0x003F;
    T_sev->s = 1.0 * (UTC_3h[1] & 0x003F);
    if (p_sokr == 0)
        T_sev->s += UTC_3h[2] * 1e-03;
}

#ifndef _UP2DATE_IK15
void Zp_Time(K_m1_t *K_m1, T_t *T)
{
    int i, p_sokr, p_nach;
    unsigned short UTC_3h[3];
    double ts;
    T_sev_t T_sev;

    for (i = 0; i < K_m1->n; i++) {

        memcpy(UTC_3h, K_m1->M1[i] + 2, sizeof(short)* 2);
        p_sokr = 1;
        p_nach = 0;
        UTCToTsev(UTC_3h, p_sokr, p_nach, &T_sev);
        ts = kds2000(&T_sev);
        T->T_sev = T_sev;
        T->tpr = ts;
    }
}

void Form_buf_upr_UPK(double Tk, K_m3_t *K_m3, K_m22_t *K_m22, buf_upr_UPK_t *Buf_upr_UPK)
{
	int k;
	Buf_upr_UPK->t_pr = Tk;

	k = 0;
    memcpy(&k, K_m3->M3[K_m3->n - 1] + 2 * 64 + 12*2, sizeof(short));
	Buf_upr_UPK->sostSZK = (k >> 14) & 0x1;


    memcpy(&Buf_upr_UPK->psiY, K_m3->M3[K_m3->n - 1] + 2 * 64 + 16*2, sizeof(short));
	memcpy(&Buf_upr_UPK->psiZ, K_m3->M3[K_m3->n - 1] + 2 * 64 + 17*2, sizeof(short));

	k = 0;
	memcpy(&k, K_m3->M3[K_m3->n - 1] + 2 * 64 + 13*2, sizeof(short));
	Buf_upr_UPK->SPN_UPK = (k >> 11);

	k = 0;
	memcpy(&k, K_m3->M3[K_m3->n - 1] + 2 * 64 + 4*2, sizeof(short));
	Buf_upr_UPK->rastrUPK = (k >> 13) & 0x01;

	Buf_upr_UPK->psi_Y = Psi2Rad(Buf_upr_UPK->psiY);
	Buf_upr_UPK->psi_Z = Psi2Rad(Buf_upr_UPK->psiZ);

	k = 0;
   // memcpy(&k, K_m22->M22[K_m22->n - 1] + 4 * 64 + 3*2, sizeof(int));
	//Buf_upr_UPK->y_ug_f = (short)k;
	 memcpy(&Buf_upr_UPK->y_ug_f, K_m22->M22[K_m22->n - 1] + 4 * 64 + 3*2, sizeof(short));

	k = 0;
    memcpy(&k, K_m22->M22[K_m22->n - 1] + 4 * 64 + 5*2, sizeof(int));
	Buf_upr_UPK->x_ug_f = (short)k;
}
#endif

void Form_Pasp_kKBO(pasport_k_t *Pasp_kBO_s, pasport_k_t *Pasp_kBO_u,
                    pasport_k_t *Pasp_kBO_f, M_VIX_t *M_VIX)
{
    int Nsut, tsut;
    int p_s, p_u, p_f;
    short Psi_y, Psi_z, Nstr_VL_fr, Ncol_VL_fr;
    double tk_sut;
    T_sev_t T_sev;

    Nsut = M_VIX->Nsut;
    tsut = M_VIX->Tsut_mls;
    tk_sut = tsut * 1e-03;
    SKD2000(Nsut, tk_sut, &T_sev);
    memcpy(&p_s, &M_VIX->ZagR1s, sizeof(int));
    p_s = p_s >> 16;
    if (p_s == 1) {
        Pasp_kBO_s->P_SZK = 1;
        memset(&Pasp_kBO_s->Coor_frag, 0, sizeof (Pasp_kBO_s->Coor_frag));
        Pasp_kBO_s->Coor_frag.N = 4608;
        Pasp_kBO_s->Coor_frag.M = 2038;
        Pasp_kBO_s->T_sev = T_sev;
    }
    memcpy(&p_u, M_VIX->R1_2, sizeof(int));
    p_f = p_u & 0x00FF0000;
    p_u = p_u >> 8;
    if (p_u != 0 || p_f != 0) {
        memcpy(&Psi_y, M_VIX->R1_2 + 2, sizeof(short));
        memcpy(&Psi_z, M_VIX->R1_2 + 4, sizeof(short));
        memcpy(&Nstr_VL_fr, M_VIX->R1_2 + 6, sizeof(short));
        memcpy(&Ncol_VL_fr, M_VIX->R1_2 + 8, sizeof(short));
        if (p_u != 0) {
            Pasp_kBO_u->P_SZK = 1;
#ifndef _BAO_PI2
            Pasp_kBO_u->P_PSI = 1;
#endif
            Pasp_kBO_u->Coor_frag.N = 4608;
            Pasp_kBO_u->Coor_frag.M = 1528;
            Pasp_kBO_u->Coor_frag.Nstr_VL_fr = Nstr_VL_fr;
            Pasp_kBO_u->Coor_frag.Ncol_VL_fr = Ncol_VL_fr;
            Pasp_kBO_u->Coor_frag.Nstr_c = Psi_y;
            Pasp_kBO_u->Coor_frag.Ncol_c = Psi_z;

            Pasp_kBO_u->Coor_frag.flag_u = 0;
            Pasp_kBO_u->Coor_frag.Ug_pov = 0;

            Pasp_kBO_u->T_sev = T_sev;
        } else {
            Pasp_kBO_f->P_SZK = 1;
#ifndef _BAO_PI2
            Pasp_kBO_f->P_PSI = 1;
#endif
            Pasp_kBO_f->Coor_frag.N = 1328;
            Pasp_kBO_f->Coor_frag.M = 489;
            Pasp_kBO_f->Coor_frag.Nstr_VL_fr = Nstr_VL_fr;
            Pasp_kBO_f->Coor_frag.Ncol_VL_fr = Ncol_VL_fr;
            Pasp_kBO_f->Coor_frag.Nstr_c = Psi_y;
            Pasp_kBO_f->Coor_frag.Ncol_c = Psi_z;

            Pasp_kBO_f->Coor_frag.flag_u = 0;
            Pasp_kBO_f->Coor_frag.Ug_pov = 0;

            Pasp_kBO_f->T_sev = T_sev;
        }
    }
}

#ifndef _UP2DATE_IK15
void Form_Pasp_kZBK(K_m3_t *K_m3, pasport_k_t *Pasp_kZBK_s,   
    pasport_k_t *Pasp_kZBK_u, pasport_k_t *Pasp_kZBK_f, double tk, buf_upr_UPK_t *Buf_upr_UPK)
{
    int k, pr_rej[3], Nsut;
    double tsut;
    T_sev_t T_sev;
#ifndef _BAO_PI2
#define _2OLD_PSI(Psi) ((Psi < 0x8000)? Psi: 0x18000 - Psi)
#endif

    memcpy(&pr_rej[0], K_m3->M3[K_m3->n - 1] + 1 * 64 + 28*2, sizeof(short));
    pr_rej[0] = pr_rej[0] & 0x8000;
    pr_rej[0] = pr_rej[0] >> 15;
    memcpy(&pr_rej[1], K_m3->M3[K_m3->n - 1] + 2 * 64 + 4*2, sizeof(short));
    pr_rej[1] = pr_rej[1] & 0x8000;
    pr_rej[1] = pr_rej[1] >> 15;
    memcpy(&pr_rej[2], K_m3->M3[K_m3->n - 1] + 2 * 64 + 4*2, sizeof(short));
    pr_rej[2] = pr_rej[2] & 0x2000;
    pr_rej[2] = pr_rej[2] >> 13;

    Nsut = DBL2INT(tk / 86400);
    tsut = tk - Nsut * 86400;
    SKD2000(Nsut, tsut, &T_sev);

    if (pr_rej[0] != 0) {
        k = 0;
        memcpy(&k, K_m3->M3[K_m3->n - 1] + 2 * 64 + 12*2, sizeof(short));
        Pasp_kZBK_s->P_SZK = (k >> 14) & 0x1;
        Pasp_kZBK_s->P_TST = (k >> 12) & 0x1;
        memset(&Pasp_kZBK_s->Coor_frag, 0, sizeof (Pasp_kZBK_s->Coor_frag));
        Pasp_kZBK_s->Coor_frag.N = 4608;
        Pasp_kZBK_s->Coor_frag.M = 2038;
        Pasp_kZBK_s->T_sev = T_sev;
    }
    if (pr_rej[1] != 0 || pr_rej[2] != 0) {
        if (pr_rej[1] != 0) {
            k = 0;
            memcpy(&k, K_m3->M3[K_m3->n - 1] + 2 * 64 + 12*2, sizeof(short));
            Pasp_kZBK_u->P_SZK = (k >> 14) & 0x1;
            Pasp_kZBK_u->P_TST = (k >> 12) & 0x1;
#ifndef _BAO_PI2
            Pasp_kZBK_u->P_PSI = 1;
            Pasp_kZBK_u->Coor_frag.Nstr_c = _2OLD_PSI(Buf_upr_UPK->psiY);
            Pasp_kZBK_u->Coor_frag.Ncol_c = _2OLD_PSI(Buf_upr_UPK->psiZ);
#else
            Pasp_kZBK_u->Coor_frag.Nstr_c = Buf_upr_UPK->psiY;
            Pasp_kZBK_u->Coor_frag.Ncol_c = Buf_upr_UPK->psiZ;
#endif
            Pasp_kZBK_u->Coor_frag.M = 1528;
            Pasp_kZBK_u->Coor_frag.N = 4608;
            Pasp_kZBK_u->Coor_frag.flag_u = 0;
            Pasp_kZBK_u->Coor_frag.Ug_pov = 0;
            Pasp_kZBK_u->T_sev = T_sev;
            
            Pasp_kZBK_u->Coor_frag.Nstr_VL_fr = Buf_upr_UPK->y_ug_f;
            Pasp_kZBK_u->Coor_frag.Ncol_VL_fr = Buf_upr_UPK->x_ug_f;
        } else {
            k = 0;
            memcpy(&k, K_m3->M3[K_m3->n - 1] + 2 * 64 + 12*2, sizeof(short));
            Pasp_kZBK_f->P_SZK = (k >> 14) & 0x1;
            Pasp_kZBK_f->P_TST = (k >> 12) & 0x1;
#ifndef _BAO_PI2
            Pasp_kZBK_f->P_PSI = 1;
            Pasp_kZBK_f->Coor_frag.Nstr_c = _2OLD_PSI(Buf_upr_UPK->psiY);
            Pasp_kZBK_f->Coor_frag.Ncol_c = _2OLD_PSI(Buf_upr_UPK->psiZ);
#else
            Pasp_kZBK_f->Coor_frag.Nstr_c = Buf_upr_UPK->psiY;
            Pasp_kZBK_f->Coor_frag.Ncol_c = Buf_upr_UPK->psiZ;
#endif
            Pasp_kZBK_f->Coor_frag.M = 489;
            Pasp_kZBK_f->Coor_frag.N = 1328;
            Pasp_kZBK_f->Coor_frag.flag_u = 0;
            Pasp_kZBK_f->Coor_frag.Ug_pov = 0;
            Pasp_kZBK_f->T_sev = T_sev;

            Pasp_kZBK_f->Coor_frag.Nstr_VL_fr = Buf_upr_UPK->y_ug_f;
            Pasp_kZBK_f->Coor_frag.Ncol_VL_fr = Buf_upr_UPK->x_ug_f;
        }

    }
}

void Vosst_SIS_BAO_V(K_m13_t *K_m13, sis_bao_v_t *SIS_BAO_V, par_IK15_t *Par_IK15)
{
    int i, j, k, Nstr;
    T_sev_t T_sev;
    int p_sokr, p_nach;
    unsigned short UTC_3h[3] = {0, 0, 0};
    unsigned short Ns, Nom_s, b;
    int c;

    //memset(&SIS_BAO_V, 0, sizeof(sis_bao_v_t));
    j = 0;
    for (i = 0; i < max(K_m13->n, 5); i++) {
        for (Nstr = 0; Nstr < Par_IK15->N[12]; Nstr++) {
            Ns = 0;
            memcpy(&Ns, K_m13->M13[i] + Nstr * 64 + 1*2, sizeof(short));
            Ns = Ns >> 8;
            if (Ns == 0)
                continue;

            SIS_BAO_V->par_sis_v[j].Ns = Ns;
            memcpy(&Nom_s, K_m13->M13[i] + Nstr * 64 + 1*2, sizeof(short));
            Nom_s = Nom_s & 0x00FF;
            SIS_BAO_V->par_sis_v[j].Nom_s = Nom_s;

            memcpy(UTC_3h, K_m13->M13[i] + Nstr * 64 + 2*2, sizeof(short)* 2);
            p_sokr = 1;
            p_nach = 0;
            UTCToTsev(UTC_3h, p_sokr, p_nach, &T_sev);
            SIS_BAO_V->par_sis_v[j].T_sev = T_sev;

            for (k = 0; k < Ns; k++) {
                memcpy(&b, K_m13->M13[i] + Nstr * 64 + (4 + 4*k)*2, sizeof(short));
                c = b & 0xFF00;
                c = c >> 8;
                SIS_BAO_V->par_sis_v[j].par_s[k].cl = c;
                c = b & 0x00FF;
                SIS_BAO_V->par_sis_v[j].par_s[k].t = c;
                memcpy(&b, K_m13->M13[i] + Nstr * 64 + (5 + 4*k)*2, sizeof(short));
                SIS_BAO_V->par_sis_v[j].par_s[k].dt = b;

                memcpy(&b, K_m13->M13[i] + Nstr * 64 + (6 + 4*k)*2, sizeof(short));
                c = b & 0xFF00;
                c = c >> 8;
                SIS_BAO_V->par_sis_v[j].par_s[k].XX = c;
                c = b & 0x00FF;
                SIS_BAO_V->par_sis_v[j].par_s[k].YY = c;
            }
            j++;
        }
    }
    SIS_BAO_V->Nsis += j;
}

void Zp_M_SLI_p_sm(K_m22_t *K_m22, K_m8_t *K_m8, b2sli_t *b2sli)
{
    m_sli_p_t *M_SLI_p = b2sli->M_SLI_p;
    m_sli_sm_t *M_SLI_sm = b2sli->M_SLI_sm;
    int i, n, Nstr, p;
    double S0, R[3], V[3], Rka, Vka;
    unsigned short UTC_3h[3] = {0, 0, 0};

    n = K_m22->n;
    if (n > Nb2p_max) {
        printf("Check in Zp_M_SLI_p_sm(): (%d) K_m22->n > Nb2p_sm_max (%d)\n",
            n, Nb2p_max);
        n = Nb2p_max;
    }

    b2sli->nz_p = n;
    b2sli->nz_sm = n;

    for (i = 0; i < n; i++) {
        Nstr = 0;
        memcpy(UTC_3h, K_m22->M22[i] + Nstr * 64 + 1*2, sizeof(short)* 2);
        UTCToTsev(UTC_3h, 1, 0, &M_SLI_p[i].T_sev);

        memcpy(&M_SLI_p[i].Coor_KA.X, K_m22->M22[i] + Nstr * 64 + 3*2, sizeof(float));
        memcpy(&M_SLI_p[i].Coor_KA.Y, K_m22->M22[i] + Nstr * 64 + 7*2, sizeof(float));
        memcpy(&M_SLI_p[i].Coor_KA.Z, K_m22->M22[i] + Nstr * 64 + 11*2, sizeof(float));
        memcpy(&M_SLI_p[i].V_KA.X, K_m22->M22[i] + Nstr * 64 + 15*2, sizeof(float));
        memcpy(&M_SLI_p[i].V_KA.Y, K_m22->M22[i] + Nstr * 64 + 19*2, sizeof(float));
        memcpy(&M_SLI_p[i].V_KA.Z, K_m22->M22[i] + Nstr * 64 + 23*2, sizeof(float));

		R[0] = M_SLI_p[i].Coor_KA.X;
		R[1] = M_SLI_p[i].Coor_KA.Y;
		R[2] = M_SLI_p[i].Coor_KA.Z;
		Rka = norm(R);

		if(Rka >= R_min && Rka <= R_max)
			b2sli->DopSli_p[i][0] = 0;
		else
			b2sli->DopSli_p[i][0] = 1;

		V[0] = M_SLI_p[i].V_KA.X;
		V[1] = M_SLI_p[i].V_KA.Y;
		V[2] = M_SLI_p[i].V_KA.Z;
		Vka = norm(V);

		if(Vka >= V_min && Vka <= V_max)
			b2sli->DopSli_p[i][1] = 0;
		else
			b2sli->DopSli_p[i][1] = 1;

        Nstr ++;

        memcpy(&S0, K_m22->M22[i] + Nstr * 64 + 1*2, sizeof(double));
        M_SLI_p[i].S0 = (float)S0;
        Nstr ++;

        memcpy(&M_SLI_p[i].M[0], K_m22->M22[i] + Nstr * 64 + 1*2, sizeof(float));
        memcpy(&M_SLI_p[i].M[1], K_m22->M22[i] + Nstr * 64 + 5*2, sizeof(float));
        memcpy(&M_SLI_p[i].M[2], K_m22->M22[i] + Nstr * 64 + 9*2, sizeof(float));
        memcpy(&M_SLI_p[i].M[3], K_m22->M22[i] + Nstr * 64 + 13*2, sizeof(float));
        memcpy(&M_SLI_p[i].M[4], K_m22->M22[i] + Nstr * 64 + 17*2, sizeof(float));
        memcpy(&M_SLI_p[i].M[5], K_m22->M22[i] + Nstr * 64 + 21*2, sizeof(float));
        memcpy(&M_SLI_p[i].M[6], K_m22->M22[i] + Nstr * 64 + 25*2, sizeof(float));
        Nstr ++;

        memcpy(&M_SLI_p[i].M[7], K_m22->M22[i] + Nstr * 64 + 1*2, sizeof(float));
        memcpy(&M_SLI_p[i].M[8], K_m22->M22[i] + Nstr * 64 + 5*2, sizeof(float));
        memcpy(&M_SLI_p[i].Omega_KA.X, K_m22->M22[i] + Nstr * 64 + 9*2, sizeof(float));
        memcpy(&M_SLI_p[i].Omega_KA.Y, K_m22->M22[i] + Nstr * 64 + 13*2, sizeof(float));
        memcpy(&M_SLI_p[i].Omega_KA.Z, K_m22->M22[i] + Nstr * 64 + 17*2, sizeof(float));
        Nstr ++;
        memcpy(&M_SLI_p[i].sko_KA.X, K_m22->M22[i] + Nstr * 64 + 9*2, sizeof(float));
        memcpy(&M_SLI_p[i].sko_KA.Y, K_m22->M22[i] + Nstr * 64 + 11*2, sizeof(float));
        memcpy(&M_SLI_p[i].sko_KA.Z, K_m22->M22[i] + Nstr * 64 + 13*2, sizeof(float));

        memcpy(&p, K_m22->M22[i] + Nstr * 64 + 15*2, sizeof(int));
        M_SLI_p[i].P_ASN = (char)p;

        memcpy(&M_SLI_p[i].K[0], K_m8->M8[i] + 2 * 64 + 1*2, sizeof(float));
        memcpy(&M_SLI_p[i].K[1], K_m8->M8[i] + 2 * 64 + 3*2, sizeof(float));
        memcpy(&M_SLI_p[i].K[2], K_m8->M8[i] + 2 * 64 + 5*2, sizeof(float));
		M_SLI_p[i].K[3] = M_SLI_p[i].K[1];
        memcpy(&M_SLI_p[i].K[4], K_m8->M8[i] + 2 * 64 + 13*2, sizeof(float));
        memcpy(&M_SLI_p[i].K[5], K_m8->M8[i] + 2 * 64 + 15*2, sizeof(float));
        M_SLI_p[i].K[6] = M_SLI_p[i].K[2];
        M_SLI_p[i].K[7] = M_SLI_p[i].K[5];
        memcpy(&M_SLI_p[i].K[8], K_m8->M8[i] + 2 * 64 + 23*2, sizeof(float));

        //1_4
        memcpy(&M_SLI_sm[i].Coor_S.X, K_m22->M22[i] + 1 * 64 + 5*2, sizeof(float));
        memcpy(&M_SLI_sm[i].Coor_S.Y, K_m22->M22[i] + 1 * 64 + 9*2, sizeof(float));
        memcpy(&M_SLI_sm[i].Coor_S.Z, K_m22->M22[i] + 1 * 64 + 13*2, sizeof(float));
        memcpy(&M_SLI_sm[i].Coor_M.X, K_m22->M22[i] + 1 * 64 + 17*2, sizeof(float));
        memcpy(&M_SLI_sm[i].Coor_M.Y, K_m22->M22[i] + 1 * 64 + 21*2, sizeof(float));
        memcpy(&M_SLI_sm[i].Coor_M.Z, K_m22->M22[i] + 1 * 64 + 25*2, sizeof(float));
        M_SLI_sm[i].T_sev = M_SLI_p[i].T_sev;
    }
}

void Zp_M_SLI_or(K_m7_t *K_m7, b2sli_t *b2sli)
{
    m_sli_or_t *M_SLI_or = b2sli->M_SLI_or;
    int i, n, Nstr, k;
    int ind_or;
	unsigned int p_ort;
    unsigned short UTC_3h[3] = {0, 0, 0}, p_ori;
    unsigned char iK[4];

    n = K_m7->n;
    if (n > Nb2or_max) {
        printf("Check in Zp_M_SLI_or(): (%d) K_m7->n > Nb2or_max (%d)\n",
            n, Nb2or_max);
        n = Nb2or_max;
    }

    b2sli->nz_or = n;

    for (i = 0; i < n; i++) {
        Nstr = 0;
        k = 0;
        ind_or = 0;
        memcpy(UTC_3h, K_m7->M7[i] + Nstr * 64 + 2*2, sizeof(short)* 3);
        UTCToTsev(UTC_3h, 0, 0, &M_SLI_or[i].T_sev);

        //2_3
        memcpy(&M_SLI_or[i].par_or[ind_or].M, K_m7->M7[i] + Nstr * 64 + 5*2, sizeof(float)* 9);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 23*2, sizeof(float)* 3);
        Nstr++;
        memcpy(&p_ori, K_m7->M7[i] + Nstr * 64 + 15*2, sizeof(short));
		p_ori = p_ori & 0x8000;
		p_ori = p_ori >> 15;
//		M_SLI_or[i].par_or[ind_or].p_ori = (char)p_ori;
//		M_SLI_or[i].par_or[ind_or].p_ori = 1;
		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;
        ind_or++;
        k++;

        //2_4
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], K_m7->M7[i] + Nstr * 64 + 16*2, sizeof(float)* 8);
        Nstr++;
        memcpy(&M_SLI_or[i].par_or[ind_or].M[8], K_m7->M7[i] + Nstr * 64 + 1*2, sizeof(float));
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 3*2, sizeof(float)* 3);
        memcpy(&p_ori, K_m7->M7[i] + Nstr * 64 + 26*2, sizeof(short));
		 p_ori = p_ori & 0x8000;
		p_ori = p_ori >> 15;
//		M_SLI_or[i].par_or[ind_or].p_ori = (char)p_ori;
//		M_SLI_or[i].par_or[ind_or].p_ori = 1;
		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        ind_or++;
        k++;

        //2_5
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], K_m7->M7[i] + Nstr * 64 + 27*2, sizeof(float)* 2);

        memcpy(&iK, K_m7->M7[i] + Nstr * 64 + 31*2, 2);
        Nstr++;
        memcpy(&iK[2], K_m7->M7[i] + Nstr * 64 + 1*2, 2);
        memcpy(&M_SLI_or[i].par_or[ind_or].M[2], &iK, sizeof(float));
        memcpy(&M_SLI_or[i].par_or[ind_or].M[3], K_m7->M7[i] + Nstr * 64 + 2*2, sizeof(float) *6);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 14*2, sizeof(float)* 3);
        memcpy(&p_ori, K_m7->M7[i] + Nstr * 64 + 6*2, sizeof(short));
        Nstr++;
		 p_ori = p_ori & 0x8000;
		p_ori = p_ori >> 15;
//		M_SLI_or[i].par_or[ind_or].p_ori = (char)p_ori;
//		M_SLI_or[i].par_or[ind_or].p_ori = 1;
		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        ind_or++;
        k++;

        //2_6
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], K_m7->M7[i] + Nstr * 64 + 7*2, sizeof(float)* 9);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 25*2, sizeof(float)* 3);
        Nstr++;
        memcpy(&p_ori, K_m7->M7[i] + Nstr * 64 + 17*2, sizeof(short));
		 p_ori = p_ori & 0x8000;
		p_ori = p_ori >> 15;
//		M_SLI_or[i].par_or[ind_or].p_ori = (char)p_ori;
//		M_SLI_or[i].par_or[ind_or].p_ori = 1;
		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        k++;
        ind_or++;

        //2_7
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], K_m7->M7[i] + Nstr * 64 + 18*2, sizeof(float)* 7);
        Nstr ++;
        memcpy(&M_SLI_or[i].par_or[ind_or].M[7], K_m7->M7[i] + Nstr * 64 + 1*2, sizeof(float) * 2);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 5*2, sizeof(float)* 3);
        memcpy(&p_ori, K_m7->M7[i] + Nstr * 64 + 28*2, sizeof(short));
		 p_ori = p_ori & 0x8000;
		p_ori = p_ori >> 15;
//		M_SLI_or[i].par_or[ind_or].p_ori = (char)p_ori;
//		M_SLI_or[i].par_or[ind_or].p_ori = 1;
		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        ind_or++;
        k++;

#ifdef _SLI_OR_1x9
       //2_8
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], K_m7->M7[i] + Nstr * 64 + 29*2,
               sizeof(float));
        memcpy(&iK, K_m7->M7[i] + Nstr * 64 + 31*2, 2);
        Nstr++;
        memcpy(&iK[2], K_m7->M7[i] + Nstr * 64 + 1*2, 2);

        memcpy(&M_SLI_or[i].par_or[ind_or].M[1], &iK, sizeof(float));
        memcpy(&M_SLI_or[i].par_or[ind_or].M[2], K_m7->M7[i] + Nstr * 64 + 2*2,
               sizeof(float) * 7);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 16*2, sizeof(float)* 3);
        Nstr++;

        p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        ind_or++;
        k++;

        //2_9
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], K_m7->M7[i] + Nstr * 64 + 9*2,
               sizeof(float)* 9);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 27*2,
               sizeof(float)* 2);
        memcpy(&iK, K_m7->M7[i] + Nstr * 64 + 31*2, 2);
        Nstr++;
        memcpy(&iK[2], K_m7->M7[i] + Nstr * 64 + 1*2, 2);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA.Z, &iK, sizeof(float));

		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        ind_or++;
        k++;

        //2_10
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], K_m7->M7[i] + Nstr * 64 + 20*2, sizeof(float)* 6);
        Nstr++;
        memcpy(&M_SLI_or[i].par_or[ind_or].M[6], K_m7->M7[i] + Nstr * 64 + 1*2, sizeof(float) * 3);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 7*2, sizeof(float)* 3);

		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        ind_or++;
        k++;

        //2_11
        memcpy(&iK, K_m7->M7[i] + Nstr * 64 + 31*2, 2);
        Nstr ++;
        memcpy(&iK[2], K_m7->M7[i] + Nstr * 64 + 1*2, 2);
        memcpy(&M_SLI_or[i].par_or[ind_or].M[0], &iK, sizeof(float));
        memcpy(&M_SLI_or[i].par_or[ind_or].M[1], K_m7->M7[i] + Nstr * 64 + 2*2, sizeof(float) * 8);
        memcpy(&M_SLI_or[i].par_or[ind_or].Omega_KA, K_m7->M7[i] + Nstr * 64 + 18*2, sizeof(float)* 3);

		p_ort = ProvOrtMatr(M_SLI_or[i].par_or[ind_or].M);
		b2sli->OrtSli_or[i][k] = p_ort;

        ind_or++;
        k++;
#endif
		M_SLI_or[i].n_m = k;
    }
}
//******************************************************************************************************
void
Zp_CBK_i18(K_m21_t *K_m21, bvix_2_t *Bvix_2)
{
//	memcpy(&Bvix_2->cbk_i18, K_m21->M21 + (K_m21->n - 1) * 10 * 64 + sizeof(short), sizeof(CBK_i18_t));
	memcpy(&Bvix_2->cbk_i18, K_m21->M21[K_m21->n - 1] + sizeof(short), sizeof(CBK_i18_t));

}


//******************************************************************************************************

void Vosst_inf_mas0(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3,
                    M_VIX_t *M_VIX, sd_o1_t *SD1, par_IK15_t *Par_IK15)
{
    b2sli_t *b2sli = &Bvix_2->b2sli;
    //sis_bao_v_t *SIS_BAO_V = &Bvix_2->SIS_BAO_V;

	//memset(SIS_BAO_V,0,sizeof(sis_bao_v_t));

    if (Bvix_1->Kpr_t[21].pr_n != 0)
        Zp_M_SLI_p_sm(&Bvix_1->K_m22,&Bvix_1->K_m8, b2sli);

    if (Bvix_1->Kpr_t[6].pr_n != 0)
        Zp_M_SLI_or(&Bvix_1->K_m7, b2sli);

    if (Bvix_1->Kpr_t[12].pr_n != 0)
        Vosst_SIS_BAO_V(&Bvix_1->K_m13, &Bvix_2->SIS_BAO_V, Par_IK15);

	Form_buf_upr_UPK(Bvix_3->Tk, &Bvix_1->K_m3, &Bvix_1->K_m22, &SD1->buf_upr_UPK);
	Print_upr_UPK(SD1->Nk, &SD1->buf_upr_UPK, 0);

    if (Bvix_1->Kpr_t[20].pr_n != 0)
	    Zp_CBK_i18(&Bvix_1->K_m21, Bvix_2);

    if (Bvix_1->Kpr_t[21].pr_n != 0 && Bvix_1->Kpr_t[2].pr_n != 0)
        Form_Pasp_kZBK(&Bvix_1->K_m3, &SD1->Pasp_k_spk, &SD1->Pasp_k_upk,
            &SD1->Pasp_k_upk, SD1->Tk, &SD1->buf_upr_UPK);

/*
    Form_Pasp_kKBO(&SD1->Pasp_k_spk, &SD1->Pasp_k_upk, &SD1->Pasp_k_upk, M_VIX);
*/
}
#endif

#endif
