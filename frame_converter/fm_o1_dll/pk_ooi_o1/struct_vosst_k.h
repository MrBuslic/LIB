
#include <stdio.h>

/*Режимы восстановления сжатого кадра*/
#define A1_bsi 0
#define A2_bsi 1
#define A4_bsi 3

#define Nx_max 4608
#define Ny_max 2038
#define Ny_upk 1528

#define Nzs_max 18
#define Nzs_spk_max 17
#define Npol_max Nzs_spk_max

#define size_Psb_fr (Ny_max + Ny_upk)

#define dNstr_kSPK 10
#define dNstr_kSPK3 19
#define dNstr_kSPK4 10
#define dNstr_kUPK 7
#define dNstr_kUPK3 13
#define dNstr_kUPK4 7
#define dNstr_kFKP4 0
#define MAX_FRAGM_FKP4 8

#define IK8_S 6
#define IK8_B 684
#define IK8_SZ (IK8_S * IK8_B)

#define IK15_S 3136
#define IK15_B 2460
#define IK15_SZ (IK15_S * IK15_B)
#define IK15_PAR93_FIELD_LEN 189
#define IK15_PAR93_LEN 112
#define IK15_PAR93_SPK_SI_BEG 71
#define IK15_PAR93_SPK_SI_BEG2 (IK15_PAR93_SPK_SI_BEG + IK15_PAR93_FIELD_LEN)
#define IK15_PAR93_SPK_SI_BEG3 (IK15_PAR93_SPK_SI_BEG2 + IK15_PAR93_FIELD_LEN)
#define IK15_PAR93_UPK_SI_BEG 1359
#define IK15_PAR93_UPK_SI_BEG2 (IK15_PAR93_UPK_SI_BEG + IK15_PAR93_FIELD_LEN)
#define IK15_PAR93_UPK_SI_BEG3 (IK15_PAR93_UPK_SI_BEG2 + IK15_PAR93_FIELD_LEN)
#define IK15_PAR93_SPK_TK_BEG 2428
#define IK15_PAR93_UPK_TK_BEG 2436

#define n_strok_max 3040
#define IK15_BEG_SI_S 93
#define IK15_PAR93_S_OFF      (IK15_BEG_SI_S - 1)
#define IK15_END_SI_S 3134
#define IK15_SI_S (IK15_END_SI_S - IK15_BEG_SI_S + 1)
#define IK15_BEG_SI_B 132
#define IK15_END_SI_B 2456
#define IK15_SI_B (IK15_END_SI_B - IK15_BEG_SI_B + 1)
#define L3 1162
#define L4 580
#define Aok 1023
#define getZots(par_kadr) (1 + (par_kadr->nx - 1) / par_kadr->Nzo)
#define getZstr(par_kadr) (1 + (par_kadr->ny - 1) / par_kadr->Nzs)

#ifndef max
#define max(a,b)    (((a) > (b))? (a): (b))
#endif

#ifndef min
#define min(a,b)    (((a) < (b))? (a): (b))
#endif

#ifndef MALLOC_ALIGN

#ifdef _MultiCore
#define MALLOC_ALIGN 4 /* Число битов выравнивания адреса */
#define free(addr)
#else
#define MALLOC_ALIGN 2
#endif

#define MALLOC_ALIGN_MASK ((1 << MALLOC_ALIGN) - 1)
#define MALLOC_ALIGN_SIZE(sz) (sz + MALLOC_ALIGN_MASK)
#define MALLOC_ALIGN_ADDR(addr) ((char*)((unsigned int)((char*)addr +\
    MALLOC_ALIGN_MASK) & (~MALLOC_ALIGN_MASK)))

#define RABALLOC(pobj, tobj, num) pobj = (tobj*)(Rab + Rab_len);\
        Rab_len += MALLOC_ALIGN_SIZE(num * sizeof (tobj));\
        Rab_len = (unsigned int)MALLOC_ALIGN_ADDR(Rab_len)

#define RABALLOC_0(pobj, tobj, num) \
        RABALLOC(pobj, tobj, num);\
        memset(pobj, 0, num * sizeof (tobj))

#endif

typedef struct {
    unsigned int p_fr, //K1
		         Rezh,
				 p_szhat, Mlev_gr[Npol_max],
				 p_szhat1, Mlev_gr1[Npol_max];
}
par_BSI_t;

typedef struct {
    double tk;
    int Rezh, f_up;
}
Mvos_t;

typedef struct {
    int n_ots, nots_min, nots_max;
}
Par_vos_t;

typedef struct {
    double tk;
    int s_str, m_str;
    unsigned char psb_str[Ny_max];
}
Xszhat_t;

typedef struct {
    int n1, n2;
    int npol, L, Nstr, Nots, Nstr_k, dNstr_k;
}
Xkadr_t;

typedef struct {
    int s, bit, si;
    int s1, bit1, si1;
}
sizeB_t;

typedef struct {
			//1
#ifndef _UP2DATE_IK15
	unsigned char p_fr: 1;
	unsigned char p_szhat: 1;
	unsigned char Rezh: 4;
	struct{
		unsigned char mlev_gr: 8;
		}
		Mlev_gr[11];

	struct{
		unsigned char p_fr_cbk: 1;
		unsigned char p_fr_bs: 1;
			//13
		unsigned char p_osh: 1;
		unsigned char f_osh: 1;
		unsigned char n_1_str_sb_1: 8;
		unsigned char n_1_str_sb_2: 5;
		unsigned char sp_osh_1_str: 1;
			//15
		unsigned char f_osh_dl: 1;
		unsigned char f_osh_razv: 1;
		}
		par_osh;
#else
/*
0	Признак фрагментарного режима (от ЦБК)
1	Признак режима сжатия
2	Признак режима сэмплирования (10/8 бит)
3-5	Режим обработки
6-93	Массив левых границ кадра
94	Признак фрагментарного режима (от ЦБК)
95	Признак фрагментарного режима (от БС БАО)
96	Спецификатор ошибки длина кадра (длиннее/короче)
97	Флаг ошибки длины кадра
98-110	Номер первой строки в кадре, не совпадающей с форматом
111	Спецификатор ошибки длины первой строки в кадре, не совпадающей с форматом (длиннее/короче)
112	Флаг ошибки длины строки кадра (присутствует/отсутствует)
113	Флаг ошибки начала развертки кадра по отношению к КСИ
*/
	unsigned char mlev_gr6_7: 2;
	unsigned char p_sempl: 1;
	unsigned char Rezh: 3;
    unsigned char p_fr: 1;
	unsigned char p_szhat: 1;
	struct{
		unsigned char mlev_gr: 8;
		}
		Mlev_gr[10];
	unsigned char p_fr_bs: 1;
	unsigned char p_fr_cbk: 1;
	unsigned char mlev_gr92_93: 6;

	struct{
			//13
		unsigned char p_osh: 1;
		unsigned char f_osh: 1;
		unsigned char n_1_str_sb_1: 8;
		unsigned char n_1_str_sb_2: 5;
		unsigned char sp_osh_1_str: 1;
			//15
		unsigned char f_osh_dl: 1;
		unsigned char f_osh_razv: 1;
		}
		par_osh;
#endif
}
str_93_t;

typedef struct {
	par_BSI_t par_BSI[2];
	str_93_t str_93_s[3], str_93_u[3];
	short sb_93_s, sb_93_u;
	Mvos_t Mvos_s, Mvos_u;
	Xszhat_t Xszhat_s, Xszhat_u;
	Par_vos_t Par_vos_s[Npol_max], Par_vos_u[Npol_max];
	unsigned char Psb_fr[size_Psb_fr];

}
out_vosst_k_t;

#ifndef _PAR_KADR
#define _PAR_KADR
typedef struct{
/* Размеры кадра по столбцам и строкам */
    int nx, ny;
    /* Число зон кадра по строкам и столбцам*/
    int Nzs, Nzo;
}
par_kadr_t;
#endif

#ifdef _SLI_OR_1x9
#define NUM_ID7 15
#else
#define NUM_ID7 9
#endif

#ifdef _UP2DATE_IK15
typedef struct {
int N;
int ID_0;
}par_ID_t;
#endif

typedef struct {
    int L1_str, P_str1, P_str2, S, B, Szbk, Bzbk, Sm_vix, Smbao, Bsi, Snach_zbk, Scon_zbk;
    int  Snach_vix, Scon_vix, Snach_bao, Scon_bao, Bnach_zbk, Bcon_zbk, Bnach_si, Bcon_si;
#ifndef _UP2DATE_IK15
    unsigned short ID1[2], ID2, ID3[5], ID4, ID5[42], ID6, ID7[NUM_ID7], ID8[13];
    int ID9[2], ID10[50];
    unsigned short ID11[10], ID12[8], ID13[3], ID14[15], ID15[2], ID16;
    unsigned short ID17, ID18, ID19, ID20[10], ID21[10], ID22[26];
    int ID23[8], ID24[73], ID25[74];
    int N[25];
#else
	par_ID_t par_ID[K_M];
#endif
}
par_IK15_t;
