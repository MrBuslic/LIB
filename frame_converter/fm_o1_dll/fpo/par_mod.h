/*
 * СПО-БО, Заголовочный файл Par_mod.h
 * $Revision: 1.23 $
 *
 */

#ifndef Par_modH
#define Par_modH
#include "structs.h"

#define Nobl_x_max 32
#define Nobl_y_max 28

#define Ntr_jv_z_et_max 12
#define Ntr_jv_et_max 100

// #define Notm_jv_max 100

#define K2_max 60
#define dct_max 256

#ifndef _BAO_PI2
#define N_def_max 11216
#else
#define N_def_max 53
#endif\

#define Vs 9
#define N_G_max (Ny_max / 2)

#ifdef _RASTR
/* Виды контроля сдвига растра */
#define GRUB_RASTR 1 /* "Грубая" оценка */
#define TO4N_RASTR 2 /* "Точная" оценка */
#define TO4N_RASTR_PD 3 /* "Точная" оценка для PD */
#define MAX_Nd1 80
//#define MAX_Nd2
#define H0AMPL 7
#endif

typedef struct
{
    int Qt, Pnp[Nf][Np][Kn];
    struct
    {
        int U, V;
    }
    S_uv;
    struct
    {
        int umin, umax;
    }
    Nu_f[Kn];
    struct
    {
        int vmin, vmax;
    }
    Nv_f[Kn];
    int Suv[3][9], Nzd,
#ifdef _BAO_PI2
        Ck[Kn],
#endif
        X0, Nzk, Zstr, Zots, Nt;
    double sigma, E;
    /* Признак, положение и размеры выделенной области обработки */
    int p_fr, sm_str, sm_ots, n_str, n_ots;
    int Ns;
    double C, h1, p1, c1;
    int hmax;
    int vmins, vmaxs;
    int X0zv;
    int Npor1, Npor2, Npor3;


#ifdef _RASTR
	int d_i1, d_j1, d_i2, d_j2, d_i3, d_j3, d_i, d_j;
	int	h_1, h_2, h_s;
	double h_di, h_dj;
#endif
	short P_d;
	short Nbad_fr;
	short Ndef_min[10];
	float kr1, kr2, krb, kR, kr, hr;
#ifdef _PKOOI_O2
    /* Параметры линейной фильтрации ФКП4 (канал ДНО) */
	int Plp[Nf][Np];
	int dx, dy;
	int hf, Z1r, Z1c, N1zr, N1zc;
	double k_s, e, e1;
	int Nnom, Nmin, h0, h_mx, dh, smin;
	double Dm_min, Dn_min;
	int Ndn, Ndl, Ntn, Ntl;
    int Ul, Vl;
    int uminl, umaxl;
    int vminl, vmaxl;
    int Suvl[9], Nzdl;
	double El;
	int Pmk;
	int ha, dx_mjk;
#endif
}
par_po_t;

typedef struct
{
    int x, y;
}
koord;

typedef struct
{
    int Amin[8], Amax[8], A[8], Wend, W12per, W23per;
    float Wsopr[3], Wprop[3], Wzav[3];
	double n2, n3;
    koord dstr[3];
    koord dstr_12[3];
    koord dstr_per[3];
    double SigmA[8], MAf0[8], sigAf0[8], MAf1[8], sigAf1[8];
	int Nmin[3];
    double  Vmin[3], Vmax[3], Tmax[3], Rmin[3], LRmax[3];
    double alfa_min, beta_min, alfa_max, beta_max;
    double c01_min, c11_min;
	int Npr_max[3];
    double  h, z, za;
    double dTk, Tstr, Totsch, S[5];
    int Ncan_min, n_pix_max;
    double Wpad, tpad_max;
    double Nev_max, Nev_max_2;
    double C_NEVYAZKI;
    /* Априорные характеристики распределения сигнала по отсчетам и строкам */
    double SigmX, SigmY;
    /* Селекция первой ступени по динамике веса */
    double C1_MIN;
    /* Признак разбиения связанной отметки при наличии локальных максимумов */
    int LOC_MAX_U10;
    int Npix_drob;
    int Ncmin_loc;
	/* Учет сбоев */
	int Nsb_pdr_max, Nsb_max, Nsdv_max;
	int K_CELEPOD_1NBU;  /*5 Обратное к 0.2 */
	int K_CELEPOD_1BU;   /*2 Обратное к 0.5 */
    /* Отношение размеров пиксела по строке и столбцу */
    double Dxy;
	int Ndef_max[3];
	int N_def_pdr_max_vzm;
	int Ntr_max;
	int delta_x0;//отступ от угла фрагмента
#ifdef _NEW_JV
	int Nmin_jv;
	double dT_sis, dT_sis1, dT_sis2;
#endif
#ifdef _PKOOI_O2
    int h_s;
	double b0, b1, b2, k, epsilon;
#endif
}
par_to_t;

#define Daphm_Num 19

typedef struct
{
    double omegaz, zvt0, zvt1, SRVRPOLK[4], D,
    koefpol[6], daphm[Daphm_Num], RZ_SR, Remin,
    EXC, EPS4, kpr[9], SU,
    SL, EPS1, EPS2, EPS3, sigma, tap, dtMG;
}
par_op_t;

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

typedef struct
{
    par_kadr_t par_kadr;
    /* Размер поля зрения для крайних элементов центральных строки и столбца */
    double omega_x, omega_y; /* В градусах */
#ifndef _BAO_PI2
	double ftrub, sin_ftrub, cos_ftrub, di, dj, K3, K5, K03, K05, i0, j0, ux, uy, uz;
	double etta0, etta1, etta2, etta3, etta4, etta5, etta6, etta7;
    double RotXYZ[3][3];
    double RotXYZ_1[3][3];
#else
    double Alfa[Nzs_max][Nzo_max], Beta[Nzs_max][Nzo_max];
#endif
    double Tab[Nzs_max][Nzo_max];
#ifdef _BAO_PI2
    double d_alfa, d_beta, Nx_cen, Ny_cen;
#endif
    int i_0[Nzs_max], j_0[Nzo_max];
    double K2_pbl;
	int k_min;
    /* Размеры зоны по строкам и столбцам*/
    int Zstr, Zots;

#ifdef _PKOOI_O1
	int X0;
#endif

#ifdef _PKOOI_O2
	int m; //Исходное число расчетных точек на одной грани кадра (для XKO.OH.5.5)
	int mk; //Число строк в массиве Ipp равное числу расчетных точек на всех гранях кадра (для XKO.OH.5.5)
	int Nug[4]; //массив номеров угловых точек (для XKO.OH.5.5)
	double hz; //Высота обнаруживаемой цели при загоризонтном старте (для XKO.OH.5.5)
	int Ipp[16][2];// Массив Ipp[16x2]. Каждая строка состоит из двух чисел – номеров строки и номера столбца пикселей расчетных точек  границ кадра (для XKO.OH.5.5)
	int knp; //Количество зон информативной части кадра (для XKO.OH.5.6)

	double Tn[Vs];
#endif
	int D_x_JV;
	int D_y_JV;
	double Tstr, Totsch;
    /* параметры алгоритма расчета углов поворота зеркального блока УПК (XMO.OH.2.7.6) */
	double psiZ_max, psiZ_min, psiY_max, psiY_min;
#ifdef _RASTR
	int iRastr;
	float a1s, a2s, a3s, a4s, a5s, a6s, a7s, k1s, k2s, k3s, k4s; //параметры алгоритма компенсации искажения растра УПК и ШПК (XMO.OH.2.7.8.1 и XMO.OH.2.7.8.2)
#endif
}
par_com_t;

/* Параметры мишени трубки камеры БАО */
typedef struct
{
    /* Шкала зон кадра, полностью лежащих вне границ маски мишени */
    char Pzg[Nzs_max * Nzo_max];
    /* Маска мишени */
    int Pg[4];
    int Ig[4];
	short G1[N_G_max], G2[N_G_max], G3[N_G_max], G4[N_G_max];
	int h_k;
#ifdef _RASTR
    int Nd1_beg[MAX_BM_PO],  Nd1_end[MAX_BM_PO], Nd2_beg[MAX_BM_PO], Nd2_end[MAX_BM_PO];
    struct {
        float rj, ri;
        int rp;
    }
    D1[MAX_Nd1], D2[MAX_Nd2];
#endif
    /* Дефекты */
#ifdef _RASTR
    int N_def_beg[MAX_BM_PO], N_def_end[MAX_BM_PO];
#else
    int N_def;
#endif
	struct {
       short jmin, jmax, imin, imax;
    } M_def[N_def_max];
}
par_target_t;


#define getZstr_short(par_kadr) (par_kadr->ny - getZstr(par_kadr) * (par_kadr->Nzs - 1))

#ifndef _WITHOUT_PER

typedef struct
{
    int x_prior[Nobl_x_max], y_prior[Nobl_y_max],
    T_prior[Nobl_x_max][Nobl_y_max];
    double Cxshf, Cyshf;
    int Nobl_x, Nobl_y;
	double dt[3];
}
par_per_t;

#endif

typedef struct
{
    int Nka;             /* Ситемный номер КА */
    int both_cam;        /* Признак обработки видеосигналов с обеих камер */
    int p_vkl_po;        /* Признак выполнения первичной обработки */
    int nk1;             /* Номер первого кадра фильма ФЦО для обработки*/
    int num_kdrs;        /* Число кадров фильма ФЦО для обработки*/
    char last_path[PATH_FILM_LEN]; /* Путь к каталогу фильма */
    char last_path2[PATH_FILM_LEN]; /* Путь к каталогу фильма второй камеры */
    int p_dcim;          /* Признак подставки ЦИМИТ */
    char last_dcim[PATH_FILM_LEN]; /* Путь к каталогу данных подставок ЦИМИТ */
    char last_dcim2[PATH_FILM_LEN]; /* Путь к каталогу данных подставок ЦИМИТ второй камеры */
    int p_geo;           /* Признак отображения Земли */
}
gupr_t;

#ifdef _JV_OLD
typedef struct {
    double Q, H;
    int Notm;
    par_otm_JV_t par_otm_JV[Notm_jv_max];
}
par_et_JV_t;

typedef struct
{    double h1, h2, h,
            q1, q2, q;
     int p_d;
}
dct_t;

typedef struct {
    double c1, c2, gamma, Por, tau;
    int X0, Mak[8];
    double delta, delta_tau, delta_t,
           del_a, del_b;
    struct {
        int Net;
        par_et_JV_t par_et_JV[Ntr_jv_et_max];
    }
    RJV;
    struct {
        dct_t dct[dct_max];
        double  dt_hr, SU[2], d_ug;
    }
    obBaoJv;
}
par_JV_t;
#endif

//#define b_max 4	//размерность вектора высот
//#define m_max 3	//размерность вектора мощностей
#define cl_et_jv_max 256 //количество классов событий
#define et_jv_max 45 //максимальное число эталонов
#define Notm_et_jv_max 18 //максимальное число эталонов
#define Nob_max 23
#define nQ_max 10 //количество значений мощности , для которых расчитаны эталоны
#define nN_max 7 //максимальное количество высот

typedef struct {
		float h1, h2, h, q1, q2, q;
		int  p_d;
}par_cl_t;

typedef struct {
    float lbd, gamma_atm, h, H1m, dalfa, dbeta;
	int	X0;
	double	delta;
	int	z;
	int	Kt[et_jv_max];
	double Tjv[Notm_et_jv_max];
	double Qz[et_jv_max], Hz[et_jv_max];
	double Ijv[et_jv_max][Notm_et_jv_max];
	//for comb_BAO_V
	par_cl_t par_cl[cl_et_jv_max];
	double SU[2];

	int N;
	double SZ[10][3], SL[10][3], PZ[10][3], PL[10][3], TR[10][3];

	int Nob;
	double Bvx[2][Nob_max];//ватт-сигнальная характеристика - облученность и амплитуда в квантах

	int A[8];

	struct{
		int nH;
		double Q;
		double H[nN_max];
	}IQH[nQ_max];
#ifdef _NEW_JV
	float	Tzmax, // максимальная длительность траекторий от ЯВ
			tkt;	// предельное время конечной отметки траектории
#endif
}
par_JV_z_t;

#define NGC_IT0_Z2 100000

typedef struct {
    int Kg_max, Ng_av;
    int K1, K2, K12;
    int CAN_MIN;
    double Gamma[2], beta_f, MS[K2_max], m_c, sigma_c;
    int P0, P0_blag_t, P0_blag_kadr;
	int Ng_min, Ng_max, kb_min;
    int pds1, pds2;
    double Rdmax;
    double a1[3], b1[3], a2[3], b2[3];
    double delta[4];
    double eps_g;
    double d_tp;
    double d_tsg1;
    double d_tsg2;
    double it1_z1_h;
    double it1_h_z2;
    double it1_H_z2;
    double it2_z2;
    double it3_z2;
	double it4_z2;
    double Pcan[Kn];
}
par_ngc_t;

#define z_max 47   //Nror
#define p_max 26
#define k_p_max 67

typedef struct {
    int z, p;
    double SHmax[z_max], SHmin[p_max];
    int k[p_max];
    double DLmax[z_max][k_p_max], DLmin[p_max][k_p_max];
    int L[z_max], Cl[z_max], Tp[z_max];
    double delta_sh;
    double dt_apr, p_int;
    double R[z_max - p_max];
    double pk;
    int r, ROR[z_max];
}
par_gospr_t;

#define Nstr_max 50
#define Nstl_max 50

typedef struct {
   int Nstr, Nstl;
   double a[Nstl_max], b[Nstr_max];
   double alfa1, alfa_n, beta1, beta_m;
   double d_alfa, d_beta;
   int Co[Nstr_max][Nstl_max], Ds[Nstr_max][Nstl_max];
}
par_peres4et_t;

#ifdef _PKOOI_O2

#define z_max_OOI 100 //Nror
#define s_max 61 // Nror - krugi
#define q1_max 10
#define v_max 90 // максимальное количество вершин многоугольников

#define Nq_max 100
#define n_zap_table 11
#define nom3_4_max 5

typedef struct {
    int z, s, P, q, t, T, Q;
	struct {
		double sh, dl, r;
	}nom1[s_max];

	struct {
		int v;
		MPOINT nom2_1[v_max];
	}nom2[(z_max_OOI - s_max)];

	struct {
		int nom_q, Nq, n_sm, M1q[Nq_max], M2q[Nq_max];
	}A[q1_max];

    int Z[z_max_OOI], L[z_max_OOI], Cl[z_max_OOI], Tp[z_max_OOI];
	//************************************************************************Женя
	struct {  //для круга 34
		double sh, dl, r;
	}nom3[s_max];

	struct {  //для многоугольников 5 и 12
		int v;
		MPOINT nom2_1[v_max];
	}nom4[nom3_4_max];

	struct {
		int Pnom; //1, 2, 3 (nom1, nom2, nom3)
		int Pr_kr; //1 - круг, 0 - многоугольник
		int index; //индекс переписи
		int kol; //сколько районов переписывать
	}table_ing[n_zap_table];
}
par_gospr_2_7_t;

typedef struct {
    double Notm_sovp;
    int Nzd, dstr_min;
}
par_contr_PO_t;

typedef struct {
    double dTc1, dTngc, dTc2n, dTc2ob, da0, db0, alfa1, beta1, alfa2, beta2,
        alfann, alfanv, Csovc1, Csovc2;
    int dH;
}
par_contr_TR_t;

typedef struct {
    double Crst, Cae, Cbe, Cee, Ctobn, Cazst,
           Cdazst, Cn_n, Cn_v, Ctm;
    int Nbuf, Nobmx;
}
par_contr_OP_t;

typedef struct {
    int Nbazk, Nk_p_max, Nom_Mpoc0, Nzel_max, Nom_Mpoc0_jv;
}
par_comb_IN_t;

typedef struct {
	double h1ap, aemax0, bemax0, su1, su2, sh0, etm,
		   sk0, h1max, uzenmax, dazmax, sua, sua_fkp4, p;
	double t1tip0, ets0, etsmin, etsmax, kdrez;
	int ntip, Ntips[6];
	double Mhnom[6][6], Mr[6][6], T1stup[6], KHmin[6], KHnom0[6], KHmax[6];
	double KR[6];
	int Tcmin;
}
par_op_XKO_26_t;

#endif

#ifdef _PKOOI_O3
//структура параметров объединения
typedef struct
{
	int T_id; //время для идентификации

	/*параметры 1_5 и 1_7*/
	double k, kalf, exc, Vkmin, Vkmax, hdelta, Dnev, Anev, Bnev;
	int sigl, sigp, lporog, rgmin, rgmax, sigm, dvii;
	int sigapr[3], Hab[3];

	/*параметры 1_6*/
	int N;
	double shag, fimax, fimin, lamax[72][3], lamin[72][3];

	/*параметры 1_1*/
	double porgeo_1_1, psid_1_1, psnot_1_1, pe, kaz, knz,  eT_1_1;
	int saz0;

	/*параметры 1_2*/
	double cmin, IKap[2][2];

	/*параметры 1_3*/
	double suh, suu, subaoh, subaou, suV, subaoV, srk, LT[6], KD[6], NZ[3], tvmin, On33[3][3], On22[2][2];
	int tsnv, sap, sapV, pall, rzt, etpr, pdop, etpr_idwiz;

	/*параметры 1_9*/
	int k_sko;
	double porgeo_1_9, psnot_1_9, eT_1_9;
	int C1, C2, C3, K1, K2;
}par_ob_IUN_t;
#endif

typedef struct {
	int A[7], K_sb_v, Kbl;
}
par_dost_t;

typedef struct {
	double C1, C2, C3, C4, C5;
}
par_sli_t;

/* Настраиваемые параметры обработки */
typedef struct
{
	short x, y;
} upd_koord_t;

typedef struct
{
	float K2_pbl;
	float c1, h1, p1, C;
	float  h_di, h_dj;
	short Ns, Npor1, Npor2, Npor3;
	short d_i, d_j;
	short d_i1, d_j1, d_i2, d_j2, h_1, h_2;
	short hmax, h_s, k_min;
	short P_d;
	short Nbad_fr;
	short Ndef_min[10];
	short iRastr;
	float kr1, kr2, krb, kR, kr, hr;
#ifdef _RASTR
	float a1s, a2s, a3s, a4s, a5s, a6s, a7s, k1s, k2s, k3s, k4s;
#endif
} upd_po_t;

typedef struct
{
	float z, c11_min, SigmX, SigmY, n2, n3, Tmax[3];
	float Wprop[3], Wzav[3], Wsopr[3];
	upd_koord_t dstr[3], dstr_12[3], dstr_per[3];
	short K_CELEPOD_1NBU, K_CELEPOD_1BU, Nsb_pdr_max, Nsb_max;
	short Nmin[3], Npr_max[3], Ncan_min, Ntr_max;
	float za, c01_min;
} upd_to_t;

typedef struct
{
	float Gamma[2];
	float it1_h_z2, it1_H_z2, it2_z2, it3_z2, it1_z1_h;
	float delta[4];
	short P0, P0_blag_t, P0_blag_kadr;
	short reserve;
} upd_ngc_t;

typedef struct
{
	float di, dj, i0, j0, ux, uy, uz;
	float psiZ_max, psiZ_min, psiY_max, psiY_min;
} upd_com_peres4et_t;

typedef struct
{
	float etta0, etta1, etta2, etta3, etta4, etta5, etta6, etta7;
} upd_com_upk_koef_t;

typedef struct
{
	float C1, C2, C3, C4, C5;
} upd_par_sli_t;

typedef struct
{
	float h, lbd, dalfa, dbeta;
} upd_par_JV_t;

typedef struct
{
	float H1n1, H1v1, H2n1, H2v1, H3n1, H3v1, H4n1, H4v1;
	short NS;
	short reserve[3];
} upd_par_fk_ur_sh_t;

typedef struct
{
	float pk;
	float R[z_max - p_max]; /* gospr */
} upd_par_gospr_t;

typedef struct
{
    // 1. Номер ВМ канала ШПК для траекторной обработки (ТО),
    unsigned short VMto: 2;

    // 3. Номер ВМ канала УПК для организации обмена по МКО с БС УФК
    unsigned short VMioUFK: 2;

    // 5. Признак задания покадровой реинициализации средств FC и HW БСО при сбоях обмена
    unsigned short reinitFCflag: 1;
    unsigned short reinitFCHWflag: 1;

    // 7. Признак контроля буфера кадра на ВМ ТО
    unsigned short VMtoCHKcdr: 1;

    // 8. Признак задания проверки контрольных сумм фреймов
    unsigned short checkCsum: 1;

    // 9. Признак задания реакции ВМ UFK УПК на сигнал НК без приема кадров
    unsigned short none_kadr_ioVMioUFK: 1;

    // 10. Признак задания ВМ ТО ждать завершения обмена по приему результатов обработки от ВМ ПО
    unsigned short wait_recv_so_to: 1;
    // 11. Признак задания ВМ ПО ждать завершения обмена по выдаче результатов обработки на ВМ ТО
    unsigned short wait_send_so_to: 1;

    // 12. Признак задания ВМ ПО ждать завершения обмена по приему управляющих данных от ВМ ТО
    unsigned short wait_recv_to_so: 1;
    // 13. Признак задания ВМ ТО ждать завершения обмена по выдаче управляющих данных на ВМ ПО
    unsigned short wait_send_to_so: 1;

    // 14. Признак задания ВМ УФК ждать завершения обмена по приему данных для УФК от ВМ ТО
    unsigned short wait_recv_to_ufk: 1;
    // 15. Признак задания ВМ ТО ждать завершения обмена по выдаче данных на ВМ УФК
    unsigned short wait_send_to_ufk: 1;

    // 16. Флаг запрета обменов, выполняемых "в воздух" (для экономии ОП)
    unsigned short noAir_io_flag: 1;

    unsigned short reserve: 10;

    // 27. Формировать тестовый массив для выдачи по MKOK
    unsigned short testMKOK: 1;

    // 28. /* Флаги трассировки и диагностики */
    unsigned short trace_flag: 1;
    unsigned short diagn_flag: 1;

    // 30. Использовать RS-422 для выдачи диагностики
    unsigned short flagUART: 1;

    // 31. Признак задания распределения полос кадра для ВМ ПО ШПК
    unsigned short SET_NUM_ZONE_Y0: 1;

    // 32. Признак задания распределения полос кадра для ВМ ПО УПК
    unsigned short SET_NUM_ZONE_Y1: 1;

    // Вариант распределения полос кадра для ВМ ПО ШПК и УПК
    unsigned short BM_NUM_ZONE_Y0_1[3]; // 3 + 3 байта

    // Контрольные времена временной диаграммы обмена so_to (в млс) для 3-х ВМ ПО
    // при обратном порядке приема от ВМ ПО на ВМ ТО (с/без расчета КСУМ фреймов)
    unsigned short VrDso_to_frCsum[3];
    unsigned short VrDso_to_none_frCsum[3];

    // Задержки при организации обменов результатами обработки и управляющими данными
    unsigned short dtSend_VrDso_to; /* Опережение организации выдачи (со знаком -) */
    unsigned short dtVrDso_to;       /* Задержка 2-ой части обмена */
    unsigned short dtRecv_VrDso_to; /* Доп. задержка приема */
    unsigned short dtSend_VrDso_to2;/* Сдвиг выдачи от ВМ ПО УПК (со знаком -) */
    unsigned short dtRecv_VrDto_so; /* Доп. задержка приема */

    // Шкала флагов диагностической печати покадровых результатов ТО
    unsigned fout_ctrl_gl;
} upd_par_UVP_t;

#ifdef _FK_BAO
#include "../FK/FK_BAO/FK_BAO_Nadzor.h"
#endif

#define par_IN_SZ 1984 // (32 * 31 * sizeof (short))

#ifndef _RASTR
#define par_IN_RSRV 584
#else
#define par_IN_RSRV 452
#endif

#define par_FK_BAO_SZ (122 + 110)
#define par_UVP_SZ 36

#ifdef _FK_BAO
typedef union
{
    FK_BAO_UVP_SHPK_NastrParStruType FK_BAO_UVP_NastrPar_S;
    FK_BAO_UVP_UPK_NastrParStruType FK_BAO_UVP_NastrPar_U;
} FK_BAO_UVP_NastrParStruType;
#else
#define FK_BAO_UVP_NastrParStruType void
#endif

typedef struct
{
	upd_po_t po_spk, po_upk, po_fkp4;
	upd_to_t to_spk, to_upk, to_fkp4;
	short SRVRPOLK[4];
	upd_ngc_t ngc;
	upd_par_sli_t par_sli;
	upd_par_JV_t par_JV;
	upd_par_gospr_t par_gospr;
	upd_par_fk_ur_sh_t par_fk_spk;
	upd_par_fk_ur_sh_t par_fk_upk;
	upd_com_peres4et_t com_spk, com_upk;
	upd_com_upk_koef_t com_upk_koef;
#ifdef _FK_BAO
    FK_BAO_UVP_SHPK_NastrParStruType FK_BAO_UVP_NastrPar_S;
    FK_BAO_UVP_UPK_NastrParStruType FK_BAO_UVP_NastrPar_U;
#else
    char FK_BAO_field[par_FK_BAO_SZ];
#endif
    upd_par_UVP_t par_UVP;
    unsigned char reserve[par_IN_RSRV];
	unsigned int Ks;
} par_IN_t;

#include "../fpo/par_fvi.h"

#ifndef _WITHOUT_FK
#include "../fpo/par_fk.h"
#endif

#ifndef _MultiCore
void UPR_PO(Desc_BM_PO_t *BM_data,
            short *Fon, short *X, short *X1, short *X2, short *Y, short *can,
            mtot_t *Mtot, Z_t *z, int *Tnp, int *b_f,
#ifdef _PKOOI_O2
			int *Tlp,
#endif
            par_po_t *Par_po, par_com_t *Par_com, par_target_t *Par_target,
            short *PD, char *Rab);
#else

#include "../uvp_bo/BO_OPSEG.h"

typedef void UPR_PO_proc(
	Desc_BM_PO_t *BM_data, par_po_t *Par_po, par_com_t *Par_com, par_target_t *Par_target,
	str_par_kdr *kadr_param, str_addr_kdr *addr_kdr, short *Tnp2, char *Rab2);

#ifdef _GLOB_DEF
UPR_PO_proc *UPR_PO = (UPR_PO_proc *) (fOPSEG(Proc_po) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_PO_proc *UPR_PO;
#endif
#endif

#endif /* _MultiCore */

typedef struct {
	par_po_t *po_spk_obj, *po_upk_obj, *po_fkp4_obj;
	par_to_t *to_spk_obj, *to_upk_obj, *to_fkp4_obj;
	par_com_t *com_spk_obj, *com_upk_obj, *com_fkp4_obj;
	par_target_t *target_spk_obj, *target_upk_obj;
	par_ngc_t *ngc_obj;
	par_op_t *op_obj;
	par_gospr_t *gospr_obj;
#ifdef _PKOOI_O2
	par_op_XKO_26_t *op_XKO_26_obj;
	par_gospr_2_7_t *gospr_2_7_obj;
#endif
#ifdef _PKOOI_O3
	par_ob_IUN_t *ob_IUN_obj;
#endif
	par_JV_z_t *jv_z_obj;
	par_dost_t *dost_obj;
	par_sli_t *sli_obj;
#ifndef _WITHOUT_PER
	par_per_t *per_obj;
#endif
#ifndef _WITHOUT_FK
	par_fk_t *fk_spk_obj, *fk_upk_obj, *fk_fkp4_obj;
#endif
} addrFPO_par_t;

typedef struct {
	par_po_t po_spk_obj, po_upk_obj, po_fkp4_obj;
	par_to_t to_spk_obj, to_upk_obj, to_fkp4_obj;
	par_com_t com_spk_obj, com_upk_obj, com_fkp4_obj;
	par_target_t target_spk_obj, target_upk_obj;
	par_ngc_t ngc_obj;
	par_op_t op_obj;
	par_gospr_t gospr_obj;
#ifdef _PKOOI_O2
	par_op_XKO_26_t par_op_XKO_26;
	par_gospr_2_7_t gospr_2_7_obj;
#endif
#ifdef _PKOOI_O3
	par_ob_IUN_t ob_IUN_obj;
#endif
	par_JV_z_t jv_z_obj;
	par_dost_t dost_obj;
	par_sli_t sli_obj;
#ifndef _WITHOUT_PER
	par_per_t per_obj;
#endif
#ifndef _WITHOUT_FK
	par_fk_t fk_spk_obj, fk_upk_obj, fk_fkp4_obj;
#endif
} FPO_par_t;

#ifdef _PKOOI_O2
typedef struct
{
	int p_form; 
	MRZ_t  MRZ;
	FPO_par_t FPO_par;
}
buf_par_ka_t;
#endif

void init_par_tip(
	int Tip_inf, addrFPO_par_t *FPO_par, par_com_t *Par_com, par_target_t *Par_target,
    par_to_t *Par_to, par_po_t *Par_po
#ifndef _WITHOUT_FK
    ,par_fk_t *Par_fk
#endif
    );

void init_par(
	int Tip_inf, addrFPO_par_t *FPO_par, par_com_t *Par_com, par_target_t *Par_target, par_to_t *Par_to, par_po_t *Par_po,
    par_op_t *Par_op, par_ngc_t *Par_ngc, par_gospr_t *Par_gospr,
#ifdef _PKOOI_O2
	par_op_XKO_26_t *Par_op_XKO_26, par_gospr_2_7_t *Par_gospr_2_7,
#endif
    par_JV_z_t *Par_jv_z, par_dost_t *Par_dost, par_sli_t *Par_sli
#ifndef _WITHOUT_FK
    ,par_fk_t *Par_fk
#endif
#ifndef _WITHOUT_PER
    ,par_per_t *Par_per
#endif
    );

typedef void FPO_par_init_proc(addrFPO_par_t *FPO_par);
#ifndef _MultiCore
FPO_par_init_proc FPO_par_init;
#else
#ifdef _GLOB_DEF
FPO_par_init_proc *FPO_par_init = (FPO_par_init_proc *) (fOPSEG(FPO_par) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern FPO_par_init_proc *FPO_par_init;
#endif
#endif
#endif /* _MultiCore */

typedef void par_jv_init_proc(par_JV_z_t **jv_z_obj);
#ifndef _MultiCore
par_jv_init_proc par_jv_init;
#else
#ifdef _GLOB_DEF
par_jv_init_proc *par_jv_init = (par_jv_init_proc *) (fOPSEG(Par_jv) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern par_jv_init_proc *par_jv_init;
#endif
#endif
#endif /* _MultiCore */

typedef void par_target_spk_init_proc(par_target_t **target_spk_obj);
#ifndef _MultiCore
par_target_spk_init_proc par_target_spk_init;
#else
#ifdef _GLOB_DEF
par_target_spk_init_proc *par_target_spk_init = (par_target_spk_init_proc *) (fOPSEG(Par_target_spk) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern par_target_spk_init_proc *par_target_spk_init;
#endif
#endif
#endif /* _MultiCore */

typedef void par_target_upk_init_proc(par_target_t **target_spk_obj);
#ifndef _MultiCore
par_target_upk_init_proc par_target_upk_init;
#else
#ifdef _GLOB_DEF
par_target_upk_init_proc *par_target_upk_init = (par_target_upk_init_proc *) (fOPSEG(Par_target_upk) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern par_target_upk_init_proc *par_target_upk_init;
#endif
#endif
#endif /* _MultiCore */

void allFPO_par_init(addrFPO_par_t *FPO_par);

#ifdef _FORM_IK15
void init_par_IK15_tip(int Tip_inf,
         par_BSI_t *Par_szhat);
void init_par_IK15(int Tip_inf,
         par_IK15_t *Par_IK15,
         par_BSI_t *Par_szhat);
#endif
#ifdef _FORM_IK8
typedef struct {
    int L_str, n_strok, Bsi, Bnach;
}
par_IK8_t;
void init_par_IK8(int Tip_inf, par_IK8_t *Par_IK8);
#endif

typedef void OPR_PAR_proc(
	sd_ob_t *SD_ob, par_op_t *Par_op, par_gospr_t *PAR_gospr,
    M_32_t *M32, buf_sli_t *BUF_SLI, Cat_B_t *CAT_B);
#ifndef _MultiCore
OPR_PAR_proc OPR_PAR;
#else
#ifdef _GLOB_DEF
OPR_PAR_proc *OPR_PAR = (OPR_PAR_proc *) (fOPSEG(Proc_op) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern OPR_PAR_proc *OPR_PAR;
#endif
#endif
#endif /* _MultiCore */

typedef
void UPR_TR_proc(sd_ob_t *SD_ob, sd_t *SD, par_to_t *Par_to, Cat_B_t *CAT_B, Cat_B_pix_t *CAT_B_pix,
            R1_t *extR1, H_t *H, Cat_tr_t *CAT_tr, Cat_tr_t *CAT_tr_spk,
			U10_t *U10, d_pr_t *D_pr, Q_per_t *Q_per,
            par_com_t *Par_com, par_com_t *Par_com_spk, par_target_t *Par_target,
            Mb_t *Mb, par_gospr_t *Par_gospr, KJV_t *KJV, par_JV_z_t *Par_JV,
#ifdef _PKOOI_O2
		    short *X, R1_t *extR1_l, H_t *H_l, U10_t *U10_l,
#endif
            buf_sli_t *BUF_SLI, buf_bao_v_t *BUF_BAO_V, char *Rab);
#ifndef _MultiCore
UPR_TR_proc UPR_TR;
#else
#ifdef _GLOB_DEF
UPR_TR_proc *UPR_TR = (UPR_TR_proc *) (fOPSEG(Proc_to) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_TR_proc *UPR_TR;
#endif
#endif
#endif /* _MultiCore */

#ifdef _FK_BAO

typedef
int FK_BAO_Nadzor_proc
		(
		FK_BAO_ParOtUVP_StruType	*UVP_StruPtr,
		char 						*MemPtr,
		char						*VP_CharPtr,
		unsigned short				*KadrShortPtr,
		unsigned char				*SbFrPtr,
		par_target_t				*MaskStruPtr,
		unsigned short				*UsrTemKadrPtr,
		void						*NastrPar
	);

#ifdef _MultiCore
#ifdef _GLOB_DEF
FK_BAO_Nadzor_proc *FK_BAO_Nadzor = (FK_BAO_Nadzor_proc *) (fOPSEG(FK_BAO) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern FK_BAO_Nadzor_proc *FK_BAO_Nadzor;
#endif
#endif
#endif /* _MultiCore */

void PrintRezFK_BAO(FK_BAO_ParOtUVP_StruType *FK_BAO_ParOtUVP);

void OK_FormRezFK_BAO_S(resFK_BAO_t *resFK_BAO,
    FK_BAO_ParOtUVP_StruType *FK_BAO_ParOtUVP_S);
void OK_FormRezFK_BAO_U(resFK_BAO_t *resFK_BAO,
    FK_BAO_ParOtUVP_StruType *FK_BAO_ParOtUVP_U);

#endif


#ifdef PR_STROB_EXP
void Prognos_strob(sd_t *SD, par_com_t *Par_com, par_to_t *Par_to,
				   Cat_tr_t *CAT_tr, Pr_strobs_t *Strobs);
#endif

typedef void UPR_SLI_proc(sd_ob_t *SD_ob, par_com_t *Par_com_spk,
    par_com_t *Par_com_upk, par_sli_t *Par_sli,
    b2sli_t *b2sli, buf_sli_t *BUF_SLI, Mb_t *Mb);

#ifndef _MultiCore
UPR_SLI_proc UPR_SLI;
#else
#ifdef _GLOB_DEF
UPR_SLI_proc *UPR_SLI = (UPR_SLI_proc *) (fOPSEG(Proc_sli) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_SLI_proc *UPR_SLI;
#endif
#endif
#endif /* _MultiCore */

#ifdef _BAO_PI2
void UPR_sr_sdv(sd_t *SD, par_com_t *Par_com, par_po_t *Par_po, buf_sli_t *BUF_SLI, Mb_t * Mb);
#else

typedef void UPR_sr_sdv_proc(
	sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, par_com_t *Par_com_fkp4,
    buf_sli_t *BUF_SLI, Mb_t * Mb);
#ifndef _MultiCore
UPR_sr_sdv_proc UPR_sr_sdv;
#else
#ifdef _GLOB_DEF
UPR_sr_sdv_proc *UPR_sr_sdv = (UPR_sr_sdv_proc *) (fOPSEG(Proc_sr_sd) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_sr_sdv_proc *UPR_sr_sdv;
#endif
#endif
#endif /* _MultiCore */

#endif

typedef void UPR_dost_proc(par_dost_t *Par_dost, M_32_t *M32, M_33_t *M33);
#ifndef _MultiCore
UPR_dost_proc UPR_dost;
#else
#ifdef _GLOB_DEF
UPR_dost_proc *UPR_dost = (UPR_dost_proc *) (fOPSEG(Proc_dost) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_dost_proc *UPR_dost;
#endif
#endif
#endif /* _MultiCore */

#ifndef _WITHOUT_FK

typedef void UPR_FK_proc(
	sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, par_fk_t *Par_fk,
    short *X, short *Y, char *rab_pole);
#ifndef _MultiCore
UPR_FK_proc UPR_FK;
#else
#ifdef _GLOB_DEF
UPR_FK_proc *UPR_FK = (UPR_FK_proc *) (fOPSEG(Proc_fk) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_FK_proc *UPR_FK;
#endif
#endif
#endif /* _MultiCore */

void Vxod_FK(Desc_BM_PO_t *BM_data, par_com_t *Par_com, short *Ttl, par_fk_t *Par_fk,
             short *X);
void fk_so_to_merge(int Num_BM, sd_ob_t *SD_ob, sd_t *SD, par_fk_t *Par_fk,
	buf_so_to_t **buf_so_to, short *X_f, short *Y_f);

#endif

#ifdef _IMIT_SBOI_IK
void
	Imit_sb0i_IK8_IK15(sd_ob_t *SD_ob, par_com_t *Par_com, M_32_t *M32, M_33_t *M33, R1_t *R1, R1_t *R1_2);
#endif

#ifndef _WITHOUT_FVI
typedef void UPR_FVI_proc(sd_ob_t *SD_ob, sd_t *SD0, sd_t *SD1, buf_sli_t *BUF_SLI,
    M_32_t *M32, M_33_t *M33, R1_t *R1, R1_t *R1_2,
    Nvi_t *Nvi1, Nvi_t *Nvi1g, Nvi_t *NviJv, M_VIX_t *M_VIX,
    BUF_BSnv_t *BUF_BSnv, BUF_BSnv_t *BUF_BSnvBRTK, char *Rab);

#ifndef _MultiCore
UPR_FVI_proc UPR_FVI;
#else
#ifdef _GLOB_DEF
UPR_FVI_proc *UPR_FVI = (UPR_FVI_proc *) (fOPSEG(Proc_fvi) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_FVI_proc *UPR_FVI;
#endif
#endif
#endif /* _MultiCore */
#endif

#ifdef _FORM_IK15
void nach_vosst(pasport_s_t *Pasp_s, char *s1);
void Save_ik(int Nk, unsigned char *X, int Nx, int Ny, char *save_dir, char *ext);
void UPR_szhat(sd_o1_t *SD1, par_kadr_t *par_kadr, par_kadr_t *par_kadr1, par_IK15_t *Par_IK15,
               par_BSI_t *Par_szhat,
               short *X, short *X1, unsigned char *kadr_IK15, char *Rab);

void F_IK15(sd_o1_t *SD1, par_com_t *Par_com, par_com_t *Par_com1,
    short *X, short *X1, b2sli_t *b2sli, par_IK15_t *Par_IK15, M_VIX_t *M_VIX,
    unsigned char *Buf_M_VIX, unsigned char *Mzbk, unsigned char *kadr_IK15,
    sis_bao_v_t *SIS_BAO_V, buf_upr_UPK_t *buf_upr_UPK, CBK_i10_t *cbk_i10, CBK_i18_t *cbk_i18, char *Rab);
void FormMRZ(int pk_ik15, MRZ_t *MRZ_obj, bufMRZ_t *bufMRZ, pasport_s_t *Pasp_s, FCOupr_t *FCOupr);
#endif
#ifdef _FORM_IK8
void F_IK8(sd_o1_t *SD1, par_IK8_t *Par_IK8, M_VIX_t *M_VIX, unsigned char *kadr_IK8);
#endif

#ifdef _PKOOI_O1
int IO_mrz(char *film_dir, MRZ_t *MRZ, int rd0_wr1);
void read_IK(int Nk, char *s1, char *s2, unsigned char *kadr_IK15, int k_size, int *stop);
void UPR_PKOOI_O1(bufMRZ_t *bufMRZ, sd_o1_t *SD1,short *X, short *X1,
    par_com_t *Par_com, par_po_t *Par_po, par_com_t *Par_com1, par_po_t *Par_po1,
    par_IK15_t *Par_IK15, unsigned char *kadr_IK15,
    par_IK8_t *Par_IK8, m_sli_orPi8_t *M_SLI_orPi8,
    bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3,
    buf_o1_obz_t *buf_o1_obz, buf_o1_kbo_t *buf_o1_kbo,
    buf_o1_ono_t *buf_o1_ono, buf_o1_dno_t *buf_o1_dno, 
#ifdef _PAR_KA_BD
	buf_par_ka_t *BUF_Par_KA,
#endif
	char *Rab);

void Form_Buf_ono(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, short *BufX_u,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_ono_t *buf_01_ono);
void Form_Buf_dno(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, int both_cam,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_dno_t *buf_o1_dno);
void Form_Buf_kbo(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, short *BufX_u, int flag_FKP4,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_kbo_t *buf_o1_kbo);
void Form_Buf_obz(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_obz_t *buf_o1_obz);
void Form_Buf_cim(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, short *BufX_u, buf_o1_cim_t *buf_o1_cim);
void Form_Buf_cik(sd_ob_t *SD_ob, M_VIX_t *M_VIX, b2sli_t *b2sli, sis_bao_v_t *SIS_BAO_V,
    short *BufX, short *BufX_u, int flag_FKP4, buf_o1_cim_t *buf_o1_cik);
void reForm_Buf_cik( M_VIX_t *M_VIX,
    short *BufX, short *BufX_u, buf_o1_cim_t *buf_o1_cik);
void Print_R1_ONO(R1_t *R1, int Nk, int tip);
#endif

typedef void UPR_ngc_proc(
	par_ngc_t *Par_ngc, par_com_t *Par_com, sd_ob_t *SD,
    buf_sli_t *BUF_SLI, M_32_t *M32,  U10_t *U10, K1M_t *K1M,
    Nisk_t *Nisk, Mb_t *Mb, char *Rab);
#ifndef _MultiCore
UPR_ngc_proc UPR_ngc;
#else
#ifdef _GLOB_DEF
UPR_ngc_proc *UPR_ngc = (UPR_ngc_proc *) (fOPSEG(Proc_ngc) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_ngc_proc *UPR_ngc;
#endif
#endif
#endif /* _MultiCore */

typedef void UPR_OP_ngc_proc(
	par_ngc_t *Par_ngc, par_op_t *Par_op,
    par_com_t *Par_com, par_gospr_t *PAR_gospr, Nisk_t *Nisk,
    buf_sli_t *BUF_SLI, sd_ob_t *SD, M_32_t *M32,
    BCO_t *BCO, K1M_t *K1M, Mb_t *Mb, char *Rab);
#ifndef _MultiCore
UPR_OP_ngc_proc UPR_OP_ngc;
#else
#ifdef _GLOB_DEF
UPR_OP_ngc_proc *UPR_OP_ngc = (UPR_OP_ngc_proc *) (fOPSEG(Proc_op_ngc) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_OP_ngc_proc *UPR_OP_ngc;
#endif
#endif
#endif /* _MultiCore */

typedef void UPR_JV_proc(sd_ob_t *SD, buf_sli_t *BUF_SLI, KJV_t *KJV,
    par_JV_z_t *Par_JV, par_op_t *Par_op, sis_bao_v_t *SIS_BAO_V,
    KJV_t *KJV_N, buf_bao_v_t *BUF_BAO_V, M_33_t *M33, char *Rab);
#ifndef _MultiCore
UPR_JV_proc UPR_JV;
#else
#ifdef _GLOB_DEF
UPR_JV_proc *UPR_JV = (UPR_JV_proc *) (fOPSEG(Proc_jv) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_JV_proc *UPR_JV;
#endif
#endif
#endif /* _MultiCore */

#ifndef _WITHOUT_PER
typedef void UPR_Q_per_proc(
	sd_ob_t *SD_ob, sd_t *SD, par_per_t *Par_per, par_com_t *Par_com,
	par_com_t *Par_com_0, par_to_t *Par_to,
    Cat_B_pix_t *CAT_B_pix, Cat_tr_t *CAT_tr, Cat_tr_t *CAT_tr_upk,
    Q_per_t *Q_per, K1M_t *K1M, char *Rab);
#ifndef _MultiCore
UPR_Q_per_proc UPR_Q_per;
#else
#ifdef _GLOB_DEF
UPR_Q_per_proc *UPR_Q_per = (UPR_Q_per_proc *) (fOPSEG(Proc_per) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_Q_per_proc *UPR_Q_per;
#endif
#endif
#endif /* _MultiCore */
#endif

void UPR_gospr(int pr, M_32_t *M32, par_gospr_t *PAR_gospr, par_op_t *Par_op);

typedef void UPR_id_proc(
	par_com_t *Par_com, par_com_t *Par_com_upk, sd_ob_t *SD_ob,
    Cat_Bprit_t *CAT_B_sh_n, Cat_Bprit_t *CAT_B_u_n,
    Cat_B_pix_t *CAT_B_sh, Cat_B_pix_t *CAT_B_u,
    Cat_B_t *CAT_B_sh_r, Cat_B_t *CAT_B_u_r,
    Cat_B_t *CAT_B_ob);
#ifndef _MultiCore
UPR_id_proc UPR_id;
#else
#ifdef _GLOB_DEF
UPR_id_proc *UPR_id = (UPR_id_proc *) (fOPSEG(Proc_id) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern UPR_id_proc *UPR_id;
#endif
#endif
#endif /* _MultiCore */

void Form_pr_UPK(sd_ob_t *SD_ob);
void OBR_inf_cbk(sd_ob_t *SD_ob, b2i01_t *b2i01);

#ifdef _PKOOI_O2

void Form_zna4_sob_obr_PKOOI(sd_ob_t *SD_ob, sd_t *SD, buf_sli_t *BUF_SLI, M_32_t *M32, M_33_t *M33);

void init_par_KBO(
         par_contr_PO_t *Par_contr_PO,
         par_contr_TR_t *Par_contr_TR,
         par_contr_OP_t *Par_contr_OP,
         par_comb_IN_t *Par_comb_IN);

void UPR_contr_PO(sd_o2_kbo_t *SD, par_contr_PO_t *Par_contr_PO,
             buf_o1_kbo_t *buf_o1_kbo, R1_t *BufR1s, R1_t *BufR1u,
             R1_t *R1s, R1_t *R1u);

void
UPR_contr_TR(sd_o2_kbo_t *SD, par_contr_TR_t *Par_contr_TR, par_contr_OP_t *Par_contr_OP,
    buf_o1_kbo_t *buf_o1_kbo, M_32_t *M32a, M_33_t *M33a);

void UPR_contr_OP(sd_o2_kbo_t *SD, par_contr_OP_t *Par_contr_OP, buf_o1_kbo_t *buf_o1_kbo,
             M_32_t *BufM32b, M_32_t *M32a);

void UPR_comb_IN0(sd_ob_t *SD2, par_comb_IN_t *Par_comb_IN,
			 M_32_t *M32os, M_32_t *M32b, M_33_t *M33os, M_33_t *M33b,
			 bz_t *BZ_os, bz_t *BZ_b, bz_t *BZ_jv_os, bz_t *BZ_jv_b,
			 M_32_t *M32_rez, M_33_t *M33_rez);

void XKO_OH_2_10(sd_ob_t *SD, par_op_XKO_26_t *Par_op_XKO_26,
		par_gospr_t *PAR_gospr, par_gospr_2_7_t *PAR_gospr_2_7, M_32_t *M32, buf_sli_t* BUF_SLI, Cat_B_t *CAT_B
#ifdef _OP_SPO
		 , par_op_t *Par_op
#endif
);
void Form_buf_baov(sis_bao_v_t *SIS_BAO_V, buf_bao_v_t *BUF_BAO_V/*, par_JV_z_t *Par_JV*/);

void FormBufSIS(int mode, double Tk, char *buf_o1_o2, sis_bao_v_t *SIS_BAO_V);

void Form_cat_otm_ot(U10_t *U10, otm_U10_t *otm_U10);
void Form_cat_otm4ngc(U10_t *U10, otm4ngc_U10_t *otm_U10);
void U10_from_otm4ngc(U10_t *U10, otm4ngc_U10_t *otm_U10);

void Form_Buf_ono_obz(int p_ru, sd_ob_t *SD, buf_ono_obz_t *buf_ono_obz, M_32_t *M32, M_33_t *M33, U10_t *U10, U10_t *U10_u,
    Cat_B_t *CAT_B,  Cat_B_t *upkCAT_B, Cat_B_pix_t *CAT_B_pix, Cat_B_pix_t *upkCAT_B_pix, buf_to_ot_t *buf_to_ot);

void Form_Buf_dno_obz(int p_ru, sd_ob_t *SD, buf_dno_obz_t *buf_dno_obz, U10_t *U10,
    Cat_B_t *upkCAT_B, Cat_B_pix_t *upkCAT_B_pix, buf_to_ot_t *buf_to_ot);

void UPR_ZAP_KONTR(sd_o2_t *SD2, M_ROR_t *M_ROR, M_VnT_ROR_t *M_VnTR,
    KontrROR_t *KontrROR, int *KROR, Mb_t *Mb);

void
UPR_PKOOI_O27(bufMRZ_t *bufMRZ, sd_ob_t *SD, ROR_data_t *ROR_data, buf_sli_t *BUF_SLI,
	par_sli_t *Par_sli, par_com_t *Par_com_shpk, par_com_t *Par_com_upk,
    par_op_XKO_26_t *Par_op_XKO_26, par_gospr_t *PAR_gospr, par_gospr_2_7_t *PAR_gospr_2_7,
	par_dost_t *Par_dost, par_comb_IN_t *Par_comb_IN, par_ngc_t *Par_ngc, par_op_t *Par_op,
	Cat_Bprit_t *CAT_B_sh_n, Cat_Bprit_t *CAT_B_u_n, Cat_B_t *CAT_B, U10_t *U10, BCO_t *BCO, K1M_t *K1M, Nisk_t *Nisk,
	b2_o1_obz_t *b2_o1_obz, b2_kbo_obz_t *b2_kbo_obz, b2_ono_obz_t *b2_ono_obz, b2_dno_obz_t *b2_dno_obz,
	Bvx_o1_t *Bvx_o1, Bvx_kbo_t *Bvx_kbo, Bvx_ono_t *Bvx_ono, Bvx_dno_t *Bvx_dno,
	buf_obz_onn_t *Buf_obz_onn, buf_otobrO27_t * buf_otobr27, buf_to_ot_t *Buf_to_ot,
	bz_t *BZ_os, bz_t *BZ_b, bz_t *BZ_jv_os, bz_t *BZ_jv_b, par_target_t *Par_target_spk,
	buf_CAT_B_dno_t *buf_CAT_B_dno,
#ifdef _PAR_KA_BD
	/*out*/buf_par_ka_t *BUF_Par_KA,
#endif
	char *Rab);

#endif

#ifdef _PKOOI_O3
void XKO_OPH_4(sd_o3_t *SD, Bnak_t *Bnak, Buf_napr_t *Buf_napr, Buf_syst_t *Buf_syst,
		  M32u_t *M32u, M33u_t *M33u, Nvi_t *Nvi2, Nvi_t *Nvi1, Nvi_t *Nvi1g, Nvi_t *NviJv,
		  buf_nvidKTM32_t *Buf_nvidKTM32, buf_nvidKTM33_t *Buf_nvidKTM33);

void UPR_dostO3(par_dost_t *Par_dost, M32u_t *M32, M33u_t *M33);

void RORN(Buf_napr_t BUF_napr[Napr_max], double Krat[Nror_max][Napr_max]);

void UPR_PKOOI_O3(sd_o3_t *SD3, bufMRZ_t *bufMRZ,
	Bnak_t *Bnak, Buf_napr_t *Buf_napr, Buf_syst_t *Buf_syst,
	Nvi_t *Nvi2, Nvi_t *Nvi1, Nvi_t *Nvi1g, Nvi_t *NviJv,
    M32u_t *M32u, M33u_t *M33u, All_zna4_sob_t *All_zna4_sob,
    par_dost_t *Par_dost, par_op_t *Par_op,
    par_gospr_2_7_t *PAR_gospr, par_ob_IUN_t *par_ob_IUN,
    buf_nvidKTM32_t *Buf_nvidKTM32, buf_nvidKTM33_t *Buf_nvidKTM33,
	BUF_OBZ_ONN_t *BUF_OBZ_ONN, msrr_o3_t *MCPP_O3, buf_otobrO3_t *buf_otobr3, 
	char *Rab);

#endif

void Form_str_Nk(sd_ob_t *SD);
void Form_R_file_fr(char *r1_dir, R1_t *R1, char *n_k);
void Form_R_file(par_po_t *Par_po, char *r1_dir, R1_t *R1, H_t *H,
    pr_sboi_to_t *P_sb_to, koef_reg_t *bij, char *n_k, int *stop);

void WriteKadrQ10_fr(Desc_BM_PO_t *PO_data, pasport_k_t *Pasp_k_so, char *s1, short *X, int i_fr);
void WriteKadrQ10(Desc_BM_PO_t *PO_data, pasport_k_t *Pasp_k_so, char *s1, short *X);
void ReadKadrQ10(sd_t *SD, char *s1,  char *s2, char *s2_0, short *X);

#ifndef _MultiCore
void Print_Buf_zna4_sob(int Nk, Buf_zna4_sob_t *Buf_zna4_sob, int p);
void Print_i18(CBK_i18_t *cbk_i18, int Nk, diagn_i18_t *diagn_i18, int p);
void Save2file(int Nk, char *s1, char *s2_0, char *buf, size_t sz);
_EXTERN_C void SaveKadrQ10(int Tip_inf, int Nk, pasport_k_t *Pasp_k_ext, char *s1, short *X);
void timeRead(sysTime_t *tb);
#ifdef __cplusplus
}
#endif
int findMyFrames(char *film_path, int find_pi8);
int CalcFCOattr(int *both_cam, char *film_path, char *film_path_2,
            struct _finddata_t s1_fileinfo[3],
            int *Tip_inf_2, char **s2, char **s2cam2, short* frame_type);
int CheckFCOfkp4(char *film_path, struct _finddata_t *s1_fileinfo2,
    char **s2cam2, int tinf_2, FCOupr_t *FCOupr);
int ReadPD_Q10(char *s1, int tinf, short *X, int Npixs);
int CHK_MK_DIR(char *dir_path, char *msg);
#else
int copy_cadr(int NUM_STRING, int SIZE_STRING_Z, short *addr_f,	short *addr_x);
#ifdef _OptCalcZoneFon
int CalcZoneFon(unsigned *ipX, unsigned *ipY,
	unsigned *ipFon2, unsigned *ipFon1,
	unsigned ind, unsigned lim_ind);
#else
int CalcZoneFon(unsigned *ipX, unsigned *ipY, unsigned *ipFon);
#endif
#endif

void InitFCOupr(int both_cam, int nk1, int numk4inp,
    char *film_path, int tinf_1, char *film_path_2, int tinf_2,
    char *sis_bao_v_path, FCOupr_t *FCOupr);

void nach_vosst_k(sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, par_com_t *Par_com_spk, int *stop, FCOupr_t *FCOupr, int ic,
             char *s1, char **s2_0, char *s_dc0, short *X,
#ifndef _MultiCore
             struct _finddata_t *s1_fileinfo2
#else
             void *s1_fileinfo2
#endif
             );

void proc_Tk(sd_ob_t *SD, double Tk);

void so_to_conv(double Tk, int Num_BM, int N_fr, par_po_t *Par_po, par_com_t *Par_com,
    buf_so_to_t **buf_so_to, R1_t *R1, H_t *H,
#ifdef _PKOOI_O2
	R1_t *R1_l, H_t *H_l,
#endif
#ifdef _RASTR
	koef_reg_t *bij,
	Dx_t *D3, par_target_t *Par_target,
#endif
	pr_sboi_to_t *pr_sboi_to);

void read_SLI(double Tk, double dTforward, b_pr_t *B_pr, b2sli_t *b2sli, b2i01_t *b2i01, FCOupr_t *FCOupr);
void write_SLI(char *s1, b2sli_t *b2sli, b2i01_t *b2i01, pasport_k_t *Pasp_k);
void read_SIS(double Tk, sis_bao_v_t *SIS_BAO_V, FCOupr_t *FCOupr);
void empty_SIS(char *s1);
void write_SIS(sis_bao_v_t *SIS_BAO_V, char *s1);

#ifndef _MultiCore
/* Моделирование входа от ЦБК */
void formCBK_i01(CBK_i01_t *_i01, CBK_i01_t *i01);
void formCBK_i02(_par_sis_v *par_sis_v, CBK_i02_t *i02);
void formCBK_i03(T_sev_t *T_sev, m_sli_sm_t *sli_sm, CBK_i03_t *i03);
void formCBK_i04(T_sev_t *T_sev, m_sli_p_t *sli_p, CBK_i04_t *i04);
void formCBK_i05(T_sev_t *T_sev, m_sli_p_t *sli_p, CBK_i05_t *i05);
void formCBK_i06(T_sev_t *T_sev, m_sli_or_t *sli_or, CBK_i06_t *i06);
void formCBK_i12(double t4sec, CBK_i12_t *i12);
#endif

void convCBK_i02(CBK_i02_t *i02, _par_sis_v *par_sis_v);
void convCBK_i03(CBK_i03_t *i03, m_sli_sm_t *sli_sm);
void convCBK_i04(CBK_i04_t *i04, m_sli_p_t *sli_p);
void convCBK_i05(CBK_i05_t *i05, m_sli_p_t *sli_p);
void convCBK_i06(CBK_i06_t *i06, m_sli_or_t *sli_or);

void Ctrl_nastr_par(sd_ob_t *SD_ob);

typedef void Set_nastr_par_so_proc(CBK_i10_t *cbk_i10,
    par_po_t *par_po_spk, par_po_t *par_po_upk, par_po_t *par_po_fkp4,
	par_com_t *par_com_spk, par_com_t *par_com_upk, par_com_t *par_com_fkp4);
#ifndef _MultiCore
Set_nastr_par_so_proc Set_nastr_par_so;
#else
#ifdef _GLOB_DEF
Set_nastr_par_so_proc *Set_nastr_par_so = (Set_nastr_par_so_proc *) (fOPSEG(Set_par_so) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern Set_nastr_par_so_proc *Set_nastr_par_so;
#endif
#endif
#endif /* _MultiCore */

typedef void Set_nastr_par_proc(CBK_i10_t *cbk_i10,
	par_to_t *par_to_spk, par_to_t *par_to_upk, par_to_t *par_to_fkp4,
    par_ngc_t *par_ngc, par_sli_t *par_sli, par_JV_z_t *par_JV,
	par_gospr_t *par_gospr,
#ifndef _WITHOUT_FK
    par_fk_t *par_fk_spk, par_fk_t *par_fk_upk,
#endif
    par_op_t *par_op);
#ifndef _MultiCore
Set_nastr_par_proc Set_nastr_par;
#else
#ifdef _GLOB_DEF
Set_nastr_par_proc *Set_nastr_par = (Set_nastr_par_proc *) (fOPSEG(Set_par) + OFF_FPM_Entry);
#else
#ifdef GLOB_DEF_FPM
extern Set_nastr_par_proc *Set_nastr_par;
#endif
#endif
#endif /* _MultiCore */

void Set_RotXYZ(
	par_com_t *par_com_spk, par_com_t *par_com_upk, par_com_t *par_com_fkp4);

#ifdef __cplusplus
extern "C" {
#endif
double kds2000(T_sev_t *T_sev);
void SKD2000(int Nsut, double tsut, T_sev_t *D);
int mod_Namb(int x, int y);
void Tsev2UTCp3(T_sev_t *T_sev, T_UTCp3_t *tUTCp3, int s_flag);
void UTCp3Tsev(T_UTCp3_t *tUTCp3, int s_flag, T_sev_t *T_sev);
double UTCp3DBL(T_UTCp3_t *tUTCp3);
void DBL2UTCp3(double Tdbl, T_UTCp3_t *UTCp3, int s_flag);
char *UTCp3str(T_UTCp3_t *UTCp3, char *Tstr);
void addUTCp3mls(T_UTCp3_t *UTCp3, int Tmls);

#ifndef _BAO_PI2
void XMO_OH_2732(par_com_t *Par_com, double az, double bet, double *i, double *j, int *pij);
void XMO_OH_2731(par_com_t *Par_com, double i, double j, double *az, double *bet, int *pazb);
void XMO_OH_2741(par_com_t *Par_com, double i, double j, double psi_Z, double psi_Y, double *az, double *bet, int *pazb);
void XMO_OH_2742(par_com_t *Par_com, double az, double bet, double psi_Z, double psi_Y, double *i, double *j, int *pij);
void XMO_OH_276(par_com_t *Par_com, double az, double bet, double *psi_Z, double *psi_Y, int *pru);
void prmshwiz(double R[3], double *r, double *az, double *bet);
#ifdef OLD_BAO_SLI01
unsigned
#endif
short Rad2Psi(double Rad);
double Psi2Rad(
#ifdef OLD_BAO_SLI01
    unsigned
#endif
    short Psi);
#endif

#ifdef __cplusplus
}
#endif

void Print_H(sd_t *SD, H_t *H, int Nzo, int Nzs);
void Print_sr_SDV(sd_t *SD, par_com_t *Par_com);
void Print_SDV_PO(Desc_BM_PO_t *BM_data, char *name_ext, par_com_t *Par_com);
void Print_H_PO(Desc_BM_PO_t *BM_data, int Nzo, char *name_ext);
void Print_R1_PO(Desc_BM_PO_t *BM_data, char *name_ext);
void Print_allU10(sd_t *SD, par_com_t *Par_com, U10_t *U10, int l_flag);
void Print_CAT_B_ml(sd_ob_t *SD_ob, sd_t *SD, Cat_B_t *CAT_B, Cat_B_pix_t *CAT_B_pix);
void Print_CAT_B_ml_ob(sd_ob_t *S_obD, Cat_B_t *CAT_B);
void Print_Mb(sd_ob_t *SD_ob, Mb_t *Mb, b2sli_t *b2sli);
void Print_Mb_new(sd_ob_t *SD_ob, Mb_t *Mb);
void print_Buf_sli_p(sd_ob_t *SD_ob, buf_sli_p_t *buf_sli_p);
void print_Buf_sli_or(sd_ob_t *SD_ob, buf_sli_or_t *buf_sli_or);
void Print_CAT_tr_KJV(sd_t *SD,  KJV_t *KJV);
void Print_BUF_JV(sd_ob_t *SD, BUF_JV_t *BUF_JV);
void Print_K1M(sd_t *SD, int Nrm, int K12, K1M_t *K1M);
void Print_Par(sd_ob_t *SD_ob, sd_t *SD, par_po_t *Par_po, par_to_t *Par_to,
    par_com_t *Par_com, par_ngc_t *Par_ngc, char *film_path, char *dcim_path);
void Print_i16(sd_ob_t *SD_ob, par_com_t *par_com_upk);
void Print_upr_UPK(int Nk, buf_upr_UPK_t *Buf_upr_UPK, int p);

void Form_buf_to_so(sd_ob_t *SD_ob, sd_t *SD, buf_to_so_t *buf_to_so, int NBM, Mb_t *Mb);
#ifndef _LOC_joinFon
void Fon2buf_to_so(buf_to_so_t *buf_to_so,
#ifndef _ZLIB_
    joinFon_t *topFon, joinFon_t *bottomFon);
#else
    z_joinFon_t *topFon, z_joinFon_t *bottomFon);
#endif
#endif

void Form_buf_to_ot(buf_to_ot_t *buf_to_ot, int both_cam, sd_ob_t *SD, int Tip_inf_s, int Tip_inf_u,
	U10_t *U10, U10_t *upkU10, Cat_tr_t *CAT_tr, Cat_tr_t *upkCAT_tr,
    Cat_B_t *Cat_B, Mb_t *Mb, M_32_t *M32, M_33_t *M33,
	d_pr_t *D_pr, double t_po, double t_tr);

void Save_ot_data(char *key_syms1, buf_to_ot_t *buf_to_ot);

/* Состав данных покадрового взаимодействия c АРМ отображения */
typedef struct
{
    int _num_cam;
    sd_t SD_2[2];
    U10_t U10_2[2];
    Cat_B_t Cat_B_2[2];
    Cat_tr_t CAT_tr_2[2];
    Mb_t Mb;
    M_32_t M32_2[2];
    M_33_t M33;
}
buf_gui_t;

#endif
