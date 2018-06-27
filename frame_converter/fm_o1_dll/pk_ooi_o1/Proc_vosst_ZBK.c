
#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#if defined _PKOOI_O1 && defined _UP2DATE_IK15

void Zap_soob(int Nm_sp, int n_str, unsigned char *Msoob, double Tk, par_IK15_t *Par_IK15, bvix_1_t *Bvix_1);
void 
Vosst_m1(K_m1_t *K_m1, T_sev_t *T_sev);
void UTCToTsev(unsigned short *UTC_3h, int p_sokr, int p_nach, T_sev_t *T_sev);
void 
PrintSIS_BAO_V_O1(sis_bao_v_t *SIS_M);
void
print_Buf_sli_or_t(b2sli_t *b2sli, sd_o1_t *SD1);
void 
print_Buf_sli_p_t(b2sli_t *b2sli, sd_o1_t *SD1);
void 
print_Xsb_zbk(xsb_zbk_t *Xsb_zbk, sd_o1_t *SD1);

//*************************************************************************************************
void
Read_ID(short ID, short *ID_0, short *n_str)
{
	*ID_0 = *n_str = 0;

	*ID_0 = (ID >> 8) & 0xff;
	*n_str = ID & 0xff;
}
//*************************************************************************************************
void
Vosst_ZBK(unsigned char *Mzbk, sd_o1_t *SD1, double Tk, par_IK15_t *Par_IK15,
          bvix_1_t *Bvix_1)
{
	int i = 0, j, di = 0,  i_soob, n_last_m = 0;
	unsigned char Msoob[L_str_zbk];
	short ID, Nm_sp = 0, n_str = 0;

	    FILE *f1;
    if (SD1->p_bx == 0) {
        SD1->Tk_p = Tk;
        SD1->p_bx = 1;
        SD1->Dsoob = 0;
        SD1->Nsoob = 0;
        memset(Msoob, 0, L_str_zbk);

		memset(&Bvix_1->K_m1, 0, sizeof(K_m1_t));
		memset(&Bvix_1->K_m4, 0, sizeof(K_m4_t));
        memset(&Bvix_1->K_m8, 0, sizeof(K_m8_t));
        memset(&Bvix_1->K_m9, 0, sizeof(K_m9_t));
        memset(&Bvix_1->K_m14, 0, sizeof(K_m14_t));
        memset(&Bvix_1->K_m22, 0, sizeof(K_m22_t));
        memset(&Bvix_1->K_m23, 0, sizeof(K_m23_t));
		memset(&Bvix_1->K_m28, 0, sizeof(K_m28_t));
		if(SD1->fout_ctrl.OUT_PO)
			Print_upr_UPK(SD1->Nk, &SD1->buf_upr_UPK, 1);
    }

	//перепись предыдущих значений массивов ЦБК для случая недописанного массива на предыдущем кадре
	memcpy( &Bvix_1->K_m1, &SD1->K_m_prom, sizeof(K_m_prom_t));
	
	//
	memset(&SD1->K_m_prom, 0, sizeof(K_m_prom_t));

	di = 0;
	for (i = 0; i < Par_IK15->Szbk; i++) 
	{
		/*SD1->IDsoob = 0;
        memcpy(&SD1->IDsoob, Mzbk + i * Par_IK15->Bzbk, 4);

        if ( (SD1->IDsoob & 0xFFFF) == 0) {
           di = 1;
           continue;
        }

        if ((SD1->IDsoob & 0xF800) != 0) {
            SD1->IDsoob = 0;
            memcpy(&SD1->IDsoob, Mzbk + i * Par_IK15->Bzbk, 2);
        }
*/
        Nm_sp = 0;
		ID = n_str = 0;
			
		memcpy(&ID, Mzbk + i * Par_IK15->Bzbk, sizeof(short));
		Read_ID(ID, &Nm_sp, &n_str);
	
		if(Nm_sp != 0)
			n_last_m = Nm_sp;

		/*if(SD1->Nk == 8)
		{
		f1 = fopen("ID8.txt", "a+");
        fprintf(f1, "i_zbk=%d\tNom_M=%d\tn_str=%d\n", i, Nm_sp, n_str);
        fclose(f1);
		
		if(Nm_sp == 28)
		{
				f1 = fopen("ID_k28_8.txt", "a+");
				fprintf(f1, "i_zbk=%d\tNom_M=%d\tn_str=%d\n", i, Nm_sp, n_str);
				fclose(f1);
		}
		
		}*/
		/*if(SD1->Nk == 9)
		{
		f1 = fopen("ID9.txt", "a+");
        fprintf(f1, "i_zbk=%d\tNom_M=%d\tn_str=%d\n", i, Nm_sp, n_str);
        fclose(f1);
		
		if(Nm_sp == 28)
		{
				f1 = fopen("ID_k28_9.txt", "a+");
				fprintf(f1, "i_zbk=%d\tNom_M=%d\tn_str=%d\n", i, Nm_sp, n_str);
				fclose(f1);
		}
		
		}*/
	

		if((Nm_sp == 0) || (n_str == 255))
			continue;
				
	    memcpy(&Msoob, Mzbk + i * L_str_zbk, L_str_zbk);

		
		Zap_soob(Nm_sp, n_str, Msoob, Tk, Par_IK15, Bvix_1);
		
     } 		//for i

	//запись признака последнего массива в кадре
	switch (n_last_m) {
    case 1:
		Bvix_1->K_m1.p_pm = 1;
        break;
   	case 4:
   		Bvix_1->K_m4.p_pm = 1;
        break;
    case 8:
		Bvix_1->K_m8.p_pm = 1;
        break;
	case 9:
		Bvix_1->K_m9.p_pm = 1;
        break;
    case 14:
		Bvix_1->K_m14.p_pm = 1;
        break;
    case 22:
		Bvix_1->K_m22.p_pm = 1;
        break;
	case 23:
		Bvix_1->K_m23.p_pm = 1;
        break;
	case 28:
		Bvix_1->K_m28.p_pm = 1;
        break;
	}
	//
}


//*************************************************************************************************
void Zap_soob(int Nm_sp, int n_str, unsigned char *Msoob, double Tk, par_IK15_t *Par_IK15, bvix_1_t *Bvix_1)
{
#define ChkK_m(K_m, Nstrok)\
        if (K_m.n != n_str - 1) {\
            /* Нарушение порядка строк сообщения, очистка */\
            K_m.n = 0;\
            break;\
        }\
        if (K_m.n >= (Nstrok)) {\
            /* Переполнение массива строк сообщения, пропуск */\
            break;\
        }\
        if (K_m.n == 0) {\
            /* Первая строка сообщения, шапка */\
            Bvix_1->Kpr_t[Nm_sp - 1].t = Tk;\
            Bvix_1->Kpr_t[Nm_sp - 1].pr_n = 1;\
        }
    int nom;

    switch (Nm_sp) {
    case 1:
        ChkK_m(Bvix_1->K_m1, Nstrok_m1);
		memcpy(Bvix_1->K_m1.M[Bvix_1->K_m1.n++], Msoob, L_str_zbk);
        break;
   	case 4:
        ChkK_m(Bvix_1->K_m4, Nstrok_m4);
		memcpy(Bvix_1->K_m4.M[Bvix_1->K_m4.n++] , Msoob, L_str_zbk);
        break;
    case 8:
		if(Bvix_1->K_m8.n + 1 > Nstrok_m8 * Nb2or_max)
			break;
		nom = Bvix_1->K_m8.n / (Par_IK15->par_ID[7].N);
		memcpy(&Bvix_1->K_m8.M[nom][n_str - 1], Msoob, L_str_zbk);
        Bvix_1->K_m8.n += 1;
		
        Bvix_1->Kpr_t[Nm_sp - 1].t = Tk;
        Bvix_1->Kpr_t[Nm_sp - 1].pr_n = 1;
        break;
	case 9:
		if(Bvix_1->K_m9.n + 1 > Nstrok_m9 * Nb2p_max)
			break;
		nom = Bvix_1->K_m9.n / (Par_IK15->par_ID[8].N);
		memcpy(&Bvix_1->K_m9.M[nom][n_str - 1], Msoob, L_str_zbk);
        Bvix_1->K_m9.n += 1;
		        
        Bvix_1->Kpr_t[Nm_sp - 1].t = Tk;
        Bvix_1->Kpr_t[Nm_sp - 1].pr_n = 1;
        break;
    case 14:
        ChkK_m(Bvix_1->K_m14, Nstrok_m14);
		memcpy(&Bvix_1->K_m14.M[Bvix_1->K_m14.n++], Msoob, L_str_zbk);
    case 22:
        ChkK_m(Bvix_1->K_m22, Nstrok_m22);
		memcpy(&Bvix_1->K_m22.M, Msoob , L_str_zbk);
        Bvix_1->K_m22.n++;
        break;
	case 23:
		if(Bvix_1->K_m23.n + 1 > Nstrok_m23 * Nb2p_max)
			break;
		nom = Bvix_1->K_m23.n / (Par_IK15->par_ID[22].N);
        memcpy(&Bvix_1->K_m23.M[nom][n_str - 1], Msoob , L_str_zbk);
        Bvix_1->K_m23.n += 1;
        Bvix_1->Kpr_t[Nm_sp - 1].t = Tk;
        Bvix_1->Kpr_t[Nm_sp - 1].pr_n = 1;
        break;
	case 28:
        ChkK_m(Bvix_1->K_m28, Nstrok_m28);
        memcpy(Bvix_1->K_m28.M[Bvix_1->K_m28.n++], Msoob, L_str_zbk);
        break;
    }

}
//*************************************************************************************************

void 
Vosst_m1(K_m1_t *K_m1, T_sev_t *T_sev)
{
    int i, p_sokr, p_nach;
    unsigned short UTC_3h[3];

    memcpy(UTC_3h, K_m1->M[0] + 2 * 2, sizeof(short)* 2);
    p_sokr = 1;
    p_nach = 0;
    UTCToTsev(UTC_3h, p_sokr, p_nach, T_sev);

}

//*************************************************************************************************
void 
Vosst_m4(K_m4_t *K_m4, OK_t *OK)
{
    short k;

	k = 0;
    memcpy(&k, K_m4->M[0] + 12 * 2, sizeof(short));
	
	OK->p_ik15 = (k >> 2) & 0x01;
	OK->p_ik8 = (k >> 3) & 0x01;
	OK->p_VTF = (k >> 4) & 0x01;

	k = 0;
    memcpy(&k, K_m4->M[1] + 14 * 2, sizeof(short));

	OK->pi_15 = k & 0x01;
	OK->pi_8 = (k >> 1) & 0x01;
	OK->pi_VTF = (k >> 2) & 0x01;

	k = 0;
    memcpy(&k, K_m4->M[2] + 20 * 2, sizeof(short));
	OK->p_bao_v = (k >> 15) & 0x01;

	k = 0;
    memcpy(&k, K_m4->M[4] + 17 * 2, sizeof(short));
	OK->spk_on = (k >> 15) & 0x01;

	k = 0;
	memcpy(&k, K_m4->M[4] + 24 * 2, sizeof(short));
	OK->fkp4_on = (k >> 13) & 0x01;
	OK->upk_on = (k >> 15) & 0x01;

	k = 0;
	memcpy(&k, K_m4->M[5] + 4 * 2, sizeof(short));
	OK->t_ug_per1 = k;
	
	k = 0;
	memcpy(&k, K_m4->M[5] + 5 * 2, sizeof(short));
	OK->t_ug_per2 = k;

	k = 0;
	memcpy(&k, K_m4->M[5] + 7 * 2, sizeof(short));
	OK->p_szk_op = (k >> 6) & 0x01;
	OK->p_szk_cl = (k >> 7) & 0x01;

	k = 0;
	memcpy(&k, K_m4->M[5] + 8 * 2, sizeof(short));
	OK->spk_on = (k >> 1) & 0x01;
	OK->p_per1 = (k >> 4) & 0x01;
	OK->p_per2 = (k >> 5) & 0x01;
}

//*************************************************************************************************
void
Vosst_m8(K_m8_t *K_m8, b2sli_t *b2sli)
{
	
	int i;
	unsigned short UTC_3h[3] = {0, 0, 0}, prom[2];
	int n_sli_or, nom;
	
	m_sli_or_t *M_SLI_or = b2sli->M_SLI_or;
	
	memset( M_SLI_or, 0, Nb2or_max * sizeof(m_sli_or_t));

	nom = (K_m8->n / Nstrok_m8);
		
	for(n_sli_or = 0; n_sli_or < nom; n_sli_or++)
	{
		memcpy(UTC_3h, K_m8->M[n_sli_or][0] + 2 * 2, sizeof(short) * 3);
		UTCToTsev(UTC_3h, 0, 0, &M_SLI_or[b2sli->nz_or].T_sev);

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[0].M, K_m8->M[n_sli_or][0] + 5 * 2, sizeof(float) * 9);

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[0].Omega_KA, K_m8->M[n_sli_or][0] + 23 * 2, sizeof(float) * 3);
	
		memcpy(&M_SLI_or[b2sli->nz_or].par_or[0].p_ori, K_m8->M[n_sli_or][1] + 15 * 2, sizeof(short));
		M_SLI_or[b2sli->nz_or].par_or[0].p_ori = (M_SLI_or[b2sli->nz_or].par_or[0].p_ori >> 15) & 0x01;

		for(i = 0; i < 8; i++)
			memcpy(&M_SLI_or[b2sli->nz_or].par_or[1].M[i], K_m8->M[n_sli_or][1] + 16 * 2 + i * sizeof(float), sizeof(float));

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[1].M[8], K_m8->M[n_sli_or][2] + 1 * 2, sizeof(float));

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[1].Omega_KA, K_m8->M[n_sli_or][2] + 3 * 2, sizeof(float) * 3);

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[1].p_ori, K_m8->M[n_sli_or][2] + 26 * 2, sizeof(short));
		M_SLI_or[b2sli->nz_or].par_or[1].p_ori = (M_SLI_or[b2sli->nz_or].par_or[1].p_ori >> 15) & 0x01;

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[2].M, K_m8->M[n_sli_or][2] + 27 * 2, sizeof(float) * 2);
		memcpy(prom, &K_m8->M[n_sli_or][2][31 * 2], sizeof(short));
		memcpy(&prom[1], &K_m8->M[n_sli_or][3][1 * 2], sizeof(short));
		
		memcpy(&M_SLI_or[b2sli->nz_or].par_or[2].M[2], prom, sizeof(float));
		
		for(i = 0; i < 6; i++)
			memcpy(&M_SLI_or[b2sli->nz_or].par_or[2].M[i + 3], K_m8->M[n_sli_or][3] + 2 * 2 + i * sizeof(float), sizeof(float));

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[2].Omega_KA, K_m8->M[n_sli_or][3] + 14 * 2, sizeof(float) * 3);

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[2].p_ori, K_m8->M[n_sli_or][4] + 6 * 2, sizeof(short));
		M_SLI_or[b2sli->nz_or].par_or[2].p_ori = (M_SLI_or[b2sli->nz_or].par_or[2].p_ori >> 15) & 0x01;

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[3].M, K_m8->M[n_sli_or][4] + 7 * 2, sizeof(float) * 9);
		 
		memcpy(&M_SLI_or[b2sli->nz_or].par_or[3].Omega_KA, K_m8->M[n_sli_or][4] + 25 * 2, sizeof(float) * 3);
		memcpy(&M_SLI_or[b2sli->nz_or].par_or[3].p_ori, K_m8->M[n_sli_or][5] + 17 * 2, sizeof(short));
		M_SLI_or[b2sli->nz_or].par_or[3].p_ori = (M_SLI_or[b2sli->nz_or].par_or[3].p_ori >> 15) & 0x01;

		for(i = 0; i < 7; i++)
			memcpy(&M_SLI_or[b2sli->nz_or].par_or[4].M[i], K_m8->M[n_sli_or][5] + 18 * 2 + i * sizeof(float), sizeof(float));
		memcpy(&M_SLI_or[b2sli->nz_or].par_or[4].M[7], K_m8->M[n_sli_or][6] + 1 * 2, sizeof(float));
		memcpy(&M_SLI_or[b2sli->nz_or].par_or[4].M[8], K_m8->M[n_sli_or][6] + 3 * 2, sizeof(float));
		
		memcpy(&M_SLI_or[b2sli->nz_or].par_or[4].Omega_KA, K_m8->M[n_sli_or][6] + 5 * 2, sizeof(float) * 3);

		memcpy(&M_SLI_or[b2sli->nz_or].par_or[4].p_ori, K_m8->M[n_sli_or][6] + 28 * 2, sizeof(short));
		M_SLI_or[b2sli->nz_or].par_or[4].p_ori = (M_SLI_or[b2sli->nz_or].par_or[4].p_ori >> 15) & 0x01;
	
		b2sli->nz_or++;
	}

}
//*************************************************************************************************

void
Vosst_m9(K_m9_t *K_m9, b2sli_t *b2sli)
{
	int i, nom;

	unsigned short UTC_3h[3] = {0, 0, 0};
	m_sli_p_t *M_SLI_p = b2sli->M_SLI_p;

	memset( M_SLI_p, 0, Nb2p_max * sizeof(m_sli_p_t));

	nom = (K_m9->n / Nstrok_m9);
	
	for(i = 0; i < nom; i++)
	{

		memcpy(UTC_3h, K_m9->M[i][1] + 4 * 2, sizeof(short) * 3);
		UTCToTsev(UTC_3h, 0, 0, &M_SLI_p[i].T_sev);

		memcpy(&M_SLI_p[i].Coor_KA.X, K_m9->M[i][1] + 7 * 2, sizeof(double));
		memcpy(&M_SLI_p[i].Coor_KA.Y, K_m9->M[i][1] + 11 * 2, sizeof(double));
		memcpy(&M_SLI_p[i].Coor_KA.Z, K_m9->M[i][1] + 15 * 2, sizeof(double));

		memcpy(&M_SLI_p[i].V_KA.X, K_m9->M[i][1] + 19 * 2, sizeof(double));
		memcpy(&M_SLI_p[i].V_KA.Y, K_m9->M[i][1] + 23 * 2, sizeof(double));
		memcpy(&M_SLI_p[i].V_KA.Z, K_m9->M[i][1] + 27 * 2, sizeof(double));

		memcpy(&M_SLI_p[i].sko_KA.X, K_m9->M[i][2] + 1 * 2, sizeof(float));
		memcpy(&M_SLI_p[i].sko_KA.Y, K_m9->M[i][2] + 13 * 2, sizeof(float));
		memcpy(&M_SLI_p[i].sko_KA.Z, K_m9->M[i][2] + 23 * 2, sizeof(float));

		M_SLI_p[i].sko_KA.X = sqrt(M_SLI_p[i].sko_KA.X);
		M_SLI_p[i].sko_KA.Y = sqrt(M_SLI_p[i].sko_KA.Y);
		M_SLI_p[i].sko_KA.Z = sqrt(M_SLI_p[i].sko_KA.Z);
	}

	
}
//*************************************************************************************************
void 
Vosst_m14(K_m14_t *K_m14, sis_bao_v_t *SIS_BAO_V, par_IK15_t *Par_IK15)
{
    int i, j, k, Nstr;
    T_sev_t T_sev;
    int p_sokr, p_nach;
    unsigned short UTC_3h[3] = {0, 0, 0};
    unsigned short Ns, Nom_s, b;
    int c;

    //memset(&SIS_BAO_V, 0, sizeof(sis_bao_v_t));
    j = 0;
    for (Nstr = 0; Nstr < K_m14->n; Nstr++)
//    for (Nstr = 0; Nstr < Par_IK15->par_ID[13].N; Nstr++)
	{
        Ns = 0;
        memcpy(&Ns, K_m14->M[Nstr] + 1 * 2, sizeof(short));
        Ns = (Ns >> 8) & 0x07;
        if (Ns == 0)
            continue;

        SIS_BAO_V->par_sis_v[j].Ns = Ns;
        memcpy(&Nom_s, K_m14->M[Nstr] + 1 * 2, sizeof(short));
        Nom_s = Nom_s & 0x00FF;
        SIS_BAO_V->par_sis_v[j].Nom_s = Nom_s;

        memcpy(UTC_3h, K_m14->M[Nstr] + 2 * 2, sizeof(short)* 2);
        p_sokr = 1;
        p_nach = 0;
        UTCToTsev(UTC_3h, p_sokr, p_nach, &T_sev);
        SIS_BAO_V->par_sis_v[j].T_sev = T_sev;

        for (k = 0; k < Ns; k++)
		{
			memcpy(&b, K_m14->M[Nstr] + (4 + 4 * k) *  2, sizeof(short));
            c = b & 0xFF00;
            c = c >> 8;
            SIS_BAO_V->par_sis_v[j].par_s[k].cl = c;
            c = b & 0x00FF;
            SIS_BAO_V->par_sis_v[j].par_s[k].t = c;
            memcpy(&b, K_m14->M[Nstr] + (5 + 4 * k) * 2, sizeof(short));
            SIS_BAO_V->par_sis_v[j].par_s[k].dt = b;

            memcpy(&b, K_m14->M[Nstr] + (6 + 4 * k) * 2, sizeof(short));
            c = b & 0xFF00;
            c = c >> 8;
            SIS_BAO_V->par_sis_v[j].par_s[k].XX = c;
            c = b & 0x00FF;
            SIS_BAO_V->par_sis_v[j].par_s[k].YY = c;
         }
           j++; 
    }
		
    SIS_BAO_V->Nsis += j;
}
//*************************************************************************************************
void
Vosst_m22(K_m22_t *K_m22, CBK_i18_t *CBK_i18)
{
	memcpy(CBK_i18, K_m22->M + sizeof(short), sizeof(CBK_i18_t));

}
//*************************************************************************************************
void
Vosst_m28(K_m28_t *K_m28, CBK_i10_t *CBK_i10)
{
	memcpy(CBK_i10, K_m28->M + sizeof(short), sizeof(CBK_i10_t));

}

//*************************************************************************************************
int
Vosst_m23(K_m23_t *K_m23, MChI_t *MChI)
{
	int i, j, nom = 0;
	short prom1, prom2;
	unsigned char k[8]; 
    unsigned short UTC_3h[3] = {0, 0, 0};

	
	for(nom = 0; nom < K_m23->n / Nstrok_m23; nom++)
	{

		memcpy(MChI[nom].PRW, K_m23->M[nom][0] + 3 * 2, sizeof(short) * 2);
//		memcpy(UTC_3h, K_m23->M[nom][0] + 5 * 2, sizeof(short) * 2);
		memcpy(UTC_3h + 1, K_m23->M[nom][0] + 5 * 2, sizeof(short));
		memcpy(UTC_3h, K_m23->M[nom][0] + 6 * 2, sizeof(short));
		UTCToTsev(UTC_3h, 1, 0, &MChI[nom].T_sev);

		memcpy(&MChI[nom].Coor_KA.X, K_m23->M[nom][0] + 9 * 2, sizeof(double));
		memcpy(&MChI[nom].Coor_KA.Y, K_m23->M[nom][0] + 13 * 2, sizeof(double));
		memcpy(&MChI[nom].Coor_KA.Z, K_m23->M[nom][0] + 17 * 2, sizeof(double));
    
		memcpy(&MChI[nom].Coor_VKA.X, K_m23->M[nom][0] + 21 * 2, sizeof(double));
		memcpy(&MChI[nom].Coor_VKA.Y, K_m23->M[nom][0] + 25 * 2, sizeof(double));
		memcpy(k, K_m23->M[nom][0] + 29 * 2, sizeof(unsigned char) * 6);
		memcpy(&k[6], K_m23->M[nom][1] + 1 * 2, sizeof(char) * 2);
		memcpy(&MChI[nom].Coor_VKA.Z, k, sizeof(double)); 

		memcpy(&MChI[nom].sm, K_m23->M[nom][1] + 2 * 2, sizeof(double));

		memcpy(&MChI[nom].Coor_S.X, K_m23->M[nom][1] + 6 * 2, sizeof(double));
		memcpy(&MChI[nom].Coor_S.Y, K_m23->M[nom][1] + 10 * 2, sizeof(double));
		memcpy(&MChI[nom].Coor_S.Z, K_m23->M[nom][1] + 14 * 2, sizeof(double));

		prom1 = prom2 = 0;
		memcpy(&prom1, K_m23->M[nom][1] + 30 * 2, sizeof(short));
		memcpy(&prom2, K_m23->M[nom][2] + 1 * 2, sizeof(short));
		MChI[nom].Coor_M.X = (double)((prom1 << 16) & prom2);
		memcpy(&MChI[nom].Coor_M.Y, K_m23->M[nom][2] + 3 * 2, sizeof(double));
		memcpy(&MChI[nom].Coor_M.Z, K_m23->M[nom][2] + 7 * 2, sizeof(double));

		for(i = 0; i < 5; i++)
			memcpy(&MChI[nom].M[i], K_m23->M[nom][2] + 11 * 2 + i * 2 * 4, sizeof(double));  
		memcpy(k, &K_m23->M[nom][2][31], sizeof(char));
		memcpy(&k[2], K_m23->M[nom][3] + 1 * 2, sizeof(char) * 6);
		memcpy(&MChI[nom].M[5], k, sizeof(double));
		for(i = 0; i < 3; i++)
			memcpy(&MChI[nom].M[i + 6], K_m23->M[nom][3] + 4 * 2 + i * 2 * 4, sizeof(double));  

		memcpy(&MChI[nom].Coor_Om.X, K_m23->M[nom][6] + 15 * 2, sizeof(double));  
		memcpy(&MChI[nom].Coor_Om.Y, K_m23->M[nom][6] + 19 * 2, sizeof(double));  
		memcpy(&MChI[nom].Coor_Om.Z, K_m23->M[nom][6] + 23 * 2, sizeof(double));  

		memcpy(&MChI[nom].Psi_Y, K_m23->M[nom][12] + 5 * 2, sizeof(double));
		memcpy(&MChI[nom].Psi_Z, K_m23->M[nom][12] + 9 * 2, sizeof(double));

		memcpy(&MChI[nom].iFR, K_m23->M[nom][12] + 13 * 2, sizeof(unsigned short));
		memcpy(&MChI[nom].jFR, K_m23->M[nom][12] + 14 * 2, sizeof(unsigned short));

		memcpy(&MChI[nom].Coor_Sigma.X, K_m23->M[nom][15] + 4 * 2, sizeof(float));  
		memcpy(&MChI[nom].Coor_Sigma.Y, K_m23->M[nom][15] + 6 * 2, sizeof(float));  
		memcpy(&MChI[nom].Coor_Sigma.Z, K_m23->M[nom][15] + 8 * 2, sizeof(float));  
	}

	return nom;

}
//*************************************************************************************************
void Form_buf_upr_UPK(double Tk, OK_t *OK, MChI_t *MChI, buf_upr_UPK_t *Buf_upr_UPK)
{
	Buf_upr_UPK->psiY = OK->t_ug_per1;
	Buf_upr_UPK->psiZ = OK->t_ug_per2;
	
	Buf_upr_UPK->psi_Y = Psi2Rad(Buf_upr_UPK->psiY);
	Buf_upr_UPK->psi_Z = Psi2Rad(Buf_upr_UPK->psiZ);

	if(OK->p_szk_op)
		Buf_upr_UPK->sostSZK = 1;
	else
		if(OK->p_szk_cl)
			Buf_upr_UPK->sostSZK = 0;
		
	Buf_upr_UPK->rastrUPK = OK->fkp4_on;

	Buf_upr_UPK->y_ug_f = MChI->iFR;
	Buf_upr_UPK->x_ug_f = MChI->jFR;

		
}
//**************************************************************************************************
void
Form_m_sli_p(MChI_t *MChI, b2sli_t *b2sli)
{
	int i, nom;

	m_sli_p_t *M_SLI_p = b2sli->M_SLI_p;
	m_sli_sm_t *M_SLI_sm = b2sli->M_SLI_sm;

	for(nom = 0; nom < b2sli->nz_p; nom++)
	{
		memcpy(&M_SLI_p[nom].T_sev, &MChI[nom].T_sev, sizeof(T_sev_t));

		///// float to double!!!!!!!!!
	//	memcpy(&M_SLI_p[0].Coor_KA, &MChI->Coor_KA, sizeof(fcoor_t) * 3);
		M_SLI_p[nom].Coor_KA.X = (float)MChI[nom].Coor_KA.X;
		M_SLI_p[nom].Coor_KA.Y = (float)MChI[nom].Coor_KA.Y;
		M_SLI_p[nom].Coor_KA.Z = (float)MChI[nom].Coor_KA.Z;
	
	//	memcpy(&M_SLI_p[0].V_KA, &MChI[nom].Coor_VKA, sizeof(fcoor_t) * 3);
		M_SLI_p[nom].V_KA.X = (float)MChI[nom].Coor_VKA.X;
		M_SLI_p[nom].V_KA.Y = (float)MChI[nom].Coor_VKA.Y;
		M_SLI_p[nom].V_KA.Z = (float)MChI[nom].Coor_VKA.Z;
	
	//	memcpy(&M_SLI_p[nom].M, &MChI[nom].M, sizeof(fcoor_t) * 9);
		for(i = 0; i < 9; i++)
			M_SLI_p[nom].M[i] = (float)MChI[nom].M[i];
	
	//	memcpy(&M_SLI_p[nom].Omega_KA, &MChI[nom].Coor_Om, sizeof(fcoor_t) * 3);
		M_SLI_p[nom].Omega_KA.X = (float)MChI[nom].Coor_Om.X;
		M_SLI_p[nom].Omega_KA.Y = (float)MChI[nom].Coor_Om.Y;
		M_SLI_p[nom].Omega_KA.Z = (float)MChI[nom].Coor_Om.Z;
		
		M_SLI_p[nom].S0 = (float)MChI[nom].sm;
		
		M_SLI_p[nom].P_ASN = MChI[nom].PRW[0] & 0xf;
	
		/*b2sli->nz_p++;*/
	
		M_SLI_sm[nom].Coor_S.X = (float)MChI[nom].Coor_S.X;
		M_SLI_sm[nom].Coor_S.Y = (float)MChI[nom].Coor_S.Y;
		M_SLI_sm[nom].Coor_S.Z = (float)MChI[nom].Coor_S.Z;
	
		M_SLI_sm[nom].Coor_M.X = (float)MChI[nom].Coor_M.X;
		M_SLI_sm[nom].Coor_M.Y = (float)MChI[nom].Coor_M.Y;
		M_SLI_sm[nom].Coor_M.Z = (float)MChI[nom].Coor_M.Z;
	
		b2sli->nz_sm++;
	}
}
//*************************************************************************************************

unsigned char
Control_ZBK_0(int Nstrok_m,  int n, int *p_pm)
{
	unsigned char p_km1;

	if((n == Nstrok_m) || ((n > 0) && (n % Nstrok_m == 0)))
		return p_km1 = 0;
	
		
	if(n % Nstrok_m < Nstrok_m)
	{
		if(*p_pm == 1)
			p_km1 = 2;
		else
			p_km1 = 1;
	}

	*p_pm = 0;

	return p_km1;
}

void
Control_ZBK(bvix_1_t *Bvix_1, K_m_prom_t *K_m_prom)
{
	int n_p_zap = 0;
	xsb_zbk_t *Xsb_zbk = &Bvix_1->Xsb_zbk;
	//memset(&K_m_prom, 0, sizeof(K_m_prom_t));

	Xsb_zbk->p_km1 = Control_ZBK_0(Nstrok_m1, Bvix_1->K_m1.n, &Bvix_1->K_m1.p_pm);
	if(Xsb_zbk->p_km1 == 2)
		memcpy(&K_m_prom->K_m1, &Bvix_1->K_m1, sizeof(K_m1_t));

	Xsb_zbk->p_km4 = Control_ZBK_0(Nstrok_m4, Bvix_1->K_m4.n, &Bvix_1->K_m4.p_pm);
	if(Xsb_zbk->p_km4 == 2)
		memcpy(&K_m_prom->K_m4, &Bvix_1->K_m4, sizeof(K_m4_t));

	Xsb_zbk->p_km8 = Control_ZBK_0(Nstrok_m8, Bvix_1->K_m8.n, &Bvix_1->K_m8.p_pm);
	if(Xsb_zbk->p_km8 == 2)
	{
		n_p_zap = Bvix_1->K_m8.n / Nstrok_m8;
		K_m_prom->K_m8.n = Bvix_1->K_m8.n - n_p_zap * Nstrok_m8;
		memcpy(&K_m_prom->K_m8.M, &Bvix_1->K_m8.M[n_p_zap], sizeof(unsigned char) * L_str_zbk * K_m_prom->K_m8.n);
	}

	Xsb_zbk->p_km9 = Control_ZBK_0(Nstrok_m9, Bvix_1->K_m9.n, &Bvix_1->K_m9.p_pm);
	if(Xsb_zbk->p_km9 == 2)
	{
		n_p_zap = Bvix_1->K_m9.n / Nstrok_m9;
		K_m_prom->K_m9.n = Bvix_1->K_m9.n - n_p_zap * Nstrok_m9;
		memcpy(&K_m_prom->K_m9.M, &Bvix_1->K_m9.M[n_p_zap], sizeof(unsigned char) * L_str_zbk * K_m_prom->K_m9.n);
	}

	Xsb_zbk->p_km14 = Control_ZBK_0(Nstrok_m14, Bvix_1->K_m14.n, &Bvix_1->K_m14.p_pm);
	if(Xsb_zbk->p_km14 == 2)
		memcpy(&K_m_prom->K_m14, &Bvix_1->K_m14, sizeof(K_m14_t));

	Xsb_zbk->p_km22 = Control_ZBK_0(Nstrok_m22, Bvix_1->K_m22.n, &Bvix_1->K_m22.p_pm);
	if(Xsb_zbk->p_km22 == 2)
		memcpy(&K_m_prom->K_m22, &Bvix_1->K_m22, sizeof(K_m22_t));

	Xsb_zbk->p_km23 = Control_ZBK_0(Nstrok_m23, Bvix_1->K_m23.n, &Bvix_1->K_m23.p_pm);
	if(Xsb_zbk->p_km23 == 2)
	{
		n_p_zap = Bvix_1->K_m23.n / Nstrok_m23;
		K_m_prom->K_m23.n = Bvix_1->K_m23.n - n_p_zap * Nstrok_m23;
		memcpy(&K_m_prom->K_m23.M, &Bvix_1->K_m23.M[n_p_zap], sizeof(unsigned char) * L_str_zbk * K_m_prom->K_m23.n);
	}

	Xsb_zbk->p_km28 = Control_ZBK_0(Nstrok_m28, Bvix_1->K_m28.n, &Bvix_1->K_m28.p_pm);
	if(Xsb_zbk->p_km28 == 2)
		memcpy(&K_m_prom->K_m28, &Bvix_1->K_m28, sizeof(K_m28_t));

}
//*************************************************************************************************
void Vosst_inf_mas_ZBK(bvix_1_t *Bvix_1, bvix_3_t *Bvix_3, sd_o1_t *SD1, par_IK15_t *Par_IK15)
{

   	if (Bvix_1->Kpr_t[8].pr_n != 0)
		Vosst_m9(&Bvix_1->K_m9, &Bvix_3->b2sli);//vosst sko_KA
	
	if (Bvix_1->Kpr_t[7].pr_n != 0)
        Vosst_m8(&Bvix_1->K_m8, &Bvix_3->b2sli);//vosst m_sli_or

	if (Bvix_1->Kpr_t[22].pr_n != 0)
	{
		Bvix_3->b2sli.nz_p = Vosst_m23(&Bvix_1->K_m23, Bvix_3->MChI);
		Form_m_sli_p(Bvix_3->MChI, &Bvix_3->b2sli); //vosst m_sli_p
	}

	if (Bvix_1->Kpr_t[13].pr_n != 0)
        Vosst_m14(&Bvix_1->K_m14, &Bvix_3->SIS_BAO_V, Par_IK15);

	Vosst_m4(&Bvix_1->K_m4, &Bvix_3->OK);
	
	Form_buf_upr_UPK(Bvix_3->Tk, &Bvix_3->OK, Bvix_3->MChI, &SD1->buf_upr_UPK);

    if (Bvix_1->Kpr_t[21].pr_n != 0)
		Vosst_m22(&Bvix_1->K_m22, &Bvix_3->cbk_i18);

	if (Bvix_1->Kpr_t[27].pr_n != 0)
		Vosst_m28(&Bvix_1->K_m28, &Bvix_3->cbk_i10);

   
/////////////////////////////////////////////////////////////////////////////////
	if(SD1->fout_ctrl.OUT_PO)
	{
		print_Buf_sli_or_t(&Bvix_3->b2sli, SD1);
    
		print_Buf_sli_p_t(&Bvix_3->b2sli, SD1);

		Print_upr_UPK(SD1->Nk, &SD1->buf_upr_UPK, 0);

		PrintSIS_BAO_V_O1(&Bvix_3->SIS_BAO_V);

		print_Xsb_zbk(&Bvix_1->Xsb_zbk, SD1);
	}
//////////////////////////////////////////////////////////////////////////////////

}

//*************************************************************************************************

void
print_Buf_sli_or_t(b2sli_t *b2sli, sd_o1_t *SD1)
{
	int i,j,k,  Nk = SD1->Nk;
	char fname[24], Tsev[32];
	FILE *f1;

    snprintf(fname, 24, "b2sli_or_O1.xls");
    if (!SD1->fout_ctrl.Sli_or || (f1 = fopen(fname,
            (SD1->fout_init.Sli_or)? "a+": "w")) == NULL)
        return;

    if (!SD1->fout_init.Sli_or) {
        SD1->fout_init.Sli_or = 1;
        fprintf(f1,"Nk\tTsev\t");

	    for(i = 0; i < 9; i++)
		    fprintf(f1, "M[%d]\t", i);
	    fprintf(f1,"Omega_KA.X\tOmega_KA.Y\tOmega_KA.Z\tp_ori\tp_vosst\n");
    }


	fprintf(f1,"%d\t", Nk);
	for(j = 0; j < b2sli->nz_or; j++)
	{
		(void) snprintf(Tsev, 32, "%04d.%02d.%02d.%02d:%02d:%05.3lf",
			b2sli->M_SLI_or[j].T_sev.Y, b2sli->M_SLI_or[j].T_sev.M, b2sli->M_SLI_or[j].T_sev.D,
			b2sli->M_SLI_or[j].T_sev.h, b2sli->M_SLI_or[j].T_sev.m, b2sli->M_SLI_or[j].T_sev.s);
		
		for(k = 0; k < 5; k++)
		{
			fprintf(f1,"%s\t", Tsev);
			
			for(i = 0; i < 9; i++)
				fprintf(f1, "%f\t", b2sli->M_SLI_or[j].par_or[k].M[i]);
				
			fprintf(f1,"%e\t%e\t%e\t", b2sli->M_SLI_or[j].par_or[k].Omega_KA.X, b2sli->M_SLI_or[j].par_or[k].Omega_KA.Y,
							b2sli->M_SLI_or[j].par_or[k].Omega_KA.Z);
			fprintf(f1,"%d\t%d\n\t", b2sli->M_SLI_or[j].par_or[k].p_ori, b2sli->M_SLI_or[j].par_or[k].p_vost);
		}
	}
	fprintf(f1,"\n");
    fclose(f1);

}
//*************************************************************************************************

void 
print_Buf_sli_p_t(b2sli_t *b2sli, sd_o1_t *SD1)
{
	int i, Nk = SD1->Nk, j;
	char fname[24], Tsev[32];
	FILE *f1;


    snprintf(fname, 24, "b2sli_p_O1.xls");
    if (!SD1->fout_ctrl.Sli_p || (f1 = fopen(fname,
            (SD1->fout_init.Sli_p)? "a+": "w")) == NULL)
        return;

    if (!SD1->fout_init.Sli_p) {
        SD1->fout_init.Sli_p = 1;
        fprintf(f1,"Nk\tTk\tTsev\tCoor_KA.X\tCoor_KA.Y\tCoor_KA.Z\tV_KA.X\tV_KA.Y\tV_KA.Z\t"
				"sko_KA.X\tsko_KA.Y\tsko_KA.Z\tP_ASN\t");
	    for(i = 0; i < 9; i++)
			fprintf(f1, "M[%d]\t", i);
	    fprintf(f1,"Omega_KA.X\tOmega_KA.Y\tOmega_KA.Z\tS0\t");
	    for(i = 0; i < 9; i++)
			fprintf(f1, "K[%d]\t", i);
	    fprintf(f1,"p_vosst\n");
    }

	for(j = 0; j < b2sli->nz_p; j++)
	{

		(void) snprintf(Tsev, 32, "%04d.%02d.%02d.%02d:%02d:%05.3lf",
			b2sli->M_SLI_p[j].T_sev.Y, b2sli->M_SLI_p[j].T_sev.M, b2sli->M_SLI_p[j].T_sev.D,
			b2sli->M_SLI_p[j].T_sev.h, b2sli->M_SLI_p[j].T_sev.m, b2sli->M_SLI_p[j].T_sev.s);

		fprintf(f1,"%d\t%lf\t%s\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%d\t",
			Nk, SD1->Tk, Tsev,
			b2sli->M_SLI_p[j].Coor_KA.X, b2sli->M_SLI_p[j].Coor_KA.Y, b2sli->M_SLI_p[j].Coor_KA.Z,
			b2sli->M_SLI_p[j].V_KA.X, b2sli->M_SLI_p[j].V_KA.Y, b2sli->M_SLI_p[j].V_KA.Z,
			b2sli->M_SLI_p[j].sko_KA.X, b2sli->M_SLI_p[j].sko_KA.Y, b2sli->M_SLI_p[j].sko_KA.Z,
			(int)b2sli->M_SLI_p[j].P_ASN);
		for(i = 0; i < 9; i++)
			fprintf(f1, "%f\t", b2sli->M_SLI_p[j].M[i]);
		fprintf(f1,"%f\t%f\t%f\t%f\t", 
			b2sli->M_SLI_p[j].Omega_KA.X, b2sli->M_SLI_p[j].Omega_KA.Y,b2sli->M_SLI_p[j].Omega_KA.Z,
			b2sli->M_SLI_p[j].S0);
		for(i = 0; i < 9; i++)
			fprintf(f1, "%f\t", b2sli->M_SLI_p[j].K[i]);
		fprintf(f1,"%d\n", b2sli->M_SLI_p[j].p_vost);
	}

    fclose(f1);
}
//*************************************************************************************************

void 
PrintSIS_BAO_V_O1(sis_bao_v_t *SIS_M)
{
int i, j;
FILE *f1;
double t;
   	
    f1 = fopen("SIS_BAO_V_O1.txt","a+");
    if(SIS_M->Nsis)    
		fprintf(f1, "Nsis = %d\n",SIS_M->Nsis);

    for(j = 0; j < SIS_M->Nsis; j++){
		fprintf(f1, "Ns=%d\n",SIS_M->par_sis_v[j].Ns);
                fprintf(f1, "Nom_s=%d\n",SIS_M->par_sis_v[j].Nom_s);
        fprintf(f1, "Y=%d M=%d D=%d\n",SIS_M->par_sis_v[j].T_sev.Y,SIS_M->par_sis_v[j].T_sev.M,SIS_M->par_sis_v[j].T_sev.D);
        fprintf(f1, "h=%d m=%d s=%f\n",SIS_M->par_sis_v[j].T_sev.h,SIS_M->par_sis_v[j].T_sev.m,SIS_M->par_sis_v[j].T_sev.s);

        t = kds2000(&SIS_M->par_sis_v[j].T_sev);
        fprintf(f1, "t=%f\n",t);
                for(i=0; i< Ns_max; i++){
                fprintf(f1, "c=%c\n",SIS_M->par_sis_v[j].par_s[i].cl);
                fprintf(f1, "t=%d\n",SIS_M->par_sis_v[j].par_s[i].t);
                fprintf(f1, "dt=%d\n",SIS_M->par_sis_v[j].par_s[i].dt);
                fprintf(f1, "XX=%d\n",SIS_M->par_sis_v[j].par_s[i].XX);
                fprintf(f1, "YY=%d\n",SIS_M->par_sis_v[j].par_s[i].YY);
                }

       }
      
fclose(f1);
 }

//*************************************************************************************************

void 
print_Xsb_zbk(xsb_zbk_t *Xsb_zbk, sd_o1_t *SD1)
{
	int i, Nk = SD1->Nk, j;
	char fname[24], Tsev[32];
	FILE *f1;


    snprintf(fname, 24, "Xsb_zbk.xls");
	f1 = fopen(fname, (!SD1->p_newMRZ)? "a+": "w");
        

    if (SD1->p_newMRZ) 
		fprintf(f1,"Nk\tTk\tp_km1\tp_km4\tp_km8\tp_km9\tp_km14\tp_km22\tp_km23\tp_km28\n");


	fprintf(f1,"%d\t%lf\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
			Nk, SD1->Tk, 
			Xsb_zbk->p_km1, Xsb_zbk->p_km4, Xsb_zbk->p_km8, Xsb_zbk->p_km9, 
			Xsb_zbk->p_km14, Xsb_zbk->p_km22, Xsb_zbk->p_km23, Xsb_zbk->p_km28);
		
    fclose(f1);
}

#endif
