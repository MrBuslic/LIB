
#include "../fpo/structs.h"

#if defined  _PKOOI_O1 || defined _PKOOI_O2

void Opr_par_szh(int L_buf[5][5][2], sizeB_t *sizeB,
                 par_kadr_t *par_kadr, par_kadr_t *par_kadr1,int p_fr,
                 int p_szhat, int p_szhat1, int Rezh, Xkadr_t *Xkadr);

void Vosst_Kadr(par_BSI_t *Par_szhat, int Zots, par_IK15_t *Par_IK15,
    sizeB_t *sizeB, Par_vos_t *Par_vos, int Rezh, double Tk, unsigned char *SI,
    Xkadr_t *Xkadr, Mvos_t *Mvos, Xszhat_t *Xszhat, short *Kadr, unsigned char *Psb_fr, char *Rab);

void Vosst_str_kadr(sizeB_t *sizeB, short *Buf_s, unsigned char *Str_up, int Nots_pol, int *sBuf);

int unsigned CRC32(int unsigned magic, unsigned char *STR, int L);

void Form_Lbuf(int L_buf[5][5][2]);

void Read_KS(int s_up, unsigned char *Str_up, unsigned int *KS);

void Print_szhat_kadr(int Nk, short *X, int Nx, int Ny, int p, int *Mksa);

int Bit_to_Str(int size, unsigned char *StrBit, unsigned char *Str);

void
From_Str_93(par_IK15_t *Par_IK15, unsigned char *kadr_IK15, out_vosst_k_t *out_vosst_k);

void
rasp_str_93_from_IK15(par_IK15_t *Par_IK15, unsigned char *kadr_IK15, unsigned char *P, int pos_ik15);

int
control_str_93(str_93_t *str_93, short *n);


//******************************************************************************

void UPR_vosst(int Nk, double Tk, int X0, int X0_1,
			par_kadr_t *par_kadr, par_kadr_t *par_kadr1, par_IK15_t *Par_IK15,
            short *X, short *X1, out_vosst_k_t *out_vosst_k,
			unsigned char *kadr_IK15, char *Rab)
{
    Xkadr_t *Xkadr;
    sizeB_t *sizeB;
    int L_buf[5][5][2], Rzh, i, kol;
    unsigned char *SI;
    unsigned int Rab_len = 0;

    RABALLOC_0(Xkadr, Xkadr_t, 2);
    RABALLOC_0(sizeB, sizeB_t, 1);

	RABALLOC(SI, unsigned char, Par_IK15->Bsi * (Par_IK15->Scon_bao - Par_IK15->Snach_bao + 1));

	memset(&out_vosst_k->par_BSI[0], 0, sizeof(par_BSI_t));
	memset(&out_vosst_k->par_BSI[1], 0, sizeof(par_BSI_t));

    From_Str_93(Par_IK15, kadr_IK15, out_vosst_k);

    Rzh = max(out_vosst_k->par_BSI[0].Rezh, out_vosst_k->par_BSI[1].Rezh);

    if (Rzh != A1_bsi && Rzh != A2_bsi && Rzh != A4_bsi) {
        printf("Error UPR_vosst(): IK15 Rezh(%d) Rzh != A1_bsi && Rzh != A2_bsi && Rzh != A4_bsi\n", Rzh);
        return;
    }

    Form_Lbuf( L_buf);

    Opr_par_szh(L_buf, sizeB, par_kadr, (par_kadr1 != NULL) ? par_kadr1 : NULL,
            out_vosst_k->par_BSI[1].p_fr,out_vosst_k->par_BSI[0].p_szhat, out_vosst_k->par_BSI[1].p_szhat,
            Rzh, Xkadr);

    kol = Xkadr[0].n2 - Xkadr[0].n1;

    for (i = Par_IK15->Snach_bao; i <= Par_IK15->Scon_bao; i++) {
        memcpy(SI + (i - Par_IK15->Snach_bao) * kol, kadr_IK15 + Par_IK15->B * i + Xkadr[0].n1, kol);
    }

    memset(out_vosst_k->Psb_fr, 0, size_Psb_fr * sizeof(unsigned char));

	    /* Подложка кадра*/
	for(i = 0; i < Ny_max * Nx_max; i++)
	{
		X[i] = X0;
		X1[i] = X0_1;
	}

	if (Rzh == A2_bsi)
		Vosst_Kadr(&out_vosst_k->par_BSI[1], getZots(par_kadr1), Par_IK15, sizeB,
            out_vosst_k->Par_vos_u, Rzh, Tk, SI, &Xkadr[0],
            &out_vosst_k->Mvos_u, &out_vosst_k->Xszhat_u, X1, out_vosst_k->Psb_fr, Rab + Rab_len);
	else
		Vosst_Kadr(&out_vosst_k->par_BSI[0], getZots(par_kadr), Par_IK15, sizeB,
            out_vosst_k->Par_vos_s, Rzh, Tk, SI, &Xkadr[0],
            &out_vosst_k->Mvos_s, &out_vosst_k->Xszhat_s, X, out_vosst_k->Psb_fr, Rab + Rab_len);

	if (Rzh == A4_bsi)
	{
       sizeB->s = sizeB->s1;
       sizeB->bit = sizeB->bit1;
       sizeB->si = sizeB->si1;

	   kol = Xkadr[1].n2 - Xkadr[1].n1;

       for (i = Par_IK15->Snach_bao; i <= Par_IK15->Scon_bao; i++) {
         memcpy(SI + (i - Par_IK15->Snach_bao) * kol, kadr_IK15 + Par_IK15->B * i + Xkadr[1].n1, kol);
	   }

	   Vosst_Kadr(&out_vosst_k->par_BSI[1], getZots(par_kadr1), Par_IK15, sizeB,
           out_vosst_k->Par_vos_u, Rzh, Tk, SI, &Xkadr[1],
           &out_vosst_k->Mvos_u, &out_vosst_k->Xszhat_u, X1, &out_vosst_k->Psb_fr[Ny_max], Rab + Rab_len);
	}
	Print_szhat_kadr(Nk, X1, Xkadr[0].Nots, Xkadr[0].Nstr_k, 1, NULL); //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
}

//******************************************************************************
void
Vosst_Kadr(par_BSI_t *Par_szhat, int Zots, par_IK15_t *Par_IK15,
    sizeB_t *sizeB, Par_vos_t *Par_vos, int Rezh, double Tk, unsigned char *SI,
    Xkadr_t *Xkadr, Mvos_t *Mvos, Xszhat_t *Xszhat, short *Kadr, unsigned char *Psb_fr, char *Rab)
{
    int i, j, k, l, i_str, n_str, i_pol, n_pol, sBuf = 0, max_sb, off_pol, p_ks, c_up, s_up;
    short *Buf_s;
    unsigned char *Str_up, *pStr_up, *STR, *Str_out, *Str_up8;
    unsigned short *s5;
    unsigned int KS, KS_in;
    unsigned int Rab_len = 0;

    RABALLOC_0(Buf_s, short, sizeB->s/2);
    RABALLOC_0(Str_up, unsigned char, sizeB->si * 8);
    RABALLOC_0(STR, unsigned char, sizeB->si * 8);
    RABALLOC_0(Str_up8, unsigned char, sizeB->si);

    j = 0;
    p_ks = 0;
    max_sb = 0;

    Mvos->tk = Xszhat->tk = Tk;
    Mvos->Rezh = Rezh;

	n_pol = (Xkadr->Nstr_k + Xkadr->dNstr_k + Xkadr->Nstr - 1) / Xkadr->Nstr;

    for (i_pol = 0; i_pol < n_pol; i_pol++) {
        off_pol = Par_szhat->Mlev_gr[i_pol] * Zots;
        (Par_vos + i_pol)->n_ots = Xkadr->Nots;
        (Par_vos + i_pol)->nots_min = 10000;
        (Par_vos + i_pol)->nots_max = off_pol;

		n_str = (i_pol + 1) * Xkadr->Nstr;
		if (n_str > Xkadr->Nstr_k + Xkadr->dNstr_k)
		    n_str = Xkadr->Nstr_k + Xkadr->dNstr_k;

      for (i_str = i_pol * Xkadr->Nstr; i_str < n_str; i_str++) {

        if (i_str < Xkadr->Nstr_k) {
            Str_out = SI + i_str * sizeB->si;
            for (i = 0; i < sizeB->si; i++)
                for (l = 0; l < 8; l++)
                    STR[i * 8 + l] = (Str_out[i] >> (8 - l - 1)) & 0x01;

            //5x8 in 4x10
            c_up = 0;
            k = 0;
            pStr_up = Str_up;
            s_up = sizeB->si * 8 - 40;
            do {
                s5 = (unsigned short *)(STR + c_up + 32);

                for (k = 0; k < 4; k ++) {
                    memcpy(pStr_up, STR + c_up + k * 8, 8);
                    pStr_up += 8;
                    *(unsigned short *)(pStr_up) = s5[3 - k];
                    pStr_up += 2;
                }
                c_up += 40;
            } while (c_up <= s_up);

            if (Par_szhat->p_szhat == 1) { //вычисление контр. суммы

                i = Bit_to_Str(sizeB->si * 8, Str_up, Str_up8);
                s_up = sizeB->si / 5;
                s_up *= 5;
                s_up *= 8;
                s_up -= 40;
                KS = CRC32(0x4C11DB7, Str_up8, s_up / 8);
                Read_KS(s_up, Str_up, &KS_in);

                if (KS == KS_in)
                    Vosst_str_kadr(sizeB, Buf_s, Str_up, Xkadr->Nots - off_pol, &sBuf);
                else {
                    Xszhat->s_str++;
                    Xszhat->psb_str[i_str] = 1;
                    if ((i_str != 0) && (Xszhat->psb_str[i_str - 1] == 1))
                        Xszhat->m_str++;
                    else {
                        max_sb = max(Xszhat->m_str, max_sb);
                        Xszhat->m_str = 0;
                    }

					//Сбойные фреймы
					if (!Par_szhat->p_fr)
						Psb_fr[i_str] = 0xff;
					else
						Psb_fr[(int)(i_str / 4)] |= 0x3 << (6 - 2 * i_str);

					continue;
                }
            } else {
                memset(Buf_s, 0, sizeB->s);
                for (i = 0; i < sizeB->s / 2; i++)
                {
					if ((i + 1) * 10 > c_up)
						break;
					for (j = 0; j < 10; j++)
						Buf_s[i] = Buf_s[i] | ((Str_up[j + i * 10] & 0x01) << (10 - j - 1));

					/*if(Buf_s[i] == Aok)
						break;*/
				}
                sBuf = i;
                if (off_pol + sBuf > Xkadr->Nots)
                    sBuf = Xkadr->Nots - off_pol;
                sBuf *= 2;
            }

			(Par_vos + i_pol)->nots_min = min((Par_vos + i_pol)->nots_min, sBuf / 2);
            (Par_vos + i_pol)->nots_max = max((Par_vos + i_pol)->nots_max, sBuf / 2);
            (Par_vos + i_pol)->n_ots = off_pol;
			
			if(Par_szhat->p_fr && !Par_szhat->p_szhat)
				for(i = 0; i < 3; i++)
					memcpy(Kadr + i_str * Xkadr->Nots + off_pol + i * 1328, Buf_s + i * sBuf / 3 / 2, sBuf / 3);
			else 
				memcpy(Kadr + i_str * Xkadr->Nots + off_pol, Buf_s, sBuf);
        }
	  }
    }
}

//******************************************************************************
void Vosst_str_kadr(sizeB_t *sizeB, short *Buf_s, unsigned char *Str_up, int Nots_pol, int *sBuf)
{
    int i, i1, i_str, j, id, k, Atek, Pd, Ap, l;
    int c_end = 0, n_amp;
    int d[16];

    i_str = sizeB->si / 5;
    i_str *= 5;
    i_str *= 8;
    i_str -= 40;

    k = 0;

    memset(Buf_s, 0, sizeB->s);

    for (i1 = 0, i = 0; i < 10; i1++, i++)
        Buf_s[k] = Buf_s[k] | (Str_up[i1] << (10 - i - 1));

    Atek = Buf_s[k];
    k++;

    do {
		n_amp = ((sizeB->s/2 - k) >= 16) ? 16 : sizeB->s/2 - k;
        if ((i1 + 3) < i_str && n_amp > 0)
            Pd = ((Str_up[i1] & 0x01) << 2) | ((Str_up[i1 + 1] & 0x01) << 1) |
				(Str_up[i1 + 2] & 0x01);
        else
        	break;
        i1 += 3;

        if (Pd < 4) {
            id = Pd + 3;

            c_end = i1 + id * n_amp;
            c_end += (10 - c_end % 10);

            if (c_end + n_amp + 1 > i_str)
                break;

            memset(d, 0, sizeof(d));

            for (j = 0; j < n_amp; j++)
                if ((i1 + id) < i_str) {
                    for (l = i1, i = 0; i < id; l++, i++)
                        d[j] = d[j] | ((Str_up[l] & 0x01) << (id - i - 1));
                    d[j] = ((j < 8) && (Str_up[c_end + j])) ? -1 * d[j] : d[j];
                    d[j] = ((j >= 8) && (Str_up[c_end + 2 + j])) ? -1 * d[j] : d[j];

                    Buf_s[k] = Atek = Atek + d[j];
                    i1 += id;
                    if (++k >= Nots_pol)
                        break;
                } else
                    break;
            i1 = c_end + 2 * 10;
        } else //информация не сжималась
        {
            i1 += 7;
            do {
                for (j = 0; j < n_amp; j++) {
                    if (i1 + 10 > i_str)
                        break;
                    Atek = 0;
                    for (i = 0; i < 10; i1++, i++)
                        Atek |= ((Str_up[i1] & 0x01) << (10 - i - 1));
                    Buf_s[k] = Atek;
                    if (++k >= Nots_pol)
                        break;
                }
                if (k >= Nots_pol || i1 + 10 > i_str)
                    break;
                Ap = 0;
                for (l = i1, i = 0; i < 10; l++, i++)
                    Ap |= (Str_up[l] << (10 - i - 1));
                if (Ap == Aok)
                    i1 += 10;
            } while (((i1 + 10) <= i_str) && (Ap != Aok) && k < Nots_pol);
            if (k >= Nots_pol || i1 + 10 > i_str)
                break;
        }
    } while (i1 < i_str && k < Nots_pol);
    *sBuf = k * 2;
}

//******************************************************************************
void Str_to_Bit(int size, short *STR_up, unsigned char *StrBit)
{
    int i, j;

    for (i = 0; i < size; i++)
        for (j = 0; j < sizeof(STR_up[i]); j++)
            StrBit[j + i*sizeof(STR_up[i])] =
                (STR_up[i] >> ((sizeof(STR_up[i]) - j - 1))) & 0x01;
}

//******************************************************************************
void Read_KS(int s_up, unsigned char *Str_up, unsigned int *KS)
{
    int i1, j1;

    *KS = 0;

    for (j1 = 0; j1 < 4; j1++)
        for (i1 = 0; i1 < 8; i1++)
            *KS |= Str_up[s_up + j1 * 10 + i1] << (j1 * 8 + 7 - i1);

}

//******************************************************************************
void From_Str_93(par_IK15_t *Par_IK15,
                 unsigned char *kadr_IK15, out_vosst_k_t *out_vosst_k)
{
	unsigned char P[15];
#ifdef _UP2DATE_IK15
    unsigned char lg3_4;
#endif
	short i, j, n;

	memset(&P, 0, 15 * sizeof(unsigned char));
	rasp_str_93_from_IK15(Par_IK15, kadr_IK15, P, 76);
	memcpy(&out_vosst_k->str_93_s[0], &P, sizeof(str_93_t));

	memset(&P, 0, 15 * sizeof(unsigned char));
	rasp_str_93_from_IK15(Par_IK15, kadr_IK15, P, 278);
	memcpy(&out_vosst_k->str_93_s[1], &P, sizeof(str_93_t));

	memset(&P, 0, 15 * sizeof(unsigned char));
	rasp_str_93_from_IK15(Par_IK15, kadr_IK15, P, 480);
	memcpy(&out_vosst_k->str_93_s[2], &P, sizeof(str_93_t));

	out_vosst_k->sb_93_s = control_str_93(out_vosst_k->str_93_s, &n);

	if(n >= 0 && n <= 2)
	{

	out_vosst_k->par_BSI[0].p_fr = out_vosst_k->str_93_s[n].p_fr;
	out_vosst_k->par_BSI[0].p_szhat = out_vosst_k->str_93_s[n].p_szhat;
	out_vosst_k->par_BSI[0].Rezh = out_vosst_k->str_93_s[n].Rezh;

	//Формирование маcсива левых границ
	j = 0;
#ifdef _UP2DATE_IK15
    lg3_4 = out_vosst_k->str_93_s[n].mlev_gr6_7;
#endif
	for(i = 0; i < Npol_max; i++)
	{
#ifndef _UP2DATE_IK15
		if(! (i % 2))
			out_vosst_k->par_BSI[0].Mlev_gr[i] = out_vosst_k->str_93_s[n].Mlev_gr[j].mlev_gr >> 4;
		else
		{
			out_vosst_k->par_BSI[0].Mlev_gr[i] = out_vosst_k->str_93_s[n].Mlev_gr[j].mlev_gr & 0xf;
			j++;
		}
#else
		if (i % 2) {
			out_vosst_k->par_BSI[0].Mlev_gr[i] = (out_vosst_k->str_93_s[n].Mlev_gr[j].mlev_gr >> 2) & 0xf;
			j++;
        } else {
			out_vosst_k->par_BSI[0].Mlev_gr[i] = (lg3_4 << 2) & 0xC | (out_vosst_k->str_93_s[n].Mlev_gr[j].mlev_gr >> 6) & 0x3;
            lg3_4 = out_vosst_k->str_93_s[n].Mlev_gr[j].mlev_gr & 0x3;
		}
#endif
	}

	}

	//UPK
	memset(&P, 0, 15 * sizeof(unsigned char));
	rasp_str_93_from_IK15(Par_IK15, kadr_IK15, P, 1492);
	memcpy(&out_vosst_k->str_93_u[0], &P, sizeof(str_93_t));

	memset(&P, 0, 15 * sizeof(unsigned char));
	rasp_str_93_from_IK15(Par_IK15, kadr_IK15, P, 1694);
	memcpy(&out_vosst_k->str_93_u[1], &P, sizeof(str_93_t));

	memset(&P, 0, 15 * sizeof(unsigned char));
	rasp_str_93_from_IK15(Par_IK15, kadr_IK15, P, 1896);
	memcpy(&out_vosst_k->str_93_u[2], &P, sizeof(str_93_t));

	out_vosst_k->sb_93_u = control_str_93(out_vosst_k->str_93_u, &n);

	if(n >= 0 && n <= 2)
	{
	out_vosst_k->par_BSI[1].p_fr = out_vosst_k->str_93_u[n].p_fr;
	out_vosst_k->par_BSI[1].p_szhat = out_vosst_k->par_BSI[1].p_szhat1 = out_vosst_k->str_93_u[n].p_szhat;
	out_vosst_k->par_BSI[1].Rezh = out_vosst_k->str_93_u[n].Rezh;
#ifdef _UP2DATE_IK15
	if (out_vosst_k->par_BSI[1].Rezh > 3)
        out_vosst_k->par_BSI[1].Rezh -= 3;
#endif

	//Формирование маcсива левых границ
	j = 0;
#ifdef _UP2DATE_IK15
    lg3_4 = out_vosst_k->str_93_u[n].mlev_gr6_7;
#endif
	for(i = 0; i < Npol_max; i++)
	{
#ifndef _UP2DATE_IK15
		if(! (i % 2))
			out_vosst_k->par_BSI[1].Mlev_gr[i] = out_vosst_k->str_93_u[n].Mlev_gr[j].mlev_gr >> 4;
		else
		{
			out_vosst_k->par_BSI[1].Mlev_gr[i] = out_vosst_k->str_93_u[n].Mlev_gr[j].mlev_gr & 0xf;
			j++;
		}
#else
		if (i % 2) {
			out_vosst_k->par_BSI[1].Mlev_gr[i] = (out_vosst_k->str_93_u[n].Mlev_gr[j].mlev_gr >> 2) & 0xf;
			j++;
        } else {
			out_vosst_k->par_BSI[1].Mlev_gr[i] = (lg3_4 << 2) & 0xC | (out_vosst_k->str_93_u[n].Mlev_gr[j].mlev_gr >> 6) & 0x3;
            lg3_4 = out_vosst_k->str_93_u[n].Mlev_gr[j].mlev_gr & 0x3;
		}
#endif
	}
	}

	//не норма!
	if((out_vosst_k->sb_93_s && out_vosst_k->sb_93_u) || 
		(out_vosst_k->sb_93_s && ((out_vosst_k->par_BSI[1].Rezh != A2_bsi) || (out_vosst_k->par_BSI[1].Rezh == 2 && out_vosst_k->par_BSI[1].p_fr == 1))) || 
		 (out_vosst_k->sb_93_u && out_vosst_k->par_BSI[0].Rezh != A1_bsi))
	{
		memset(&out_vosst_k->par_BSI[0], 0, sizeof(par_BSI_t));
		memset(&out_vosst_k->par_BSI[1], 0, sizeof(par_BSI_t));
		return;
	}

	/*if(Par_szhat->Rezh == A1_bsi)
		memset(Par_szhat1, 0, sizeof(par_BSI_t));

	if(Par_szhat1->Rezh == A2_bsi)
		memset(Par_szhat, 0, sizeof(par_BSI_t));*/

}

//******************************************************************************
void
sdvig_93_str_vprav(unsigned char *Str, int p, unsigned char *Str_out)
{
	int size_str = 15;
	int i;

	memset(Str_out, 0, size_str * sizeof(unsigned char));

	for(i = 0; i < size_str - 1; i++)
		Str_out[i] = (Str[i] << (8 - p)) | (Str[i + 1] >> p);
	Str_out[i] = Str[i] << (8 - p);

}
//******************************************************************************
void
rasp_str_93_from_IK15(par_IK15_t *Par_IK15, unsigned char *kadr_IK15, unsigned char *P1, int pos_ik15)
{
	int pos, p;
	unsigned char P[15 + 1];

#ifdef _UP2DATE_IK15
	pos = pos_ik15 / 8;
	p = pos_ik15 - (pos) * 8;
    p = 8 - p;
#else
	pos = pos_ik15 / 8 + 1;
	p = pos_ik15 - (pos - 1) * 8;
#endif

	memset(P, 0, sizeof(unsigned char) * 15);

	memcpy(P, kadr_IK15 + 92*Par_IK15->B + Par_IK15->Bnach_si + pos, 15);

	sdvig_93_str_vprav(P, p, P1);
}
//*********************************************************************************
int
control_str_93(str_93_t *str_93, short *n)
{
	str_93_t x, x1, x2;

	memset(&x, 0, sizeof(str_93_t));
	memset(&x1, 0, sizeof(str_93_t));
	memset(&x2, 0, sizeof(str_93_t));

	memcpy(&x, &str_93[0], 12);
	memcpy(&x1, &str_93[1], 12);
	memcpy(&x2, &str_93[2], 12);
#ifndef _UP2DATE_IK15
	x.par_osh.p_fr_bs = x.par_osh.p_fr_cbk = 0;
	x1.par_osh.p_fr_bs = x1.par_osh.p_fr_cbk = 0;
	x2.par_osh.p_fr_bs = x2.par_osh.p_fr_cbk = 0;
#else
	x.p_fr_bs = x.p_fr_cbk = 0;
	x1.p_fr_bs = x1.p_fr_cbk = 0;
	x2.p_fr_bs = x2.p_fr_cbk = 0;
#endif

	/*if (memcmp(&str_93[0], &str_93[1], sizeof (str_93_t) - sizeof(str_93->par_osh)) == 0 ||
        memcmp(&str_93[0], &str_93[2], sizeof (str_93_t) - sizeof(str_93->par_osh)) == 0) {
		*n = 0;
		return 0;
	} else if (memcmp(&str_93[1], &str_93[2], sizeof(str_93_t) - sizeof(str_93->par_osh)) == 0)
	{
		*n = 1;
		return 0;
	}
*/
	if (memcmp(&x, &x1, sizeof (str_93_t)) == 0 ||
        memcmp(&x, &x2, sizeof (str_93_t)) == 0) {
		*n = 0;
		return 0;
	} else if (memcmp(&x1, &x2, sizeof(str_93_t)) == 0)
	{
		*n = 1;
		return 0;
	}

	return 1;
}
#endif
