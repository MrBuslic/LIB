/*
 * ПКООИ-О1, модуль ПРА распаковки кадров ИК-15
 *
 * $Revision: 1.0 $
 *
 */

// #define FPO_OUT_TSTAMP

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#ifdef _PKOOI_O1

int Bit_to_Str(int size, unsigned char *StrBit, unsigned char *Str);

void EF_007(int p_kadr, T_int_t *Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
    Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, Mp3_t *Mp3,
    R1_t *R1s, R1_t *R1u, M_VIX_t *M_VIX, pr_sboi_to_t *Psb_s, pr_sboi_to_t *Psb_u,
	unsigned char *Pzn_sob, int *FK_BAO, Buf_zna4_sob_t *Buf_zna4_sob, CBK_i18_t *cbk_i18
#ifdef _RASTR
	,koef_reg_t bij_s[3], koef_reg_t bij_u[3]
	,Dx_t *D3_s, Dx_t *D3_u
#endif
);

void print_fvi(int Nk,T_int_t *Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
               Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, Mp3_t *Mp3,
               R1_t *R1, R1_t *R1_2, pr_sboi_to_t *Psb_s, pr_sboi_to_t *Psb_u,
               char *out_dir);

void Opr_par_szh(int L_buf[5][5][2], sizeB_t *sizeB,
                 par_kadr_t *par_kadr, par_kadr_t *par_kadr1, int p_fr,
                 int p_szhat, int p_szhat1, int Rezh, Xkadr_t *Xkadr);

void UPR_vosst(int Nk, double Tk, int X0, int X0_1, par_kadr_t *par_kadr, par_kadr_t *par_kadr1, par_IK15_t *Par_IK15,
               short *X, short *X1,
               out_vosst_k_t *out_vosst_k, unsigned char *kadr_IK15, char *Rab);

#ifndef _UP2DATE_IK15
void Vosst_inf_mas(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3,
                   M_VIX_t *M_VIX, sd_o1_t *SD1, buf_sli_t *BUF_SLI, par_IK15_t *Par_IK15,
                   sis_bao_v_t *SIS_BAO_V);
#endif
void Vosst_inf_mas0(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3,
                    M_VIX_t *M_VIX, sd_o1_t *SD1, par_IK15_t *Par_IK15);

void Print_szhat_kadr(int Nk, short *X, int Nx, int Ny, int p, int *Mksa);

void Oc_kach_kadra(int Nbx, sd_o1_t *SD1, par_IK15_t *Par_IK15, M_VIX_t *M_VIX,
              unsigned char *kadr_IK15, bvix_1_t *Bvix_1, bvix_3_t *Bvix_3, char *Rab);

void Control_mrz(out_vosst_k_t *out_vosst_k, bufMRZ_t *bufMRZ, sd_o1_t *SD1, char *Rab);
void Comp_p_fr(unsigned int p_fr_tek, unsigned int p_fr_mrz, sd_o1_t *SD1);

void PRINT_KDR_DLIST(pr_sboi_to_t *Psb, int num_fr, stat_fr_t *stat_fr);

#ifdef _IMIT_SBOI
void UPR_imit_sb(int Nk , int Tip_inf, pr_sboi_t *P_sboi, short *X,  b2sli_t *b2sli, int p_sli);
#endif

unsigned _crc32(
    unsigned crc,      /*исходное значение контрольной суммы*/
    const void *vbuf,  /*адрес массива*/
    unsigned size);    /*размер массива в байтах*/

#ifndef _UP2DATE_IK15
void Vib_soob_Mzbk(int i, unsigned char *Mzbk, sd_o1_t *SD1,
                   unsigned char *Msoob, int di, int Nm_sp,
                   xsb_zbk_t *Xsb_zbk, par_IK15_t *Par_IK15, T_s_t *T_s)
{
    int jc, p_pr;
    int id_tek, d_id;

    p_pr = 0;

    if (Nm_sp == 8 || Nm_sp == 9 || Nm_sp == 22 || Nm_sp == 23 || Nm_sp == 24)
        d_id = 4;
    else
        d_id = 2;

    for (jc = 0; jc < di; jc++) {

        if (i + jc >= Par_IK15->Szbk) {
            SD1->P2k = 1;
            SD1->Dsoob = di - jc;
            SD1->Nm_sp = Nm_sp;
            break;
        } else {
            id_tek = 0;
            memcpy(&id_tek, Mzbk + (i + jc) * Par_IK15->Bzbk, d_id);
            if (id_tek == T_s->ID[Nm_sp][SD1->Nsoob]) {
                memcpy(Msoob + SD1->Nsoob * 64, Mzbk + (i + jc) * Par_IK15->Bzbk , Par_IK15->Bzbk);
                SD1->Nsoob++;
            } else {
                p_pr = 1;
                di = 0;
                Xsb_zbk->Mid[Xsb_zbk->nsb] = SD1->IDsoob;
                Xsb_zbk->nsb++;
                break;
            }
        }
    } //for jc

}

void Zap_soob(int Nm_sp, int di, unsigned char *Msoob, double Tk,
              K_m1_t *K_m1, bvix_1_t *Bvix_1)
{

    switch (Nm_sp + 1) {
    case 1:
        memcpy(&K_m1->M1[K_m1->n], Msoob , di * 64);
        K_m1->n += 1;
        Bvix_1->Kpr_t[Nm_sp].t = Tk;
        Bvix_1->Kpr_t[Nm_sp].pr_n = 1;
        break;
    case 3:
        memcpy(Bvix_1->K_m3.M3[Bvix_1->K_m3.n] , Msoob , di * 64);
        Bvix_1->K_m3.n += 1;
        Bvix_1->Kpr_t[Nm_sp].t = Tk;
        Bvix_1->Kpr_t[Nm_sp].pr_n = 1;
        break;
    case 7:
        memcpy(&Bvix_1->K_m7.M7[Bvix_1->K_m7.n], Msoob , di * 64);
        Bvix_1->K_m7.n += 1;
        Bvix_1->Kpr_t[Nm_sp].t = Tk;
        Bvix_1->Kpr_t[Nm_sp].pr_n = 1;
        break;
    case 8:
        memcpy(&Bvix_1->K_m8.M8[Bvix_1->K_m8.n], Msoob , di * 64);
        Bvix_1->K_m8.n += 1;
        Bvix_1->Kpr_t[Nm_sp].t = Tk;
        Bvix_1->Kpr_t[Nm_sp].pr_n = 1;
        break;
    case 13:
        memcpy(&Bvix_1->K_m13.M13[Bvix_1->K_m13.n], Msoob , di * 64);
        Bvix_1->K_m13.n += 1;
        Bvix_1->Kpr_t[Nm_sp].t = Tk;
        Bvix_1->Kpr_t[Nm_sp].pr_n = 1;
        break;
    case 21:
        memcpy(&Bvix_1->K_m21.M21[Bvix_1->K_m21.n], Msoob , di * 64);
        Bvix_1->K_m21.n += 1;
        Bvix_1->Kpr_t[Nm_sp].t = Tk;
        Bvix_1->Kpr_t[Nm_sp].pr_n = 1;
        break;
    case 22:
        memcpy(&Bvix_1->K_m22.M22[Bvix_1->K_m22.n], Msoob , di * 64);
        Bvix_1->K_m22.n += 1;
        Bvix_1->Kpr_t[Nm_sp].t = Tk;
        Bvix_1->Kpr_t[Nm_sp].pr_n = 1;
        break;

        //        default :  break;
    }

}

void Form_Tsoob(par_IK15_t *Par_IK15, T_s_t *T_s)
{
    int i;

    for (i = 0; i < 25; i++)
        T_s->N[i] = Par_IK15->N[i];

    for (i = 0; i < T_s->N[0]; i++)
        T_s->ID[0][i] = Par_IK15->ID1[i];

    T_s->ID[1][0] = Par_IK15->ID2;

    for (i = 0; i < T_s->N[2]; i++)
        T_s->ID[2][i] = Par_IK15->ID3[i];

    T_s->ID[3][0] = Par_IK15->ID4;

    for (i = 0; i < T_s->N[4]; i++)
        T_s->ID[4][i] = Par_IK15->ID5[i];

    T_s->ID[5][0] = Par_IK15->ID6;

    for (i = 0; i < T_s->N[6]; i++)
        T_s->ID[6][i] = Par_IK15->ID7[i];
    for (i = 0; i < T_s->N[7]; i++)
        T_s->ID[7][i] = Par_IK15->ID8[i];
    for (i = 0; i < T_s->N[8]; i++)
        T_s->ID[8][i] = Par_IK15->ID9[i];
    for (i = 0; i < T_s->N[9]; i++)
        T_s->ID[9][i] = Par_IK15->ID10[i];
    for (i = 0; i < T_s->N[10]; i++)
        T_s->ID[10][i] = Par_IK15->ID11[i];
    for (i = 0; i < T_s->N[11]; i++)
        T_s->ID[11][i] = Par_IK15->ID12[i];
    for (i = 0; i < T_s->N[12]; i++)
        T_s->ID[12][i] = Par_IK15->ID13[i];
    for (i = 0; i < T_s->N[13]; i++)
        T_s->ID[13][i] = Par_IK15->ID14[i];
    for (i = 0; i < T_s->N[14]; i++)
        T_s->ID[14][i] = Par_IK15->ID15[i];

    T_s->ID[15][0] = Par_IK15->ID16;
    T_s->ID[16][0] = Par_IK15->ID17;
    T_s->ID[17][0] = Par_IK15->ID18;
    T_s->ID[18][0] = Par_IK15->ID19;

    for (i = 0; i < T_s->N[19]; i++)
        T_s->ID[19][i] = Par_IK15->ID20[i];
    for (i = 0; i < T_s->N[20]; i++)
        T_s->ID[20][i] = Par_IK15->ID21[i];
    for (i = 0; i < T_s->N[21]; i++)
        T_s->ID[21][i] = Par_IK15->ID22[i];
    for (i = 0; i < T_s->N[22]; i++)
        T_s->ID[22][i] = Par_IK15->ID23[i];
    for (i = 0; i < T_s->N[23]; i++)
        T_s->ID[23][i] = Par_IK15->ID24[i];
    for (i = 0; i < T_s->N[24]; i++)
        T_s->ID[24][i] = Par_IK15->ID25[i];
}

void EV_004(K_m1_t *K_m1)
{

    K_m1->n = 3;
}

void EV_003(unsigned char *Mzbk, unsigned char *Msoob, sd_o1_t *SD1, double Tk,
            xsb_zbk_t *Xsb_zbk, par_IK15_t *Par_IK15,
            K_m1_t *K_m1, bvix_1_t *Bvix_1)
{
    int i = 0, j, in, di = 0, Nm_sp = 0, i_soob;

    if (SD1->p_bx == 0) {
        SD1->Tk_p = Tk;
        SD1->p_bx = 1;
        SD1->Dsoob = 0;
        SD1->Nsoob = 0;
        SD1->P2k = 0;
        memset(Msoob, 0, 73*2*64);
        Form_Tsoob(Par_IK15, &SD1->T_s);

        memset(&Bvix_1->K_m3, 0, sizeof(K_m3_t));
        memset(&Bvix_1->K_m7, 0, sizeof(K_m7_t));
        memset(&Bvix_1->K_m8, 0, sizeof(K_m8_t));
        memset(&Bvix_1->K_m13, 0, sizeof(K_m13_t));
        memset(&Bvix_1->K_m21, 0, sizeof(K_m21_t));
        memset(&Bvix_1->K_m22, 0, sizeof(K_m22_t));

		Print_upr_UPK(SD1->Nk, &SD1->buf_upr_UPK, 1);
    }

    if (Bvix_1->K_m22.n > Nb2p_max) {
        Bvix_1->K_m22.n -= Nb2p_max;
        memcpy(Bvix_1->K_m22.M22[0], Bvix_1->K_m22.M22[Nb2p_max], Bvix_1->K_m22.n * sizeof (Bvix_1->K_m22.M22[0]));
    } else {
        Bvix_1->K_m22.n = 0;
        Bvix_1->Kpr_t[21].pr_n = 0;
    }

    if (Bvix_1->K_m7.n > Nb2or_max) {
        Bvix_1->K_m7.n -= Nb2or_max;
        memcpy(Bvix_1->K_m7.M7[0], Bvix_1->K_m7.M7[Nb2or_max], Bvix_1->K_m7.n * sizeof (Bvix_1->K_m7.M7[0]));
    } else {
        Bvix_1->K_m7.n = 0;
        Bvix_1->Kpr_t[6].pr_n = 0;
    }

    if (Bvix_1->K_m13.n > 5) {
        Bvix_1->K_m13.n -= 5;
        memcpy(Bvix_1->K_m13.M13[0], Bvix_1->K_m13.M13[2], Bvix_1->K_m13.n * sizeof (Bvix_1->K_m13.M13[0]));
    } else {
        Bvix_1->K_m13.n = 0;
        Bvix_1->Kpr_t[12].pr_n = 0;
    }
    Bvix_1->K_m3.n = 0;
    Bvix_1->Kpr_t[3].pr_n = 0;
    Bvix_1->K_m8.n = 0;
    Bvix_1->Kpr_t[7].pr_n = 0;
    Bvix_1->K_m21.n = 0;
    Bvix_1->Kpr_t[20].pr_n = 0;

    Xsb_zbk->nsb = 0;
    //3
    if ((Tk - SD1->Tk_p) >= 4.5) {
        SD1->Dsoob = 0;
        SD1->Nsoob = 0;
        SD1->IDsoob = 0;
        SD1->P2k = 0;
        memset(Msoob, 0, 73*2*64);
    }
    //6
    SD1->Tk_p = Tk;
    memset(K_m1, 0, sizeof(K_m1_t));

    //7
    if ((short)SD1->P2k == 0) {
        in = 0;
S10:
        i = in;
        i_soob = 0;
        di = 0;

        for (i = in; i < Par_IK15->Szbk; i += di) {
            //11
            SD1->IDsoob = 0;
            memcpy(&SD1->IDsoob, Mzbk + i * Par_IK15->Bzbk, 4);

            if ( (SD1->IDsoob & 0xFFFF) == 0) {
                di = 1;
                continue;
            }

            if ((SD1->IDsoob & 0xF800) != 0) {
                SD1->IDsoob = 0;
                memcpy(&SD1->IDsoob, Mzbk + i * Par_IK15->Bzbk, 2);
            }

            di = 0;
            Nm_sp = 0;
            for (j = 0; j < 25; j++)
                if (SD1->IDsoob == SD1->T_s.ID[j][0]) {
                    di = SD1->T_s.N[j];
                    Nm_sp = j;
                    break;
                }
            if (di == 0) {
                di = 1;
                continue;
            }

            //16
            SD1->Nsoob = 0;
            Vib_soob_Mzbk(i, Mzbk, SD1, Msoob, di, Nm_sp, Xsb_zbk, Par_IK15, &SD1->T_s);
            if (SD1->P2k == 1)
                break;

            Zap_soob(Nm_sp, di, Msoob, Tk, K_m1, Bvix_1);
        } //for i
    } else { // *P2k == 1;
        //20
        Vib_soob_Mzbk(i, Mzbk, SD1, Msoob, SD1->Dsoob, SD1->Nm_sp, Xsb_zbk, Par_IK15, &SD1->T_s);

        if (Xsb_zbk->nsb == 0)
            Zap_soob(SD1->Nm_sp, SD1->T_s.N[SD1->Nm_sp], Msoob, Tk, K_m1, Bvix_1);

        memset(Msoob, 0, 73*2*64);
        SD1->P2k = 0;
        SD1->Dsoob = 0;
        SD1->Nsoob = 0;
        in = 0;
        goto S10;
    }
}
#else
void
Proc_perest_byte(int n1, int n2, unsigned char *kadr_IK15);
void UTCToTsev(unsigned short *UTC_3h, int p_sokr, int p_nach, T_sev_t *T_sev);
void
Vosst_ZBK(unsigned char *Mzbk, sd_o1_t *SD1, double Tk, par_IK15_t *Par_IK15,
          bvix_1_t *Bvix_1);
void Vosst_inf_mas_ZBK(bvix_1_t *Bvix_1, bvix_3_t *Bvix_3, sd_o1_t *SD1, par_IK15_t *Par_IK15);
void
Control_ZBK(bvix_1_t *Bvix_1, K_m_prom_t *K_m_prom);
#endif


void Vosst_par_C2(Mp2_4_t *Mpi_3, m33_t *par_33)
{
    memset(par_33, 0, sizeof(m33_t));

	par_33->q_min = Mpi_3->Pmin;
	par_33->h_min = Mpi_3->Hmin;
	par_33->q_max = Mpi_3->Pmax;
	par_33->h_max = Mpi_3->Hmax;

	par_33->alfa = (Mpi_3->Alfa - k65) * krs_1;
    par_33->beta = (Mpi_3->Beta - k65) * krs_1;

	par_33->p_sb = Mpi_3->Psb;
	par_33->p_vosst = Mpi_3->Pvosst;
	par_33->pr_k = Mpi_3->Prk;
	par_33->p_blag = Mpi_3->Pblag;

    par_33->p_soob = Mpi_3->Psoob;
    par_33->p_ds = Mpi_3->Pd;

    par_33->p_cam = Mpi_3->Pcam;


    par_33->nom_jv = Mpi_3->Nom;
    par_33->p_bao = Mpi_3->Pbao;
    par_33->dlst = (Mpi_3->Dlst - k648) * krs01_1;
    par_33->shst = (Mpi_3->Shst - k324) * krs01_1;

    par_33->ae = Mpi_3->Ae * km2_1;
    par_33->be = Mpi_3->Be * km2_1;
    par_33->ee = (Mpi_3->Ee - K90) * krg10_1;

    par_33->t_obn_s = Mpi_3->Tobn.Nsut * Nss + Mpi_3->Tobn.tsut_s;
    par_33->t_obn_ds = Mpi_3->Tobn.tsut_ds * k4_6_1;
    par_33->tnab = Mpi_3->Tnab * k10_1;
}

//*********************************************************************
void Vosst_par_C1(Mp2_2_t *Mpi_3, m32_t *par_32)
{

    memset(par_32, 0, sizeof(m32_t));

    par_32->nom_b = Mpi_3->Nom;
    par_32->Pd = Mpi_3->Pd;
    par_32->nom_M = Mpi_3->Nom;
    par_32->kl = Mpi_3->Kl;
    par_32->p_soob = Mpi_3->Psoob;
    par_32->gos = Mpi_3->Gos;
    par_32->p_tr = Mpi_3->Pst;
    par_32->tip = Mpi_3->Tip;
    par_32->n_n = Mpi_3->Nn;
    par_32->n_v = Mpi_3->Nv;
    par_32->p_cam = Mpi_3->Pcam;
	par_32->p_cam1 = Mpi_3->Pcam1;
    par_32->p_vosst = Mpi_3->Pvosst;
    par_32->n_st =  Mpi_3->Nst;
    par_32->p_blag = Mpi_3->Pblag;
    par_32->p_sb = Mpi_3->Psb;
    par_32->NB_SLI = Mpi_3->NB_SLI;
    par_32->Nsbkdr = Mpi_3->Nsbkdr;
    par_32->Nsbfr = Mpi_3->Nsbfr;
    par_32->NsbPO = Mpi_3->NsbPO;

    par_32->dlst = (Mpi_3->Dlst - k648) * krs01_1;
    par_32->shst = (Mpi_3->Shst - k324) * krs01_1;

    par_32->ae = Mpi_3->Ae * km2_1;
    par_32->be = Mpi_3->Be * km2_1;
    par_32->ee = (Mpi_3->Ee - K90) * krg10_1;

    par_32->azst = (Mpi_3->Azst - k180) * krg10_1;
    par_32->dazst = Mpi_3->dAzst * krg10_1;

    par_32->tmin = Mpi_3->Tmin * k10_1;
    par_32->tmax = (Mpi_3->Tmax - kstv) * k10_1;
    par_32->t_obn = Mpi_3->Tobn.Nsut * Nss + Mpi_3->Tobn.tsut * k10_1;

    par_32->t_sopr = Mpi_3->Tsopr * k10_1;
    par_32->t[0] = Mpi_3->Tsopr1 * k10_1;
    par_32->t[1] = Mpi_3->Tsopr2 * k10_1;
    par_32->t[2] = Mpi_3->Tsopr3 * k10_1;

    par_32->a01 = (Mpi_3->A01 - k65) * krs_1;
    par_32->a11 = (Mpi_3->A11 - k40) * krs008_1;
    par_32->a21 = (Mpi_3->A21 - k023) * krs00036_1;
    par_32->b01 = (Mpi_3->B01 - k65) * krs_1;
    par_32->b11 = (Mpi_3->B11 - k40) * krs008_1;
    par_32->b21 = (Mpi_3->B21 - k023) * krs00036_1;

    par_32->a02 = (Mpi_3->A02 - k65) * krs_1;
    par_32->a12 = (Mpi_3->A12 - k40) * krs008_1;
    par_32->a22 = (Mpi_3->A22 - k023) * krs00036_1;
    par_32->b02 = (Mpi_3->B02 - k65) * krs_1;
    par_32->b12 = (Mpi_3->B12 - k40) * krs008_1;
    par_32->b22 = (Mpi_3->B22 - k023) * krs00036_1;

    par_32->p_blag = Mpi_3->Pblag;
}


//**********************************************************************
void
Vosst_matr(float M1[9], float dMk[3], float M[9])
{
	float Mpr[9];

	Mpr[0] = 1;
	Mpr[1] = dMk[2];
	Mpr[2] = (-1) * dMk[1];
	Mpr[3] = (-1) * dMk[2];
	Mpr[4] = 1;
	Mpr[5] = dMk[0];
	Mpr[6] = dMk[1];
	Mpr[7] = (-1) * dMk[0];
	Mpr[8] = 1;

	M[0] = Mpr[0] * M1[0] + Mpr[1] * M1[3] + Mpr[2] * M1[6];
	M[1] = Mpr[0] * M1[1] + Mpr[1] * M1[4] + Mpr[2] * M1[7];
	M[2] = Mpr[0] * M1[2] + Mpr[1] * M1[5] + Mpr[2] * M1[8];
	M[3] = Mpr[3] * M1[0] + Mpr[4] * M1[3] + Mpr[5] * M1[6];
	M[4] = Mpr[3] * M1[1] + Mpr[4] * M1[4] + Mpr[5] * M1[7];
	M[5] = Mpr[3] * M1[2] + Mpr[4] * M1[5] + Mpr[5] * M1[8];
	M[6] = Mpr[6] * M1[0] + Mpr[7] * M1[3] + Mpr[8] * M1[6];
	M[7] = Mpr[6] * M1[1] + Mpr[7] * M1[4] + Mpr[8] * M1[7];
	M[8] = Mpr[6] * M1[2] + Mpr[7] * M1[5] + Mpr[8] * M1[8];

}

//**********************************************************************
void Vosst_SLI(Mp1_t *Mp1, m_sli_orPi8_t *M_SLI_orPi8, b2sli_t *b2sli, char *Rab)
{
	int i, j, k, N5;
	double Tk;
    unsigned int Rab_len = 0;
	float *dM04, *dM02,tmp;
	unsigned int *Pori02, *Pvost02;

    RABALLOC(dM04, float, (NorIK8max - 1) * 3);
    RABALLOC(dM02, float, (2 * NorIK8max - 1) * 3);
    RABALLOC(Pori02, unsigned int, 2 * NorIK8max);
    RABALLOC(Pvost02, unsigned int, 2 * NorIK8max);

  if (Mp1->Nsli_or > 0) {
	Tk = Mp1->par_or.Tor.Nsut * Nss + Mp1->par_or.Tor.tsut * k10_3_1;

	SKD2000(Mp1->par_or.Tor.Nsut, Mp1->par_or.Tor.tsut * k10_3_1, &b2sli->M_SLI_or[0].T_sev);

	for(j = 0; j < 3; j++)
		for(i = 0; i < Mp1->Nsli_or - /*2*/1; i++)
		{
			tmp=Mp1->par_or.dM[i][j];
			dM04[i * 3 + j] = (tmp - k128) * krs_1;
		}

	for(j = 0; j < 3; j++)
	{
		dM02[0 * 3 + j] = ( dM04[0 * 3 + j] - dM04[1 * 3 + j]) * 0.5 + dM04[0 * 3 + j];
		for(i = 0; i < Mp1->Nsli_or - /*2*/1; i++)
		{
			dM02[(2 * i + 1) * 3 + j] = dM04[i * 3 + j];
			if(i < Mp1->Nsli_or - /*3*/2)
				dM02[(2 * i + 2) * 3 + j] = (dM04[i * 3 + j] + dM04[(i + 1) * 3 + j]) * 0.5;
		}
		dM02[(2 * Mp1->Nsli_or - 2) * 3 + j] = (dM04[(Mp1->Nsli_or - 2) * 3 + j] - dM04[(Mp1->Nsli_or - 3) * 3 + j]) * 0.5 +
			dM04[(Mp1->Nsli_or - 2) * 3 + j];
	}

	for(i = 0; i < Mp1->Nsli_or; i++)
	{
		Pori02[2*i] = Mp1->par_or.Pori[i];
		Pvost02[2*i] = Mp1->par_or.Pvost[i];
		Pori02[2*i + 1] = Mp1->par_or.Pori[i];
		Pvost02[2*i + 1] = Mp1->par_or.Pvost[i];
	}

    if (M_SLI_orPi8->n_m + 2 * Mp1->Nsli_or > 2 * NorIK8max)
        M_SLI_orPi8->n_m = 0;
	M_SLI_orPi8->ts = Tk - M_SLI_orPi8->n_m * delta_or;

	memcpy(M_SLI_orPi8->par_or[M_SLI_orPi8->n_m].M, Mp1->par_or.M1_p, sizeof(Mp1->par_or.M1_p));
	M_SLI_orPi8->par_or[M_SLI_orPi8->n_m].p_ori = Pori02[0];
	M_SLI_orPi8->par_or[M_SLI_orPi8->n_m].p_vost = Pvost02[0];
	M_SLI_orPi8->n_m++;
	i = 1;
	do
	{
		Vosst_matr(Mp1->par_or.M1_p, dM02 + (i - 1) * 3, M_SLI_orPi8->par_or[M_SLI_orPi8->n_m].M);
		M_SLI_orPi8->par_or[i].p_ori = Pori02[i];
		M_SLI_orPi8->par_or[i].p_vost = Pvost02[i];
		M_SLI_orPi8->n_m++;
		i++;
	}
	while (i < 2 * Mp1->Nsli_or);
  }


	N5 = M_SLI_orPi8->n_m / Npar_or;
	k = 0;
	for(i = 0; i < N5; i++)
	{
		SKD2000((M_SLI_orPi8->ts + i) / Nss, (M_SLI_orPi8->ts + i) - (int)((M_SLI_orPi8->ts + i) / Nss) * Nss,
			&b2sli->M_SLI_or[i].T_sev);

		for(j = 0; j < Npar_or; j++)
		{
			b2sli->M_SLI_or[i].par_or[j] = M_SLI_orPi8->par_or[k];
			k++;
		}
	}

	b2sli->nz_or = N5;
	M_SLI_orPi8->n_m -= N5 * Npar_or;
	memcpy(M_SLI_orPi8->par_or, M_SLI_orPi8->par_or + N5 * Npar_or, M_SLI_orPi8->n_m * sizeof(par_or_t));

	for(i = 0; i < Mp1->Nsli_p; i++)
	{
		SKD2000(Mp1->par_KA[i].Tp.Nsut, Mp1->par_KA[i].Tp.tsut * k10_3_1, &b2sli->M_SLI_p[i].T_sev);
		b2sli->M_SLI_p[i].Coor_KA = Mp1->par_KA[i].Coor_KA_p;
		b2sli->M_SLI_p[i].V_KA = Mp1->par_KA[i].V_KA_p;
		b2sli->M_SLI_p[i].sko_KA = Mp1->par_KA[i].sko_KA_p;
		b2sli->M_SLI_p[i].P_ASN = Mp1->par_KA[i].P_ASN;
		b2sli->M_SLI_p[i].p_vost = Mp1->par_KA[i].Pvost;

	}

	b2sli->nz_p = Mp1->Nsli_p;

	for(i = 0; i < Mp1->Nsli_sm; i++)
	{
		SKD2000(Mp1->par_sm[i].Tsm.Nsut, Mp1->par_sm[i].Tsm.tsut * k10_3_1, &b2sli->M_SLI_sm[i].T_sev);
		b2sli->M_SLI_sm[i].Coor_S = Mp1->par_sm[i].Coor_S;
		b2sli->M_SLI_sm[i].p_vost = Mp1->par_sm[i].Pvost;

	}

	b2sli->nz_sm = Mp1->Nsli_sm;
}

//**********************************************************************
void Vosst_M33(Mp2_1_t *Mp2_1, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, bvix_2_t *Bvix_2)
{
    int i;

    Bvix_2->M33.attr.Ncel = Mp2_1->Nsum2;

    for (i = 0; i < Mp2_1->Nit2; i++)
        Vosst_par_C2(&Mp2_5[i], &(Bvix_2->M33.par_33[i]));

    for (i = 0; i < Mp2_1->Npr2 ; i++)
        Vosst_par_C2(&Mp2_4[i], &(Bvix_2->M33.par_33[i + Mp2_1->Nit2]));

}

//**********************************************************************

void Vosst_M32(Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2, Mp2_2_t *Mp2_3, bvix_2_t *Bvix_2)
{
    int i;
    Bvix_2->M32.attr.Ncel = Mp2_1->Nsum1;
    for (i = 0; i < Mp2_1->Nit1; i++)
        Vosst_par_C1(&Mp2_3[i], &(Bvix_2->M32.par_32[i]));

    for (i = 0; i < Mp2_1->Npr1 ; i++)
        Vosst_par_C1(&Mp2_2[i], &(Bvix_2->M32.par_32[i + Mp2_1->Nit1]));
}

//**********************************************************************

void Vosst_FK(Mp3_t *Mp3, bvix_2_t *Bvix_2)
{
		memcpy(&Bvix_2->FK, Mp3, sizeof(Bvix_2->FK));

}
//**********************************************************************

#if 0
void
Form_Pasp_IK8(unsigned short Nsut, int Tsut_mls, Mp1_t *Mp1, pasport_k_t *Pasp_kBO_u)
{

	SKD2000(Nsut, Tsut_mls * k10_3_1, &Pasp_kBO_u->T_sev);
	Pasp_kBO_u->P_SZK = 1;
	Pasp_kBO_u->P_TST = 0;
	Pasp_kBO_u->P_PSI = 1;
	Pasp_kBO_u->Coor_frag.M = 1528;
	Pasp_kBO_u->Coor_frag.N = 4608;
	Pasp_kBO_u->Coor_frag.Nstr_VL_fr = Mp1->par_UPK.Nstr_fr;
	Pasp_kBO_u->Coor_frag.Ncol_VL_fr = Mp1->par_UPK.Ncol_fr;
	Pasp_kBO_u->Coor_frag.flag_u = 0;
	Pasp_kBO_u->Coor_frag.Nstr_c = Mp1->par_UPK.Nstr_c;
	Pasp_kBO_u->Coor_frag.Ncol_c = Mp1->par_UPK.Ncol_c;
	Pasp_kBO_u->Coor_frag.Ug_pov = 0;

}
#endif

//**********************************************************************


void EV_002(Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
            Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, Mp3_t *Mp3,
            bvix_2_t *Bvix_2, M_VIX_t *M_VIX, m_sli_orPi8_t *M_SLI_orPi8,
			sd_o1_t *SD1, par_po_t *Par_po, par_po_t *Par_po1, char *Rab)
{
    double Tk;
    int i;
	unsigned int Rab_len = 0;

    if (!Par_po1)
        Par_po1 = Par_po;

	Tk = M_VIX->Nsut * Nss + M_VIX->Tsut_mls * k10_3_1;

    //2
	if (SD1->MRZ.pk_ik8)
	{
		Vosst_SLI(Mp1, M_SLI_orPi8, &Bvix_2->b2sli, Rab+Rab_len);
//		Form_Pasp_IK8(M_VIX->Nsut, M_VIX->Tsut_mls, Mp1, &SD1->Pasp_kBO_u);
        SD1->buf_upr_UPK.psiY = Mp1->par_UPK.psiY;
        SD1->buf_upr_UPK.psiZ = Mp1->par_UPK.psiZ;
        SD1->buf_upr_UPK.y_ug_f = Mp1->par_UPK.y_ug_f;
        SD1->buf_upr_UPK.x_ug_f = Mp1->par_UPK.x_ug_f;
		SD1->buf_upr_UPK.psi_Y = Psi2Rad(SD1->buf_upr_UPK.psiY);
	    SD1->buf_upr_UPK.psi_Z = Psi2Rad(SD1->buf_upr_UPK.psiZ);
 	}
		
	SD1->buf_upr_UPK.rastrUPK_K1 = Mp1->par_UPK.rastrUPK_K1;
	SD1->buf_upr_UPK.K2 = Mp1->par_UPK.K2;
	SD1->buf_upr_UPK.K3 = Mp1->par_UPK.K3;
	SD1->buf_upr_UPK.K4 = Mp1->par_UPK.K4;

	//5
    if (SD1->Sc_vid[1] == 0) {  // Sc_vid пока не сформирован
        if (Mp2_1->Nsum2 != 0) {
            Vosst_M33(Mp2_1, Mp2_4, Mp2_5, Bvix_2);
            Bvix_2->M33.attr.n_k = SD1->Nk;
        }
        if (Mp2_1->Nsum1 != 0) {
            Vosst_M32(Mp2_1, Mp2_2, Mp2_3, Bvix_2);
            Bvix_2->M32.attr.n_k = SD1->Nk;
        }
    }
    //10
    if (SD1->Sc_vid[2] == 0) {  // Sc_vid пока не сформирован
        Vosst_FK( Mp3, Bvix_2);
    }

	if (SD1->MRZ.pk_ik15) {//12
		if (SD1->Sc_vid[3])
			// Sc_vid пока сформирован
            Bvix_2->R1s.n_r = 0;
        //восстановление  R1
        for (i = 0; i < Bvix_2->R1s.n_r; i++)
            Bvix_2->R1s.pix[i].Af = (Bvix_2->R1s.pix[i].Af_i - Par_po->S_uv.V * (Par_po->Qt) / 2) * Par_po->E;
		if (Bvix_2->R1s.n_r != 0) {
			Bvix_2->Kpr_t[0].pr_n = 1;
			Bvix_2->Kpr_t[0].t = Tk;
		}
        if (SD1->Sc_vid[4])
            Bvix_2->R1u.n_r = 0;
        //восстановление  R1_u
        for (i = 0; i < Bvix_2->R1u.n_r; i++)
            Bvix_2->R1u.pix[i].Af = (Bvix_2->R1u.pix[i].Af_i - Par_po1->S_uv.V * (Par_po1->Qt) / 2) * Par_po1->E;

		if(Bvix_2->R1u.n_r != 0){
			Bvix_2->Kpr_t[1].pr_n = 1;
			Bvix_2->Kpr_t[1].t = Tk;
		}
	}//flag_ik15
}


//*********************************************************************
void Vid_inf_mas(sd_o1_t *SD1, b2sli_t *b2sli, double p_ts0, double or_ts0,
                 par_IK15_t *Par_IK15, unsigned char *kadr_IK15,
                 par_IK8_t *Par_IK8, m_sli_orPi8_t *M_SLI_orPi8,
				 M_VIX_t *M_VIX, bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3,
                 par_po_t *Par_po, par_po_t *Par_po1, char *Rab)
{
    int i, j;
    unsigned char *Buf_M_VIX = (unsigned char *)M_VIX;
    unsigned char *kadr_IK8 = kadr_IK15, *Buf, *sBuf;
    unsigned int Rab_len = 0, sz_buf;
    K_m1_t K_m1;
    T_int_t Tk1;
#ifndef _UP2DATE_IK15
    xsb_zbk_t *Xsb_zbk;
#endif
    Mp1_t *Mp1;
    Mp2_1_t *Mp2_1;
    Mp2_2_t *Mp2_2;
    Mp2_2_t *Mp2_3;
    Mp2_4_t *Mp2_4;
    Mp2_4_t *Mp2_5;
    Mp3_t *Mp3;
    unsigned char *Msoob = SD1->Msoob;
    unsigned char *Mzbk;
	double p_ts, or_ts;
    pr_sboi_to_t *Psb_s;
    pr_sboi_to_t *Psb_u;
    stat_fr_t *stat_fr_s;
    stat_fr_t *stat_fr_u;
    CBK_i18_t *i18;
    unsigned int CSum;
	FILE *f;

    RABALLOC_0(stat_fr_s, stat_fr_t, 1);
    RABALLOC_0(stat_fr_u, stat_fr_t, 1);
#ifndef _UP2DATE_IK15
    RABALLOC_0(Xsb_zbk, xsb_zbk_t, 1);
#endif
    RABALLOC_0(Mp1, Mp1_t, 1);
    RABALLOC_0(Mp2_1, Mp2_1_t, 1);
    RABALLOC_0(Mp2_2, Mp2_2_t, N_M32_max);
    RABALLOC_0(Mp2_3, Mp2_2_t, N_M32_max);
    RABALLOC_0(Mp3, Mp3_t, 1);
    RABALLOC_0(Mp2_4, Mp2_4_t, N_M33_max);
    RABALLOC_0(Mp2_5, Mp2_4_t, N_M33_max);
    RABALLOC_0(Mzbk, unsigned char, Par_IK15->Szbk * Par_IK15->Bzbk);

    if (SD1->MRZ.pk_ik8 == 0) {
        //2        //vibor Tk iz 93 stroki
        // memcpy(&Bvix_3->Tk, kadr_IK15 + Par_IK15->B * 92 + IK15_PAR93_SPK_TK_BEG, sizeof(double));

		memcpy(&SD1->Tk, kadr_IK15, sizeof(double));
    } else {
        //5
        // Bvix_3->Tk += dT_k;
		/*Bvix_3->Tk = M_VIX->Nsut * Nss + M_VIX->Tsut_mls * k10_3_1;*/

		memcpy(&SD1->Tk, kadr_IK8, sizeof(double));
    }

  if(SD1->MRZ.P_nb == 0) {
	Bvix_3->Tk_prev2 = Bvix_3->Tk_prev;
    Bvix_3->Tk_prev = Bvix_3->Tk;
    memset(&Bvix_3->out_vosst_k.Xszhat_s, 0, sizeof (Xszhat_t));
    memset(&Bvix_3->out_vosst_k.Xszhat_u, 0, sizeof (Xszhat_t));
    if (SD1->MRZ.pk_ik8 == 0) {
        //3,4      //zapis' strok M_VIX iz IK15 bez Kontr summ
        for (i = 0; i < Par_IK15->Sm_vix; i++) {
            memcpy(Buf_M_VIX + Par_IK15->Bsi * i,
                   kadr_IK15 + Par_IK15->B * (i + 1) + Par_IK15->Bnach_si, Par_IK15->Bsi);
        }
        sz_buf = sizeof (M_VIX_t);
    } else {
		//zapis' strok M_VIX iz IK8 bez Kontr summ
		for (i = 0; i < Par_IK8->n_strok - 2; i++)
            memcpy(Buf_M_VIX + Par_IK8->Bsi * i, kadr_IK8 + Par_IK8->L_str * (i + 1) + Par_IK8->Bnach, Par_IK8->Bsi);
        sz_buf = Par_IK8->Bsi * (Par_IK8->n_strok - 2);
    }
#ifdef _UP2DATE_IK15
	Proc_perest_byte(0, sz_buf, Buf_M_VIX);
#endif

	Bvix_3->Tk = M_VIX->Nsut * Nss + M_VIX->Tsut_mls * k10_3_1;
	if (Bvix_3->Tk_prev < dT_k)
        Bvix_3->Tk_prev = Bvix_3->Tk - dT_k;
    if (Bvix_3->Tk_prev2 < dT_k)
        Bvix_3->Tk_prev2 = Bvix_3->Tk_prev - dT_k;
#if 0
    if (M_VIX->id_key != M_VIX_ID_KEY) {
        /* Добавлены два байта ? */
        memcpy(Buf_M_VIX, Buf_M_VIX + 2, sizeof (M_VIX_t) - 2);
    }
#endif

    if (M_VIX->id_key == M_VIX_ID_KEY && M_VIX->CSum) {
//	    CSum = crcXORor32(2, 0, &buf_to_ufk->M_VIX, sizeof (M_VIX_t) - 4);
        CSum = _crc32(0, (unsigned char *)M_VIX, sizeof (M_VIX_t) - 4);
        if (CSum != M_VIX->CSum)
	        printf("CSum 0x%X != M_VIX->CSum 0x%X\n",
	        	CSum, M_VIX->CSum);
    }
#ifdef _UP2DATE_IK15
    // Временно, пока Тк не формируется в тракте
    SD1->Tk = Bvix_3->Tk; 
#endif
    Bvix_2->IK_attr = M_VIX->IK_attr;
    //6 Оценка качества кадра
    Oc_kach_kadra(1, SD1, Par_IK15, M_VIX, kadr_IK15, Bvix_1, Bvix_3, Rab+Rab_len);

    Psb_s =  (pr_sboi_to_t *)M_VIX->Psb_to;
    i18 = &M_VIX->cbk_i18;
    if (SD1->Sc_vid[0] == 0 && (i18->OK_BSO.OK_SPO.num_prop_fr > 0) /*&&
        Psb_s->Num_BM == 3 && !Psb_s->P_no_so_to[0] &&
            !Psb_s->P_no_so_to[1] && !Psb_s->P_no_so_to[2]*/) {
        printf("Список сб. фреймов ШПК\n");
        PRINT_KDR_DLIST(Psb_s, Ny_max * 8, stat_fr_s);
    }
    Psb_u =  (pr_sboi_to_t *)&M_VIX->Psb_to[sizeof (pr_sboi_to_t)];
    if (SD1->Sc_vid[0] == 0 && (i18->OK_BSO.OK_SPO.num_prop_fr_u > 0) /*&&
        Psb_u->Num_BM == 3 && !Psb_u->P_no_so_to[0] &&
            !Psb_u->P_no_so_to[1] && !Psb_u->P_no_so_to[2]*/) {
        printf("Список сб. фреймов УПК\n");
        PRINT_KDR_DLIST(Psb_u, Ny_upk * 8, stat_fr_u);
    }

    //7      //распаковка  M_VIX
  if (SD1->Sc_vid[0] == 0 && SD1->Sc_vid[1] == 0 && SD1->Sc_vid[2] == 0 /*&& SD1->Sc_vid[3] == 0 && SD1->Sc_vid[4] == 0*/) {
    EF_007(SD1->MRZ.pk_ik15, &Tk1, Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Mp3,
		&Bvix_2->R1s, &Bvix_2->R1u, M_VIX, &Bvix_2->Psb_s, &Bvix_2->Psb_u,
#ifndef _UP2DATE_IK15
        Bvix_3->Pzn_sob, Bvix_3->FK_BAO, &Bvix_3->Buf_zna4_sob, &Bvix_3->cbk_i18
#else
        M_VIX->Pzn_sob, Bvix_2->FK_BAO, &Bvix_2->Buf_zna4_sob, &Bvix_2->cbk_i18
#endif
#ifdef _RASTR
           , SD1->bij_s, SD1->bij_u
           , SD1->D3_s, SD1->D3_u
#endif
           );
	print_fvi(SD1->Nk, &Tk1, Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Mp3,
        &Bvix_2->R1s, &Bvix_2->R1u, &Bvix_2->Psb_s, &Bvix_2->Psb_u, "./outFVI");
	//Print_R1_ONO(&Bvix_2->R1s,SD1->Nk,0);

    //8    //Vosst_cat_M_VIX
    EV_002(Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Mp3,
           Bvix_2, M_VIX, M_SLI_orPi8, SD1, Par_po, Par_po1, Rab + Rab_len);
#ifndef _UP2DATE_IK15
	SD1->buf_upr_UPK.sostSZK = Bvix_3->Buf_zna4_sob.sostSZK;
#else
	SD1->buf_upr_UPK.sostSZK = Bvix_2->Buf_zna4_sob.sostSZK;
#endif
 }

  }

	if (SD1->MRZ.pk_ik15) {
        //10    //zapis' strok Mzbk iz IK15
        for (i = 0; i < Par_IK15->Szbk; i++)
            memcpy(Mzbk + i * Par_IK15->Bzbk,
                   kadr_IK15 + Par_IK15->B * (i + 1) + Par_IK15->Bnach_zbk, Par_IK15->Bzbk);

#ifdef _UP2DATE_IK15
      Proc_perest_byte(0, Par_IK15->Szbk * Par_IK15->Bzbk, Mzbk);
#endif		
		/* Сохранение Mzbk на случай последующего формирования IK15 */
        memcpy(&Bvix_1->Mzbk, Mzbk, Par_IK15->Szbk * Par_IK15->Bzbk);
	
#ifndef _UP2DATE_IK15
        //11   //выделение информационных массивов
        EV_003(Mzbk, Msoob, SD1, Bvix_3->Tk, Xsb_zbk, Par_IK15, &K_m1, Bvix_1);

		// Vosst_inf_mas(Bvix_1, &Bvix_2 , Bvix_3, M_VIX, SD1, BUF_SLI, Par_IK15, SIS_BAO_V);
        Vosst_inf_mas0(Bvix_1, Bvix_2 , Bvix_3, M_VIX, SD1, Par_IK15);
#else
		Vosst_ZBK(Mzbk, SD1, Bvix_3->Tk, Par_IK15, Bvix_1);
		Control_ZBK(Bvix_1, &SD1->K_m_prom);
        Vosst_inf_mas_ZBK(Bvix_1, Bvix_3, SD1, Par_IK15);
#endif
	}

	/* Отладочный контроль пропусков СЛИ */
    if (b2sli->nz_p > 0 && p_ts0 > 0) {
        p_ts = kds2000(&b2sli->M_SLI_p[0].T_sev);
        if (p_ts - p_ts0 > delta_p + 0.03)
            printf("Check in Vid_inf_mas(): Nk %d, p_ts (%lf) - p_ts0  (%lf) > delta_p (%lf)\n",
                SD1->Nk, p_ts, p_ts0, delta_p);
        if (p_ts - p_ts0 < delta_p - 0.03)
            printf("Check in Vid_inf_mas(): Nk %d, p_ts (%lf) - p_ts0  (%lf) < delta_p (%lf)\n",
                SD1->Nk, p_ts, p_ts0, delta_p);
    } else if (p_ts0 > 0)
        printf("Check in Vid_inf_mas(): Nk %d, b2sli->nz_p == 0\n", SD1->Nk);

    if (b2sli->nz_or > 0 && or_ts0 > 0) {
        or_ts = kds2000(&b2sli->M_SLI_or[0].T_sev);
        if (or_ts - or_ts0 > dTmsg_or + 0.03)
            printf("Check in Vid_inf_mas(): Nk %d, or_ts (%lf) - or_ts0  (%lf) > dTmsg_or (%lf)\n",
                SD1->Nk, or_ts, or_ts0, dTmsg_or);
        if (or_ts - or_ts0 < dTmsg_or - 0.03)
            printf("Check in Vid_inf_mas(): Nk %d, or_ts (%lf) - or_ts0  (%lf) < dTmsg_or (%lf)\n",
                SD1->Nk, or_ts, or_ts0, dTmsg_or);
    } else if (or_ts0 > 0)
        printf("Check in Vid_inf_mas(): Nk %d, b2sli->nz_p == 0\n", SD1->Nk);

}

//******************************************************************************************
void
Prep_data_PKOOI_O1(bufMRZ_t *bufMRZ, sd_o1_t *SD1, b2sli_t *b2sli, double *p_ts0, double *or_ts0,
	buf_o1_obz_t *buf_o1_obz, buf_o1_kbo_t *buf_o1_kbo,
	buf_o1_ono_t *buf_o1_ono, buf_o1_dno_t *buf_o1_dno, m_sli_orPi8_t *M_SLI_orPi8)
{
	if (b2sli->nz_p > 0)
        *p_ts0 = kds2000(&b2sli->M_SLI_p[b2sli->nz_p - 1].T_sev);
    if (b2sli->nz_or > 0)
        *or_ts0 = kds2000(&b2sli->M_SLI_or[b2sli->nz_or - 1].T_sev);

    if (bufMRZ->n_mrz && (bufMRZ->MRZ.P_zad <= 1)) { /* Состояние МРЗ  (1-снять, 2-корректировать, 3-установить) */
//		memset(SD1, 0, sizeof(sd_o1_t));
		memset(&SD1->MRZ, 0, sizeof(MRZ_t));
        bufMRZ->n_mrz = 0;
		SD1->p_newMRZ = 0;
		SD1->MCPP.p_MRZ = 0;
		SD1->MCPP.p_nazn = bufMRZ->MRZ.P_zad;
		SD1->MCPP.p_obx_obr.p_no_MRZ = 1;
		SD1->p_obx_pkooi_o1 = 1;
        SD1->p_kbo = 0;
        SD1->p_ono = 0;
        SD1->p_dno = 0;
        SD1->Tk = 0;

		memset(buf_o1_obz, 0, sizeof(buf_o1_obz_t));
		memset(buf_o1_kbo, 0, sizeof(buf_o1_kbo_t));
		memset(buf_o1_ono, 0, sizeof(buf_o1_ono_t));
		memset(buf_o1_dno, 0, sizeof(buf_o1_dno_t));
		memset(M_SLI_orPi8, 0, sizeof(m_sli_orPi8_t));

	} else if (bufMRZ->n_mrz) { // bufMRZ->MRZ.P_zad > 1)
		memcpy(&SD1->MRZ, &bufMRZ->MRZ, sizeof(MRZ_t));
        bufMRZ->n_mrz = 0;
		SD1->p_newMRZ = 1;
		SD1->p_obx_pkooi_o1 = 0;
		SD1->p_bx = 0;
		SD1->MCPP.p_MRZ = 1;
		SD1->MCPP.t_mrz = SD1->Tk;
		SD1->MCPP.p_nazn = bufMRZ->MRZ.P_zad;
		SD1->MCPP.Pb = !bufMRZ->MRZ.P_nb;
		SD1->MCPP.p_obx_obr.p_no_MRZ = 0;

		if (SD1->MRZ.p_fr && SD1->MRZ.Rezh == A2_bsi) {
			SD1->p_dno = 1;
			SD1->p_kbo = 0;
		} else
			SD1->p_kbo = 1;
        SD1->p_ono = 1;
	} else {
		SD1->p_newMRZ = 0;
	}
    SD1->MCPP.p_k = SD1->p_buf_ik;
}
//*******************************************************************************************
void
Proc_Form_Buf(sd_o1_t *SD1,
	bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3,
	short *X, short *X1,
#ifdef _PAR_KA_BD
	FPO_par_t *FPO_par,
#endif
	buf_o1_obz_t *buf_o1_obz, buf_o1_kbo_t *buf_o1_kbo,
	buf_o1_ono_t *buf_o1_ono, buf_o1_dno_t *buf_o1_dno)
{
	Form_Buf_obz(Bvix_1, Bvix_2, Bvix_3, SD1,
#ifdef _PAR_KA_BD
        FPO_par,
#endif
        buf_o1_obz);

//	if (SD1->p_obx_pkooi_o1)
//		return;

	if (SD1->MRZ.pk_ik15)
	{
      if (!SD1->whithout_vosst_bsi) {
		if (/*SD1->p_bx_IK15 && */((SD1->MRZ.Rezh == A2_bsi) && SD1->MRZ.p_fr))
			    Form_Buf_dno(Bvix_1, Bvix_2, Bvix_3, SD1, X1, SD1->p_cam,
#ifdef _PAR_KA_BD
 FPO_par,
#endif
 buf_o1_dno);
		else
			Form_Buf_kbo(Bvix_1, Bvix_2, Bvix_3, SD1, X, X1, SD1->MRZ.p_fr,
#ifdef _PAR_KA_BD
                FPO_par,
#endif
                buf_o1_kbo);
      }

		if (!SD1->MRZ.P_nb)
			Form_Buf_ono(Bvix_1, Bvix_2, Bvix_3, SD1, X, X1,
#ifdef _PAR_KA_BD
 FPO_par,
#endif
 buf_o1_ono);
    }
}

//*******************************************************************************************
void
UPR_PKOOI_O1(bufMRZ_t *bufMRZ, sd_o1_t *SD1, short *X, short *X1,
       par_com_t *Par_com, par_po_t *Par_po, par_com_t *Par_com1, par_po_t *Par_po1,
       par_IK15_t *Par_IK15, unsigned char *kadr_IK15,
	   par_IK8_t *Par_IK8, m_sli_orPi8_t *M_SLI_orPi8,
       bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3,
	   buf_o1_obz_t *buf_o1_obz, buf_o1_kbo_t *buf_o1_kbo,
	   buf_o1_ono_t *buf_o1_ono, buf_o1_dno_t *buf_o1_dno, 
#ifdef _PAR_KA_BD
	   buf_par_ka_t *BUF_Par_KA,
#endif
	   char *Rab)
{
    M_VIX_t *M_VIX;
    b2sli_t *b2sli = &Bvix_2->b2sli;
	sis_bao_v_t *SIS_BAO_V;
    double p_ts0 = 0.0, or_ts0 = 0.0;
    unsigned int Rab_len = 0;
	int Tip_inf, Tip_inf1;
    DEF_TSTAMP();

    RABALLOC_0(M_VIX, M_VIX_t, 1);
	RABALLOC_0(SIS_BAO_V, sis_bao_v_t, 1);

	//memcpy(SIS_BAO_V, &Bvix_2->SIS_BAO_V[0], sizeof(sis_bao_v_t));

    memset(Bvix_1, 0, sizeof (bvix_1_t));
	memset(Bvix_2, 0, sizeof (bvix_2_t));
	memset(Bvix_3, 0, sizeof (bvix_3_t));

	Prep_data_PKOOI_O1(bufMRZ, SD1, b2sli, &p_ts0, &or_ts0,
		buf_o1_obz, buf_o1_kbo, buf_o1_ono, buf_o1_dno, M_SLI_orPi8);

	if (SD1->p_obx_pkooi_o1 == 0 && SD1->p_buf_ik && !SD1->sb_MRZ) {
	    Vid_inf_mas(SD1, b2sli, p_ts0, or_ts0, Par_IK15, kadr_IK15, Par_IK8, M_SLI_orPi8,
		    M_VIX, Bvix_1, Bvix_2, Bvix_3, Par_po, Par_po1, Rab + Rab_len);

        Save2file(SD1->Nk, "./FVI/", "kdr0000.bin", (char *)M_VIX, sizeof (M_VIX_t));

        if (SD1->MRZ.pk_ik15 && !SD1->whithout_vosst_bsi) {

	        // Восстановление сжатого кадра
			UPR_vosst(SD1->Nk, SD1->Tk, Par_com->X0, Par_com1->X0, &Par_com->par_kadr, &Par_com1->par_kadr, Par_IK15, X, X1, &Bvix_3->out_vosst_k, kadr_IK15, Rab + Rab_len);

			SD1->MCPP.ctrl_ik[0] = Bvix_3->out_vosst_k.Xszhat_s.s_str;
			SD1->MCPP.ctrl_ik[1] = Bvix_3->out_vosst_k.Xszhat_u.s_str;
//			Control_mrz(&Bvix_3->out_vosst_k, bufMRZ, SD1, Rab + Rab_len);

			// Оценка качества кадра
            Oc_kach_kadra(3, SD1, Par_IK15, M_VIX, kadr_IK15, Bvix_1, Bvix_3, Rab + Rab_len);//контроль 93 строки

			// Оценка качества кадра
            Oc_kach_kadra(2, SD1, Par_IK15, M_VIX, kadr_IK15, Bvix_1, Bvix_3, Rab + Rab_len);
        }
    }
		Tip_inf = INT_MAX;
		Tip_inf1 = INT_MAX;

#ifdef _IMIT_SBOI
			if(SD1->MRZ.Rezh == A1_bsi)
				Tip_inf = 0;

			if(SD1->MRZ.Rezh == A1_bsi)
			{
				Tip_inf = 0;
				Tip_inf1 = 1;
			}

			if(SD1->MRZ.Rezh == A2_bsi)
			{
				Tip_inf = 0;
				if(SD1->MRZ.p_fr == 0)
					Tip_inf1 = 1;
				else
					Tip_inf1 = 2;
			}
if(Tip_inf == 0){
	UPR_imit_sb(SD1->Nk, Tip_inf, &SD1->P_sboi, X, b2sli, 0);
	UPR_imit_sb(SD1->Nk, Tip_inf, &SD1->P_sboi, X, b2sli, 1);//sli
}

if(Tip_inf1 == 1 || Tip_inf1 == 2){
	UPR_imit_sb(SD1->Nk, Tip_inf1, &SD1->P_sboi, X1, b2sli, 0);
	UPR_imit_sb(SD1->Nk, Tip_inf1, &SD1->P_sboi, X1, b2sli, 1);//sli
}

#endif
    //Формирование буферов

	//memcpy(&Bvix_2->SIS_BAO_V[0], SIS_BAO_V, sizeof(sis_bao_v_t));
if (SD1->p_obx_pkooi_o1 == 0)
{
	Proc_Form_Buf(SD1, Bvix_1, Bvix_2, Bvix_3, X, X1,
#ifdef _PAR_KA_BD
        &BUF_Par_KA->FPO_par,
#endif
 buf_o1_obz, buf_o1_kbo,
		buf_o1_ono, buf_o1_dno);
#ifdef _PAR_KA_BD
	BUF_Par_KA->p_form = 0;
#endif
}

}

//****************************************************************************************
void
Control_mrz(out_vosst_k_t *out_vosst_k, bufMRZ_t *bufMRZ, sd_o1_t *SD1, char *Rab)
{
	par_BSI_t *bsi1, *bsi2;

	unsigned int Rab_len = 0;

	RABALLOC(bsi1, par_BSI_t, 1);
	RABALLOC(bsi2, par_BSI_t, 1);

	memset(bsi1, 0, sizeof(par_BSI_t));
	memset(bsi2, 0, sizeof(par_BSI_t));

	SD1->sb_MRZ = 0;

	bsi1->p_fr = bufMRZ->MRZ.p_fr;
	bsi1->Rezh = bufMRZ->MRZ.Rezh;
	bsi1->p_szhat = bufMRZ->MRZ.p_szhat;
	memcpy(bsi1->Mlev_gr, &bufMRZ->MRZ.Mlev_gr, sizeof(bsi1->Mlev_gr));

	bsi2->p_fr = bufMRZ->MRZ.p_fr;
	bsi2->Rezh = bufMRZ->MRZ.Rezh;
	bsi2->p_szhat = bufMRZ->MRZ.p_szhat1;
	memcpy(bsi2->Mlev_gr, &bufMRZ->MRZ.Mlev_gr1, sizeof(bsi1->Mlev_gr));

	if (memcmp(&out_vosst_k->par_BSI[0], bsi1, sizeof(par_BSI_t))) {
		SD1->sb_MRZ++;
	} else if (memcmp(&out_vosst_k->par_BSI[1], bsi2, sizeof(par_BSI_t))) {
		if (out_vosst_k->par_BSI[1].Rezh == bsi2->Rezh && out_vosst_k->par_BSI[1].p_szhat == bsi2->p_szhat &&
			!memcmp(&out_vosst_k->par_BSI[1].Mlev_gr, &bsi2->Mlev_gr, sizeof(unsigned int) * Npol_max))
			// все совпало, кроме p_fr
            Comp_p_fr(out_vosst_k->par_BSI[1].p_fr, bufMRZ->MRZ.p_fr, SD1);
        else
			SD1->sb_MRZ++;
	}
}


//****************************************************************************************
void
Comp_p_fr(unsigned int p_fr_tek, unsigned int p_fr_mrz, sd_o1_t *SD1)
{

	if ((SD1->buf_upr_UPK.K4 == 0) && p_fr_tek && p_fr_mrz == 0) {
			SD1->sb_MRZ++;
	} else if (SD1->buf_upr_UPK.K4 && p_fr_tek && p_fr_mrz == 0) {
		if (SD1->T_sm_mrz == 0)
			SD1->T_sm_mrz = SD1->Tk;
        else if((SD1->T_sm_mrz - SD1->Tk) >= 300)
			SD1->sb_MRZ = 1;
	}
}

#ifdef _UP2DATE_IK15
void
Proc_perest_byte(int n1, int n2, unsigned char *kadr_IK15)
{
	int i;
	unsigned char prom = 0;

	for(i = n1; i < n2; i = i+2)
	{
		prom = kadr_IK15[i];
		kadr_IK15[i] = kadr_IK15[i + 1];
		kadr_IK15[i + 1] = prom;
	}
}
#endif

#endif
