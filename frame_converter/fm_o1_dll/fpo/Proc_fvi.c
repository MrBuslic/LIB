/*
 * СПО-БО, ПРА Формирования выходной информации
 * $Revision: 1.18 $
 *
 */

/* Временное отключение формирования СЛИ в составе ИК-8*/
//#define _WITHOUT_SLI_IK8

#include <stdlib.h>

#include "structs.h"
#include "SD.h"
#include "par_mod.h"

#ifndef  _WITHOUT_FVI

#ifdef _MultiCore
/* Обертка вызова ПРА FVI для фиксации адреса процедуры при компиляции
 * за счет размещения ее тела в начале текста программного модуля.
 * Нужно для упрощения организации обращения к ней из программы УВП
 */
UPR_FVI_proc UPR_FVI;

void
UPR_FVI_entry(sd_ob_t *SD_ob, sd_t *SD0, sd_t *SD1, buf_sli_t *BUF_SLI,
    M_32_t *M32, M_33_t *M33, R1_t *R1, R1_t *R1_2,
    Nvi_t *Nvi1, Nvi_t *Nvi1g, Nvi_t *NviJv, M_VIX_t *M_VIX,
    BUF_BSnv_t *BUF_BSnv, BUF_BSnv_t *BUF_BSnvBRTK, char *Rab)
{
	UPR_FVI(SD_ob,SD0, SD1, BUF_SLI, M32, M33, R1, R1_2,
	    Nvi1, Nvi1g, NviJv, M_VIX,BUF_BSnv, BUF_BSnvBRTK, Rab);
}
#endif

#ifndef _MultiCore
#define _DEBUG_FVI
#endif

void EF_001(sd_ob_t *SD_ob, buf_sli_t *BUF_SLI, Mp1_t *Mp1);
void EF_002(Nvi_t *Nvi1, Nvi_t *Nvi1g, sd_ob_t *SD, M_32_t *M32,
            Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2, Mp2_2_t *Mp2_3);
void EF_003(T_int_t Tk, M_32_t *M32, M_33_t *M33,
            Res_fk_t *Res_fk, Res_fk_t *Res_fk1, Mp3_t *Mp3);
void EF_004(Nvi_t *NviJv, sd_ob_t *SD, M_33_t *M33,
            Mp2_1_t *Mp2_1, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5);
void EF_006(sd_ob_t *SD_ob, sd_t *SD0, sd_t *SD1, T_int_t Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1,
            Mp2_2_t *Mp2_2, Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5,
            Mp3_t *Mp3, R1_t *R1, R1_t *R1_2,
            M_VIX_t *M_VIX, bdop_contr_fvi_t *Bdop_contr_fvi, BUF_BSnv_t *BUF_BSnv,
            BUF_BSnv_t *BUF_BSnvBRTK, unsigned char *CBK_i19, unsigned char *CBK_i23, char *Rab);
void EF_007(int p_kadr, T_int_t *Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
    Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, Mp3_t *Mp3,
    R1_t *R1s, R1_t *R1u, M_VIX_t *M_VIX, pr_sboi_to_t *Psb_s, pr_sboi_to_t *Psb_u,
	unsigned char *Pzn_sob, int *FK_BAO, Buf_zna4_sob_t *Buf_zna4_sob, CBK_i18_t *cbk_i18
#ifdef _RASTR
	,koef_reg_t bij_s[3], koef_reg_t bij_u[3]
	,Dx_t *D3_s, Dx_t *D3_u
#endif
);
void up_sli(Mp1_t *Mp1, M_VIX_t *M_VIX);
void up_zag_bs(Mp2_1_t *Mp2_1, M_VIX_t *M_VIX);
void up_bs2(Mp2_4_t *Mp2_4, unsigned char buf_bs_nb_0[size_2]);
void up_bs1(Mp2_2_t *Mp2_1, unsigned char buf_bs_nb_0[size_1]);
int up_4_1(int N1_, int N2_, int N3, int N4);
int up_fk(Res_fk_t *Res_fk);
void up_R1(int pr, Pix_t *pix, unsigned int *R1_out);
void up_Tk(T_int_t Tk, M_VIX_t *M_VIX);
int up_int(int val, int pos_in, int kol, int pos_out);
#endif

#define W(c) ((int)((1 << (c)) - 1))

void rasp_Tk(T_int_t *Tk, M_VIX_t *M_VIX);
void rasp_Mp1(Mp1_t *Mp1, M_VIX_t *M_VIX);
void rasp_1_4(int in, int *N1_, int *N2_, int *N3, int *N4);
void rasp_Mp2_1(Mp2_1_t *Mp2_1, M_VIX_t *M_VIX);
void rasp_bs1(Mp2_2_t *Mp2_3, unsigned char buf_bs_nb_0[size_1]);
void rasp_bs2(Mp2_4_t *Mp2_4, unsigned char buf_bs_nb_0[size_2]);
void Rasp_BS(M_VIX_t *M_VIX, Mp2_1_t *Mp2_1,
    Mp2_4_t *Mp2_4, Mp2_2_t *Mp2_2, Mp2_4_t *Mp2_5, Mp2_2_t *Mp2_3);
void rasp_FK(int FK, Res_fk_t *Res_fk);
void rasp_1_2(int in, int *N1_, int *N2_);
void rasp_1_10(int in, int *N1_, int *N2_, int *N3, int *N4, int *N5, int *N6,
               int *N7, int *N8, int *N9, int *N10);
void rasp_R1(int pr, Pix_t *pix, unsigned int *R1s);
int rasp_int(unsigned int val, int pos_in, int kol, int pos_out);
void In_FVI(int Nk, char *s1, char *s2_0, M_VIX_t *M_VIX, int *n_f);

void control_BS2(Mp2_4_t *Mp2_4, bdop_contr_fvi_t *Bdop_contr_fvi);
void control_BS1(Mp2_2_t *Mp2_2, bdop_contr_fvi_t *Bdop_contr_fvi);
int in_interv_int(int *val, int Gr0, int Gr1, int *sb);
int in_interv_float(float *val, float Gr0, float Gr1, int *sb);
void Control_FVI(T_int_t Tk, int Nk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
                 Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5,
                 bdop_contr_fvi_t *Bdop_contr_fvi);
void EF_002_02(Nvi_t *Nvi, int *Nbsp, int *nom_b, int *p_soob);
void FormBUF_BSnv(int brtk, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2, Mp2_2_t *Mp2_3,
        Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5,  BUF_BSnv_t *BUF_BSnv);
void Form_zna4_sob_obr(sd_ob_t *SD_ob, sd_t *spkSD, sd_t *upkSD, buf_sli_t *BUF_SLI, M_32_t *M32, M_33_t *M33);
void Form_OK_obr(sd_ob_t *SD_ob, sd_t *spkSD, sd_t *upkSD);

#ifndef _MultiCore
void print_fvi(int Nk,T_int_t *Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
               Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, Mp3_t *Mp3,
               R1_t *R1, R1_t *R1_2, pr_sboi_to_t *Psb_s, pr_sboi_to_t *Psb_u,
               char *out_dir);
void print_Bdop_contr(sd_ob_t *SD, bdop_contr_fvi_t *Bdop_contr_fvi);
void Print_R1_ONO(R1_t *R1, int Nk, int tip);
int unsigned CRC32(int unsigned magic, unsigned char *STR, int L);
unsigned
_crc32(
    unsigned crc,      /*исходное значение контрольной суммы*/
    const void *vbuf,  /*адрес массива*/
    unsigned size);      /*размер массива в байтах*/
#define KS_MVIX(KS, KS0, sdv) \
    K_s = _crc32(0x4C11DB7, (unsigned char *)&M_VIX->KS0 + sdv,\
        (unsigned int)&M_VIX->KS - (unsigned int)&M_VIX->KS0 - sdv);\
    memcpy(&M_VIX->KS, &K_s, sizeof (unsigned int));
#else
void crc32initDSP(void);
unsigned crcXORor32(
	unsigned flag32,// признак расчета по алгоритму CRC32
	unsigned crc, 	// исходное значение контрольной суммы
	void *ADDR_X, 	// адрес массива
	unsigned size);	// размер массива в байтах (кратно 4)
#define KS_MVIX(KS, KS0, sdv) \
    K_s = crcXORor32(1, 0x4C11DB7, (unsigned char *)&M_VIX->KS0 + sdv,\
        (unsigned int)&M_VIX->KS - (unsigned int)&M_VIX->KS0 - sdv);\
    memcpy(&M_VIX->KS, &K_s, sizeof (unsigned int));
#endif

unsigned short KSum(short *STR, int L);

int
st2( int kol)
{
    int i, rez = 0;
    for(i = 0; i < kol; i++)
        rez |= 0x01 << i;
    return rez;
}

#ifndef _WITHOUT_FVI

#define Nnvid_brtk 5

/*#if defined _FORM_IK15 && !defined _PKOOI_O2
extern int modeBOint4cimit;
#endif*/

void
UPR_FVI(sd_ob_t *SD_ob, sd_t *SD0, sd_t *SD1, buf_sli_t *BUF_SLI,
    M_32_t *M32, M_33_t *M33, R1_t *R1, R1_t *R1_2,
    Nvi_t *Nvi1, Nvi_t *Nvi1g, Nvi_t *NviJv, M_VIX_t *M_VIX,
    BUF_BSnv_t *BUF_BSnv, BUF_BSnv_t *BUF_BSnvBRTK, char *Rab)
{
    T_int_t Tk;
    unsigned int Rab_len = 0;
    unsigned char *CBK_i19 = (unsigned char *)&SD_ob->cbk_i19;
    unsigned char *CBK_i23 = (unsigned char *)&SD_ob->cbk_i23;
    Mp1_t *Mp1;
    Mp2_1_t *Mp2_1;
    Mp2_2_t *Mp2_2;
    Mp2_2_t *Mp2_3;
    Mp2_4_t *Mp2_4;
    Mp2_4_t *Mp2_5;
    Mp3_t *Mp3;
    bdop_contr_fvi_t *Bdop_contr_fvi;
    unsigned int K_s;
#ifdef  _DEBUG_FVI
    pr_sboi_to_t *Psb_s, *Psb_u;
    unsigned char *Pzn_sob;
    int *FK_BAO;
    Buf_zna4_sob_t *Pzn_sob_IK8;
    CBK_i18_t *cbk_i18;
#ifdef _RASTR
	koef_reg_t *bij_s, *bij_u;
	Dx_t *D3_s, *D3_u;
#endif
#endif

#ifndef  _MultiCore
    if (sizeof (M_VIX_t) != szM_VIX) {
        printf("Error: sizeof (M_VIX_t) %d != %d (szM_VIX)\n", sizeof (M_VIX_t), szM_VIX);
        exit(-1);
    }

    if ((sizeof (SD0->P_sb_to) - sizeof (SD0->P_sb_to.P_no_fr)) != size_prPsb_to) {
        printf("Error: sizeof (P_sb_to-P_no_fr) %d != %d (size_prPsb_to)\n",
            sizeof (&SD0->P_sb_to) - sizeof (&SD0->P_sb_to.P_no_fr), size_prPsb_to);
        exit(-1);
    }
#endif

    RABALLOC_0(Mp1, Mp1_t, 1);
    RABALLOC_0(Mp2_1, Mp2_1_t, 1);
    RABALLOC_0(Mp2_2, Mp2_2_t, M32->attr.Ncel);
    RABALLOC_0(Mp2_3, Mp2_2_t, M32->attr.Ncel);
    RABALLOC_0(Mp3, Mp3_t, 1);
    RABALLOC_0(Mp2_4, Mp2_4_t, M33->attr.Ncel);
    RABALLOC_0(Mp2_5, Mp2_4_t, M33->attr.Ncel);
    RABALLOC_0(Bdop_contr_fvi, bdop_contr_fvi_t, 1);
#ifdef  _DEBUG_FVI
    RABALLOC_0(Psb_s, pr_sboi_to_t, 1);
    RABALLOC_0(Psb_u, pr_sboi_to_t, 1);
    RABALLOC_0(Pzn_sob, unsigned char, size_Pzn_sob);
    RABALLOC_0(FK_BAO, int, 6);
    RABALLOC_0(Pzn_sob_IK8, Buf_zna4_sob_t, 1);
    RABALLOC_0(cbk_i18, CBK_i18_t, 1);
#ifdef _RASTR
    RABALLOC_0(bij_s, koef_reg_t, 3);
    RABALLOC_0(bij_u, koef_reg_t, 3);
    RABALLOC_0(D3_s, Dx_t, MAX_Nd2_s);
    RABALLOC_0(D3_u, Dx_t, MAX_Nd2);
#endif
#endif

    memset(M_VIX, 0, sizeof (*M_VIX));

    memset(CBK_i23, 0, sizeof(unsigned char) * 4);
    CBK_i23[1] = 0xff;

    memcpy(M_VIX->Psb_to, &SD0->P_sb_to, sizeof (pr_sboi_to_t));
    if (SD1)
        memcpy(M_VIX->Psb_to + sizeof (pr_sboi_to_t), &SD1->P_sb_to,
            sizeof (M_VIX->Psb_to) - sizeof (pr_sboi_to_t));

    /* Запись в буфер значимых событий*/
    Form_zna4_sob_obr(SD_ob, SD0, SD1, BUF_SLI, M32, M33);

    Form_OK_obr(SD_ob, SD0, SD1);

	memcpy(M_VIX->Pzn_sob, &SD_ob->Pzn_sob, sizeof(M_VIX->Pzn_sob));
	memcpy(M_VIX->FK_BAO, &SD_ob->FK_BAO, sizeof(M_VIX->FK_BAO));
	memcpy(M_VIX->Buf_zna4_sob, &SD_ob->Buf_zna4_sob, sizeof(M_VIX->Buf_zna4_sob));
	memcpy(&M_VIX->cbk_i18, &SD_ob->cbk_i18, sizeof(CBK_i18_t));
#ifdef _RASTR
    memcpy(&M_VIX->Pzn_sob, &SD0->bij, sizeof (koef_reg_t) * 3);
	if(SD1)
        memcpy(M_VIX->Pzn_sob + sizeof (koef_reg_t) * 3, &SD1->bij, sizeof (koef_reg_t) * 3);
    memcpy(M_VIX->Pzn_sob + sizeof (koef_reg_t) * 6, &SD0->D3, sizeof (Dx_t) * MAX_Nd2_s);
// Нужна доработка, чтобы помещалось в Pzn_sob
//	if(SD1)
//        memcpy(M_VIX->Pzn_sob + sizeof (koef_reg_t) * 6 + sizeof (Dx_t) * MAX_Nd2_s, &SD0->D3, sizeof (Dx_t) * MAX_Nd2);
#endif
    Tk.Nsut = DBL2INT(SD_ob->Tk / Nss);
    Tk.tsut = DBL2INT((SD_ob->Tk - Tk.Nsut * Nss) * k10_3 + 0.5);

    if (SD_ob->p_vx_fvi == 0)
    {
        memset(CBK_i19, 0, sizeof(unsigned char) * max(sizeof(ibc1_t), sizeof(ibc2_t)));
		memset(CBK_i23, 0, sizeof(unsigned char) * 4);
		CBK_i23[1] = 0xff;

		memset(BUF_BSnv, 0, sizeof(BUF_BSnv_t));
		memset(BUF_BSnvBRTK, 0, sizeof(BUF_BSnv_t));
		SD_ob->p_vx_fvi = 1;

    }

	EF_001(SD_ob, BUF_SLI, Mp1);

    if (M33->attr.Ncel != 0)
        EF_004(NviJv, SD_ob, M33, Mp2_1, Mp2_4, Mp2_5);

    if (M32->attr.Ncel != 0)
        EF_002(Nvi1, Nvi1g, SD_ob, M32, Mp2_1, Mp2_2, Mp2_3);

    EF_003(Tk, M32, M33, &SD0->Rez_fk, (SD1 != NULL) ? &SD1->Rez_fk : NULL, Mp3);

    Control_FVI(Tk, SD_ob->Nk, Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Bdop_contr_fvi);

    FormBUF_BSnv(0, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, BUF_BSnv);
    FormBUF_BSnv(1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, BUF_BSnvBRTK);

    EF_006(SD_ob, SD0, SD1, Tk, Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Mp3,
           R1, R1_2, M_VIX, Bdop_contr_fvi, BUF_BSnv, BUF_BSnvBRTK, CBK_i19, CBK_i23, Rab+Rab_len);

#ifdef _FORM_IK15
    /* Установка признаков имитации */
    M_VIX->IK_attr.Pim = 1;
    M_VIX->IK_attr.Pim_fon = 1;
#ifdef _PKOOI_CIM
    M_VIX->IK_attr.Pim_cimit = 1;
#endif
#endif

#ifdef _MultiCore
	crc32initDSP();
#endif
  	M_VIX->id_key = M_VIX_ID_KEY;

    KS_MVIX(KS_SLI, IK_attr, 0);
    KS_MVIX(KS_BS, KS_SLI, sizeof (unsigned int));
    KS_MVIX(KS_BKOI, KS_BS, sizeof (unsigned int));
    KS_MVIX(KS_R1s, KS_BKOI, sizeof (unsigned int));
    KS_MVIX(KS_R1u, KS_R1s, sizeof (unsigned int));
    KS_MVIX(KS_Psb_to, KS_R1u, sizeof (unsigned int));
    KS_MVIX(KS_Pzn_sob, KS_Psb_to, sizeof (unsigned int));

#ifdef  _DEBUG_FVI

#ifndef _MultiCore
    print_Bdop_contr(SD_ob, Bdop_contr_fvi);

    print_fvi(SD_ob->Nk, &Tk, Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Mp3,
        R1, R1_2, (pr_sboi_to_t *)M_VIX->Psb_to,
        (pr_sboi_to_t *)(M_VIX->Psb_to + sizeof (pr_sboi_to_t)), "./inFVI");
#endif

    //raspakovka
    memset(Mp1, 0, sizeof (*Mp1));
    memset(Mp2_1, 0, sizeof (*Mp2_1));
    memset(Mp2_2, 0, sizeof (*Mp2_2)*M32->attr.Ncel);
    memset(Mp2_3, 0, sizeof (*Mp2_2)*M32->attr.Ncel);
    memset(Mp2_4, 0, sizeof (*Mp2_4)*M33->attr.Ncel);
    memset(Mp2_5, 0, sizeof (*Mp2_5)*M33->attr.Ncel);
    memset(R1, 0, sizeof (*R1));
    if(R1_2 != NULL)
        memset(R1_2, 0, sizeof (*R1_2));

    EF_007(1, &Tk, Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Mp3, R1, R1_2,
		M_VIX, Psb_s, Psb_u, Pzn_sob, FK_BAO, Pzn_sob_IK8, cbk_i18
#ifdef _RASTR
		,bij_s, bij_u,
		D3_s, D3_u
#endif
        );

#ifndef _MultiCore
    print_fvi(SD_ob->Nk, &Tk, Mp1, Mp2_1, Mp2_2, Mp2_3, Mp2_4, Mp2_5, Mp3,
        R1, R1_2, Psb_s, Psb_u, "./outFVI");
#endif
#endif
}

/* Запись в буфер значимых событий*/
void
Form_zna4_sob_obr(sd_ob_t *SD_ob, sd_t *spkSD, sd_t *upkSD, buf_sli_t *BUF_SLI, M_32_t *M32, M_33_t *M33)
{
    int i;

    SD_ob->Buf_zna4_sob.p_M32 = (M32->attr.Ncel > 0);
	SD_ob->Buf_zna4_sob.p_M33 = (M33->attr.Ncel > 0);

	SD_ob->Buf_zna4_sob.p_no_sli = BUF_SLI->p_no_sli;

    SD_ob->Buf_zna4_sob.p_new_fon_po_0 = spkSD->P_sb_to.P_new_fon_po;

	SD_ob->Buf_zna4_sob.P_po_0 = 1;
	for (i = 0; i < spkSD->P_sb_to.Num_BM; i++)
			SD_ob->Buf_zna4_sob.P_po_0 &= spkSD->P_sb_to.P_pvx_po[i];
	/* SD_ob->Buf_zna4_sob.pbx_po_0 = (SD_ob->buf_upr_UPK.p_izm[0] | SD_ob->buf_upr_UPK.p_izm[1] == 0)?1:0;*/

	SD_ob->Buf_zna4_sob.p_no_kadr_0 = 1;
	for (i = 0; i < spkSD->P_sb_to.Num_BM; i++)
		SD_ob->Buf_zna4_sob.p_no_kadr_0 &= spkSD->P_sb_to.P_no_kadr_li[i];


    SD_ob->Buf_zna4_sob.P_to_0 = spkSD->pbx_to;

	if (upkSD) {
        SD_ob->Buf_zna4_sob.p_new_fon_po_1 = upkSD->P_sb_to.P_new_fon_po;

		SD_ob->Buf_zna4_sob.P_po_1 = 1;
		for (i = 0; i < upkSD->P_sb_to.Num_BM; i++)
			SD_ob->Buf_zna4_sob.P_po_1 &= upkSD->P_sb_to.P_pvx_po[i];
	    /* SD_ob->Buf_zna4_sob.pbx_po_1 = (SD_ob->buf_upr_UPK.p_izm[0] | SD_ob->buf_upr_UPK.p_izm[1] == 0)?1:0;*/

	    SD_ob->Buf_zna4_sob.p_no_kadr_1 = 1;
	    for (i = 0; i < upkSD->P_sb_to.Num_BM; i++)
		    SD_ob->Buf_zna4_sob.p_no_kadr_1 &= upkSD->P_sb_to.P_no_kadr_li[i];

        SD_ob->Buf_zna4_sob.P_to_1 = upkSD->pbx_to;
    }
}

/* Запись в массив ОК */
void
Form_OK_obr(sd_ob_t *SD_ob, sd_t *spkSD, sd_t *upkSD)
{
    OK_SPO_t *OK_SPO = &SD_ob->cbk_i18.OK_BSO.OK_SPO;

    OK_SPO->FK_SPK.FK1doneBAO = spkSD->Rez_fk.Pd;
    OK_SPO->FK_SPK.FK1stateBAO = spkSD->Rez_fk.PS;
    OK_SPO->FK_SPK.vmBAO = spkSD->Rez_fk.P1;
    OK_SPO->FK_SPK.vskoBAO = spkSD->Rez_fk.P2;
    OK_SPO->FK_SPK.vmdBAO = spkSD->Rez_fk.P3;
    OK_SPO->FK_SPK.vskodBAO = spkSD->Rez_fk.P4;

    OK_SPO->FK_SPK.FK2modeBAO_0 = spkSD->Rez_fk.PFK2_sh[0];
    OK_SPO->FK_SPK.FK2pBAO_0 = spkSD->Rez_fk.p_PFK2_sh[0];
    OK_SPO->FK_SPK.FK2modeBAO_1 = spkSD->Rez_fk.PFK2_sh[1];
    OK_SPO->FK_SPK.FK2pBAO_1 = spkSD->Rez_fk.p_PFK2_sh[1];
    OK_SPO->FK_SPK.FK2modeBAO_2 = spkSD->Rez_fk.PFK2_sh[2];
    OK_SPO->FK_SPK.FK2pBAO_2 = spkSD->Rez_fk.p_PFK2_sh[2];

  if (upkSD) {
    OK_SPO->FK_UPK.FK1doneBAO = upkSD->Rez_fk.Pd;
    OK_SPO->FK_UPK.FK1stateBAO = upkSD->Rez_fk.PS;
    OK_SPO->FK_UPK.vmBAO = upkSD->Rez_fk.P1;
    OK_SPO->FK_UPK.vskoBAO = upkSD->Rez_fk.P2;
    OK_SPO->FK_UPK.vmdBAO = upkSD->Rez_fk.P3;
    OK_SPO->FK_UPK.vskodBAO = upkSD->Rez_fk.P4;

    OK_SPO->FK_UPK.FK2modeBAO_0 = upkSD->Rez_fk.PFK2_u[0];
    OK_SPO->FK_UPK.FK2pBAO_0 = upkSD->Rez_fk.p_PFK2_u[0];
    OK_SPO->FK_UPK.FK2modeBAO_1 = upkSD->Rez_fk.PFK2_u[1];
    OK_SPO->FK_UPK.FK2pBAO_1 = upkSD->Rez_fk.p_PFK2_u[1];
    OK_SPO->FK_UPK.FK2modeBAO_2 = upkSD->Rez_fk.PFK2_u[2];
    OK_SPO->FK_UPK.FK2pBAO_2 = upkSD->Rez_fk.p_PFK2_u[2];
  }

}

void EF_001_01(float M1[9], float Mk[9], float dMk[3])
{
    int i;
    float d[9];

    for (i = 0; i < 9; i++)
        d[i] = Mk[i] - M1[i];



    dMk[0] = (d[3] * M1[6] + d[4] * M1[7] + d[5] * M1[8] -
              d[6] * M1[3] - d[7] * M1[4] - d[8] * M1[5]) / 2;
    dMk[1] = (d[6] * M1[0] + d[7] * M1[1] + d[8] * M1[2] -
              d[0] * M1[6] - d[1] * M1[7] - d[2] * M1[8]) / 2;
    dMk[2] = (d[0] * M1[3] + d[1] * M1[4] + d[2] * M1[5] -
              d[3] * M1[0] - d[4] * M1[1] - d[5] * M1[2]) / 2;

}

void EF_001(sd_ob_t *SD_ob, buf_sli_t *BUF_SLI, Mp1_t *Mp1)
{
    int i, j, k;
    float dMk[3];


    k = BUF_SLI->Nz_sli_or_n;
    i = 0;

    if((k != BUF_SLI->Nz_sli_or) && (k != mod_Namb(BUF_SLI->Nz_sli_or + 1, A_sli))) {
        Mp1->par_or.Tor.Nsut = DBL2INT((BUF_SLI->BUF_SLI_or[k].t_matr) / Nss);
        Mp1->par_or.Tor.tsut = DBL2INT((BUF_SLI->BUF_SLI_or[k].t_matr -
                     Mp1->par_or.Tor.Nsut * Nss) * k10_3 + 0.5);

        memcpy(&Mp1->par_or.M1_p, &BUF_SLI->BUF_SLI_or[k].par_or.M, sizeof (Mp1->par_or.M1_p));

        Mp1->par_or.Pori[0] = BUF_SLI->BUF_SLI_or[k].par_or.p_ori;
        Mp1->par_or.Pvost[0] = BUF_SLI->BUF_SLI_or[k].par_or.p_vost;
        k = mod_Namb(k + 2, A_sli);

        for(i = 1; i < NorIK8max; i++)
            if((k != BUF_SLI->Nz_sli_or) && (k != mod_Namb(BUF_SLI->Nz_sli_or + 1, A_sli))) {
                EF_001_01(Mp1->par_or.M1_p, BUF_SLI->BUF_SLI_or[k].par_or.M, dMk);

                for (j = 0; j < 3; j++)
                    Mp1->par_or.dM[i - 1][j] = DBL2INT(dMk[j] * krs + k128 + 0.5);

                Mp1->par_or.Pori[i] = BUF_SLI->BUF_SLI_or[k].par_or.p_ori;
                Mp1->par_or.Pvost[i] = BUF_SLI->BUF_SLI_or[k].par_or.p_vost;
                k = mod_Namb(k + 2, A_sli);
            } else {
                break;
            }
    }

    BUF_SLI->Nz_sli_or_n = k;
    Mp1->Nsli_or = i;

    k = BUF_SLI->Nz_sli_p_n;

    for(i = 0; i < NpIK8max; i++)
        if(k != BUF_SLI->Nz_sli_p) {
            Mp1->par_KA[i].Tp.Nsut = DBL2INT((BUF_SLI->BUF_SLI_p[k].ts) / Nss);
            Mp1->par_KA[i].Tp.tsut = DBL2INT((BUF_SLI->BUF_SLI_p[k].ts - Mp1->par_KA[i].Tp.Nsut * Nss) * k10_3 + 0.5);

            memcpy(&Mp1->par_KA[i].Coor_KA_p, &BUF_SLI->BUF_SLI_p[k].par_m_sli_p.Coor_KA, sizeof(fcoor_t));
            memcpy(&Mp1->par_KA[i].V_KA_p, &BUF_SLI->BUF_SLI_p[k].par_m_sli_p.V_KA, sizeof(fcoor_t));
            memcpy(&Mp1->par_KA[i].sko_KA_p, &BUF_SLI->BUF_SLI_p[k].par_m_sli_p.sko_KA, sizeof(fcoor_t));

            Mp1->par_KA[i].Pvost = BUF_SLI->BUF_SLI_p[k].par_m_sli_p.p_vost;
            Mp1->par_KA[i].P_ASN = BUF_SLI->BUF_SLI_p[k].par_m_sli_p.P_ASN;

            k = mod_Namb(k + 1, Nsli_p_max);
        } else {
            break;
        }


    BUF_SLI->Nz_sli_p_n = k;
    Mp1->Nsli_p = i;

    k = BUF_SLI->Nz_sli_sm_n;

    for(i = 0; i < NsmIK8max; i++)
        if(k != BUF_SLI->Nz_sli_p) {
            Mp1->par_sm[i].Tsm.Nsut = DBL2INT((BUF_SLI->BUF_SLI_sm[k].ts) / Nss);
            Mp1->par_sm[i].Tsm.tsut = DBL2INT((BUF_SLI->BUF_SLI_sm[k].ts - Mp1->par_sm[i].Tsm.Nsut * Nss) * k10_3 + 0.5);

            memcpy(&Mp1->par_sm[i].Coor_S, &BUF_SLI->BUF_SLI_sm[k].par_m_sli_sm.Coor_S, sizeof(fcoor_t));
            Mp1->par_sm[i].Pvost = BUF_SLI->BUF_SLI_sm[k].par_m_sli_sm.p_vost;
            k = mod_Namb(k + 1, Nsli_sm_max);
        } else {
            break;
        }


    BUF_SLI->Nz_sli_sm_n = k;
    Mp1->Nsli_sm = i;

    Mp1->par_UPK.x_ug_f = SD_ob->buf_upr_UPK.x_ug_f;
    Mp1->par_UPK.y_ug_f = SD_ob->buf_upr_UPK.y_ug_f;
	Mp1->par_UPK.psiY = SD_ob->buf_upr_UPK.psiY;
	Mp1->par_UPK.psiZ = SD_ob->buf_upr_UPK.psiZ;
	Mp1->par_UPK.rastrUPK_K1 = SD_ob->buf_upr_UPK.rastrUPK_K1;
	Mp1->par_UPK.K2 = SD_ob->buf_upr_UPK.K2;
	Mp1->par_UPK.K3 = SD_ob->buf_upr_UPK.K3;
	Mp1->par_UPK.K4 = SD_ob->buf_upr_UPK.K4;


}

void EF_002_01(m32_t *m32, Mp2_2_t *Mp2_2, int loc_nom_b)
{
    Mp2_2->Pvsoob = 0;
    Mp2_2->Psoob = m32->p_soob;
    Mp2_2->Pf = 1;
    Mp2_2->Nom = loc_nom_b;

    Mp2_2->Dlst = DBL2INT(m32->dlst * krs01 + k648 + 0.5);
    Mp2_2->Shst = DBL2INT(m32->shst * krs01 + k324 + 0.5);
    Mp2_2->Ae = DBL2INT(m32->ae * km2 + 0.5);
    Mp2_2->Be = DBL2INT(m32->be * km2 + 0.5);
    Mp2_2->Ee = DBL2INT(m32->ee * krg10 + K90 + 0.5);
    Mp2_2->Azst = DBL2INT(m32->azst * krg10 + k180 + 0.5);
    Mp2_2->dAzst = DBL2INT(m32->dazst * krg10 + 0.5);

    Mp2_2->Tmin = DBL2INT(m32->tmin * k10 + 0.5);
    Mp2_2->Tmax = DBL2INT(m32->tmax * k10 + kstv + 0.5);
    Mp2_2->Tobn.Nsut = DBL2INT(m32->t_obn / Nss);
    Mp2_2->Tobn.tsut = DBL2INT(((m32->t_obn - Mp2_2->Tobn.Nsut * Nss) * k10));
    Mp2_2->Tsopr = DBL2INT(m32->t_sopr * k10 + 0.5);
    Mp2_2->Tsopr1 = DBL2INT(m32->t[0] * k10 + 0.5);
    Mp2_2->Tsopr2 = DBL2INT(m32->t[1] * k10 + 0.5);
    Mp2_2->Tsopr3 = DBL2INT(m32->t[2] * k10 + 0.5);

    Mp2_2->Pst = m32->p_tr;
    Mp2_2->Nn = m32->n_n;
    Mp2_2->Nv = m32->n_v;
    Mp2_2->Pd = m32->Pd;
    Mp2_2->Kl = m32->kl;
    Mp2_2->Gos = m32->gos;
    Mp2_2->Tip = m32->tip;
    Mp2_2->Pcam = m32->p_cam;
    Mp2_2->Pcam1 = m32->p_cam1;
    Mp2_2->Nst = m32->n_st;
    Mp2_2->Pblag = m32->p_blag;
    Mp2_2->Pvosst = m32->p_vosst;
    Mp2_2->Psb = m32->p_sb;
    Mp2_2->NB_SLI = m32->NB_SLI;
    Mp2_2->Nsbkdr = m32->Nsbkdr;
    Mp2_2->Nsbfr = m32->Nsbfr;
    Mp2_2->NsbPO = m32->NsbPO;


    Mp2_2->A01 = DBL2INT(m32->a01 * krs + k65 + 0.5);
    Mp2_2->A11 = DBL2INT(m32->a11 * krs008 + k40 + 0.5);
    Mp2_2->A21 = DBL2INT(m32->a21 * krs00036 + k023 + 0.5);
    Mp2_2->B01 = DBL2INT(m32->b01 * krs + k65 + 0.5);
    Mp2_2->B11 = DBL2INT(m32->b11 * krs008 + k40 + 0.5);
    Mp2_2->B21 = DBL2INT(m32->b21 * krs00036 + k023 + 0.5);

    Mp2_2->A02 = DBL2INT(m32->a02 * krs + k65 + 0.5);
    Mp2_2->A12 = DBL2INT(m32->a12 * krs008 + k40 + 0.5);
    Mp2_2->A22 = DBL2INT(m32->a22 * krs00036 + k023 + 0.5);
    Mp2_2->B02 = DBL2INT(m32->b02 * krs + k65 + 0.5);
    Mp2_2->B12 = DBL2INT(m32->b12 * krs008 + k40 + 0.5);
    Mp2_2->B22 = DBL2INT(m32->b22 * krs00036 + k023 + 0.5);


}
#endif

void EF_002_03(Nvi_t *Nvi)
{
    int i, j = 0;

    for (i = 0; i < Nvi->N_nomb; i++)
        if (Nvi->par_nomb[i].Nbs != 0) {
            if (j < i)
                Nvi->par_nomb[j] = Nvi->par_nomb[i];
            j++;
        }

    if (j < Nvi->N_nomb) {
        memset(Nvi->par_nomb + j, 0, sizeof (Nvi->par_nomb[0]) * (Nvi->N_nomb - j));
        Nvi->N_nomb = j;
    }

}

#ifndef _WITHOUT_FVI

void EF_002(Nvi_t *Nvi1, Nvi_t *Nvi1g, sd_ob_t *SD, M_32_t *M32,
            Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2, Mp2_2_t *Mp2_3)
{
    int i, loc_nom_b;

    for (i = 0; i < M32->attr.Ncel; i++) {
        loc_nom_b = M32->par_32[i].nom_b;
        if (M32->par_32[i].p_tr == 0) // OD
            EF_002_02(Nvi1, &SD->Nbsp1, &loc_nom_b, &M32->par_32[i].p_soob);
        else                          // NGC
            EF_002_02(Nvi1g, &SD->Nbsp1, &loc_nom_b, &M32->par_32[i].p_soob);

        if (M32->par_32[i].p_soob == 0) {
            EF_002_01((M32->par_32 + i), &Mp2_2[Mp2_1->Npr1], loc_nom_b);
            Mp2_1->Npr1++;
        } else {
            EF_002_01((M32->par_32 + i), &Mp2_3[Mp2_1->Nit1], loc_nom_b);
            Mp2_1->Nit1++;
        }
    }

    EF_002_03(Nvi1);
    EF_002_03(Nvi1g);

}

void EF_003(T_int_t Tk, M_32_t *M32, M_33_t *M33,
    Res_fk_t *Res_fk, Res_fk_t *Res_fk1, Mp3_t *Mp3)
{
    Mp3->Res_fk = *Res_fk;

    if(Res_fk1 != NULL)
        Mp3->Res_fk1 =  *Res_fk1;

}

void EF_004_01(m33_t *m33, Mp2_4_t *Mp2_4, int loc_nom_jv)
{
    Mp2_4->Pvsoob = 1;
    Mp2_4->Psoob = m33->p_soob;
    Mp2_4->Nom = loc_nom_jv;

    Mp2_4->Dlst = DBL2INT(m33->dlst * krs01 + k648 + 0.5);
    Mp2_4->Shst = DBL2INT(m33->shst * krs01 + k324 + 0.5);
    Mp2_4->Ae = DBL2INT(m33->ae * km2 + 0.5);
    Mp2_4->Be = DBL2INT(m33->be * km2 + 0.5);
    Mp2_4->Ee = DBL2INT(m33->ee * krg10 + K90 + 0.5);

    Mp2_4->Tobn.Nsut = DBL2INT(m33->t_obn_s / Nss);
    Mp2_4->Tobn.tsut_s = DBL2INT((m33->t_obn_s - Mp2_4->Tobn.Nsut * Nss) + 0.5);
    Mp2_4->Tobn.tsut_ds = DBL2INT((m33->t_obn_ds * k4_6) + 0.5);
    Mp2_4->Tnab = DBL2INT(m33->tnab * k10 + 0.5);

    Mp2_4->Pd = m33->p_ds;
    Mp2_4->Pbao = m33->p_bao;
    Mp2_4->Alfa = DBL2INT(m33->alfa * krs + k65 + 0.5);
    Mp2_4->Beta = DBL2INT(m33->beta * krs + k65 + 0.5);

    Mp2_4->Pmin = DBL2INT(m33->q_min + 0.5);
    Mp2_4->Pmax = DBL2INT(m33->q_max + 0.5);
    Mp2_4->Hmin = DBL2INT(m33->h_min + 0.5);
    Mp2_4->Hmax = DBL2INT(m33->h_max + 0.5);


    Mp2_4->Pblag = m33->p_blag;
    Mp2_4->Psb = m33->p_sb;
    Mp2_4->Pvosst = m33->p_vosst;
    Mp2_4->Prk = m33->pr_k;

}

void EF_004(Nvi_t *NviJv, sd_ob_t *SD, M_33_t *M33,
            Mp2_1_t *Mp2_1, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5)
{
    int i, loc_nom_jv;

    for (i = 0; i < M33->attr.Ncel; i++)
    {
        loc_nom_jv = M33->par_33[i].nom_jv;

        EF_002_02(NviJv, &SD->Nbsp2, &loc_nom_jv, &M33->par_33[i].p_soob);

        if (M33->par_33[i].p_soob == 0) {
            EF_004_01((M33->par_33 + i), &Mp2_4[Mp2_1->Npr2], loc_nom_jv);
            Mp2_1->Npr2++;
        } else {
            EF_004_01((M33->par_33 + i), &Mp2_5[Mp2_1->Nit2], loc_nom_jv);
            Mp2_1->Nit2++;
        }
    }
    EF_002_03(NviJv);
}

#endif

void EF_002_02(Nvi_t *Nvi, int *Nbsp, int *nom_b, int *p_soob)
{
    int j;

    for (j = 0; j < Nvi->N_nomb; j++)
        if (Nvi->par_nomb[j].Nbs &&
                *nom_b == Nvi->par_nomb[j].Ntr) {
            *nom_b = Nvi->par_nomb[j].Nbs;
            if (*p_soob == 1)
                Nvi->par_nomb[j].Nbs = 0;
            return;
        }

    *Nbsp = ((*Nbsp) < Nom_bs_max)? ((*Nbsp) + 1): 1;
    if (Nvi->N_nomb < Nbs_max) {
        Nvi->par_nomb[Nvi->N_nomb].Nbs = *Nbsp;
        Nvi->par_nomb[Nvi->N_nomb].Ntr = *nom_b;
        Nvi->N_nomb++;
    }
    *nom_b = *Nbsp;
}

#ifndef _WITHOUT_FVI

void EF_006(sd_ob_t *SD_ob, sd_t *SD0, sd_t *SD1, T_int_t Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1,
            Mp2_2_t *Mp2_2, Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5,
            Mp3_t *Mp3, R1_t *R1, R1_t *R1_2,
            M_VIX_t *M_VIX, bdop_contr_fvi_t *Bdop_contr_fvi, BUF_BSnv_t *BUF_BSnv,
            BUF_BSnv_t *BUF_BSnvBRTK, unsigned char *CBK_i19, unsigned char *CBK_i23, char *Rab)
{
    R1u_t *R1u = NULL;
    R1f_t *R1f = NULL;
    sd_t *upkSD = SD0;
    R1_t *upkR1 = R1;

    ibc1_t *ibc1;
    ibc2_t *ibc2;
    unsigned int Rab_len = 0;

    int cnt_M32;
    int pr_rej[3] = {0, 0, 0};
    int k = 0, i;
    int m, n, m1, n1, n_r;

    RABALLOC_0(ibc1, ibc1_t, 1);
    RABALLOC_0(ibc2, ibc2_t, 1);


    pr_rej[SD0->Tip_inf] = 1;
    if (SD1)
    {
        pr_rej[SD1->Tip_inf] = 1;
        upkSD = SD1;
        upkR1 = R1_2;
    }

    up_Tk(Tk, M_VIX);

#ifndef _WITHOUT_SLI_IK8

    up_sli(Mp1, M_VIX);

#endif

    //*************************Упаковка БС********************************
    cnt_M32 = 0;
    if(BUF_BSnv->Nbyte_z)
    {
    memset(Mp2_1, 0, sizeof(Mp2_1_t));

    while (BUF_BSnv->Nbyte_n < BUF_BSnv->Nbyte_z) {
        if ((BUF_BSnv->M_BSnv[BUF_BSnv->Nbyte_n] >> 7 & 0x01) == 0) {
            if ((cnt_M32 + size_1) > size_BS)
                break;
            memcpy(M_VIX->M32 + cnt_M32, BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_n, size_1);
            if((BUF_BSnv->M_BSnv[BUF_BSnv->Nbyte_n] >> 5 & 0x03) == 0)
                Mp2_1->Npr1++;
            else
                Mp2_1->Nit1++;
            BUF_BSnv->Nbyte_n += size_1;
            cnt_M32 += size_1;
            continue;
        }

        if ((BUF_BSnv->M_BSnv[BUF_BSnv->Nbyte_n] >> 7 & 0x01) == 1) {
            if ((cnt_M32 + size_2) > size_BS)
                break;
            memcpy(M_VIX->M32 + cnt_M32, BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_n, size_2);
            if((BUF_BSnv->M_BSnv[BUF_BSnv->Nbyte_n] >> 5 & 0x03) == 0)
                Mp2_1->Npr2++;
            else
                Mp2_1->Nit2++;
            BUF_BSnv->Nbyte_n += size_2;
            cnt_M32 += size_2;
            continue;
        }
        break;
    }

    BUF_BSnv->Npr1_nv -= Mp2_1->Npr1;
    BUF_BSnv->Npr2_nv -= Mp2_1->Npr2;
    BUF_BSnv->Nit1_nv -= Mp2_1->Nit1;
    BUF_BSnv->Nit2_nv -= Mp2_1->Nit2;

    Mp2_1->Nsum1 = Mp2_1->Npr1 + Mp2_1->Nit1;
    Mp2_1->Nsum2 = Mp2_1->Npr2 + Mp2_1->Nit2;

    Mp2_1->Nnvid1 = BUF_BSnv->Npr1_nv + BUF_BSnv->Nit1_nv;
    Mp2_1->Nnvid2 = BUF_BSnv->Npr2_nv + BUF_BSnv->Nit2_nv;

    memcpy(BUF_BSnv->M_BSnv, BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_n, BUF_BSnv->Nbyte_z - BUF_BSnv->Nbyte_n);
    BUF_BSnv->Nbyte_z -= BUF_BSnv->Nbyte_n;
    memset(BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_z, 0, BUF_BSnv->Nbyte_n);
    BUF_BSnv->Nbyte_n = 0;

    up_zag_bs(Mp2_1, M_VIX);
    }

    //************Упаковка БРТК***************************************
    if(SD_ob->p_vid_brtk)
    {
//    memset(CBK_i19, 0, sizeof(unsigned char) * max(sizeof(ibc1_t), sizeof(ibc2_t)));

	if(CBK_i23[0] == 0) {
    if(BUF_BSnvBRTK->Nbyte_z)
    {
        if((BUF_BSnvBRTK->M_BSnv[BUF_BSnvBRTK->Nbyte_n] >> 7 & 0x01) == 0)
        {
            memset(ibc1, 0, sizeof (ibc1_t));

			memcpy(ibc1->inf_blok.buf_bs_nb_0, BUF_BSnvBRTK->M_BSnv + BUF_BSnvBRTK->Nbyte_n, size_1);
            ibc1->zag_ibc.kod = 0x1ecf;
            ibc1->zag_ibc.length_ibc = (sizeof (ibc1_t) - sizeof (zag_ibc_t)) /*>> 1*/;
            ibc1->inf_blok.sl_ch = (0 << 13) | (0x01 << 10) | ((BUF_BSnvBRTK->M_BSnv[BUF_BSnvBRTK->Nbyte_n] >> 5 & 0x03) << 8);
            BUF_BSnvBRTK->Nbyte_n += size_1;
			ibc1->inf_blok.KS = KSum((short *)ibc1, (sizeof (ibc1_t) - sizeof (short)) >> 1);

			memcpy(CBK_i19, ibc1, sizeof (ibc1_t));

			CBK_i23[0] = 0xff;
            CBK_i23[1] = 0;
			CBK_i23[2] = 34;
            CBK_i23[3] = 0;

			SD_ob->t_form23 = SD_ob->Tk;
			SD_ob->t_form19 = SD_ob->Tk;

			if(BUF_BSnvBRTK->M_BSnv[BUF_BSnvBRTK->Nbyte_n] >> 5 & 0x03)
				BUF_BSnvBRTK->Nit1_nv--;
			else
				BUF_BSnvBRTK->Npr1_nv--;
        }
       else
        //if((BUF_BSnvBRTK->M_BSnv[BUF_BSnvBRTK->Nbyte_n] >> 7 & 0x01) == 1)
        {
            cnt_M32 = 0;
            memset(ibc2, 0, sizeof (ibc2_t));

            do
            {
                memcpy(ibc2->inf_blok.buf_bs_nb_0 + cnt_M32, BUF_BSnvBRTK->M_BSnv + BUF_BSnvBRTK->Nbyte_n, size_2);
                ibc2->inf_blok.sl_ch |= ((BUF_BSnvBRTK->M_BSnv[BUF_BSnvBRTK->Nbyte_n] >> 5 & 0x03) << ((cnt_M32) ? 6:8));

                if(BUF_BSnvBRTK->M_BSnv[BUF_BSnvBRTK->Nbyte_n] >> 5 & 0x03)
					BUF_BSnvBRTK->Nit2_nv--;
				else
					BUF_BSnvBRTK->Npr2_nv--;

				BUF_BSnvBRTK->Nbyte_n += size_2;
                cnt_M32 += size_2;

            }
            while (((BUF_BSnvBRTK->Nbyte_n + size_2) <= BUF_BSnvBRTK->Nbyte_z) && (cnt_M32 < 2 * size_2) &&
                ((BUF_BSnvBRTK->M_BSnv[BUF_BSnvBRTK->Nbyte_n] >> 7 & 0x01) == 1));

            ibc2->zag_ibc.kod = 0x22a3;
			ibc2->zag_ibc.length_ibc = (sizeof (short) + cnt_M32 + sizeof (short))/* >> 1*/;
            ibc2->inf_blok.sl_ch |= (0x01 << 13) | ((int)(cnt_M32 / size_2) << 10);

			ibc2->inf_blok.KS = KSum((short *)ibc2, (sizeof (zag_ibc_t) + sizeof (short) + cnt_M32) >> 1);
            memcpy(ibc2->inf_blok.buf_bs_nb_0 + cnt_M32, &ibc2->inf_blok.KS, sizeof (unsigned short));

			memcpy(CBK_i19, ibc2, sizeof (ibc2_t));

			CBK_i23[0] = 0xff;
            CBK_i23[1] = 0;
			CBK_i23[2] = ((cnt_M32 / size_2) == 1)? 20: 35;
			CBK_i23[3] = 0;

         	SD_ob->t_form23 = SD_ob->Tk;
			SD_ob->t_form19 = SD_ob->Tk;

        }

    memcpy(BUF_BSnvBRTK->M_BSnv, BUF_BSnvBRTK->M_BSnv + BUF_BSnvBRTK->Nbyte_n,
        BUF_BSnvBRTK->Nbyte_z - BUF_BSnvBRTK->Nbyte_n);
    BUF_BSnvBRTK->Nbyte_z -= BUF_BSnvBRTK->Nbyte_n;
    memset(BUF_BSnvBRTK->M_BSnv + BUF_BSnvBRTK->Nbyte_z, 0, BUF_BSnvBRTK->Nbyte_n);
    BUF_BSnvBRTK->Nbyte_n = 0;

    } else {
		if(fabs(SD_ob->t_form23 - SD_ob->Tk) >= 4)
		{
			SD_ob->t_form23 = SD_ob->Tk;
			memset(CBK_i23, 0, sizeof(unsigned char) * 4);
			CBK_i23[1] = 0xff;
		}
	}
    }
    } else {
        SD_ob->n_nvid_brtk++;
        if(SD_ob->n_nvid_brtk == Nnvid_brtk)
        {
            SD_ob->n_nvid_brtk = 0;
            SD_ob->p_vid_brtk = 0;
        }
    }

    //************Упаковка ФК***************************************
	M_VIX->FK_BM = 0;
	for(i = 0; i < 3; i++)
	{
		M_VIX->FK_BM |= up_int(Mp3->Res_fk.PFK2_sh[i], 0, 1, 23 - i * 8);
		M_VIX->FK_BM |= up_int(Mp3->Res_fk.p_PFK2_sh[i], 0, 2, 21 - i * 8);
		M_VIX->FK_BM |= up_int(Mp3->Res_fk.UFK2_sh[i], 0, 1, 20 - i * 8);
		M_VIX->FK_BM |= up_int(Mp3->Res_fk.PFK2_u[i], 0, 1, 19 - i * 8);
		M_VIX->FK_BM |= up_int(Mp3->Res_fk.p_PFK2_u[i], 0, 2, 17 - i * 8);
		M_VIX->FK_BM |= up_int(Mp3->Res_fk.UFK2_u[i], 0, 1, 16 - i * 8);

	}

	Mp3->Res_fk.PFK2 = 0;
	Mp3->Res_fk.p_PFK2 = 1;

	for(i = 0; i < 3; i++)
	{
		Mp3->Res_fk.PFK2 |= Mp3->Res_fk.PFK2_sh[i];
		Mp3->Res_fk.p_PFK2 &= Mp3->Res_fk.p_PFK2_sh[i];
	}
    M_VIX->FK_SPK = up_fk(&Mp3->Res_fk);

	Mp3->Res_fk1.PFK2 = 0;
	Mp3->Res_fk1.p_PFK2 = 1;

	for(i = 0; i < 3; i++)
	{
		Mp3->Res_fk1.PFK2 |= Mp3->Res_fk1.PFK2_u[i];
		Mp3->Res_fk1.p_PFK2 &= Mp3->Res_fk1.p_PFK2_u[i];
	}
    M_VIX->FK_UPK = up_fk(&Mp3->Res_fk1);

    //**************Упаковка R1**************************************

    if (pr_rej[SPK_TINF]) {
#ifndef _MultiCore
//		Print_R1_ONO(R1, SD_ob->Nk, 0);
#endif
        if (R1->n_r > 0)
            up_R1(0, R1->pix, M_VIX->R1s);
        M_VIX->ZagR1s = ((/*pr_rej[SPK_TINF]*/1 & 0xffff)<<16) | (R1->n_r & 0xffff);

        if (pr_rej[UPK_TINF]) {
            R1u = (R1u_t *)M_VIX->R1_2;

            R1u->ZagR1u[0] =
                  ((/*pr_rej[UPK_TINF]*/4 & 0xf)<<24) | ((pr_rej[FKP4_TINF] & 0xf)<<16);
            R1u->ZagR1u[1] = 0;
            R1u->ZagR1u[2] = R1_2->n_r;

            if (R1_2->n_r > 0)
                up_R1(1, R1_2->pix, R1u->R1u);


        } else if (pr_rej[FKP4_TINF]) {
            R1f = (R1f_t *)M_VIX->R1_2;

            n_r = 0;
            for (k = 0; k < 8; k++) {
              R1f->R1f[k].ZagR1f[0] =
                 ((/*pr_rej[UPK_TINF]*/5 & 0x0f)<<24) | ((pr_rej[FKP4_TINF] & 0x0f)<<16);
              R1f->R1f[k].ZagR1f[1] = 0;
              R1f->R1f[k].ZagR1f[2] = R1_2->fr_n_r[k];

              if (R1_2->fr_n_r[k] > 0) {
                  up_R1(2, R1_2->pix + n_r, R1f->R1f[k].R1);
                  n_r += R1_2->fr_n_r[k];
              }

              for (m = 0; m < Nzs_fkp4_max; m++)
                for (n = 0; n < Nzo_fkp4_max; n++) {
                    m1 = m + Nzs_fkp4_max * ((k + 1) / 3);
                    n1 = n + Nzo_fkp4_max * ((k + 1) % 3);
                }
            }
        }
    } else if (pr_rej[UPK_TINF]) {
        R1u = (R1u_t *)M_VIX->R1_2;

        R1u->ZagR1u[0] =
                  ((/*pr_rej[UPK_TINF]*/2 & 0x0f)<<24) | ((pr_rej[FKP4_TINF] & 0x0f)<<16);
        R1u->ZagR1u[1] = 0;
        R1u->ZagR1u[2] = upkR1->n_r;

        if (R1_2->n_r > 0)
            up_R1(1, upkR1->pix, R1u->R1u);

    } else if (pr_rej[FKP4_TINF]) {
        R1f = (R1f_t *)M_VIX->R1_2;

        n_r = 0;
        for (k = 0; k < 8; k++) {
            R1f->R1f[k].ZagR1f[0] =
                ((/*pr_rej[UPK_TINF]*/3 & 0x0f)<<24) | ((pr_rej[FKP4_TINF] & 0x0f)<<16);
            R1f->R1f[k].ZagR1f[1] = 0;
            R1f->R1f[k].ZagR1f[2] = upkR1->fr_n_r[k];

            if (upkR1->fr_n_r[k] > 0) {
                up_R1(2, upkR1->pix + n_r, R1f->R1f[k].R1);
                n_r += upkR1->fr_n_r[k];
            }
        }
    }

}

unsigned char
up(int val, int pos_in, int kol, int pos_out)
{
    unsigned char rez = 0;

    rez = ((val >> pos_in) & st2(kol)) << pos_out ;
    return rez;

}

int
up_int(int val, int pos_in, int kol, int pos_out)
{
    int rez = 0;

    rez = ((val >> pos_in) & st2(kol)) << pos_out ;

    return rez;

}

void
up_bs1(Mp2_2_t *Mp2_2, unsigned char buf_bs_nb_0[size_1])
{
    memset(buf_bs_nb_0, 0, sizeof(unsigned char) * size_1);

    buf_bs_nb_0[0] = up(Mp2_2->Pvsoob, 0, 1, 7) | up(Mp2_2->Psoob, 0, 2, 5) |
        up(Mp2_2->Pf, 0, 1, 4) | up(Mp2_2->Nom, 7, 4, 0);
    buf_bs_nb_0[1] = up(Mp2_2->Nom, 0, 7, 1) | up(Mp2_2->Dlst, 16, 1, 0);
    buf_bs_nb_0[2] = up(Mp2_2->Dlst, 8, 8, 0);
    buf_bs_nb_0[3] = up(Mp2_2->Dlst, 0, 8, 0);

    buf_bs_nb_0[4] = up(Mp2_2->Shst, 8, 8, 0);
    buf_bs_nb_0[5] = up(Mp2_2->Shst, 0, 8, 0);
    buf_bs_nb_0[6] = up(Mp2_2->Ae, 3, 8, 0);
    buf_bs_nb_0[7] = up(Mp2_2->Ae, 0, 3, 5) | up(Mp2_2->Be, 6, 5, 0);

    buf_bs_nb_0[8] = up(Mp2_2->Be, 0, 6, 2) | up(Mp2_2->Ee, 9, 2, 0);
    buf_bs_nb_0[9] = up(Mp2_2->Ee, 1, 8, 0);
    buf_bs_nb_0[10] = up(Mp2_2->Ee, 0, 1, 7) | up(Mp2_2->Azst, 5, 7, 0);
    buf_bs_nb_0[11] = up(Mp2_2->Azst, 0, 5, 3) | up(Mp2_2->dAzst, 8, 3, 0);

    buf_bs_nb_0[12] = up(Mp2_2->dAzst, 0, 8, 0);
    buf_bs_nb_0[13] = up(Mp2_2->Tmin, 3, 8, 0);
    buf_bs_nb_0[14] = up(Mp2_2->Tmin, 0, 3, 5) | up(Mp2_2->Tmax, 9, 5, 0);
    buf_bs_nb_0[15] = up(Mp2_2->Tmax, 1, 8, 0);

    buf_bs_nb_0[16] = up(Mp2_2->Tmax, 0, 1, 7) | up(Mp2_2->Tobn.Nsut, 9, 7, 0);
    buf_bs_nb_0[17] = up(Mp2_2->Tobn.Nsut, 1, 8, 0);
    buf_bs_nb_0[18] = up(Mp2_2->Tobn.Nsut, 0, 1, 7) |up(Mp2_2->Tobn.tsut, 13, 7, 0);
    buf_bs_nb_0[19] = up(Mp2_2->Tobn.tsut, 5, 8, 0);

    buf_bs_nb_0[20] = up(Mp2_2->Tobn.tsut, 0, 5, 3) | up(Mp2_2->Tsopr, 11, 3, 0);
    buf_bs_nb_0[21] = up(Mp2_2->Tsopr, 3, 8, 0);
    buf_bs_nb_0[22] = up(Mp2_2->Tsopr, 0, 3, 5) | up(Mp2_2->Tsopr1, 8, 5, 0);
    buf_bs_nb_0[23] = up(Mp2_2->Tsopr1, 0, 8, 0);

    buf_bs_nb_0[24] = up(Mp2_2->Tsopr2, 5, 8, 0);
    buf_bs_nb_0[25] = up(Mp2_2->Tsopr2, 0, 5, 3) | up(Mp2_2->Tsopr3, 9, 3, 0);
    buf_bs_nb_0[26] = up(Mp2_2->Tsopr3, 1, 8, 0);
    buf_bs_nb_0[27] = up(Mp2_2->Tsopr3, 0, 1, 7) | up(Mp2_2->Pst, 0, 1, 6) | up(Mp2_2->Nn, 2, 6, 0);

    buf_bs_nb_0[28] = up(Mp2_2->Nn, 0, 2, 6) | up(Mp2_2->Nv, 2, 6, 0);
    buf_bs_nb_0[29] = up(Mp2_2->Nv, 0, 2, 6) | up(Mp2_2->Kl, 0, 4, 2) | up(Mp2_2->Pd, 2, 2, 0);
    buf_bs_nb_0[30] = up(Mp2_2->Pd, 0, 2, 6) | up(Mp2_2->Gos, 1, 6, 0);
    buf_bs_nb_0[31] = up(Mp2_2->Gos, 0, 1, 7) | up(Mp2_2->Tip, 0, 7, 0);

    buf_bs_nb_0[32] = up(Mp2_2->A01, 9, 8, 0);
    buf_bs_nb_0[33] = up(Mp2_2->A01, 1, 8, 0);
    buf_bs_nb_0[34] = up(Mp2_2->A01, 0, 1, 7) | up(Mp2_2->A11, 6, 7, 0);
    buf_bs_nb_0[35] = up(Mp2_2->A11, 0, 6, 2) | up(Mp2_2->A21, 6, 2, 0);

    buf_bs_nb_0[36] = up(Mp2_2->A21, 0, 6, 2) | up(Mp2_2->B01, 15, 2, 0);
    buf_bs_nb_0[37] = up(Mp2_2->B01, 7, 8, 0);
    buf_bs_nb_0[38] = up(Mp2_2->B01, 0, 7, 1) | up(Mp2_2->B11, 12, 1, 0);
    buf_bs_nb_0[39] = up(Mp2_2->B11, 4, 8, 0);

    buf_bs_nb_0[40] = up(Mp2_2->B11, 0, 4, 4) | up(Mp2_2->B21, 4, 4, 0);
    buf_bs_nb_0[41] = up(Mp2_2->B21, 0, 4, 4) | up(Mp2_2->Nst, 0, 2, 2) | up(Mp2_2->Pcam, 0, 2, 0);
    buf_bs_nb_0[42] = up(Mp2_2->Pcam1, 0, 2, 6) | up(Mp2_2->Psb_koef1, 0, 1, 5) | up(Mp2_2->Pblag, 0, 1, 4) |
        up(Mp2_2->Pvosst, 0, 1, 3) | up(Mp2_2->Psb, 0, 1, 2) | up(Mp2_2->Psb_priz, 0, 1, 1) |
        up(Mp2_2->Psb_geo, 0, 1, 0);
    buf_bs_nb_0[43] = up(Mp2_2->Psb_tst, 0, 1, 7) | up(Mp2_2->Psb_t, 0, 1, 6) | up(Mp2_2->Psb_st, 0, 1, 5) |
        up(Mp2_2->Psb_har_priz, 0, 1, 4) | up(Mp2_2->Psb_koef2, 0, 1, 3) | up(Mp2_2->Psb_usl, 0, 1, 2) | up(Mp2_2->A02, 15, 2, 0);
    buf_bs_nb_0[44] = up(Mp2_2->A02, 7, 8, 0);
    buf_bs_nb_0[45] = up(Mp2_2->A02, 0, 7, 1) | up(Mp2_2->A12, 12, 1, 0);
    buf_bs_nb_0[46] = up(Mp2_2->A12, 4, 8, 0);
    buf_bs_nb_0[47] = up(Mp2_2->A12, 0, 4, 4) | up(Mp2_2->A22, 4, 4, 0);
    buf_bs_nb_0[48] = up(Mp2_2->A22, 0, 4, 4) | up(Mp2_2->B02, 13, 4, 0);
    buf_bs_nb_0[49] = up(Mp2_2->B02, 5, 8, 0);
    buf_bs_nb_0[50] = up(Mp2_2->B02, 0, 5, 3) |up(Mp2_2->B12, 10, 3, 0);
    buf_bs_nb_0[51] = up(Mp2_2->B12, 2, 8, 0);
    buf_bs_nb_0[52] = up(Mp2_2->B12, 0, 2, 6) | up(Mp2_2->B22, 2, 6, 0);
    buf_bs_nb_0[53] = up(Mp2_2->B22, 0, 2, 6) | up(Mp2_2->Nsbkdr, 1, 6, 0);
    buf_bs_nb_0[54] = up(Mp2_2->Nsbkdr, 0, 1, 7) | up(Mp2_2->Nsbfr, 0, 7, 0);
    buf_bs_nb_0[55] = up(Mp2_2->NsbPO, 0, 7, 1) |up(Mp2_2->NB_SLI, 6, 1, 0);
    buf_bs_nb_0[56] = up(Mp2_2->NB_SLI, 0, 6, 2);


}

void up_bs2(Mp2_4_t *Mp2_4, unsigned char buf_bs_nb_0[size_2])
{

    memset(buf_bs_nb_0, 0, sizeof(unsigned char) * size_2);

    buf_bs_nb_0[0] = up(Mp2_4->Pvsoob, 0, 1, 7) | up(Mp2_4->Psoob, 0, 2, 5) | up(Mp2_4->Nom, 6, 5, 0);
    buf_bs_nb_0[1] = up(Mp2_4->Nom, 0, 6, 2) | up(Mp2_4->Dlst, 15, 2, 0);
    buf_bs_nb_0[2] = up(Mp2_4->Dlst, 7, 8, 0);
    buf_bs_nb_0[3] = up(Mp2_4->Dlst, 0, 7, 1) | up(Mp2_4->Shst, 15, 1, 0);
    buf_bs_nb_0[4] = up(Mp2_4->Shst, 7, 8, 0);
    buf_bs_nb_0[5] = up(Mp2_4->Shst, 0, 7, 1) | up(Mp2_4->Ae, 10, 1, 0);
    buf_bs_nb_0[6] = up(Mp2_4->Ae, 2, 8, 0);
    buf_bs_nb_0[7] = up(Mp2_4->Ae, 0, 2, 6) | up(Mp2_4->Be, 5, 6, 0);
    buf_bs_nb_0[8] = up(Mp2_4->Be, 0, 5, 3) | up(Mp2_4->Ee, 8, 3, 0);
    buf_bs_nb_0[9] = up(Mp2_4->Ee, 0, 8, 0);
    buf_bs_nb_0[10] = up(Mp2_4->Tobn.Nsut, 8, 8, 0);
    buf_bs_nb_0[11] = up(Mp2_4->Tobn.Nsut, 0, 8, 0);
    buf_bs_nb_0[12] = up(Mp2_4->Tobn.tsut_s, 9, 8, 0);
    buf_bs_nb_0[13] = up(Mp2_4->Tobn.tsut_s, 1, 8, 0);
    buf_bs_nb_0[14] = up(Mp2_4->Tobn.tsut_s, 0, 1, 7) | up(Mp2_4->Tobn.tsut_ds, 15, 7, 0);
    buf_bs_nb_0[15] = up(Mp2_4->Tobn.tsut_ds, 7, 8, 0);
    buf_bs_nb_0[16] = up(Mp2_4->Tobn.tsut_ds, 0, 7, 1) | up(Mp2_4->Tnab, 12, 1, 0);
    buf_bs_nb_0[17] = up(Mp2_4->Tnab, 4, 8, 0);
    buf_bs_nb_0[18] = up(Mp2_4->Tnab, 0, 4, 4) | up(Mp2_4->Pd, 0, 4, 0);
    buf_bs_nb_0[19] = up(Mp2_4->Pbao, 0, 1, 7) | up(Mp2_4->Alfa, 10, 7, 0);
    buf_bs_nb_0[20] = up(Mp2_4->Alfa, 2, 8, 0);
    buf_bs_nb_0[21] = up(Mp2_4->Alfa, 0, 2, 6) | up(Mp2_4->Beta, 11, 6, 0);
    buf_bs_nb_0[22] = up(Mp2_4->Beta, 3, 8, 0);
    buf_bs_nb_0[23] = up(Mp2_4->Beta, 0, 3, 5) | up(Mp2_4->Pmin, 8, 5, 0);
    buf_bs_nb_0[24] = up(Mp2_4->Pmin, 0, 8, 0);
    buf_bs_nb_0[25] = up(Mp2_4->Pmax, 5, 8, 0);
    buf_bs_nb_0[26] = up(Mp2_4->Pmax, 0, 5, 3) | up(Mp2_4->Hmin, 2, 3, 0);
    buf_bs_nb_0[27] = up(Mp2_4->Hmin, 0, 2, 6) | up(Mp2_4->Hmax, 0, 5, 1) | up(Mp2_4->Pcam, 1, 1, 0);
    buf_bs_nb_0[28] = up(Mp2_4->Pcam, 0, 1, 7) | up(Mp2_4->Prk, 0, 1, 6) | up(Mp2_4->Pvosst, 0, 1, 5) | up(Mp2_4->Psb, 0, 1, 4) |
        up(Mp2_4->Pblag, 0, 1, 3) | up(Mp2_4->Psb_priz, 0, 1, 2) | up(Mp2_4->Psb_geo, 0, 1, 1) | up(Mp2_4->Psb_t, 0, 1, 0);
    buf_bs_nb_0[29] =  up(Mp2_4->Psb_har_priz, 0, 1, 7) | up(Mp2_4->Psb_p, 0, 1, 6) | up(Mp2_4->Psb_h, 0, 1, 5) |
        up(Mp2_4->Psb_coor, 0, 1, 4) | up(Mp2_4->Psb_usl, 0, 1, 3);

}

void
FormBUF_BSnv(int brtk, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2, Mp2_2_t *Mp2_3,
        Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, BUF_BSnv_t *BUF_BSnv)
{
    int i;
    unsigned char buf_bs_nb_1[size_1], buf_bs_nb_2[size_2];

    for( i = 0; i < Mp2_1->Npr2; i++)
    {
        if((Mp2_4[i].Pd && brtk) || (!brtk))
        {
            if (BUF_BSnv->Nbyte_z + sizeof(buf_bs_nb_2) <= BUF_BSnv_sz) {
                up_bs2(&Mp2_4[i], buf_bs_nb_2);
                memcpy(BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_z, &buf_bs_nb_2, sizeof(buf_bs_nb_2));
                BUF_BSnv->Nbyte_z += sizeof(buf_bs_nb_2);
                BUF_BSnv->Npr2_nv++;
            } else {
                BUF_BSnv->pr2_lost_cnt++;
            }
        }
    }

    for( i = 0; i < Mp2_1->Npr1; i++)
    {
        if((Mp2_2[i].Pd && brtk) || (!brtk))
        {
            if (BUF_BSnv->Nbyte_z + sizeof(buf_bs_nb_1) <= BUF_BSnv_sz) {
                up_bs1(&Mp2_2[i], buf_bs_nb_1);
                memcpy(BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_z, &buf_bs_nb_1, sizeof(buf_bs_nb_1));
                BUF_BSnv->Nbyte_z += sizeof(buf_bs_nb_1);
                BUF_BSnv->Npr1_nv++;
            } else {
                BUF_BSnv->pr1_lost_cnt++;
            }
        }
    }

    for( i = 0; i < Mp2_1->Nit2; i++)
    {
        if((Mp2_5[i].Pd && brtk) || (!brtk))
        {
            if (BUF_BSnv->Nbyte_z + sizeof(buf_bs_nb_2) <= BUF_BSnv_sz) {
                up_bs2(&Mp2_5[i], buf_bs_nb_2);
                memcpy(BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_z, &buf_bs_nb_2, sizeof(buf_bs_nb_2));
                BUF_BSnv->Nbyte_z += sizeof(buf_bs_nb_2);
                BUF_BSnv->Nit2_nv++;
            } else {
                BUF_BSnv->it2_lost_cnt++;
            }
        }
    }

    for( i = 0; i < Mp2_1->Nit1; i++)
    {
        if((Mp2_3[i].Pd && brtk) || (!brtk))
        {
            if (BUF_BSnv->Nbyte_z + sizeof(buf_bs_nb_1) <= BUF_BSnv_sz) {
                up_bs1(&Mp2_3[i], buf_bs_nb_1);
                memcpy(BUF_BSnv->M_BSnv + BUF_BSnv->Nbyte_z, &buf_bs_nb_1, sizeof(buf_bs_nb_1));
                BUF_BSnv->Nbyte_z += sizeof(buf_bs_nb_1);
                BUF_BSnv->Nit1_nv++;
            } else {
                BUF_BSnv->it1_lost_cnt++;
            }
        }
    }


}

void up_sli(Mp1_t *Mp1, M_VIX_t *M_VIX)
{
    int i, j, n_zap;

    M_VIX->par_or.nz_tsut[0] = Mp1->Nsli_or << 24 | (Mp1->par_or.Tor.Nsut & 0xFFFF);
    M_VIX->par_or.nz_tsut[1] = Mp1->par_or.Tor.tsut;

    for (i = 0;i < 9;i++)
        M_VIX->par_or.M1_p[i] = Mp1->par_or.M1_p[i];

    for(i = 0; i < NorIK8max-1; i++)
        for(j = 0; j < 3; j++)
            M_VIX->par_or.dM[i][j] = Mp1->par_or.dM[i][j] & W(8);

    M_VIX->par_or.Psb_Pori = Mp1->par_or.Psb_t << 26;

    for(i = 0; i < NorIK8max; i++)
        M_VIX->par_or.Psb_Pori |= (Mp1->par_or.Psb_mu[i] & 0x01) << (25 - i);

    for(i = 0; i < NorIK8max; i++)
        M_VIX->par_or.Psb_Pori |= (Mp1->par_or.Pori[i] & 0x01) << (12 - i);

    for(i = 0; i < NorIK8max; i++)
        M_VIX->par_or.Pvosst_or |= (Mp1->par_or.Pvost[i] & 0x01) << (31 - i);


    for (n_zap = 0; n_zap < NpIK8max; n_zap++)
    {
        M_VIX->par_KA[n_zap].nz_tsut[0] = (n_zap == 0) ? (Mp1->Nsli_p << 30) : 0;
        M_VIX->par_KA[n_zap].nz_tsut[0] |= (Mp1->par_KA[n_zap].Pvost << 21) | (Mp1->par_KA[n_zap].Psb_t << 20) |
            (Mp1->par_KA[n_zap].Psb_r << 19) | (Mp1->par_KA[n_zap].Psb_v << 18) | (Mp1->par_KA[n_zap].Psb_sko << 17) |
            (Mp1->par_KA[n_zap].P_ASN << 16) | (Mp1->par_KA[n_zap].Tp.Nsut & 0xFFFF);
        M_VIX->par_KA[n_zap].nz_tsut[1] = Mp1->par_KA[n_zap].Tp.tsut;

        M_VIX->par_KA[n_zap].Coor_KA = Mp1->par_KA[n_zap].Coor_KA_p;
        M_VIX->par_KA[n_zap].V_KA = Mp1->par_KA[n_zap].V_KA_p;
        M_VIX->par_KA[n_zap].sko_KA = Mp1->par_KA[n_zap].sko_KA_p;
    }


    for (n_zap = 0; n_zap < NsmIK8max; n_zap++)
    {
        M_VIX->par_s[n_zap].nz_tsut[0] = (n_zap == 0) ? (Mp1->Nsli_sm << 30) : 0;
        M_VIX->par_s[n_zap].nz_tsut[0] |= (Mp1->par_sm[n_zap].Pvost << 16) | (Mp1->par_sm[n_zap].Tsm.Nsut & 0xFFFF);
        M_VIX->par_s[n_zap].nz_tsut[1] = Mp1->par_sm[n_zap].Tsm.tsut;
        M_VIX->par_s[n_zap].Coor_S = Mp1->par_sm[n_zap].Coor_S;
    }

	M_VIX->psiZ = Mp1->par_UPK.psiZ;
	M_VIX->psiY = Mp1->par_UPK.psiY;
	M_VIX->x_ug_f = Mp1->par_UPK.x_ug_f;
	M_VIX->y_ug_f = Mp1->par_UPK.y_ug_f;
	M_VIX->rastrUPK_K1 = Mp1->par_UPK.rastrUPK_K1;
	M_VIX->K2 = Mp1->par_UPK.K2;
	M_VIX->K3 = Mp1->par_UPK.K3;
	M_VIX->K4 = Mp1->par_UPK.K4;

}

void
up_zag_bs(Mp2_1_t *Mp2_1, M_VIX_t *M_VIX)
{
    M_VIX->zag_BS[0] = up_4_1(Mp2_1->Nsum1, Mp2_1->Nsum2, Mp2_1->Npr1, Mp2_1->Nit1);
    M_VIX->zag_BS[1] = up_4_1(Mp2_1->Npr2, Mp2_1->Nit2,  Mp2_1->Nnvid1, Mp2_1->Nnvid2);
}

int
up_4_1(int N1_, int N2_, int N3, int N4)
{
    int out = 0;

    out = (N1_ & 0xFF) << 24;
    out = out | ((N2_ & 0xFF) << 16);
    out = out | ((N3 & 0xFF) << 8);
    out = out | (N4 & 0xFF);
    return out;
}

int
up_fk(Res_fk_t *Res_fk)
{
    int FK = 0;

    FK = up_int(Res_fk->PS, 0, 1, 28) | up_int(Res_fk->Pd, 0, 1, 27) |
        up_int(Res_fk->P1, 0, 1, 26) | up_int(Res_fk->P2, 0, 1, 25) |
        up_int(Res_fk->P3, 0, 1, 24) | up_int(Res_fk->P4, 0, 1, 23);

    FK |= up_int(Res_fk->PFK2, 0, 1, 2) | up_int(Res_fk->p_PFK2, 0, 2, 0);

    return FK;

}

void up_R1(int pr, Pix_t *pix, unsigned int *R1_out)
{                //p1=0 - SHPK, pr=1 - UPK, pr=3 - FKPCH
    int i, j, c_gr = 0;

    switch (pr) {
    case 0:
        c_gr = 602;
        break;
    case 1:
        c_gr = 567;
        break;
    case 2:
        c_gr = 70;
        break;
    }
    j = 0;
    for (i = 0; i < c_gr; i++) {
        R1_out[0 + i*43] = ((pix[0 + j * 32].x & 0x1FFF) << 19) | ((pix[0 + j * 32].y & 0x7FF) << 8) | ((pix[0 + j * 32].Af_i & 0xFF00) >> 8);
        R1_out[1 + i*43] = ((pix[0 + j * 32].Af_i & 0xFF) << 24) | (((pix[0 + j * 32].n - 1) & 0x7) << 21) | ((pix[1 + j * 32].x & 0x1FFF) << 8) | ((pix[1 + j * 32].y & 0x7F8) >> 3);
        R1_out[2 + i*43] = ((pix[1 + j * 32].y & 0x7) << 29) | ((pix[1 + j * 32].Af_i & 0xFFFF) << 13) | (((pix[1 + j * 32].n - 1) & 0x7) << 10) | ((pix[2 + j * 32].x & 0x1FF8) >> 3);
        R1_out[3 + i*43] = ((pix[2 + j * 32].x & 0x7) << 29) | ((pix[2 + j * 32].y & 0x7FF) << 18) | ((pix[2 + j * 32].Af_i & 0xFFFF) << 2) | (((pix[2 + j * 32].n - 1) & 0x6) >> 1);
        R1_out[4 + i*43] = (((pix[2 + j * 32].n - 1) & 0x1) << 31) | ((pix[3 + j * 32].x & 0x1FFF) << 18) | ((pix[3 + j * 32].y & 0x7FF) << 7) | ((pix[3 + j * 32].Af_i & 0xFE00) >> 9);
        R1_out[5 + i*43] = ((pix[3 + j * 32].Af_i & 0x1FF) << 23) | (((pix[3 + j * 32].n - 1) & 0x7) << 20) | ((pix[4 + j * 32].x & 0x1FFF) << 7) | ((pix[4 + j * 32].y & 0x7F0) >> 4);
        R1_out[6 + i*43] = ((pix[4 + j * 32].y & 0xF) << 28) | ((pix[4 + j * 32].Af_i & 0xFFFF) << 12) | (((pix[4 + j * 32].n - 1) & 0x7) << 9) | ((pix[5 + j * 32].x & 0x1FF0) >> 4);
        R1_out[7 + i*43] = ((pix[5 + j * 32].x & 0xF) << 28) | ((pix[5 + j * 32].y & 0x7FF) << 17) | ((pix[5 + j * 32].Af_i & 0xFFFF) << 1) | (((pix[5 + j * 32].n - 1) & 0x4) >> 2);
        R1_out[8 + i*43] = (((pix[5 + j * 32].n - 1) & 0x3) << 30) | ((pix[6 + j * 32].x & 0x1FFF) << 17) | ((pix[6 + j * 32].y & 0x7FF) << 6) | ((pix[6 + j * 32].Af_i & 0xFC00) >> 10);
        R1_out[9 + i*43] = ((pix[6 + j * 32].Af_i & 0x3FF) << 22) | (((pix[6 + j * 32].n - 1) & 0x7) << 19) | ((pix[7 + j * 32].x & 0x1FFF) << 6) | ((pix[7 + j * 32].y & 0x7E0) >> 5);
        R1_out[10 + i*43] = ((pix[7 + j * 32].y & 0x1F) << 27) | ((pix[7 + j * 32].Af_i & 0xFFFF) << 11) | (((pix[7 + j * 32].n - 1) & 0x7) << 8) | ((pix[8 + j * 32].x & 0x1FE0) >> 5);
        R1_out[11 + i*43] = ((pix[8 + j * 32].x & 0x1F) << 27) | ((pix[8 + j * 32].y & 0x7FF) << 16) | (pix[8 + j * 32].Af_i & 0xFFFF);
        R1_out[12 + i*43] = (((pix[8 + j * 32].n - 1) & 0x7) << 29) | ((pix[9 + j * 32].x & 0x1FFF) << 16) | ((pix[9 + j * 32].y & 0x7FF) << 5) | ((pix[9 + j * 32].Af_i & 0xF800) >> 11);
        R1_out[13 + i*43] = ((pix[9 + j * 32].Af_i & 0x7FF) << 21) | (((pix[9 + j * 32].n - 1) & 0x7) << 18) | ((pix[10 + j * 32].x & 0x1FFF) << 5) | ((pix[10 + j * 32].y & 0x7C0) >> 6);
        R1_out[14 + i*43] = ((pix[10 + j * 32].y & 0x3F) << 26) | ((pix[10 + j * 32].Af_i & 0xFFFF) << 10) | (((pix[10 + j * 32].n - 1) & 0x7) << 7) | ((pix[11 + j * 32].x & 0x1FC0) >> 6);
        R1_out[15 + i*43] = ((pix[11 + j * 32].x & 0x3F) << 26) | ((pix[11 + j * 32].y & 0x7FF) << 15) | ((pix[11 + j * 32].Af_i & 0xFFFE) >> 1);
        R1_out[16 + i*43] = ((pix[11 + j * 32].Af_i & 0x1) << 31) | (((pix[11 + j * 32].n - 1) & 0x7) << 28) | ((pix[12 + j * 32].x & 0x1FFF) << 15) | ((pix[12 + j * 32].y & 0x7FF) << 4) | ((pix[12 + j * 32].Af_i & 0xF000) >> 12);
        R1_out[17 + i*43] = ((pix[12 + j * 32].Af_i & 0xFFF) << 20) | (((pix[12 + j * 32].n - 1) & 0x7) << 17) | ((pix[13 + j * 32].x & 0x1FFF) << 4) | ((pix[13 + j * 32].y & 0x780) >> 7);
        R1_out[18 + i*43] = ((pix[13 + j * 32].y & 0x7F) << 25) | ((pix[13 + j * 32].Af_i & 0xFFFF) << 9) | (((pix[13 + j * 32].n - 1) & 0x7) << 6) | ((pix[14 + j * 32].x & 0x1F80) >> 7);
        R1_out[19 + i*43] = ((pix[14 + j * 32].x & 0x7F) << 25) | ((pix[14 + j * 32].y & 0x7FF) << 14) | ((pix[14 + j * 32].Af_i & 0xFFFC) >> 2);
        R1_out[20 + i*43] = ((pix[14 + j * 32].Af_i & 0x3) << 30) | (((pix[14 + j * 32].n - 1) & 0x7) << 27) | ((pix[15 + j * 32].x & 0x1FFF) << 14) | ((pix[15 + j * 32].y & 0x7FF) << 3) | ((pix[15 + j * 32].Af_i & 0xE000) >> 13);
        R1_out[21 + i*43] = ((pix[15 + j * 32].Af_i & 0x1FFF) << 19) | (((pix[15 + j * 32].n - 1) & 0x7) << 16) | ((pix[16 + j * 32].x & st2(17)) << 3) | ((pix[16 + j * 32].y >> 8) & st2(3));
        R1_out[22 + i*43] = ((pix[16 + j * 32].y & 0xFF) << 24) | ((pix[16 + j * 32].Af_i & st2(16)) << 8) | (((pix[16 + j * 32].n - 1) & 0x7) << 5) | ((pix[17 + j * 32].x >> 8) & st2(5));
        R1_out[23 + i*43] = ((pix[17 + j * 32].x & st2(8)) << 24) | ((pix[17 + j * 32].y & st2(11)) << 13) | ((pix[17 + j * 32].Af_i >> 3) & st2(13));
        R1_out[24 + i*43] = ((pix[17 + j * 32].Af_i & st2(3)) << 29) | (((pix[17 + j * 32].n - 1) & 0x7) << 26) | ((pix[18 + j * 32].x & st2(13)) << 13) | ((pix[18 + j * 32].y & st2(11)) << 2) | ((pix[18 + j * 32].Af_i >> 14) & st2(2));

        R1_out[25 + i*43] = ((pix[18 + j * 32].Af_i & st2(14)) << 18) | (((pix[18 + j * 32].n - 1) & 0x7) << 15) | ((pix[19 + j * 32].x & st2(13)) << 2) | ((pix[19 + j * 32].y >> 9) & st2(2));

        R1_out[26 + i*43] = ((pix[19 + j * 32].y & st2(9)) << 23) | ((pix[19 + j * 32].Af_i & st2(16)) << 7) | (((pix[19 + j * 32].n - 1) & 0x7) << 4) | ((pix[20 + j * 32].x  >> 9)& st2(4));
        R1_out[27 + i*43] = ((pix[20 + j * 32].x & st2(9)) << 23) | ((pix[20 + j * 32].y & st2(11)) << 12) | ((pix[20 + j * 32].Af_i >> 4) & st2(12));
        R1_out[28 + i*43] = ((pix[20 + j * 32].Af_i & 0xF) << 28) | (((pix[20 + j * 32].n - 1) & 0x7) << 25) | ((pix[21 + j * 32].x & 0x1FFF) << 12) | ((pix[21 + j * 32].y & 0x7FF) << 1) | ((pix[21 + j * 32].Af_i & 0x8000) >> 15);
        R1_out[29 + i*43] = ((pix[21 + j * 32].Af_i & 0x7FFF) << 17) | (((pix[21 + j * 32].n - 1) & 0x7) << 14) | ((pix[22 + j * 32].x & 0x1FFF) << 1) | ((pix[22 + j * 32].y & 0x400) >> 10);
        R1_out[30 + i*43] = ((pix[22 + j * 32].y & 0x3FF) << 22) | ((pix[22 + j * 32].Af_i & 0xFFFF) << 6) | (((pix[22 + j * 32].n - 1) & 0x7) << 3) | ((pix[23 + j * 32].x & 0x1C00) >> 10);
        R1_out[31 + i*43] = ((pix[23 + j * 32].x & 0x3FF) << 22) | ((pix[23 + j * 32].y & 0x7FF) << 11) | ((pix[23 + j * 32].Af_i & 0xFFE0) >> 5);
        R1_out[32 + i*43] = ((pix[23 + j * 32].Af_i & 0x1F) << 27) | (((pix[23 + j * 32].n - 1) & 0x7) << 24) | ((pix[24 + j * 32].x & 0x1FFF) << 11) | (pix[24 + j * 32].y & 0x7FF);
        R1_out[33 + i*43] = ((pix[24 + j * 32].Af_i & 0xFFFF) << 16) | (((pix[24 + j * 32].n - 1) & 0x7) << 13) | (pix[25 + j * 32].x & 0x1FFF);
        R1_out[34 + i*43] = ((pix[25 + j * 32].y & 0x7FF) << 21) | ((pix[25 + j * 32].Af_i & 0xFFFF) << 5) | (((pix[25 + j * 32].n - 1) & 0x7) << 2) | ((pix[26 + j * 32].x & 0x1800) >> 11);
        R1_out[35 + i*43] = ((pix[26 + j * 32].x & 0x7FF) << 21) | ((pix[26 + j * 32].y & 0x7FF) << 10) | ((pix[26 + j * 32].Af_i & 0xFFC0) >> 6);
        R1_out[36 + i*43] = ((pix[26 + j * 32].Af_i & 0x3F) << 26) | (((pix[26 + j * 32].n - 1) & 0x7) << 23) | ((pix[27 + j * 32].x & 0x1FFF) << 10) | ((pix[27 + j * 32].y & 0x7FE) >> 1);
        R1_out[37 + i*43] = ((pix[27 + j * 32].y & 0x1) << 31) | ((pix[27 + j * 32].Af_i & 0xFFFF) << 15) | (((pix[27 + j * 32].n - 1) & 0x7) << 12) | ((pix[28 + j * 32].x & 0x1FFE) >> 1);
        R1_out[38 + i*43] = ((pix[28 + j * 32].x & 0x1) << 31) | ((pix[28 + j * 32].y & 0x7FF) << 20) | ((pix[28 + j * 32].Af_i & 0xFFFF) << 4) | (((pix[28 + j * 32].n - 1) & 0x7) << 1) | ((pix[29 + j * 32].x & 0x1000) >> 12);
        R1_out[39 + i*43] = ((pix[29 + j * 32].x & 0xFFF) << 20) | ((pix[29 + j * 32].y & 0x7FF) << 9) | ((pix[29 + j * 32].Af_i & 0xFF80) >> 7);
        R1_out[40 + i*43] = ((pix[29 + j * 32].Af_i & 0x7F) << 25) | (((pix[29 + j * 32].n - 1) & 0x7) << 22) | ((pix[30 + j * 32].x & 0x1FFF) << 9) | ((pix[30 + j * 32].y & 0x7FC) >> 2);
        R1_out[41 + i*43] = ((pix[30 + j * 32].y & 0x3) << 30) | ((pix[30 + j * 32].Af_i & 0xFFFF) << 14) | (((pix[30 + j * 32].n - 1) & 0x7) << 11) | ((pix[31 + j * 32].x & 0x1FFC) >> 2);
        R1_out[42 + i*43] = ((pix[31 + j * 32].x & 0x3) << 30) | ((pix[31 + j * 32].y & 0x7FF) << 19) | ((pix[31 + j * 32].Af_i & 0xFFFF) << 3) | ((pix[31 + j * 32].n - 1) & 0x7);

        j++;
    }
    if ((pr == 0) || (pr == 2)) {
        R1_out[0 + i*43] = ((pix[0 + j * 32].x & 0x1FFF) << 19) | ((pix[0 + j * 32].y & 0x7FF) << 8) | ((pix[0 + j * 32].Af_i & 0xFF00) >> 8);
        R1_out[1 + i*43] = ((pix[0 + j * 32].Af_i & 0xFF) << 24) | (((pix[0 + j * 32].n - 1) & 0x7) << 21) | ((pix[1 + j * 32].x & 0x1FFF) << 8) | ((pix[1 + j * 32].y & 0x7F8) >> 3);
        R1_out[2 + i*43] = ((pix[1 + j * 32].y & 0x7) << 29) | ((pix[1 + j * 32].Af_i & 0xFFFF) << 13) | (((pix[1 + j * 32].n - 1) & 0x7) << 10) | ((pix[2 + j * 32].x & 0x1FF8) >> 3);
        R1_out[3 + i*43] = ((pix[2 + j * 32].x & 0x7) << 29) | ((pix[2 + j * 32].y & 0x7FF) << 18) | ((pix[2 + j * 32].Af_i & 0xFFFF) << 2) | (((pix[2 + j * 32].n - 1) & 0x6) >> 1);
        R1_out[4 + i*43] = (((pix[2 + j * 32].n - 1) & 0x1) << 31) | ((pix[3 + j * 32].x & 0x1FFF) << 18) | ((pix[3 + j * 32].y & 0x7FF) << 7) | ((pix[3 + j * 32].Af_i & 0xFE00) >> 9);
        R1_out[5 + i*43] = ((pix[3 + j * 32].Af_i & 0x1FF) << 23) | (((pix[3 + j * 32].n - 1) & 0x7) << 20) | ((pix[4 + j * 32].x & 0x1FFF) << 7) | ((pix[4 + j * 32].y & 0x7F0) >> 4);
        R1_out[6 + i*43] = ((pix[4 + j * 32].y & 0xF) << 28) | ((pix[4 + j * 32].Af_i & 0xFFFF) << 12) | (((pix[4 + j * 32].n - 1) & 0x7) << 9) | ((pix[5 + j * 32].x & 0x1FF0) >> 4);
        R1_out[7 + i*43] = ((pix[5 + j * 32].x & 0xF) << 28) | ((pix[5 + j * 32].y & 0x7FF) << 17) | ((pix[5 + j * 32].Af_i & 0xFFFF) << 1) | (((pix[5 + j * 32].n - 1) & 0x4) >> 2);
        R1_out[8 + i*43] = (((pix[5 + j * 32].n - 1) & 0x3) << 30) | ((pix[6 + j * 32].x & 0x1FFF) << 17) | ((pix[6 + j * 32].y & 0x7FF) << 6) | ((pix[6 + j * 32].Af_i & 0xFC00) >> 10);
        R1_out[9 + i*43] = ((pix[6 + j * 32].Af_i & 0x3FF) << 22) | (((pix[6 + j * 32].n - 1) & 0x7) << 19) | ((pix[7 + j * 32].x & 0x1FFF) << 6) | ((pix[7 + j * 32].y & 0x7E0) >> 5);
        R1_out[10 + i*43] = ((pix[7 + j * 32].y & 0x1F) << 27) | ((pix[7 + j * 32].Af_i & 0xFFFF) << 11) | (((pix[7 + j * 32].n - 1) & 0x7) << 8) | ((pix[8 + j * 32].x & 0x1FE0) >> 5);
        R1_out[11 + i*43] = ((pix[8 + j * 32].x & 0x1F) << 27) | ((pix[8 + j * 32].y & 0x7FF) << 16) | (pix[8 + j * 32].Af_i & 0xFFFF);
        R1_out[12 + i*43] = (((pix[8 + j * 32].n - 1) & 0x7) << 29) | ((pix[9 + j * 32].x & 0x1FFF) << 16) | ((pix[9 + j * 32].y & 0x7FF) << 5) | ((pix[9 + j * 32].Af_i & 0xF800) >> 11);
        R1_out[13 + i*43] = ((pix[9 + j * 32].Af_i & 0x7FF) << 21) | (((pix[9 + j * 32].n - 1) & 0x7) << 18) | ((pix[10 + j * 32].x & 0x1FFF) << 5) | ((pix[10 + j * 32].y & 0x7C0) >> 6);
        R1_out[14 + i*43] = ((pix[10 + j * 32].y & 0x3F) << 26) | ((pix[10 + j * 32].Af_i & 0xFFFF) << 10) | (((pix[10 + j * 32].n - 1) & 0x7) << 7) | ((pix[11 + j * 32].x & 0x1FC0) >> 6);
        R1_out[15 + i*43] = ((pix[11 + j * 32].x & 0x3F) << 26) | ((pix[11 + j * 32].y & 0x7FF) << 15) | ((pix[11 + j * 32].Af_i & 0xFFFE) >> 1);
        R1_out[16 + i*43] = ((pix[11 + j * 32].Af_i & 0x1) << 31) | (((pix[11 + j * 32].n - 1) & 0x7) << 28) | ((pix[12 + j * 32].x & 0x1FFF) << 15) | ((pix[12 + j * 32].y & 0x7FF) << 4) | ((pix[12 + j * 32].Af_i & 0xF000) >> 12);
        R1_out[17 + i*43] = ((pix[12 + j * 32].Af_i & 0xFFF) << 20) | (((pix[12 + j * 32].n - 1) & 0x7) << 17) | ((pix[13 + j * 32].x & 0x1FFF) << 4) | ((pix[13 + j * 32].y & 0x780) >> 7);
        R1_out[18 + i*43] = ((pix[13 + j * 32].y & 0x7F) << 25) | ((pix[13 + j * 32].Af_i & 0xFFFF) << 9) | (((pix[13 + j * 32].n - 1) & 0x7) << 6);
    }
    if (pr == 2) {
        R1_out[18 + i*43] |= ((pix[14 + j * 32].x & 0x1F80) >> 7);
        R1_out[19 + i*43] = ((pix[14 + j * 32].x & 0x7F) << 25) | ((pix[14 + j * 32].y & 0x7FF) << 14) | ((pix[14 + j * 32].Af_i & 0xFFFC) >> 2);
        R1_out[20 + i*43] = ((pix[14 + j * 32].Af_i & 0x3) << 30) | (((pix[14 + j * 32].n - 1) & 0x7) << 27) | ((pix[15 + j * 32].x & 0x1FFF) << 14) | ((pix[15 + j * 32].y & 0x7FF) << 3) | ((pix[15 + j * 32].Af_i & 0xE000) >> 13);
        R1_out[21 + i*43] = ((pix[15 + j * 32].Af_i & 0x1FFF) << 19) | (((pix[15 + j * 32].n - 1) & 0x7) << 16) | ((pix[16 + j * 32].x & 0x1FFF) << 3) | ((pix[16 + j * 32].y & 0x700) >> 8);
        R1_out[22 + i*43] = ((pix[16 + j * 32].y & 0xFF) << 24) | ((pix[16 + j * 32].Af_i & 0xFFFF) << 8) | (((pix[16 + j * 32].n - 1) & 0x7) << 5) | ((pix[17 + j * 32].x & 0x1F00) >> 8);
        R1_out[23 + i*43] = ((pix[17 + j * 32].x & 0xFF) << 24) | ((pix[17 + j * 32].y & 0x7FF) << 13) | ((pix[17 + j * 32].Af_i & 0xFFF8) >> 3);
        R1_out[24 + i*43] = ((pix[17 + j * 32].Af_i & 0x7) << 29) | (((pix[17 + j * 32].n - 1) & 0x7) << 26) | ((pix[18 + j * 32].x & 0x1FFF) << 13) | ((pix[18 + j * 32].y & 0x7FF) << 2) | ((pix[18 + j * 32].Af_i & 0xc000) >> 14);
        R1_out[25 + i*43] = ((pix[18 + j * 32].Af_i & 0x3FFF) << 18) | (((pix[18 + j * 32].n - 1) & 0x7) << 15) | ((pix[19 + j * 32].x & 0x1FFF) << 2) | ((pix[19 + j * 32].y & 0x600) >> 9);
        R1_out[26 + i*43] = ((pix[19 + j * 32].y & 0x1FF) << 23) | ((pix[19 + j * 32].Af_i & 0xFFFF) << 7) | (((pix[19 + j * 32].n - 1) & 0x7) << 4) | ((pix[20 + j * 32].x & 0x1E00) >> 9);
        R1_out[27 + i*43] = ((pix[20 + j * 32].x & 0x1FF) << 23) | ((pix[20 + j * 32].y & 0x7FF) << 12) | ((pix[20 + j * 32].Af_i & 0xFFF0) >> 4);
        R1_out[28 + i*43] = ((pix[20 + j * 32].Af_i & 0xF) << 28) | (((pix[20 + j * 32].n - 1) & 0x7) << 25) | ((pix[21 + j * 32].x & 0x1FFF) << 12) | ((pix[21 + j * 32].y & 0x7FF) << 1) | ((pix[21 + j * 32].Af_i & 0x8000) >> 15);
        R1_out[29 + i*43] = ((pix[21 + j * 32].Af_i & 0x7FFF) << 17) | (((pix[21 + j * 32].n - 1) & 0x7) << 14) | ((pix[22 + j * 32].x & 0x1FFF) << 1) | ((pix[22 + j * 32].y & 0x400) >> 10);
        R1_out[30 + i*43] = ((pix[22 + j * 32].y & 0x3FF) << 22) | ((pix[22 + j * 32].Af_i & 0xFFFF) << 6) | (((pix[22 + j * 32].n - 1) & 0x7) << 3) | ((pix[23 + j * 32].x & 0x1C00) >> 10);
        R1_out[31 + i*43] = ((pix[23 + j * 32].x & 0x3FF) << 22) | ((pix[23 + j * 32].y & 0x7FF) << 11) | ((pix[23 + j * 32].Af_i & 0xFFE0) >> 5);
        R1_out[32 + i*43] = ((pix[23 + j * 32].Af_i & 0x1F) << 27) | (((pix[23 + j * 32].n - 1) & 0x7) << 24) | ((pix[24 + j * 32].x & 0x1FFF) << 11) | (pix[24 + j * 32].y & 0x7FF);
        R1_out[33 + i*43] = ((pix[24 + j * 32].Af_i & 0xFFFF) << 16) | (((pix[24 + j * 32].n - 1) & 0x7) << 13) | (pix[25 + j * 32].x & 0x1FFF);
        R1_out[34 + i*43] = ((pix[25 + j * 32].y & 0x7FF) << 21) | ((pix[25 + j * 32].Af_i & 0xFFFF) << 5) | (((pix[25 + j * 32].n - 1) & 0x7) << 2) | ((pix[26 + j * 32].x & 0x1800) >> 11);
        R1_out[35 + i*43] = ((pix[26 + j * 32].x & 0x7FF) << 21) | ((pix[26 + j * 32].y & 0x7FF) << 10) | ((pix[26 + j * 32].Af_i & 0xFFC0) >> 6);
        R1_out[36 + i*43] = ((pix[26 + j * 32].Af_i & 0x3F) << 26) | (((pix[26 + j * 32].n - 1) & 0x7) << 23) | ((pix[27 + j * 32].x & 0x1FFF) << 10) | ((pix[27 + j * 32].y & 0x7FE) >> 1);
        R1_out[37 + i*43] = ((pix[27 + j * 32].y & 0x1) << 31) | ((pix[27 + j * 32].Af_i & 0xFFFF) << 15) | (((pix[27 + j * 32].n - 1) & 0x7) << 12) | ((pix[28 + j * 32].x & 0x1FFE) >> 1);
    }
}

void up_Tk(T_int_t Tk, M_VIX_t *M_VIX)
{
    M_VIX->Nsut = Tk.Nsut;
    M_VIX->Tsut_mls = Tk.tsut;
}

#endif

#ifndef _MultiCore

void print_fvi(int Nk,T_int_t *Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
               Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, Mp3_t *Mp3,
               R1_t *R1s, R1_t *R1u, pr_sboi_to_t *Psb_s, pr_sboi_to_t *Psb_u,
               char *out_dir)
{
    FILE *f1;
    char name[256];
    int i, j, Num_BM;

    snprintf(name, 256, "%s/kdr%04d.xls", out_dir, Nk);

    if ((f1 = fopen(name, "wb")) == NULL)
        return;
    fprintf(f1, "***Nk%d\t\nNsut\ttsut\n", Nk);
    fprintf(f1, "%d\t%d\n", Tk->Nsut, Tk->tsut);
    fprintf(f1, "Mp3\tFK SPK\nPS\tPd\tP1\tP2\tP3\tP4\tPFK2\tp_PFK2\n");
    fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            Mp3->Res_fk.PS, Mp3->Res_fk.Pd,
            Mp3->Res_fk.P1, Mp3->Res_fk.P2, Mp3->Res_fk.P3,
            Mp3->Res_fk.P4, Mp3->Res_fk.PFK2, Mp3->Res_fk.p_PFK2);
    fprintf(f1, "Mp3\tFK UPK\nPS\tPd\tP1\tP2\tP3\tP4\tPFK2\tp_PFK2\n");
    fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            Mp3->Res_fk1.PS, Mp3->Res_fk1.Pd,
            Mp3->Res_fk1.P1, Mp3->Res_fk1.P2, Mp3->Res_fk1.P3,
            Mp3->Res_fk1.P4, Mp3->Res_fk1.PFK2, Mp3->Res_fk1.p_PFK2);


#ifndef _WITHOUT_SLI_IK8

    fprintf(f1, "\nNsli_p\tNsut\ttsut\tCoor_KA_p.X\tCoor_KA_p.Y\tCoor_KA_p.Z\t");
    fprintf(f1, "V_KA_p.X\tV_KA_p.Y\tV_KA_p.Z\t"
                "sko_KA_p.X\tsko_KA_p.Y\tsko_KA_p.Z \tPvost\tPsb_t\tPsb_r\tPsb_v\tPsb_sko\tP_ASN\n");

    for (i = 0; i < Mp1->Nsli_p;i++)
        fprintf(f1, "%d\t%d\t%d\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%d\t%d\t%d\t%d\t%d\t%d\n", i + 1,
                Mp1->par_KA[i].Tp.Nsut, Mp1->par_KA[i].Tp.tsut,
                Mp1->par_KA[i].Coor_KA_p.X, Mp1->par_KA[i].Coor_KA_p.Y,
                Mp1->par_KA[i].Coor_KA_p.Z,
                Mp1->par_KA[i].V_KA_p.X, Mp1->par_KA[i].V_KA_p.Y,
                Mp1->par_KA[i].V_KA_p.Z, Mp1->par_KA[i].sko_KA_p.X,
                Mp1->par_KA[i].sko_KA_p.Y, Mp1->par_KA[i].sko_KA_p.Z,
                Mp1->par_KA[i].Pvost, Mp1->par_KA[i].Psb_t, Mp1->par_KA[i].Psb_r,
                Mp1->par_KA[i].Psb_v, Mp1->par_KA[i].Psb_sko, Mp1->par_KA[i].P_ASN);

    fprintf(f1, "\nNsli_or\tNsut\ttsut\n");
    fprintf(f1, "%d\t%d\t%d\n", Mp1->Nsli_or, Mp1->par_or.Tor.Nsut, Mp1->par_or.Tor.tsut);

    for (i = 0; i < 9;i++)
        fprintf(f1, "M1_p[%d]\t", i);
    fprintf(f1, "\n");
    for (i = 0; i < 9;i++)
        fprintf(f1, "%f\t", Mp1->par_or.M1_p[i]);
    fprintf(f1, "\n");

    for (i = 0; i < Mp1->Nsli_or - 1; i++)
        for(j = 0; j < 3; j++)
            fprintf(f1, "dM[%d][%d]\t", i, j);
    fprintf(f1, "\n");
    for (i = 0; i < Mp1->Nsli_or - 1; i++)
        for(j = 0; j < 3; j++)
            fprintf(f1, "%d\t", Mp1->par_or.dM[i][j]);
    fprintf(f1, "\n");

    for (i = 0; i < Mp1->Nsli_or; i++)
        fprintf(f1, "Pori[%d]\t", i);
    fprintf(f1, "\n");
    for (i = 0; i < Mp1->Nsli_or; i++)
        fprintf(f1, "%d\t", Mp1->par_or.Pori[i]);
    fprintf(f1, "\n");

    for (i = 0; i < Mp1->Nsli_or; i++)
        fprintf(f1, "Pvost[%d]\t", i);
    fprintf(f1, "\n");
    for (i = 0; i < Mp1->Nsli_or; i++)
        fprintf(f1, "%d\t", Mp1->par_or.Pvost[i]);
    fprintf(f1, "\n");

    for (i = 0; i < Mp1->Nsli_or - 1; i++)
        fprintf(f1, "Psb_mu[%d]\t", i);
    fprintf(f1, "\n");
    for (i = 0; i < Mp1->Nsli_or - 1; i++)
        fprintf(f1, "%d\t", Mp1->par_or.Psb_mu[i]);
    fprintf(f1, "\n");

    fprintf(f1, "\nNsli_s\tNsut\ttsut\tCoor_s.X\tCoor_s.Y\tCoor_s.Z\tPvost\n");

    for (i = 0; i < Mp1->Nsli_sm;i++)
        fprintf(f1, "%d\t%d\t%d\t%f\t%f\t%f\t%d\n", i,
            Mp1->par_sm[i].Tsm.Nsut, Mp1->par_sm[i].Tsm.tsut,
            Mp1->par_sm[i].Coor_S.X, Mp1->par_sm[i].Coor_S.Y,
            Mp1->par_sm[i].Coor_S.Z, Mp1->par_KA[i].Pvost);

#endif

    fprintf(f1, "Mp2_1\nNsum1\tNsum2\tNpr1\tNit1\tNpr2\tNit2\n");
    fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\n", Mp2_1->Nsum1, Mp2_1->Nsum2,
            Mp2_1->Npr1, Mp2_1->Nit1, Mp2_1->Npr2, Mp2_1->Nit2);

   //jv
   if (Mp2_1->Nit2 != 0)
        fprintf(f1, "Mp2_4\nNcel\tNom\tPvsoob\tPsoob\tDlst\tShst\t"
                "Ae\tBe\tEe\tTobn.Nsut\tTobn.tsut_s\tTobn.tsut_ds\t"
                "Tnab\tPd\tPbao\tPrk\tAlfa\tBeta\tPmin\tPmax\tHmin\t"
                "Hmax\tPcam\tPvost\tPsb\tPblag\tPsb_priz\tPsb_geo\tPsb_t"
                "Psb_har_priz\tPsb_p\tPsb_h\tPsb_coor\tPsb_usl\n");
    for (i = 0;i < Mp2_1->Nit2;i++)
        fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t"
                "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", i + 1,
                Mp2_5[i].Nom, Mp2_5[i].Pvsoob, Mp2_5[i].Psoob,
                Mp2_5[i].Dlst, Mp2_5[i].Shst, Mp2_5[i].Ae, Mp2_5[i].Be, Mp2_5[i].Ee,
                Mp2_5[i].Tobn.Nsut, Mp2_5[i].Tobn.tsut_s, Mp2_5[i].Tobn.tsut_ds,
                Mp2_5[i].Tnab, Mp2_5[i].Pd, Mp2_5[i].Pbao, Mp2_5[i].Prk, Mp2_5[i].Alfa,
                Mp2_5[i].Beta, Mp2_5[i].Pmin, Mp2_5[i].Pmax, Mp2_5[i].Hmin, Mp2_5[i].Hmax,
                Mp2_5[i].Pcam, Mp2_5[i].Pvosst, Mp2_5[i].Psb, Mp2_5[i].Pblag, Mp2_5[i].Psb_priz,
                Mp2_5[i].Psb_geo, Mp2_5[i].Psb_t, Mp2_5[i].Psb_har_priz, Mp2_5[i].Psb_p,
                Mp2_5[i].Psb_h, Mp2_5[i].Psb_coor, Mp2_5[i].Psb_usl);

    if (Mp2_1->Npr2 != 0)
             fprintf(f1, "Mp2_5\nNcel\tNom\tPvsoob\tPsoob\tDlst\tShst\t"
                "Ae\tBe\tEe\tTobn.Nsut\tTobn.tsut_s\tTobn.tsut_ds\t"
                "Tnab\tPd\tPbao\tPrk\tAlfa\tBeta\tPmin\tPmax\tHmin\t"
                "Hmax\tPcam\tPvost\tPsb\tPblag\tPsb_priz\tPsb_geo\tPsb_t"
                "Psb_har_priz\tPsb_p\tPsb_h\tPsb_coor\tPsb_usl\n");
    for (i = 0;i < Mp2_1->Npr2;i++)
        fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t"
                "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", i,
                Mp2_4[i].Nom, Mp2_4[i].Pvsoob, Mp2_4[i].Psoob,
                Mp2_4[i].Dlst, Mp2_4[i].Shst, Mp2_4[i].Ae, Mp2_4[i].Be, Mp2_4[i].Ee,
                Mp2_4[i].Tobn.Nsut, Mp2_4[i].Tobn.tsut_s, Mp2_4[i].Tobn.tsut_ds,
                Mp2_4[i].Tnab, Mp2_4[i].Pd, Mp2_4[i].Pbao, Mp2_4[i].Prk, Mp2_4[i].Alfa,
                Mp2_4[i].Beta, Mp2_4[i].Pmin, Mp2_4[i].Pmax, Mp2_4[i].Hmin, Mp2_4[i].Hmax,
                Mp2_4[i].Pcam, Mp2_4[i].Pvosst, Mp2_4[i].Psb, Mp2_4[i].Pblag, Mp2_4[i].Psb_priz,
                Mp2_4[i].Psb_geo, Mp2_4[i].Psb_t, Mp2_4[i].Psb_har_priz, Mp2_4[i].Psb_p,
                Mp2_4[i].Psb_h, Mp2_4[i].Psb_coor, Mp2_4[i].Psb_usl);

   //
    if (Mp2_1->Npr1 != 0)
        fprintf(f1, "Mp2_2\nNcel\tNom\tPvsoob\tPsoob\tPf\tNst\tDlst\tShst\t"
                "Ae\tBe\tEe\tAzst\tdAzst\tTmin\tTmax\tTobn.Nsut\tTobn.tsut\t"
                "Tsopr\tTsopr1\tTsopr2\tTsopr3\tPst\tNn\tNv\tKl\tPd\tGos\tTip\t"
                "Pcam\tA01\tA11\tA21\tB01\tB11\tB21\tA02\tA12\tA22\tB02\tB12\tB22\t"
                "Nst\tPcam1\tPblag\tPvost\tPsb\tPsb_priz\tPsb_geo\tPsb_tst\tPsb_t\t"
                "Psb_st\tPsb_har_priz\tPsb_koef1\tPsb_koef2\tPsb_usl\tNsbkdr\tNsbfr\tNsbPO\tNB_SLI\n");
    for (i = 0;i < Mp2_1->Npr1;i++)
        fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t"
                    "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t"
                    "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d"
                    "\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", i,
                Mp2_2[i].Nom, Mp2_2[i].Pvsoob, Mp2_2[i].Psoob, Mp2_2[i].Pf,
                Mp2_2[i].Nst,
                Mp2_2[i].Dlst, Mp2_2[i].Shst, Mp2_2[i].Ae, Mp2_2[i].Be, Mp2_2[i].Ee,
                Mp2_2[i].Azst, Mp2_2[i].dAzst, Mp2_2[i].Tmin, Mp2_2[i].Tmax,
                Mp2_2[i].Tobn.Nsut, Mp2_2[i].Tobn.tsut, Mp2_2[i].Tsopr,
                Mp2_2[i].Tsopr1, Mp2_2[i].Tsopr2, Mp2_2[i].Tsopr3,
                Mp2_2[i].Pst, Mp2_2[i].Nn, Mp2_2[i].Nv, Mp2_2[i].Kl,
                Mp2_2[i].Pd, Mp2_2[i].Gos, Mp2_2[i].Tip,
                Mp2_2[i].Pcam,
                Mp2_2[i].A01, Mp2_2[i].A11, Mp2_2[i].A21, Mp2_2[i].B01, Mp2_2[i].B11, Mp2_2[i].B21,
                Mp2_2[i].A02, Mp2_2[i].A12, Mp2_2[i].A22, Mp2_2[i].B02, Mp2_2[i].B12, Mp2_2[i].B22,
                Mp2_2[i].Nst, Mp2_2[i].Pcam1, Mp2_2[i].Pblag, Mp2_2[i].Pvosst, Mp2_2[i].Psb,
                Mp2_2[i].Psb_priz, Mp2_2[i].Psb_geo, Mp2_2[i].Psb_tst, Mp2_2[i].Psb_t,
                Mp2_2[i].Psb_st, Mp2_2[i].Psb_har_priz, Mp2_2[i].Psb_koef1, Mp2_2[i].Psb_koef2,
                Mp2_2[i].Psb_usl, Mp2_2[i].Nsbkdr, Mp2_2[i].Nsbfr, Mp2_2[i].NsbPO, Mp2_2[i].NB_SLI);

    if (Mp2_1->Nit1 != 0)
        fprintf(f1, "Mp2_3\nNcel\tNom\tPvsoob\tPsoob\tPf\tNst\tDlst\tShst\t"
                "Ae\tBe\tEe\tAzst\tdAzst\tTmin\tTmax\tTobn.Nsut\tTobn.tsut\t"
                "Tsopr\tTsopr1\tTsopr2\tTsopr3\tPst\tNn\tNv\tKl\tPd\tGos\tTip\t"
                "Pcam\tA01\tA11\tA21\tB01\tB11\tB21\tA02\tA12\tA22\tB02\tB12\tB22\t"
                "Nst\tPcam1\tPblag\tPvost\tPsb\tPsb_priz\tPsb_geo\tPsb_tst\tPsb_t\t"
                "Psb_st\tPsb_har_priz\tPsb_koef1\tPsb_koef2\tPsb_usl\tNsbkdr\tNsbfr\tNsbPO\tNB_SLI\n");
    for (i = 0;i < Mp2_1->Nit1;i++)
        fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t"
                    "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t"
                    "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d"
                    "\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", i,
                Mp2_3[i].Nom, Mp2_3[i].Pvsoob, Mp2_3[i].Psoob, Mp2_3[i].Pf,
                Mp2_3[i].Nst,
                Mp2_3[i].Dlst, Mp2_3[i].Shst, Mp2_3[i].Ae, Mp2_3[i].Be, Mp2_3[i].Ee,
                Mp2_3[i].Azst, Mp2_3[i].dAzst, Mp2_3[i].Tmin, Mp2_3[i].Tmax,
                Mp2_3[i].Tobn.Nsut, Mp2_3[i].Tobn.tsut, Mp2_3[i].Tsopr,
                Mp2_3[i].Tsopr1, Mp2_3[i].Tsopr2, Mp2_3[i].Tsopr3,
                Mp2_3[i].Pst, Mp2_3[i].Nn, Mp2_3[i].Nv, Mp2_3[i].Kl,
                Mp2_3[i].Pd, Mp2_3[i].Gos, Mp2_3[i].Tip,
                Mp2_3[i].Pcam,
                Mp2_3[i].A01, Mp2_3[i].A11, Mp2_3[i].A21, Mp2_3[i].B01, Mp2_3[i].B11, Mp2_3[i].B21,
                Mp2_3[i].A02, Mp2_3[i].A12, Mp2_3[i].A22, Mp2_3[i].B02, Mp2_3[i].B12, Mp2_3[i].B22,
                Mp2_3[i].Nst, Mp2_3[i].Pcam1, Mp2_3[i].Pblag, Mp2_3[i].Pvosst, Mp2_3[i].Psb,
                Mp2_3[i].Psb_priz, Mp2_3[i].Psb_geo, Mp2_3[i].Psb_tst, Mp2_3[i].Psb_t,
                Mp2_3[i].Psb_st, Mp2_3[i].Psb_har_priz, Mp2_3[i].Psb_koef1, Mp2_3[i].Psb_koef2,
                Mp2_3[i].Psb_usl, Mp2_2[i].Nsbkdr, Mp2_2[i].Nsbfr, Mp2_2[i].NsbPO, Mp2_2[i].NB_SLI);

        fprintf(f1, " R1 SHPK %d otm\n\tx\ty\tA\tn\n", R1s->n_r);
    for (i = 0; i < R1s->n_r; i++)
        fprintf(f1, " \t%d\t%d\t%d\t%d\n",
                R1s->pix[i].x, R1s->pix[i].y, R1s->pix[i].Af_i, R1s->pix[i].n);

    if(R1u != NULL)
    {fprintf(f1, " R1 UPK %d otm\n\tx\ty\tA\tn\n", R1u->n_r);
     for (i = 0; i < R1u->n_r; i++)
        fprintf(f1, " \t%d\t%d\t%d\t%d\n",
                R1u->pix[i].x, R1u->pix[i].y, R1u->pix[i].Af_i, R1u->pix[i].n);
    }

    fprintf(f1, "\nPsb_s, Num_BM %d, P_b_sli %d, P_no_rez2 %d\n",
        Psb_s->Num_BM, Psb_s->P_b_sli, Psb_s->P_no_rez2);
    Num_BM = min(Psb_u->Num_BM, 3);
    for (i = 0; i < Num_BM; i++) {
        fprintf(f1, "\nBM %d, BEG_ZONE_Y: NUM_ZONE_Y %d: %d (%d: %d),"
            " P_po %d, Nr %d, P_no_kadr_li %d, P_no_rez2_li %d\n", i,
            Psb_s->ra[i].BEG_ZONE_Y, Psb_s->ra[i].NUM_ZONE_Y,
            Psb_s->ra[i].beg_y_range, Psb_s->ra[i].Ny_range,
            Psb_s->P_po[i], Psb_s->Nr[i], Psb_s->P_no_kadr_li[i], Psb_s->P_no_rez2_li[i]);
    }
#if 0
    fprintf(f1, "P_no_fr: ");
    for (i = 0; i < Num_frames_SPK; i++) {
        if ((Psb_s->P_no_fr[i >> 3] >> (i % 8)) & 0x0001)
            fprintf(f1, " %d,", i);
    }
    fprintf(f1, "\n");
#endif
    fprintf(f1, "\nPsb_u, Num_BM %d, P_b_sli %d, P_no_rez2 %d\n",
        Psb_u->Num_BM, Psb_u->P_b_sli, Psb_u->P_no_rez2);
    Num_BM = min(Psb_u->Num_BM, 3);
    for (i = 0; i < Num_BM; i++) {
        fprintf(f1, "\nBM %d, BEG_ZONE_Y: NUM_ZONE_Y %d: %d (%d: %d),"
            " P_po %d, Nr %d, P_no_kadr_li %d, P_no_rez2_li %d\n", i,
            Psb_u->ra[i].BEG_ZONE_Y, Psb_u->ra[i].NUM_ZONE_Y,
            Psb_u->ra[i].beg_y_range, Psb_u->ra[i].Ny_range,
            Psb_u->P_po[i], Psb_u->Nr[i], Psb_u->P_no_kadr_li[i], Psb_u->P_no_rez2_li[i]);
    }
#if 0
    fprintf(f1, "P_no_fr: ");
    for (i = 0; i < Num_frames_SPK; i++) {
        if ((Psb_u->P_no_fr[i >> 3] >> (i % 8)) & 0x0001)
            fprintf(f1, " %d,", i);
    }
    fprintf(f1, "\n");
#endif
    fclose(f1);
}

#endif

void
Control_FVI(T_int_t Tk, int Nk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
            Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5,
            bdop_contr_fvi_t *Bdop_contr_fvi)
{
    int i, j, k;

    Bdop_contr_fvi->Tk = Tk;
    Bdop_contr_fvi->Nk = Nk;
    k = 0;

#ifndef _WITHOUT_SLI_IK8

    memset(Bdop_contr_fvi->Sp_or, 0, sizeof(Bdop_contr_fvi->Sp_or));
    Bdop_contr_fvi->Nsb_or += in_interv_int(&Mp1->par_or.Tor.Nsut, 0, 23376, &Bdop_contr_fvi->Sp_or[0]);
    Bdop_contr_fvi->Nsb_or += in_interv_int(&Mp1->par_or.Tor.tsut, 0, 86400000, &Bdop_contr_fvi->Sp_or[1]);

    for (j = 0; j < 9; j++)
        Bdop_contr_fvi->Nsb_or += in_interv_float(&Mp1->par_or.M1_p[j], -1.0, 1.0, &Bdop_contr_fvi->Sp_or[2]);

    for (i = 0; i < Mp1->Nsli_or - 1; i++)
        for (j = 0; j < 3; j++)
            Bdop_contr_fvi->Nsb_or += in_interv_int((int *)&Mp1->par_or.dM[i][j], 0, 255, &Bdop_contr_fvi->Sp_or[i + 3]);

    for (i = 0; i < Mp1->Nsli_or; i++)
        Bdop_contr_fvi->Nsb_or += in_interv_int(&Mp1->par_or.Pori[i], 0, 1, &Bdop_contr_fvi->Sp_or[i + 15]);

    Mp1->par_or.Psb_t = Bdop_contr_fvi->Sp_or[0] || Bdop_contr_fvi->Sp_or[1];
    memcpy(Mp1->par_or.Psb_mu, Bdop_contr_fvi->Sp_or + 2, sizeof(int) * 13);

    Bdop_contr_fvi->Nsb += Bdop_contr_fvi->Nsb_or;

    memset(Bdop_contr_fvi->Sp_p, 0, sizeof(Bdop_contr_fvi->Sp_p));

    for (i = 0; i < Mp1->Nsli_p; i++)
    {
        Bdop_contr_fvi->Nsb_p += in_interv_int(&Mp1->par_KA[i].Tp.Nsut, 0, 23376, &Bdop_contr_fvi->Sp_p[0]);
        Bdop_contr_fvi->Nsb_p += in_interv_int(&Mp1->par_KA[i].Tp.tsut, 0, 86400000, &Bdop_contr_fvi->Sp_p[1]);

        for(j = 0; j < 3; j++)
        {
            Bdop_contr_fvi->Nsb_p += in_interv_float((float *)(&Mp1->par_KA[i].Coor_KA_p) + j, -5e4, 5e4, &k);
            Bdop_contr_fvi->Sp_p[2] |= k;

            Bdop_contr_fvi->Nsb_p += in_interv_float((float *)(&Mp1->par_KA[i].V_KA_p) + j, -3.55f, 3.55f, &k);
            Bdop_contr_fvi->Sp_p[3] |= k;

            Bdop_contr_fvi->Nsb_p += in_interv_float((float *)(&Mp1->par_KA[i].sko_KA_p) + j, 0, 100, &k);
            Bdop_contr_fvi->Sp_p[4] |= k;
        }

        Bdop_contr_fvi->Nsb_p += in_interv_int(&Mp1->par_KA[i].P_ASN, 0, 1, &Bdop_contr_fvi->Sp_p[5]);

        Mp1->par_KA[i].Psb_r = Bdop_contr_fvi->Sp_p[2];
        Mp1->par_KA[i].Psb_v = Bdop_contr_fvi->Sp_p[3];
        Mp1->par_KA[i].Psb_sko = Bdop_contr_fvi->Sp_p[4];
        Mp1->par_KA[i].Psb_t = Bdop_contr_fvi->Sp_p[0] || Bdop_contr_fvi->Sp_p[1];

    }
    Bdop_contr_fvi->Nsb += Bdop_contr_fvi->Nsb_p;

#endif

    memset(Bdop_contr_fvi->Sp_bs1, 0, sizeof(Bdop_contr_fvi->Sp_bs1));
    for (i = 0; i < Mp2_1->Npr1; i++)
        control_BS1(&Mp2_2[i], Bdop_contr_fvi);

    memset(Bdop_contr_fvi->Sp_bs1, 0, sizeof(Bdop_contr_fvi->Sp_bs1));
    for (i = 0; i < Mp2_1->Nit1; i++)
        control_BS1(&Mp2_3[i], Bdop_contr_fvi);

    Bdop_contr_fvi->Nsb += Bdop_contr_fvi->Nsb_bs1;

    memset(Bdop_contr_fvi->Sp_bs2, 0, sizeof(Bdop_contr_fvi->Sp_bs2));
    for (i = 0; i < Mp2_1->Npr2; i++)
        control_BS2(&Mp2_4[i], Bdop_contr_fvi);

    memset(Bdop_contr_fvi->Sp_bs2, 0, sizeof(Bdop_contr_fvi->Sp_bs2));
    for (i = 0; i < Mp2_1->Nit2; i++)
        control_BS2(&Mp2_5[i], Bdop_contr_fvi);

    Bdop_contr_fvi->Nsb += Bdop_contr_fvi->Nsb_bs2;
}

int
in_interv_int(int *val, int Gr0, int Gr1, int *sb)
{
    int Nsb;

    Nsb = 0;
    *sb = 0;

    if (*val < Gr0) {
        *val = Gr0; *sb = 1; Nsb = 1;
    }
    if(*val > Gr1) {
        *val = Gr1; *sb = 1; Nsb = 1;
    }

    return Nsb;
}

int
in_interv_float(float *val, float Gr0, float Gr1, int *sb)
{
    int Nsb;

    Nsb = 0;
    *sb = 0;

    if (*val < Gr0) {
        *val = Gr0; *sb = 1; Nsb = 1;
    }
    if (*val > Gr1) {
        *val = Gr1; *sb = 1; Nsb = 1;
    }

    return Nsb;
}

void
control_BS1(Mp2_2_t *Mp2_2, bdop_contr_fvi_t *Bdop_contr_fvi)
{
    int j;

    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pvsoob, 0, 1, &Bdop_contr_fvi->Sp_bs1[0]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Psoob, 0, 2, &Bdop_contr_fvi->Sp_bs1[1]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pf, 0, 1, &Bdop_contr_fvi->Sp_bs1[2]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Nom, 0, 2000, &Bdop_contr_fvi->Sp_bs1[3]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Dlst, 0, 129600, &Bdop_contr_fvi->Sp_bs1[4]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Shst, 0, 64800, &Bdop_contr_fvi->Sp_bs1[5]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Ae, 0, 2000, &Bdop_contr_fvi->Sp_bs1[6]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Be, 0, 2000, &Bdop_contr_fvi->Sp_bs1[7]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Ee, 0, 1800, &Bdop_contr_fvi->Sp_bs1[8]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Azst, 0, 3600, &Bdop_contr_fvi->Sp_bs1[9]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->dAzst, 0, 1800, &Bdop_contr_fvi->Sp_bs1[10]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tmin, 0, 2000, &Bdop_contr_fvi->Sp_bs1[11]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tmax, 0, 10000, &Bdop_contr_fvi->Sp_bs1[12]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tobn.Nsut, 0, 23376, &Bdop_contr_fvi->Sp_bs1[13]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tobn.tsut, 0, 864000, &Bdop_contr_fvi->Sp_bs1[14]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tsopr, 0, 7800, &Bdop_contr_fvi->Sp_bs1[15]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tsopr1, 0, 6800, &Bdop_contr_fvi->Sp_bs1[16]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tsopr2, 0, 6800, &Bdop_contr_fvi->Sp_bs1[17]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tsopr3, 0, 6800, &Bdop_contr_fvi->Sp_bs1[18]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pst, 0, 1, &Bdop_contr_fvi->Sp_bs1[19]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Nn, 0, 255, &Bdop_contr_fvi->Sp_bs1[20]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Nv, 0, 255, &Bdop_contr_fvi->Sp_bs1[21]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Kl, 0, 15, &Bdop_contr_fvi->Sp_bs1[22]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pd, 0, 15, &Bdop_contr_fvi->Sp_bs1[23]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Gos, 0, 127, &Bdop_contr_fvi->Sp_bs1[24]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Tip, 0, 127, &Bdop_contr_fvi->Sp_bs1[25]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->A01, 0, 131071, &Bdop_contr_fvi->Sp_bs1[26]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->A11, 0, 1000, &Bdop_contr_fvi->Sp_bs1[27]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->A21, 0, 128, &Bdop_contr_fvi->Sp_bs1[28]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->B01, 0, 131071, &Bdop_contr_fvi->Sp_bs1[29]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->B11, 0, 1000, &Bdop_contr_fvi->Sp_bs1[30]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->B21, 0, 128, &Bdop_contr_fvi->Sp_bs1[31]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->A02, 0, 131071, &Bdop_contr_fvi->Sp_bs1[32]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->A12, 0, 1000, &Bdop_contr_fvi->Sp_bs1[33]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->A22, 0, 128, &Bdop_contr_fvi->Sp_bs1[34]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->B02, 0, 131071, &Bdop_contr_fvi->Sp_bs1[35]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->B12, 0, 1000, &Bdop_contr_fvi->Sp_bs1[36]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->B22, 0, 128, &Bdop_contr_fvi->Sp_bs1[37]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pcam, 0, 3, &Bdop_contr_fvi->Sp_bs1[38]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Nst, 1, 3, &Bdop_contr_fvi->Sp_bs1[39]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pblag, 0, 1, &Bdop_contr_fvi->Sp_bs1[40]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Psb, 0, 1, &Bdop_contr_fvi->Sp_bs1[41]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pvosst, 0, 1, &Bdop_contr_fvi->Sp_bs1[42]);
    Bdop_contr_fvi->Nsb_bs1 += in_interv_int(&Mp2_2->Pcam1, 0, 3, &Bdop_contr_fvi->Sp_bs1[43]);



    for(j = 0; j < 4; j++)
        Mp2_2->Psb_priz |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 4; j < 11; j++)
        Mp2_2->Psb_geo |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 11; j < 13; j++)
        Mp2_2->Psb_tst |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 13; j < 19; j++)
        Mp2_2->Psb_t |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 19; j < 22; j++)
        Mp2_2->Psb_st |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 22; j < 26; j++)
        Mp2_2->Psb_har_priz |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 26; j < 32; j++)
        Mp2_2->Psb_koef1 |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 32; j < 38; j++)
        Mp2_2->Psb_koef2 |= Bdop_contr_fvi->Sp_bs1[j];

    for(j = 38; j < 44; j++)
        Mp2_2->Psb_usl |= Bdop_contr_fvi->Sp_bs1[j];

}

void
control_BS2(Mp2_4_t *Mp2_4, bdop_contr_fvi_t *Bdop_contr_fvi)
{
    int j;

    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pvsoob, 0, 1, &Bdop_contr_fvi->Sp_bs2[0]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Psoob, 0, 1, &Bdop_contr_fvi->Sp_bs2[1]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Nom, 0, 2000, &Bdop_contr_fvi->Sp_bs2[2]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Dlst, 0, 129600, &Bdop_contr_fvi->Sp_bs2[3]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Shst, 0, 64800, &Bdop_contr_fvi->Sp_bs2[4]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Ae, 0, 2000, &Bdop_contr_fvi->Sp_bs2[5]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Be, 0, 2000, &Bdop_contr_fvi->Sp_bs2[6]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Ee, 0, 1800, &Bdop_contr_fvi->Sp_bs2[7]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Tobn.Nsut, 0, 23376, &Bdop_contr_fvi->Sp_bs2[8]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Tobn.tsut_s, 0, 864000, &Bdop_contr_fvi->Sp_bs2[9]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Tobn.tsut_ds, 0, 4000000, &Bdop_contr_fvi->Sp_bs2[10]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Tnab, 0, 7800, &Bdop_contr_fvi->Sp_bs2[11]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pd, 0, 15, &Bdop_contr_fvi->Sp_bs2[12]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pbao, 0, 1, &Bdop_contr_fvi->Sp_bs2[13]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Prk, 0, 1, &Bdop_contr_fvi->Sp_bs2[14]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pmin, 0, 5000, &Bdop_contr_fvi->Sp_bs2[15]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pmax, 0, 5000, &Bdop_contr_fvi->Sp_bs2[16]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Hmin, 0, 31, &Bdop_contr_fvi->Sp_bs2[17]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Hmax, 0, 31, &Bdop_contr_fvi->Sp_bs2[18]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Alfa, 0, 131071, &Bdop_contr_fvi->Sp_bs2[19]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Beta, 0, 131071, &Bdop_contr_fvi->Sp_bs2[20]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pcam, 0, 3, &Bdop_contr_fvi->Sp_bs2[21]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pblag, 0, 1, &Bdop_contr_fvi->Sp_bs2[22]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Psb, 0, 1, &Bdop_contr_fvi->Sp_bs2[23]);
    Bdop_contr_fvi->Nsb_bs2 += in_interv_int(&Mp2_4->Pvosst, 0, 1, &Bdop_contr_fvi->Sp_bs2[24]);

    for(j = 0; j < 3; j++)
        Mp2_4->Psb_priz |= Bdop_contr_fvi->Sp_bs2[j];

    for(j = 3; j < 8; j++)
        Mp2_4->Psb_geo |= Bdop_contr_fvi->Sp_bs2[j];

    for(j = 8; j < 12; j++)
        Mp2_4->Psb_t |= Bdop_contr_fvi->Sp_bs2[j];

    for(j = 12; j < 15; j++)
        Mp2_4->Psb_har_priz |= Bdop_contr_fvi->Sp_bs2[j];

    for(j = 15; j < 17; j++)
        Mp2_4->Psb_p |= Bdop_contr_fvi->Sp_bs2[j];

    for(j = 17; j < 19; j++)
        Mp2_4->Psb_h |= Bdop_contr_fvi->Sp_bs2[j];

    for(j = 19; j < 21; j++)
        Mp2_4->Psb_coor |= Bdop_contr_fvi->Sp_bs2[j];

    for(j = 21; j < 25; j++)
        Mp2_4->Psb_usl |= Bdop_contr_fvi->Sp_bs2[j];

}

#ifndef _MultiCore

void
print_Bdop_contr(sd_ob_t *SD, bdop_contr_fvi_t *Bdop_contr_fvi)
{
    FILE *f;
    int i;

    if (!SD->fout_ctrl.Bdop_contr_fvi || (f = fopen("Bdop_contr_fvi.xls",
            (SD->fout_init.Bdop_contr_fvi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Bdop_contr_fvi) {
        SD->fout_init.Bdop_contr_fvi = 1;
        fprintf(f, "Nk\tTk.Nsut\tTk.tsut\tNsb\tNsb_bs1\tNsb_bs2\tNsb_or\tNsb_p\t");
        for(i = 0; i < 38; i++)
            fprintf(f, "Sp_bs1[%d]\t", i);
        for(i = 0; i < 25; i++)
            fprintf(f, "Sp_bs2[%d]\t", i);
        for(i = 0; i < 12; i++)
            fprintf(f, "Sp_or[%d]\t", i);
        for(i = 0; i < 6; i++)
            fprintf(f, "Sp_p[%d]\t", i);
        for(i = 0; i < 4; i++)
            fprintf(f, "Sp_V[%d]\t", i);
        fprintf(f, "\n");
    }

    fprintf(f, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t",
        Bdop_contr_fvi->Nk, Bdop_contr_fvi->Tk.Nsut, Bdop_contr_fvi->Tk.tsut,
        Bdop_contr_fvi->Nsb, Bdop_contr_fvi->Nsb_bs1, Bdop_contr_fvi->Nsb_bs2,
        Bdop_contr_fvi->Nsb_or, Bdop_contr_fvi->Nsb_p);
    for(i = 0; i < 34; i++)
        fprintf(f, "%d\t", Bdop_contr_fvi->Sp_bs1[i]);
    for(i = 0; i < 19; i++)
        fprintf(f, "%d\t", Bdop_contr_fvi->Sp_bs2[i]);
    for(i = 0; i < 12; i++)
        fprintf(f, "%d\t", Bdop_contr_fvi->Sp_or[i]);
    for(i = 0; i < 6; i++)
        fprintf(f, "%d\t", Bdop_contr_fvi->Sp_p[i]);
    for(i = 0; i < 4; i++)
        fprintf(f, "%d\t", Bdop_contr_fvi->Sp_V[i]);
    fprintf(f, "\n");
    fclose(f);
}

#endif

/* p_kadr = 1 - IK15, = 0 - IK8 */
void EF_007(int p_kadr, T_int_t *Tk, Mp1_t *Mp1, Mp2_1_t *Mp2_1, Mp2_2_t *Mp2_2,
         Mp2_2_t *Mp2_3, Mp2_4_t *Mp2_4, Mp2_4_t *Mp2_5, Mp3_t *Mp3,
         R1_t *R1s, R1_t *R1u, M_VIX_t *M_VIX, pr_sboi_to_t *Psb_s, pr_sboi_to_t *Psb_u,
		 unsigned char *Pzn_sob, int *FK_BAO, Buf_zna4_sob_t *Buf_zna4_sob, CBK_i18_t *cbk_i18
#ifdef _RASTR
		 ,koef_reg_t *bij_s, koef_reg_t *bij_u
		 ,Dx_t *D3_s, Dx_t *D3_u
#endif
         )

{   R1u_t *R1U;
    R1f_t *R1F;
    int k, p_rej, i;
    double R1_Tk;

	rasp_Tk(Tk, M_VIX);
    R1_Tk = Tk->Nsut * Nss + Tk->tsut / k10_3 - 2 * dT_k;

#ifndef _WITHOUT_SLI_IK8

    rasp_Mp1(Mp1, M_VIX);

#endif

    rasp_Mp2_1(Mp2_1, M_VIX);

    Rasp_BS(M_VIX, Mp2_1, Mp2_4, Mp2_2, Mp2_5, Mp2_3);

    //******распаковка Mp3*****************

    rasp_FK(M_VIX->FK_SPK, &Mp3->Res_fk);
    rasp_FK(M_VIX->FK_UPK, &Mp3->Res_fk1);

	for(i = 0; i < 3; i++)
	{
		Mp3->Res_fk.PFK2_sh[i] = rasp_int(M_VIX->FK_BM, 23 - i * 8, 1, 0);
		Mp3->Res_fk.p_PFK2_sh[i] = rasp_int(M_VIX->FK_BM, 21 - i * 8, 2, 0);
		Mp3->Res_fk.UFK2_sh[i] = rasp_int(M_VIX->FK_BM, 20 - i * 8, 1, 0);
		Mp3->Res_fk.PFK2_u[i] = rasp_int(M_VIX->FK_BM, 19 - i * 8, 1, 0);
		Mp3->Res_fk.p_PFK2_u[i] = rasp_int(M_VIX->FK_BM, 17 - i * 8, 2, 0);
		Mp3->Res_fk.UFK2_u[i] = rasp_int(M_VIX->FK_BM, 16 - i * 8, 1, 0);

	}

    //************************************
if(p_kadr)//IK15
{

    R1U = (R1u_t *)M_VIX->R1_2;

    p_rej = max((M_VIX->ZagR1s >> 16) & W(16), (R1U->ZagR1u[0]>>24)&W(8));

    if (p_rej == 2 || p_rej == 3)
        R1u = R1s;

    if (p_rej == 1 || p_rej == 4 || p_rej == 5)
    {
       R1s->Tk = R1_Tk;
       R1s->n_r = M_VIX->ZagR1s & W(16);
       if (R1s->n_r > 0)
           rasp_R1(0, R1s->pix, M_VIX->R1s);
     }

    if (p_rej == 2 || p_rej == 4)
    {
        R1u->Tk = R1_Tk;
        R1u->n_r = R1U->ZagR1u[2] & W(16);
        if (R1u->n_r > 0)
            rasp_R1(1, R1u->pix, R1U->R1u);
    }

    if (p_rej == 3 || p_rej == 5)
    {
        R1u->Tk = R1_Tk;
        R1u->n_r = 0;
        R1F = (R1f_t *)M_VIX->R1_2;
        for (k = 0; k < 8; k++)
        {
            rasp_R1(2, R1u->pix + R1u->n_r, R1F->R1f[k].R1);
            R1u->fr_n_r[k] = R1F->R1f[k].ZagR1f[2] & W(16);
            R1u->n_r += R1u->fr_n_r[k];
        }
    }

    memcpy(Psb_s, M_VIX->Psb_to, sizeof (pr_sboi_to_t));
    memcpy(Psb_u, M_VIX->Psb_to + sizeof (pr_sboi_to_t),
		sizeof (M_VIX->Psb_to) - sizeof (pr_sboi_to_t));

#ifdef _RASTR
	memcpy(bij_s, M_VIX->Pzn_sob, sizeof(koef_reg_t) * 3);
	memcpy(bij_u, M_VIX->Pzn_sob + sizeof(koef_reg_t) * 3, sizeof(koef_reg_t) * 3);
    memcpy(D3_s, M_VIX->Pzn_sob + sizeof (koef_reg_t) * 6, sizeof (Dx_t) * MAX_Nd2_s);
// Нужна доработка, чтобы помещалось в Pzn_sob
//    memcpy(D3_u, M_VIX->Pzn_sob + sizeof (koef_reg_t) * 6 + sizeof (Dx_t) * MAX_Nd2_s, sizeof (Dx_t) * MAX_Nd2);
    memset(D3_u, 0, sizeof (Dx_t) * MAX_Nd2);
#endif
}
	memcpy(FK_BAO, M_VIX->FK_BAO, sizeof(M_VIX->FK_BAO));
	memcpy(Buf_zna4_sob, M_VIX->Buf_zna4_sob, sizeof(Buf_zna4_sob_t));
	memcpy(cbk_i18, &M_VIX->cbk_i18, sizeof(CBK_i18_t));
}

void rasp_Tk(T_int_t *Tk, M_VIX_t *M_VIX)
{
    Tk->Nsut = M_VIX->Nsut;
    Tk->tsut = M_VIX->Tsut_mls;
}

void rasp_Mp1(Mp1_t *Mp1, M_VIX_t *M_VIX)
{
    int i, j, n_zap,zag_BS[2];

	zag_BS[0] = M_VIX->zag_BS[0];
	zag_BS[1] = M_VIX->zag_BS[1];

    Mp1->Nsli_or = M_VIX->par_or.nz_tsut[0] >> 24;

    Mp1->par_or.Tor.Nsut = M_VIX->par_or.nz_tsut[0] & 0xFFFF;

    Mp1->par_or.Tor.tsut = M_VIX->par_or.nz_tsut[1];

    for (i = 0;i < 9;i++)
        Mp1->par_or.M1_p[i] = M_VIX->par_or.M1_p[i];

    for(i = 0; i < NorIK8max-1; i++)
        for(j = 0; j < 3; j++)
            Mp1->par_or.dM[i][j] = M_VIX->par_or.dM[i][j] & 0xFF;

	M_VIX->zag_BS[0]=zag_BS[0];
	M_VIX->zag_BS[1]=zag_BS[1];

    Mp1->par_or.Psb_t = (M_VIX->par_or.Psb_Pori >> 26) & 0x01;

    for(i = 0; i < NorIK8max; i++)
        Mp1->par_or.Psb_mu[i] = (M_VIX->par_or.Psb_Pori >> (25 - i))& 0x01;

    for(i = 0; i < NorIK8max; i++)
        Mp1->par_or.Pori[i] = (M_VIX->par_or.Psb_Pori >> (12 - i))& 0x01;

    for(i = 0; i < NorIK8max; i++)
        Mp1->par_or.Pvost[i] = (M_VIX->par_or.Pvosst_or >> (31 - i))& 0x01;


    for (n_zap = 0; n_zap < NpIK8max; n_zap++)
    {
        Mp1->Nsli_p = (n_zap == 0) ? (M_VIX->par_KA[n_zap].nz_tsut[0] >> 30) & 0x03 : Mp1->Nsli_p;
        Mp1->par_KA[n_zap].Pvost = M_VIX->par_KA[n_zap].nz_tsut[0] >> 21 & 0x01;
        Mp1->par_KA[n_zap].Psb_t = M_VIX->par_KA[n_zap].nz_tsut[0] >> 20 & 0x01;
        Mp1->par_KA[n_zap].Psb_r = M_VIX->par_KA[n_zap].nz_tsut[0] >>19 & 0x01;
        Mp1->par_KA[n_zap].Psb_v = M_VIX->par_KA[n_zap].nz_tsut[0] >> 18 & 0x01;
        Mp1->par_KA[n_zap].Psb_sko = M_VIX->par_KA[n_zap].nz_tsut[0] >> 17 & 0x01;
        Mp1->par_KA[n_zap].P_ASN = M_VIX->par_KA[n_zap].nz_tsut[0] >> 16 & 0x01;
        Mp1->par_KA[n_zap].Tp.Nsut = M_VIX->par_KA[n_zap].nz_tsut[0] & 0xFFFF;
        Mp1->par_KA[n_zap].Tp.tsut = M_VIX->par_KA[n_zap].nz_tsut[1];

        Mp1->par_KA[n_zap].Coor_KA_p = M_VIX->par_KA[n_zap].Coor_KA;
        Mp1->par_KA[n_zap].V_KA_p = M_VIX->par_KA[n_zap].V_KA;
        Mp1->par_KA[n_zap].sko_KA_p = M_VIX->par_KA[n_zap].sko_KA;
    }


    for (n_zap = 0; n_zap < NsmIK8max; n_zap++)
    {
        Mp1->Nsli_sm = (n_zap == 0) ? (M_VIX->par_s[n_zap].nz_tsut[0] >> 30) & 0x03 : Mp1->Nsli_sm;
        Mp1->par_sm[n_zap].Pvost = M_VIX->par_s[n_zap].nz_tsut[0] >> 16 & 0x01;
        Mp1->par_sm[n_zap].Tsm.Nsut  = M_VIX->par_s[n_zap].nz_tsut[0] & 0xFFFF;
        Mp1->par_sm[n_zap].Tsm.tsut = M_VIX->par_s[n_zap].nz_tsut[1];
        Mp1->par_sm[n_zap].Coor_S = M_VIX->par_s[n_zap].Coor_S;
    }

    Mp1->par_UPK.x_ug_f = M_VIX->x_ug_f;
    Mp1->par_UPK.y_ug_f = M_VIX->y_ug_f;
	Mp1->par_UPK.psiY = M_VIX->psiY;
	Mp1->par_UPK.psiZ = M_VIX->psiZ;
	Mp1->par_UPK.rastrUPK_K1 = M_VIX->rastrUPK_K1;
	Mp1->par_UPK.K2 = M_VIX->K2;
	Mp1->par_UPK.K3 = M_VIX->K3;
	Mp1->par_UPK.K4 = M_VIX->K4;

}

void rasp_1_4(int in, int *N1_, int *N2_, int *N3, int *N4)
{
    *N1_ = (in >> 24) & 0xff;
    *N2_ = (in >> 16) & 0xff;
    *N3 = (in >> 8) & 0xff;
    *N4 = in & 0xff;
}

void rasp_Mp2_1(Mp2_1_t *Mp2_1, M_VIX_t *M_VIX)
{
    rasp_1_4(M_VIX->zag_BS[0], &Mp2_1->Nsum1, &Mp2_1->Nsum2, &Mp2_1->Npr1, &Mp2_1->Nit1);
    rasp_1_4(M_VIX->zag_BS[1], &Mp2_1->Npr2, &Mp2_1->Nit2, &Mp2_1->Nnvid1, &Mp2_1->Nnvid2);
}

int
rasp(unsigned char val, int pos_in, int kol, int pos_out)
{
    int rez = 0;

    rez = ((val >> pos_in) & st2(kol)) << pos_out ;
    return rez;

}

void rasp_bs1(Mp2_2_t *Mp2_2, unsigned char buf_bs_nb_0[size_1])
{
    Mp2_2->Pvsoob = rasp(buf_bs_nb_0[0], 7, 1, 0);
    Mp2_2->Psoob = rasp(buf_bs_nb_0[0], 5, 2, 0);
    Mp2_2->Pf = rasp(buf_bs_nb_0[0], 4, 1, 0);
    Mp2_2->Nom = rasp(buf_bs_nb_0[0], 0, 4, 7) | rasp(buf_bs_nb_0[1], 1, 7, 0);
    Mp2_2->Dlst = rasp(buf_bs_nb_0[1], 0, 1, 16) | rasp(buf_bs_nb_0[2], 0, 8, 8) |
        rasp(buf_bs_nb_0[3], 0, 8, 0);
    Mp2_2->Shst = rasp(buf_bs_nb_0[4], 0, 8, 8) | rasp(buf_bs_nb_0[5], 0, 8, 0);
    Mp2_2->Ae = rasp(buf_bs_nb_0[6], 0, 8, 3) | rasp(buf_bs_nb_0[7], 5, 3, 0);
    Mp2_2->Be = rasp(buf_bs_nb_0[7], 0, 5, 6) | rasp(buf_bs_nb_0[8], 2, 6, 0);
    Mp2_2->Ee = rasp(buf_bs_nb_0[8], 0, 2, 9) | rasp(buf_bs_nb_0[9], 0, 8, 1) |
        rasp(buf_bs_nb_0[10], 7, 1, 0);
    Mp2_2->Azst = rasp(buf_bs_nb_0[10], 0, 7, 5) | rasp(buf_bs_nb_0[11], 3, 5, 0);
    Mp2_2->dAzst = rasp(buf_bs_nb_0[11], 0, 3, 8) | rasp(buf_bs_nb_0[12], 0, 8, 0);
    Mp2_2->Tmin = rasp(buf_bs_nb_0[13], 0, 8, 3) | rasp(buf_bs_nb_0[14], 5, 3, 0);
    Mp2_2->Tmax = rasp(buf_bs_nb_0[14], 0, 5, 9) | rasp(buf_bs_nb_0[15], 0, 8, 1) |
        rasp(buf_bs_nb_0[16], 7, 1, 0);
    Mp2_2->Tobn.Nsut = rasp(buf_bs_nb_0[16], 0, 7, 9) | rasp(buf_bs_nb_0[17], 0, 8, 1) |
        rasp(buf_bs_nb_0[18], 7, 1, 0);
    Mp2_2->Tobn.tsut = rasp(buf_bs_nb_0[18], 0, 7, 13) | rasp(buf_bs_nb_0[19], 0, 8, 5) |
        rasp(buf_bs_nb_0[20], 3, 5, 0);
    Mp2_2->Tsopr = rasp(buf_bs_nb_0[20], 0, 3, 11) | rasp(buf_bs_nb_0[21], 0, 8, 3) |
        rasp(buf_bs_nb_0[22], 5, 3, 0);
    Mp2_2->Tsopr1 = rasp(buf_bs_nb_0[22], 0, 5, 8) | rasp(buf_bs_nb_0[23], 0, 8, 0);
    Mp2_2->Tsopr2 = rasp(buf_bs_nb_0[24], 0, 8, 5) | rasp(buf_bs_nb_0[25], 3, 5, 0);
    Mp2_2->Tsopr3 = rasp(buf_bs_nb_0[25], 0, 3, 9) | rasp(buf_bs_nb_0[26], 0, 8, 1) |
        rasp(buf_bs_nb_0[27], 7, 1, 0);
    Mp2_2->Pst = rasp(buf_bs_nb_0[27], 6, 1, 0);
    Mp2_2->Nn = rasp(buf_bs_nb_0[27], 0, 6, 2) | rasp(buf_bs_nb_0[28], 6, 2, 0);
    Mp2_2->Nv = rasp(buf_bs_nb_0[28], 0, 6, 2) | rasp(buf_bs_nb_0[29], 6, 2, 0);
    Mp2_2->Kl = rasp(buf_bs_nb_0[29], 2, 4, 0);
    Mp2_2->Pd = rasp(buf_bs_nb_0[29], 0, 2, 2) | rasp(buf_bs_nb_0[30], 6, 2, 0);
    Mp2_2->Gos = rasp(buf_bs_nb_0[30], 0, 6, 1) | rasp(buf_bs_nb_0[31], 7, 1, 0);
    Mp2_2->Tip = rasp(buf_bs_nb_0[31], 0, 7, 0);
    Mp2_2->A01 = rasp(buf_bs_nb_0[32], 0, 8, 9) | rasp(buf_bs_nb_0[33], 0, 8, 1) |
        rasp(buf_bs_nb_0[34], 7, 1, 0);
    Mp2_2->A11 = rasp(buf_bs_nb_0[34], 0, 7, 6) | rasp(buf_bs_nb_0[35], 2, 6, 0);
    Mp2_2->A21 = rasp(buf_bs_nb_0[35], 0, 2, 6) | rasp(buf_bs_nb_0[36], 2, 6, 0);
    Mp2_2->B01 = rasp(buf_bs_nb_0[36], 0, 2, 15) | rasp(buf_bs_nb_0[37], 0, 8, 7) |
        rasp(buf_bs_nb_0[38], 1, 7, 0);
    Mp2_2->B11 = rasp(buf_bs_nb_0[38], 0, 1, 12) | rasp(buf_bs_nb_0[39], 0, 8, 4) |
        rasp(buf_bs_nb_0[40], 4, 4, 0);
    Mp2_2->B21 = rasp(buf_bs_nb_0[40], 0, 4, 4) | rasp(buf_bs_nb_0[41], 4, 4, 0);
    Mp2_2->Nst = rasp(buf_bs_nb_0[41], 2, 2, 0);
    Mp2_2->Pcam = rasp(buf_bs_nb_0[41], 0, 2, 0);
    Mp2_2->Pcam1 = rasp(buf_bs_nb_0[42], 6, 2, 0);
    Mp2_2->Psb_koef1 = rasp(buf_bs_nb_0[42], 5, 1, 0);
    Mp2_2->Pblag = rasp(buf_bs_nb_0[42], 4, 1, 0);
    Mp2_2->Pvosst = rasp(buf_bs_nb_0[42], 3, 1, 0);
    Mp2_2->Psb = rasp(buf_bs_nb_0[42], 2, 1, 0);
    Mp2_2->Psb_priz = rasp(buf_bs_nb_0[42], 1, 1, 0);
    Mp2_2->Psb_geo = rasp(buf_bs_nb_0[42], 0, 1, 0);
    Mp2_2->Psb_tst = rasp(buf_bs_nb_0[43], 7, 1, 0);
    Mp2_2->Psb_t = rasp(buf_bs_nb_0[43], 6, 1, 0);
    Mp2_2->Psb_st = rasp(buf_bs_nb_0[43], 5, 1, 0);
    Mp2_2->Psb_har_priz = rasp(buf_bs_nb_0[43], 4, 1, 0);
    Mp2_2->Psb_koef2 = rasp(buf_bs_nb_0[43], 3, 1, 0);
    Mp2_2->Psb_usl = rasp(buf_bs_nb_0[43], 2, 1, 0);
    Mp2_2->A02 = rasp(buf_bs_nb_0[43], 0, 2, 15) | rasp(buf_bs_nb_0[44], 0, 8, 7) |
        rasp(buf_bs_nb_0[45], 1, 7, 0);
    Mp2_2->A12 = rasp(buf_bs_nb_0[45], 0, 1, 12) | rasp(buf_bs_nb_0[46], 0, 8, 4) |
        rasp(buf_bs_nb_0[47], 4, 4, 0);
    Mp2_2->A22 = rasp(buf_bs_nb_0[47], 0, 4, 4) | rasp(buf_bs_nb_0[48], 4, 4, 0);
    Mp2_2->B02 = rasp(buf_bs_nb_0[48], 0, 4, 13) | rasp(buf_bs_nb_0[49], 0, 8, 5) |
        rasp(buf_bs_nb_0[50], 3, 5, 0);
    Mp2_2->B12 = rasp(buf_bs_nb_0[50], 0, 3, 10) | rasp(buf_bs_nb_0[51], 0, 8, 2) |
        rasp(buf_bs_nb_0[52], 6, 2, 0);
    Mp2_2->B22 = rasp(buf_bs_nb_0[52], 0, 6, 2) | rasp(buf_bs_nb_0[53], 6, 2, 0);
    Mp2_2->Nsbkdr = rasp(buf_bs_nb_0[53], 0, 6, 1) | rasp(buf_bs_nb_0[54], 7, 1, 0);
    Mp2_2->Nsbfr = rasp(buf_bs_nb_0[54], 0, 7, 0);
    Mp2_2->NsbPO = rasp(buf_bs_nb_0[55], 1, 7, 0);
    Mp2_2->NB_SLI = rasp(buf_bs_nb_0[55], 0, 1, 6) | rasp(buf_bs_nb_0[56], 2, 6, 0);

}

void rasp_bs2(Mp2_4_t *Mp2_4, unsigned char buf_bs_nb_0[size_2])
{
    Mp2_4->Pvsoob = rasp(buf_bs_nb_0[0], 7, 1, 0);
    Mp2_4->Psoob = rasp(buf_bs_nb_0[0], 5, 2, 0);
    Mp2_4->Nom    = rasp(buf_bs_nb_0[0], 0, 5, 6) | rasp(buf_bs_nb_0[1], 2, 6, 0);
    Mp2_4->Dlst = rasp(buf_bs_nb_0[1], 0, 2, 15) | rasp(buf_bs_nb_0[2], 0, 8, 7) |
        rasp(buf_bs_nb_0[3], 1, 7, 0);
    Mp2_4->Shst = rasp(buf_bs_nb_0[3], 0, 1, 15) | rasp(buf_bs_nb_0[4], 0, 8, 7) |
        rasp(buf_bs_nb_0[5], 1, 7, 0);
    Mp2_4->Ae = rasp(buf_bs_nb_0[5], 0, 1, 10) | rasp(buf_bs_nb_0[6], 0, 8, 2) |
        rasp(buf_bs_nb_0[7], 6, 2, 0);
    Mp2_4->Be = rasp(buf_bs_nb_0[7], 0, 6, 5) | rasp(buf_bs_nb_0[8], 3, 5, 0);
    Mp2_4->Ee = rasp(buf_bs_nb_0[8], 0, 3, 8) | rasp(buf_bs_nb_0[9], 0, 8, 0);
    Mp2_4->Tobn.Nsut = rasp(buf_bs_nb_0[10], 0, 8, 8) | rasp(buf_bs_nb_0[11], 0, 8, 0);
    Mp2_4->Tobn.tsut_s = rasp(buf_bs_nb_0[12], 0, 8, 9) | rasp(buf_bs_nb_0[13], 0, 8, 1) |
        rasp(buf_bs_nb_0[14], 7, 1, 0);
    Mp2_4->Tobn.tsut_ds = rasp(buf_bs_nb_0[14], 0, 7, 15) | rasp(buf_bs_nb_0[15], 0, 8, 7) |
        rasp(buf_bs_nb_0[16], 1, 7, 0);
    Mp2_4->Tnab = rasp(buf_bs_nb_0[16], 0, 1, 12) | rasp(buf_bs_nb_0[17], 0, 8, 4) |
        rasp(buf_bs_nb_0[18], 4, 4, 0);
    Mp2_4->Pd = rasp(buf_bs_nb_0[18], 0, 4, 0);
    Mp2_4->Pbao = rasp(buf_bs_nb_0[19], 7, 1, 0);
    Mp2_4->Alfa = rasp(buf_bs_nb_0[19], 0, 7, 10) | rasp(buf_bs_nb_0[20], 0, 8, 2) |
        rasp(buf_bs_nb_0[21], 6, 2, 0);
    Mp2_4->Beta = rasp(buf_bs_nb_0[21], 0, 6, 11) | rasp(buf_bs_nb_0[22], 0, 8, 3) |
        rasp(buf_bs_nb_0[23], 5, 3, 0);
    Mp2_4->Pmin = rasp(buf_bs_nb_0[23], 0, 5, 8) | rasp(buf_bs_nb_0[24], 0, 8, 0);
    Mp2_4->Pmax = rasp(buf_bs_nb_0[25], 0, 8, 5) | rasp(buf_bs_nb_0[26], 3, 5, 0);
    Mp2_4->Hmin = rasp(buf_bs_nb_0[26], 0, 3, 2) | rasp(buf_bs_nb_0[27], 6, 2, 0);
    Mp2_4->Hmax = rasp(buf_bs_nb_0[27], 1, 5, 0);
    Mp2_4->Pcam = rasp(buf_bs_nb_0[27], 0, 1, 1) | rasp(buf_bs_nb_0[28], 7, 1, 0);
    Mp2_4->Prk = rasp(buf_bs_nb_0[28], 6, 1, 0);
    Mp2_4->Pvosst = rasp(buf_bs_nb_0[28], 5, 1, 0);
    Mp2_4->Psb = rasp(buf_bs_nb_0[28], 4, 1, 0);
    Mp2_4->Pblag = rasp(buf_bs_nb_0[28], 3, 1, 0);
    Mp2_4->Psb_priz = rasp(buf_bs_nb_0[28], 2, 1, 0);
    Mp2_4->Psb_geo = rasp(buf_bs_nb_0[28], 1, 1, 0);
    Mp2_4->Psb_t = rasp(buf_bs_nb_0[28], 0, 1, 0);
    Mp2_4->Psb_har_priz = rasp(buf_bs_nb_0[29], 7, 1, 0);
    Mp2_4->Psb_p = rasp(buf_bs_nb_0[29], 6, 1, 0);
    Mp2_4->Psb_h = rasp(buf_bs_nb_0[29], 5, 1, 0);
    Mp2_4->Psb_coor = rasp(buf_bs_nb_0[29], 4, 1, 0);
    Mp2_4->Psb_usl = rasp(buf_bs_nb_0[29], 3, 1, 0);

}

void
Rasp_BS(M_VIX_t *M_VIX, Mp2_1_t *Mp2_1,
    Mp2_4_t *Mp2_4, Mp2_2_t *Mp2_2, Mp2_4_t *Mp2_5, Mp2_2_t *Mp2_3)
{
    int count_M_VIX, c_pr1, c_pr2, c_it1, c_it2;
    unsigned char buf_bs_nb_1[size_1], buf_bs_nb_2[size_2];

    count_M_VIX = c_pr1 = c_pr2 = c_it1 = c_it2 = 0;

	while ((Mp2_1->Npr1 && c_pr1 < Mp2_1->Npr1) || (Mp2_1->Npr2 && c_pr2 < Mp2_1->Npr2) || 
		(Mp2_1->Nit1 && c_it1 < Mp2_1->Nit1) || (Mp2_1->Nit2 && c_it2 < Mp2_1->Nit2))
	{
		if((M_VIX->M32[count_M_VIX] >> 7 & 0x01) == 0)
		{
			if((M_VIX->M32[count_M_VIX] >> 5 & 0x03) == 0)
			{
				if(c_pr1 < Mp2_1->Npr1) {
				memcpy(buf_bs_nb_1, M_VIX->M32 + count_M_VIX, size_1);
				count_M_VIX += size_1;
				rasp_bs1(&Mp2_2[c_pr1], buf_bs_nb_1);
				c_pr1++;
				}
			}
			else
			{
				if(c_it1 < Mp2_1->Nit1) {
				memcpy(buf_bs_nb_1, M_VIX->M32 + count_M_VIX, size_1);
				count_M_VIX += size_1;
				rasp_bs1(&Mp2_3[c_it1], buf_bs_nb_1);
				c_it1++;
				}
			}
		}

		if((M_VIX->M32[count_M_VIX] >> 7 & 0x01) == 1)
		{
			if((M_VIX->M32[count_M_VIX] >> 5 & 0x03) == 0)
			{
				if(c_pr2 < Mp2_1->Npr2) {
				memcpy(buf_bs_nb_2, M_VIX->M32 + count_M_VIX, size_2);
				count_M_VIX += size_2;
				rasp_bs2(&Mp2_4[c_pr2], buf_bs_nb_2);
				c_pr2++;
				}
			}
			else
			{
				if(c_it2 < Mp2_1->Nit2) {
				memcpy(buf_bs_nb_2, M_VIX->M32 + count_M_VIX, size_2);
				count_M_VIX += size_2;
				rasp_bs2(&Mp2_5[c_it2], buf_bs_nb_2);
				c_it2++;
				}
			}
		}
	}

}

void rasp_FK(int FK, Res_fk_t *Res_fk)
{
    Res_fk->PS = (FK >> 28) & 0x01;
    Res_fk->Pd = (FK >> 27) & 0x01;
    Res_fk->P1 = (FK >> 26) & 0x01;
    Res_fk->P2 = (FK >> 25) & 0x01;
    Res_fk->P3 = (FK >> 24) & 0x01;
    Res_fk->P4 = (FK >> 23) & 0x01;

    Res_fk->PFK2 = (FK >> 2) & 0x01;
    Res_fk->p_PFK2 = FK & W(2);

}

int
rasp_int(unsigned int val, int pos_in, int kol, int pos_out)
{
    int rez = 0;

    rez = ((val >> pos_in ) & st2(kol)) << pos_out;

    return rez;


}

void rasp_R1(int pr, Pix_t *pix, unsigned int *R1s)
{
     //p1=0 - SHPK, pr=1 - UPK, pr=3 - FKPCH
    int i, j, c_gr = 0;

    switch (pr){case 0: c_gr = 602;
                   break;
                case 1: c_gr = 567;
                   break;
                case 2: c_gr = 70;
                   break;
               }

    j = 0;
    for (i = 0; i < c_gr; i++) {
        pix[0 + j*32].x = (R1s[0 + i * 43] >> 19) & 0x1FFF;
        pix[0 + j*32].y = (R1s[0 + i * 43] >> 8) & 0x7FF;
        pix[0 + j*32].Af_i = ((R1s[0 + i * 43] << 8) & 0xFF00) | ((R1s[1 + i * 43] >> 24) & 0xFF);
        pix[0 + j*32].n = 1 + ((R1s[1 + i * 43] >> 21) & 0x7);
        pix[1 + j*32].x = (R1s[1 + i * 43] >> 8) & 0x1FFF;
        pix[1 + j*32].y = ((R1s[1 + i * 43] << 3) & 0x7F8) | ((R1s[2 + i * 43] >> 29) & 0x7);
        pix[1 + j*32].Af_i = (R1s[2 + i * 43] >> 13) & 0xFFFF;
        pix[1 + j*32].n = 1 + ((R1s[2 + i * 43] >> 10) & 0x7);
        pix[2 + j*32].x = ((R1s[2 + i * 43] << 3) & 0x1FF8) | ((R1s[3 + i * 43] >> 29) & 0x7);
        pix[2 + j*32].y = (R1s[3 + i * 43] >> 18) & 0x7FF;
        pix[2 + j*32].Af_i = (R1s[3 + i * 43] >> 2) & 0xFFFF;
        pix[2 + j*32].n = 1 + (((R1s[3 + i * 43] << 1) & 0x6) | ((R1s[4 + i * 43] >> 31) & 0x1));
        pix[3 + j*32].x = (R1s[4 + i * 43] >> 18) & 0x1FFF;
        pix[3 + j*32].y = (R1s[4 + i * 43] >> 7) & 0x7FF;
        pix[3 + j*32].Af_i = ((R1s[4 + i * 43] << 9) & 0xFE00) | ((R1s[5 + i * 43] >> 23) & 0x1FF);
        pix[3 + j*32].n = 1 + ((R1s[5 + i * 43] >> 20) & 0x7);
        pix[4 + j*32].x = (R1s[5 + i * 43] >> 7) & 0x1FFF;
        pix[4 + j*32].y = ((R1s[5 + i * 43] << 4) & 0x7F0) | ((R1s[6 + i * 43] >> 28) & 0xF);
        pix[4 + j*32].Af_i = (R1s[6 + i * 43] >> 12) & 0xFFFF;
        pix[4 + j*32].n = 1 + ((R1s[6 + i * 43] >> 9) & 0x7);
        pix[5 + j*32].x = ((R1s[6 + i * 43] << 4) & 0x1FF0) | ((R1s[7 + i * 43] >> 28) & 0xF);
        pix[5 + j*32].y = (R1s[7 + i * 43] >> 17) & 0x7FF;
        pix[5 + j*32].Af_i = (R1s[7 + i * 43] >> 1) & 0xFFFF;
        pix[5 + j*32].n = 1 + (((R1s[7 + i * 43] << 2) & 0x4) | ((R1s[8 + i * 43] >> 30) & 0x3));
        pix[6 + j*32].x = (R1s[8 + i * 43] >> 17) & 0x1FFF;
        pix[6 + j*32].y = (R1s[8 + i * 43] >> 6) & 0x7FF;
        pix[6 + j*32].Af_i = ((R1s[8 + i * 43] << 10) & 0xFC00) | ((R1s[9 + i * 43] >> 22) & 0x3FF);
        pix[6 + j*32].n = 1 + ((R1s[9 + i * 43] >> 19) & 0x7);
        pix[7 + j*32].x = (R1s[9 + i * 43] >> 6) & 0x1FFF;
        pix[7 + j*32].y = ((R1s[9 + i * 43] << 5) & 0x7E0) | ((R1s[10 + i * 43] >> 27) & 0x1F);
        pix[7 + j*32].Af_i = (R1s[10 + i * 43] >> 11) & 0xFFFF;
        pix[7 + j*32].n = 1 + ((R1s[10 + i * 43] >> 8) & 0x7);
        pix[8 + j*32].x = ((R1s[10 + i * 43] << 5) & 0x1FE0) | ((R1s[11 + i * 43] >> 27) & 0x1F);
        pix[8 + j*32].y = (R1s[11 + i * 43] >> 16) & 0x7FF;
        pix[8 + j*32].Af_i = R1s[11 + i * 43] & 0xFFFF;
        pix[8 + j*32].n = 1 + ((R1s[12 + i * 43] >> 29) & 0x7);
        pix[9 + j*32].x = (R1s[12 + i * 43] >> 16) & 0x1FFF;
        pix[9 + j*32].y = (R1s[12 + i * 43] >> 5) & 0x7FF;
        pix[9 + j*32].Af_i = ((R1s[12 + i * 43] << 11) & 0xF800) | ((R1s[13 + i * 43] >> 21) & 0x7FF);
        pix[9 + j*32].n = 1 + ((R1s[13 + i * 43] >> 18) & 0x7);
        pix[10 + j*32].x = (R1s[13 + i * 43] >> 5) & 0x1FFF;
        pix[10 + j*32].y = ((R1s[13 + i * 43] << 6) & 0x7C0) | ((R1s[14 + i * 43] >> 26) & 0x3F);
        pix[10 + j*32].Af_i = (R1s[14 + i * 43] >> 10) & 0xFFFF;
        pix[10 + j*32].n = 1 + ((R1s[14 + i * 43] >> 7) & 0x7);
        pix[11 + j*32].x = ((R1s[14 + i * 43] << 6) & 0x1FC0) | ((R1s[15 + i * 43] >> 26) & 0x3F);
        pix[11 + j*32].y = (R1s[15 + i * 43] >> 15) & 0x7FF;
        pix[11 + j*32].Af_i = ((R1s[15 + i * 43] << 1) & 0xFFFE) | ((R1s[16 + i * 43] >> 31) & 0x1);
        pix[11 + j*32].n = 1 + ((R1s[16 + i * 43] >> 28) & 0x7);
        pix[12 + j*32].x = (R1s[16 + i * 43] >> 15) & 0x1FFF;
        pix[12 + j*32].y = (R1s[16 + i * 43] >> 4) & 0x7FF;
        pix[12 + j*32].Af_i = ((R1s[16 + i * 43] << 12) & 0xF000) | ((R1s[17 + i * 43] >> 20) & 0xFFF);
        pix[12 + j*32].n = 1 + ((R1s[17 + i * 43] >> 17) & 0x7);
        pix[13 + j*32].x = (R1s[17 + i * 43] >> 4) & 0x1FFF;
        pix[13 + j*32].y = ((R1s[17 + i * 43] << 7) & 0x780) | ((R1s[18 + i * 43] >> 25) & 0x7F);
        pix[13 + j*32].Af_i = (R1s[18 + i * 43] >> 9) & 0xFFFF;
        pix[13 + j*32].n = 1 + ((R1s[18 + i * 43] >> 6) & 0x7);
        pix[14 + j*32].x = ((R1s[18 + i * 43] << 7) & 0x1F80) | ((R1s[19 + i * 43] >> 25) & 0x7F);
        pix[14 + j*32].y = (R1s[19 + i * 43] >> 14) & 0x7FF;
        pix[14 + j*32].Af_i = ((R1s[19 + i * 43] << 2) & 0xFFFC) | ((R1s[20 + i * 43] >> 30) & 0x3);
        pix[14 + j*32].n = 1 + ((R1s[20 + i * 43] >> 27) & 0x7);
        pix[15 + j*32].x = (R1s[20 + i * 43] >> 14) & 0x1FFF;
        pix[15 + j*32].y = (R1s[20 + i * 43] >> 3) & 0x7FF;
        pix[15 + j*32].Af_i = ((R1s[20 + i * 43] << 13) & 0xE000) | ((R1s[21 + i * 43] >> 19) & 0x1FFF);
        pix[15 + j*32].n = 1 + ((R1s[21 + i * 43] >> 16) & 0x7);
        pix[16 + j*32].x = (R1s[21 + i * 43] >> 3) & 0x1FFF;
        pix[16 + j*32].y = ((R1s[21 + i * 43] << 8) & 0x700) | ((R1s[22 + i * 43] >> 24) & 0xFF);
        pix[16 + j*32].Af_i = (R1s[22 + i * 43] >> 8) & 0xFFFF;
        pix[16 + j*32].n = 1 + ((R1s[22 + i * 43] >> 5) & 0x7);
        pix[17 + j*32].x = ((R1s[22 + i * 43] & st2(5)) << 8) | ((R1s[23 + i * 43] >> 24) & 0xFF);
        pix[17 + j*32].y = (R1s[23 + i * 43] >> 13) & st2(11);
        pix[17 + j*32].Af_i = ((R1s[23 + i * 43] & st2(13)) << 3) | ((R1s[24 + i * 43] >> 29) & st2(3));
        pix[17 + j*32].n = 1 + ((R1s[24 + i * 43] >> 26) & 0x7);
        pix[18 + j*32].x = (R1s[24 + i * 43] >> 13) & st2(13);
        pix[18 + j*32].y = (R1s[24 + i * 43] >> 2) & st2(11);
        pix[18 + j*32].Af_i = ((R1s[24 + i * 43] & st2(2)) << 14) | ((R1s[25 + i * 43] >> 18) & st2(14));
        pix[18 + j*32].n = 1 + ((R1s[25 + i * 43] >> 15) & 0x7);
        pix[19 + j*32].x = (R1s[25 + i * 43] >> 2) & st2(13);
        pix[19 + j*32].y = ((R1s[25 + i * 43]& st2(2)) << 9) | ((R1s[26 + i * 43] >> 23) & st2(9));
        pix[19 + j*32].Af_i = (R1s[26 + i * 43] >> 7) & 0xFFFF;
        pix[19 + j*32].n = 1 + ((R1s[26 + i * 43] >> 4) & 0x7);
        pix[20 + j*32].x = ((R1s[26 + i * 43]& st2(4)) << 9)  | ((R1s[27 + i * 43] >> 23) & 0x1FF);
        pix[20 + j*32].y = (R1s[27 + i * 43] >> 12) & 0x7FF;
        pix[20 + j*32].Af_i = ((R1s[27 + i * 43] << 4) & 0xFFF0) | ((R1s[28 + i * 43] >> 28) & 0xF);
        pix[20 + j*32].n = 1 + ((R1s[28 + i * 43] >> 25) & 0x7);
        pix[21 + j*32].x = (R1s[28 + i * 43] >> 12) & 0x1FFF;
        pix[21 + j*32].y = (R1s[28 + i * 43] >> 1) & 0x7FF;
        pix[21 + j*32].Af_i = ((R1s[28 + i * 43] << 15) & 0x8000) | ((R1s[29 + i * 43] >> 17) & 0x7FFF);
        pix[21 + j*32].n = 1 + ((R1s[29 + i * 43] >> 14) & 0x7);
        pix[22 + j*32].x = (R1s[29 + i * 43] >> 1) & 0x1FFF;
        pix[22 + j*32].y = ((R1s[29 + i * 43] << 10) & 0x400) | ((R1s[30 + i * 43] >> 22) & 0x3FF);
        pix[22 + j*32].Af_i = rasp_int(R1s[30 + i * 43], 6, 16, 0) ;
        pix[22 + j*32].n = 1 + ((R1s[30 + i * 43] >> 3) & 0x7);
        pix[23 + j*32].x = ((R1s[30 + i * 43] << 10) & 0x1C00) | ((R1s[31 + i * 43] >> 22) & 0x3FF);
        pix[23 + j*32].y = (R1s[31 + i * 43] >> 11) & 0x7FF;
        pix[23 + j*32].Af_i = ((R1s[31 + i * 43] << 5) & 0xFFE0) | ((R1s[32 + i * 43] >> 27) & 0x1F);
        pix[23 + j*32].n = 1 + ((R1s[32 + i * 43] >> 24) & 0x7);
        pix[24 + j*32].x = (R1s[32 + i * 43] >> 11) & 0x1FFF;
        pix[24 + j*32].y = R1s[32 + i * 43] & 0x7FF;
        pix[24 + j*32].Af_i = (R1s[33 + i * 43] >> 16) & 0xFFFF;
        pix[24 + j*32].n = 1 + ((R1s[33 + i * 43] >> 13) & 0x7);
        pix[25 + j*32].x = R1s[33 + i * 43] & 0x1FFF;
        pix[25 + j*32].y = (R1s[34 + i * 43] >> 21) & 0x7FF;
        pix[25 + j*32].Af_i = (R1s[34 + i * 43] >> 5) & 0xFFFF;
        pix[25 + j*32].n = 1 + ((R1s[34 + i * 43] >> 2) & 0x7);
        pix[26 + j*32].x = ((R1s[34 + i * 43] << 11) & 0x1800) | ((R1s[35 + i * 43] >> 21) & 0x7FF);
        pix[26 + j*32].y = (R1s[35 + i * 43] >> 10) & 0x7FF;
        pix[26 + j*32].Af_i = ((R1s[35 + i * 43] << 6) & 0xFFC0) | ((R1s[36 + i * 43] >> 26) & 0x3F);
        pix[26 + j*32].n = 1 + ((R1s[36 + i * 43] >> 23) & 0x7);
        pix[27 + j*32].x = (R1s[36 + i * 43] >> 10) & 0x1FFF;
        pix[27 + j*32].y = ((R1s[36 + i * 43] << 1) & 0x7FE) | ((R1s[37 + i * 43] >> 31) & 0x1);
        pix[27 + j*32].Af_i = (R1s[37 + i * 43] >> 15) & 0xFFFF;
        pix[27 + j*32].n = 1 + ((R1s[37 + i * 43] >> 12) & 0x7);
        pix[28 + j*32].x = ((R1s[37 + i * 43] << 1) & 0x1FFE) | ((R1s[38 + i * 43] >> 31) & 0x1);
        pix[28 + j*32].y = (R1s[38 + i * 43] >> 20) & 0x7FF;
        pix[28 + j*32].Af_i = (R1s[38 + i * 43] >> 4) & 0xFFFF;
        pix[28 + j*32].n = 1 + ((R1s[38 + i * 43] >> 1) & 0x7);
        pix[29 + j*32].x = ((R1s[38 + i * 43] << 12) & 0x1000) | ((R1s[39 + i * 43] >> 20) & 0xFFF);
        pix[29 + j*32].y = (R1s[39 + i * 43] >> 9) & 0x7FF;
        pix[29 + j*32].Af_i = ((R1s[39 + i * 43] << 7) & 0xFF80) | ((R1s[40 + i * 43] >> 25) & 0x7F);
        pix[29 + j*32].n = 1 + ((R1s[40 + i * 43] >> 22) & 0x7);
        pix[30 + j*32].x = (R1s[40 + i * 43] >> 9) & 0x1FFF;
        pix[30 + j*32].y = ((R1s[40 + i * 43] << 2) & 0x7FC) | ((R1s[41 + i * 43] >> 30) & 0x3);
        pix[30 + j*32].Af_i = (R1s[41 + i * 43] >> 14) & 0xFFFF;
        pix[30 + j*32].n = 1 + ((R1s[41 + i * 43] >> 11) & 0x7);
        pix[31 + j*32].x = ((R1s[41 + i * 43] << 2) & 0x1FFC) | ((R1s[42 + i * 43] >> 30) & 0x3);
        pix[31 + j*32].y = (R1s[42 + i * 43] >> 19) & 0x7FF;
        pix[31 + j*32].Af_i = (R1s[42 + i * 43] >> 3) & 0xFFFF;
        pix[31 + j*32].n = 1 + (R1s[42 + i * 43] & 0x7);

        j++;
    }
   if((pr==0)||(pr==2))
   {pix[0 + j*32].x = (R1s[0 + i * 43] >> 19) & 0x1FFF;
    pix[0 + j*32].y = (R1s[0 + i * 43] >> 8) & 0x7FF;
    pix[0 + j*32].Af_i = ((R1s[0 + i * 43] << 8) & 0xFF00) | ((R1s[1 + i * 43] >> 24) & 0xFF);
    pix[0 + j*32].n = 1 + ((R1s[1 + i * 43] >> 21) & 0x7);
    pix[1 + j*32].x = (R1s[1 + i * 43] >> 8) & 0x1FFF;
    pix[1 + j*32].y = ((R1s[1 + i * 43] << 3) & 0x7F8) | ((R1s[2 + i * 43] >> 29) & 0x7);
    pix[1 + j*32].Af_i = (R1s[2 + i * 43] >> 13) & 0xFFFF;
    pix[1 + j*32].n = 1 + ((R1s[2 + i * 43] >> 10) & 0x7);
    pix[2 + j*32].x = ((R1s[2 + i * 43] << 3) & 0x1FF8) | ((R1s[3 + i * 43] >> 29) & 0x7);
    pix[2 + j*32].y = (R1s[3 + i * 43] >> 18) & 0x7FF;
    pix[2 + j*32].Af_i = (R1s[3 + i * 43] >> 2) & 0xFFFF;
    pix[2 + j*32].n = 1 + (((R1s[3 + i * 43] << 1) & 0x6) | ((R1s[4 + i * 43] >> 31) & 0x1));
    pix[3 + j*32].x = (R1s[4 + i * 43] >> 18) & 0x1FFF;
    pix[3 + j*32].y = (R1s[4 + i * 43] >> 7) & 0x7FF;
    pix[3 + j*32].Af_i = ((R1s[4 + i * 43] << 9) & 0xFE00) | ((R1s[5 + i * 43] >> 23) & 0x1FF);
    pix[3 + j*32].n = 1 + ((R1s[5 + i * 43] >> 20) & 0x7);
    pix[4 + j*32].x = (R1s[5 + i * 43] >> 7) & 0x1FFF;
    pix[4 + j*32].y = ((R1s[5 + i * 43] << 4) & 0x7F0) | ((R1s[6 + i * 43] >> 28) & 0xF);
    pix[4 + j*32].Af_i = (R1s[6 + i * 43] >> 12) & 0xFFFF;
    pix[4 + j*32].n = 1 + ((R1s[6 + i * 43] >> 9) & 0x7);
    pix[5 + j*32].x = ((R1s[6 + i * 43] << 4) & 0x1FF0) | ((R1s[7 + i * 43] >> 28) & 0xF);
    pix[5 + j*32].y = (R1s[7 + i * 43] >> 17) & 0x7FF;
    pix[5 + j*32].Af_i = (R1s[7 + i * 43] >> 1) & 0xFFFF;
    pix[5 + j*32].n = 1 + (((R1s[7 + i * 43] << 2) & 0x4) | ((R1s[8 + i * 43] >> 30) & 0x3));
    pix[6 + j*32].x = (R1s[8 + i * 43] >> 17) & 0x1FFF;
    pix[6 + j*32].y = (R1s[8 + i * 43] >> 6) & 0x7FF;
    pix[6 + j*32].Af_i = ((R1s[8 + i * 43] << 10) & 0xFC00) | ((R1s[9 + i * 43] >> 22) & 0x3FF);
    pix[6 + j*32].n = 1 + ((R1s[9 + i * 43] >> 19) & 0x7);
    pix[7 + j*32].x = (R1s[9 + i * 43] >> 6) & 0x1FFF;
    pix[7 + j*32].y = ((R1s[9 + i * 43] << 5) & 0x7E0) | ((R1s[10 + i * 43] >> 27) & 0x1F);
    pix[7 + j*32].Af_i = (R1s[10 + i * 43] >> 11) & 0xFFFF;
    pix[7 + j*32].n = 1 + ((R1s[10 + i * 43] >> 8) & 0x7);
    pix[8 + j*32].x = ((R1s[10 + i * 43] << 5) & 0x1FE0) | ((R1s[11 + i * 43] >> 27) & 0x1F);
    pix[8 + j*32].y = (R1s[11 + i * 43] >> 16) & 0x7FF;
    pix[8 + j*32].Af_i = R1s[11 + i * 43] & 0xFFFF;
    pix[8 + j*32].n = 1 + ((R1s[12 + i * 43] >> 29) & 0x7);
    pix[9 + j*32].x = (R1s[12 + i * 43] >> 16) & 0x1FFF;
    pix[9 + j*32].y = (R1s[12 + i * 43] >> 5) & 0x7FF;
    pix[9 + j*32].Af_i = ((R1s[12 + i * 43] << 11) & 0xF800) | ((R1s[13 + i * 43] >> 21) & 0x7FF);
    pix[9 + j*32].n = 1 + ((R1s[13 + i * 43] >> 18) & 0x7);
    pix[10 + j*32].x = (R1s[13 + i * 43] >> 5) & 0x1FFF;
    pix[10 + j*32].y = ((R1s[13 + i * 43] << 6) & 0x7C0) | ((R1s[14 + i * 43] >> 26) & 0x3F);
    pix[10 + j*32].Af_i = (R1s[14 + i * 43] >> 10) & 0xFFFF;
    pix[10 + j*32].n = 1 + ((R1s[14 + i * 43] >> 7) & 0x7);
    pix[11 + j*32].x = ((R1s[14 + i * 43] << 6) & 0x1FC0) | ((R1s[15 + i * 43] >> 26) & 0x3F);
    pix[11 + j*32].y = (R1s[15 + i * 43] >> 15) & 0x7FF;
    pix[11 + j*32].Af_i = ((R1s[15 + i * 43] << 1) & 0xFFFE) | ((R1s[16 + i * 43] >> 31) & 0x1);
    pix[11 + j*32].n = 1 + ((R1s[16 + i * 43] >> 28) & 0x7);
    pix[12 + j*32].x = (R1s[16 + i * 43] >> 15) & 0x1FFF;
    pix[12 + j*32].y = (R1s[16 + i * 43] >> 4) & 0x7FF;
    pix[12 + j*32].Af_i = ((R1s[16 + i * 43] << 12) & 0xF000) | ((R1s[17 + i * 43] >> 20) & 0xFFF);
    pix[12 + j*32].n = 1 + ((R1s[17 + i * 43] >> 17) & 0x7);
    pix[13 + j*32].x = (R1s[17 + i * 43] >> 4) & 0x1FFF;
    pix[13 + j*32].y = ((R1s[17 + i * 43] << 7) & 0x780) | ((R1s[18 + i * 43] >> 25) & 0x7F);
    pix[13 + j*32].Af_i = (R1s[18 + i * 43] >> 9) & 0xFFFF;
    pix[13 + j*32].n = 1 + ((R1s[18 + i * 43] >> 6) & 0x7);
   }
   if(pr==2)
   {pix[14 + j*32].x = ((R1s[18 + i * 43] << 7) & 0x1F80) | ((R1s[19 + i * 43] >> 25) & 0x7F);
    pix[14 + j*32].y = (R1s[19 + i * 43] >> 14) & 0x7FF;
        pix[14 + j*32].Af_i = ((R1s[19 + i * 43] << 2) & 0xFFFC) | ((R1s[20 + i * 43] >> 30) & 0x3);
        pix[14 + j*32].n = 1 + ((R1s[20 + i * 43] >> 27) & 0x7);
        pix[15 + j*32].x = (R1s[20 + i * 43] >> 14) & 0x1FFF;
        pix[15 + j*32].y = (R1s[20 + i * 43] >> 3) & 0x7FF;
        pix[15 + j*32].Af_i = ((R1s[20 + i * 43] << 13) & 0xE000) | ((R1s[21 + i * 43] >> 19) & 0x1FFF);
        pix[15 + j*32].n = 1 + ((R1s[21 + i * 43] >> 16) & 0x7);
        pix[16 + j*32].x = (R1s[21 + i * 43] >> 3) & 0x1FFF;
        pix[16 + j*32].y = ((R1s[21 + i * 43] << 8) & 0x700) | ((R1s[22 + i * 43] >> 24) & 0xFF);
        pix[16 + j*32].Af_i = (R1s[22 + i * 43] >> 8) & 0xFFFF;
        pix[16 + j*32].n = 1 + ((R1s[22 + i * 43] >> 5) & 0x7);
        pix[17 + j*32].x = ((R1s[22 + i * 43] << 8) & 0x1F00) | ((R1s[23 + i * 43] >> 24) & 0xFF);
        pix[17 + j*32].y = (R1s[23 + i * 43] >> 13) & 0x7FF;
        pix[17 + j*32].Af_i = ((R1s[23 + i * 43] << 3) & 0xFFF8) | ((R1s[24 + i * 43] >> 29) & 0x7);
        pix[17 + j*32].n = 1 + ((R1s[24 + i * 43] >> 26) & 0x7);
        pix[18 + j*32].x = (R1s[24 + i * 43] >> 13) & 0x1FFF;
        pix[18 + j*32].y = (R1s[24 + i * 43] >> 2) & 0x7FF;
        pix[18 + j*32].Af_i = ((R1s[24 + i * 43] << 14) & 0xc000) | ((R1s[25 + i * 43] >> 18) & 0x3FFF);
        pix[18 + j*32].n = 1 + ((R1s[25 + i * 43] >> 15) & 0x7);
        pix[19 + j*32].x = (R1s[25 + i * 43] >> 2) & 0x1FFF;
        pix[19 + j*32].y = ((R1s[25 + i * 43] << 9) & 0x600) | ((R1s[26 + i * 43] >> 23) & 0x1FF);
        pix[19 + j*32].Af_i = (R1s[26 + i * 43] >> 7) & 0xFFFF;
        pix[19 + j*32].n = 1 + ((R1s[26 + i * 43] >> 4) & 0x7);
        pix[20 + j*32].x = ((R1s[26 + i * 43] << 9) & 0x1E00) | ((R1s[27 + i * 43] >> 23) & 0x1FF);
        pix[20 + j*32].y = (R1s[27 + i * 43] >> 12) & 0x7FF;
        pix[20 + j*32].Af_i = ((R1s[27 + i * 43] << 4) & 0xFFF0) | ((R1s[28 + i * 43] >> 28) & 0xF);
        pix[20 + j*32].n = 1 + ((R1s[28 + i * 43] >> 25) & 0x7);
        pix[21 + j*32].x = (R1s[28 + i * 43] >> 12) & 0x1FFF;
        pix[21 + j*32].y = (R1s[28 + i * 43] >> 1) & 0x7FF;
        pix[21 + j*32].Af_i = ((R1s[28 + i * 43] << 15) & 0x8000) | ((R1s[29 + i * 43] >> 17) & 0x7FFF);
        pix[21 + j*32].n = 1 + ((R1s[29 + i * 43] >> 14) & 0x7);
        pix[22 + j*32].x = (R1s[29 + i * 43] >> 1) & 0x1FFF;
        pix[22 + j*32].y = ((R1s[29 + i * 43] << 10) & 0x400) | ((R1s[30 + i * 43] >> 22) & 0x3FF);
        pix[22 + j*32].Af_i = (R1s[30 + i * 43] >> 6) & 0xFFFF;
        pix[22 + j*32].n = 1 + ((R1s[30 + i * 43] >> 3) & 0x7);
        pix[23 + j*32].x = ((R1s[30 + i * 43] << 10) & 0x1C00) | ((R1s[31 + i * 43] >> 22) & 0x3FF);
        pix[23 + j*32].y = (R1s[31 + i * 43] >> 11) & 0x7FF;
        pix[23 + j*32].Af_i = ((R1s[31 + i * 43] << 5) & 0xFFE0) | ((R1s[32 + i * 43] >> 27) & 0x1F);
        pix[23 + j*32].n = 1 + ((R1s[32 + i * 43] >> 24) & 0x7);
        pix[24 + j*32].x = (R1s[32 + i * 43] >> 11) & 0x1FFF;
        pix[24 + j*32].y = R1s[32 + i * 43] & 0x7FF;
        pix[24 + j*32].Af_i = (R1s[33 + i * 43] >> 16) & 0xFFFF;
        pix[24 + j*32].n = 1 + ((R1s[33 + i * 43] >> 13) & 0x7);
        pix[25 + j*32].x = R1s[33 + i * 43] & 0x1FFF;
        pix[25 + j*32].y = (R1s[34 + i * 43] >> 21) & 0x7FF;
        pix[25 + j*32].Af_i = (R1s[34 + i * 43] >> 5) & 0xFFFF;
        pix[25 + j*32].n = 1 + ((R1s[34 + i * 43] >> 2) & 0x7);
        pix[26 + j*32].x = ((R1s[34 + i * 43] << 11) & 0x1800) | ((R1s[35 + i * 43] >> 21) & 0x7FF);
        pix[26 + j*32].y = (R1s[35 + i * 43] >> 10) & 0x7FF;
        pix[26 + j*32].Af_i = ((R1s[35 + i * 43] << 6) & 0xFFC0) | ((R1s[36 + i * 43] >> 26) & 0x3F);
        pix[26 + j*32].n = 1 + ((R1s[36 + i * 43] >> 23) & 0x7);
        pix[27 + j*32].x = (R1s[36 + i * 43] >> 10) & 0x1FFF;
        pix[27 + j*32].y = ((R1s[36 + i * 43] << 1) & 0x7FE) | ((R1s[37 + i * 43] >> 31) & 0x1);
        pix[27 + j*32].Af_i = (R1s[37 + i * 43] >> 15) & 0xFFFF;
        pix[27 + j*32].n = 1 + ((R1s[37 + i * 43] >> 12) & 0x7);

   }
}

#ifndef _MultiCore
//CRC32 computation function
//Magic polynomial value: 0x4C11DB7
//First serial data bit is msb of each input data byte

#define STATUS int
#define OK     0
#define ERROR  -1

/*    SUBMICMC\TARGET\BRPO\csumDrv.c */

static const unsigned crc_table[256] = {
  0x00000000L, 0x77073096L, 0xee0e612cL, 0x990951baL, 0x076dc419L,
  0x706af48fL, 0xe963a535L, 0x9e6495a3L, 0x0edb8832L, 0x79dcb8a4L,
  0xe0d5e91eL, 0x97d2d988L, 0x09b64c2bL, 0x7eb17cbdL, 0xe7b82d07L,
  0x90bf1d91L, 0x1db71064L, 0x6ab020f2L, 0xf3b97148L, 0x84be41deL,
  0x1adad47dL, 0x6ddde4ebL, 0xf4d4b551L, 0x83d385c7L, 0x136c9856L,
  0x646ba8c0L, 0xfd62f97aL, 0x8a65c9ecL, 0x14015c4fL, 0x63066cd9L,
  0xfa0f3d63L, 0x8d080df5L, 0x3b6e20c8L, 0x4c69105eL, 0xd56041e4L,
  0xa2677172L, 0x3c03e4d1L, 0x4b04d447L, 0xd20d85fdL, 0xa50ab56bL,
  0x35b5a8faL, 0x42b2986cL, 0xdbbbc9d6L, 0xacbcf940L, 0x32d86ce3L,
  0x45df5c75L, 0xdcd60dcfL, 0xabd13d59L, 0x26d930acL, 0x51de003aL,
  0xc8d75180L, 0xbfd06116L, 0x21b4f4b5L, 0x56b3c423L, 0xcfba9599L,
  0xb8bda50fL, 0x2802b89eL, 0x5f058808L, 0xc60cd9b2L, 0xb10be924L,
  0x2f6f7c87L, 0x58684c11L, 0xc1611dabL, 0xb6662d3dL, 0x76dc4190L,
  0x01db7106L, 0x98d220bcL, 0xefd5102aL, 0x71b18589L, 0x06b6b51fL,
  0x9fbfe4a5L, 0xe8b8d433L, 0x7807c9a2L, 0x0f00f934L, 0x9609a88eL,
  0xe10e9818L, 0x7f6a0dbbL, 0x086d3d2dL, 0x91646c97L, 0xe6635c01L,
  0x6b6b51f4L, 0x1c6c6162L, 0x856530d8L, 0xf262004eL, 0x6c0695edL,
  0x1b01a57bL, 0x8208f4c1L, 0xf50fc457L, 0x65b0d9c6L, 0x12b7e950L,
  0x8bbeb8eaL, 0xfcb9887cL, 0x62dd1ddfL, 0x15da2d49L, 0x8cd37cf3L,
  0xfbd44c65L, 0x4db26158L, 0x3ab551ceL, 0xa3bc0074L, 0xd4bb30e2L,
  0x4adfa541L, 0x3dd895d7L, 0xa4d1c46dL, 0xd3d6f4fbL, 0x4369e96aL,
  0x346ed9fcL, 0xad678846L, 0xda60b8d0L, 0x44042d73L, 0x33031de5L,
  0xaa0a4c5fL, 0xdd0d7cc9L, 0x5005713cL, 0x270241aaL, 0xbe0b1010L,
  0xc90c2086L, 0x5768b525L, 0x206f85b3L, 0xb966d409L, 0xce61e49fL,
  0x5edef90eL, 0x29d9c998L, 0xb0d09822L, 0xc7d7a8b4L, 0x59b33d17L,
  0x2eb40d81L, 0xb7bd5c3bL, 0xc0ba6cadL, 0xedb88320L, 0x9abfb3b6L,
  0x03b6e20cL, 0x74b1d29aL, 0xead54739L, 0x9dd277afL, 0x04db2615L,
  0x73dc1683L, 0xe3630b12L, 0x94643b84L, 0x0d6d6a3eL, 0x7a6a5aa8L,
  0xe40ecf0bL, 0x9309ff9dL, 0x0a00ae27L, 0x7d079eb1L, 0xf00f9344L,
  0x8708a3d2L, 0x1e01f268L, 0x6906c2feL, 0xf762575dL, 0x806567cbL,
  0x196c3671L, 0x6e6b06e7L, 0xfed41b76L, 0x89d32be0L, 0x10da7a5aL,
  0x67dd4accL, 0xf9b9df6fL, 0x8ebeeff9L, 0x17b7be43L, 0x60b08ed5L,
  0xd6d6a3e8L, 0xa1d1937eL, 0x38d8c2c4L, 0x4fdff252L, 0xd1bb67f1L,
  0xa6bc5767L, 0x3fb506ddL, 0x48b2364bL, 0xd80d2bdaL, 0xaf0a1b4cL,
  0x36034af6L, 0x41047a60L, 0xdf60efc3L, 0xa867df55L, 0x316e8eefL,
  0x4669be79L, 0xcb61b38cL, 0xbc66831aL, 0x256fd2a0L, 0x5268e236L,
  0xcc0c7795L, 0xbb0b4703L, 0x220216b9L, 0x5505262fL, 0xc5ba3bbeL,
  0xb2bd0b28L, 0x2bb45a92L, 0x5cb36a04L, 0xc2d7ffa7L, 0xb5d0cf31L,
  0x2cd99e8bL, 0x5bdeae1dL, 0x9b64c2b0L, 0xec63f226L, 0x756aa39cL,
  0x026d930aL, 0x9c0906a9L, 0xeb0e363fL, 0x72076785L, 0x05005713L,
  0x95bf4a82L, 0xe2b87a14L, 0x7bb12baeL, 0x0cb61b38L, 0x92d28e9bL,
  0xe5d5be0dL, 0x7cdcefb7L, 0x0bdbdf21L, 0x86d3d2d4L, 0xf1d4e242L,
  0x68ddb3f8L, 0x1fda836eL, 0x81be16cdL, 0xf6b9265bL, 0x6fb077e1L,
  0x18b74777L, 0x88085ae6L, 0xff0f6a70L, 0x66063bcaL, 0x11010b5cL,
  0x8f659effL, 0xf862ae69L, 0x616bffd3L, 0x166ccf45L, 0xa00ae278L,
  0xd70dd2eeL, 0x4e048354L, 0x3903b3c2L, 0xa7672661L, 0xd06016f7L,
  0x4969474dL, 0x3e6e77dbL, 0xaed16a4aL, 0xd9d65adcL, 0x40df0b66L,
  0x37d83bf0L, 0xa9bcae53L, 0xdebb9ec5L, 0x47b2cf7fL, 0x30b5ffe9L,
  0xbdbdf21cL, 0xcabac28aL, 0x53b39330L, 0x24b4a3a6L, 0xbad03605L,
  0xcdd70693L, 0x54de5729L, 0x23d967bfL, 0xb3667a2eL, 0xc4614ab8L,
  0x5d681b02L, 0x2a6f2b94L, 0xb40bbe37L, 0xc30c8ea1L, 0x5a05df1bL,
  0x2d02ef8dL
};

#ifndef DBG_crc32
#define _CRC_	crc = table[(crc^data) & 0xff] ^ (crc >> 8);
#else
#define _CRC_	crc = table[(crc^data) & 0xff] ^ (crc >> 8);\
                crc_[i_crc++] = crc;
#endif

#define _CRC1_	\
    data=*(char *)buf;  \
    _CRC_       \
    buf+=1;

#define _CRC4_	                 \
   data=*(unsigned *)buf; _CRC_  \
   data>>=8;              _CRC_  \
   data>>=8;              _CRC_  \
   data>>=8;              _CRC_  \
   buf+=4;                       \

#ifdef DBG_crc32
unsigned crc_0[240000], i_crc, i_crc_ = 1, ii, cnt_ii;
unsigned crc_1[240000], *crc_;
#endif

/*@
	подсчёт контрольной суммы массива
	Примечание. Спецификация алгоритма:
 Name  : "CRC 32"   (имя алгоритма)
 Width : 32         (ширина полинома в битах)
 Poly  : 0x04C11DB7 (полином; обращённый полином = 0xEDB88320)
 Init  : 0xFFFFFFFF (исходное содержимое регистра)
 RefIn : True       (байт обрабатывается начиная с правого бита)
 RefOut: True       (регистр обращается перед передачей на стадию XorOut)
 XorOut: FFFFFFFF   (значение, комбинируемое с конечным содержимым регистра)
 Check : 0xCBF43926 (контрольная сумма для строки "123456789")
*/
unsigned
_crc32(
    unsigned crc,      /*исходное значение контрольной суммы*/
    const void *vbuf,  /*адрес массива*/
    unsigned size      /*размер массива в байтах*/
 )
{
 register unsigned data;
 register const unsigned * table = &crc_table[0];
 char *buf = (char *)vbuf;

#ifdef DBG_crc32
 i_crc = 0;
 i_crc_ ^= 1;
 crc_ = (i_crc_)? crc_1: crc_0;
#endif

 if(buf == 0) return 0;

 crc = crc ^ 0xffffffff;  /*Init*/

 while(size>0) { /*выравниваем указатель на границу слова*/
    if( (((int)buf)&3) == 0 )
       break;
    _CRC1_;
    size -= 1;
 }/*здесь buf кратен 4*/

 while(size >= 8) { /*по 2 слова за цикл*/
    _CRC4_;
    _CRC4_;
    size -= 8;
 }/*здесь size=0...7 и buf кратен 4*/

 while(size>0) {  /*хвост по байтам*/
    _CRC1_;
    size -= 1;
 }

#ifdef DBG_crc32
 if (i_crc_) {
     cnt_ii = 0;
     for (ii = 0; ii < i_crc; ii++) {
         if (crc_0[ii] == crc_1[ii])
             cnt_ii++;
     }
 }
#endif

 return crc ^ 0xffffffff; /*XorOut*/
}

#undef _CRC_
#undef _CRC1_
#undef _CRC4_

#endif

unsigned short
KSum(short *STR, int L)
{
	int i, S;
	unsigned short KS;

	 S = KS = STR[0];

	for(i = 1; i <= L; i++)
	{
		S += STR[i];
		KS  = ((short)S) + ((S >> 16) & 0x01);
		S = KS;
	}

	return KS;
}
