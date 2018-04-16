/*
 * СПО СОИ КОУ, модуль ПРА сжатия информации БАО
 *
 * $Revision: 1.0 $
 *
 */

// #define FPO_OUT_TSTAMP

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#if defined _PKOOI_O1 || defined _FORM_IK15

void Opr_par_szh(int L_buf[][5][2], sizeB_t *sizeB,
                 par_kadr_t *par_kadr, par_kadr_t *par_kadr1, int p_fr,
                 int p_szhat, int p_szhat1, int Rezh, Xkadr_t *Xkadr);

void Szhat_Kadr(sizeB_t *sizeB, unsigned int p_szhat, unsigned int *Mlev_gr, int Zots,
    short *Kadr, Xkadr_t *Xkadr, unsigned char *StrBit, int *Mksa, char *Rab);

void Szhat_str_kadr(sizeB_t *sizeB, short *Buf_s, unsigned char *StrBit,
                    unsigned char *Str_up, int *j, int *c_i);

void Print_szhat_kadr(int Nk, short *X, int Nx, int Ny, int p, int *Mksa);

int Bit_to_Str(int size, unsigned char *StrBit, unsigned char *Str);

void Form_Lbuf(int L_buf[][5][2]);

void Form_bl_1(short *Buf_s1, int n_amp, short *A0, int *Pd_n,
               int *p_bl1, int *i_d, unsigned char *D, unsigned char Zn[16]);

void Zap_KS(int *i, unsigned char *Str_up, unsigned int KS);

int unsigned CRC32(int unsigned magic, unsigned char *STR, int L);

void Vib_inf_str(int p_fkp4, int p_szhat, short *Kadr, Xkadr_t *Xkadr, sizeB_t *sizeB, int Zots,
    int zlev_gr_pol, int j_ots, int i_str, short *Buf_s, unsigned char *StrBit);

void Str_93(par_BSI_t *Par_szhat, par_IK15_t *Par_IK15,
            unsigned char *kadr_IK15);
int
sdvig_93_str_vlev(unsigned char *Str, int p, unsigned char *Str_out);

void
up_str_93_in_IK15(par_IK15_t *Par_IK15, unsigned char *kadr_IK15, unsigned char *P, int pos_ik15);

int _4x10_in_5x8(int size_8, unsigned char *Str_up, unsigned char *Str8);

//******************************************************************************
void UPR_szhat(sd_o1_t *SD1,
    par_kadr_t *par_kadr, par_kadr_t *par_kadr1, par_IK15_t *Par_IK15,
    par_BSI_t *Par_szhat,
    short *X, short *X1, unsigned char *kadr_IK15, char *Rab)
{
    int Rezh, kol, i;
    unsigned char *SI;
    Xkadr_t *Xkadr;
    sizeB_t *sizeB;
    int *Mksa;
    L_buf_t *L_buf;
    unsigned int Rab_len = 0;

    DEF_TSTAMP();

    /* L_buf
      1. [0] - Buf_s; [1] - Buf_s_up; [2] - StrBit; [3] - SI
      2. [] Rezh; 3. p_szhat
    */

    RABALLOC_0(Xkadr, Xkadr_t, 2);
    RABALLOC_0(sizeB, sizeB_t, 1);
    RABALLOC_0(Mksa, int, Ny_max);
    RABALLOC_0(L_buf, L_buf_t, 1);
    RABALLOC(SI, unsigned char, Par_IK15->Bsi * (Par_IK15->Scon_bao - Par_IK15->Snach_bao + 1));

    GET_TSTAMP();

    Form_Lbuf(*L_buf);

    Rezh = Par_szhat->Rezh;

    Opr_par_szh(*L_buf, sizeB, par_kadr, par_kadr1, Par_szhat->p_fr,
        Par_szhat->p_szhat, Par_szhat->p_szhat1, Rezh, Xkadr);

    kol = Xkadr[0].n2 - Xkadr[0].n1;

    memset(SI, 0, kol * (Par_IK15->Scon_bao - Par_IK15->Snach_bao + 1));

    Str_93(Par_szhat, Par_IK15, kadr_IK15);

	if (Rezh == A2_bsi)
		Szhat_Kadr(sizeB, Par_szhat->p_szhat1, (Par_szhat->p_fr)? NULL: Par_szhat->Mlev_gr1,
            (X1)? getZots(par_kadr1): getZots(par_kadr), (X1)? X1: X, Xkadr, SI, Mksa, Rab + Rab_len);
	else
		Szhat_Kadr(sizeB, Par_szhat->p_szhat, Par_szhat->Mlev_gr, getZots(par_kadr), X, Xkadr, SI, Mksa,  Rab + Rab_len);

    for (i = Par_IK15->Snach_bao; i <= Par_IK15->Scon_bao; i++) {
        memcpy(kadr_IK15 + Par_IK15->B * i + Xkadr[0].n1,
               SI + (i - Par_IK15->Snach_bao)*kol, kol);
    }
    if (Rezh == A4_bsi) {
        sizeB->s = sizeB->s1;
        sizeB->bit = sizeB->bit1;
        sizeB->si = sizeB->si1;

        kol = Xkadr[1].n2 - Xkadr[1].n1;

		memset(SI, 0, kol * (Par_IK15->Scon_bao - Par_IK15->Snach_bao + 1));

		Szhat_Kadr(sizeB, Par_szhat->p_szhat1, (Par_szhat->p_fr)? NULL: Par_szhat->Mlev_gr1, getZots(par_kadr1),
            X1, Xkadr + 1, SI, Mksa, Rab + Rab_len);

        for (i = Par_IK15->Snach_bao; i <= Par_IK15->Scon_bao; i++) {
                memcpy(kadr_IK15 + Par_IK15->B * i + Xkadr[1].n1,
                       SI + (i - Par_IK15->Snach_bao)*kol, kol);
        }
    }

    OUT_TSTAMP("TS", "SZH");

	Print_szhat_kadr(SD1->Nk, X1, Xkadr[0].Nots, Xkadr[0].Nstr_k, 0, /*Mksa*/NULL);

#ifdef _PRINT_X
	Print_XL(4608, 2038, X, SD1->Nk,SD1->Tk);
#endif

}





//******************************************************************************
void Szhat_Kadr(sizeB_t *sizeB, unsigned int p_szhat, unsigned int *Mlev_gr, int Zots,
    short *Kadr, Xkadr_t *Xkadr, unsigned char *SI, int *Mksa, char *Rab)
{
    int i, i_pol, j, j_ots, i_str;
    short *Buf_s;
    unsigned char *StrBit, *Str_up, *STR, *Str_out;
    int c_A, c_str, c_i, *I;
    double koef_sj, K_sj;
    int Nstr, zlev_gr_pol = 0;
    unsigned int Rab_len = 0;
    FILE *f;

    RABALLOC_0(Buf_s, short, sizeB->s / 2);
    RABALLOC_0(StrBit, unsigned char, sizeB->s * 10 / 2);
    RABALLOC_0(Str_up, unsigned char, sizeB->si * 8);
    RABALLOC_0(STR, unsigned char, sizeB->si * 8);
    RABALLOC_0(Str_out, unsigned char, sizeB->si);
    RABALLOC_0(I, int, Xkadr->Nstr_k);

	//f = fopen("Buf_s0.xls", "w+");
 // fclose(f);
    c_str = 0;
    koef_sj = 0.0;
    for (i_pol = 0; i_pol < Xkadr->npol; i_pol++) {
        j_ots = i_pol * Xkadr->Nstr * Xkadr->Nots;
        Nstr = Xkadr->Nstr;
       	if (Mlev_gr) /* Не ФКПЧ */
            zlev_gr_pol = Mlev_gr[i_pol];
        if (i_pol == Xkadr->npol - 1)
            Nstr = (Xkadr->Nstr_k - i_pol * Xkadr->Nstr);

        for (i_str = 0; i_str < Nstr; i_str++) {
            Vib_inf_str((!Mlev_gr) && (!p_szhat), p_szhat, Kadr, Xkadr, sizeB, Zots, zlev_gr_pol, j_ots, i_str, Buf_s, StrBit);

            if (p_szhat) {
                Szhat_str_kadr(sizeB, Buf_s, StrBit, Str_up, &c_A, &c_i);
                Mksa[c_str] = c_A;
                I[c_str] = c_i;
                c_str++;
                c_i = sizeB->si / 5;
                c_i *= 5;
                c_i *= 8;
                j = _4x10_in_5x8(c_i, Str_up, STR);
            } else {
                
                j = sizeB->s * 10 / 2;
                if (j > sizeB->si * 8)
                    j = sizeB->si * 8;

				j = _4x10_in_5x8(j, StrBit, STR);
				Mksa[c_str] = sizeB->s / 2;
				c_str++;
			}

            if (j > sizeB->si * 8)
                j = sizeB->si * 8;
            j = Bit_to_Str(j, STR, Str_out);

            memcpy(SI + (i_pol * Xkadr->Nstr + i_str) * sizeB->si, Str_out, sizeB->si);
        } //i_str
    } //i_pol


  if (p_szhat) {
    koef_sj = 0;
    for (i = 0; i < c_str; i++) {
        K_sj = (10 * (double)Mksa[i]) / I[i];
        koef_sj += K_sj;
    }
    koef_sj = koef_sj / c_str;

    f = fopen("Koeff_szhat.xls", "a+");
   if (f != NULL) {
    fprintf(f, "%lf\t", koef_sj);

    koef_sj = 0;
    for (i = 0; i < c_str; i++)
        koef_sj += Mksa[i];

    c_i = 0;
    for (i = 0; i < c_str; i++)
        c_i += I[i];

    fprintf(f, "%lf\t", (koef_sj*10) / c_i);

    fprintf(f, "%lf\t", koef_sj / (Xkadr->Nstr_k*Xkadr->Nots));

    c_i = sizeB->si / 5;
    c_i *= 5;
    c_i *= 8;
    koef_sj = 0;
    for (i = 0; i < c_str; i++)
        koef_sj += (c_i - I[i]);

    fprintf(f, "%lf\n", koef_sj / (c_i*(Xkadr->Nstr_k)));
    fclose(f);
  }
  }
}


//******************************************************************************

unsigned char Zn[16], D[16*6], Str_up8[4648];
// short Buf_s1[16];

void Szhat_str_kadr(sizeB_t *sizeB, short *Buf_s, unsigned char *StrBit,
                    unsigned char *Str_up, int *j, int *c_i)
{
    int i, k, i_b, j1, izp, N_0, Pd, Pd_n, p_bl1;
    int i_d, n_amp, s_up;
	unsigned int  KS;
    short A0;

    k = Pd = 0;
    memset(Str_up, 0, sizeB->si * 8);
    memset(Str_up8, 0, sizeB->si);

    *j = 0;
    A0 = Buf_s[0];
    memcpy(Str_up, StrBit, 10);
    *c_i = 0;
    i_b = 0;
    n_amp = KS = 0;
    i = 10;
	(*j)++;
	i_b += 10;
    s_up = sizeB->si / 5;
    s_up *= 5;
    s_up *= 8;
    s_up -= 40;
    do {
        n_amp = ((*j + 16) < sizeB->s / 2) ? 16 : (sizeB->s / 2 - *j);
//        memcpy(Buf_s1, Buf_s + *j, n_amp*sizeof(short));

        Form_bl_1(Buf_s + *j, n_amp, &A0, &Pd_n, &p_bl1, &i_d, D, Zn);

        if (!p_bl1) {
            if (Pd != 4) {
                if (i >= s_up)
                    break;

                Str_up[i] = 1;
                i += 1;

                if (i + 9 >= s_up)
                    break;

                Pd = 4;
                i += 9;
            }

            k = n_amp * 10;
            if (i + k >= s_up) {
                n_amp = (s_up - i) / 10;
                if (n_amp < 1)
                    break;
                k = n_amp * 10;
            }

            memcpy(Str_up + i, StrBit + i_b, k);
            i += k;
            i_b += k;
            *j += n_amp;

        } else { //8
            if (Pd == 4) {
                if (i >= s_up)
                    break;

                k = min(10, s_up - i);
                for (j1 = 0; j1 < k; j1++)
                    Str_up[i + j1] = 1;
                i += j1;
            }

            if (i >= s_up)
                break;

            k = min(3, s_up - i);
            for (j1 = 0; j1 < k; j1++)
                Str_up[i + j1] = (Pd_n >> (2 - j1)) & 0x01;
            i += j1;
            Pd = Pd_n;

            if (i >= s_up)
                break;

            izp = min(s_up - i, i_d);

            memcpy(Str_up + i, D, izp);
            i += izp;

            if (izp < i_d || i >= s_up)
                break;

            N_0 = 10 - (izp + 3 - (int)((izp + 3) / 10) * 10);
            izp = min(N_0, s_up - i);
            i += izp;

            if (i >= s_up)
                break;

            k = min(8, s_up - i);
            memcpy(Str_up + i, Zn, k);
            i += k + 2;

            if (i >= s_up)
                break;

            k = min(8, s_up - i);
            memcpy(Str_up + i, Zn + 8, k);
            i += k + 2;

            if (k < 8)
                break;

            *j += n_amp;

            i_b += n_amp * 10;
        }

    } while (*j < sizeB->s / 2);

    *c_i = i;

    i = Bit_to_Str(sizeB->si * 8, Str_up, Str_up8);
	/*f = fopen("Str_up8", "wb");
	fwrite(Str_up8, 1, sizeB->si, f);
	fclose(f);
	*/
    KS = CRC32(0x4C11DB7, Str_up8, s_up / 8);
    Zap_KS(&s_up, Str_up, KS);
}

//******************************************************************************
void Form_bl_1(short *Buf_s1, int n_amp, short *A0,
               int *Pd_n, int *p_bl1, int *i_d, unsigned char *D, unsigned char Zn[16])
{
    int d_max, j, i, f_d, d[16];
    short At;

    d_max = *p_bl1 = *i_d = *Pd_n = 0;
    memset(D, 0, 16 * 6 * sizeof(unsigned char));

    At = *A0;

    for (i = 0; i < n_amp; i++) {
        if ((d[i] = Buf_s1[i] - At) < 0) {
            d[i] = - d[i];
            Zn[i] = 1;
        } else
            Zn[i] = 0;
        if (d_max < d[i])
            d_max = d[i];
        At = Buf_s1[i];
    }

    if (d_max < 64) {
        if (d_max < 8)
            f_d = 3;
        else
            if (d_max < 16)
                f_d = 4;
            else
                if (d_max < 32)
                    f_d = 5;
                else
                    f_d = 6;
    } else {
        *Pd_n = 4;
        f_d = 7;
    }
    if (f_d <= 6) {
        *i_d = f_d * n_amp;
        *p_bl1 = 1;
        *Pd_n = f_d - 3;

        for (i = 0; i < n_amp; i++)
            for (j = 0; j < f_d; j++)
                D[i*f_d + j] = (d[i] >> (f_d - j - 1)) & 0x01;
    }

    *A0 = At;
}

//******************************************************************************
void Zap_KS(int *i, unsigned char *Str_up, unsigned int KS)
{
    int j1, i1;

    for (j1 = 0; j1 < 4; j1++)
        for (i1 = 0; i1 < 8; i1++)
//            Str_up[*i + j1*10 + i1] = (KS >> (32 - i1 - j1 * 8 - 1)) & 0x01;
            Str_up[*i + j1 * 10 + i1] = (KS >> (j1 * 8 + 7 - i1)) & 0x01;

    *i += 40;


}

//******************************************************************************
void Vib_inf_str(int p_fkp4_n_szh, int p_szhat, short *Kadr, Xkadr_t *Xkadr,
                 sizeB_t *sizeB, int Zots, int zlev_gr_pol, int j_ots, int i_str,
                 short *Buf_s, unsigned char *StrBit)
{
    int j_ots_str, SizeB_s, SizeB_s_f;
    int i, j;

    j_ots_str = i_str * Xkadr->Nots + zlev_gr_pol * Zots;

    SizeB_s = (Xkadr->Nots - zlev_gr_pol * Zots) * sizeof (short);
	
	SizeB_s_f = sizeB->s / 3;

	if(p_fkp4_n_szh)
	{
		for(i = 0; i < 3; i++)
			if (SizeB_s >= SizeB_s_f / 2)
				memcpy(Buf_s + i * (SizeB_s_f / 2), Kadr + j_ots + j_ots_str + i * 1328, SizeB_s_f);
			else {
			memcpy(Buf_s + i * (SizeB_s_f / 2), Kadr + j_ots + j_ots_str + i * 1328, SizeB_s);
			memset((char *)Buf_s + i * (SizeB_s_f / 2) + SizeB_s, 0, SizeB_s_f - SizeB_s);
		}
	}
	else
	{
		if (SizeB_s >= sizeB->s)
			memcpy(Buf_s, Kadr + j_ots + j_ots_str, sizeB->s);
		else {
			memcpy(Buf_s, Kadr + j_ots + j_ots_str, SizeB_s);
			memset((char *)Buf_s + SizeB_s, 0, sizeB->s - SizeB_s);
		}
	}

	if(p_szhat)
		for (i = 0; i < sizeB->s / 2; i++)
			if(Buf_s[i] == 1023)
				Buf_s[i] =  1022;

    for (i = 0; i < sizeB->s / 2; i++)
        for (j = 0; j < 10; j++)
            StrBit[j + i*10] = (Buf_s[i] >> (10 - j - 1)) & 0x01;

}

//******************************************************************************
void Str_93(par_BSI_t *Par_szhat, par_IK15_t *Par_IK15, unsigned char *kadr_IK15)
{
    unsigned char P[15];
#ifdef _UP2DATE_IK15
    unsigned char lg3_4;
#endif
	short i, j;
	str_93_t str_93;

	memset(&str_93, 0, sizeof(str_93));
	memset(&P, 0, 15 * sizeof(unsigned char));

	str_93.p_fr = Par_szhat->p_fr;
	str_93.p_szhat = Par_szhat->p_szhat;
	str_93.Rezh = Par_szhat->Rezh;

	//Формирование 88 бит массива левых границ
	j = 0;
	for (i = 0; i < Npol_max; i++)
	{
#ifndef _UP2DATE_IK15
		if (!(i % 2))
			str_93.Mlev_gr[j].mlev_gr = (Par_szhat->Mlev_gr[i] & 0xf) << 4;
		else {
			str_93.Mlev_gr[j].mlev_gr |= Par_szhat->Mlev_gr[i] & 0xf;
			j++;
		}
#else
        if (i % 2) {
			str_93.Mlev_gr[j].mlev_gr = (lg3_4 << 6) | (Par_szhat->Mlev_gr[i] << 2);
        } else {
            lg3_4 = Par_szhat->Mlev_gr[i] & 0x3;
            if (i == 0)
                str_93.mlev_gr6_7 = Par_szhat->Mlev_gr[i] >> 2;
            else {
                str_93.Mlev_gr[j].mlev_gr |= (Par_szhat->Mlev_gr[i] >> 2);
                j++;
                if (i == Npol_max - 1)
                    str_93.Mlev_gr[j].mlev_gr = (lg3_4 << 6);
            }
		}
#endif
	}

	//str_93.p_fr_cbk: 1;
	//str_93.p_fr_bs: 1;
	//str_93.p_osh: 1;
	//str_93.f_osh: 1;
	//str_93.n_1_str_sb_1: 8;
	//str_93.n_1_str_sb_2: 5;
	//str_93.sp_osh_1_str: 1;
	//str_93.f_osh_dl: 1;
	//str_93.f_osh_razv: 1;

	memcpy(&P, &str_93, sizeof(str_93));

	up_str_93_in_IK15(Par_IK15, kadr_IK15, P, 76);

	up_str_93_in_IK15(Par_IK15, kadr_IK15, P, 278);

	up_str_93_in_IK15(Par_IK15, kadr_IK15, P, 480);

	//UPK
	memset(&str_93, 0, sizeof(str_93));
	memset(&P, 0, 15 * sizeof(unsigned char));

	str_93.p_fr = Par_szhat->p_fr;
	str_93.p_szhat = Par_szhat->p_szhat1;
	str_93.Rezh = Par_szhat->Rezh;

	//Формирование 88 бит массива левых границ
	j = 0;

	for(i = 0; i < Npol_max; i++)
	{
#ifndef _UP2DATE_IK15
		if(! (i % 2))
			str_93.Mlev_gr[j].mlev_gr = (Par_szhat->Mlev_gr1[i] & 0xf) << 4;
		else
		{
			str_93.Mlev_gr[j].mlev_gr |= Par_szhat->Mlev_gr1[i] & 0xf;
			j++;
		}
#else
        if (i % 2) {
			str_93.Mlev_gr[j].mlev_gr = (lg3_4 << 6) | (Par_szhat->Mlev_gr1[i] << 2);
        } else {
            if (i == 0)
                str_93.mlev_gr6_7 = Par_szhat->Mlev_gr1[i] >> 2;
            else
                str_93.Mlev_gr[j].mlev_gr |= (Par_szhat->Mlev_gr1[i] >> 2);
            lg3_4 = Par_szhat->Mlev_gr1[i] & 0x3;
			j++;
            if (i == Npol_max - 1)
                str_93.Mlev_gr[j].mlev_gr = (lg3_4 << 6);
		}
#endif
	}

	//str_93.p_fr_cbk: 1;
	//str_93.p_fr_bs: 1;
	//str_93.p_osh: 1;
	//str_93.f_osh: 1;
	//str_93.n_1_str_sb_1: 8;
	//str_93.n_1_str_sb_2: 5;
	//str_93.sp_osh_1_str: 1;
	//str_93.f_osh_dl: 1;
	//str_93.f_osh_razv: 1;

	memcpy(&P, &str_93, sizeof(str_93));

	up_str_93_in_IK15(Par_IK15, kadr_IK15, P, 1492);

	up_str_93_in_IK15(Par_IK15, kadr_IK15, P, 1694);

	up_str_93_in_IK15(Par_IK15, kadr_IK15, P, 1896);
}

//******************************************************************************
int _4x10_in_5x8(int size_8, unsigned char *Str_up, unsigned char *Str8)
{
    int k, j = 0;
    unsigned short *s5;

    do {
        s5 = (unsigned short *)(Str8 + j + 32);
        for (k = 0; k < 4; k++) {
            memcpy(Str8 + j, Str_up, 8);
            j += 8;
            Str_up += 8;
            s5[3 - k] = *(unsigned short *)(Str_up);
            Str_up += 2;
        }
        j += 8; // s5
    } while (j <= size_8 - 40);

    if (j < size_8)
        memset(Str8 + j, 0, size_8 - j);

    return j;
}

//******************************************************************************
int
sdvig_93_str_vlev(unsigned char *Str, int p, unsigned char *Str_out)
{
	int size_str_out, size_str = 15;
	int i;

	memset(Str_out, 0, size_str * sizeof(unsigned char));
	size_str_out = (p != 1) ? (size_str) : size_str + 1;

	Str_out[0] = (Str[0] >> (8 - p));
	for(i = 1; i < size_str_out; i++)
		//Str_out[i] = (Str[i] << (8 - p)) | (Str[i + 1] >> (8-p));
		Str_out[i] = (Str[i - 1] << p) | (Str[i] >> (8 - p));
	Str_out[i] = (Str[i] << p);

	return size_str_out;

}
//******************************************************************************
void
up_str_93_in_IK15(par_IK15_t *Par_IK15, unsigned char *kadr_IK15, unsigned char *P, int pos_ik15)
{
	int pos, p, size_P1;
	unsigned char P1[15 + 1];

#ifdef _UP2DATE_IK15
	pos = pos_ik15 / 8;
	p = pos_ik15 - (pos) * 8;
    p = 8 - p;
#else
	pos = pos_ik15 / 8 + 1;
	p = pos_ik15 - (pos - 1) * 8;
#endif

	memset(P1, 0, sizeof(P1));

	size_P1 = sdvig_93_str_vlev(P, p, P1);

    kadr_IK15[92*Par_IK15->B + Par_IK15->Bnach_si + pos] |= P1[0] ;
	memcpy(kadr_IK15 + 92*Par_IK15->B + Par_IK15->Bnach_si + pos + 1, P1 + 1, size_P1 - 1);

	kadr_IK15[92*Par_IK15->B + Par_IK15->Bnach_si + pos + 1 + size_P1] |= P[size_P1 - 1];
}

#endif
