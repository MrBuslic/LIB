/*
 * СПО СОИ КОУ, модуль ПРА формирования кадров ИК-15
 *
 * $Revision: 1.0 $
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#ifdef _PKOOI_O1
#ifndef _UP2DATE_IK15
void PrintOK(par_inter_t *Par_inter, OK_t *OK);
void PrintPar_inter(par_inter_t *Par_inter);
void PrintSIS_M(par_inter_t *Par_inter, sis_bao_v_t *SIS_M);
void PrintMChI(par_inter_t *Par_inter, MChI_t *MChI);
void PrintMSLI_sm_p(par_inter_t *Par_inter, buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15);
void PrintMSLI_or(par_inter_t *Par_inter, m_sli_or15_t *M_SLI_or15);

void FormM_VIX(sd_o1_t *SD1, unsigned char *kadr_IK15, unsigned char *Buf_M_VIX,
               par_IK15_t *Par_IK15, M_VIX_t *M_VIX);
void FormPar_inter(sd_o1_t *SD1, b2sli_t *b2sli, sis_bao_v_t *SIS_BAO_V, par_inter_t *Par_inter);
void FormSIS_M(sis_bao_v_t *SIS_BAO_V, sis_bao_v_t *SIS_M, par_inter_t *Par_inter);

void FormM_SLI_p_sm(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                    buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15);
void FormM_SLI_or(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                  m_sli_or15_t *M_SLI_or15);
void FormOK(sd_o1_t *SD1, buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, OK_t *OK);
void FormMChI(buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, buf_sli_sm15_t *M_SLI_sm15,
              buf_sli_p_t *M_SLI_p15, MChI_t *MChI);
void ZpZBK(CBK_i18_t *cbk_i18, sis_bao_v_t *SIS_M, buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15,
           m_sli_or15_t *, MChI_t *MChI, OK_t *OK, par_inter_t *Par_inter,
           par_IK15_t *Par_IK15, unsigned char *Mzbk);
void ZpM1(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15, unsigned char *Mzbk);
void ZpM2(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk);
void TsevToUTC(unsigned short *UTC_3h, int p_sokr, int p_nach, int *Nsl, T_sev_t T_sev);
int mod_Namb(int x, int y);
void E_OBR_M_03_01(buf_sli_t *BUF_SLI, double t,
                   int *n_ich_p, int *n_ich_sm, int *n_ich_or);
void SKD2000(int Nsut, double tsut, T_sev_t *D);
void Str_93(par_BSI_t *Par_szhat, par_IK15_t *Par_IK15,
            unsigned char *kadr_IK15);

void FormPar_interTek(int T0, int t1s, double Tk, par_inter_t *Par_inter, int *t0s);
void FormSecInter(double Tk, par_inter_t *Par_inter, b2sli_t *b2sli);
void CheckNStr(par_inter_t *Par_inter);
void FormDelta(par_inter_t *Par_inter);
void FormZipSIS(sis_bao_v_t *SIS_BAO_V, par_inter_t *Par_inter);
void Form_parBSI(MRZ_t *MRZ, Buf_zna4_sob_t *Buf_zna4_sob, par_BSI_t *par_szhat);

//******************************************************************************
void F_IK15(sd_o1_t *SD1, par_com_t *Par_com, par_com_t *Par_com1,
    short *X, short *X1, b2sli_t *b2sli, par_IK15_t *Par_IK15, M_VIX_t *M_VIX,
    unsigned char *Buf_M_VIX, unsigned char *Mzbk, unsigned char *kadr_IK15,
    sis_bao_v_t *SIS_BAO_V, buf_upr_UPK_t *buf_upr_UPK, CBK_i10_t *cbk_i10, CBK_i18_t *cbk_i18, char *Rab)
{
    int i = 0;
	Buf_zna4_sob_t *Buf_zna4_sob = (Buf_zna4_sob_t *)M_VIX->Buf_zna4_sob;
    par_inter_t *Par_inter;
    MChI_t *MChI;
    OK_t *OK;
    sis_bao_v_t *SIS_M;
    buf_sli_p_t *M_SLI_p15;
    buf_sli_sm15_t *M_SLI_sm15;
    m_sli_or15_t *M_SLI_or15;
    par_BSI_t *Par_szhat;
    unsigned int Rab_len = 0;
//    FILE *f1;

    if (SD1->p_bx_IK15 == 0) {
        SD1->T0 = DBL2INT(SD1->Tk);
        SD1->t0s = SD1->T0;
        memset(Buf_M_VIX, 0, sizeof (M_VIX_t) * N_m_vix_max);
        memset(Mzbk, 0, SZOF_Mzbk * 2);
        SD1->p_bx_IK15 = 1;

//        f1 = fopen("prom_ik15.txt", "w");
//        fclose(f1);
    }
//    f1 = fopen("prom_ik15.txt", "a+");
//    fprintf(f1, "\n*Nk=%d\tTk=%f\tT0=%d*\n", SD1->Nk, SD1->Tk, SD1->T0);
//    fclose(f1);

    memset(kadr_IK15, 0, Par_IK15->B * Par_IK15->S);

    RABALLOC_0(Par_szhat, par_BSI_t, 1);

    Form_parBSI(&SD1->MRZ, Buf_zna4_sob, Par_szhat);

	if((Par_szhat->Rezh != A1_bsi) && (Par_szhat->Rezh != A2_bsi) &&
            (Par_szhat->Rezh != A4_bsi)) {
        printf("Par_szhat->Rezh (%d) != A1_bsi, A2_bsi, A4_bsi\n", Par_szhat->Rezh);
		SD1->p_sb_szhat = 1;
		return;
	}

    UPR_szhat(SD1, &Par_com->par_kadr, &Par_com1->par_kadr, Par_IK15,
        Par_szhat, X, X1, kadr_IK15, Rab + Rab_len);

    RABALLOC_0(Par_inter, par_inter_t, 1);
    RABALLOC_0(MChI, MChI_t, 2);
    RABALLOC_0(OK, OK_t, 2);
    RABALLOC_0(SIS_M, sis_bao_v_t, 5);
    RABALLOC_0(M_SLI_p15, buf_sli_p_t, Nb2p_max);
    RABALLOC_0(M_SLI_sm15, buf_sli_sm15_t, Nb2sm_max);
    RABALLOC_0(M_SLI_or15, m_sli_or15_t, Nb2or_max);

    //************** M_VIX *******************

    /* Временно запись M_VIX перед записью Par_szhat,
       т.к они размещены в пересекающихся областях ИК-15 */
    FormM_VIX(SD1, kadr_IK15, Buf_M_VIX, Par_IK15, M_VIX);
    Str_93(Par_szhat, Par_IK15, kadr_IK15);

  if (!SD1->flagIK15) {
    /* При работе по фильму ИК-15 Mzbk не обновляется */

    FormPar_inter(SD1, b2sli, SIS_BAO_V, Par_inter);
	//  PrintPar_inter(Par_inter);
    FormSIS_M(SIS_BAO_V, SIS_M, Par_inter);
    //  if(SIS_BAO_V->Nsis !=0)
    //  PrintSIS_M(Par_inter, SIS_M);
	FormM_SLI_p_sm(SD1->Tk, b2sli, Par_inter, M_SLI_sm15, M_SLI_p15);
    //  PrintMSLI_sm_p(Par_inter, M_SLI_sm15, M_SLI_p15);
    FormM_SLI_or(SD1->Tk, b2sli, Par_inter, M_SLI_or15);

    FormOK(SD1, buf_upr_UPK, Par_inter, OK);
    //  PrintOK(Par_inter, OK);
    FormMChI(buf_upr_UPK, Par_inter, M_SLI_sm15, M_SLI_p15, MChI);
    //  PrintMChI(Par_inter, MChI);

    //****************Zapis' v Mzbk**************
    ZpZBK(cbk_i18, SIS_M, M_SLI_sm15, M_SLI_p15, M_SLI_or15, MChI, OK, Par_inter, Par_IK15, Mzbk);
  }
    for (i = 0; i < Par_IK15->Szbk; i++)        //zapis' strok Mzbk v IK15
        memcpy(kadr_IK15 + Par_IK15->B * (i + 1) + Par_IK15->Bnach_zbk,
               Mzbk + i*Par_IK15->Bzbk, Par_IK15->Bzbk);
  if (!SD1->flagIK15) {
    //*************** Podtyanut' Mzbk *****************
    memcpy(Mzbk, Mzbk + Par_IK15->Szbk * Par_IK15->Bzbk, Par_IK15->Szbk * Par_IK15->Bzbk);
    memset(Mzbk + Par_IK15->Szbk * Par_IK15->Bzbk, 0, Par_IK15->Szbk * Par_IK15->Bzbk * sizeof (unsigned char));
  }

    //****************Zapis' v str 93 tk**************
    memcpy(kadr_IK15 + Par_IK15->B * 92 + IK15_PAR93_SPK_TK_BEG, &SD1->Tk, sizeof(double));
    memcpy(kadr_IK15 + Par_IK15->B * 92 + IK15_PAR93_UPK_TK_BEG, &SD1->Tk, sizeof(double));
    // Запись времени кадра в начало кадра
    memcpy(kadr_IK15, &SD1->Tk, sizeof(double));
}

void TsevToUTC(unsigned short *UTC_3h, int p_sokr, int p_nach,
               int *Nsl, T_sev_t T_sev)
{

    unsigned short g_nach[2] = {2000, 1990}, s_p, ms;

    UTC_3h[0] = ((T_sev.Y - g_nach[p_nach]) << 10) | (T_sev.M << 6) |
                (T_sev.D << 1) | (T_sev.h >> 4);
    s_p = DBL2INT(T_sev.s);
    UTC_3h[1] = (T_sev.h << 12) | (T_sev.m << 6) | s_p;
    *Nsl = 2;
    if (p_sokr != 1) {
        ms = DBL2INT((T_sev.s - s_p) * 1000 + 0.5);
        UTC_3h[2] = ms;
        *Nsl = 3;
    }
}

void ZpM1(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          unsigned char *Mzbk)
{
    int j, d;
    double s;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];

    for (j = 0; j < Par_IK15->N[0]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID1[j], sizeof(short));

    d = DBL2INT(Par_inter->par_s[i].t_k / Nss);
    s = Par_inter->par_s[i].t_k - d * Nss;

    SKD2000(d, s, &T_sev);
    p_sokr = 1;
    p_nach = 0;
    TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
    memcpy(Mzbk + *Nstr * 64 + 2, UTC_3h, sizeof(short)* Nsl);
    *Nstr += Par_IK15->N[0];
}

void ZpM2(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    memcpy(Mzbk + *Nstr * 64, &Par_IK15->ID2, sizeof(short));
    *Nstr += Par_IK15->N[1];
}

void ZpM3(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          OK_t *OK, unsigned char *Mzbk)
{
    int j;
    unsigned short b;

    for (j = 0; j < Par_IK15->N[2]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID3[j], sizeof(short));
    b = 0;
    b = OK->p_ik15 << 2;
    memcpy(Mzbk + *Nstr * 64 + 16*2, &b, sizeof(short));
    (*Nstr)++;
    b = 0;
    b = OK->spk_on << 15;
    memcpy(Mzbk + *Nstr * 64 + 28*2, &b, sizeof(short));
    (*Nstr)++;
    b = 0;
    b = (OK->upk_on << 15) | (OK->fkp4_on << 13);
    memcpy(Mzbk + *Nstr * 64 + 4*2, &b, sizeof(short));
    b = 0;
    b = (OK->p_szk_op << 14) | (OK->p_szk_cl << 13) | (OK->p_test_table << 12);
    memcpy(Mzbk + *Nstr * 64 + 12*2, &b, sizeof(short));
    b = 0;
	b = (OK->p_per2 << 13) | (OK->p_per1 << 12) | (OK->spk_on << 11);
    memcpy(Mzbk + *Nstr * 64 + 13*2, &b, sizeof(short));
    memcpy(Mzbk + *Nstr * 64 + 14*2, &OK->z_ug_per1, sizeof(short));
    memcpy(Mzbk + *Nstr * 64 + 15*2, &OK->z_ug_per2, sizeof(short));
    memcpy(Mzbk + *Nstr * 64 + 16*2, &OK->t_ug_per1, sizeof(short));
    memcpy(Mzbk + *Nstr * 64 + 17*2, &OK->t_ug_per2, sizeof(short));
    *Nstr += 3;
}

void ZpM4(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    memcpy(Mzbk + *Nstr * 64, &Par_IK15->ID4, sizeof(short));
    *Nstr += Par_IK15->N[3];
}

void ZpM5(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[4]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID5[j], sizeof(short));
    *Nstr += Par_IK15->N[4];
}

void ZpM6(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    memcpy(Mzbk + *Nstr * 64, &Par_IK15->ID6, sizeof(short));
    *Nstr += Par_IK15->N[5];
}

void ZpM7(int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          m_sli_or15_t *M_SLI_or15, unsigned char *Mzbk)
{
    int j;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3], b;
    unsigned char k[4];

    p_sokr = 0;
    p_nach = 0;
	b = 0;

        for (j = 0; j < Par_IK15->N[6]; j++)
            memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID7[j], sizeof(short));

        T_sev = M_SLI_or15->T_sev;
        TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
        memcpy(Mzbk + *Nstr * 64 + 2*2, UTC_3h, sizeof(short)* Nsl);
        //1_3
        memcpy(Mzbk + *Nstr * 64 + 5*2, &M_SLI_or15->par_or[0].M[0],
               sizeof(float)* 9);
        memcpy(Mzbk + *Nstr * 64 + 23*2, &M_SLI_or15->par_or[0].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;
        //1_4
//		b = M_SLI_or15->par_or[0].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 15*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 16*2, &M_SLI_or15->par_or[1].M[0],
               sizeof(float)* 8);
        *Nstr += 1;
        //1_5
        memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_or15->par_or[1].M[8],
               sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 3*2, &M_SLI_or15->par_or[1].Omega_KA,
               sizeof(float)* 3);

//    	b = M_SLI_or15->par_or[1].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 26*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 27*2, &M_SLI_or15->par_or[2].M[0],
               sizeof(short)* 5);
        *Nstr += 1;
        //1_6
        memcpy(k, &M_SLI_or15->par_or[2].M[2], sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));
        memcpy(Mzbk + *Nstr * 64 + 2*2, &M_SLI_or15->par_or[2].M[3],
               sizeof(float)* 6);
        memcpy(Mzbk + *Nstr * 64 + 14*2, &M_SLI_or15->par_or[2].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;

        //1_7
//		b = M_SLI_or15->par_or[2].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 6*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 7*2, &M_SLI_or15->par_or[3].M[0],
               sizeof(float)* 9);
        memcpy(Mzbk + *Nstr * 64 + 25*2, &M_SLI_or15->par_or[3].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;

        //1_8
//		b = M_SLI_or15->par_or[3].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 17*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 18*2, &M_SLI_or15->par_or[4].M[0],
               sizeof(float)* 7);
        *Nstr += 1;

        //1_9
        memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_or15->par_or[4].M[7],
               sizeof(float)*2);
        memcpy(Mzbk + *Nstr * 64 + 5*2, &M_SLI_or15->par_or[4].Omega_KA,
               sizeof(float)* 3);
#ifdef _SLI_OR_1x9
        memcpy(Mzbk + *Nstr * 64 + 29*2, &M_SLI_or15->par_or[5].M[0],
               sizeof(short)* 3);
        *Nstr += 1;
        //1_10
        memcpy(k, &M_SLI_or15->par_or[5].M[1], sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));
        memcpy(Mzbk + *Nstr * 64 + 2*2, &M_SLI_or15->par_or[5].M[2],
               sizeof(float)* 7);
        memcpy(Mzbk + *Nstr * 64 + 16*2, &M_SLI_or15->par_or[5].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;
        //1_11
        memcpy(Mzbk + *Nstr * 64 + 9*2, &M_SLI_or15->par_or[6].M[0],
               sizeof(float)* 9);
        memcpy(Mzbk + *Nstr * 64 + 27*2, &M_SLI_or15->par_or[6].Omega_KA,
               sizeof(short)* 5);
        *Nstr += 1;
        //1_12
        memcpy(k, &M_SLI_or15->par_or[6].Omega_KA.Z, sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));

        memcpy(Mzbk + *Nstr * 64 + 20*2, &M_SLI_or15->par_or[7].M[0],
               sizeof(float)* 6);
        *Nstr += 1;
        //1_13
        memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_or15->par_or[7].M[6],
               sizeof(float)*3);
        memcpy(Mzbk + *Nstr * 64 + 7*2, &M_SLI_or15->par_or[7].Omega_KA,
               sizeof(float)* 3);
        memcpy(Mzbk + *Nstr * 64 + 31*2, &M_SLI_or15->par_or[8].M[0],
               sizeof(short));
        *Nstr += 1;

        //1_14
        memcpy(k, &M_SLI_or15->par_or[8].M[0], sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));
        memcpy(Mzbk + *Nstr * 64 + 2*2, &M_SLI_or15->par_or[8].M[1],
               sizeof(float)*8);
        memcpy(Mzbk + *Nstr * 64 + 18*2, &M_SLI_or15->par_or[8].Omega_KA,
               sizeof(float)* 3);

 //       b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 28*2, &b, sizeof(short)); //-----------------
        *Nstr += 4;
#else
//		b = M_SLI_or15->par_or[4].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 28*2, &b, sizeof(short)); //-----------------
        *Nstr += 3;
#endif
}

void ZpM8(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          buf_sli_p_t *M_SLI_p15, unsigned char *Mzbk)
{
    int j, N4;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];

    for (j = 0; j < Par_IK15->N[7]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID8[j], sizeof(short));

    N4 = Par_inter->par_s[i].N4;
    p_sokr = 0;
    p_nach = 1;

    T_sev = M_SLI_p15[N4].par_m_sli_p.T_sev;
    TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
    *Nstr += 1;
    memcpy(Mzbk + *Nstr * 64 + 2*2, UTC_3h, sizeof(short)* 2);
    memcpy(Mzbk + *Nstr * 64 + 4*2, UTC_3h, sizeof(short)* 3);

    memcpy(Mzbk + *Nstr * 64 + 7*2, &M_SLI_p15[N4].par_m_sli_p.Coor_KA.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 11*2, &M_SLI_p15[N4].par_m_sli_p.Coor_KA.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 15*2, &M_SLI_p15[N4].par_m_sli_p.Coor_KA.Z,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 19*2, &M_SLI_p15[N4].par_m_sli_p.V_KA.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 23*2, &M_SLI_p15[N4].par_m_sli_p.V_KA.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 27*2, &M_SLI_p15[N4].par_m_sli_p.V_KA.Z,
           sizeof(float));
    *Nstr += 1;

    memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_p15[N4].par_m_sli_p.K[0], sizeof(float));

    memcpy(Mzbk + *Nstr * 64 + 13*2, &M_SLI_p15[N4].par_m_sli_p.K[4], sizeof(float));

    memcpy(Mzbk + *Nstr * 64 + 23*2, &M_SLI_p15[N4].par_m_sli_p.K[8], sizeof(float));
    *Nstr += 11;
}
void ZpM9(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[8]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID9[j], sizeof(short));
    *Nstr += Par_IK15->N[8];
}

void ZpM10(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[9]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID10[j], sizeof(short));
    *Nstr += Par_IK15->N[9];
}
void ZpM11(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[10]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID11[j], sizeof(short));
    *Nstr += Par_IK15->N[10];
}
void ZpM12(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[11]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID12[j], sizeof(short));
    *Nstr += Par_IK15->N[11];
}

void ZpM13(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
           sis_bao_v_t *SIS_M, unsigned char *Mzbk)
{
    int j, k;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];
    unsigned short b, b1;

    for (j = 0; j < Par_IK15->N[12]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID13[j], sizeof(short));

    p_sokr = 1;
    p_nach = 0;

    for (j = 0; j < SIS_M[i].Nsis; j++) {
        b = 0;
        b = (SIS_M[i].par_sis_v[j].Ns << 8) | SIS_M[i].par_sis_v[j].Nom_s;
        memcpy(Mzbk + (*Nstr + j) * 64 + 1*2, &b, sizeof(short));

        T_sev = SIS_M[i].par_sis_v[j].T_sev;
        TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
        memcpy(Mzbk + (*Nstr + j) * 64 + 2*2, UTC_3h, sizeof(short)* 2);

        for (k = 0; k < SIS_M[i].par_sis_v[j].Ns; k++) {
            b = SIS_M[i].par_sis_v[j].par_s[k].cl;
            b = b << 8;
            b1 = SIS_M[i].par_sis_v[j].par_s[k].t;
            b1 = b | b1;
            memcpy(Mzbk + (*Nstr + j) * 64 + (4 + 4*k)*2, &b1, sizeof(short));

            memcpy(Mzbk + (*Nstr + j) * 64 + (5 + 4*k)*2, &SIS_M[i].par_sis_v[j].par_s[k].dt, sizeof(short));

            b = SIS_M[i].par_sis_v[j].par_s[k].XX;
            b = b << 8;
            b1 = SIS_M[i].par_sis_v[j].par_s[k].YY;
            b1 = b | b1;
            memcpy(Mzbk + (*Nstr + j) * 64 + (6 + 4*k)*2, &b1, sizeof(short));
        }
    }
    *Nstr += Par_IK15->N[12];
}
void ZpM14(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[13]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID14[j], sizeof(short));
    *Nstr += Par_IK15->N[13];
}
void ZpM15(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[14]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID15[j], sizeof(short));
    *Nstr += Par_IK15->N[14];
}
void ZpM16(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    memcpy(Mzbk + *Nstr * 64, &Par_IK15->ID16, sizeof(short));
    *Nstr += Par_IK15->N[15];
}
void ZpM17(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    memcpy(Mzbk + *Nstr * 64, &Par_IK15->ID17, sizeof(short));
    *Nstr += Par_IK15->N[16];
}
void ZpM18(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    memcpy(Mzbk + *Nstr * 64, &Par_IK15->ID18, sizeof(short));
    *Nstr += Par_IK15->N[17];
}
void ZpM19(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    memcpy(Mzbk + *Nstr * 64, &Par_IK15->ID19, sizeof(short));
    *Nstr += Par_IK15->N[18];
}
void ZpM20(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[19]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID20[j], sizeof(short));
    *Nstr += Par_IK15->N[19];
}

void ZpM21(int *Nstr, CBK_i18_t *cbk_i18, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[20]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID21[j], sizeof(short));

	memcpy(Mzbk + *Nstr * 64 + sizeof(short), cbk_i18, sizeof(CBK_i18_t));

	*Nstr += Par_IK15->N[20];

}

void ZpM22(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
           MChI_t *MChI, unsigned char *Mzbk)
{
    int j, N4;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];

    for (j = 0; j < Par_IK15->N[21]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID22[j], sizeof(short));
    N4 = Par_inter->par_s[i].N4;
    p_sokr = 1;
    p_nach = 0;

    T_sev = MChI[N4].T_sev;
    TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
    memcpy(Mzbk + *Nstr * 64 + 1*2, UTC_3h, sizeof(short)* Nsl);

    //2_2
    memcpy(Mzbk + *Nstr * 64 + 3*2, &MChI[N4].Coor_KA.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 7*2, &MChI[N4].Coor_KA.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 11*2, &MChI[N4].Coor_KA.Z,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 15*2, &MChI[N4].Coor_VKA.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 19*2, &MChI[N4].Coor_VKA.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 23*2, &MChI[N4].Coor_VKA.Z,
           sizeof(float));
    *Nstr += 1;
    //2_3
    memcpy(Mzbk + *Nstr * 64 + 1*2, &MChI[N4].sm,
           sizeof(double));
    memcpy(Mzbk + *Nstr * 64 + 5*2, &MChI[N4].Coor_S.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 9*2, &MChI[N4].Coor_S.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 13*2, &MChI[N4].Coor_S.Z,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 17*2, &MChI[N4].Coor_M.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 21*2, &MChI[N4].Coor_M.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 25*2, &MChI[N4].Coor_M.Z,
           sizeof(float));
    *Nstr += 1;
    //2_4
    memcpy(Mzbk + *Nstr * 64 + 1*2, &MChI[N4].M[0],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 5*2, &MChI[N4].M[1],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 9*2, &MChI[N4].M[2],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 13*2, &MChI[N4].M[3],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 17*2, &MChI[N4].M[4],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 21*2, &MChI[N4].M[5],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 25*2, &MChI[N4].M[6],
           sizeof(float));
    *Nstr += 1;
    //2_5
    memcpy(Mzbk + *Nstr * 64 + 1*2, &MChI[N4].M[7],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 5*2, &MChI[N4].M[8],
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 9*2, &MChI[N4].Coor_Om.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 13*2, &MChI[N4].Coor_Om.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 17*2, &MChI[N4].Coor_Om.Z,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 21*2, &MChI[N4].PSR,
           sizeof(int));
    memcpy(Mzbk + *Nstr * 64 + 23*2, &MChI[N4].Psi_Y,
           sizeof(double));
    memcpy(Mzbk + *Nstr * 64 + 27*2, &MChI[N4].Psi_Z,
           sizeof(double));
    *Nstr += 1;
    //2_6
    memcpy(Mzbk + *Nstr * 64 + 1*2, &MChI[N4].PUupk,
           sizeof(int));
    memcpy(Mzbk + *Nstr * 64 + 3*2, &MChI[N4].iFR,
           sizeof(int));
    memcpy(Mzbk + *Nstr * 64 + 5*2, &MChI[N4].jFR,
           sizeof(int));
    memcpy(Mzbk + *Nstr * 64 + 7*2, &MChI[N4].PFupk,
           sizeof(int));
    memcpy(Mzbk + *Nstr * 64 + 9*2, &MChI[N4].Coor_Sigma.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 11*2, &MChI[N4].Coor_Sigma.Y,
           sizeof(int));
    memcpy(Mzbk + *Nstr * 64 + 13*2, &MChI[N4].Coor_Sigma.Z,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 15*2, &MChI[N4].PR,
           sizeof(int));

    *Nstr += 22;
}

void ZpM23(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[22]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID23[j], sizeof(short));
    *Nstr += Par_IK15->N[22];
}

void ZpM24(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[23]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID24[j], sizeof(short));
    *Nstr += Par_IK15->N[23];
}

void ZpM25(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int j;
    for (j = 0; j < Par_IK15->N[24]; j++)
        memcpy(Mzbk + *Nstr * 64 + j * 64, &Par_IK15->ID25[j], sizeof(short));
    *Nstr += Par_IK15->N[24];
}

void ZpZBK(CBK_i18_t *cbk_i18, sis_bao_v_t *SIS_M, buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15,
           m_sli_or15_t *M_SLI_or15, MChI_t *MChI, OK_t *OK, par_inter_t *Par_inter,
           par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int i, j_or = 0, ms, Nstr;

    for (i = 0; i < Par_inter->N_inter; i++) {
		Nstr = Par_inter->par_s[i].Nstr_int - Par_inter->dlt;
        for (ms = 0; ms < 25; ms++)
            if (Par_inter->par_s[i].p_pr[ms] == 1) {
                switch (ms) {
                case 0:
                    ZpM1(i, &Nstr, Par_inter, Par_IK15, Mzbk);
                    break;
                case 1:
                    ZpM2(&Nstr, Par_IK15, Mzbk);
                    break;
                case 2:
                    ZpM3(i, &Nstr, Par_inter, Par_IK15, OK, Mzbk);
                    break;
                case 3:
                    ZpM4(&Nstr, Par_IK15, Mzbk);
                    break;
                case 4:
                    ZpM5(&Nstr, Par_IK15, Mzbk);
                    break;
                case 5:
                    ZpM6(&Nstr, Par_IK15, Mzbk);
                    break;
                case 6:
                    if (j_or < Nb2or_max) {
                        ZpM7(&Nstr, Par_inter, Par_IK15, &M_SLI_or15[j_or], Mzbk);
                        j_or++;
                    }
                    break;
                case 7:
                    ZpM8(i, &Nstr, Par_inter, Par_IK15, M_SLI_p15, Mzbk);
                    break;
                case 8:
                    ZpM9(&Nstr, Par_IK15, Mzbk);
                    break;
                case 9:
                    ZpM10(&Nstr, Par_IK15, Mzbk);
                    break;
                case 10:
                    ZpM11(&Nstr, Par_IK15, Mzbk);
                    break;
                case 11:
                    ZpM12(&Nstr, Par_IK15, Mzbk);
                    break;
                case 12:
                    ZpM13(i, &Nstr, Par_inter, Par_IK15, SIS_M, Mzbk);
                    break;
                case 13:
                    ZpM14(&Nstr, Par_IK15, Mzbk);
                    break;
                case 14:
                    ZpM15(&Nstr, Par_IK15, Mzbk);
                    break;
                case 15:
                    ZpM16(&Nstr, Par_IK15, Mzbk);
                    break;
                case 16:
                    ZpM17(&Nstr, Par_IK15, Mzbk);
                    break;
                case 17:
                    ZpM18(&Nstr, Par_IK15, Mzbk);
                    break;
                case 18:
                    ZpM19(&Nstr, Par_IK15, Mzbk);
                    break;
                case 19:
                    ZpM20(&Nstr, Par_IK15, Mzbk);
                    break;
                case 20:
                    ZpM21(&Nstr, cbk_i18, Par_IK15, Mzbk);
                    break;
                case 21:
                    ZpM22(i, &Nstr, Par_inter, Par_IK15, MChI, Mzbk);
                    break;
                case 22:
                    ZpM23(&Nstr, Par_IK15, Mzbk);
                    break;
                case 23:
                    ZpM24(&Nstr, Par_IK15, Mzbk);
                    break;
                case 24:
                    ZpM25(&Nstr, Par_IK15, Mzbk);
                    break;
                default :
                    break;
                }
            }
    }
}

void FormM_VIX(sd_o1_t *SD1, unsigned char *kadr_IK15, unsigned char *Buf_M_VIX,
               par_IK15_t *Par_IK15, M_VIX_t *M_VIX)
{
    int i;

    if (!(SD1->N_m_vix < N_m_vix_max)) {

        for (i = 0; i < Par_IK15->Sm_vix; i++)        //zapis' strok M_VIX v IK15
            memcpy(kadr_IK15 + Par_IK15->B * (i + 1) + Par_IK15->Bnach_si,
                   Buf_M_VIX + i * Par_IK15->Bsi, Par_IK15->Bsi);

        memcpy(Buf_M_VIX, Buf_M_VIX + sizeof(M_VIX_t) , sizeof(M_VIX_t) * (N_m_vix_max - 1));

        SD1->N_m_vix--;
    }
    memcpy(Buf_M_VIX + SD1->N_m_vix * sizeof (M_VIX_t), M_VIX, sizeof(M_VIX_t));

    SD1->N_m_vix++;

}

void FormMChI(buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, buf_sli_sm15_t *M_SLI_sm15,
              buf_sli_p_t *M_SLI_p15, MChI_t *MChI)
{
    int j;

    for (j = 0; j < Par_inter->N4s; j++) {
        memcpy(&MChI[j].T_sev, &M_SLI_p15[j].par_m_sli_p.T_sev, sizeof(T_sev_t));
        MChI[j].Coor_KA = M_SLI_p15[j].par_m_sli_p.Coor_KA;  //
        MChI[j].Coor_VKA = M_SLI_p15[j].par_m_sli_p.V_KA;    //
        MChI[j].sm = M_SLI_p15[j].par_m_sli_p.S0;
        MChI[j].Coor_S = M_SLI_sm15[j].par_m_sli_sm.Coor_S;
        MChI[j].Coor_M = M_SLI_sm15[j].par_m_sli_sm.Coor_M;
        MChI[j].Coor_Om = M_SLI_p15[j].par_m_sli_p.Omega_KA;
        memcpy(&MChI[j].M, &M_SLI_p15[j].par_m_sli_p.M, sizeof(float) * 9);
        MChI[j].PSR = 0;
        MChI[j].PUupk = 0;

		MChI[j].Psi_Y = buf_upr_UPK->psi_Y;
        MChI[j].Psi_Z = buf_upr_UPK->psi_Z;

		MChI[j].iFR = buf_upr_UPK->y_ug_f;
		MChI[j].jFR = buf_upr_UPK->x_ug_f;

        MChI[j].PFupk = 0;
        MChI[j].Coor_Sigma = M_SLI_p15[j].par_m_sli_p.sko_KA;
        MChI[j].PR = M_SLI_p15[j].par_m_sli_p.P_ASN;
    }
}

void FormOK(sd_o1_t *SD1, buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, OK_t *OK)
{
    int j;

    for (j = 0; j < Par_inter->N4s; j++) {
        OK[j].p_ik15 = 1;
		OK[j].spk_on = OK[j].upk_on = 1;
		OK[j].fkp4_on = buf_upr_UPK->rastrUPK;

		OK[j].p_szk_op = buf_upr_UPK->sostSZK;
        OK[j].p_szk_cl = 1 - buf_upr_UPK->sostSZK;
        OK[j].p_test_table = 0;
		OK[j].spn_on = buf_upr_UPK->SPN_UPK;

        OK[j].p_per2 = 0;
        OK[j].p_per1 = 0;
        OK[j].z_ug_per2 = 0;
        OK[j].z_ug_per1 = 0;

		OK[j].t_ug_per1 = buf_upr_UPK->psiY;
		OK[j].t_ug_per2 = buf_upr_UPK->psiZ;
    }

}

void FormM_SLI_or(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                  m_sli_or15_t *M_SLI_or15)
{
	m_sli_or_t *M_SLI_or = b2sli->M_SLI_or;
    int i;

//	M_SLI_or15->ts = kds2000(&M_SLI_or->T_sev);
	//memcpy(&M_SLI_or15->T_sev,&M_SLI_or->T_sev,sizeof(T_sev_t));
	for (i=0; i < Par_inter->N_inter; i++)
		Par_inter->par_s[i].p_pr[6] = 0;

	for(i=0; i < b2sli->nz_or; i++)
	{
		M_SLI_or15->tk = Tk;
		M_SLI_or15->ts = kds2000(&M_SLI_or[i].T_sev);
		memcpy(&M_SLI_or15[i].T_sev,&M_SLI_or[i].T_sev,sizeof(T_sev_t));
		memcpy(&M_SLI_or15[i].par_or,&M_SLI_or[i].par_or,sizeof(par_or_t) * Npar_or);
		Par_inter->par_s[i].p_pr[6] = 1;

	}


}

double p_ts0 = 0.0, p_ts;


void FormM_SLI_p_sm(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                    buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15)
{
	m_sli_p_t *M_SLI_p = b2sli->M_SLI_p;
	m_sli_sm_t *M_SLI_sm = b2sli->M_SLI_sm;

	int i;

	for(i = 0; i < b2sli->nz_p; i++)
	{
		Par_inter->par_s[Par_inter->N1_4[i]].p_pr[1] = 0;

		M_SLI_p15[i].tk = Tk;
		M_SLI_p15[i].ts = kds2000(&M_SLI_p[i].T_sev);
        M_SLI_p15[i].par_m_sli_p = M_SLI_p[i];
        //----------- v stepen' 2
        M_SLI_p15[i].par_m_sli_p.K[0] = (float)pow(M_SLI_p[i].sko_KA.X,2);
        M_SLI_p15[i].par_m_sli_p.K[4] = (float)pow(M_SLI_p[i].sko_KA.Y,2);
        M_SLI_p15[i].par_m_sli_p.K[8] = (float)pow(M_SLI_p[i].sko_KA.Z,2);
        //-----------

        M_SLI_sm15[i].tk = Tk;
        M_SLI_sm15[i].ts = kds2000(&M_SLI_sm[i].T_sev);
        M_SLI_sm15[i].par_m_sli_sm.Coor_S = M_SLI_sm[i].Coor_S;
        M_SLI_sm15[i].par_m_sli_sm.Coor_M = M_SLI_sm[i].Coor_M;
        M_SLI_sm15[i].par_m_sli_sm.T_sev = M_SLI_sm[i].T_sev;

        Par_inter->par_s[Par_inter->N1_4[i]].p_pr[1] = 1;

      }
}

void FormSIS_M(sis_bao_v_t *SIS_BAO_V, sis_bao_v_t *SIS_M, par_inter_t *Par_inter)
{
    int i, j, m;
    int S;
    double ts[15];
    //sis_bao_v_t SIS_M[5];

    S = 0;
    for (j = 0; j < SIS_BAO_V->Nsis; j++)
        ts[j] = kds2000(&SIS_BAO_V->par_sis_v[j].T_sev);


    for (m = 0; m < Par_inter->N_inter; m++) {
        i = 0;
        if (Par_inter->par_s[m].p_pr[12] == 1)
            for (j = S; j < SIS_BAO_V->Nsis; j++) {
//                if (fabs(Par_inter->par_s[m].t_n - ts[j]) <= dT_k) {
                    SIS_M[m].par_sis_v[i] = SIS_BAO_V->par_sis_v[j];
                    i++;
                    if (i >= 3)
                        break;
//                }
            }
        SIS_M[m].Nsis = i;
        S += i;
        if (S >= SIS_BAO_V->Nsis)
            break;
    }   /* */
}

#ifdef _SLI_OR_1x9
int pr_1s[25] = {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int pr_4s[25] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
#else
int pr_1s[25] = {0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int pr_4s[25] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
#endif
double dtstr1 = (IK15_S - 1) / dT_k;

void FormPar_inter(sd_o1_t *SD1, b2sli_t *b2sli, sis_bao_v_t *SIS_BAO_V, par_inter_t *Par_inter)
{
	int t1s;



    memset(Par_inter, 0, sizeof(par_inter_t));
	//memset(&Par_inter_tek, 0, sizeof(par_inter_t));
//    t1s = DBL2INT(Tk);

	t1s = SD1->t0s;

	FormPar_interTek(SD1->T0, t1s, SD1->Tk, Par_inter, &SD1->t0s); //формирование пар интера по времени кадра

	FormZipSIS(SIS_BAO_V, Par_inter); //Формирование признака запаковки SIS

	if (b2sli->nz_or && b2sli->nz_p)
		FormSecInter(SD1->Tk, Par_inter, b2sli); //формирование пар интера по времени привязки служебной информации


	FormDelta(Par_inter); //проверка выхода за границы и расчет дельты выхода

	CheckNStr(Par_inter); // проверка корректности номеров строк

	/*if(Par_inter->N_inter != 0)
		SD1->t0s = Par_inter->par_s[Par_inter->N_inter - 1].t_k;
	else
		SD1->t0s = Par_inter->par_s[0].t_k;*/

	//saveb2sli(SD1->Nk, b2sli, "b2sli");
}

void FormPar_interTek(int T0, int t1s, double Tk, par_inter_t *Par_inter, int *t0s){

	int i, dtsm;

	if(t1s == 0)
		return;

	Par_inter->N_inter = DBL2INT(Tk + dT_k - t1s); /* 4 или 5 */


	Par_inter->N4s = 0;

	 for (i = 0; i < Par_inter->N_inter; i++) {

        dtsm = t1s + i + 1 - T0;
        Par_inter->par_s[i].p_tip = 0;
        Par_inter->par_s[i].N4 = 0;

        if ( DBL2INT (dtsm / 4) * 4 == dtsm) {
            Par_inter->par_s[i].p_tip = 1;
            Par_inter->par_s[i].N4 = Par_inter->N4s;
            Par_inter->N1_4[Par_inter->N4s] = i;
            Par_inter->N4s++;
        }

		Par_inter->par_s[i].t_n = t1s + i;
		Par_inter->par_s[i].t_k = t1s + i + 1;

        if (Par_inter->par_s[i].p_tip == 0)
					memcpy(Par_inter->par_s[i].p_pr,pr_1s,sizeof(int)*25);

		     // for (j = 0; j < 25; j++)
             //   Par_inter->par_s[i].p_pr[j] = pr_1s[j];
        else
		{
			memcpy(Par_inter->par_s[i].p_pr,pr_4s,sizeof(int)*25);
			Par_inter->par_s[i].t_n = Par_inter->par_s[i].t_k - 4;


		}
            //for (j = 0; j < 25; j++)
             //   Par_inter->par_s[i].p_pr[j] = pr_4s[j];


        //  if(SIS_BAO_V->Nsis != 0)

        //if (Par_inter->par_s[i].p_tip == 1)
          //  Par_inter->par_s[i].t_n = Par_inter->par_s[i].t_k - 4;


			Par_inter->par_s[i].Nstr_int = DBL2INT((Par_inter->par_s[i].t_k- Tk) * dtstr1);



    } //i
	 if(Par_inter->N_inter != 0)
		*t0s = Par_inter->par_s[Par_inter->N_inter - 1].t_k;
	else
		*t0s = Par_inter->par_s[0].t_k;


}
#else
void PrintOK(par_inter_t *Par_inter, OK_t *OK);
void PrintPar_inter(par_inter_t *Par_inter);
void PrintSIS_M(par_inter_t *Par_inter, sis_bao_v_t *SIS_M);
void PrintMChI(par_inter_t *Par_inter, MChI_f_t *MChI);
void PrintMSLI_sm_p(par_inter_t *Par_inter, buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15);
void PrintMSLI_or(par_inter_t *Par_inter, m_sli_or15_t *M_SLI_or15);

void FormM_VIX(sd_o1_t *SD1, unsigned char *kadr_IK15, unsigned char *Buf_M_VIX,
               par_IK15_t *Par_IK15, M_VIX_t *M_VIX);
void FormPar_inter(sd_o1_t *SD1, b2sli_t *b2sli, sis_bao_v_t *SIS_BAO_V, par_inter_t *Par_inter);
void FormSIS_M(sis_bao_v_t *SIS_BAO_V, sis_bao_v_t *SIS_M, par_inter_t *Par_inter);

void FormM_SLI_p_sm(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                    buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15);
void FormM_SLI_or(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                  m_sli_or15_t *M_SLI_or15);
void FormOK(sd_o1_t *SD1, buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, OK_t *OK);
void FormMChI(buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, buf_sli_sm15_t *M_SLI_sm15,
              buf_sli_p_t *M_SLI_p15, MChI_f_t *MChI);
void ZpZBK(CBK_i10_t *cbk_i10, CBK_i18_t *cbk_i18, sis_bao_v_t *SIS_M, buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15,
           m_sli_or15_t *, MChI_f_t *MChI, OK_t *OK, par_inter_t *Par_inter,
           par_IK15_t *Par_IK15, unsigned char *Mzbk);
void ZpM1(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15, unsigned char *Mzbk);
void ZpM2(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk);
void TsevToUTC(unsigned short *UTC_3h, int p_sokr, int p_nach, int *Nsl, T_sev_t T_sev);
int mod_Namb(int x, int y);
void E_OBR_M_03_01(buf_sli_t *BUF_SLI, double t,
                   int *n_ich_p, int *n_ich_sm, int *n_ich_or);
void SKD2000(int Nsut, double tsut, T_sev_t *D);
void Str_93(par_BSI_t *Par_szhat, par_IK15_t *Par_IK15,
            unsigned char *kadr_IK15);

void FormPar_interTek(int T0, int t1s, double Tk, par_inter_t *Par_inter, int *t0s);
void FormSecInter(double Tk, par_inter_t *Par_inter, b2sli_t *b2sli);
void CheckNStr(par_inter_t *Par_inter);
void FormDelta(par_inter_t *Par_inter);
void FormZipSIS(sis_bao_v_t *SIS_BAO_V, par_inter_t *Par_inter);
void Form_parBSI(MRZ_t *MRZ, Buf_zna4_sob_t *Buf_zna4_sob, par_BSI_t *par_szhat);
void Proc_perest_byte(int n1, int n2, unsigned char *kadr_IK15);

void 
PrintSIS_BAO_V_O1(sis_bao_v_t *SIS_M);
void
print_Buf_sli_or_t(b2sli_t *b2sli, sd_o1_t *SD1);
void 
print_Buf_sli_p_t(b2sli_t *b2sli, sd_o1_t *SD1);

//******************************************************************************
void
Zap_ID(int *Nstr, int Nid, par_IK15_t *Par_IK15, unsigned char *Mzbk){
	int j;
	unsigned short b, b1 = 0;
	unsigned short AB = 3, pAB = 5;//для примера M3

	b = 0;
	b = Par_IK15->par_ID[Nid].ID_0 << 8;

    for (j = 0; j < Par_IK15->par_ID[Nid].N; j++){
		b1 = (j + 1)  | b;
        memcpy(Mzbk + *Nstr * 64 + j * 64, &b1, sizeof(short));
	}
	//if(Nid == 2){//M3
	//	b = pAB << 6;
	//	b1 = AB << 10  | b;
 //       memcpy(Mzbk + *Nstr * 64 + 0 * 64 + 1, &b1, sizeof(short));
 //       memcpy(Mzbk + *Nstr * 64 + 1 * 64 + 1, &AB, sizeof(short));
 //       memcpy(Mzbk + *Nstr * 64 + 2 * 64 + 1, &AB, sizeof(short));
	//	b = pAB << 6;
	//	b1 = AB << 10  | b;
 //       memcpy(Mzbk + *Nstr * 64 + 3 * 64 + 1, &b1, sizeof(short));
	//	b = pAB << 6;
	//	b1 = AB << 10  | b;
 //       memcpy(Mzbk + *Nstr * 64 + 4 * 64 + 1, &b1, sizeof(short));
	//}
}
void F_IK15(sd_o1_t *SD1, par_com_t *Par_com, par_com_t *Par_com1,
    short *X, short *X1, b2sli_t *b2sli, par_IK15_t *Par_IK15, M_VIX_t *M_VIX,
    unsigned char *Buf_M_VIX, unsigned char *Mzbk, unsigned char *kadr_IK15,
    sis_bao_v_t *SIS_BAO_V, buf_upr_UPK_t *buf_upr_UPK, CBK_i10_t *cbk_i10, CBK_i18_t *cbk_i18, char *Rab)
{
    int i = 0;
	Buf_zna4_sob_t *Buf_zna4_sob = (Buf_zna4_sob_t *)M_VIX->Buf_zna4_sob;
    par_inter_t *Par_inter;
    MChI_f_t *MChI;
    OK_t *OK;
    sis_bao_v_t *SIS_M;
    buf_sli_p_t *M_SLI_p15;
    buf_sli_sm15_t *M_SLI_sm15;
    m_sli_or15_t *M_SLI_or15;
    par_BSI_t *Par_szhat;
    unsigned int Rab_len = 0;
    FILE *f1;

    if (SD1->p_bx_IK15 == 0) {
        SD1->T0 = DBL2INT(SD1->Tk);
        SD1->t0s = SD1->T0;
        memset(Buf_M_VIX, 0, sizeof (M_VIX_t) * N_m_vix_max);
        memset(Mzbk, 0, SZOF_Mzbk * 2);
        SD1->p_bx_IK15 = 1;
		if(SD1->fout_ctrl.OUT_PO)
			Print_upr_UPK(SD1->Nk, &SD1->buf_upr_UPK, 1);

//        f1 = fopen("prom_ik15.txt", "w");
//        fclose(f1);
    }
//    f1 = fopen("prom_ik15.txt", "a+");
//    fprintf(f1, "\n*Nk=%d\tTk=%f\tT0=%d*\n", SD1->Nk, SD1->Tk, SD1->T0);
//    fclose(f1);

    memset(kadr_IK15, 0, Par_IK15->B * Par_IK15->S);

    RABALLOC_0(Par_szhat, par_BSI_t, 1);

    Form_parBSI(&SD1->MRZ, Buf_zna4_sob, Par_szhat);

	if((Par_szhat->Rezh != A1_bsi) && (Par_szhat->Rezh != A2_bsi) &&
            (Par_szhat->Rezh != A4_bsi)) {
        printf("Par_szhat->Rezh (%d) != A1_bsi, A2_bsi, A4_bsi\n", Par_szhat->Rezh);
		SD1->p_sb_szhat = 1;
		return;
	}

    UPR_szhat(SD1, &Par_com->par_kadr, &Par_com1->par_kadr, Par_IK15,
        Par_szhat, X, X1, kadr_IK15, Rab + Rab_len);

    RABALLOC_0(Par_inter, par_inter_t, 1);
    RABALLOC_0(MChI, MChI_f_t, 2);
    RABALLOC_0(OK, OK_t, 2);
    RABALLOC_0(SIS_M, sis_bao_v_t, 5);
    RABALLOC_0(M_SLI_p15, buf_sli_p_t, Nb2p_max);
    RABALLOC_0(M_SLI_sm15, buf_sli_sm15_t, Nb2sm_max);
    RABALLOC_0(M_SLI_or15, m_sli_or15_t, Nb2or_max);

    //************** M_VIX *******************

    /* Временно запись M_VIX перед записью Par_szhat,
       т.к они размещены в пересекающихся областях ИК-15 */
    Proc_perest_byte(0, sizeof(M_VIX_t), (unsigned char*)M_VIX);

	FormM_VIX(SD1, kadr_IK15, Buf_M_VIX, Par_IK15, M_VIX);
    Str_93(Par_szhat, Par_IK15, kadr_IK15);

  if (!SD1->flagIK15) {
    /* При работе по фильму ИК-15 Mzbk не обновляется */

    FormPar_inter(SD1, b2sli, SIS_BAO_V, Par_inter);
	//  PrintPar_inter(Par_inter);
	FormSIS_M(SIS_BAO_V, SIS_M, Par_inter);
    if(SIS_BAO_V->Nsis !=0)
      PrintSIS_M(Par_inter, SIS_M);
	FormM_SLI_p_sm(SD1->Tk, b2sli, Par_inter, M_SLI_sm15, M_SLI_p15);
    //  PrintMSLI_sm_p(Par_inter, M_SLI_sm15, M_SLI_p15);
    FormM_SLI_or(SD1->Tk, b2sli, Par_inter, M_SLI_or15);

    FormOK(SD1, buf_upr_UPK, Par_inter, OK);
      PrintOK(Par_inter, OK);
    FormMChI(buf_upr_UPK, Par_inter, M_SLI_sm15, M_SLI_p15, MChI);
      PrintMChI(Par_inter, MChI);

    //****************Zapis' v Mzbk**************
    ZpZBK(cbk_i10, cbk_i18, SIS_M, M_SLI_sm15, M_SLI_p15, M_SLI_or15, MChI, OK, Par_inter, Par_IK15, Mzbk);
	Proc_perest_byte(0, Par_IK15->Szbk * Par_IK15->Bzbk, Mzbk);
  }
  
  

  for (i = 0; i < Par_IK15->Szbk; i++)        //zapis' strok Mzbk v IK15
        memcpy(kadr_IK15 + Par_IK15->B * (i + 1) + Par_IK15->Bnach_zbk,
               Mzbk + i*Par_IK15->Bzbk, Par_IK15->Bzbk);

		//	if ((f1 = fopen("kkk_01", "wb")) != NULL) {
		//	fwrite(Mzbk, sizeof(char), Par_IK15->Szbk * Par_IK15->Bzbk, f1);
		//	fclose(f1);
		//}
  if (!SD1->flagIK15) {
    //*************** Podtyanut' Mzbk *****************
    memcpy(Mzbk, Mzbk + Par_IK15->Szbk * Par_IK15->Bzbk, Par_IK15->Szbk * Par_IK15->Bzbk);
    memset(Mzbk + Par_IK15->Szbk * Par_IK15->Bzbk, 0, Par_IK15->Szbk * Par_IK15->Bzbk * sizeof (unsigned char));
  }

    //****************Zapis' v str 93 tk**************
    memcpy(kadr_IK15 + Par_IK15->B * 92 + IK15_PAR93_SPK_TK_BEG, &SD1->Tk, sizeof(double));
    memcpy(kadr_IK15 + Par_IK15->B * 92 + IK15_PAR93_UPK_TK_BEG, &SD1->Tk, sizeof(double));
    // Запись времени кадра в начало кадра
    memcpy(kadr_IK15, &SD1->Tk, sizeof(double));

//	Proc_perest_byte(Par_IK15->Bnach_zbk, Par_IK15->Szbk * Par_IK15->Bzbk, kadr_IK15);

	print_Buf_sli_or_t(b2sli, SD1);
    
	print_Buf_sli_p_t(b2sli, SD1);
	if(SD1->fout_ctrl.OUT_PO)
	{
		Print_upr_UPK(SD1->Nk, buf_upr_UPK, 0);
	
		PrintSIS_BAO_V_O1(SIS_BAO_V);
	}
}

void TsevToUTC(unsigned short *UTC_3h, int p_sokr, int p_nach,
               int *Nsl, T_sev_t T_sev)
{

    unsigned short g_nach[2] = {2000, 1990}, s_p, ms;

    UTC_3h[0] = ((T_sev.Y - g_nach[p_nach]) << 10) | (T_sev.M << 6) |
                (T_sev.D << 1) | (T_sev.h >> 4);
    s_p = DBL2INT(T_sev.s);
    UTC_3h[1] = (T_sev.h << 12) | (T_sev.m << 6) | s_p;
    *Nsl = 2;
    if (p_sokr != 1) {
        ms = DBL2INT((T_sev.s - s_p) * 1000 + 0.5);
        UTC_3h[2] = ms;
        *Nsl = 3;
    }
}

void ZpM1(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          unsigned char *Mzbk)
{
    int j, d;//ИД = 1.1 - 1.2
    double s;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];
	int Nid = 1;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);

    d = DBL2INT(Par_inter->par_s[i].t_k / Nss);
    s = Par_inter->par_s[i].t_k - d * Nss;

    SKD2000(d, s, &T_sev);
    p_sokr = 1;
    p_nach = 0;
    TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
    memcpy(Mzbk + *Nstr * 64 + 2, UTC_3h, sizeof(short)* Nsl);
	*Nstr += Par_IK15->par_ID[0].N;
}

void ZpM2(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{    //сделано
	//ИД = 2.0
	int Nid = 2;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
    *Nstr += Par_IK15->par_ID[1].N;
}
void ZpM3(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{    //сделано
	//ИД = 3.0 - 3.6
	int Nid = 3;
	unsigned short b, b1;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
	//сформировать и расписать второе слово идентификатора

    *Nstr += Par_IK15->par_ID[2].N;
}
void ZpM4(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          OK_t *OK, unsigned char *Mzbk)
{//сделано
    int j;
    unsigned short b, b1;
//ИД = 4.1 - 4.8
	int Nid = 4;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);

    b = 0;//Nstr = 0
    b = OK->p_ik15 << 2 | OK->p_ik8 << 3 | OK->p_VTF << 4;
    memcpy(Mzbk + *Nstr * 64 + 12*2, &b, sizeof(short));
    (*Nstr)++;
	b = 0;//Nstr = 1
    b = OK->pi_15 | OK->pi_8 << 1 | OK->pi_VTF << 2;
    memcpy(Mzbk + *Nstr * 64 + 14*2, &b, sizeof(short));
    (*Nstr)++;
	b = 0;//Nstr = 2
    b = OK->p_bao_v << 15;
    memcpy(Mzbk + *Nstr * 64 + 20*2, &b, sizeof(short));
    *Nstr += 2;
    b = 0;//Nstr = 4
    b = OK->spk_on << 15;
    memcpy(Mzbk + *Nstr * 64 + 17*2, &b, sizeof(short));
    b = 0;
    b = (OK->upk_on << 15) | (OK->fkp4_on << 13);
    memcpy(Mzbk + *Nstr * 64 + 24*2, &b, sizeof(short));
    (*Nstr)++;
    b = 0;//Nstr = 5
    memcpy(Mzbk + *Nstr * 64 + 4*2, &OK->t_ug_per1, sizeof(short));
    memcpy(Mzbk + *Nstr * 64 + 5*2, &OK->t_ug_per2, sizeof(short));
    b = (OK->p_szk_op << 6) | (OK->p_szk_cl << 7);
    memcpy(Mzbk + *Nstr * 64 + 7*2, &b, sizeof(short));
    b = 0;
	b = (OK->p_per2 << 5) | (OK->p_per1 << 4) | (OK->spn_on << 1);
    memcpy(Mzbk + *Nstr * 64 + 8*2, &b, sizeof(short));
    *Nstr += 3;
}

void ZpM5(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{  //сделано
//ИД = 5.1
	int Nid = 5;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
    *Nstr += Par_IK15->par_ID[4].N;
}

void ZpM6(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{  //сделано
//ИД = 6.1 - 6.21
	int Nid = 6;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[5].N;
}


void ZpM7(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{ //сделано
//ИД = 7.1
	int Nid = 7;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
    *Nstr += Par_IK15->par_ID[6].N;
}

void ZpM8(int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          m_sli_or15_t *M_SLI_or15, unsigned char *Mzbk)
{ //сделано БКУ УКП
	//ИД = 8.1 - 8.9
    int j;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3], b;
    unsigned char k[4];
	unsigned short b1;
	int Nid = 8;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);

    p_sokr = 0;
    p_nach = 0;
	b = 0;

        T_sev = M_SLI_or15->T_sev;
        TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
        memcpy(Mzbk + *Nstr * 64 + 2*2, UTC_3h, sizeof(short)* Nsl);
        //1_3
        memcpy(Mzbk + *Nstr * 64 + 5*2, &M_SLI_or15->par_or[0].M[0],
               sizeof(float)* 9);
        memcpy(Mzbk + *Nstr * 64 + 23*2, &M_SLI_or15->par_or[0].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;
        //1_4
//		b = M_SLI_or15->par_or[0].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 15*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 16*2, &M_SLI_or15->par_or[1].M[0],
               sizeof(float)* 8);
        *Nstr += 1;
        //1_5
        memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_or15->par_or[1].M[8],
               sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 3*2, &M_SLI_or15->par_or[1].Omega_KA,
               sizeof(float)* 3);

//    	b = M_SLI_or15->par_or[1].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 26*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 27*2, &M_SLI_or15->par_or[2].M[0],
               sizeof(short)* 5);
        *Nstr += 1;
        //1_6
        memcpy(k, &M_SLI_or15->par_or[2].M[2], sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));
        memcpy(Mzbk + *Nstr * 64 + 2*2, &M_SLI_or15->par_or[2].M[3],
               sizeof(float)* 6);
        memcpy(Mzbk + *Nstr * 64 + 14*2, &M_SLI_or15->par_or[2].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;

        //1_7
//		b = M_SLI_or15->par_or[2].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 6*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 7*2, &M_SLI_or15->par_or[3].M[0],
               sizeof(float)* 9);
        memcpy(Mzbk + *Nstr * 64 + 25*2, &M_SLI_or15->par_or[3].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;

        //1_8
//		b = M_SLI_or15->par_or[3].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 17*2, &b, sizeof(short)); //-----------------

        memcpy(Mzbk + *Nstr * 64 + 18*2, &M_SLI_or15->par_or[4].M[0],
               sizeof(float)* 7);
        *Nstr += 1;

        //1_9
        memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_or15->par_or[4].M[7],
               sizeof(float)*2);
        memcpy(Mzbk + *Nstr * 64 + 5*2, &M_SLI_or15->par_or[4].Omega_KA,
               sizeof(float)* 3);
#ifdef _SLI_OR_1x9
        memcpy(Mzbk + *Nstr * 64 + 29*2, &M_SLI_or15->par_or[5].M[0],
               sizeof(short)* 3);
        *Nstr += 1;
        //1_10
        memcpy(k, &M_SLI_or15->par_or[5].M[1], sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));
        memcpy(Mzbk + *Nstr * 64 + 2*2, &M_SLI_or15->par_or[5].M[2],
               sizeof(float)* 7);
        memcpy(Mzbk + *Nstr * 64 + 16*2, &M_SLI_or15->par_or[5].Omega_KA,
               sizeof(float)* 3);
        *Nstr += 1;
        //1_11
        memcpy(Mzbk + *Nstr * 64 + 9*2, &M_SLI_or15->par_or[6].M[0],
               sizeof(float)* 9);
        memcpy(Mzbk + *Nstr * 64 + 27*2, &M_SLI_or15->par_or[6].Omega_KA,
               sizeof(short)* 5);
        *Nstr += 1;
        //1_12
        memcpy(k, &M_SLI_or15->par_or[6].Omega_KA.Z, sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));

        memcpy(Mzbk + *Nstr * 64 + 20*2, &M_SLI_or15->par_or[7].M[0],
               sizeof(float)* 6);
        *Nstr += 1;
        //1_13
        memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_or15->par_or[7].M[6],
               sizeof(float)*3);
        memcpy(Mzbk + *Nstr * 64 + 7*2, &M_SLI_or15->par_or[7].Omega_KA,
               sizeof(float)* 3);
        memcpy(Mzbk + *Nstr * 64 + 31*2, &M_SLI_or15->par_or[8].M[0],
               sizeof(short));
        *Nstr += 1;

        //1_14
        memcpy(k, &M_SLI_or15->par_or[8].M[0], sizeof(float));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2],
               sizeof(short));
        memcpy(Mzbk + *Nstr * 64 + 2*2, &M_SLI_or15->par_or[8].M[1],
               sizeof(float)*8);
        memcpy(Mzbk + *Nstr * 64 + 18*2, &M_SLI_or15->par_or[8].Omega_KA,
               sizeof(float)* 3);

 //       b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 28*2, &b, sizeof(short)); //-----------------
        *Nstr += 4;
#else
//		b = M_SLI_or15->par_or[4].p_ori << 15;
//        b = 0x8000;
        memcpy(Mzbk + *Nstr * 64 + 28*2, &b, sizeof(short)); //-----------------
        *Nstr += 3;
#endif
}

void ZpM9(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
          buf_sli_p_t *M_SLI_p15, unsigned char *Mzbk)
{//сделано ACH
	//ИД = 9.1 - 9.13
    int j, N4;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];
	unsigned short b, b1;
	int Nid = 9;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);

   // N4 = Par_inter->par_s[i].N4;
    p_sokr = 0;
    p_nach = 0;//2000 год

    T_sev = M_SLI_p15->par_m_sli_p.T_sev;
    TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
    *Nstr += 1;
    memcpy(Mzbk + *Nstr * 64 + 2*2, UTC_3h, sizeof(short)* 2);
    memcpy(Mzbk + *Nstr * 64 + 4*2, UTC_3h, sizeof(short)* 3);

    memcpy(Mzbk + *Nstr * 64 + 7*2, &M_SLI_p15->par_m_sli_p.Coor_KA.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 11*2, &M_SLI_p15->par_m_sli_p.Coor_KA.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 15*2, &M_SLI_p15->par_m_sli_p.Coor_KA.Z,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 19*2, &M_SLI_p15->par_m_sli_p.V_KA.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 23*2, &M_SLI_p15->par_m_sli_p.V_KA.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 27*2, &M_SLI_p15->par_m_sli_p.V_KA.Z,
           sizeof(float));
    *Nstr += 1;

    memcpy(Mzbk + *Nstr * 64 + 1*2, &M_SLI_p15->par_m_sli_p.K[0], sizeof(float));

    memcpy(Mzbk + *Nstr * 64 + 13*2, &M_SLI_p15->par_m_sli_p.K[4], sizeof(float));

    memcpy(Mzbk + *Nstr * 64 + 23*2, &M_SLI_p15->par_m_sli_p.K[8], sizeof(float));
    *Nstr += 11;
}
void ZpM10(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
	 //сделано
//ИД = 10.1 - 10.9
	int Nid = 10;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[9].N;
}

void ZpM11(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
	//сделано
//ИД = 11.1 - 11.137
	int Nid = 11;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[10].N;
}
void ZpM12(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{	//сделано
//ИД = 12.1 - 12.11
	int Nid = 12;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[11].N;
}
void ZpM13(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{	//сделано
//ИД = 13.1 - 13.4
	int Nid = 13;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[12].N;
}

void ZpM14(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
           sis_bao_v_t *SIS_M, unsigned char *Mzbk)
{//сделано
//ИД = 14.1 - 14.3
    int j, k;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];
    unsigned short b, b1;
	int Nid = 14;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);

    p_sokr = 1;
    p_nach = 0;

    for (j = 0; j < SIS_M[i].Nsis; j++) {
        b = 0;
        b = (SIS_M[i].par_sis_v[j].Ns << 8) | SIS_M[i].par_sis_v[j].Nom_s;
        memcpy(Mzbk + (*Nstr + j) * 64 + 1*2, &b, sizeof(short));

        T_sev = SIS_M[i].par_sis_v[j].T_sev;
        TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
        memcpy(Mzbk + (*Nstr + j) * 64 + 2*2, UTC_3h, sizeof(short)* 2);

        for (k = 0; k < SIS_M[i].par_sis_v[j].Ns; k++) {
            b = SIS_M[i].par_sis_v[j].par_s[k].cl;
            b = b << 8;
            b1 = SIS_M[i].par_sis_v[j].par_s[k].t;
            b1 = b | b1;
            memcpy(Mzbk + (*Nstr + j) * 64 + (4 + 4*k)*2, &b1, sizeof(short));

            memcpy(Mzbk + (*Nstr + j) * 64 + (5 + 4*k)*2, &SIS_M[i].par_sis_v[j].par_s[k].dt, sizeof(short));

            b = SIS_M[i].par_sis_v[j].par_s[k].XX;
            b = b << 8;
            b1 = SIS_M[i].par_sis_v[j].par_s[k].YY;
            b1 = b | b1;
            memcpy(Mzbk + (*Nstr + j) * 64 + (6 + 4*k)*2, &b1, sizeof(short));
        }
    }
   *Nstr += Par_IK15->par_ID[13].N;
}
void ZpM15(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
//сделано
//ИД = 15.1 - 15.15
	int Nid = 15;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[14].N;
}
void ZpM16(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
//сделано
//ИД = 16.1 - 16.2
	int Nid = 16;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[15].N;
}
void ZpM17(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{ //сделано
//ИД = 17.1
	int Nid = 17;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
    *Nstr += Par_IK15->par_ID[16].N;
}
void ZpM18(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{ //сделано
//ИД = 18.1
	int Nid = 18;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
    *Nstr += Par_IK15->par_ID[17].N;
}
void ZpM19(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{ //сделано
//ИД = 19.1
	int Nid = 19;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
    *Nstr += Par_IK15->par_ID[18].N;
}
void ZpM20(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{ //сделано
//ИД = 20.1
	int Nid = 20;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
    *Nstr += Par_IK15->par_ID[19].N;
}
void ZpM21(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
//сделано
//ИД = 21.1 - 21.10
	int Nid = 21;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[20].N;
}

void ZpM22(int *Nstr, CBK_i18_t *cbk_i18, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
	unsigned short b, b1;
//ИД = 22.1
	int Nid = 22;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
	memcpy(Mzbk + *Nstr * 64 + 1*2, cbk_i18, sizeof(CBK_i18_t));
    *Nstr += Par_IK15->par_ID[21].N;

}

void ZpM23(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15,
           MChI_f_t *MChI, unsigned char *Mzbk)
{//сделано
	//ИД = 23.1 - 23.16
    int j, N4;
    T_sev_t T_sev;
    int p_sokr, p_nach, Nsl;
    unsigned short UTC_3h[3];
	unsigned short b, b1;
	unsigned char k[8];
	double dd;

	int Nid = 23;
	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
//------------------------0 str
   // N4 = Par_inter->par_s[i].N4;
    p_sokr = 1;
    p_nach = 0;

    T_sev = MChI->T_sev;
    TsevToUTC(UTC_3h, p_sokr, p_nach, &Nsl, T_sev);
    memcpy(Mzbk + *Nstr * 64 + 3*2, &MChI->PRW, sizeof(short) * 2);
//	memcpy(Mzbk + *Nstr * 64 + 5*2, UTC_3h, sizeof(short)* Nsl);
	memcpy(Mzbk + *Nstr * 64 + 5*2, UTC_3h + 1, sizeof(short));
	memcpy(Mzbk + *Nstr * 64 + 6*2, UTC_3h, sizeof(short));
    //2_2
	dd = (double)MChI->Coor_KA.X;
    memcpy(Mzbk + *Nstr * 64 + 9*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_KA.Y;
    memcpy(Mzbk + *Nstr * 64 + 13*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_KA.Z;
    memcpy(Mzbk + *Nstr * 64 + 17*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_VKA.X;
    memcpy(Mzbk + *Nstr * 64 + 21*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_VKA.Y;
    memcpy(Mzbk + *Nstr * 64 + 25*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_VKA.Z;
    memcpy(Mzbk + *Nstr * 64 + 29*2, &dd, sizeof(char) * 6);
    *Nstr += 1;//------------------------1 str
    //2_3

	memcpy(k, &dd, sizeof(double));
    memcpy(Mzbk + *Nstr * 64 + 1*2, &k[6], sizeof(char) * 2);

    memcpy(Mzbk + *Nstr * 64 + 2*2, &MChI->sm, sizeof(double));
	dd = (double)MChI->Coor_S.X;
    memcpy(Mzbk + *Nstr * 64 + 6*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_S.Y;
    memcpy(Mzbk + *Nstr * 64 + 10*2, &dd,  sizeof(double));
	dd = (double)MChI->Coor_S.Z;
    memcpy(Mzbk + *Nstr * 64 + 14*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_M.X;
    memcpy(Mzbk + *Nstr * 64 + 30*2, &dd, sizeof(char) * 2);
	//------------------------ 2 str
    *Nstr += 1;
	memcpy(k, &dd, sizeof(double));
    memcpy(Mzbk + *Nstr * 64 + 1*2, &k[4], sizeof(char) * 4);
	dd = (double)MChI->Coor_M.Y;
    memcpy(Mzbk + *Nstr * 64 + 3*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_M.Z;
    memcpy(Mzbk + *Nstr * 64 + 7*2, &dd, sizeof(double));
 	dd = (double)MChI->M[0];   
    memcpy(Mzbk + *Nstr * 64 + 11*2, &dd, sizeof(double));
 	dd = (double)MChI->M[1]; 
    memcpy(Mzbk + *Nstr * 64 + 15*2, &dd, sizeof(double));
 	dd = (double)MChI->M[2];
    memcpy(Mzbk + *Nstr * 64 + 19*2, &dd, sizeof(double));
 	dd = (double)MChI->M[3];
    memcpy(Mzbk + *Nstr * 64 + 23*2, &dd, sizeof(double));
 	dd = (double)MChI->M[4];
    memcpy(Mzbk + *Nstr * 64 + 27*2, &dd, sizeof(double));
 	dd = (double)MChI->M[5];
    memcpy(Mzbk + *Nstr * 64 + 31*2, &dd, sizeof(char) * 2);
	//------------------------ 3 str
	*Nstr += 1;
	    memcpy(k, &dd, sizeof(double));
        memcpy(Mzbk + *Nstr * 64 + 1*2, &k[2], sizeof(char) * 6);
 	dd = (double)MChI->M[6];
    memcpy(Mzbk + *Nstr * 64 + 4*2, &dd, sizeof(double));
 	dd = (double)MChI->M[7];
    memcpy(Mzbk + *Nstr * 64 + 8*2, &dd, sizeof(double));
	dd = (double)MChI->M[8];
    memcpy(Mzbk + *Nstr * 64 + 12*2, &dd, sizeof(double));

    *Nstr += 3;
 	//------------------------ 6 str
	dd = (double)MChI->Coor_Om.X;
    memcpy(Mzbk + *Nstr * 64 + 15*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_Om.Y;
    memcpy(Mzbk + *Nstr * 64 + 19*2, &dd, sizeof(double));
	dd = (double)MChI->Coor_Om.Z;
    memcpy(Mzbk + *Nstr * 64 + 23*2, &dd, sizeof(double));
    *Nstr += 6;
 	//------------------------ 12 str
    memcpy(Mzbk + *Nstr * 64 + 5*2, &MChI->Psi_Y,
           sizeof(double));
    memcpy(Mzbk + *Nstr * 64 + 9*2, &MChI->Psi_Z,
           sizeof(double));
    memcpy(Mzbk + *Nstr * 64 + 13*2, &MChI->iFR,
           sizeof(short));
    memcpy(Mzbk + *Nstr * 64 + 14*2, &MChI->jFR,
           sizeof(short));
    *Nstr += 3;//------------------------ 15 str
 
    memcpy(Mzbk + *Nstr * 64 + 4*2, &MChI->Coor_Sigma.X,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 6*2, &MChI->Coor_Sigma.Y,
           sizeof(float));
    memcpy(Mzbk + *Nstr * 64 + 8*2, &MChI->Coor_Sigma.Z,
           sizeof(float));
	*Nstr += 1;
}

void ZpM24(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 24.1 - 24.35
	int Nid = 24;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[23].N;
}

void ZpM25(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 25.1 - 25.74
	int Nid = 25;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[24].N;
}

void ZpM26(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 26.1 - 26.10
	int Nid = 26;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[25].N;
}
void ZpM27(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 27.1 - 27.4
	int Nid = 27;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[26].N;

}	
void ZpM28(int *Nstr, CBK_i10_t *cbk_i10, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
	int j;
	unsigned char *p;
//ИД = 28.1 - 28.32
	int Nid = 28;
	p = cbk_i10;
	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
	for(j = 0; j < Par_IK15->par_ID[27].N; j++)
		memcpy(Mzbk + (*Nstr + j) * 64 + 1*2, p + j * 62, sizeof(short) * 31);
   *Nstr += Par_IK15->par_ID[27].N;

}
void ZpM29(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 29.1 - 29.8
	int Nid = 29;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[28].N;

}
void ZpM30(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 30.1 - 30.16
	int Nid = 30;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[29].N;
}
void ZpM31(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 31.1 - 31.16
	int Nid = 31;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[30].N;
}
void ZpM32(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 32.1 - 32.16
	int Nid = 32;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[31].N;
}
void ZpM33(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
//ИД = 33.1 - 33.16
	int Nid = 33;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk); 
   *Nstr += Par_IK15->par_ID[32].N;
}
void ZpM34(int *Nstr, par_IK15_t *Par_IK15, unsigned char *Mzbk)
{//сделано
	int j;
	unsigned short b, b1;
//ИД = 34.1 - 34.28
	int Nid = 34;

	Zap_ID(Nstr, Nid - 1, Par_IK15, Mzbk);
   *Nstr += Par_IK15->par_ID[33].N;

}


void Zap_Pak(int i, int *Nstr, par_inter_t *Par_inter, par_IK15_t *Par_IK15, unsigned char *Mzbk, unsigned char *Mzbk_buf, sost_pak_t *Sost_pak){

	int delta_pak=0;

	while(Sost_pak->K_str_dzap){
		if(*Nstr + dlt_str_pac > Sost_pak->Nstr_max_intvl)
			break;
			if(Sost_pak->i_pak == 0){
					ZpM1(i, Nstr, Par_inter, Par_IK15, Mzbk);
					Sost_pak->i_pak += Par_IK15->par_ID[0].N;
					Sost_pak->K_pak++;
					Sost_pak->p[0]++;
			}

					if(Sost_pak->K_str_dzap){//есть строки массива в буфере для текущего пакета
						if(Sost_pak->i_pak + Sost_pak->K_str_dzap >= dlt_str_pac){
							delta_pak = (dlt_str_pac - Sost_pak->i_pak);
							memcpy(Mzbk + *Nstr * 64, Mzbk_buf + Sost_pak->Nstr_n * 64, delta_pak * 64);

							Sost_pak->Nstr_n += delta_pak;
							Sost_pak->K_str_dzap -= delta_pak;

							*Nstr += (delta_pak + dlt_str_0);
							Sost_pak->i_pak = 0;
						}
						else{
							memcpy(Mzbk + *Nstr * 64, Mzbk_buf + Sost_pak->Nstr_n * 64, Sost_pak->K_str_dzap * 64);
							Sost_pak->i_pak += Sost_pak->K_str_dzap;
						
							*Nstr += Sost_pak->K_str_dzap;
							Sost_pak->Nstr_n = 0;
							Sost_pak->K_str_dzap = 0;
						}
					}

			
	}//end while
}

  
void ZpZBK(CBK_i10_t *cbk_i10, CBK_i18_t *cbk_i18,  sis_bao_v_t *SIS_M, buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15,
           m_sli_or15_t *M_SLI_or15, MChI_f_t *MChI, OK_t *OK, par_inter_t *Par_inter,
           par_IK15_t *Par_IK15, unsigned char *Mzbk)
{
    int i, j, j_or = 0, j_p = 0, j_mchi = 0, ms, Nstr, Nstr_buf;
	int Nstr_n, Nzap1, Nzap2, S_str_ID;
	int p_pr_tek[K_M];
	int p_com[K_M] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0};
//	int p_com[K_M] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	unsigned char Mzbk_buf[137 * 64];
	sost_pak_t Sost_pak;
	char name[256];
    FILE *f;

 	memset(Mzbk_buf, 0,  137 * 64);
 	memset(&Sost_pak, 0,  sizeof(sost_pak_t));

    for (i = 0; i < Par_inter->N_inter; i++) {
		if(Sost_pak.p_dzap == 0){
			Nstr = Par_inter->par_s[i].Nstr_int - Par_inter->dlt;
			if(Nstr - Sost_pak.Nstr_pred < dlt_str_0)//при переходе через секундный интервал
				Nstr += dlt_str_0;
			memcpy(p_pr_tek, &Par_inter->par_s[i].p_pr, sizeof(int) * K_M);
			Sost_pak.K_pak = 0;
			Sost_pak.i_pak = 0;
			memset(&Sost_pak.p, 0,  sizeof(int) * K_M);
		}
		else{//дозапись в секундный интервал
			/*i--;*/

			if(Sost_pak.K_str_dzap){
				Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
			}
			//memset(Mzbk_buf, 0,  137 * 64);
			memcpy(p_pr_tek, p_com, sizeof(int) * K_M);
		}

		Sost_pak.Nstr_max_intvl = (i < Par_inter->N_inter - 1)? Par_inter->par_s[i + 1].Nstr_int : Par_IK15->Szbk;

        for (ms = 0; ms < K_M; ms++){
			if(Nstr + dlt_str_pac >= Sost_pak.Nstr_max_intvl)
				break;
			if(Sost_pak.i_pak == 0){
					ZpM1(i, &Nstr, Par_inter, Par_IK15, Mzbk);
					Sost_pak.i_pak += Par_IK15->par_ID[0].N;
					Sost_pak.K_pak++;
					Sost_pak.p[ms]++;
			}

            if (p_pr_tek[ms] == 1) {
                switch (ms) {

                case 3:
					if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM4(i, &Nstr_buf, Par_inter, Par_IK15, OK, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM4(i, &Nstr, Par_inter, Par_IK15, OK, Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
					Sost_pak.p[ms]++;
                    break;
 
                case 7:	
					if (j_or < Nb2or_max) {
						if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM8(&Nstr_buf, Par_inter, Par_IK15, &M_SLI_or15[j_or], Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
						else{
							ZpM8(&Nstr, Par_inter, Par_IK15, &M_SLI_or15[j_or], Mzbk);
							Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
						}

					j_or++;
					}
					Sost_pak.p[ms]++;
                     break;
                case 8:
					if((j_p < Nb2p_max) && j_p < Par_inter->N4s)
					{
						if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
							{
								memset(Mzbk_buf, 0,  137 * 64);
								Nstr_buf = 0;
								ZpM9(i, &Nstr_buf, Par_inter, Par_IK15, &M_SLI_p15[j_p], Mzbk_buf);
								Sost_pak.Nstr_n = 0;
								Sost_pak.K_str_dzap = Nstr_buf;
								Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
							}
						else{
							ZpM9(i, &Nstr, Par_inter, Par_IK15, &M_SLI_p15[j_p], Mzbk);
							Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
						}
					j_p++;
					}
				
                    Sost_pak.p[ms]++;
                    break;
               case 9:
				   	if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM10(&Nstr_buf, Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM10(&Nstr, Par_IK15,  Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
                    Sost_pak.p[ms]++;
                    break;
                 case 10:
				   	if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM11(&Nstr_buf,  Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM11(&Nstr, Par_IK15,  Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
                   Sost_pak.p[ms]++;
                    break;

                case 13:
					if(SIS_M[i].Nsis != 0){
						if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
							{
								memset(Mzbk_buf, 0,  137 * 64);
								Nstr_buf = 0;
								ZpM14(i, &Nstr_buf,  Par_inter, Par_IK15, SIS_M, Mzbk_buf);
								Sost_pak.Nstr_n = 0;
								Sost_pak.K_str_dzap = Nstr_buf;
								Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
							}
						else{
							ZpM14(i, &Nstr, Par_inter, Par_IK15, SIS_M, Mzbk);
							Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
						}
						Sost_pak.p[ms]++;
					}
                    break;

                case 21:
					 if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM22(&Nstr_buf, cbk_i18, Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM22(&Nstr, cbk_i18, Par_IK15,  Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
                   Sost_pak.p[ms]++;
                    break;
                case 22:
					if((j_mchi < Nb2p_max) && j_mchi < Par_inter->N4s)
					{
					if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM23(i, &Nstr_buf,  Par_inter, Par_IK15, &MChI[j_mchi], Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM23(i, &Nstr, Par_inter, Par_IK15, &MChI[j_mchi], Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
					j_mchi++;
				   }

					Sost_pak.p[ms]++;
                    break;
               case 23:
				  

					if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM24(&Nstr_buf, Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM24(&Nstr, Par_IK15, Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
				   


                   Sost_pak.p[ms]++;
                    break;
                case 24:
					if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM25(&Nstr_buf, Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM25(&Nstr, Par_IK15, Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
                  Sost_pak.p[ms]++;
                    break;
				case 25:
					if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM26(&Nstr_buf, Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM26(&Nstr, Par_IK15, Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
                   Sost_pak.p[ms]++;
                    break;
                case 26:
					if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM27(&Nstr_buf, Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM27(&Nstr, Par_IK15, Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
                    Sost_pak.p[ms]++;
                    break;
 	               case 27:
					if(Sost_pak.i_pak + Par_IK15->par_ID[ms].N >= dlt_str_pac)
						{
							memset(Mzbk_buf, 0,  137 * 64);
							Nstr_buf = 0;
							ZpM28(&Nstr_buf, cbk_i10, Par_IK15, Mzbk_buf);
							Sost_pak.Nstr_n = 0;
							Sost_pak.K_str_dzap = Nstr_buf;
							Zap_Pak(i, &Nstr, Par_inter, Par_IK15, Mzbk, Mzbk_buf, &Sost_pak);
						}
					else{
						ZpM28(&Nstr, cbk_i10, Par_IK15, Mzbk);
						Sost_pak.i_pak += Par_IK15->par_ID[ms].N;
					}
                    Sost_pak.p[ms]++;
                    break;

                default :
                    break;
                }
            }

			}//end for ms

			Sost_pak.Nstr_pred = Nstr;

			if(Nstr + dlt_str_0 + dlt_str_pac < Sost_pak.Nstr_max_intvl){
				Sost_pak.p_dzap = 1;
				i--;
			}
			else 
				Sost_pak.p_dzap = 0;

			if(Sost_pak.p_dzap == 0){
				(void) snprintf(name, 256, "sost_pak_%d.txt", i);
				if ((f = fopen(name, "a+")) != NULL) {

					fprintf(f,"i = %d\tK_pak= %d\tp_dzap = %d\nNstr_int = %d\tNstr = %d\tNstr_max_intvl = %d\tNstr_pred = %d\n", 
						i, Sost_pak.K_pak, Sost_pak.p_dzap, Par_inter->par_s[i].Nstr_int - Par_inter->dlt, Nstr,Sost_pak.Nstr_max_intvl, Sost_pak.Nstr_pred);
					for(j = 0; j < K_M; j++)
						fprintf(f,"%d\t%d\n",j + 1,Sost_pak.p[j]);
					fclose(f);
				}
			}

    }//end i
	    
}

void FormM_VIX(sd_o1_t *SD1, unsigned char *kadr_IK15, unsigned char *Buf_M_VIX,
               par_IK15_t *Par_IK15, M_VIX_t *M_VIX)
{
    int i;

    if (!(SD1->N_m_vix < N_m_vix_max)) {

        for (i = 0; i < Par_IK15->Sm_vix; i++)        //zapis' strok M_VIX v IK15
            memcpy(kadr_IK15 + Par_IK15->B * (i + 1) + Par_IK15->Bnach_si,
                   Buf_M_VIX + i * Par_IK15->Bsi, Par_IK15->Bsi);

        memcpy(Buf_M_VIX, Buf_M_VIX + sizeof(M_VIX_t) , sizeof(M_VIX_t) * (N_m_vix_max - 1));

        SD1->N_m_vix--;
    }
    memcpy(Buf_M_VIX + SD1->N_m_vix * sizeof (M_VIX_t), M_VIX, sizeof(M_VIX_t));

    SD1->N_m_vix++;

}

void FormMChI(buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, buf_sli_sm15_t *M_SLI_sm15,
              buf_sli_p_t *M_SLI_p15, MChI_f_t *MChI)
{
    int j;

    for (j = 0; j < Par_inter->N4s; j++) {
        memcpy(&MChI[j].T_sev, &M_SLI_p15[j].par_m_sli_p.T_sev, sizeof(T_sev_t));
        MChI[j].Coor_KA = M_SLI_p15[j].par_m_sli_p.Coor_KA;  //
        MChI[j].Coor_VKA = M_SLI_p15[j].par_m_sli_p.V_KA;    //
        MChI[j].sm = M_SLI_p15[j].par_m_sli_p.S0;
        MChI[j].Coor_S = M_SLI_sm15[j].par_m_sli_sm.Coor_S;
        MChI[j].Coor_M = M_SLI_sm15[j].par_m_sli_sm.Coor_M;
        MChI[j].Coor_Om = M_SLI_p15[j].par_m_sli_p.Omega_KA;
        memcpy(&MChI[j].M, &M_SLI_p15[j].par_m_sli_p.M, sizeof(float) * 9);

		MChI[j].Psi_Y = buf_upr_UPK->psi_Y;
        MChI[j].Psi_Z = buf_upr_UPK->psi_Z;

		MChI[j].iFR = (unsigned short)buf_upr_UPK->y_ug_f;
		MChI[j].jFR = (unsigned short)buf_upr_UPK->x_ug_f;

        MChI[j].Coor_Sigma = M_SLI_p15[j].par_m_sli_p.sko_KA;

        MChI[j].PR = (unsigned short)M_SLI_p15[j].par_m_sli_p.P_ASN;//char
		MChI[j].PRW[0] = 0xFFF0 | MChI[j].PR;
		MChI[j].PRW[1] = 1;
    }
}

void FormOK(sd_o1_t *SD1, buf_upr_UPK_t *buf_upr_UPK, par_inter_t *Par_inter, OK_t *OK)
{
    int j;

    for (j = 0; j < Par_inter->N4s; j++) {
        OK[j].p_ik15 = 1;
		OK[j].p_ik8 = 1;
		OK[j].p_VTF = 1;
        OK[j].pi_15 = 1;
		OK[j].pi_8 = 1;
		OK[j].pi_VTF = 1;
		OK[j].p_bao_v = 1;
		OK[j].spk_on = 1;
		OK[j].fkp4_on = buf_upr_UPK->rastrUPK;
		OK[j].upk_on = 1;
		OK[j].t_ug_per1 = buf_upr_UPK->psiY;
		OK[j].t_ug_per2 = buf_upr_UPK->psiZ;
		OK[j].p_szk_op = buf_upr_UPK->sostSZK;
        OK[j].p_szk_cl = 1 - buf_upr_UPK->sostSZK;
		OK[j].spn_on = buf_upr_UPK->SPN_UPK;
        OK[j].p_per1 = 0;
        OK[j].p_per2 = 0;
    }

}

void FormM_SLI_or(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                  m_sli_or15_t *M_SLI_or15)
{
	m_sli_or_t *M_SLI_or = b2sli->M_SLI_or;
    int i;

//	M_SLI_or15->ts = kds2000(&M_SLI_or->T_sev);
	//memcpy(&M_SLI_or15->T_sev,&M_SLI_or->T_sev,sizeof(T_sev_t));
	for (i=0; i < Par_inter->N_inter; i++)
		Par_inter->par_s[i].p_pr[7] = 0;

	for(i=0; i < b2sli->nz_or; i++)
	{
		M_SLI_or15->tk = Tk;
		M_SLI_or15->ts = kds2000(&M_SLI_or[i].T_sev);
		memcpy(&M_SLI_or15[i].T_sev,&M_SLI_or[i].T_sev,sizeof(T_sev_t));
		memcpy(&M_SLI_or15[i].par_or,&M_SLI_or[i].par_or,sizeof(par_or_t) * Npar_or);
		Par_inter->par_s[i].p_pr[7] = 1;

	}


}

double p_ts0 = 0.0, p_ts;


void FormM_SLI_p_sm(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter,
                    buf_sli_sm15_t *M_SLI_sm15, buf_sli_p_t *M_SLI_p15)
{
	m_sli_p_t *M_SLI_p = b2sli->M_SLI_p;
	m_sli_sm_t *M_SLI_sm = b2sli->M_SLI_sm;

	int i;

	for(i = 0; i < b2sli->nz_p; i++)
	{
//		Par_inter->par_s[Par_inter->N1_4[i]].p_pr[1] = 0;

		M_SLI_p15[i].tk = Tk;
		M_SLI_p15[i].ts = kds2000(&M_SLI_p[i].T_sev);
        M_SLI_p15[i].par_m_sli_p = M_SLI_p[i];
        //----------- v stepen' 2
        M_SLI_p15[i].par_m_sli_p.K[0] = (float)pow(M_SLI_p[i].sko_KA.X,2);
        M_SLI_p15[i].par_m_sli_p.K[4] = (float)pow(M_SLI_p[i].sko_KA.Y,2);
        M_SLI_p15[i].par_m_sli_p.K[8] = (float)pow(M_SLI_p[i].sko_KA.Z,2);
        //-----------

        M_SLI_sm15[i].tk = Tk;
        M_SLI_sm15[i].ts = kds2000(&M_SLI_sm[i].T_sev);
        M_SLI_sm15[i].par_m_sli_sm.Coor_S = M_SLI_sm[i].Coor_S;
        M_SLI_sm15[i].par_m_sli_sm.Coor_M = M_SLI_sm[i].Coor_M;
        M_SLI_sm15[i].par_m_sli_sm.T_sev = M_SLI_sm[i].T_sev;

//        Par_inter->par_s[Par_inter->N1_4[i]].p_pr[1] = 1;

      }
}

void FormSIS_M(sis_bao_v_t *SIS_BAO_V, sis_bao_v_t *SIS_M, par_inter_t *Par_inter)
{
    int i, j, m;
    int S;
    double ts[15];
    //sis_bao_v_t SIS_M[5];

    S = 0;
    for (j = 0; j < SIS_BAO_V->Nsis; j++)
        ts[j] = kds2000(&SIS_BAO_V->par_sis_v[j].T_sev);


    for (m = 0; m < Par_inter->N_inter; m++) {
        i = 0;
        if (Par_inter->par_s[m].p_pr[13] == 1)
            for (j = S; j < SIS_BAO_V->Nsis; j++) {
//                if (fabs(Par_inter->par_s[m].t_n - ts[j]) <= dT_k) {
                    SIS_M[m].par_sis_v[i] = SIS_BAO_V->par_sis_v[j];
                    i++;
                    if (i >= 3)
                        break;
//                }
            }
        SIS_M[m].Nsis = i;
        S += i;
        if (S >= SIS_BAO_V->Nsis)
            break;
    }   /* */
}


#ifdef _SLI_OR_1x9
//  pr_1s[K_M] = {1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};
int pr_1s[K_M] = {0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int pr_4s[K_M] = {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
//int p_com[K_M] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0};
#else
int pr_1s[K_M] = {0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int pr_4s[K_M] = {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
//int p_com[K_M] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0};
#endif
double dtstr1 = (IK15_S - 1) / dT_k;

void FormPar_inter(sd_o1_t *SD1, b2sli_t *b2sli, sis_bao_v_t *SIS_BAO_V, par_inter_t *Par_inter)
{
	int t1s;



    memset(Par_inter, 0, sizeof(par_inter_t));
	//memset(&Par_inter_tek, 0, sizeof(par_inter_t));
//    t1s = DBL2INT(Tk);

	t1s = SD1->t0s;

	FormPar_interTek(SD1->T0, t1s, SD1->Tk, Par_inter, &SD1->t0s); //формирование пар интера по времени кадра

	FormZipSIS(SIS_BAO_V, Par_inter); //Формирование признака запаковки SIS

	if (b2sli->nz_or && b2sli->nz_p)
		FormSecInter(SD1->Tk, Par_inter, b2sli); //формирование пар интера по времени привязки служебной информации


	FormDelta(Par_inter); //проверка выхода за границы и расчет дельты выхода

	CheckNStr(Par_inter); // проверка корректности номеров строк


	//--------------------------------------
	if(Par_inter->N_inter == 5){
		if(Par_inter->par_s[Par_inter->N_inter - 1].p_tip == 0)
			memcpy(Par_inter->par_s[Par_inter->N_inter - 1].p_pr,pr_1s,sizeof(int)*K_M);
		else
			memcpy(Par_inter->par_s[Par_inter->N_inter - 1].p_pr,pr_4s,sizeof(int)*K_M);
	}
	/*if(Par_inter->N_inter != 0)
		SD1->t0s = Par_inter->par_s[Par_inter->N_inter - 1].t_k;
	else
		SD1->t0s = Par_inter->par_s[0].t_k;*/

	//saveb2sli(SD1->Nk, b2sli, "b2sli");
}

void FormPar_interTek(int T0, int t1s, double Tk, par_inter_t *Par_inter, int *t0s){

	int i, dtsm;

	if(t1s == 0)
		return;

	Par_inter->N_inter = DBL2INT(Tk + dT_k - t1s); /* 4 или 5 */


	Par_inter->N4s = 0;

	 for (i = 0; i < Par_inter->N_inter; i++) {

        dtsm = t1s + i + 1 - T0;
        Par_inter->par_s[i].p_tip = 0;
        Par_inter->par_s[i].N4 = 0;

        if ( DBL2INT (dtsm / 4) * 4 == dtsm) {
            Par_inter->par_s[i].p_tip = 1;
            Par_inter->par_s[i].N4 = Par_inter->N4s;
            Par_inter->N1_4[Par_inter->N4s] = i;
            Par_inter->N4s++;
        }

		Par_inter->par_s[i].t_n = t1s + i;
		Par_inter->par_s[i].t_k = t1s + i + 1;

        if (Par_inter->par_s[i].p_tip == 0)
					memcpy(Par_inter->par_s[i].p_pr,pr_1s,sizeof(int)*K_M);

		     // for (j = 0; j < 25; j++)
             //   Par_inter->par_s[i].p_pr[j] = pr_1s[j];
        else
		{
			memcpy(Par_inter->par_s[i].p_pr,pr_4s,sizeof(int)*K_M);
			Par_inter->par_s[i].t_n = Par_inter->par_s[i].t_k - 4;


		}
            //for (j = 0; j < 25; j++)
             //   Par_inter->par_s[i].p_pr[j] = pr_4s[j];


        //  if(SIS_BAO_V->Nsis != 0)

        //if (Par_inter->par_s[i].p_tip == 1)
          //  Par_inter->par_s[i].t_n = Par_inter->par_s[i].t_k - 4;


			Par_inter->par_s[i].Nstr_int = DBL2INT((Par_inter->par_s[i].t_k- Tk) * dtstr1);



    } //i
	 if(Par_inter->N_inter != 0)
		*t0s = Par_inter->par_s[Par_inter->N_inter - 1].t_k;
	else
		*t0s = Par_inter->par_s[0].t_k;
}
#endif

void FormSecInter(double Tk, par_inter_t *Par_inter, b2sli_t *b2sli)
{
	int i, j, p_sis, pr_izm = 0, tk_pr = 0;
	
	pr_izm = CheckPar_inter(Tk, b2sli, Par_inter); //Проверка необходимости переформирования Par_intera. При необходимости изменения возвращает pr_izm=1
											
	Par_inter->N4s = 0;							//Обнуление информации о 4-х секундных интервалах
	if (pr_izm)
			memset(Par_inter->N1_4,0,sizeof(int)*2);

	for (i = 0; i < Par_inter->N_inter; i++)
	{
		p_sis = 0;
		if (Par_inter->par_s[i].p_pr[13]) //Проверка наличия SIS
					p_sis = 1;

		if (Par_inter->par_s[i].p_tip && (Par_inter->N4s < b2sli->nz_p)) //Проверка типа интервала (4-х секундный или односекундный) и корректности количества 4-х сек интервалов
			{
				Par_inter->par_s[i].t_k = DBL2INT(kds2000(&b2sli->M_SLI_p[Par_inter->N4s].T_sev)); //Запись времени привязки m_sli_p
				if (pr_izm)	{
					memcpy(Par_inter->par_s[i].p_pr,pr_4s,sizeof(int)*25); // Фиксация признаков записи информации
					Par_inter->par_s[i].N4 = Par_inter->N4s;
					if (p_sis)
						for (j = 0; j <= 2; j++)
							Par_inter->par_s[i].p_pr[j + 12] = 1; //Формирование признака записи SIS
					Par_inter->N1_4[Par_inter->N4s] = i; //Сохранение положение 4-х секундного интервала
				}
				Par_inter->N4s++; //Увеличение счетчика 4-х секундного интервала
			}
			else
			{
				Par_inter->par_s[i].t_n = DBL2INT(kds2000(&b2sli->M_SLI_or[b2sli->nz_p == 2 ? i-1 : i].T_sev));		//Формирование времен секундного интервала из времени привязки m_sli_or
				Par_inter->par_s[i].t_k = Par_inter->par_s[i].t_n + 1;
				if (pr_izm)	{
					memcpy(Par_inter->par_s[i].p_pr,pr_1s,sizeof(int)*25); // Фиксация признаков записи информации
					if (p_sis)
						for (j = 0; j <= 2; j++)
							Par_inter->par_s[i].p_pr[j + 12] = 1; //Формирование признака записи SIS
					if (Par_inter->par_s[i].p_tip) Par_inter->par_s[i].p_tip = 0; //Изменение типа интервала, если он был сформировон не корректно
				}
			}

			if (Par_inter->par_s[i].t_k == tk_pr) tk_pr = 1; else tk_pr = 0; //Проверка совпадение времен 2-х разных интервалов.

			Par_inter->par_s[i].Nstr_int = DBL2INT(((Par_inter->par_s[i].t_k + tk_pr)- Tk) * dtstr1);// Формирование номеров строк

			tk_pr = Par_inter->par_s[i].t_k; //фиксация времени интервала
	}

}

void CheckNStr(par_inter_t *Par_inter)
{
	int i, tmp[29];
	int Mgr_1s[5] = {0, 764, 1528, 2292, 3056};

	if (Par_inter->par_s[0].Nstr_int - Par_inter->dlt < 0) // Проверка получения отрицательного значения Nstr_int
	{
		for (i = 0; i < Par_inter->N_inter; i++)
			Par_inter->par_s[i].Nstr_int = Mgr_1s[i]; //Формирование номеров строк

	Par_inter->dlt = 0; //обнуление дельты сдвига

	if ((Par_inter->par_s[Par_inter->N_inter-1].Nstr_int + 325 > IK15_S - 1) && Par_inter->par_s[Par_inter->N_inter-1].p_tip) //проверка выхода за пределы макс значения строк
		 {
			memcpy(tmp,&Par_inter->par_s[Par_inter->N_inter-2],sizeof(int) * 29);
			memcpy(&Par_inter->par_s[Par_inter->N_inter-2],&Par_inter->par_s[Par_inter->N_inter-1],sizeof(int) * 29);				//если выходит, то интервалы меняются местами
			memcpy(&Par_inter->par_s[Par_inter->N_inter-1],tmp,sizeof(int) * 29);
	}
	}

}

void FormDelta(par_inter_t *Par_inter)
{
	int max = Par_inter->par_s[Par_inter->N_inter-1].Nstr_int; //Фисация значения Nstr у последнего интевала

		if (((max + 28) > IK15_S - 1) && !Par_inter->par_s[Par_inter->N_inter-1].p_tip) // Проверка выхода за пределы для односекундного интервала
			{ Par_inter->dlt = (max + 28) - IK15_S - 1; return;} //Сохранение дельты, на которую необходимо сдвинуть номера строк
		else if(((max + 325) > IK15_S - 1) && Par_inter->par_s[Par_inter->N_inter-1].p_tip) // Проверка выхода за пределы для 4-х секундного интервала
			{Par_inter->dlt = (max + 325) - IK15_S - 1; return;} //Сохранение дельты, на которую необходимо сдвинуть номера строк

}

void FormZipSIS(sis_bao_v_t *SIS_BAO_V, par_inter_t *Par_inter)
{
	int i, j, p_sis;
	double t;

	for (i = 0; i < Par_inter->N_inter; i++){
		p_sis = 0;
        if (SIS_BAO_V->Nsis != 0) { //Проверка наличия SIS
            for (j = 0; j < SIS_BAO_V->Nsis; j++) {
                t = kds2000(&SIS_BAO_V->par_sis_v[j].T_sev); //Фиксация времени SIS
                if (Par_inter->par_s[i].t_k == DBL2INT(t)) { //Поиск интервала со временем SIS
                    p_sis = 1; //Формирование признака наличия SIS
					break;
                }
            }

            if (p_sis == 1)
                for (j = 0; j <= 2; j++)
                    Par_inter->par_s[i].p_pr[j + 12] = 1; //Формирование признака записи SIS
        }
	}
}

int CheckPar_inter(double Tk, b2sli_t *b2sli, par_inter_t *Par_inter)
{
	int i, pr = 0 , j = 0, pr_tip = 0;

	if (b2sli->nz_p == 2 || b2sli->nz_or == 5) //Проверка количества сообщений СЛИ
		Par_inter->N_inter = 5; // если nz_p =2 или nz_or=5 то формируется 5 интервалов
	else Par_inter->N_inter = 4; // если nz_p =1 и nz_or=4 то формируется 4 интервала

	for (i = 0; i < Par_inter->N_inter; i++)
	{
		
		Par_inter->par_s[i].t_n = DBL2INT(kds2000(&b2sli->M_SLI_or[i].T_sev));		//Формирование времен секундного интервала из времени привязки m_sli_or
		Par_inter->par_s[i].t_k = (b2sli->nz_p == 2) ? Par_inter->par_s[i].t_n : Par_inter->par_s[i].t_n + 1;
		if (j < b2sli->nz_p)
			if (Par_inter->par_s[i].t_k == DBL2INT(kds2000(&b2sli->M_SLI_p[j].T_sev)))
			{
				if(!Par_inter->par_s[i].p_tip)
				{
					Par_inter->par_s[i].p_tip = 1;
					pr = 1;
				}
				else
					pr_tip = 1;
				j++;
			}
			else 
				Par_inter->par_s[i].p_tip = 0;
	}
	
	if ((!pr_tip && Par_inter->par_s[0].t_n == DBL2INT(kds2000(&b2sli->M_SLI_p[0].T_sev))) || 
		(!pr_tip && ((DBL2INT(kds2000(&b2sli->M_SLI_p[0].T_sev)) < Tk) || (DBL2INT(kds2000(&b2sli->M_SLI_p[0].T_sev)) > Tk + dT_k))))
	{
		Par_inter->par_s[0].p_tip = 1;
		pr = 1;
	}
	
	return pr;

	//if (b2sli->nz_p == Par_inter->N4s) //Проверка коррентности количества 4-х секундных интервалов 
	//	return 0; //если расчитаное количество 4-х сек интервалов равно количеству пришедших m_sli_p, то возвращается 0
	//if (b2sli->nz_p < Par_inter->N4s)
	//	return 1; //если расчитаное количество 4-х сек интервалов больше количества пришедших m_sli_p, то возвращается 1
	//else
	//{
	//	Par_inter->par_s[0].p_tip = 1; //если расчитаное количество 4-х сек интервалов меньше количества пришедших m_sli_p, 
	//	Par_inter->par_s[4].p_tip = 1; //то 0-му и 4-му интервалу p_tip присваивается 1
	//	return 1; //возврашается 1
	//}
}

void
Save_ik(int Nk, unsigned char *X, int Nx, int Ny, char *save_dir, char *ext)
{
    char name[256];
    FILE *f;

    (void) snprintf(name, 256, "%s/k_%.4d.%s", save_dir, Nk, ext);

    if ((f = fopen(name, "wb")) != NULL) {
        fwrite(X, sizeof(char), Nx * Ny, f);
        fclose(f);
    }
}

void
Form_parBSI(MRZ_t *MRZ, Buf_zna4_sob_t *Buf_zna4_sob, par_BSI_t *par_szhat)
{
    int i;

	par_szhat->Rezh = MRZ->Rezh;
	par_szhat->p_fr = MRZ->p_fr;
	par_szhat->p_szhat = MRZ->p_szhat;
    for (i = 0; i < Npol_max; i++)
	    par_szhat->Mlev_gr[i] = MRZ->Mlev_gr[i];
	par_szhat->p_szhat1 = MRZ->p_szhat1;
    for (i = 0; i < Npol_max; i++)
	    par_szhat->Mlev_gr1[i] = MRZ->Mlev_gr1[i];
    if (Buf_zna4_sob) {
        if (Buf_zna4_sob->bsiA1 && par_szhat->Rezh != A1_bsi) {
            par_szhat->Rezh = A1_bsi;
            par_szhat->p_szhat = 1;
            for (i = 0; i < Npol_max; i++)
                par_szhat->Mlev_gr[i] = 0;
        } else if (Buf_zna4_sob->bsiA2 && par_szhat->Rezh != A2_bsi) {
            par_szhat->Rezh = A2_bsi;
            par_szhat->p_fr = 0;
            par_szhat->p_szhat1 = 1;
            for (i = 0; i < Npol_max; i++)
                par_szhat->Mlev_gr1[i] = 0;
        } else if (Buf_zna4_sob->bsiA4)
            par_szhat->Rezh = A4_bsi;
    }
}

#endif
