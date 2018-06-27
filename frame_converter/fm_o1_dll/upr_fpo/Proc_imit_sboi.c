/*
 * СПО-БО, Моделирование искажений входной информации
 * $Revision: 1.0 $
 *
 */

#if defined _IMIT_SBOI || defined _IMIT_SBOI_F_IK15

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

typedef struct {
	short p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12;
}shk_pr_t; // Шкала признаков

typedef struct
{
	int nsb;
	int tip;
	int t_kdr;
	int p_random;
	double seed;
	double lambda;
	int i_n, d_k, k_sb, pl[10];
}
par_im_sb_t;

typedef struct
{
	par_im_sb_t par_im[Max_sboi];
}
im_sb_t;

shk_pr_t shk_p =
#include "shkala_pr_sboi.h"
;
im_sb_t Zad_im =
#include "par_sboi.h"
;

#include "Random/Random.c"

void Print_SBOI(int Nk, int Tip_inf, par_im_sb_t *par_im, char *s, pr_sboi_t *P_sboi);
void Print_X1_( short *X, int Nx, int Ny, int beg_ny, int Nk);

/* Последовательная по индексу i установка битовых признаков */
void
UST_PR_FRAG(unsigned char *p, int i, unsigned char z)
{
	if (i%8)
	*p = *p | (z << (i % 8));
	else
	*p = 0 | (z << (i % 8));
}

void
sboi_frag(short *X, int Num_frame, par_im_sb_t *par_im, unsigned char *P, int *n3) {
	int i, k;
	double ksi;

	if (par_im->p_random) {//случайный сбой
		for (i = 0; i < Num_frame; i++) {
			ksi = PseudoRandom();
			if (ksi <= par_im->lambda && ksi >= 0) {
				UST_PR_FRAG((P + i/8), i, 1);
				(*n3)++;
				if (X)
				memset(X + i * Num_pixs_frame_SUPK, 0, Num_pixs_frame_SUPK * sizeof(short));
			}
			else
			UST_PR_FRAG((P + i/8), i, 0);
		}
	}
	else {//фиксированный сбой
		for (k = 0, i = 0; i < Num_frame; i++) {
			if (i == par_im->pl[k] && i != 0 && k < 10) {
				UST_PR_FRAG((P + i/8), i, 1);
				(*n3)++;
				k++;
				if (X)
				memset(X + (i) * Num_pixs_frame_SUPK, 0, Num_pixs_frame_SUPK * sizeof(short));
			}
			else
			UST_PR_FRAG((P + i/8), i, 0);
		}

	}
}

void
sboi_stlb(short *X, int nx, int ny, par_im_sb_t *par_im, unsigned char *P, int *n3)
{
	int i, k;

	if (!par_im->p_random) { // фиксированный сбой
        k = par_im->pl[0];
        if (X)
            for (i = 0; i < ny; i++)
                X[i * nx + k] = 0;
	}
}

void
BSO_sboi_frag(char *frX, int i_frame, int sz_frame, unsigned char *P)
{
	if (P[i_frame / 8] >> (i_frame % 8) & 0x0001) {
		memset(frX, 0, sz_frame);
	}
}

void
BSO_sboi_CIK(unsigned int *CIK, int i_frame, int sz_frame, unsigned char *P)
{
	if (P[i_frame / 8] >> (i_frame % 8) & 0x0001) {
		*CIK = ~(*CIK);
	}
}

void sboi_kadra(int Nk, par_im_sb_t *par_im, unsigned char *P) {
	double ksi;
	int k;

	*P = 0;
	if (par_im->p_random) {
		ksi = PseudoRandom();
		if (ksi <= par_im->lambda && ksi >= 0)
		*P = 1;
	} else {
		if(par_im->tip == 2)
			*P = 1;
		else
			for (k = 0; k < 10; k++)
			if (Nk == par_im->pl[k]) {
				*P = 1;
				break;
			}
	}
}

int
sboi_sli_p(b2sli_t *b2sli, shk_pr_t *shk_p, par_im_sb_t *par_im)
{
	int i;
	int n = 0;
	double ksi;
	//сбой СЛИ

	if (b2sli->nz_p) {
		if (shk_p->p7 || shk_p->p8 ||shk_p->p9) {
			if (par_im->p_random) {
				for (i = 0; i < b2sli->nz_p; i++) {
					if (shk_p->p7) {
						ksi = PseudoRandom();
						if (ksi <= par_im->lambda && ksi >= 0) {
							memset(&b2sli->M_SLI_p[i].T_sev, 0, sizeof(T_sev_t));
							n = 1;
						}
					}
					if (shk_p->p8) {
						ksi = PseudoRandom();
						if (ksi <= par_im->lambda && ksi >= 0) {
							memset(&b2sli->M_SLI_p[i].Coor_KA, 0, sizeof(fcoor_t));
							n = n | 2;
						}
					}
					if (shk_p->p9) {
						ksi = PseudoRandom();
						if (ksi <= par_im->lambda && ksi >= 0) {
							memset(&b2sli->M_SLI_p[i].V_KA, 0, sizeof(fcoor_t));
							n = n | 4;
						}
					}
				}
			} else {//end random
				if (shk_p->p7) {
					i = par_im->pl[0];
					if (i != 0 && i <= b2sli->nz_p) {
						memset(&b2sli->M_SLI_p[i - 1].T_sev, 0, sizeof(T_sev_t));
						n = 1;
					}
				}
				if (shk_p->p8) {
					i = par_im->pl[2];
					if (i != 0 && i <= b2sli->nz_p) {
						memset(&b2sli->M_SLI_p[i - 1].Coor_KA, 0, sizeof(fcoor_t));
						n = n | 2;
					}
				}
				if (shk_p->p9) {
					i = par_im->pl[4];
					if (i != 0 && i <= b2sli->nz_p) {
						memset(&b2sli->M_SLI_p[i - 1].V_KA, 0, sizeof(fcoor_t));
						n = n | 4;
					}
				}
			}
		}
	}
	return(n);
}

int sboi_sli_or(b2sli_t *b2sli, shk_pr_t *shk_p, par_im_sb_t *par_im) {
	int i, j, k;
	int n = 0;
	double ksi;
	//сбой СЛИ_or
	if (b2sli->nz_or) {
		if (shk_p->p10 || shk_p->p11 ||shk_p->p12) {
			if (par_im->p_random) {
				for (i = 0; i < b2sli->nz_or; i++) {
					if (shk_p->p10) {
						ksi = PseudoRandom();
						if (ksi <= par_im->lambda && ksi >= 0) {
							memset(&b2sli->M_SLI_or[i].T_sev, 0, sizeof(T_sev_t));
							n = 1;
						}
					}
					for (k = 0; k < Npar_or; k++) {
						if (shk_p->p11) {
							ksi = PseudoRandom();
							if (ksi <= par_im->lambda && ksi >= 0) {
								memset(&b2sli->M_SLI_or[i].par_or[k].Omega_KA, 0, sizeof(fcoor_t));
								n =n | 2;
							}
						}
						if (shk_p->p12) {
							ksi = PseudoRandom();
							if (ksi <= par_im->lambda && ksi >= 0) {
								memset(&b2sli->M_SLI_or[i].par_or[k].M, 0, sizeof(float) * 9);
								n = n | 4;
							}
						}
					}
				}
			}//end random
			else {
				if (shk_p->p10) {
					i = par_im->pl[0];
					if (i != 0 && i <= b2sli->nz_or) {
						memset(&b2sli->M_SLI_or[i - 1].T_sev, 0, sizeof(T_sev_t));
						n = 1;
					}
				}
				if (shk_p->p11) {
					i = par_im->pl[2];
					k = par_im->pl[3];
					if (i != 0 && i <= b2sli->nz_or && k != 0 && k <= Npar_or) {//сбой одного элемента пачки
						memset(&b2sli->M_SLI_or[i - 1].par_or[k - 1].Omega_KA, 0, sizeof(fcoor_t));
						n = n | 2;
					}
					if (i != 0 && i <= b2sli->nz_or && k == 0)//сбой пачки
					for (j = 0; j < Npar_or; j++)
					memset(&b2sli->M_SLI_or[i - 1].par_or[j].Omega_KA, 0, sizeof(fcoor_t));
				}
				if (shk_p->p12) {
					i = par_im->pl[4];
					k = par_im->pl[5];
					if (i != 0 && i <= b2sli->nz_or && k != 0 && k <= Npar_or) {//сбой одного элемента пачки
						memset(&b2sli->M_SLI_or[i - 1].par_or[k - 1].M, 0, sizeof(float) * 9);
						n = n | 4;
					}
					if (i != 0 && i <= b2sli->nz_or && k == 0)//сбой пачки
					for (j = 0; j < Npar_or; j++)
					memset(&b2sli->M_SLI_or[i - 1].par_or[j].M, 0, sizeof(float) * 9);
				}
			}
		}
	}
	return(n);
}

int
Form_sb_0(int Nk, int Tip_inf, pr_sboi_t *P_sboi, short *X, par_im_sb_t *par_im, shk_pr_t *shk_p) {
	int n = 0;
	if (!P_sboi->p_bx_sboi[par_im->nsb - 1] && par_im->p_random) {
		SetSeed(par_im->seed);
		P_sboi->p_bx_sboi[par_im->nsb - 1] = 1;
	} else if (par_im->p_random)
        SetSeed(P_sboi->n_seed[par_im->nsb - 1]);

	P_sboi->P2 = 0;
	P_sboi->P4 = 0;

	if (par_im->tip == 1) { //устойчивый сбой
		if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->d_k) {
			if (Tip_inf == SPK_TINF && par_im->t_kdr == SPK_TINF && shk_p->p2)
			sboi_kadra(Nk, par_im, &P_sboi->P2);
			if (Tip_inf == UPK_TINF && par_im->t_kdr == UPK_TINF && shk_p->p4)
			sboi_kadra(Nk, par_im, &P_sboi->P4);
			if (Tip_inf == FKP4_TINF && par_im->t_kdr == FKP4_TINF && shk_p->p4)
			sboi_kadra(Nk, par_im, &P_sboi->P4);
		}
	}
	if (par_im->tip == 2) { //одиночный сбой
		if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->k_sb * par_im->d_k && !((Nk - par_im->i_n)% par_im->d_k)) {
			if (Tip_inf == SPK_TINF && par_im->t_kdr == SPK_TINF && shk_p->p2)
			sboi_kadra(Nk, par_im, &P_sboi->P2);
			if (Tip_inf == UPK_TINF && par_im->t_kdr == UPK_TINF && shk_p->p4)
			sboi_kadra(Nk, par_im, &P_sboi->P4);
			if (Tip_inf == FKP4_TINF && par_im->t_kdr == FKP4_TINF && shk_p->p4)
			sboi_kadra(Nk, par_im, &P_sboi->P4);
		}
	}
	if (par_im->p_random)
        P_sboi->n_seed[par_im->nsb - 1] = GetSeed();
	if (P_sboi->P2 || P_sboi->P4)
        n = 1;
	return(n);
}

int
Form_sb_1(int Nk, int Tip_inf, pr_sboi_t *P_sboi, short *X, par_im_sb_t *par_im, shk_pr_t *shk_p)
{
	int n1, n3, n;
	n = 0;
	n1 = 0;
	n3 = 0;

	if (!P_sboi->p_bx_sboi[par_im->nsb - 1] && par_im->p_random) {
		SetSeed(par_im->seed);
		P_sboi->p_bx_sboi[par_im->nsb - 1] = 1;
	} else if (par_im->p_random)
        SetSeed(P_sboi->n_seed[par_im->nsb - 1]);

	memset(P_sboi->P1, 0, sizeof(char) * Num_frames_SPK/8);
	memset(P_sboi->P3, 0, sizeof(char) * Num_frames_UPK/8);

	if (par_im->tip == 1) { //устойчивый сбой
		if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->d_k) {
			if (Tip_inf == SPK_TINF && par_im->t_kdr == SPK_TINF && shk_p->p1)
			sboi_frag(X, Num_frames_SPK, par_im, P_sboi->P1, &n1);

			if (Tip_inf == UPK_TINF && par_im->t_kdr == UPK_TINF && shk_p->p3)
			sboi_frag(X, Num_frames_UPK, par_im, P_sboi->P3, &n3);

			if (Tip_inf == FKP4_TINF && par_im->t_kdr == FKP4_TINF && shk_p->p3)
			sboi_frag(X, Num_frames_FKP4, par_im, P_sboi->P3, &n3);
		}

	}
	if (par_im->tip == 2) { //одиночный сбой
		if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->k_sb * par_im->d_k && !((Nk - par_im->i_n)% par_im->d_k)) {
			if (Tip_inf == SPK_TINF && par_im->t_kdr == SPK_TINF && shk_p->p1)
			sboi_frag(X, Num_frames_SPK, par_im, P_sboi->P1, &n1);

			if (Tip_inf == UPK_TINF && par_im->t_kdr == UPK_TINF && shk_p->p3)
			sboi_frag(X, Num_frames_UPK, par_im, P_sboi->P3, &n3);

			if (Tip_inf == FKP4_TINF && par_im->t_kdr == FKP4_TINF && shk_p->p3)
			sboi_frag(X, Num_frames_FKP4, par_im, P_sboi->P3, &n3);
		}
	}
	if (par_im->p_random)
        P_sboi->n_seed[par_im->nsb - 1] = GetSeed();

	if (n1) n = n1;
	if (n3) n = n3;
	return(n);
}

int
Form_sb_1_stlb(int Nk, int Tip_inf, pr_sboi_t *P_sboi, short *X, par_im_sb_t *par_im, shk_pr_t *shk_p)
{
	int n1, n3, n;
	n = 0;
	n1 = 0;
	n3 = 0;

	if (!P_sboi->p_bx_sboi[par_im->nsb - 1] && par_im->p_random) {
		SetSeed(par_im->seed);
		P_sboi->p_bx_sboi[par_im->nsb - 1] = 1;
	} else if (par_im->p_random)
        SetSeed(P_sboi->n_seed[par_im->nsb - 1]);

	if (par_im->tip == 1) { //устойчивый сбой
		if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->d_k) {
			if (Tip_inf == SPK_TINF && par_im->t_kdr == SPK_TINF)
			sboi_stlb(X, Nx_max, Ny_max, par_im, P_sboi->P1, &n1);

			if (Tip_inf == UPK_TINF && par_im->t_kdr == UPK_TINF)
			sboi_stlb(X, Nx_max, Ny_upk, par_im, P_sboi->P3, &n3);

			if (Tip_inf == FKP4_TINF && par_im->t_kdr == FKP4_TINF)
			sboi_stlb(X, Nx_max, Ny_upk, par_im, P_sboi->P3, &n3);
		}

	}
	if (par_im->tip == 2) { //одиночный сбой
		if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->k_sb * par_im->d_k && !((Nk - par_im->i_n)% par_im->d_k)) {
			if (Tip_inf == SPK_TINF && par_im->t_kdr == SPK_TINF)
			sboi_stlb(X, Nx_max, Ny_max, par_im, P_sboi->P1, &n1);

			if (Tip_inf == UPK_TINF && par_im->t_kdr == UPK_TINF)
			sboi_stlb(X, Nx_max, Ny_upk, par_im, P_sboi->P3, &n3);

			if (Tip_inf == FKP4_TINF && par_im->t_kdr == FKP4_TINF)
			sboi_stlb(X, Nx_max, Ny_upk, par_im, P_sboi->P3, &n3);
		}
	}
	if (par_im->p_random)
        P_sboi->n_seed[par_im->nsb - 1] = GetSeed();

	if (n1) n = n1;
	if (n3) n = n3;
	return(n);
}

int
Form_sb_2(int Nk, int Tip_inf, pr_sboi_t *P_sboi, b2sli_t *b2sli, par_im_sb_t *par_im, shk_pr_t *shk_p)
{
	int n = 0;
	if (!P_sboi->p_bx_sboi[par_im->nsb - 1] && par_im->p_random) {
		SetSeed(par_im->seed);
		P_sboi->p_bx_sboi[par_im->nsb - 1] = 1;
	} else if (par_im->p_random)
        SetSeed(P_sboi->n_seed[par_im->nsb - 1]);

	if ((par_im->tip == 1) && //устойчивый сбой
	        (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->d_k))
        n = sboi_sli_p(b2sli, shk_p, par_im);

	if ((par_im->tip == 2) && //одиночный сбой
	    (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->k_sb * par_im->d_k && 
            !((Nk - par_im->i_n)% par_im->d_k)))
        n = sboi_sli_p(b2sli, shk_p, par_im);

	if (par_im->p_random)
	P_sboi->n_seed[par_im->nsb - 1] = GetSeed();
	return(n);
}

int
Form_sb_3(int Nk, int Tip_inf, pr_sboi_t *P_sboi, b2sli_t *b2sli, par_im_sb_t *par_im, shk_pr_t *shk_p)
{
	int n = 0;
	if (!P_sboi->p_bx_sboi[par_im->nsb - 1] && par_im->p_random) {
		SetSeed(par_im->seed);
		P_sboi->p_bx_sboi[par_im->nsb - 1] = 1;
	}
	else
	if (par_im->p_random)
	SetSeed(P_sboi->n_seed[par_im->nsb - 1]);

	if (par_im->tip == 1) //устойчивый сбой
	if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->d_k)
	n = sboi_sli_or(b2sli, shk_p, par_im);

	if (par_im->tip == 2) //одиночный сбой
	if (par_im->i_n <= Nk && Nk < par_im->i_n + par_im->k_sb * par_im->d_k && !((Nk - par_im->i_n)% par_im->d_k))
	n = sboi_sli_or(b2sli, shk_p, par_im);

	if (par_im->p_random)
	P_sboi->n_seed[par_im->nsb - 1] = GetSeed();
	return(n);
}

void
Print_SBOI(int Nk, int Tip_inf, par_im_sb_t *par_im, char *s, pr_sboi_t *P_sboi)
{
	int i, k, m;
	unsigned char *P;
	FILE *f1;

	if ((f1 = fopen("Sboi.txt", "a+")) == NULL)
	return;
	fprintf(f1, "\n\nNk = %d\nИмитация сбоя Nsb = %d \t%s", Nk, par_im->nsb, s);
	fprintf(f1, "\nПараметры имитации:");

	if (par_im->nsb > 17 && par_im->nsb <= 25) {

		if (par_im->p_random) {
			fprintf(f1, "\nНач. значение датчика случ. чисел = %f",par_im->seed);
			fprintf(f1, "\nLambda - %f",par_im->lambda);
		}
		if (par_im->tip == 2) {
			fprintf(f1, "\nТип сбоя - одиночный");
			fprintf(f1, "\nНомер кадра начала имитации - %d",par_im->i_n);
			fprintf(f1, "\nШаг имитации в кадрах - %d",par_im->d_k);
			fprintf(f1, "\nКоличество одиночных сбоев - %d\n",par_im->k_sb);
		}
		else {
			fprintf(f1, "\nТип сбоя - устойчивый");
			fprintf(f1, "\nНомер кадра начала имитации - %d",par_im->i_n);
			fprintf(f1, "\nДлительность имитации в кадрах - %d",par_im->d_k);
		}
	}

	if (par_im->nsb == 19) {
		fprintf(f1, "\nСбитые фреймы: \n");
		m = (Tip_inf == SPK_TINF)? Num_frames_SPK: Num_frames_UPK;
		P = (Tip_inf == SPK_TINF)? P_sboi->P1: P_sboi->P3;

		for (k = 0, i = 0; i < m; i++)
		if (P[i / 8] >> (i % 8) & 0x0001) {
			fprintf(f1, " %d", i);
			if ((++k) % 16 == 15)
			fprintf(f1, "\n");
		}
		fprintf(f1, "\nВсего %d из %d\n", k, m);
	}

	fclose(f1);
}

void
UPR_imit_sb(int Nk , int Tip_inf, pr_sboi_t *P_sboi, short *X, b2sli_t *b2sli, int p_sli)
{
	int i, n, j, k;
	char s1[64] = "";
	int p;
	double dbl;
	char ch = 0;
	FILE *f1;
#define NEXT_SYM(sym) \
    do {\
        n = fscanf(f1, "%c", &ch); if (n <= 0) break;\
    }  while (ch != sym)
#define NEXT_LINE NEXT_SYM('\n')

	if (P_sboi->p_bx == 0) {
		f1 = fopen("Sboi.txt", "w");
		fprintf(f1, "\n%s\n","Документация сбоев"/*SD->kadr_name*/);
		fclose(f1);
		P_sboi->p_bx = 1;
		f1 = fopen("rab.txt", "w");
		fclose(f1);
		if ((f1 = fopen("shkala_pr_sboi.h", "r")) != NULL) {
			memset(&shk_p, 0, sizeof (shk_pr_t));
			NEXT_SYM('{');
			while (1) {
				k = 0;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p1 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p2 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p3 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p4 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p5 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p6 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p7 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p8 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p9 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p10 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p11 = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; shk_p.p12 = p; NEXT_LINE;
				break;
			}
			fclose(f1);
			if (k < 12) {
				f1 = fopen("Sboi.txt", "a+");
				fprintf(f1, "Error: %d flags of shkala_pr_sboi, should be 12\n", k);
				fclose(f1);
			}
		} /* */
		if ((f1 = fopen("par_sboi.h", "r")) != NULL) {
			memset(&Zad_im, 0, sizeof (im_sb_t));
			NEXT_SYM('{');
			for (i = 0; i < Max_sboi; i++) {
				k = 0;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im.par_im[i].nsb = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im.par_im[i].tip = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im.par_im[i].t_kdr = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im.par_im[i].p_random = p; NEXT_LINE;
				n = fscanf(f1, "%lf", &dbl); if (n == 0) break; k++; Zad_im.par_im[i].seed = dbl; NEXT_LINE;
				n = fscanf(f1, "%lf", &dbl); if (n == 0) break; k++; Zad_im.par_im[i].lambda = dbl; NEXT_LINE;

				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im.par_im[i].i_n = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im.par_im[i].d_k = p; NEXT_LINE;
				n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im.par_im[i].k_sb = p; NEXT_LINE;
				NEXT_SYM('{');
				for (j = 0; j < 10; j++) {
					n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im.par_im[i].pl[j] = p; NEXT_LINE;
				}
				NEXT_SYM('{');
			}
			fclose(f1);
			if (k < 9) {
				f1 = fopen("Sboi.txt", "a+");
				fprintf(f1, "Error: %d fields of par_sboi[%d], should be 9\n", k, i);
				fclose(f1);
			}
		} /* */
	}

	for (i = 0; i < Max_sboi; i++)
	switch (Zad_im.par_im[i].nsb) {

		case 18: // сбой кадра
		if (!p_sli)
		if (Form_sb_0(Nk, Tip_inf, P_sboi, X, &Zad_im.par_im[i], &shk_p)) {
			strcpy(s1,"сбой кадра");
			Print_SBOI(Nk, Tip_inf, &Zad_im.par_im[i], s1, P_sboi);
		}
		break;

		case 19: // сбой фреймов кадра
		if (!p_sli) {
			n = Form_sb_1(Nk, Tip_inf, P_sboi, X, &Zad_im.par_im[i], &shk_p);
			if (n) {
				(void) snprintf(s1, 48, "сбой фреймов кадра\nИнтенсивность = %d", n);
				Print_SBOI(Nk, Tip_inf, &Zad_im.par_im[i], s1, P_sboi);
			}
		}
		break;

		case 20: // сбой СЛИ M_SLI_p
		if (p_sli) {
			n = Form_sb_2(Nk, Tip_inf, P_sboi, b2sli, &Zad_im.par_im[i], &shk_p);
			if (n) {
				strcpy(s1,"сбой СЛИ_p");
				if (n & 0x0001)
				strcat(s1,", T_sev");
				if (n & 0x0002)
				strcat(s1,", Coor_KA");
				if (n & 0x0004)
				strcat(s1,", V_KA");
				Print_SBOI(Nk, Tip_inf, &Zad_im.par_im[i], s1, P_sboi);
			}
		}
		break;

		case 21: // сбой СЛИ M_SLI_or
		if (p_sli) {
			n = Form_sb_3(Nk, Tip_inf, P_sboi, b2sli, &Zad_im.par_im[i], &shk_p);
			if (n) {
				strcpy(s1,"сбой СЛИ_or");
				if (n & 0x0001)
				strcat(s1,", T_sev");
				if (n & 0x0002)
				strcat(s1,", Omega_KA");
				if (n & 0x0004)
				strcat(s1,", M");
				Print_SBOI(Nk, Tip_inf, &Zad_im.par_im[i], s1, P_sboi);
			}
		}
		break;

		case 22: // сбой столбца для проверки ФК1
		if (!p_sli) {
			n = Form_sb_1_stlb(Nk, Tip_inf, P_sboi, X, &Zad_im.par_im[i], &shk_p);
			if (n) {
				(void) snprintf(s1, 64, "сбой столбца для проверки ФК1\nИнтенсивность = %d", n);
				Print_SBOI(Nk, Tip_inf, &Zad_im.par_im[i], s1, P_sboi);
			}
		}
		break;
	}
}
#endif
