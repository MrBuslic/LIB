/*
 * ПКООИ-О1, модуль ПРА Оценки качества кадров ИК-15
 *
 * $Revision: 1.0 $
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#ifdef _PKOOI_O1

#define Nstr_zhat 40
#define Nstr_podr 5

int unsigned CRC32(int unsigned magic, unsigned char *STR, int L);
unsigned _crc32(
    unsigned crc,      /*исходное значение контрольной суммы*/
    const void *vbuf,  /*адрес массива*/
    unsigned size);    /*размер массива в байтах*/

unsigned int
Sum_bit(int j, unsigned int c)
{
    unsigned int v;

    v = c << (sizeof (int) * 8 - j - 1);
    v = v >> (sizeof (int) * 8 - 1);
    return (v);
}

void
Ust_sb(double Tk, par_buf_t *buf, int *p_ust, int Nbuf, int nsb_m, int dt_sb)
{
    int i;
    if (buf->nzp != 0) {
        while (Tk - buf->t[0] >= dt_sb) {
            if (buf->nzp == 1) {
                buf->nzp = 0;
                break;
            } else {
                for (i = 0; i < buf->nzp; i++)
                    buf->t[i] = buf->t[i + 1];
                buf->nzp--;
            }
        }
        //S_4
        if (buf->nzp >= Nbuf) {
            for (i = 0; i < buf->nzp; i++)
                buf->t[i] = buf->t[i + 1];
            buf->nzp--;
        }
    }
    //S_6
    if (buf->nzp > nsb_m)
        *p_ust = 1;
    else
        *p_ust = 0;

    buf->t[buf->nzp] = Tk;
    buf->nzp++;
}

void
Oc_kach_kadra(int Nbx, sd_o1_t *SD1, par_IK15_t *Par_IK15, M_VIX_t *M_VIX,
              unsigned char *kadr_IK15, bvix_1_t *Bvix_1, bvix_3_t *Bvix_3, char *Rab)
{

    int i, j, j2, n_prop, p_ust, In, Ik, Nzp, i_n;
    int j1;
    unsigned char *b_s, *b_u;
    double t;
    unsigned int KS, K_s;
    int Isb;
    par_BSI_t *zd_s, *zd_u;
    //Const
    unsigned int Msk_bn = 0x3FFFF;
    unsigned int Msk_on = 0x3FFFF;
    unsigned int conts0 = 0xc0008;
    unsigned int conts1 = 0xc0008;
    int Nbuf[18] = {11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11};
    int nsb_m[18] = {3, 3, 2, 2, 5, 4, 10, 2, 3, 3, 2, 2, 5, 4, 10, 2, 2, 2};
    int dt_sb[18] = {10, 10, 15, 5, 2, 4, 3, 10, 10, 5, 5, 2, 4, 3, 10, 5, 5, 2};
    int *Kks;
    unsigned int Rab_len = 0;

	if(SD1->p_obx_pkooi_o1)
		return;

	if ((SD1->MRZ.pk_ik8) && (Nbx == 2))
		return;
    RABALLOC(b_s, unsigned char, IK15_PAR93_LEN);
    RABALLOC(b_u, unsigned char, IK15_PAR93_LEN);
    RABALLOC(zd_s, par_BSI_t, 1);
    RABALLOC(zd_u, par_BSI_t, 1);

    if (!SD1->p_bx_o_k) {

        memset(&Bvix_1->K_pr_sb, 0, sizeof (k_pr_sb_t));
        memset(&SD1->K_buf_sb, 0, sizeof (k_buf_sb_t));
        Bvix_1->Par_tek_k.p_zag = 0;
        SD1->Tk_p = Bvix_3->Tk;
    }
        if (Nbx == 1) {
            if (SD1->p_bx_o_k && (Bvix_3->Tk > SD1->Tk_p - 1.0)) {
                n_prop = DBL2INT((Bvix_3->Tk - SD1->Tk_p - 1.0) / dT_k);
                if (n_prop > 5) {
                    memset(&Bvix_1->K_pr_sb, 0, sizeof (k_pr_sb_t));
                    memset(&SD1->K_buf_sb, 0, sizeof (k_buf_sb_t));
                    n_prop = 5;
                    Bvix_1->Par_tek_k.p_zag = 1;
                }
                for (j = n_prop; j >= 1; j--) {
                    Nzp = Bvix_1->K_pr_sb.Nzp;
                    if (Nzp >= NUM_SB_IK15)
                        break;
                    Bvix_1->K_pr_sb.Xsb_k[Nzp].tk = Bvix_3->Tk - j * dT_k;
                    Bvix_1->K_pr_sb.Xsb_k[Nzp].pr_sb_od[2] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[Nzp].p_sb_od = 1;
                    Ust_sb(Bvix_3->Tk - j*dT_k, &SD1->K_buf_sb.buf[2], &p_ust,
                           Nbuf[2], nsb_m[2], dt_sb[2]);
                    if (p_ust != 0) {                        Bvix_1->K_pr_sb.Xsb_k[Nzp].pr_sb_ust[2] = 1;
                        Bvix_1->K_pr_sb.Xsb_k[Nzp].p_sb_ust = 1;
                    }
                    Bvix_1->K_pr_sb.Nzp++;
                }
            }
            //5

            t = M_VIX->Nsut * Nss + M_VIX->Tsut_mls / k10_3;
            Nzp = Bvix_1->K_pr_sb.Nzp;
            //6_1
            RABALLOC(Kks, int, 8);
            Kks[0] = 0;
            Kks[1] = (char *)&M_VIX->KS_SLI - (char *)M_VIX + sizeof (unsigned int);
            Kks[2] = (char *)&M_VIX->KS_BS - (char *)M_VIX + sizeof (unsigned int);
            Kks[3] = (char *)&M_VIX->KS_BKOI - (char *)M_VIX + sizeof (unsigned int);
            Kks[4] = (char *)&M_VIX->KS_R1s - (char *)M_VIX + sizeof (unsigned int);
            Kks[5] = (char *)&M_VIX->KS_R1u - (char *)M_VIX + sizeof (unsigned int);
            Kks[6] = (char *)&M_VIX->KS_Psb_to - (char *)M_VIX + sizeof (unsigned int);
            Kks[7] = (char *)&M_VIX->KS_Pzn_sob - (char *)M_VIX + sizeof (unsigned int);
            for (j = 0; j < 7; j++) {

				if(( j >= 4) &&(SD1->MRZ.pk_ik8))
					break;

				In = Kks[j];
                Ik = Kks[j + 1] - Kks[j] - sizeof (unsigned int);

                memcpy(&K_s, (char *)M_VIX + In + Ik, 4);

#ifdef _OLD_CRC32
                KS = CRC32(0x4C11DB7, (unsigned char *)M_VIX + In, Ik);
#else
                KS = _crc32(0x4C11DB7, (unsigned char *)M_VIX + In, Ik);
#endif
                if (K_s == KS) {
                    SD1->Sc_vid[j] = 0;
                } else {
                    SD1->Sc_vid[j] = 1;
                    j1 = Nzp;
                    for (j2 = 0; j2 < Nzp; j2++)
                        if (Bvix_1->K_pr_sb.Xsb_k[j2].tk == t)
                            j1 = j2;

                    Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_od[j + 6] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_od = 1;

                    Ust_sb(t, &SD1->K_buf_sb.buf[j + 6], &p_ust,
                           Nbuf[j + 6], nsb_m[j + 6], dt_sb[j + 6]);
                    if (p_ust != 0) {
                        Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_ust[j + 6] = 1;
                        Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_ust = 1;
                    }
                } //K_s != KS
            } // j
            SD1->Tk_p = Bvix_3->Tk;
        }
        //8
        if (Nbx == 2) {

			if(SD1->MRZ.pk_ik8)
				return;

            if (SD1->Xsb_zbk.psb_ust != 0) {
                Nzp = Bvix_1->K_pr_sb.Nzp;
                j1 = Nzp;
                for (j = 0; j < Nzp; j++)
                    if (Bvix_1->K_pr_sb.Xsb_k[j].tk == Bvix_3->Tk - dT_k)
                        j1 = j;

                Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_od[11] = 1;
                Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_od = 1;

                Ust_sb(Bvix_3->Tk, &SD1->K_buf_sb.buf[11], &p_ust,
                       Nbuf[11], nsb_m[11], dt_sb[11]);
                if (p_ust != 0) {
                    Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_ust[11] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_ust = 1;
                }
            }
            //10
            for (j = 0; j < 6; j++)
                if (SD1->Xsb_zbk.Sc_sb_oi[j] != 0) {
                    Bvix_1->K_pr_sb.Xsb_k[j + 2].pr_sb_od[j + 12] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[j + 2].p_sb_od = 1;

                    Ust_sb(Bvix_3->Tk, &SD1->K_buf_sb.buf[j + 12], &p_ust,
                           Nbuf[j + 12], nsb_m[j + 12], dt_sb[j + 12]);

                    if (p_ust != 0) {
                        Bvix_1->K_pr_sb.Xsb_k[j + 2].pr_sb_ust[j + 12] = 1;
                        Bvix_1->K_pr_sb.Xsb_k[j + 2].p_sb_ust = 1;
                    }
                }
            //11.SPK
            if (Bvix_3->out_vosst_k.Xszhat_s.s_str > Nstr_zhat || Bvix_3->out_vosst_k.Xszhat_s.m_str > Nstr_podr) {
                Nzp = Bvix_1->K_pr_sb.Nzp;
                j1 = Nzp;
                for (j = 0; j < Nzp; j++)
                    if (fabs(Bvix_1->K_pr_sb.Xsb_k[j].tk - Bvix_3->out_vosst_k.Xszhat_s.tk) < 0.1)
                        j1 = j;
                    i_n = 4;
                    Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_od[i_n] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_od = 1;

                    Ust_sb(Bvix_3->Tk , &SD1->K_buf_sb.buf[i_n], &p_ust,
                        Nbuf[i_n], nsb_m[i_n], dt_sb[i_n]);

                    if (p_ust != 0) {
                        Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_ust[i_n] = 1;
                        Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_ust = 1;
                    }
            }
            //11.UPK
            if (Bvix_3->out_vosst_k.Xszhat_u.s_str > Nstr_zhat || Bvix_3->out_vosst_k.Xszhat_u.m_str > Nstr_podr) {
                Nzp = Bvix_1->K_pr_sb.Nzp;
                j1 = Nzp;
                for (j = 0; j < Nzp; j++)
                    if (fabs(Bvix_1->K_pr_sb.Xsb_k[j].tk - Bvix_3->out_vosst_k.Xszhat_u.tk) < 0.1)
                        j1 = j;
                    i_n = 5;
                    Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_od[i_n] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_od = 1;

                    Ust_sb(Bvix_3->Tk , &SD1->K_buf_sb.buf[i_n], &p_ust,
                        Nbuf[i_n], nsb_m[i_n], dt_sb[i_n]);

                    if (p_ust != 0) {
                        Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_ust[i_n] = 1;
                        Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_ust = 1;
                    }
            }
            //12
            Nzp = Bvix_1->K_pr_sb.Nzp;
            j1 = Nzp;
            for (j = 0; j < Nzp; j++)
                if (fabs(Bvix_1->K_pr_sb.Xsb_k[j].tk - Bvix_3->Tk - dT_k) < 0.1)
                    j1 = j;

            for (j = 0; j <= 1; j++)
                if (SD1->p_ak[j] != 0) {
                    Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_od[j] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_od = 1;

                    Ust_sb(Bvix_3->Tk, &SD1->K_buf_sb.buf[j], &p_ust,
                           Nbuf[j], nsb_m[j], dt_sb[j]); //???
                    if (p_ust != 0) {
                        Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_ust[j] = 1;
                        Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_ust = 1;
                    }
                }
            //13
            t = M_VIX->Nsut * Nss + M_VIX->Tsut_mls / k10_3;
            Nzp = Bvix_1->K_pr_sb.Nzp;
            Isb = Nzp;
            for (j = 0; j < Nzp; j++)
                if (fabs(Bvix_1->K_pr_sb.Xsb_k[j].tk - t) < 0.1)
                    Isb = j;

            //14
            Bvix_1->Par_tek_k.psb_bn = 0;

            for (j = 0; j < 18; j++) {
                if (Sum_bit(j, Msk_bn) == 1)
                    Bvix_1->Par_tek_k.psb_bn |= Bvix_1->K_pr_sb.Xsb_k[Isb].pr_sb_ust[j];
            }

            Bvix_1->Par_tek_k.psb_on = 0;
            for (j = 0; j < 18; j++) {
                if (Sum_bit(j, Msk_on) == 1)
                    Bvix_1->Par_tek_k.psb_on |= Bvix_1->K_pr_sb.Xsb_k[Isb].pr_sb_ust[j];
            }
        }
        //17
        if (Nbx == 3) {

			if(SD1->MRZ.pk_ik8)
				return;

             //20

            if (Bvix_3->out_vosst_k.sb_93_s == 0) {
              	memcpy(&SD1->osh_spk, Bvix_3->out_vosst_k.str_93_s + sizeof(str_93_t) - 5,
					sizeof(par_osh_t));
            }

            if (Bvix_3->out_vosst_k.sb_93_u == 0) {
                memcpy(&SD1->osh_upk, Bvix_3->out_vosst_k.str_93_u + sizeof(str_93_t) - 5,
					sizeof(par_osh_t));
            }

            SD1->par_szhat[0].p_fr = SD1->par_szhat[1].p_fr = SD1->MRZ.p_fr;
            SD1->par_szhat[0].Rezh = SD1->par_szhat[1].Rezh = SD1->MRZ.Rezh;
            SD1->par_szhat[0].p_szhat = SD1->MRZ.p_szhat;
            SD1->par_szhat[1].p_szhat = SD1->MRZ.p_szhat1;
            memcpy(&SD1->par_szhat[0].Mlev_gr, SD1->MRZ.Mlev_gr, sizeof(unsigned int) * Npol_max);
            memcpy(&SD1->par_szhat[1].Mlev_gr, SD1->MRZ.Mlev_gr1, sizeof(unsigned int) * Npol_max);


			if (memcmp(&Bvix_3->out_vosst_k.par_BSI[0], &SD1->par_szhat[0], sizeof (par_BSI_t)))
                Bvix_3->out_vosst_k.sb_93_s = SD1->MCPP.ctrl_l93[0] = 1;
            if (memcmp(&Bvix_3->out_vosst_k.par_BSI[1], &SD1->par_szhat[1], sizeof (par_BSI_t)))
                Bvix_3->out_vosst_k.sb_93_u = SD1->MCPP.ctrl_l93[1] = 1;


            //23
            Nzp = Bvix_1->K_pr_sb.Nzp;
            j1 = Nzp;
            for (j = 0; j < Nzp; j++)
                if (fabs(Bvix_1->K_pr_sb.Xsb_k[j].tk == Bvix_3->Tk - dT_k) < 0.1)
                    j1 = j;

            for (i = 0; i <= 1; i++)
                if (((i == 0) ? Bvix_3->out_vosst_k.sb_93_s : Bvix_3->out_vosst_k.sb_93_u)  != 0) {
                    Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_od[i] = 1;
                    Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_od = 1;

                    Ust_sb(Bvix_3->Tk, &SD1->K_buf_sb.buf[i], &p_ust,
                           Nbuf[i], nsb_m[i], dt_sb[i]);
                    if (p_ust != 0) {
                        Bvix_1->K_pr_sb.Xsb_k[j1].pr_sb_ust[i] = 1;
                        Bvix_1->K_pr_sb.Xsb_k[j1].p_sb_ust = 1;
                    }
                }
            //24
            SD1->p_ak[0] = SD1->p_ak[1] = 0;

            if (Sum_bit(3, conts0) == 1)
                SD1->p_ak[0] |= SD1->osh_spk.p_dl_k;
            if (Sum_bit(18, conts0) == 1)
                SD1->p_ak[0] |= SD1->osh_spk.osh_dl_str;
            if (Sum_bit(19, conts0) == 1)
                SD1->p_ak[0] |= SD1->osh_spk.p_nk;

            if (Sum_bit(3, conts1) == 1)
                SD1->p_ak[1] |= SD1->osh_upk.p_dl_k;
            if (Sum_bit(18, conts1) == 1)
                SD1->p_ak[1] |= SD1->osh_upk.osh_dl_str;
            if (Sum_bit(19, conts1) == 1)
                SD1->p_ak[1] |= SD1->osh_upk.p_nk;

            SD1->Tk_p = Bvix_3->Tk;
        } //Nbx = 3

    if (SD1->p_bx_o_k == 0)
        SD1->p_bx_o_k = 1;
}

#endif
