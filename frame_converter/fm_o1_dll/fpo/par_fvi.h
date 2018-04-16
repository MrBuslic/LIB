/*
 * СПО-БО, Заголовочный файл par_fvi.h
 * $Revision: 1.7 $
 *
 */

#define k10_3 1e03
#define k10_3_1 1e-03
#define k128 2*64
#define k128_1 128
#define krs01 180*60*60/(10*M_PI)
#define krs01_1 10*M_PI/(180*60*60)
#define k648 64800
#define k324 32400
#define km2 2
#define km2_1 0.5
#define krg10 180*10/M_PI
#define krg10_1 M_PI/(180*10)
#define K90 900
#define k180 1800
#define k10 10
#define k10_1 0.1
#define krs 180*60*60/M_PI
#define krs_1 M_PI/(180*60*60)
#define krs008 180*60*60/(0.08*M_PI)
#define krs008_1 0.08*M_PI/(180*60*60)
#define krs00036 180*60*60/(0.0036*M_PI)
#define krs00036_1 0.0036*M_PI/(180*60*60)
#define k65 65536
#define k40 500
#define k023 64
#define dHmr 5
//#define size_0 42

#define Nom_bs_max 2000
#define kp_100  100
#define kp_100_1  0.01
#define k4_6_1 2.5e-07
#define k4_6 4e6
#define kstv 8000

typedef struct
{
    int Nsut, tsut;
}
T_int_t;

typedef struct
{
    int Nsli_or, Nsli_p, Nsli_sm;
    struct
    {
        T_int_t Tor;
        float M1_p[9];
        unsigned int dM[NorIK8max-1][3];
		int Pori[NorIK8max], Pvost[NorIK8max], Psb_t, Psb_mu[NorIK8max];
    }
    par_or;
    struct
    {
        T_int_t Tp;
        fcoor_t Coor_KA_p, V_KA_p, sko_KA_p;
		int Pvost, P_ASN, Psb_t, Psb_r, Psb_v, Psb_sko;
    }
    par_KA[2];
	struct
	{
		T_int_t Tsm;
		fcoor_t Coor_S;
		int Pvost;
	}
	par_sm[2];

	par_UPK_t par_UPK;

}
Mp1_t;

typedef struct
{
    int Npr1, Npr2,	Nit1, Nit2,
		Nsum1, Nsum2, Nnvid1, Nnvid2;
}
Mp2_1_t;

typedef struct
{
    int Pvsoob, Psoob, Pf, Nom,
		Dlst, Shst,
		Ae, Be, Ee,
		Azst, dAzst, Tmin, Tmax;
    T_int_t Tobn;
    int Tsopr, Tsopr1, Tsopr2, Tsopr3,
		Pst, Nn, Nv,
		Kl, Pd, Gos, Tip;
    int Pcam, Pcam1;
    int A01, A11, A21, B01, B11, B21;
    int A02, A12, A22, B02, B12, B22;
    int Nst;
	int Pblag, Pvosst, Psb, Psb_priz, Psb_geo,
		Psb_tst, Psb_t, Psb_st, Psb_har_priz, 
		Psb_koef1, Psb_koef2, Psb_usl;
	int Nsbkdr, Nsbfr, NsbPO, NB_SLI;
}
Mp2_2_t;
      
typedef struct
{
    int Pvsoob, Psoob, Nom,
        Dlst, Shst,
        Ae, Be, Ee;
    struct {int Nsut, tsut_s, tsut_ds;
           }Tobn;
    int Tmax, Tnab, Pd,
        Pbao, Prk, Alfa, Beta,
		Pmin, Pmax, Hmin, Hmax;
    int Pcam, Pvosst, Psb, Pblag, Psb_priz,
		Psb_geo, Psb_t, Psb_har_priz, Psb_p,
		Psb_h, Psb_coor, Psb_usl;
}
Mp2_4_t;

typedef struct
{
    Res_fk_t Res_fk, Res_fk1;
}
Mp3_t;

#define BUF_BSnv_sz 4000

typedef struct
{
	int Nbyte_n, Nbyte_z;
	int Npr1_nv, Nit1_nv, Npr2_nv, Nit2_nv;
    int it1_lost_cnt, it2_lost_cnt, pr1_lost_cnt, pr2_lost_cnt;
	unsigned char M_BSnv[BUF_BSnv_sz];
}
BUF_BSnv_t;

typedef struct
{   int ZagR1u[3];
    unsigned int R1u[24381];
    
}
R1u_t;   /* R1 upk   */

typedef struct
{
    struct{int ZagR1f[3];
           unsigned int R1[3010+38];
           }R1f[8];
}
R1f_t;  /* R1 fkpch  */


#define Rab_FVI_len (sizeof (Mp1_t) +\
        sizeof (Mp2_1_t) + 2 * sizeof (Mp2_2_t) + 2 * sizeof (Mp3_t) +\
        N_M32_max * sizeof (Mp2_2_t) +\
        N_M33_max * sizeof (Mp2_4_t))

typedef struct
{
    T_int_t Tk;
    int Nk, Nsb, Nsb_bs1, Nsb_bs2, Nsb_or, Nsb_p,
        Sp_bs1[44], Sp_bs2[25], Sp_or[28], Sp_p[6], Sp_V[4];
}
bdop_contr_fvi_t;
