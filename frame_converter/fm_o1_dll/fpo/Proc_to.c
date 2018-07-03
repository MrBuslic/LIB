/*
 * СПО-БО, ПРА Траекторной обработки
 * $Revision: 1.43 $
 *
 */

//#define FPO_OUT_TSTAMP_UVP
//#define _EXP_1PIX

#include "structs.h"
#include "SD.h"
#include "par_mod.h"
#include "par_fk.h"

/*
 * Сокращение U10 до заданной области для отладки
 */
//#define DBG_CUT_U10

#ifdef DBG_CUT_U10
#define CUT_U10_X  4195
#define CUT_U10_Y  1705
#define CUT_U10_NX 20
#define CUT_U10_NY 10
#endif

#ifdef _TEST_TIME
	double Tm_in_DBL(struct tm Tm);
#endif

void Print_str_jv(sd_ob_t *SD_ob, sd_t *SD, to_str_jv_t *to_str_jv, int p);
void Print_CAT_K_obs(sd_t *SD, K_obs_t *K_obs);
void Print_CAT_K_str(sd_t *SD, K_str_t *K_str);
void Print_U10(sd_t *SD, U10_t *U10);
void Print_CAT_tr_ml(sd_ob_t *SD_ob, sd_t *SD, Cat_tr_t *CAT_tr, int beg_ind);
void Print_CAT_tr_short(sd_t *SD, Cat_tr_t *CAT_tr, int beg_ind);
int GetAmpl(int n, par_to_t *Par_to);
int GetNcan(double A, par_to_t *Par_to);
void Get_mn(par_com_t *Par_com, int x, int y, int *m, int *n);
void Calc_pbl(Mb_t *Mb, double K2_pbl, double alfa, double beta, int *pr_pbl);
int isign(int a);

void E_OBR_M_03_10(buf_sli_t *BUF_SLI,
                   double t, double *drka, double envka[3], double A[9]);
void linecross(double az, double ugm, double drvka, double e[3], double ma[9],
          double rsf, int *pr, double ef[3]);
void perxsdr(double x[3], double *sh, double *dl);
int median(sd_t *SD, Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv, int k);
int Selection(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv,
    par_com_t *Par_com, par_to_t *Par_to, KJV_t *KJV, par_JV_z_t *Par_JV,
    buf_bao_v_t *BUF_BAO_V, char *Rab);
#ifdef _RASTR
int XMO_OH_2_7_8_3 (par_target_t *Par_target, sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, int Nd2);
int XMO_OH_2_7_8_1 (int i, int j, double *C, par_com_t *Par_com, double *ik, double *jk);
#endif

#ifdef _MultiCore
/* Обертка вызова ПРА ТО для фиксации адреса процедуры при компиляции
 * за счет размещения ее тела в начале текста программного модуля.
 * Нужно для упрощения организации обращения к ней из программы УВП
 */
UPR_TR_proc UPR_TR;

void UPR_TR_entry(sd_ob_t *SD_ob, sd_t *SD, par_to_t *Par_to, Cat_B_t *CAT_B, Cat_B_pix_t *CAT_B_pix,
            R1_t *extR1, H_t *H, Cat_tr_t *CAT_tr, Cat_tr_t *CAT_tr_spk,
            U10_t *U10, d_pr_t *D_pr, Q_per_t *Q_per,
            par_com_t *Par_com, par_com_t *Par_com_spk, par_target_t *Par_target,
            Mb_t *Mb, par_gospr_t *Par_gospr, KJV_t *KJV, par_JV_z_t *Par_JV,
#ifdef _PKOOI_O2
		    short *X, R1_t *extR1_l, H_t *H_l, U10_t *U10_l,
#endif
            buf_sli_t *BUF_SLI, buf_bao_v_t *BUF_BAO_V, char *Rab)
{
	UPR_TR(SD_ob, SD, Par_to, CAT_B, CAT_B_pix,
	            extR1, H, CAT_tr, CAT_tr_spk,
				U10, D_pr, Q_per,
	            Par_com, Par_com_spk, Par_target, Mb, Par_gospr, KJV, Par_JV,
	#ifdef _PKOOI_O2
			    X, extR1_l, H_l, U10_l,
	#endif
	            BUF_SLI, BUF_BAO_V, Rab);
}
#endif

#ifdef _PKOOI_O2

int A_xy( int x,int y, par_com_t *Par_com, short *X)
{
    int V1, n, i, j;
    double Sn[Vs], A;
    int Nx_act, ampl;

    Nx_act = Par_com->par_kadr.nx;

    V1 = (Vs - 1)/2;

    for (n = 0; n < Vs; n++)
        Sn[n] = (X[y * Nx_act + x + n - V1] - Par_com->X0) / Par_com->Tn[n];

    for (i = 0; i < Vs; i++) {
        for (j = i + 1; j < Vs; j++) {
            if (Sn[j] < Sn[i]) {
                A = Sn[i]; Sn[i] = Sn[j]; Sn[j] = A;
            }
        }
    }
    ampl = DBL2INT(Sn[V1] + 0.5);

    if (ampl < 0) ampl = 0;
    if (ampl > Qn - 1) ampl = Qn - 1;
    return ampl;
}
#endif
#ifdef _PKOOI_O2
int Oc_ampl_l(int x0, int y0, par_to_t *Par_to, par_com_t *Par_com, short *X,
    int *x, int *y, int *n, int n_pix)
{
    int Ai1, Ai2, Aj1, Aj2, i;
    double A, A_max, Ri, Rj, Alg;

    A = 0;
    for (i = 0; i < n_pix; i++) {
        if (y[i] == y0 && x[i] == x0) {
            A = n[i]; break;
        }
    }

    if (A > 0) {
        Ai1 = INT_MAX;
        for (i = 0; i < n_pix; i++) {
            if (y[i] == y0 && x[i] == x0 - 1) {
                Ai1 = n[i]; break;
            }
        }
        if (Ai1 == INT_MAX)
            Ai1 = A_xy(x0 - 1, y0, Par_com, X);

        Ai2 = INT_MAX;
        for (i = 0; i < n_pix; i++) {
            if (y[i] == y0 && x[i] == x0 + 1) {
                Ai2 = n[i]; break;
            }
        }
        if (Ai2 == INT_MAX)
            Ai2 = A_xy(x0 + 1, y0, Par_com, X);

        A_max = max(Ai1,Ai2);
        A_max = max(A_max, Par_to->epsilon);
        Ri = A/A_max;

        Aj1 = INT_MAX;
        for (i = 0; i < n_pix; i++) {
            if (x[i] == x0 && y[i] == y0 - 1) {
                Aj1 = n[i]; break;
            }
        }
        if (Aj1 == INT_MAX)
            Aj1 = A_xy(x0, y0 - 1, Par_com, X);

        Aj2 = INT_MAX;
        for (i = 0; i < n_pix; i++) {
            if (x[i] == x0 && y[i] == y0 + 1) {
                Aj2 = n[i]; break;
            }
        }
        if (Aj2 == INT_MAX)
            Aj2 = A_xy(x0, y0 + 1, Par_com, X);

        A_max = max(Aj1,Aj2);
        A_max = max(A_max,Par_to->epsilon);
        Rj = A/A_max;

        if (Rj < Par_to->h_s) {
            Alg = Par_to->b0 + Par_to->b1 * log(Ri) + Par_to->b2 * log(Rj);
            A *= Alg;
        }
        else
            A *= Par_to->k;

        if (A < 0)
            A=0;
    }

    return DBL2INT(A);
}
#endif

void Polynom(double *a0, double *b0, double *a1, double *b1, double *a2, double *b2,
    double *ti,double diff_t, int n_n, int n, par_otm_jv_t *par_otm)
{
    double Sx, Sy, St, Sxt, Syt, St2, Sxt2, Syt2, St3, St4, ti2;
    int i;

#define poly0(Sx, Sxt, Sxt2, St, St2,  St3, St4, n) -(-Sx * St4 * St2 + Sx * (St3 * St3) +\
    St * St4 * Sxt - St * St3 * Sxt2 - St2 * St3 * Sxt + St2 * St2 * Sxt2)/ \
    (n * St4 * St2 - n * St3 * St3 - St2 * St2 * St2 +	2 * St3 * St2 * St - St4 * St * St)

#define poly1(Sx, Sxt, Sxt2, St, St2,  St3, St4, n) (n * St4 * Sxt - n * St3 * Sxt2 -\
    St2 * St2 * Sxt + St2 * St * Sxt2 - St4 * St * Sx + St3 * St2 * Sx)/\
    (n * St4 * St2 - n * St3 * St3 - St2 * St2 * St2 + 2 * St3 * St2 * St - St4 * St * St)

#define poly2(Sx, Sxt, Sxt2, St, St2,  St3, St4, n) -(n * St3 * Sxt - n * St2 * Sxt2 -\
    St3 * St * Sx - St2 * St * Sxt + Sxt2 * St * St + St2 * St2 * Sx)/\
    (n * St4 * St2 - n * St3 * St3 - St2 * St2 * St2 + 2 * St3 * St2 * St - St4 * St * St)

    Sx = 0; Sy = 0; St = 0; Sxt = 0; Syt = 0;
    St2 = 0; Sxt2 = 0; Syt2 = 0; St3 = 0; St4 = 0;

    for (i = n_n; i < n_n + n; i++) {
        Sx += par_otm[i].x;
        Sy += par_otm[i].y;
				*ti = par_otm[i].t - par_otm[n_n].t;//?????????

        St += (*ti);
        Sxt += par_otm[i].x * (*ti);
        Syt += par_otm[i].y * (*ti);
        ti2 = (*ti) * (*ti);
        St2 += ti2;
        Sxt2 += par_otm[i].x * ti2;
        Syt2 += par_otm[i].y * ti2;
        St3 +=  ti2 * (*ti);
        St4 +=  ti2 * ti2;
    }

    *a0 = poly0(Sx, Sxt, Sxt2, St, St2,  St3, St4, n);

    *a1 = poly1(Sx, Sxt, Sxt2, St, St2,  St3, St4, n);

    *a2 = poly2(Sx, Sxt, Sxt2, St, St2,  St3, St4, n);

    *b0 = poly0(Sy, Syt, Syt2, St, St2,  St3, St4, n);

    *b1 = poly1(Sy, Syt, Syt2, St, St2,  St3, St4, n);

    *b2 = poly2(Sy, Syt, Syt2, St, St2,  St3, St4, n);
}

void Con_ots(toR1_t *R1, K_obs_t *K_obs, K_str_t *K_str)
{
    int p_str, p_obs, i_obs = 0, i_str = 0, i_r, x, y;
    Par_str_t *par_str = K_str->par_str - 1;
    Par_obs_t *par_obs = K_obs->par_obs - 1;

    p_str = 0;
    p_obs = 0;

    /* Индекс 0 резервируется, чтобы не было противоречия с Apr = 0 */
    i_obs++;
    par_obs++;

    for (i_r = 0; i_r < R1->n_r; i_r++) {
        x = R1->pix[i_r].x;
        y = R1->pix[i_r].y;
        if (i_r > 0) {
            if (par_str->y_otm != y) {
                p_str = 0;
                p_obs = 0;
            } else {
                if ((par_obs->x1 + 1) != x)
                    p_obs = 0;
                else
                    par_obs->x1 = x;
                par_str->x_max = x;
            }
        }
        if (p_obs == 0) {
            if (!p_str) {
                if (i_str >= Ny_max) {
                    break;
                }
                i_str++;
                p_str = 1;
                par_str++;
                par_str->y_otm = y;
                par_str->x_min = par_str->x_max = x;
                par_str->i_obs_0 = i_obs;
            }
            par_str->i_obs_1 = i_obs;
            if (i_obs > Ntot)
                break;
            i_obs++;
            p_obs = 1;
            par_obs++;
            par_obs->i_pix = i_r;
            par_obs->x0 = par_obs->x1 = x;
            par_obs->nom = 0;
            par_obs->Apr = 0;
            par_obs->y = y;
        }
    }
    K_str->n_str = i_str;
    K_obs->n_obs = i_obs - 1;
}

void
Con_str(K_obs_t *K_obs, K_str_t *K_str, K_otm_t *K_otm)
{
    int i, i_otm, nom_tek, i_str1, i_v, i_n;
    int i_n_0, i_n_1;
    int i_v_nom, i_n_nom;
    int n_str = K_str->n_str, i_obs_1;
    Par_str_t *par_str = K_str->par_str, *par_str1;
    Par_obs_t *par_obs = K_obs->par_obs;
    Par_otm_t *par_otm = K_otm->par_otm;

    K_otm->n_otm = 0;
    if (n_str == 0)
        return ;

    i_otm = 0;
    nom_tek = 0;

    /* Обработка начальной строки */
    for (i_v = par_str[0].i_obs_0; i_v <= par_str[0].i_obs_1; i_v++) {
        i_otm = nom_tek;
        nom_tek++;
        K_otm->n_otm++;
        par_otm[i_otm].i_otm_0 = i_v;
        par_otm[i_otm].i_otm_1 = i_v;
        par_otm[i_otm].nom_otm = nom_tek;
        par_obs[i_v].nom = nom_tek;
    }

    /* Поиск касаний сегментов последовательных пар строк */
    par_str = K_str->par_str;
    for (i_str1 = 1, par_str1 = K_str->par_str + 1; i_str1 < n_str; i_str1++, par_str1++) {
        i_n_0 = par_str1->i_obs_0;
        i_n_1 = par_str1->i_obs_1;

        if ((par_str1->y_otm == par_str->y_otm + 1) &&
                MAC_P(par_str1->x_min, par_str1->x_max,
                      par_str->x_min - 1, par_str->x_max + 1)) {
            /* Строки смежные и диапазоны столбцов не разделены */

            /* Перебор сегментов верхней строки */
            i_obs_1 = par_str->i_obs_1;
            for (i_v = par_str->i_obs_0; i_v <= i_obs_1; i_v++) {
                i_v_nom = par_obs[i_v].nom;

                /* Сегмент уже связан? */
                if (par_otm[i_v_nom - 1].nom_otm < 0)
                    continue;

                i_otm = i_v_nom - 1;

                /* Перебор сегментов нижней строки */
                for (i_n = i_n_0; i_n <= i_n_1; i_n++) {
                    i_n_nom = par_obs[i_n].nom;

                    /* Сегмент уже в списке? */
                    if (i_n_nom == i_v_nom)
                        continue;

                    /* Верхний и нижний сегменты не разделены? */
                    if (MAC_P(par_obs[i_n].x0, par_obs[i_n].x1,
                              par_obs[i_v].x0 - 1, par_obs[i_v].x1 + 1)) {

                        if (i_n_nom) {
                            /* Сегмент в другом связанном списке? */
                            if (par_otm[i_n_nom - 1].nom_otm < 0)
                                continue;

                            /* Добавляем список нижнего сегмента к списку верхнего */
                            i = par_otm[i_n_nom - 1].i_otm_0;
                            while (i != 0) {
                                par_obs[i].nom = i_v_nom;
                                i = par_obs[i].Apr;
                            }
                            par_obs[par_otm[i_otm].i_otm_1].Apr =
                                par_otm[i_n_nom - 1].i_otm_0;
                            par_otm[i_otm].i_otm_1 =
                                par_otm[i_n_nom - 1].i_otm_1;
                            par_otm[i_n_nom - 1].nom_otm =
                                -par_otm[i_n_nom - 1].nom_otm;
                        } else {
                            /* Нижний сегмент добавляем в список верхнего */
                            par_obs[par_otm[i_otm].i_otm_1].Apr = i_n;
                            par_otm[i_otm].i_otm_1 = i_n;
                            par_obs[i_n].nom = i_v_nom;
                        }
                    }
                } /* по i_n */
            } /* по i_v */
        }

        /* Обработка не связанных сегменов текущей строки */
        for (i_n = i_n_0; i_n <= i_n_1; i_n++) {
            if (!par_obs[i_n].nom) {
                i_otm = nom_tek;
                nom_tek++;
                K_otm->n_otm++;
                par_otm[i_otm].i_otm_0 = i_n;
                par_otm[i_otm].i_otm_1 = i_n;
                par_otm[i_otm].nom_otm = nom_tek;
                par_obs[i_n].nom = nom_tek;
            }
        }
        par_str = par_str1;
    } /*по i_str1 */
}

#define C_X   2.7182818286
#define C_Y   2.7182818286
#define D_X   16
#define D_Y   8

static char M_DxDy[D_X][D_Y];

double CalcNevyazka(sd_ob_t *SD_ob, sd_t *SD, par_to_t *Par_to, toR1_t *R1, K_obs_t *K_obs,
             int i_otm_0, Par_Lb_t *Lb_i,
             double x0, double y0, double A0)
{
    int i_obs = i_otm_0, i_r;
    int Apr;
    int i, j;
    double Ex, Ey, Ai;
    double Si, Sn = 0;
    double SigmX2, SigmY2;

    if (Lb_i->Dx > D_X || Lb_i->Dy > D_Y) {
        return 1.0;
    }

    SigmX2 = (Par_to->SigmX * Par_to->SigmX);
    SigmY2 = (Par_to->SigmY * Par_to->SigmY);

    do {
        for (i_r = K_obs->par_obs[i_obs].i_pix;
            i_r <= K_obs->par_obs[i_obs].i_pix +
                (K_obs->par_obs[i_obs].x1 - K_obs->par_obs[i_obs].x0); i_r++) {

#ifdef _PKOOI_O2
			if (SD_ob->p_dno)
                Ai = R1->pix[i_r].n;
            else
#endif
                Ai = GetAmpl(R1->pix[i_r].n - 1, Par_to);
            Ex = R1->pix[i_r].x - x0;
            Ex *= Ex * 0.5 / SigmX2;
            Ex = exp(-Ex);
            Ey = R1->pix[i_r].y - y0;
            Ey *= Ey * 0.5 / SigmY2;
            Ey = exp(-Ey);
            Si = (Ai / A0 - Ex * Ey);
            Si *= Si;
            Sn += Si;
            i = R1->pix[i_r].x - Lb_i->x_min;
            j = R1->pix[i_r].y - Lb_i->y_min;
            M_DxDy[i][j] = 1;
        }
        Apr = K_obs->par_obs[i_obs].Apr;
        i_obs = K_obs->par_obs[i_obs].Apr;
    } while (Apr != 0);

    for (i = 0; i < Lb_i->Dx; i++)
        for (j = 0; j < Lb_i->Dy; j++) {
            if (M_DxDy[i][j]) {
                M_DxDy[i][j] = 0;
                continue;
            }
            Ex = (Lb_i->x_min + i) - x0;
            Ex *= Ex * 0.5 / SigmX2;
            Ex = exp(-Ex);
            Ey = (Lb_i->y_min + j) - y0;
            Ey *= Ey * 0.5 / SigmY2;
            Ey = exp(-Ey);
            Si = -Ex * Ey;
            Si *= Si;
            Sn += Si;
    }

    Sn /= Lb_i->n_pix;

    return Sn;
}

int Calc_x_y_n(sd_ob_t *SD_ob, sd_t *SD, par_to_t *Par_to, toR1_t *R1, K_obs_t *K_obs,
             int i_otm_0, int i_pix_max, Par_Lb_t *Lb_i)
{
    int i_obs = i_otm_0, i_r, i, i_pix_lim, d_pix;
    int r1x, r1y, r1x_max, r1y_max;
    int num_sosed = 0;
    double Am, Ax, Ay, A0;

    int i_x[3];
    int i_y[3];
    double x[4];
    double y[4];

    double Q_max = 0, Q_max_p = 0;
    int n_max = 0, n_max_p = 0;
    int i_pix_max2 = -1;
    int pr_sosed_max2 = 0;

#ifdef _PKOOI_O2
	if (SD_ob->p_dno)
	    Am = R1->pix[i_pix_max].n;
    else
#endif
        Am = GetAmpl(R1->pix[i_pix_max].n - 1, Par_to);

    r1x_max = R1->pix[i_pix_max].x;
    r1y_max = R1->pix[i_pix_max].y;
    for (i = 0; i < 3; i++) {
        i_x[i] = i_pix_max;
        i_y[i] = i_pix_max;
    }
    for (i = 0; i < 4; i++) {
        x[i] = r1x_max;
        y[i] = r1y_max;
    }

    do {
        d_pix = (K_obs->par_obs[i_obs].x1 - K_obs->par_obs[i_obs].x0) + 1;
        i_pix_lim = K_obs->par_obs[i_obs].i_pix + d_pix;
        for (i_r = K_obs->par_obs[i_obs].i_pix; i_r < i_pix_lim; i_r++) {

            /* Поиск максимума в оставшихся отметках */
            r1x = R1->pix[i_r].x;
            r1y = R1->pix[i_r].y;
            n_max = R1->pix[i_r].n;
            Q_max = R1->pix[i_r].Af;
            if (i_r != i_pix_max && n_max >= n_max_p) {
                if (n_max == n_max_p) {
                    if (Q_max > Q_max_p) {
                        i_pix_max2 = i_r;
                        Q_max_p = Q_max;
                        n_max_p = n_max;
                    }
                } else {
                    i_pix_max2 = i_r;
                    Q_max_p = Q_max;
                    n_max_p = n_max;
                }
            }
            if (r1y == r1y_max) {
                if (r1x == r1x_max - 1) {
                    num_sosed++;
                    i_x[1] = i_r;
                } else if (r1x == r1x_max + 1) {
                    num_sosed++;
                    i_x[2] = i_r;
                }
            }
            if (r1x == r1x_max) {
                if (r1y == r1y_max - 1) {
                    num_sosed++;
                    i_y[1] = i_r;
                } else if (r1y == r1y_max + 1) {
                    num_sosed++;
                    i_y[2] = i_r;
                }
            }
            if (abs(r1x - r1x_max) == 1 &&
                    abs(r1y - r1y_max) == 1)
                num_sosed++;
        }
        i_obs = K_obs->par_obs[i_obs].Apr;
    } while (i_obs != 0);

    /* Выбор второй точки по X */
    i_x[0] = i_x[1];
    if (i_x[1] != i_pix_max && i_x[2] != i_pix_max) {
        /* Есть две соседних отметки */
        if (R1->pix[i_x[2]].n > R1->pix[i_x[1]].n ||
            (R1->pix[i_x[2]].n == R1->pix[i_x[1]].n &&
                R1->pix[i_x[1]].Af > R1->pix[i_x[2]].Af))
            i_x[0] = i_x[2];
    } else if (i_x[1] == i_pix_max && i_x[2] != i_pix_max)
        i_x[0] = i_x[2];

    /* Выбор второй точки по Y */
    i_y[0] = i_y[1];
    if (i_y[1] != i_pix_max && i_y[2] != i_pix_max) {
        /* Есть две соседних отметки */
        if (R1->pix[i_y[2]].n > R1->pix[i_y[1]].n ||
            (R1->pix[i_y[2]].n == R1->pix[i_y[1]].n &&
                R1->pix[i_y[1]].Af > R1->pix[i_y[2]].Af))
            i_y[0] = i_y[2];
    } else if (i_y[1] == i_pix_max && i_y[2] != i_pix_max)
        i_y[0] = i_y[2];

    if (i_x[0] != i_pix_max) {
        if (R1->pix[i_x[0]].n == R1->pix[i_pix_max2].n)
            pr_sosed_max2 = 1;
#ifdef _PKOOI_O2
	    if (SD_ob->p_dno)
		    Ax = R1->pix[i_x[0]].n;
	    else
#endif
            Ax = GetAmpl(R1->pix[i_x[0]].n - 1, Par_to);
        if (Am < Ax * C_X)
            x[0] = (x[3] + R1->pix[i_x[0]].x) / 2.0 +
                log(Am / Ax) * Par_to->SigmX / (x[3] - R1->pix[i_x[0]].x);
    }

    if (i_y[0] != i_pix_max) {
        if (R1->pix[i_y[0]].n == R1->pix[i_pix_max2].n)
            pr_sosed_max2 = 1;
#ifdef _PKOOI_O2
	    if (SD_ob->p_dno)
		    Ay = R1->pix[i_y[0]].n;
	    else
#endif
            Ay = GetAmpl(R1->pix[i_y[0]].n - 1, Par_to);
        if (Am < Ay * C_Y)
            y[0] = (y[3] + R1->pix[i_y[0]].y) / 2.0 +
                log(Am / Ay) * Par_to->SigmY / (y[3] - R1->pix[i_y[0]].y);
    }

    A0 = Am * exp((x[3] - x[0]) * (x[3] - x[0]) / (2 * Par_to->SigmX * Par_to->SigmX)) *
        exp((y[3] - y[0]) * (y[3] - y[0]) / (2 * Par_to->SigmY * Par_to->SigmY));
    Lb_i->Nevyazka = CalcNevyazka(SD_ob, SD, Par_to, R1, K_obs,
        i_otm_0, Lb_i, x[0], y[0], A0);
    Lb_i->pr_celepod.porog_nevyazki = (Lb_i->Nevyazka > Par_to->C_NEVYAZKI);

    Lb_i->x = DBL2INT(x[3] + 0.5);
    Lb_i->y = DBL2INT(y[3] + 0.5);
#ifdef _PKOOI_O2
	if (!SD_ob->p_dno) {
#endif
        Lb_i->n = GetNcan(A0, Par_to);

        Lb_i->pr_celepod._2max = (Lb_i->n > 3 && i_pix_max2 != -1 && !pr_sosed_max2 &&
            R1->pix[i_pix_max2].x != R1->pix[i_pix_max].x &&
            R1->pix[i_pix_max2].y != R1->pix[i_pix_max].y);
#ifdef _PKOOI_O2
	} else {
	    Lb_i->n = DBL2INT(A0);

        Lb_i->pr_celepod._2max = (Lb_i->n > 19 && i_pix_max2 != -1 && !pr_sosed_max2 &&
            R1->pix[i_pix_max2].x != R1->pix[i_pix_max].x &&
            R1->pix[i_pix_max2].y != R1->pix[i_pix_max].y);
	}
#endif

    return num_sosed;
}

int Calc_nbu(sd_t *SD, par_com_t *Par_com, toR1_t *R1, K_obs_t *K_obs, int i_otm_0)
{
    int i_obs = i_otm_0, i_r, zm, zn, i_pix_lim, d_pix;
    int num_nbu = 0;

    do {
        d_pix = (K_obs->par_obs[i_obs].x1 - K_obs->par_obs[i_obs].x0) + 1;
        i_pix_lim = K_obs->par_obs[i_obs].i_pix + d_pix;
        for (i_r = K_obs->par_obs[i_obs].i_pix; i_r < i_pix_lim; i_r++) {
            Get_mn(Par_com, R1->pix[i_r].x, R1->pix[i_r].y, &zm, &zn);
            num_nbu += SD->NBU[zm][zn];
        }
        i_obs = K_obs->par_obs[i_obs].Apr;
    } while (i_obs != 0);
    return num_nbu;
}

/* Контроль локальных максимумов */

int poisk_xy(int x, int y, int *X, int *Y, int n_pix)
{
    int i,in;

    in = -1;
    for (i = 0; i < n_pix; i++)
        if (X[i] == x && Y[i] == y) {
            in = i;
            break;
        }
    return in;
}

int LabelCoord_Local(int *X, int *Y, int *Nc, double *Af, int Ncm_loc, int n_pix,
    int *Xlb, int *Ylb, int *Ncanlb, int *Npixlb, double *Alb)
{
    int i, k, m;
    int x, y, Ncan_max, Imax;
    int I[8];
    double Afmax;

    m = 0;
    for (i = 0; i < n_pix; i++) {
        x = X[i];
        y = Y[i];
        Ncan_max = Nc[i];
        Afmax = Af[i];
        Imax = i;

        I[0]=poisk_xy(x, y+1, X, Y, n_pix);
        I[1]=poisk_xy(x, y-1, X, Y, n_pix);
        I[2]=poisk_xy(x-1, y-1, X, Y, n_pix);
        I[3]=poisk_xy(x-1, y, X, Y, n_pix);
        I[4]=poisk_xy(x-1, y+1, X, Y, n_pix);
        I[5]=poisk_xy(x+1, y-1, X, Y, n_pix);
        I[6]=poisk_xy(x+1, y, X, Y, n_pix);
        I[7]=poisk_xy(x+1, y+1, X, Y, n_pix);

        for (k = 0; k < 8; k++) {
            if (I[k] >= 0) {
                if (Nc[I[k]] > Ncan_max) {
                    Imax = -1; break;
                } else if (Nc[I[k]] == Ncan_max) {
                    if (Af[I[k]] > Afmax) {
                        Imax  =-1; break;
                    }
                }
            }
        }

        if (Imax >= 0 && Nc[Imax] >= Ncm_loc) {
            Xlb[m]=X[Imax];
            Ylb[m]=Y[Imax];
            Ncanlb[m]=Nc[Imax];
            Alb[m]=Af[Imax];

            Npixlb[m]=1;
            m++;
        }
    }//for i
    return m;
}

void Case_lb(sd_ob_t *SD_ob, sd_t *SD, par_to_t *Par_to, par_com_t *Par_com,
             toR1_t *R1, K_obs_t *K_obs, K_otm_t *K_otm,
             U10_t *U10, P_U10_t *P_U10, H_t *H,
#ifdef _PKOOI_O2
             short *X,
#endif
             char *Rab)
{
    Par_Lb_t *Lb_i;
    int i, i_lb, r1x, r1y, r1n, x_min, x_max, y_min, y_max, y_mn, y_mx;
    int n_pix, i_otm, i_obs, i_r, i_pix_max, nom, i_pix_lim, d_pix;
    double Q_max, Q_max_p;
    int n_max, n_max_p;
    int i_p;
    int num_sosed = 0;
    int limDx, limDy;
    int zm, zn;
    double A0, Amin, prom;
	int can3, can4, can5, can6;
	int x_min1, x_max1, y_min1, y_max1;
    int pad0[8] = {0};
	hist_can_t hist_can;
    int pad1[8] = {0};
	int *Xlb, *Ylb, *Ncanlb, *Npixlb, *x, *y, *n;
	int nm, l, nom_m, delta = 0;
	double *a, *Alb;
    unsigned int Rab_len = 0;
#ifdef _RASTR
	double ik, jk;
#endif

    if (
#ifdef _PKOOI_O2
		SD_ob->p_dno ||
#endif
		Par_to->LOC_MAX_U10) {
        RABALLOC(a, double, Notm_r1_u10_max);
        RABALLOC(Alb, double, Notm_r1_u10_max);

        RABALLOC(Xlb, int, Notm_r1_u10_max);
        RABALLOC(Ylb, int, Notm_r1_u10_max);
        RABALLOC(Ncanlb, int, Notm_r1_u10_max);
        RABALLOC(Npixlb, int, Notm_r1_u10_max);
        RABALLOC(x, int, Notm_r1_u10_max);
        RABALLOC(y, int, Notm_r1_u10_max);
        RABALLOC(n, int, Notm_r1_u10_max);
        nom_m = 20000;
    }
#ifdef _PKOOI_O2
	if (SD_ob->p_dno) {
	    can3 = Par_to->A[2];
	    can4 = Par_to->A[3];
	    can5 = Par_to->A[4];
	    can6 = Par_to->A[5];
	} else {
#endif
        can3 = 3;
	    can4 = 4;
	    can5 = 5;
	    can6 = 6;
#if defined _PKOOI_O2
    }
#endif


#ifdef _RASTR
	if(Par_com->iRastr)
		delta = iRastr_delta_str;
#endif

    for (i = 0; i < Par_com->par_kadr.ny + 2 * delta; i++)
        P_U10->par_y[i].n_lby = 0;
    P_U10->N_y = Par_com->par_kadr.ny + 2 * delta;

#ifdef _PKOOI_O2
  if (!SD_ob->p_dno)
#endif
    for (i = 0; i <= Kn; i++) {
        U10->hist_can[i] = 0;
        U10->hist_can_1pix[i] = 0;
        U10->histDx_lt_Dy[i] = 0;
    }

    for (i = 0; i < Nzd_max; i++)
        U10->hist_n_pix[i] = 0;

    U10->num2npix_ne2x1 = 0;
    U10->num_max1sosed = 0;
    U10->num2max = 0;
    U10->num_ogrDxDy = 0;
    U10->num_porog_nevyazki = 0;
    U10->num_n_pix_n_can = 0;
    U10->num_z = 0;
    U10->num_celepod = 0;
    U10->num_otm_loc_max = 0;
    U10->num_loc_max = 0;

    memset(U10->z, 0, sizeof (U10->z));
    memset(U10->z_celepod, 0, sizeof (U10->z_celepod));

    i_lb = 0;
    Lb_i = U10->Lb;
    U10->n_lb = 0;

    if (R1->n_r == 0) return;

    y_mn = INT_MAX;
    y_mx = INT_MIN;
    for (i_otm = 0; i_otm < K_otm->n_otm; i_otm++) {
        if (K_otm->par_otm[i_otm].nom_otm > 0) {
            x_max = 0;
            y_max = 0;
            Q_max = 0;
            Q_max_p = 0;
            n_pix = 0;
            x_min = INT_MAX;
            y_min = INT_MAX;

            x_max1 = 0;
            y_max1 = 0;
			x_min1 = INT_MAX;
            y_min1 = INT_MAX;

            i_pix_max = 0;
            n_max = 0;
            n_max_p = 0;
            i_obs = K_otm->par_otm[i_otm].i_otm_0;
            i_pix_max = K_obs->par_obs[i_obs].i_pix;
#ifdef _PKOOI_O2
		  if (!SD_ob->p_dno)
#endif
			memset(&hist_can, 0, sizeof (hist_can_t));

            l = 0;
            do {
                d_pix = (K_obs->par_obs[i_obs].x1 - K_obs->par_obs[i_obs].x0) + 1;
                i_pix_lim = K_obs->par_obs[i_obs].i_pix + d_pix;
                for (i_r = K_obs->par_obs[i_obs].i_pix; i_r < i_pix_lim; i_r++) {
                    r1x = R1->pix[i_r].x;
                    r1y = R1->pix[i_r].y;
                    r1n = R1->pix[i_r].n;
                    if (x_max < r1x) x_max = r1x;
                    if (x_min > r1x) x_min = r1x;
                    if (y_max < r1y) y_max = r1y;
                    if (y_min > r1y) y_min = r1y;

                    if (r1n >= can4) {
                    if (x_max1 < r1x) x_max1 = r1x;
                    if (x_min1 > r1x) x_min1 = r1x;
                    if (y_max1 < r1y) y_max1 = r1y;
                    if (y_min1 > r1y) y_min1 = r1y;
					}

                    n_max = r1n;
                    Q_max = R1->pix[i_r].Af;
#ifdef _PKOOI_O2
		        if (!SD_ob->p_dno)
#endif
					hist_can.cnt[r1n - 1]++;

                    if (
#ifdef _PKOOI_O2
		SD_ob->p_dno ||
#endif
						Par_to->LOC_MAX_U10) {
					    x[l] = r1x;
					    y[l] = r1y;
					    n[l] = r1n;
					    a[l] = R1->pix[i_r].Af;
					    l++;
                    }

                    if (n_max >= n_max_p) {
                        if (n_max == n_max_p) {
                            if (Q_max > Q_max_p) {
                                i_pix_max = i_r;
                                Q_max_p = Q_max;
                                n_max_p = n_max;
                            }
                        } else {
                            i_pix_max = i_r;
                            Q_max_p = Q_max;
                            n_max_p = n_max;
                        }
                    }
                }
                nom = K_obs->par_obs[i_obs].nom;
                n_pix += d_pix;

                i_obs = K_obs->par_obs[i_obs].Apr;
            } while (i_obs != 0);

#ifdef _PKOOI_O2
		    if (SD_ob->p_dno) //исключение отметок с нулевой амплитудой
			    if (R1->pix[i_pix_max].n == 0)
				    continue;
#endif

          /* Исключение одноточечных отметок */
            if (n_pix < Par_to->n_pix_max) {
                U10->hist_n_pix[n_pix - 1]++;
#ifdef _PKOOI_O2
		        if (!SD_ob->p_dno)
#endif
                   U10->hist_can_1pix[R1->pix[i_pix_max].n - 1]++;
#ifdef _EXP_1PIX
                /* Оставить однопиксельные не из младших каналов */
		        if (R1->pix[i_pix_max].n < can4)
#endif
                continue;
            }

            Lb_i->nom = nom;
            Lb_i->x_min = x_min;
            Lb_i->y_min = y_min;
            Lb_i->Dx = x_max - x_min + 1;
            Lb_i->Dy = y_max - y_min + 1;
#ifdef _PKOOI_O2
		  if (!SD_ob->p_dno)
#endif
            Lb_i->hist_can = hist_can;

            if (!(x_max1 == 0 && y_max1 == 0)) {
			    Lb_i->Dx1 = x_max1 - x_min1 + 1;
                Lb_i->Dy1 = y_max1 - y_min1 + 1;
			}

            Lb_i->n_pix = n_pix;
            Lb_i->A_pr_U = 0;
            Lb_i->p_u = 0;
#ifdef _PKOOI_O2
			if (SD_ob->p_dno)
				Lb_i->p_filt = 0;
#endif
            Lb_i->i_otm_0 = K_otm->par_otm[i_otm].i_otm_0;

            num_sosed = Calc_x_y_n(SD_ob, SD, Par_to, R1, K_obs,
                K_otm->par_otm[i_otm].i_otm_0, i_pix_max, &U10->Lb[i_lb]);

            Lb_i->Af = R1->pix[i_pix_max].Af;
            if (Lb_i->n < R1->pix[i_pix_max].n)
                Lb_i->n = R1->pix[i_pix_max].n;

#ifdef DBG_CUT_U10
#error ERROR
            if (Lb_i->x < CUT_U10_X ||
                Lb_i->x > CUT_U10_X + CUT_U10_NX ||
                Lb_i->y < CUT_U10_Y ||
                Lb_i->y > CUT_U10_Y + CUT_U10_NY)
                continue;
#endif
            Get_mn(Par_com, Lb_i->x, Lb_i->y,
                &zm, &zn);
            Lb_i->zm = (short)zm; Lb_i->zn = (short)zn;

            if (n_pix > Nzd_max)
                U10->hist_n_pix[Nzd_max]++;
            else
                U10->hist_n_pix[n_pix - 1]++;

            Lb_i->pr_celepod._2npix_ne2x1 = (n_pix == 2 &&
                    !(Lb_i->Dx == 2 && Lb_i->Dy == 1));
            if (Lb_i->n > can3 && Lb_i->pr_celepod._2npix_ne2x1)
                U10->num2npix_ne2x1++;

#ifndef _EXP_1PIX
            /* Исключение двухточечных отметок из младших каналов */
            if (n_pix <= Par_to->n_pix_max && Lb_i->n < can4)
                continue;
#endif
            Lb_i->pr_celepod.n_pix_n_can =
                (n_pix <= Par_to->n_pix_max && Lb_i->n < can6);
            if (Lb_i->pr_celepod.n_pix_n_can)
                U10->num_n_pix_n_can++;

            Lb_i->pr_celepod.max1sosed = (n_pix > 2 && num_sosed == 1);

            if (Lb_i->n > can3 && Lb_i->pr_celepod.max1sosed)
                U10->num_max1sosed++;

            Lb_i->pr_celepod.Dx_lt_Dy = (Lb_i->Dx < Lb_i->Dy);

            if (Lb_i->pr_celepod.Dx_lt_Dy && Lb_i->Dx1 !=0 &&
                    Lb_i->Dy1 !=0 && Lb_i->n >= 4) {
                Lb_i->pr_celepod.Dx_lt_Dy = (Lb_i->Dx1 < Lb_i->Dy1);
			}

#ifdef _PKOOI_O2
			if (!SD_ob->p_dno)
#endif
                if (Lb_i->pr_celepod.Dx_lt_Dy)
                    U10->histDx_lt_Dy[Lb_i->n - 1]++;

            if (Lb_i->pr_celepod._2max)
                U10->num2max++;

            if (Lb_i->pr_celepod.porog_nevyazki)
                U10->num_porog_nevyazki++;

            /* Ограничения на Dx, Dy */
#ifdef _PKOOI_O2
			if (!SD_ob->p_dno) {
#endif
                Amin = GetAmpl(H->z[Lb_i->zm][Lb_i->zn].k - 1, Par_to);
                A0 = GetAmpl(Lb_i->n - 1, Par_to);
#ifdef _PKOOI_O2
			} else {
			    Amin = H->z[Lb_i->zm][Lb_i->zn].k;
			    A0 = Lb_i->n;
            }
#endif
            /* ДБУ: список отметок U10 может включать отметки из
             * соседних зон, а Amin определен только по одной из них,
             * что приведет к отрицательному значению для sqrt()
             */
            if (A0 < Amin)
                Amin = A0;

            prom = sqrt(2 * log(A0/Amin));

            limDx = DBL2INT(2 * Par_to->SigmX * prom + 0.5);
            limDy = DBL2INT(2 * Par_to->SigmY * prom + 0.5);

            Lb_i->pr_celepod.ogrDxDy = (Lb_i->Dx > limDx ||
                Lb_i->Dy > limDy);

            if (Lb_i->pr_celepod.ogrDxDy && Lb_i->Dx1 !=0 &&
                     Lb_i->Dy1 !=0 && Lb_i->n >= 4) {
				 Lb_i->pr_celepod.ogrDxDy = (Lb_i->Dx1 > limDx ||
					 Lb_i->Dy1 > limDy);
			}

            if (Lb_i->pr_celepod.ogrDxDy) {
                U10->num_ogrDxDy++;
                if (Lb_i->n > can6 && limDx > 5 && limDy > 2) {
                    /* В качестве координат отметки взять
                     * координаты ее геометрического центра
                     */
                    Lb_i->x = Lb_i->x_min +
                        Lb_i->Dx / 2;
                    Lb_i->y = Lb_i->y_min +
                        Lb_i->Dy / 2;
                    Get_mn(Par_com, Lb_i->x, Lb_i->y,
                        &zm, &zn);
                    Lb_i->zm = (short)zm; Lb_i->zn = (short)zn;
                }
            }

#ifdef _RASTR
	if(Par_com->iRastr && SD->Tip_inf != FKP4_TINF) {
		XMO_OH_2_7_8_1 ( Lb_i->y, Lb_i->x, SD->C, Par_com, &ik, &jk);
		Lb_i->y = DBL2INT(ik + 0.5);
		Lb_i->x = DBL2INT(jk + 0.5);

		XMO_OH_2_7_8_1 ( Lb_i->y_min, Lb_i->x_min, SD->C, Par_com, &ik, &jk);
		Lb_i->y_min = DBL2INT(ik + 0.5);
		Lb_i->x_min = DBL2INT(jk + 0.5);

		//if(Lb_i->y < 0)
		//	Lb_i->y = 0;
		//if(Lb_i->x < 0)
		//	Lb_i->x = 0;
		//if(Lb_i->y_min < 0)
		//	Lb_i->y_min = 0;
		//if(Lb_i->x_min < 0)
		//	Lb_i->x_min = 0;
    }
#endif

#ifdef _PKOOI_O2
			if (!SD_ob->p_dno)
#endif
                U10->hist_can[Lb_i->n - 1]++;

#ifdef _PKOOI_O2
		    if (SD_ob->p_dno) {
                Lb_i->pr_celepod._2max = 0; //отключение 2 максимумов
                Lb_i->pr_celepod.porog_nevyazki = 0; //отключение невязки
            }
#endif

            Lb_i->pr_celepod.celepod = !(Lb_i->pr_celepod.max1sosed ||
                Lb_i->pr_celepod.Dx_lt_Dy || Lb_i->pr_celepod._2npix_ne2x1 ||
                Lb_i->pr_celepod._2max ||
                Lb_i->pr_celepod.porog_nevyazki ||
                Lb_i->pr_celepod.ogrDxDy ||
                Lb_i->pr_celepod.n_pix_n_can);

            if (Lb_i->n > can3) {
                U10->z[Lb_i->zm][Lb_i->zn]++;
                U10->num_z++;
                if (Lb_i->pr_celepod.celepod) {
                    U10->z_celepod[Lb_i->zm][Lb_i->zn]++;
                    U10->num_celepod++;
                }
            }
#ifdef _PKOOI_O2
		    if (SD_ob->p_dno)
			    if (Lb_i->y > 0 && Lb_i->y < Par_com->par_kadr.ny)
	                Lb_i->n = Oc_ampl_l(Lb_i->x, Lb_i->y,
                       Par_to, Par_com, X, x, y, n, n_pix);
#endif
            if (Par_to->LOC_MAX_U10 && (n_pix > Par_to->Npix_drob))
				nm = LabelCoord_Local(x, y, n, a, Par_to->Ncmin_loc, n_pix,
                    Xlb, Ylb, Ncanlb, Npixlb, Alb);
            else
                nm = 1;
#ifdef _PKOOI_O2
			if (SD_ob->p_dno || SD_ob->p_kbo || SD_ob->p_ono)  //для dno не разбивать на локальные максимумы
				nm = 1;
#endif
            if (Par_to->LOC_MAX_U10 && nm > 1) {
                /* Разбиение больших отметок на локальные максимумы */
                U10->num_otm_loc_max++;
                U10->num_loc_max += nm;
				for (i = 0; i < nm; i++) {
					if (i == 0)
			            Lb_i->nom = nom;
					else
			            Lb_i->nom = nom_m++;
                    Lb_i->x_min = x_min;
                    Lb_i->y_min = y_min;
                    Lb_i->Dx = 1;
                    Lb_i->Dy = 1;
                    Lb_i->Dx1 = 1;
                    Lb_i->Dy1 = 1;
                    Lb_i->n_pix = Npixlb[i];
                    Lb_i->A_pr_U = 0;
                    Lb_i->p_u = 0;
#ifdef _PKOOI_O2
			        if (SD_ob->p_dno)
                        Lb_i->p_filt = 0;
#endif

                    Lb_i->i_otm_0 = K_otm->par_otm[i_otm].i_otm_0;

                    Lb_i->Af = Alb[i];
                    Lb_i->n = Ncanlb[i];
			        Lb_i->x = Xlb[i];
			        Lb_i->y = Ylb[i];

                    Get_mn(Par_com, Lb_i->x, Lb_i->y,
                        &zm, &zn);
                    Lb_i->zm = (short)zm; Lb_i->zn = (short)zn;

				    Lb_i->pr_celepod.max1sosed = 0;
                    Lb_i->pr_celepod.Dx_lt_Dy = 0;
				    Lb_i->pr_celepod._2npix_ne2x1 = 0;
                    Lb_i->pr_celepod._2max = 0;
                    Lb_i->pr_celepod.porog_nevyazki = 0;
                    Lb_i->pr_celepod.ogrDxDy = 0;
                    Lb_i->pr_celepod.n_pix_n_can = 0;

			        memset(&hist_can, 0, sizeof (hist_can_t));
#ifdef _PKOOI_O2
		        if (!SD_ob->p_dno)
#endif
			        hist_can.cnt[Lb_i->n - 1]++;
                    Lb_i->hist_can = hist_can;

                    y_mn = min(y_mn, Lb_i->y);
                    y_mx = max(y_mx, Lb_i->y);
                    P_U10->y_min = y_mn;
                    P_U10->y_max = y_mx;

                    i_p = Lb_i->y + delta;

                    if (P_U10->par_y[i_p].n_lby == 0) {
                        P_U10->par_y[i_p].i_lb0 = i_lb;
                        P_U10->par_y[i_p].i_lb1 = i_lb;
                        P_U10->par_y[i_p].x_min = Lb_i->x;
                        P_U10->par_y[i_p].x_max = Lb_i->x;
                        P_U10->par_y[i_p].i_x_min = i_lb;
                        P_U10->par_y[i_p].i_x_max = i_lb;
                        P_U10->par_y[i_p].n_lby++;
                    } else {
                        U10->Lb[P_U10->par_y[i_p].i_lb1].A_pr_U = i_lb;
                        P_U10->par_y[i_p].i_lb1 = i_lb;
                        P_U10->par_y[i_p].n_lby++;
                        if (Lb_i->x <= P_U10->par_y[i_p].x_min) {
                            P_U10->par_y[i_p].x_min = Lb_i->x;
                            P_U10->par_y[i_p].i_x_min = i_lb;
                        }
                        if (Lb_i->x >= P_U10->par_y[i_p].x_max) {
                            P_U10->par_y[i_p].x_max = Lb_i->x;
                            P_U10->par_y[i_p].i_x_max = i_lb;
                        }
                    }

			        Lb_i->pr_celepod.celepod = 1;
			        U10->n_lb++;
                    i_lb++;
                    Lb_i++;
                }
            } else { /* Не разбивать */
                y_mn = min(y_mn, Lb_i->y);
                y_mx = max(y_mx, Lb_i->y);
                P_U10->y_min = y_mn;
                P_U10->y_max = y_mx;

                i_p = Lb_i->y + delta;

                if (P_U10->par_y[i_p].n_lby == 0) {
                    P_U10->par_y[i_p].i_lb0 = i_lb;
                    P_U10->par_y[i_p].i_lb1 = i_lb;
                    P_U10->par_y[i_p].x_min = Lb_i->x;
                    P_U10->par_y[i_p].x_max = Lb_i->x;
                    P_U10->par_y[i_p].i_x_min = i_lb;
                    P_U10->par_y[i_p].i_x_max = i_lb;
                    P_U10->par_y[i_p].n_lby++;
                } else {
                    U10->Lb[P_U10->par_y[i_p].i_lb1].A_pr_U = i_lb;
                    P_U10->par_y[i_p].i_lb1 = i_lb;
                    P_U10->par_y[i_p].n_lby++;
                    if (Lb_i->x <= P_U10->par_y[i_p].x_min) {
                        P_U10->par_y[i_p].x_min = Lb_i->x;
                        P_U10->par_y[i_p].i_x_min = i_lb;
                    }
                    if (Lb_i->x >= P_U10->par_y[i_p].x_max) {
                        P_U10->par_y[i_p].x_max = Lb_i->x;
                        P_U10->par_y[i_p].i_x_max = i_lb;
                    }
                }
                U10->n_lb++;
                i_lb++;
                Lb_i++;
            }
        }
    }

    for (i_lb = 0; i_lb < U10->n_lb; i_lb++) {
        U10->Lb[i_lb].num_nbu =
           Calc_nbu(SD, Par_com, R1, K_obs, U10->Lb[i_lb].i_otm_0);
    }
}

void Sort_U10(sd_t *SD, par_com_t *Par_com, U10_t *U10, P_U10_t *P_U10, Par_Lb_t *pr_min)
{
    int k, i_p, i_lb, i_min, x_min;
    int Apr_k, Apr_min = 0, Apr, delta = 0;

#ifdef _RASTR
	if(Par_com->iRastr)
		delta = iRastr_delta_str;
#endif
    for (i_p = 0; i_p < Par_com->par_kadr.ny + 2 * delta; i_p++) {
        if (P_U10->par_y[i_p].n_lby > 1) {
            k = P_U10->par_y[i_p].i_lb0;
            Apr_k = U10->Lb[k].A_pr_U;
            while (Apr_k != 0) {
                x_min = U10->Lb[k].x;
                i_min = k;
                i_lb = U10->Lb[k].A_pr_U;
                do {
                    if (U10->Lb[i_lb].x < x_min) {
                        *pr_min = U10->Lb[i_lb];
                        i_min = i_lb;
                        x_min = U10->Lb[i_lb].x;
                        Apr_min = U10->Lb[i_lb].A_pr_U;
                    }
                    Apr = U10->Lb[i_lb].A_pr_U;
                    i_lb = U10->Lb[i_lb].A_pr_U;
                } while (Apr != 0);

                if (k != i_min) {
                    U10->Lb[i_min] = U10->Lb[k];
                    U10->Lb[i_min].A_pr_U = Apr_min;
                    U10->Lb[k] = *pr_min;
                    U10->Lb[k].A_pr_U = Apr_k;
                }
                k = U10->Lb[k].A_pr_U;
                Apr_k = U10->Lb[k].A_pr_U;
            }
        }
    }
}

void Find_xy(sd_ob_t *SD_ob, sd_t *SD, U10_t *U10, P_U10_t *P_U10,
             int x_0, int x_1, int y_s, int *N_M, int M_pr[], par_com_t *Par_com)
{
    int i_p, i_lb, Apr, delta = 0;

#ifdef _RASTR
	if(Par_com->iRastr)
		delta = iRastr_delta_str;
#endif
    if (y_s >= P_U10->y_min && y_s <= P_U10->y_max && *N_M < M_pr_max) {
        i_p = y_s + delta;
        if (P_U10->par_y[i_p].n_lby != 0) {
            if (MAC_P(P_U10->par_y[i_p].x_min, P_U10->par_y[i_p].x_max, x_0, x_1)) {
                i_lb = P_U10->par_y[i_p].i_lb0;
                do {
                    if ((U10->Lb[i_lb].p_u == 0) && (U10->Lb[i_lb].x >= x_0) && U10->Lb[i_lb].x <= x_1
#ifdef _PKOOI_O2
					        && ((SD_ob->p_dno && U10->Lb[i_lb].p_filt == 0) || !SD_ob->p_dno)
#endif
                            ) {
                        M_pr[*N_M] = i_lb;
                        (*N_M)++;
#ifdef _PKOOI_O2
						if (SD_ob->p_dno)
							U10->Lb[i_lb].p_filt = 1;
#endif
                        P_U10->par_y[i_p].n_lby--;
                        if (*N_M >= M_pr_max)
                            break;
                    }

                    Apr = U10->Lb[i_lb].A_pr_U;
                    /* Контроль зацикливания */
                    if (i_lb == Apr)
                        break;
                    i_lb = Apr;
                } while (Apr != 0);
            }
        }
    }
}

#ifdef PR_STROB_EXP
/*
 * Экспериментальный вариант задания строба прогноза
 * с целью выделения в ПО из результатов фильтрации
 * максимумов в границах строба для помещения в R1
 */
void
Prognos_strob(sd_t *SD, par_com_t *Par_com, par_to_t *Par_to,
			  Cat_tr_t *CAT_tr, Pr_strobs_t *Strobs)
{
    int i_tr = 0, N_pr;
    int P, N;
    double Tk, t0, a0, a1, b0, b1, c0, c1, t_pr;
	double x_pr_po, y_pr_po;
    int m, n;

	memset(Strobs, 0, sizeof (Pr_strobs_t));

	/* В ПО будет обработка текущего кадра */
    Tk = SD_ob->Tk_prev2;

    for (i_tr = 0; i_tr < CAT_tr->N_tr; i_tr++) {
		t0 = Par_tr->t0_pr;
		a0 = Par_tr->a0;
		a1 = Par_tr->a1;
		b0 = Par_tr->b0;
		b1 = Par_tr->b1;
		c0 = Par_tr->c0;
		c1 = Par_tr->c1;
		N = Par_tr->N;
		P = Par_tr->P;

		t_pr = Par_to->Tstr * (b0 + b1 * (Tk - t0)) / (1 - b1 * Par_to->Tstr);
		x_pr_po = (a0 + a1 * (t_pr + Tk - t0)) - 1;
		y_pr_po = (b0 + b1 * (t_pr + Tk - t0)) - 1;

		/*
		 * Для прогноза по первой точке определяем соответствующую
		 * контролируемую зону и учитываем ее сдвиг за кадр
		 */
		if (N == 1) {
			Get_mn(Par_com, DBL2INT(x_pr_po + 0.5),
				DBL2INT(y_pr_po + 0.5), &m, &n);
			x_pr_po += SD->sdv.delta_j[m][n];
			y_pr_po += SD->sdv.delta_i[m][n];
		}
		Get_mn(Par_com, DBL2INT(x_pr_po + 0.5),
			DBL2INT(y_pr_po + 0.5), &m, &n);
		N_pr = Strobs->N_pr;
		if (N_pr < PR_STROB_MAX) {
			Strobs->strobs[N_pr].x_pr = DBL2INT(x_pr_po + 0.5);
			Strobs->strobs[N_pr].y_pr = DBL2INT(y_pr_po + 0.5);
			Strobs->N_pr++;
		}
	}
}
#endif

void Prognos(sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, par_to_t *Par_to,
    Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv, Mb_t *Mb)
{
    /********** ET.02.02 **********/
    int i = 0;
#if defined _MultiCore && defined _MC24RT2_elseif_test
    int test_i;
#endif
    int P, N, n2st, n3st;
    double Tk, t0, a0, a1, b0, b1, c0, c1, t_pr;
    double c0w, c1w, A2, A3, Apt;
#ifdef _PKOOI_O2
	double a2, b2, tau;
#endif

    Tk = SD_ob->Tk_prev2;
    t0 = Par_tr->t0_pr;
    a0 = Par_tr->a0;
    a1 = Par_tr->a1;
    b0 = Par_tr->b0;
    b1 = Par_tr->b1;
    c0 = Par_tr->c0;
    c1 = Par_tr->c1;
    N = Par_tr->N;
    P = Par_tr->P;

#ifdef _PKOOI_O2
 if (

	  SD_ob->p_ono ||

	  SD_ob->p_dno) {
	a2 = Par_tr->a2;
    b2 = Par_tr->b2;
	tau = Tk - t0;
		if (P == 0 || P == 1) {
            /*При завязке и сопровождении 1 ступени прогноз первой ступени*/
			t_pr = Par_to->Tstr * (b0 + b1 * tau) / (1 - b1 * Par_to->Tstr);
			Par_tr->t_pr = t_pr;

			Par_tr->x_pr = (a0 + a1 * (tau + t_pr)); //Убираем вычитание 1
			Par_tr->y_pr = (b0 + b1 * (tau + t_pr)); //Убираем вычитание 1
		} else if (P >= 2)
	{
            /*При завязке и сопровождении 2, 3 ступеней прогноз второй ступени*/
			t_pr = Par_to->Tstr * (b0 + b1 * tau + b2 * tau * tau) / (1 - b1 * Par_to->Tstr - 2 * b2 * tau * Par_to->Tstr);
			Par_tr->t_pr = t_pr;
			Par_tr->x_pr = (a0 + a1 * (tau + t_pr) + a2 * (tau + t_pr) * (tau + t_pr));
			Par_tr->y_pr = (b0 + b1 * (tau + t_pr) + b2 * (tau + t_pr) * (tau + t_pr));
		}


  }	else {
#endif
    t_pr = Par_to->Tstr * (b0 + b1 * (Tk - t0)) / (1 - b1 * Par_to->Tstr);
    Par_tr->t_pr = t_pr;

    Par_tr->x_pr = (a0 + a1 * (t_pr + Tk - t0)); //Убираем вычитание 1
    Par_tr->y_pr = (b0 + b1 * (t_pr + Tk - t0)); //Убираем вычитание 1
#ifdef _PKOOI_O2
  }
#endif

    /*
     * Для прогноза по первой точке определяем соответствующую
     * контролируемую зону и учитываем ее сдвиг за кадр
     */
    /* Траектория на этапе завязки или сопр 1 ступени */
    if (P == 0 || P == 1) {
        c0 = Par_tr->c0;
        c1 = Par_tr->c1;
        /* Неискаженое значение амплитуды прогноза */
        Par_tr->A_pr = c0 + c1 * (t_pr + Tk - t0);
        /* Если значения с0 и с1 не удовлетворяют ограничениям на 1 ступень */
        c0w = c0;
        c1w = c1;
        if (c0w < Par_to->c01_min) /* Значение с0 меньше допустимого */
            c0w = Par_to->c01_min; /* Исправить */

        if (c1w < Par_to->c11_min) /* Значение с1 меньше допустимого */
            c1w = Par_to->c11_min; /* Исправить */

        /* Вычисление амплитуды, которая пойдет на вычисление веса */
        Par_tr->A_prw[0] = c0w + c1w * (t_pr + Tk - t0); //Исправить, если зашкаливает
#ifdef _PKOOI_O2
		if (SD_ob->p_dno)
			Par_tr->A_prw[3] = (Par_tr->A1_max / Par_to->n2-Par_tr->A1_max)*
			(t_pr + Tk - t0 - Par_tr->t1max)/Par_to->tpad_max + Par_tr->A1_max;
#endif
    }

#ifdef _PKOOI_O2
	if (!SD_ob->p_dno) {
#endif
        if (Par_tr->A_prw[0] > GetAmpl( Kn - 1 , Par_to))
            Par_tr->A_prw[0] = GetAmpl( Kn - 1 , Par_to);
#ifdef _PKOOI_O2
    } else {
		if (Par_tr->A_prw[0] > 1023)
			Par_tr->A_prw[0] = 1023;
	}
#endif


    /* Траектория на этапе сопров 1 ступени, завязки 2 или сопр 2 ступ */
    if (P == 1 || P == 2 || P == 3) {
        if (P == 1) {
            /* Обрабатываем 1 ступень на этапе сопровождения */
            Par_tr->A2 = Par_tr->A1_max / Par_to->n2;
            Par_tr->A_prw[1] = Par_tr->A2;
        }
        if (P == 2) {
            /* Обрабатываем 2 ступень на этапе завязки */

            /* Длительность 2 ступени */
            n2st = Par_tr->N - Par_tr->k_end[0];
            A2 = Par_tr->A2;
            Apt = Par_tr->A_pt;

            /* Прогноз на амплитуду 2 ступени */
            Par_tr->A2 = (A2 * n2st + Apt) / (n2st + 1);
#ifdef _PKOOI_O2
		if (SD_ob->p_dno)
            Par_tr->A2 = median(SD, Par_tr, par_otm_jv, Par_tr->k_start[0]);
        else
#endif
            Par_tr->A2 = GetAmpl(median(SD, Par_tr, par_otm_jv,
                Par_tr->k_start[0]) - 1, Par_to);

            Par_tr->A_prw[1] = Par_tr->A2;

			if (Par_tr->Pvl_upk_etap<=1/*Par_tr->x0>0 && Par_tr->y0>0*/) //Ввести отдельный признак для цели, влетающей в УПК
			{
			if (Par_tr->A_prw[1] > Par_tr->A1_max / Par_to->n2)
                Par_tr->A_prw[1] = Par_tr->A1_max / Par_to->n2;
			}

        }
        if (P == 3) {
            /* P==3 - сопровождаем 2 ступень */
            n2st = Par_tr->k_end[1] - Par_tr->k_end[0]; /*%Длительность 2 ступени */

            A2 = Par_tr->A2;
            Apt = Par_tr->A_pt;

            Par_tr->A2 = (A2 * n2st + Apt) / (n2st + 1); /*%Прогноз на амплитуду 2 ступени */
#ifdef _PKOOI_O2
		    if (SD_ob->p_dno)
				Par_tr->A2 = median(SD, Par_tr, par_otm_jv, Par_tr->k_start[0]);
            else
#endif
                Par_tr->A2 = GetAmpl(median(SD, Par_tr, par_otm_jv, Par_tr->k_start[0])-1, Par_to);

            Par_tr->A_prw[1] = Par_tr->A2;

            /* Если прогноз завышен - исправить */
            if (Par_tr->A_prw[1] > Par_tr->A1_max / Par_to->n2)
                Par_tr->A_prw[1] = Par_tr->A1_max / Par_to->n2;

        }

    }
    /* Траектория на этапе сопр 2 ступени, завязки 3 или сопр 3 ступ */
    if (P == 3 || P == 4 || P == 5) {
        if (P == 3) {
            /* Обрабатываем 2 ступень на этапе сопровождения */
            Par_tr->A3 = Par_tr->A2 / Par_to->n3;
            Par_tr->A_prw[2] = Par_tr->A3;
        }
        if (P == 4) {
            /* Обрабатываем 3 ступень на этапе завязки */

            /* Длительность 3 ступени */
            n3st = Par_tr->N - Par_tr->k_end[1];
            A3 = Par_tr->A3;
            Apt = Par_tr->A_pt;

            /* Прогноз на амплитуду 3 ступени */
            Par_tr->A3 = (A3 * n3st + Apt) / (n3st + 1);
#ifdef _PKOOI_O2
		    if (SD_ob->p_dno)
                Par_tr->A3 = median(SD, Par_tr, par_otm_jv, Par_tr->k_start[1]);
            else
#endif
                Par_tr->A3 = GetAmpl(median(SD, Par_tr, par_otm_jv, Par_tr->k_start[1])-1, Par_to);

            Par_tr->A_prw[2] = Par_tr->A3;

            /* Если прогноз завышен - исправить */
            if (Par_tr->A_prw[2] > Par_tr->A2 / Par_to->n3)
                Par_tr->A_prw[2] = Par_tr->A2 / Par_to->n3;
        }
        if (P == 5) {
            /* P==5 - сопровождаем 3 ступень */
            n3st = Par_tr->k_end[2] - Par_tr->k_end[1]; /*%Длительность 3 ступени  */

            A3 = Par_tr->A3;
            Apt = Par_tr->A_pt;

            Par_tr->A3 = (A3 * n3st + Apt) / (n3st + 1); /* %Прогноз на амплитуду 3 ступени */
#ifdef _PKOOI_O2
		    if (SD_ob->p_dno)
                Par_tr->A3 = median(SD, Par_tr, par_otm_jv, Par_tr->k_start[1]);
            else
#endif
                Par_tr->A3 = GetAmpl(median(SD, Par_tr, par_otm_jv, Par_tr->k_start[1])-1, Par_to);

            Par_tr->A_prw[2] = Par_tr->A3;

            /* Если прогноз завышен - исправить */
            if (Par_tr->A_prw[2] > Par_tr->A2 / Par_to->n3)
                Par_tr->A_prw[2] = Par_tr->A2 / Par_to->n3;
        }
    }

#if defined _MultiCore && defined _MC24RT2_elseif_test
    /* Контроль корректности исполнения конструкции, часть 1 */
    if (N == 1)
        i = 0;
    else if (N == 2)
        i = 1;
    else if (N >= 3)
        i = 2;
    test_i = i;
    i = 0;
#endif

	if (SD->Tip_inf == SPK_TINF || P < 2) {
        if (N == 1)
            i = 0;
        if (N == 2)
            i = 1;
        if (N >= 3)
            i = 2;

		Par_tr->dx = Par_to->dstr[i].x;
        Par_tr->dy = Par_to->dstr[i].y;

    } else {
        /* Попытка учесть ошибку прогноза при переходе ко 2-ой ступени */

        if (SD->Tip_inf == UPK_TINF) {
		    if (N - Par_tr->k_end[0]== 1)
			    i = 0;
		    if (N - Par_tr->k_end[0]== 2)
			    i = 1;
		    if (N - Par_tr->k_end[0] >= 3)
			    i = 2;
        } else {
		    if (N - Par_tr->k_end[0] <= 1 * MAX_FRAGM_FKP4)
			    i = 0;
		    if (N - Par_tr->k_end[0] > 1 * MAX_FRAGM_FKP4 && N - Par_tr->k_end[0] <= 2 * MAX_FRAGM_FKP4)
			    i = 1;
		    if (N - Par_tr->k_end[0] > 2 * MAX_FRAGM_FKP4)
			    i = 2;
        }
		if (Par_tr->p_per == 0) {
			Par_tr->dx = Par_to->dstr_12[i].x;
			Par_tr->dy = Par_to->dstr_12[i].y;
		} else {
            /* Попытка учесть ошибку прогноза при перенацеливании */
			Par_tr->dx = Par_to->dstr_per[i].x;
			Par_tr->dy = Par_to->dstr_per[i].y;
		}
	}

	    if (SD->Tip_inf == UPK_TINF) {
			if(Par_tr->x_pr < 0 || Par_tr->x_pr > Par_com->par_kadr.nx ||
				Par_tr->y_pr < 0 || Par_tr->y_pr > Par_com->par_kadr.ny)//вылетела за пределы UPK
				Par_tr->Pp_upk = 0;
			else
				Par_tr->Pp_upk = 1;

		if(!Par_tr->Pp_upk && !Par_tr->Pvil_upk)
			Par_tr->Pvil_upk = 1;

		if(Par_tr->Pvil_upk)
			SD_ob->N_vil_UPK.nom[SD_ob->N_vil_UPK.N++] = Par_tr->nom_tr;
		}
	//-------------------------------
    Par_tr->N++;
}

void Otbor(sd_ob_t *SD_ob, sd_t *SD, U10_t *U10, P_U10_t *P_U10,
#ifdef _PKOOI_O2
		   U10_t *U10_l, P_U10_t *P_U10_l, int *p_l,
#endif
           Par_tr_t *Par_tr, int M_pr[], int *N_M, par_com_t *Par_com)
{
    /*************** ET.02.03 **************/
    int x_0, x_1, y_0, y_1, y_s;
#ifdef _PKOOI_O2
    int N_Mt = 0, M_prt[M_pr_max];

    *p_l = 0;
#endif
    *N_M = 0;

    y_0 = DBL2INT(Par_tr->y_pr + 0.5) - Par_tr->dy / 2;
    y_1 = DBL2INT(Par_tr->y_pr + 0.5) + Par_tr->dy / 2;
    x_0 = DBL2INT(Par_tr->x_pr + 0.5) - Par_tr->dx / 2;
    x_1 = DBL2INT(Par_tr->x_pr + 0.5) + Par_tr->dx / 2;


    for (y_s = y_0; y_s <= y_1; y_s++)
        Find_xy(SD_ob, SD, U10, P_U10, x_0, x_1, y_s, N_M, M_pr, Par_com);

#ifdef _PKOOI_O2
	if (SD_ob->p_dno) {
		for (y_s = y_0; y_s <= y_1; y_s++)
			Find_xy(SD_ob, SD, U10_l, P_U10_l, x_0, x_1, y_s, &N_Mt, M_prt, Par_com);
			if (*N_M == 0 && N_Mt != 0) {
				*p_l = 1;
				*N_M = N_Mt;
				memcpy(M_pr, M_prt, sizeof(int) * N_Mt);
			}
    }
#endif

    Par_tr->N_M = *N_M;
    Par_tr->iProp = (*N_M == 0);
}

int GetNcan(double A, par_to_t *Par_to)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (A <= Par_to->Amax[i]) break;
    }

    return i + 1;
}

double GetSigm(int n, par_to_t *Par_to)
{
    double S;

    S = (Par_to->Amax[n]-Par_to->Amin[n])/sqrt(12);

    return S;
}

double GetSigmA(int A)
{
    double S;

    S = 0.06 * A + 2.4;

    return S;
}

double sF(double Af, double A_pt, double A_prw, par_to_t * Par_to)
{
    int i;
    double sum = 0;

    for (i = 0; i < 5; i++)
        sum += log(pow2(Par_to->S[i]) * pow2((A_pt - A_prw)) + 1);

    return (Af - sum);
}

void Get_mn(par_com_t *Par_com, int x, int y, int *m, int *n)
{
    *n = x / Par_com->Zots;
    *m = y / Par_com->Zstr;
}

int dsign(double a)
{
    int cc = 0;

    if (a < 0)
        cc = -1;
    else if (a > 0)
        cc = 1;
    else
        cc = 0;
    return (cc);
}

int prov_frame_old(double x_pr, double y_pr, int dx, int dy, int L, int nx, sd_t *SD){
int i, n, k, d;
int x_fpmin, x_fpmax, y_fp;

	n = 0;

	for(i = 0; i < L; i++){
			d = SD->P_sb_to.P_no_fr[i/8] >> (i%8) & 0x0001;
			if(d > 0){
		y_fp = i/8;
		k = i - 8 * (i/8);
		x_fpmin = k * nx/8 + 1;
		x_fpmax = (k + 1) * nx/8;
		if(y_fp >= y_pr - dy/2 && y_fp <= y_pr + dy/2 && !(x_fpmin > x_pr + dx/2 || x_fpmax < x_pr - dx/2)){
			n = 1;
			break;
		}
			}
	}
return n;
}

int prov_frame(double x_pr, double y_pr, int dx, int dy, int frames_str,
		int ny, int nx, unsigned char *P_no_fr)
{
    int i, n = 0, d, dy_2 = dy >> 1, dx_2 = dx >> 1, fr_pixs = nx / frames_str;
    int x_frmin, x_frmax, y_min, y_max, x_min, x_max;

    y_min = max(DBL2INT(y_pr + 0.5) - dy_2, 0);
    y_max = min(DBL2INT(y_pr + 0.5) + dy_2, ny - 1);
    x_min = max(DBL2INT(x_pr + 0.5) - dx_2, 0);
    x_max = min(DBL2INT(x_pr + 0.5) + dx_2, nx - 1);
    x_frmin = x_min / fr_pixs;
    x_frmax = x_max / fr_pixs;
	for (i = y_min; i <= y_max; i++) {
        if (frames_str == NUM_FRAMES_STR_FKP4) { /* FKP4 */
		    d = P_no_fr[i >> 2];
            d = (d >> (i % 4)) & 0x3;
        } else
		    d = P_no_fr[i];
        if (!d)
            continue;
		if ((d >> x_frmin) & 0x1) {
            n = 1;
            break;
        }
		if ((x_frmin != x_frmax) && ((d >> x_frmax) & 0x1)) {
            n = 1;
            break;
        }
	}
    return n;
}

void calc_sdv_t(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, par_com_t *Par_com, par_to_t *Par_to, int P){

int m, n;
			Par_tr->ts_pred = Par_tr->t_sopr;
			Par_tr->t_sopr = Par_tr->t_pr +
                                      SD_ob->Tk_prev2 - Par_tr->t0;
			        //************сдвиги***************
        Get_mn(Par_com, DBL2INT(Par_tr->x_pr + 0.5),
            DBL2INT(Par_tr->y_pr + 0.5), &m, &n);

        Par_tr->m = m;
        Par_tr->n = n;

		if(P == 0){
        Par_tr->Sdelta_ti += SD->delta_ti[m][n];
        Par_tr->Sdelta_tj += SD->delta_tj[m][n];
		}
		else{//старые сдвиги ???????
        Par_tr->Sdelta_ti += SD->sdv_prev2.delta_i[m][n];
        Par_tr->Sdelta_tj += SD->sdv_prev2.delta_j[m][n];
		}
}

void Calc_def_obraz(par_com_t *Par_com, Par_tr_t *Par_tr, unsigned char *Map_pix_def,
    int x_pr_i, int y_pr_i)
{
    int x_0, x_1, y_0, y_1, p_def;
    int i, j, nx = Par_com->par_kadr.nx, ny = Par_com->par_kadr.ny;

	Par_tr->p_def1 = 0;

	p_def = (Map_pix_def[(y_pr_i * nx + x_pr_i) >> 3] >> (x_pr_i & 0x7)) & 0x1;

	if (p_def)
        Par_tr->p_def1 = 1;

	y_0 = DBL2INT(Par_tr->y_pr + 0.5 - Par_tr->Dy /*/ 2*/);
    y_1 = DBL2INT(Par_tr->y_pr + 0.5 + Par_tr->Dy /*/ 2*/);
    x_0 = DBL2INT(Par_tr->x_pr + 0.5 - Par_tr->Dx /*/ 2*/);
    x_1 = DBL2INT(Par_tr->x_pr + 0.5 + Par_tr->Dx /*/ 2*/);

    if (x_0 >= nx) x_0 = nx - 1;
    if (x_1 >= nx) x_1 = nx - 1;
    if (x_0 < 0) x_0 = 0;
    if (x_1 < 0) x_1 = 0;
    if (y_0 >= ny) y_0 = ny - 1;
    if (y_1 >= ny) y_1 = ny - 1;
    if (y_0 < 0) y_0 = 0;
    if (y_1 < 0) y_1 = 0;

	Par_tr->p_def2 = 0;

    for (i = y_0; i <= y_1; i++)
		for (j = x_0; j <= x_1; j++) {
            p_def = (Map_pix_def[(i * nx + j) >> 3] >> (j & 0x7)) & 0x1;
            if (p_def) {
                Par_tr->p_def2 = 1;
                break;
            }
	}
}

#define GET_SIGN(x) isign(x)

void Set_par_otm_jv(par_to_t *Par_to, sd_ob_t *SD_ob, Par_tr_t *Par_tr,
    par_otm_jv_t *par_otm_jv, int N_can, int x_i, int y_i, int N, int N_fr_max)
{
    if (N < Notm_jv_max * N_fr_max) {
        par_otm_jv[N].da = Par_tr->dx;
        par_otm_jv[N].db = Par_tr->dy;
        par_otm_jv[N].t = Par_tr->t_pr + SD_ob->Tk_prev2;
        par_otm_jv[N].A = N_can;
        par_otm_jv[N].R = SD_ob->Rka;

        par_otm_jv[N].x = x_i;
        par_otm_jv[N].y = y_i;
    }
}

void Prop_or_def4Weight(par_to_t *Par_to, sd_ob_t *SD_ob, sd_t *SD,
    Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv,  par_com_t *Par_com,
    int x_pr_i, int y_pr_i, int N, int P, int N_fr_max)
{
    int m, n;

    Par_tr->ts_pred = Par_tr->t_sopr;
    Par_tr->t_sopr = Par_tr->t_pr + SD_ob->Tk_prev2 - Par_tr->t0;
    //********************************
    Get_mn(Par_com, x_pr_i, y_pr_i, &m, &n);

    Par_tr->m = m;
    Par_tr->n = n;
    Par_tr->Sdelta_ti += SD->delta_ti[m][n];
    Par_tr->Sdelta_tj += SD->delta_tj[m][n];

    if ((P == 0 || P == 1) && N < MAX_KADR_1ST) {
        // Весовой прогноз амплитуды на текущий кадр
#ifdef _PKOOI_O2
		if (SD_ob->p_dno)
            Par_tr->N_can_1st[N] = DBL2INT(Par_tr->A_pr);
		else
#endif
            Par_tr->N_can_1st[N] =
                GetNcan(Par_tr->A_pr, Par_to);

        Par_tr->Af_1st[N] = -100;
    }

    Set_par_otm_jv(Par_to, SD_ob, Par_tr, par_otm_jv,
        GetNcan(Par_tr->A_pr, Par_to), x_pr_i, y_pr_i, N, N_fr_max);
}

void Weight(par_to_t *Par_to, sd_ob_t *SD_ob, sd_t *SD, U10_t *U10,
            Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv, int *M_pr, int N_M,
            double *F1, double *F2, double *F3, double *F4,
            par_com_t *Par_com, buf_sli_t *BUF_SLI, unsigned char *Map_pix_def)
{
    /************************ ET.02.04 ***************/
    int i, i_lb, i_max, P;
    double sumFmax, sumF, Fmax1, Fmax2, Fmax3, Fmax4;
    int x_pt, y_pt, x, y;
    double Af, A_pt, t_pt, t_sopr, dL, Apr;
    int N_canw, N_canw_cond = 0, N_canw1, Ncan;
    int m, n, N;
    int Sign_x, Sign_y;
    double Dxy;
    double F1_v = 0, F2_v = 0, F3_v = 0, F4_v = 0;
    double d_pr, sx, sy, d_xpr, d_ypr;
    int x_pr_i, y_pr_i;
#ifdef _PKOOI_O2
    int M_pr_t[10], i1;
#endif
	int P_no_k = 0, P_po = 0, Nr = 0, frames_str;
	int N_fr_max, nx = Par_com->par_kadr.nx, ny = Par_com->par_kadr.ny;

    F1_v = F2_v = F3_v = F4_v = 0 ;

    N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;
/* Фиктивный цикл для организации структурного блока */
while (1) {
//1
	if (SD->P_sb_to.P_b_sli > 0) {
		Par_tr->Nb_sli++;
		Par_tr->Nsb_pdr++;
		calc_sdv_t(SD_ob, SD, Par_tr, Par_com, Par_to, SD->P_sb_to.P_b_sli);
		break;
	} else if (N_M == 0) {//2
		for (i = 0; i < SD->P_sb_to.Num_BM; i++) {
        	if (SD->P_sb_to.P_no_so_to[i])
        		continue;
			if (Par_tr->y_pr >= SD->P_sb_to.ra[i].beg_y_range &&
				    Par_tr->y_pr < SD->P_sb_to.ra[i].beg_y_range + SD->P_sb_to.ra[i].Ny_range) {
				P_no_k = SD->P_sb_to.P_no_kadr_li[i];
                P_po = SD->P_sb_to.P_po[i];
                Nr = SD->P_sb_to.Nr[i];
				break;
			}
		}
//3
		if (P_no_k > 0) {
			Par_tr->Nsb_kd++;
			Par_tr->Nsb_pdr++;
			calc_sdv_t(SD_ob, SD, Par_tr, Par_com, Par_to, SD->P_sb_to.P_no_rez2);
                        Par_tr->iProp = 1;
// 		    break;
		} else {//4
			if (P_po == 0){
				Par_tr->Nsb_pdr++;
				Par_tr->Nsb_po++;
				calc_sdv_t(SD_ob, SD, Par_tr, Par_com, Par_to, SD->P_sb_to.P_no_rez2);
                                Par_tr->iProp = 1;
// 				break;
			} else {//5
				if (Nr == 0) {
					Par_tr->Nsb_pdr++;
					Par_tr->Nsb_po++;
					calc_sdv_t(SD_ob, SD, Par_tr, Par_com, Par_to, SD->P_sb_to.P_no_rez2);
                                        Par_tr->iProp = 1;
 //					break;
				} else {//6
					if (Par_tr->iProp > 0) {
                        frames_str = (SD->Tip_inf != FKP4_TINF)? NUM_FRAMES_STR_SUPK: NUM_FRAMES_STR_FKP4;
                        if (prov_frame(Par_tr->x_pr, Par_tr->y_pr,
							Par_tr->dx, Par_tr->dy, frames_str,
                                Par_com->par_kadr.ny, Par_com->par_kadr.nx, SD->P_sb_to.P_no_fr)) {
							Par_tr->Nsb_pdr++;
							Par_tr->Nsb_fr++;
							calc_sdv_t(SD_ob, SD, Par_tr, Par_com, Par_to, SD->P_sb_to.P_no_rez2);
//							break;
						} else
							Par_tr->Nsb_pdr = 0;
					} else//7
						Par_tr->Nsb_pdr = 0;

					//8
					if (SD->P_sb_to.P_no_rez2 > 0)
						Par_tr->Nsb_sdv++;
				}
			}
		}
	}

	F1_v = F2_v = F3_v = F4_v = 0 ;
    Fmax1 = Fmax2 = Fmax3 = Fmax4 = 0;

    Dxy = Par_to->Dxy;

    P = Par_tr->P;
    N = Par_tr->N - 1;

	x_pr_i = DBL2INT(Par_tr->x_pr + 0.5);
    if (x_pr_i >= nx) x_pr_i = nx - 1;
    if (x_pr_i < 0) x_pr_i = 0;
	y_pr_i = DBL2INT(Par_tr->y_pr + 0.5);
    if (y_pr_i >= ny) y_pr_i = ny - 1;
    if (y_pr_i < 0) y_pr_i = 0;

	Calc_def_obraz(Par_com, Par_tr, Map_pix_def, x_pr_i, y_pr_i);

	P = Par_tr->P;

    if (Par_tr->iProp == 1 /*|| Par_tr->p_def1*/) {

	    if (Par_tr->p_def1 || Par_tr->p_def2) {

            Par_tr->Ndef_pdr++;

           if (Par_tr->Ndef_pdr > Par_tr->Ndef_pdr_max)
                Par_tr->Ndef_pdr_max = Par_tr->Ndef_pdr;

#ifdef OLD_NEV_TO
            if (P == 0 || P == 1)
                Par_tr->Ndef[0]++;
            if (P == 2 || P == 3)
                Par_tr->Ndef[1]++;
            if (P == 4 || P == 5)
                Par_tr->Ndef[2]++;
#endif

            }


		else {//нет дефектов
#ifndef OLD_NEV_TO
			if (P == 0 || P == 1)
                Par_tr->Ndef[0]+=Par_tr->Ndef_pdr; //++
            if (P == 2 || P == 3)
                Par_tr->Ndef[1]+=Par_tr->Ndef_pdr;
            if (P == 4 || P == 5)
                Par_tr->Ndef[2]+=Par_tr->Ndef_pdr;
#endif
            Par_tr->Ndef_pdr = 0;

        if (P == 0 || P == 1)
            Par_tr->Npr[0]++;

        if (P == 2 || P == 3)
			if(!(Par_tr->N - Par_tr->k_end[0] <= (5 * N_fr_max) && P == 2))
            Par_tr->Npr[1]++;
        if (P == 4 || P == 5)
            Par_tr->Npr[2]++;

        if (P == 0 || P == 1) {
            F1_v = -Par_to->Wprop[0];
            F4_v = -Par_to->Wpad;
        } else
            F1_v = 0;
        if (P == 1 || P == 2 || P == 3){
			if(!(Par_tr->N - Par_tr->k_end[0] <= (5 * N_fr_max) && P == 2))
				F2_v = -Par_to->Wprop[1];
			else
				F2_v = 0;
		}
		else
            F2_v = 0;

        if (P == 3 || P == 4 || P == 5)
            F3_v = -Par_to->Wprop[2];
        else
            F3_v = 0;
		}
        Prop_or_def4Weight(Par_to, SD_ob, SD, Par_tr, par_otm_jv,  Par_com,
            x_pr_i, y_pr_i, N, P, N_fr_max);

    } else {//учитываем отметку в стробе

        sumFmax = INT_MIN;
        F1_v = F2_v = F3_v = 0;
        Fmax1 = Fmax2 = Fmax3 = 0;
        F4_v = 0; Fmax4 = 0;
        sx = Par_tr->dx / 6.0;
        sy = Par_tr->dy / 6.0;
        sx = sx * sx * 2;
        sy = sy * sy * 2;
        Par_tr->cnt_NM2 += (N_M > 1);
        i_max = M_pr[0];

#ifdef _PKOOI_O2
	  if (SD_ob->p_dno) {
		i1 = 0;
        for (i = 0; i < N_M; i++) {
            i_lb = M_pr[i];
			if(U10->Lb[i_lb].pr_celepod.celepod){
				M_pr_t[i1] = i_lb;
				i1++;
			}
		}
			if(i1 != 0){
				N_M = i1;
				memcpy(M_pr, M_pr_t, sizeof(int) * i1);
			}
      }
#endif

        for (i = 0; i < N_M; i++) {
            i_lb = M_pr[i];
            Af = U10->Lb[i_lb].Af;
            Ncan = U10->Lb[i_lb].n;

            F1_v = F2_v = F3_v = 0;

#ifdef _PKOOI_O2
		    if (SD_ob->p_dno)
                A_pt = Ncan;
            else
#endif
                A_pt = GetAmpl(Ncan - 1 , Par_to);

            if (P == 0 || P == 1) {
#ifdef _PKOOI_O2
				 if (!SD_ob->p_dno)
#endif
                if (GetNcan(Par_tr->A_pr, Par_to) == Ncan ) //Для ФКПЧ это странно
                    A_pt = Par_tr->A_pr;

#ifdef _PKOOI_O2
                if (SD_ob->p_dno) {
                    N_canw_cond = 0;
                } else {
#endif
                    N_canw = GetNcan(Par_tr->A_prw[0], Par_to);
                    N_canw_cond = (Ncan >= N_canw - 1);
#ifdef _PKOOI_O2
                }
		        if (!SD_ob->p_dno) {
#endif
                    if (A_pt > Par_tr->A_prw[0] || N_canw_cond)
                        F1_v = Af;
                    else
                        F1_v = sF(Af, A_pt, Par_tr->A_prw[0], Par_to);

                    if (Ncan >= Par_to->Ncan_min &&
                            Ncan > GetNcan(Par_tr->A1_max / Par_to->n2, Par_to))
                        F4_v = Af;
                    else
                        F4_v = - Par_to->Wpad;
#ifdef _PKOOI_O2
                } else {


					if (GetNcan(A_pt, Par_to) >= GetNcan(Par_tr->A_prw[0], Par_to) )
                        F1_v = Af;
                    else
                        F1_v = sF(Af, A_pt, Par_tr->A_prw[0], Par_to);

                    if (GetNcan(A_pt, Par_to) >= GetNcan(Par_tr->A1_max / (Par_to->n2), Par_to ) )
                        F4_v = Af;
                    else
                        F4_v = - Par_to->Wpad;

                }
#endif
            }
            if (P == 1 || P == 2 || P == 3) {
                N_canw1 = GetNcan(Par_tr->A_prw[1], Par_to);
#ifdef _PKOOI_O2
		        if (!SD_ob->p_dno) {
#endif
                    if (/*SD->Tip_inf != SPK_TINF &&*/
                            (Ncan >= N_canw1/* && Ncan <= N_canw1 + 2*/))//допускается наличие сильных сигналов
                        F2_v = Af;
                    else
						if(Par_tr->p_per && Par_tr->N <= 5)
							F2_v = Af;
						else
						 F2_v = sF(Af, A_pt, Par_tr->A_prw[1], Par_to);
#ifdef _PKOOI_O2
                } else {
                    if (SD->Tip_inf != SPK_TINF &&
                            (A_pt >= Par_tr->A_prw[1]))
                        F2_v = Af;
					else
						F2_v = sF(Af, A_pt, Par_tr->A_prw[1], Par_to);
                }
#endif
            }

            if ((P == 3) || (P == 4) || (P == 5)) {
					if (A_pt >= Par_tr->A_prw[2])
                        F3_v = Af;
                    else
                    F3_v = sF(Af, A_pt, Par_tr->A_prw[2], Par_to);
            }

           //sumF = F1_v + F2_v + F3_v;//эксперимент

            /*
             * Выбор продолжения в стробе по минимуму "расстояния"
             * вместо максимума функционала амплитудных оценок
             */
            d_xpr = (Par_tr->x_pr - U10->Lb[i_lb].x);
            d_xpr *= d_xpr;
            d_ypr = (Par_tr->y_pr - U10->Lb[i_lb].y);
            d_ypr *= d_ypr;
            d_pr = d_xpr / sx + d_ypr / sy;
            sumF = -d_pr;

            if (sumF > sumFmax) {
                sumFmax = sumF;
                i_max = i_lb;
                Fmax1 = F1_v;
                Fmax2 = F2_v;
                Fmax3 = F3_v;
                Fmax4 = F4_v;
            }
        }

		P=Par_tr->P;

		if(P==0)
			Apr=Par_tr->A_prw[0];
		if(P==1)
			Apr=min(Par_tr->A_prw[0],Par_tr->A_prw[1]);
		if(P==2)
			Apr=Par_tr->A_prw[1];
		if(P==3)
			Apr=min(Par_tr->A_prw[1],Par_tr->A_prw[2]);
		if(P>=4)
			Apr=Par_tr->A_prw[2];

		if ((Par_tr->p_def1 || Par_tr->p_def2) && U10->Lb[i_max].n < 6 &&
                U10->Lb[i_max].n < GetNcan(Apr, Par_to) ) {//есть дефект и отметку в стробе не учитываем
			Par_tr->Ndef_pdr++;

			if (Par_tr->Ndef_pdr > Par_tr->Ndef_pdr_max)
				Par_tr->Ndef_pdr_max = Par_tr->Ndef_pdr;

#ifdef OLD_NEV_TO
			if (P == 0 || P == 1)
				Par_tr->Ndef[0]++;
			if (P == 2 || P == 3)
				Par_tr->Ndef[1]++;
			if (P == 4 || P == 5)
				Par_tr->Ndef[2]++;
#endif
            Prop_or_def4Weight(Par_to, SD_ob, SD, Par_tr, par_otm_jv,  Par_com,
                x_pr_i, y_pr_i, N, P, N_fr_max);

//-----------
		      F1_v = 0;
              F2_v = 0;
              F3_v = 0;
              F4_v = 0;
        } else {//отметку в стробе учитываем

        /*
         * Только выбранное продолжение исключается при
         * поиске продолжения других или завязке новых
         */
#ifndef OLD_NEV_TO
			if (P == 0 || P == 1)
				Par_tr->Ndef[0]+=Par_tr->Ndef_pdr;
			if (P == 2 || P == 3)
				Par_tr->Ndef[1]+=Par_tr->Ndef_pdr;
			if (P == 4 || P == 5)
				Par_tr->Ndef[2]+=Par_tr->Ndef_pdr;
#endif
		Par_tr->Ndef_pdr = 0;

        U10->Lb[i_max].p_u = 1;

        x = U10->Lb[i_max].x;
        y = U10->Lb[i_max].y;
        m = U10->Lb[i_max].zm;
        n = U10->Lb[i_max].zn;

        Par_tr->num_nbu += (U10->Lb[i_max].num_nbu > 0);

        t_pt = y * Par_to->Tstr + x * Par_to->Totsch;
        x_pt = Par_tr->x_pt;
        y_pt = Par_tr->y_pt;
//------------------------
#ifdef _PKOOI_O2
	  if (SD_ob->p_dno) {
		if(x == x_pt && y == y_pt)
			Par_tr->N_koor_podr++;
		else
			Par_tr->N_koor_podr = 0;
      }
#endif
//------------------------
        Par_tr->m = m;
        Par_tr->n = n;
        Par_tr->Sdelta_ti += SD->delta_ti[m][n];
        Par_tr->Sdelta_tj += SD->delta_tj[m][n];

        dL = sqrt(pow2(x - x_pt - SD->delta_tj[m][n]) + pow2(((y - y_pt - SD->delta_ti[m][n]) * Dxy)));

        if (P == 0 || P == 1)
            Par_tr->L[0] += dL;
        if (P == 2 || P == 3)
            Par_tr->L[1] += dL;
        if (P == 4 || P == 5)
            Par_tr->L[2] += dL;

        Sign_x = GET_SIGN(x - x_pt);
        Sign_y = GET_SIGN(y - y_pt);

        if (Par_tr->N == 2) {
            Par_tr->napr_x = Sign_x;
            Par_tr->napr_y = Sign_y;
        } else if (Par_tr->N > 2) {
            if (Sign_x == -Par_tr->napr_x &&
                    Par_tr->napr_x != 0) {
                Par_tr->cnt_napr_x++;
                Par_tr->napr_x = Sign_x;
            } else if (Par_tr->napr_x == 0) {
                Par_tr->napr_x = Sign_x;
            }
            if (Sign_y == -Par_tr->napr_y &&
                    Par_tr->napr_y != 0) {
                Par_tr->cnt_napr_y++;
                Par_tr->napr_y = Sign_y;
            } else if (Par_tr->napr_y == 0) {
                Par_tr->napr_y = Sign_y;
            }
        }
	if(Par_tr->p_per == 1 && Par_tr->x0 == 0 && Par_tr->y0 == 0){
		Par_tr->x0 = x;
		Par_tr->y0 = y;
	}
        Par_tr->x_pred = x_pt;
        Par_tr->y_pred = y_pt;
        Par_tr->ts_pred = Par_tr->t_sopr;
        Par_tr->x_pt = x;
        Par_tr->y_pt = y;
        Par_tr->Af = U10->Lb[i_max].Af;
        Par_tr->N_can = U10->Lb[i_max].n;
#ifdef _PKOOI_O2
		if (SD_ob->p_dno)
			Par_tr->A_pt = Par_tr->N_can;
		else
#endif
            Par_tr->A_pt = GetAmpl(Par_tr->N_can - 1, Par_to);

        if (N < MAX_KADR_1ST) {
            Par_tr->N_can_1st[N] = U10->Lb[i_max].n;
            Par_tr->Af_1st[N] = U10->Lb[i_max].Af;
        }

        Par_tr->Dx = U10->Lb[i_max].Dx;
        Par_tr->Dy = U10->Lb[i_max].Dy;
        Par_tr->n_pix = U10->Lb[i_max].n_pix;

        if (
#ifdef _PKOOI_O2
            !(

			SD_ob->p_ono ||

			SD_ob->p_dno) &&
#endif
                (P == 0 || P == 1))
            if (Par_tr->A_pt > Par_tr->A1_max)
                Par_tr->A1_max = Par_tr->A_pt;

		if (Par_tr->A_pt > Par_tr->A1_max)
                Par_tr->A1_max = Par_tr->A_pt;

        if (P == 0 || P == 1)
            if (!U10->Lb[i_max].pr_celepod.celepod)
                Par_tr->num_ne_celepod[0]++;
        if (P == 1 || P == 2 || P == 3)
            if (!U10->Lb[i_max].pr_celepod.celepod)
                Par_tr->num_ne_celepod[1]++;
        if (P == 3 || P == 4 || P == 5)
            if (!U10->Lb[i_max].pr_celepod.celepod)
                Par_tr->num_ne_celepod[2]++;

        t_sopr = t_pt + SD_ob->Tk_prev2 - Par_tr->t0;

        Par_tr->t_pt = t_pt;
        Par_tr->t_sopr = t_sopr;
#ifdef HIST_CAN_TO
        for (i = 0; i < Kn; i++)
            Par_tr->hist_can.cnt[i] += U10->Lb[i_max].hist_can.cnt[i];
#endif

        F1_v = Fmax1;
        F2_v = Fmax2;
        F3_v = Fmax3;
        F4_v = Fmax4;

        Set_par_otm_jv(Par_to, SD_ob, Par_tr, par_otm_jv, Par_tr->N_can, Par_tr->x_pt, Par_tr->y_pt, N, N_fr_max);
}
    }
    /* Конец структурного блока */
	break;
}

    STORE_DBL(F1, &F1_v);
    STORE_DBL(F2, &F2_v);
    STORE_DBL(F3, &F3_v);
    STORE_DBL(F4, &F4_v);
}

void
Sel_po_sb(sd_ob_t *SD_ob,sd_t *SD, Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv, par_to_t *Par_to,
    par_com_t *Par_com, KJV_t *KJV, par_JV_z_t *Par_JV, d_pr_t *D_pr,
    int *lost_KJV_cnt, buf_bao_v_t *BUF_BAO_V, char *Rab)
{
    int Nst, p_zap_pred_UPK = 0;

    if (Par_tr->x_pr < 0 || Par_tr->x_pr > Par_com->par_kadr.nx ||
	    Par_tr->y_pr < 0 || Par_tr->y_pr > Par_com->par_kadr.ny)
		    p_zap_pred_UPK = 1;

    if(Par_tr->Nsb_pdr > Par_to->Nsb_pdr_max || p_zap_pred_UPK) {

		if(Par_tr->P == 1 && Par_tr->P == 0){
			Par_tr->P = -1;
			snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
				 "Nsb=%d", Par_tr->Nsb_pdr);
			Par_tr->P_okr[20] = 1;
		}

		if(Par_tr->P == 2){
			Par_tr->P = 7;
			Par_tr->Nst = 1;
		}

		if(Par_tr->P == 3){
			Nst = Par_tr->Nst;
			Par_tr->P = 4;
            *lost_KJV_cnt += Selection(SD_ob, SD, Par_tr, par_otm_jv, Par_com, Par_to, KJV, Par_JV, BUF_BAO_V, Rab);
            D_pr->Nsb_sel++;
			if(Nst < Par_tr->Nst)
				Par_tr->Nst = 2;
			Par_tr->P = 7;
        }

		if(Par_tr->P == 4){
			Par_tr->P = 7;
			Par_tr->Nst = 2;
		}

		if(Par_tr->P == 5){
			Par_tr->P = 6;
            *lost_KJV_cnt += Selection(SD_ob, SD, Par_tr, par_otm_jv, Par_com, Par_to, KJV, Par_JV, BUF_BAO_V, Rab);
            D_pr->Nsb_sel++;
        }
    }
}

#ifdef _PKOOI_O2
void Recalc1(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, par_to_t *Par_to)
{
    /****************** ET.02.05 *******************/
    double t_sopr, A_pt;
    int x_pt, y_pt, N;
    double z;
			/* для наземной обработки*/
	double Sx,Sy, Sz,St,Sxt,Syt,St2,Sxt2,Syt2;
	double  St3,St4,SA,SAt,St_A,St2_A;
    double S,Ssigm;
//------------------------
    double qa, q1a, q2a, q3a, q4a;
    double S1a, S2a, S3a;
    double c0_p, c1_p;
    double za;
//------------------------
    if (Par_tr->iProp == 0 && Par_tr->Ndef_pdr == 0) {

        Par_tr->N_Recalc1++;
		Sz = Par_tr->Sz;
		Sx = Par_tr->Sx;
        Sy = Par_tr->Sy;
        St = Par_tr->St;
		Sxt = Par_tr->Sxt;
        Syt = Par_tr->Syt;
        St2 = Par_tr->St2;

		Sxt2 = Par_tr->Sxt2;
        Syt2 = Par_tr->Syt2;
        St3 = Par_tr->St3;

        St4 = Par_tr->St4;

		SA = Par_tr->SA;
        SAt = Par_tr->SAt;
        St_A = Par_tr->St_A;
        St2_A = Par_tr->St2_A;


        t_sopr = Par_tr->t_sopr;
		A_pt = Par_tr->A_pt;
        x_pt = Par_tr->x_pt;
        y_pt = Par_tr->y_pt;
		N = Par_tr->N;

        z = Par_to->z;


		Sz = z * Sz + 1;
		Sx = z * Sx + x_pt;
        Sy = z * Sy + y_pt;
        St = z * St + t_sopr;
		Sxt = z * Sxt + t_sopr * x_pt;
        Syt = z * Syt + t_sopr * y_pt;
        St2 = z * St2 + t_sopr * t_sopr;

		Sxt2 = z * Sxt2 + t_sopr * t_sopr * x_pt;
        Syt2 = z * Syt2 + t_sopr * t_sopr * y_pt;
        St3 = z * St3 + t_sopr * t_sopr * t_sopr;

        St4 = z * St4 + t_sopr * t_sopr * t_sopr * t_sopr;
		if (!SD_ob->p_dno) {
		    SA = SA + A_pt;
            SAt = SAt + A_pt* t_sopr;
            St_A = St_A + t_sopr;
            St2_A = St2_A + t_sopr * t_sopr;
		} else {
		    S = GetSigmA(DBL2INT(A_pt));
		    SA = SA + A_pt/(S*S);
            SAt = SAt + A_pt* t_sopr/(S*S);
            St_A = St_A + t_sopr/(S*S);
            St2_A = St2_A + t_sopr * t_sopr/(S*S);
		    Ssigm = Par_tr->Ssigm+1/(S*S);
		}

        Par_tr->a0_pred = Par_tr->a0;
        Par_tr->a1_pred = Par_tr->a1;
        Par_tr->b0_pred = Par_tr->b0;
        Par_tr->b1_pred = Par_tr->b1;

		//----------------------------------------------
       if (Par_tr->P == 0 || Par_tr->P == 1) {
            /* Отдельный коэфф. забывания для амплитуды (пока только для ФКПЧ) */
                za = Par_to->za;

            S1a = Par_tr->S1a;
            S2a = Par_tr->S2a;
            S3a = Par_tr->S3a;

            q1a = S1a * S3a - S2a * S2a;
            q2a = S2a - S1a * t_sopr;
            q3a = S3a - S2a * t_sopr;
            q4a = S3a - 2 * S2a * t_sopr + S1a * t_sopr * t_sopr;
            qa = 1 / (za * q1a + q4a);

            c0_p = Par_tr->c0;
            c1_p = Par_tr->c1;
            A_pt = Par_tr->A_pt;

            Par_tr->c0 = (c0_p * (za * q1a - t_sopr * q2a) + q3a * (A_pt - c1_p * t_sopr)) * qa;
            Par_tr->c1 = (c1_p * (za * q1a + q3a) + q2a * (c0_p - A_pt)) * qa;

            Par_tr->S1a = za * S1a + 1;
            Par_tr->S2a = za * S2a + t_sopr;
            Par_tr->S3a = za * S3a + t_sopr * t_sopr;
        }
	   //-----------------------------------------
        if (Par_tr->P == 0 || Par_tr->P == 1) {

            Par_tr->a0 = (Sx * St2 - Sxt * St)/(Sz * St2 - St * St);
            Par_tr->a1 = -(-Sz * Sxt + St * Sx)/(Sz * St2 - St * St);
			Par_tr->a2 = 0;
            Par_tr->b0 = (Sy * St2 - Syt * St)/(Sz * St2 - St * St);
            Par_tr->b1 = -(-Sz * Syt + St * Sy)/(Sz * St2 - St * St);
			Par_tr->b2 = 0;
        }
		if (Par_tr->P >= 2)
		{
		    if (Par_tr->N_Recalc1 < 2) {
				 Par_tr->a0 = (Sx * St2 - Sxt * St)/(Sz * St2 - St * St);
				 Par_tr->a1 = -(-Sz * Sxt + St * Sx)/(Sz * St2 - St * St);
				 Par_tr->a2 = 0;
				 Par_tr->b0 = (Sy * St2 - Syt * St)/(Sz * St2 - St * St);
				 Par_tr->b1 = -(-Sz * Syt + St * Sy)/(Sz * St2 - St * St);
				 Par_tr->b2 = 0;
			}
			else
				{
					Par_tr->a0 = poly0(Sx, Sxt, Sxt2, St, St2,  St3, St4, Sz);
					Par_tr->a1 = poly1(Sx, Sxt, Sxt2, St, St2,  St3, St4, Sz);
					Par_tr->a2 = poly2(Sx, Sxt, Sxt2, St, St2,  St3, St4, Sz);
					Par_tr->b0 = poly0(Sy, Syt, Syt2, St, St2,  St3, St4, Sz);
					Par_tr->b1 = poly1(Sy, Syt, Syt2, St, St2,  St3, St4, Sz);
					Par_tr->b2 = poly2(Sy, Syt, Syt2, St, St2,  St3, St4, Sz);
			    }
		}

		Par_tr->Sz = Sz;
		Par_tr->Sx = Sx;
        Par_tr->Sy = Sy;
        Par_tr->St = St;
		Par_tr->Sxt = Sxt;
        Par_tr->Syt = Syt;
        Par_tr->St2 = St2;

		Par_tr->Sxt2 = Sxt2;
        Par_tr->Syt2 = Syt2;
        Par_tr->St3 = St3;

        Par_tr->St4 = St4;

		Par_tr->SA = SA;
        Par_tr->SAt = SAt;
        Par_tr->St_A = St_A;
        Par_tr->St2_A = St2_A;
		if (SD_ob->p_dno)
			Par_tr->Ssigm = Ssigm;
    } else {
		if (SD_ob->p_dno)
			Par_tr->Ssigm = 0;
    }
}
#endif

void Recalc(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, par_to_t *Par_to)
{
    /****************** ET.02.05 *******************/
    double q, q1, q2, q3, q4;
    double qa, q1a, q2a, q3a, q4a;
    double S1, S2, S3, t_sopr, A_pt;
    double S1a, S2a, S3a;
    double a0_p, a1_p, b0_p, b1_p, c0_p, c1_p;
    int x_pt, y_pt;
    double z, za;

    if (Par_tr->iProp == 0) {
        S1 = Par_tr->S1;
        S2 = Par_tr->S2;
        S3 = Par_tr->S3;

        t_sopr = Par_tr->t_pr + SD_ob->Tk_prev2 - Par_tr->t0_pr;

        x_pt = Par_tr->x_pt;
        y_pt = Par_tr->y_pt;

        z = Par_to->z;

        q1 = S1 * S3 - S2 * S2;
        q2 = S2 - S1 * t_sopr;
        q3 = S3 - S2 * t_sopr;
        q4 = S3 - 2 * S2 * t_sopr + S1 * t_sopr * t_sopr;

        q = 1 / (z * q1 + q4);

        a0_p = Par_tr->a0;
        a1_p = Par_tr->a1;
        b0_p = Par_tr->b0;
        b1_p = Par_tr->b1;

        Par_tr->a0 = (a0_p * (z * q1 - t_sopr * q2) + q3 * (x_pt - a1_p * t_sopr)) * q; //Убрано вычитание 1
        Par_tr->b0 = (b0_p * (z * q1 - t_sopr * q2) + q3 * (y_pt - b1_p * t_sopr)) * q; //Убрано вычитание 1

        Par_tr->a1 = (a1_p * (z * q1 + q3) + q2 * (a0_p - x_pt)) * q; //Убрано вычитание 1
        Par_tr->b1 = (b1_p * (z * q1 + q3) + q2 * (b0_p - y_pt)) * q; //Убрано вычитание 1


        Par_tr->a0_pred = a0_p;
        Par_tr->a1_pred = a1_p;
        Par_tr->b0_pred = b0_p;
        Par_tr->b1_pred = b1_p;
        if (Par_tr->P == 0 || Par_tr->P == 1) {
            /* Отдельный коэфф. забывания для амплитуды (пока только для ФКПЧ) */
            if (SD->Tip_inf == FKP4_TINF)
                za = 0.9;
            else
                za = Par_to->za;

            S1a = Par_tr->S1a;
            S2a = Par_tr->S2a;
            S3a = Par_tr->S3a;

            q1a = S1a * S3a - S2a * S2a;
            q2a = S2a - S1a * t_sopr;
            q3a = S3a - S2a * t_sopr;
            q4a = S3a - 2 * S2a * t_sopr + S1a * t_sopr * t_sopr;
            qa = 1 / (za * q1a + q4a);

            c0_p = Par_tr->c0;
            c1_p = Par_tr->c1;
            A_pt = Par_tr->A_pt;

            Par_tr->c0 = (c0_p * (za * q1a - t_sopr * q2a) + q3a * (A_pt - c1_p * t_sopr)) * qa;
            Par_tr->c1 = (c1_p * (za * q1a + q3a) + q2a * (c0_p - A_pt)) * qa;

            Par_tr->S1a = za * S1a + 1;
            Par_tr->S2a = za * S2a + t_sopr;
            Par_tr->S3a = za * S3a + t_sopr * t_sopr;
        }

        Par_tr->S1 = z * S1 + 1;
        Par_tr->S2 = z * S2 + t_sopr;
        Par_tr->S3 = z * S3 + t_sopr * t_sopr;
    }
}

#define Napr_1 10
#define Napr_2 10
#ifdef _BAO_PI2
void
Per_pix_ugl(sd_t *SD, par_com_t *Par_com, double *a0, double *b0,
    double *a1,double *b1, double *a2, double *b2,
    int x_lev,int y_lev, int x_cen,int y_cen, double d_alfa,double d_beta)
{
	if (SD->Tip_inf != SPK_TINF) {
        if (SD->Tip_inf == FKP4_TINF) {
            *a0 += SD_ob->buf_upr_UPK_p2.Ncol_VL_fr;
            *b0 += SD_ob->buf_upr_UPK_p2.Nstr_VL_fr;
        }
        *a0 = x_lev + *a0 / d_x;
        *b0 = y_lev + *b0 / d_y;
        *a1 /= d_x;
        *b1 /= d_y;
        *a2 /= d_x;
        *b2 /= d_y;
	}

    *a0 = atan((*a0 - x_cen) * d_alfa);
    *b0 = atan((*b0 - y_cen) * d_beta * cos(*a0));

    *a1 *= d_alfa;
    *a2 *= d_alfa;

    *b1 *= -d_beta;
    *b2 *= -d_beta;

}
#else
void mulmatr(int n, int m, double* A, int n_B, int m_B, double* B, double* C);
void transmatr(int n, int m, double *M, double *M_t);
int inv3(double *A, double *B);
#endif

/* Возвращает 1, если в Cat_B нет места, иначе 0 */
int Write_B(sd_ob_t *SD_ob, sd_t *SD, Mb_t *Mb, Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv, Cat_B_t *CAT_B,
             Cat_B_pix_t *CAT_B_pix, par_to_t *Par_to,
             par_com_t *Par_com, par_com_t *Par_com_spk,
             int p, Q_per_t *Q_per, char *Rab)
{
    /*****Формирование предварительного или окончательного сообщения
    ***** ET.02.08   ET.02.14 **************/
    int i_b;
    double tend;
    int x0, y0, x_pt, y_pt;
    double a0, a1, b0, b1, a2, b2;
#ifdef _BAO_PI2
    int x_cen, y_cen, x_lev = 0, y_lev = 0;
    double d_alfa, d_beta, ti;
    double frag_M, frag_N;
#endif
	int n1, n2;
	double t2_max;
	int i, N_pt;
#ifndef _BAO_PI2
    double az, bet, Ncol, Nstr, x, y;
	int pazb, j;
	double psi_Z, psi_Y;
	unsigned int Rab_len = 0;
	double *az_jv, *bet_jv, *x_jv, *y_jv;
	double *AT_t,  *AT, *B, *C, *CT, Koaz[3], Kobet[3];
	int  N_fr_max;
#ifdef _TEST_TIME
	struct tm  t_pred, t_itog;
	time_t ltime;
#endif
	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

	RABALLOC_0(AT_t, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(AT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(CT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(B, double, 3*3);
	RABALLOC_0(C, double, 3*3);
	RABALLOC_0(az_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(bet_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(x_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(y_jv, double, Notm_jv_max*N_fr_max);

#endif
    //********** v parametrax ?
    if (CAT_B->N_b >= N_B_max)
        return 1;
	if(Par_tr->p_per_vn){
		psi_Z = Par_tr->psi_Z;
		psi_Y = Par_tr->psi_Y;
	}
	else{
		psi_Z = Mb->psi_Z;
		psi_Y = Mb->psi_Y;
	}
#ifdef _BAO_PI2
    if (SD->Tip_inf == SPK_TINF) {
        x_cen = DBL2INT(Par_com->Nx_cen);
        y_cen = DBL2INT(Par_com->Ny_cen);
        d_alfa = Par_com->d_alfa;
        d_beta = Par_com->d_beta;
    } else {
        x_cen = DBL2INT(SD->Nx_cen_sh);
        y_cen = DBL2INT(SD->Ny_cen_sh);
        d_alfa = SD->d_alfa_sh;
        d_beta = SD->d_beta_sh;

        if (SD->Tip_inf == FKP4_TINF) {
            frag_M = Ny_upk;
            frag_N = Nx_max;
        } else {
            frag_M = Par_com->ny;
            frag_N = Par_com->nx;
        }

        x_lev = SD_ob->buf_upr_UPK_p2.Ncol_c -
            DBL2INT(frag_N / 2 / d_x);
        y_lev = SD_ob->buf_upr_UPK_p2.Nstr_c -
            DBL2INT(frag_M / 2 / d_y);
    }
#endif

    //*****************************
    x0 = Par_tr->x0;
    y0 = Par_tr->y0;
    x_pt = Par_tr->xend;
    y_pt = Par_tr->yend;
    tend = Par_tr->tend;

    //*************************
    if (p == 0) {
        a0 = Par_tr->a0_b[0];
        b0 = Par_tr->b0_b[0];
    } else {
        a0 = Par_tr->a0_b[0];
        b0 = Par_tr->b0_b[0];
    }
    a1 = Par_tr->a1_b[p];
    b1 = Par_tr->b1_b[p];
    a2 = Par_tr->a2_b[p];
    b2 = Par_tr->b2_b[p];

    //*******************************
    i_b = CAT_B->N_b;

    memset(&CAT_B_pix->par_b[i_b], 0, sizeof (CAT_B_pix->par_b[i_b]));
    memset(&CAT_B->par_b[i_b], 0, sizeof (CAT_B->par_b[i_b]));

    CAT_B_pix->par_b[i_b].nom_b = CAT_B_pix->par_b[i_b].nom_predv_soob = Par_tr->nom_tr;
    CAT_B_pix->par_b[i_b].t_obn = Par_tr->t0;
    CAT_B_pix->par_b[i_b].t_sopr = tend;

    //************* razbor Nst, p_d, t[0], t[1], t[2] ******
    if (Par_tr->P == 2) {
        CAT_B_pix->par_b[i_b].nom_stp = 1;
        CAT_B_pix->par_b[i_b].p_d = 1;
        if (Par_tr->Nst == 2) {
            CAT_B_pix->par_b[i_b].t[0] = Par_tr->t_end[0];
            CAT_B_pix->par_b[i_b].t[1] = 0;
            CAT_B_pix->par_b[i_b].t[2] = 0;
        }
    }
    if (Par_tr->Nst == 1 && Par_tr->P == 7) {
        //Траектория закончилась и была только 1 ступень
        CAT_B_pix->par_b[i_b].nom_stp = 1;
        CAT_B_pix->par_b[i_b].p_d = 1;
        CAT_B_pix->par_b[i_b].t[0] = Par_tr->t_end[0];
        CAT_B_pix->par_b[i_b].t[1] = 0;
        CAT_B_pix->par_b[i_b].t[2] = 0;
    }
    if (Par_tr->Nst == 2 && Par_tr->P == 7) {
        //Траектория закончилась и была 1 и 2 ступень
        CAT_B_pix->par_b[i_b].nom_stp = 2;
        CAT_B_pix->par_b[i_b].p_d = 2;
        CAT_B_pix->par_b[i_b].t[0] = Par_tr->t_end[0];
        CAT_B_pix->par_b[i_b].t[1] = Par_tr->t_end[1] - Par_tr->t_end[0];
        CAT_B_pix->par_b[i_b].t[2] = 0;

        if (Par_tr->p_shpk == 1) {
            CAT_B_pix->par_b[i_b].t_sopr = CAT_B_pix->par_b[i_b].t[0] + CAT_B_pix->par_b[i_b].t[1];
        }
    }
    if (Par_tr->Nst == 3 && Par_tr->P == 7) {
        //Траектория закончилась и была 1, 2 и 3 ступень
        CAT_B_pix->par_b[i_b].nom_stp = 3;
        CAT_B_pix->par_b[i_b].p_d = 3;
        CAT_B_pix->par_b[i_b].t[0] = Par_tr->t_end[0];
        CAT_B_pix->par_b[i_b].t[1] = Par_tr->t_end[1] - Par_tr->t_end[0];
        CAT_B_pix->par_b[i_b].t[2] = Par_tr->t_end[2] - Par_tr->t_end[1];
    }
#ifdef _TEST_TIME
	
	if(p == 0){
		 time(&ltime);
		 memcpy(&t_pred, localtime(&ltime), sizeof (struct tm));

		if (SD->Tip_inf == SPK_TINF) {
			CAT_B_pix->par_b[i_b].time_tr_sev.t_pred_s = Tm_in_DBL(t_pred);
			CAT_B_pix->par_b[i_b].time_tr_sev.t_itog_s = 0;
			CAT_B_pix->par_b[i_b].time_tr_sev.t0_sev_s = Par_tr->t0_sev;
			CAT_B_pix->par_b[i_b].time_tr_sev.t0_sis_s = Par_tr->tk0;
		}
		else {
			CAT_B_pix->par_b[i_b].time_tr_sev.t_pred_u = Tm_in_DBL(t_pred);
			CAT_B_pix->par_b[i_b].time_tr_sev.t_itog_u= 0;
			CAT_B_pix->par_b[i_b].time_tr_sev.t0_sev_u = Par_tr->t0_sev;
			CAT_B_pix->par_b[i_b].time_tr_sev.t0_sis_u = Par_tr->tk0;
		}
		
	}
	else{//p = 1
		 time(&ltime);
		 memcpy(&t_itog, localtime(&ltime), sizeof (struct tm));

		if (SD->Tip_inf == SPK_TINF) {
			//CAT_B_pix->par_b[i_b].t_pred_s = Tm_in_DBL(t_pred);
			CAT_B_pix->par_b[i_b].time_tr_sev.t_itog_s = Tm_in_DBL(t_itog);
			/*CAT_B_pix->par_b[i_b].t0_sev_s = Par_tr->t0_sev;
			CAT_B_pix->par_b[i_b].t0_sis_s = Par_tr->tk0;*/
		}
		else {
			//CAT_B_pix->par_b[i_b].t_pred_u = Tm_in_DBL(t_pred);
			CAT_B_pix->par_b[i_b].time_tr_sev.t_itog_u= Tm_in_DBL(t_itog);
			/*CAT_B_pix->par_b[i_b].t0_sev_u = Par_tr->t0_sev;
			CAT_B_pix->par_b[i_b].t0_sis_u = Par_tr->tk0;*/
		}
	}
	memcpy(&CAT_B->par_b[i_b].time_tr_sev, &CAT_B_pix->par_b[i_b].time_tr_sev, sizeof(time_tr_sev_t));
#endif
    //*******************************************


    if (SD->Tip_inf == SPK_TINF) {
		CAT_B_pix->par_b[i_b].a1 = a1;
		CAT_B_pix->par_b[i_b].b1 = b1;
		CAT_B_pix->par_b[i_b].a2 = a2;
		CAT_B_pix->par_b[i_b].b2 = b2;
        CAT_B_pix->par_b[i_b].x0 = x0;
        CAT_B_pix->par_b[i_b].y0 = y0;
        CAT_B_pix->par_b[i_b].x_pt = x_pt;
        CAT_B_pix->par_b[i_b].y_pt = y_pt;
        CAT_B_pix->par_b[i_b].a0 = a0;
        CAT_B_pix->par_b[i_b].b0 = b0;
        CAT_B_pix->par_b[i_b].p_cam = 0;
        CAT_B_pix->par_b[i_b].p_cam1 = 0;
    } else {
        //************** peres4et v SHPK ***********
        if (SD->Tip_inf == FKP4_TINF) {
            x0 += SD_ob->buf_upr_UPK_p2.x_ug_f;
            y0 += SD_ob->buf_upr_UPK_p2.y_ug_f;
            x_pt += SD_ob->buf_upr_UPK_p2.x_ug_f;
            y_pt += SD_ob->buf_upr_UPK_p2.y_ug_f;
            a0 += SD_ob->buf_upr_UPK_p2.x_ug_f;
            b0 += SD_ob->buf_upr_UPK_p2.y_ug_f;
        }
#ifndef _BAO_PI2

		 N_pt = Par_tr->k_end[CAT_B_pix->par_b[i_b].nom_stp - 1];
			if (N_pt > Notm_jv_max * N_fr_max)
				N_pt = Notm_jv_max * N_fr_max;

        XMO_OH_2741(Par_com, y0, x0, psi_Z, psi_Y, &az, &bet, &pazb);
        XMO_OH_2732(Par_com_spk, az, bet, &Nstr, &Ncol, &pazb);
        CAT_B_pix->par_b[i_b].x0 = DBL2INT(Ncol);
        CAT_B_pix->par_b[i_b].y0 = DBL2INT(Nstr);
        XMO_OH_2741(Par_com, y_pt, x_pt, psi_Z, psi_Y, &az, &bet, &pazb);
        XMO_OH_2732(Par_com_spk, az, bet, &Nstr, &Ncol, &pazb);
        CAT_B_pix->par_b[i_b].x_pt = DBL2INT(Ncol);
        CAT_B_pix->par_b[i_b].y_pt = DBL2INT(Nstr);

	for(j = 0; j < N_pt; j++){
		y = par_otm_jv[j].y + (int)SD_ob->buf_upr_UPK_p2.y_ug_f;
		x = par_otm_jv[j].x + (int)SD_ob->buf_upr_UPK_p2.x_ug_f;
            XMO_OH_2741(Par_com, y, x,
                  psi_Z, psi_Y, &az, &bet, &pazb);
			XMO_OH_2732(Par_com_spk, az, bet, &Nstr, &Ncol, &pazb);

		y_jv[j] = Nstr;
		x_jv[j] = Ncol;
	}

	for(j = 0; j < N_pt; j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[j].t - par_otm_jv[0].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
    transmatr(N_pt, 3,  AT, AT_t);
    mulmatr(3, N_pt, AT_t, N_pt, 3, AT, B);
    inv3(B, C);
    mulmatr(3, 3, C, 3, N_pt, AT_t, CT);
    mulmatr(3, N_pt, CT,  N_pt, 1, x_jv, Koaz);
    mulmatr(3, N_pt, CT,  N_pt, 1, y_jv, Kobet);
	a0 = Koaz[0];
	a1 = Koaz[1];
	a2 = Koaz[2];

	b0 = Kobet[0];
	b1 = Kobet[1];
	b2 = Kobet[2];
        CAT_B_pix->par_b[i_b].a0 = a0;
        CAT_B_pix->par_b[i_b].b0 = b0;
        CAT_B_pix->par_b[i_b].a1 = a1;
        CAT_B_pix->par_b[i_b].b1 = b1;
        CAT_B_pix->par_b[i_b].a2 = a2;
        CAT_B_pix->par_b[i_b].b2 = b2;
#else
        CAT_B_pix->par_b[i_b].x0 = x_lev + DBL2INT(x0 / d_x);
        CAT_B_pix->par_b[i_b].y0 = y_lev + DBL2INT(y0 / d_y);
        CAT_B_pix->par_b[i_b].x_pt = x_lev + DBL2INT(x_pt / d_x);
        CAT_B_pix->par_b[i_b].y_pt = y_lev + DBL2INT(y_pt / d_y);
        CAT_B_pix->par_b[i_b].a0 = x_lev + a0 / d_x;
        CAT_B_pix->par_b[i_b].b0 = y_lev + b0 / d_y;
        CAT_B_pix->par_b[i_b].a1 /= d_x;
        CAT_B_pix->par_b[i_b].b1 /= d_y;
        CAT_B_pix->par_b[i_b].a2 /= d_x;
        CAT_B_pix->par_b[i_b].b2 /= d_y;
#endif

        CAT_B_pix->par_b[i_b].p_cam = (SD->Tip_inf == UPK_TINF)? 1: 2;
        CAT_B_pix->par_b[i_b].p_cam1 = CAT_B_pix->par_b[i_b].p_cam;
    }
    CAT_B_pix->par_b[i_b].p_soob = p;

    //********************************************
    CAT_B_pix->par_b[i_b].V = Par_tr->V;
    CAT_B_pix->par_b[i_b].R = Par_tr->R;
    CAT_B_pix->par_b[i_b].T = Par_tr->T;
    CAT_B_pix->par_b[i_b].Lr = Par_tr->Lr;
    CAT_B_pix->par_b[i_b].W_1st = Par_tr->W_1st;
    CAT_B_pix->par_b[i_b].pr_pbl = Par_tr->pr_pbl;
    CAT_B_pix->par_b[i_b].num_nbu = Par_tr->num_nbu;
    CAT_B_pix->par_b[i_b].num_nc_1st = Par_tr->num_ne_celepod[0];
    CAT_B_pix->par_b[i_b].cnt_napr_x = Par_tr->cnt_napr_x;
    CAT_B_pix->par_b[i_b].cnt_napr_y = Par_tr->cnt_napr_y;

    /*************** peres4et iz pix v ugli *******/
    //Новый пересчет:
#ifndef _BAO_PI2
    if (SD->Tip_inf == SPK_TINF) {
	    XMO_OH_2731(Par_com, (double)y0, (double)x0, &CAT_B->par_b[i_b].alfa0, &CAT_B->par_b[i_b].beta0, &pazb);
	    XMO_OH_2731(Par_com, (double)y_pt, (double)x_pt, &CAT_B->par_b[i_b].alfa_pt, &CAT_B->par_b[i_b].beta_pt, &pazb);
	} else {
	    XMO_OH_2741(Par_com, (double)y0, (double)x0, psi_Z, psi_Y, &CAT_B->par_b[i_b].alfa0, &CAT_B->par_b[i_b].beta0, &pazb);
	    XMO_OH_2741(Par_com, (double)y_pt, (double)x_pt, psi_Z, psi_Y, &CAT_B->par_b[i_b].alfa_pt, &CAT_B->par_b[i_b].beta_pt, &pazb);
	}
#else
    if (SD->Tip_inf != SPK_TINF) {
        x0 = CAT_B_pix->par_b[i_b].x0;
        y0 = CAT_B_pix->par_b[i_b].y0;
        x_pt = CAT_B_pix->par_b[i_b].x_pt;
        y_pt = CAT_B_pix->par_b[i_b].y_pt;
        a0 = CAT_B_pix->par_b[i_b].a0;
        b0 = CAT_B_pix->par_b[i_b].b0;
    }

    CAT_B->par_b[i_b].alfa0 = atan((x0 - x_cen) * d_alfa);
    CAT_B->par_b[i_b].alfa_pt = atan((x_pt - x_cen) * d_alfa);

    CAT_B->par_b[i_b].beta0 = atan((y0 - y_cen) * d_beta * cos(CAT_B->par_b[i_b].alfa0));
    CAT_B->par_b[i_b].beta_pt = atan((y_pt - y_cen) * d_beta * cos(CAT_B->par_b[i_b].alfa_pt));
#endif

    /* Не приведенные координаты для использования в ПРА НГЦ */
    CAT_B->par_b[i_b].x0 = CAT_B_pix->par_b[i_b].x0;
    CAT_B->par_b[i_b].y0 = CAT_B_pix->par_b[i_b].y0;
    CAT_B_pix->par_b[i_b].nev = Par_tr->nev;

    CAT_B->par_b[i_b].nom_b = CAT_B_pix->par_b[i_b].nom_b;
    CAT_B->par_b[i_b].t_obn = CAT_B_pix->par_b[i_b].t_obn;
    CAT_B->par_b[i_b].t_sopr = CAT_B_pix->par_b[i_b].t_sopr;
    CAT_B->par_b[i_b].t[0] = CAT_B_pix->par_b[i_b].t[0];
    CAT_B->par_b[i_b].t[1] = CAT_B_pix->par_b[i_b].t[1];
    CAT_B->par_b[i_b].t[2] = CAT_B_pix->par_b[i_b].t[2];
    CAT_B->par_b[i_b].p_cam = CAT_B_pix->par_b[i_b].p_cam;
    CAT_B->par_b[i_b].p_cam1 = CAT_B_pix->par_b[i_b].p_cam1;
    CAT_B->par_b[i_b].p_soob = CAT_B_pix->par_b[i_b].p_soob;
    CAT_B->par_b[i_b].nom_stp = CAT_B_pix->par_b[i_b].nom_stp;
    CAT_B->par_b[i_b].p_d = CAT_B_pix->par_b[i_b].p_d;
    CAT_B->par_b[i_b].p_blag = (CAT_B_pix->par_b[i_b].pr_pbl == 0)? 1: 0;

    CAT_B->par_b[i_b].Nsb_kdr = Par_tr->Nsb_kd;
    CAT_B->par_b[i_b].Nsb_fr = Par_tr->Nsb_fr;
    CAT_B->par_b[i_b].Nsb_po = Par_tr->Nsb_po;
    CAT_B->par_b[i_b].Nb_sli = Par_tr->Nb_sli;

    //-- начало траектории --------
    N_pt = Par_tr->k_end[0];
		if(Par_tr->p_per)
		N_pt = Par_tr->k_end[1];

		if (N_pt > Notm_jv_max * N_fr_max)
        N_pt = Notm_jv_max * N_fr_max;

    n1 = min(Napr_1 * N_fr_max, N_pt);

#ifndef _BAO_PI2
	for(j = 0; j < n1; j++){
		if(SD->Tip_inf == SPK_TINF)
		    XMO_OH_2731(Par_com, par_otm_jv[j].y, par_otm_jv[j].x,
			    &az, &bet, &pazb);
		else
            XMO_OH_2741(Par_com,
                par_otm_jv[j].y + SD_ob->buf_upr_UPK_p2.y_ug_f,
                par_otm_jv[j].x + SD_ob->buf_upr_UPK_p2.x_ug_f,
			    psi_Z, psi_Y, &az, &bet, &pazb);
		az_jv[j] = az;
		bet_jv[j] = bet;
	}
	for(j = 0; j < n1; j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[j].t -par_otm_jv[0].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
    transmatr(n1, 3,  AT, AT_t);
    mulmatr(3, n1, AT_t, n1, 3, AT, B);
    inv3(B, C);
    mulmatr(3, 3, C, 3, n1, AT_t, CT);
    mulmatr(3, n1, CT,  n1, 1, az_jv, Koaz);
    mulmatr(3, n1, CT,  n1, 1, bet_jv, Kobet);
	a0 = Koaz[0];
	a1 = Koaz[1];
	a2 = Koaz[2];

	b0 = Kobet[0];
	b1 = Kobet[1];
	b2 = Kobet[2];
#else
    Polynom(&a0, &b0, &a1, &b1, &a2, &b2, &ti, Par_tr->t0, 0, n1, Par_tr->par_otm_jv);

    Per_pix_ugl(SD, Par_com, &a0, &b0, &a1, &b1, &a2, &b2, x_lev,y_lev,x_cen, y_cen, d_alfa, d_beta);
#endif

	CAT_B->par_b[i_b].a01 = a0;
    CAT_B->par_b[i_b].a11 = a1;
    CAT_B->par_b[i_b].a21 = a2;
    CAT_B->par_b[i_b].b01 = b0;
    CAT_B->par_b[i_b].b11 = b1;
    CAT_B->par_b[i_b].b21 = b2;

    //-- конец траектории --------
    N_pt = Par_tr->k_end[CAT_B_pix->par_b[i_b].nom_stp - 1];
     if (N_pt > Notm_jv_max * N_fr_max)
        N_pt = Notm_jv_max * N_fr_max;

    n2 = min(Napr_2 * N_fr_max, N_pt);

		t2_max = 0;
#ifndef _BAO_PI2
	for(i = 0, j = N_pt - n2; j < N_pt; i++,j++){

		if(SD->Tip_inf == SPK_TINF)
		    XMO_OH_2731(Par_com, par_otm_jv[j].y, par_otm_jv[j].x,
			    &az, &bet, &pazb);
		else
            XMO_OH_2741(Par_com,
                par_otm_jv[j].y + SD_ob->buf_upr_UPK_p2.y_ug_f,
                par_otm_jv[j].x + SD_ob->buf_upr_UPK_p2.x_ug_f,
			    psi_Z, psi_Y, &az, &bet, &pazb);

		az_jv[i] = az;
		bet_jv[i] = bet;
	}

	for(j = 0; j < n2; j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[N_pt - n2 + j].t - par_otm_jv[N_pt - 1].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
    transmatr(n2, 3,  AT, AT_t);
    mulmatr(3, n2, AT_t, n2, 3, AT, B);
    inv3(B, C);
    mulmatr(3, 3, C, 3, n2, AT_t, CT);
    mulmatr(3, n2, CT,  n2, 1, az_jv, Koaz);
    mulmatr(3, n2, CT,  n2, 1, bet_jv, Kobet);
	a0 = Koaz[0];
	a1 = Koaz[1];
	a2 = Koaz[2];

	b0 = Kobet[0];
	b1 = Kobet[1];
	b2 = Kobet[2];
#else

     for (i = N_pt - n2; i < N_pt; i++)
        t2_max = max(CAT_tr->par_otm_jv[i_tr * N_fr_max][i].t, t2_max);

    for (i = N_pt - n2; i < N_pt; i++)
        CAT_tr->par_otm_jv[i_tr * N_fr_max][i].t -= t2_max;

    Polynom(&a0, &b0, &a1, &b1, &a2, &b2, &ti, 0, N_pt - n2, n2, Par_tr->par_otm_jv);

    for (i = N_pt - n2; i < N_pt; i++)
        CAT_tr->par_otm_jv[i_tr * N_fr_max][i].t += t2_max;

    Per_pix_ugl(SD, Par_com, &a0, &b0, &a1, &b1, &a2, &b2, x_lev,y_lev,x_cen, y_cen, d_alfa, d_beta);
#endif

	CAT_B->par_b[i_b].a02 = a0;
    CAT_B->par_b[i_b].a12 = a1;
    CAT_B->par_b[i_b].a22 = a2;
    CAT_B->par_b[i_b].b02 = b0;
    CAT_B->par_b[i_b].b12 = b1;
    CAT_B->par_b[i_b].b22 = b2;

#ifdef HIST_CAN_TO
    CAT_B_pix->par_b[i_b].hist_can = Par_tr->hist_can;
#endif
    CAT_B->N_b++;
    CAT_B_pix->N_b = CAT_B->N_b;

    return 0;
}

void Zap_par_end(Par_tr_t *Par_tr, int i)
{

    Par_tr->xend = Par_tr->x_end[i];
    Par_tr->yend = Par_tr->y_end[i];
    Par_tr->a0end = Par_tr->a0_end[i];
    Par_tr->a1end = Par_tr->a1_end[i];
    Par_tr->b0end = Par_tr->b0_end[i];
    Par_tr->b1end = Par_tr->b1_end[i];
    Par_tr->tend = Par_tr->t_end[i];
    Par_tr->kend = Par_tr->k_end[i];
}

void Zap_par_end_st(Par_tr_t *Par_tr, int i)
{

    Par_tr->k_end[i] = Par_tr->N;
    Par_tr->x_end[i] = Par_tr->x_pt;
    Par_tr->y_end[i] = Par_tr->y_pt;
    Par_tr->t_end[i] = Par_tr->t_sopr;
    Par_tr->a0_end[i] = Par_tr->a0;
    Par_tr->b0_end[i] = Par_tr->b0;
    Par_tr->a1_end[i] = Par_tr->a1;
    Par_tr->b1_end[i] = Par_tr->b1;
}

void Zap_par_end_st_pred(Par_tr_t *Par_tr, int i)
{
    Par_tr->k_end[i] = Par_tr->k_start[i] - 1;
    Par_tr->t_end[i] = Par_tr->ts_pred;
    Par_tr->x_end[i] = Par_tr->x_pred;
    Par_tr->y_end[i] = Par_tr->y_pred;
    Par_tr->a0_end[i] = Par_tr->a0_pred;
    Par_tr->b0_end[i] = Par_tr->b0_pred;
    Par_tr->a1_end[i] = Par_tr->a1_pred;
    Par_tr->b1_end[i] = Par_tr->b1_pred;
}

#define D_NMIN_PBL 2

void Zav_1(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, par_to_t *Par_to,
           double F1, double F4)
{
    int Nmin, pr_nbu;

    /*****  ET.02.06 */
    if (Par_tr->Npr[0] > Par_to->Npr_max[0]) {
        Par_tr->P = -1;
        Par_tr->P_okr[0] = 1;
        snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
            "Npr=%d", Par_tr->Npr[0]);
    } else {
        Par_tr->W[0] += F1;
        Par_tr->W4 += F4;

        if (Par_tr->W[0] < Par_to->Wzav[0]) {
            Par_tr->P = -1;
            Par_tr->P_okr[1] = 1;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "Wz=%d", DBL2INT(Par_tr->W[0]));
        } else {
            pr_nbu = Par_tr->pr_pbl ||
                    (Par_tr->num_nbu > 0);
            Nmin = DBL2INT(Par_to->Nmin[0]) +
                    D_NMIN_PBL * pr_nbu;
#ifdef _NEW_JV
			if(Par_tr->flagJVpod)
				Nmin = Par_to->Nmin_jv;
#endif
            if (Par_tr->N == Nmin) {
                if (Par_tr->W[0] < Par_to->Wsopr[0]) {
                    Par_tr->P = -1;
                    Par_tr->P_okr[2] = 1;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "Ws=%d", DBL2INT(Par_tr->W[0]));
                } else {//----------
					/*if(Par_tr->Ndef[0] > 0){
					Par_tr->P = -1;
                    Par_tr->P_okr[21] = 1;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "Ndef=%d", DBL2INT(Par_tr->Ndef[0]));

					}//----------
					else*/{
                    Par_tr->Wmax[0] = Par_tr->W[0];
                    Par_tr->Wmax4 = Par_tr->W4;
                    Par_tr->K1max = Par_tr->N;
                    Par_tr->t1max = Par_tr->t_sopr;
#ifdef _PKOOI_O2
	                if (

						SD_ob->p_ono ||

						SD_ob->p_dno) {
					    Par_tr->A1_max = Par_tr->A_prw[0];
                    }
#endif
                    Zap_par_end_st(Par_tr, 0);
                    Par_tr->P = 1;
					}
                }
            }
        }
    }
}

void Sopr_1(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, par_to_t *Par_to, double F1, double F2, double F4)
{
    /*****  ET.02.07 */
		//----------
		if(Par_tr->Ndef_pdr_max > Par_to->N_def_pdr_max_vzm){
#ifndef OLD_NEV_TO
			if (Par_tr->N - Par_tr->Ndef_pdr - Par_tr->Ndef[0] > 10) {//Длинная цель
				Par_tr->Nst = 1;
				Zap_par_end(Par_tr, 0);
				Par_tr->P = 2;
				return;
			} else {
#endif
				Par_tr->P = -1;
				Par_tr->P_okr[21] = 1;
				snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
					"Ndef_pdr=%d", DBL2INT(Par_tr->Ndef_pdr_max));
#ifndef OLD_NEV_TO
			}
#endif
        }//----------
        Par_tr->W[0] += F1;
        Par_tr->W4 += F4;

    if (Par_tr->W[0] > Par_tr->Wmax[0]) {

        Par_tr->Wmax[0] = Par_tr->W[0];
        Par_tr->t1max = Par_tr->t_sopr;
        Par_tr->K1max = Par_tr->N;
	    Par_tr->A1_max = Par_tr->A_prw[0];
    }

    if (Par_tr->W4 > Par_tr->Wmax4) {
        /* Подтвердилась 1-я ст. */
        Par_tr->Wmax4 = Par_tr->W4;
        Par_tr->W[1] = 0;
        Zap_par_end_st(Par_tr, 0);
        Par_tr->k_start[0] = -1;
        Par_tr->x_start[0] = -1;
        Par_tr->y_start[0] = -1;
    }
    else
        if (Par_tr->Wmax4 - Par_tr->W4 > Par_to->W12per) {
                Par_tr->P = 2;
                if (Par_tr->k_start[0] == -1) {
                Par_tr->k_start[0] = Par_tr->N;
                Par_tr->x_start[0] = Par_tr->x_pt;
                Par_tr->y_start[0] = Par_tr->y_pt;
                }
          }
        else {
                Par_tr->k_start[0] = Par_tr->N;
                Par_tr->x_start[0] = Par_tr->x_pt;
                Par_tr->y_start[0] = Par_tr->y_pt;
                Zap_par_end_st_pred(Par_tr, 0);
                }
#ifdef _PKOOI_O2
	if(SD_ob->p_dno)
		if(Par_tr->N_koor_podr >= 24)
			Par_tr->P = -1;
#endif
}

int median(sd_t *SD, Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv, int k)
{
    int i, j, n, A_min, m[50], k_beg = k - 1, k_end;
	int N_fr_max;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

    k_end = Par_tr->N;
    if (k_end > Notm_jv_max * N_fr_max)
        k_end = Notm_jv_max * N_fr_max;
    if (k_beg >= k_end)
        k_beg = k_end - 1;
    n = k_end - k_beg;
    if (k_end - k_beg > 50)
        k_end = k_beg + 50;
    n = k_end - k_beg;

    for (i = k_beg, j = 0; i < k_end; i++, j++)
        m[j] = par_otm_jv[i].A;

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (m[j] < m[i]) {
                A_min = m[i]; m[i] = m[j]; m[j] = A_min;
            }

    A_min = (n % 2)? m[n / 2]: (m[n / 2 - 1] + m[n / 2]) / 2;

    return A_min;
}

void Zav_2(Par_tr_t *Par_tr, par_to_t *Par_to, double F2)
{
    /*****  ET.02.09 */
    int N2;
    if (Par_tr->Npr[1] > Par_to->Npr_max[1]) {
        Par_tr->Nst = 1;
        Zap_par_end(Par_tr, 0);
        Par_tr->P = 7;
//        snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
//            "Z2_Npr=%d", Par_tr->Npr[1]);
    } else {
        Par_tr->W[1] += F2;
        N2 = Par_tr->N - Par_tr->k_end[0];

        if (Par_tr->W[1] < Par_to->Wzav[1]) {
            Par_tr->Nst = 1;
            Zap_par_end(Par_tr, 0);
            Par_tr->P = 7;
//            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
//               "Z2_Wz=%d", DBL2INT(Par_tr->W[1]));
        } else {
            if (N2 == Par_to->Nmin[1]) {
                if (Par_tr->W[1] < Par_to->Wsopr[1]) {
                    Par_tr->Nst = 1;
                    Zap_par_end(Par_tr, 0);
                    Par_tr->P = 7;
//                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
//                        "Z2_Ws=%d", DBL2INT(Par_tr->W[1]));
                } else {
                    Par_tr->Wmax[1] = Par_tr->W[1];
                    Par_tr->kend = Par_tr->k_end[0];
                    Zap_par_end_st(Par_tr, 1);
                    Par_tr->P = 3;
                }
            }
        }
    }
}

void Sopr_2(sd_ob_t *SD_ob, Par_tr_t *Par_tr, par_to_t *Par_to, double F2, double F3)
{
    /*****  ET.02.10 */

	//----------
	if(Par_tr->Ndef_pdr_max > Par_to->N_def_pdr_max_vzm){
		Par_tr->Nst = 1;
		Zap_par_end(Par_tr, 0);
		Par_tr->P = 7;
		return;
	}//----------
#ifdef _PKOOI_O2
	if(SD_ob->p_dno)
		if(Par_tr->N_koor_podr >= 24){
			Par_tr->Nst = 1;
			Zap_par_end(Par_tr, 0);
			Par_tr->P = 7;
			return;}
#endif
    if (Par_tr->W[1] + F3 > Par_tr->SW23max) {

        Par_tr->SW23max = Par_tr->W[1] + F3;
        Par_tr->W[2] = F3;

        Par_tr->k_start[1] = Par_tr->N;
        Par_tr->x_start[1] = Par_tr->x_pt;
        Par_tr->y_start[1] = Par_tr->y_pt;

        Zap_par_end_st_pred(Par_tr, 1);
    } else {
        Par_tr->SW23max += F3;
        Par_tr->W[2] += F3;
        Par_tr->k_end[2] = Par_tr->N;
    }

    if (Par_tr->W[1] + F2 > Par_tr->SW23max) {
        Par_tr->SW23max = Par_tr->W[1] + F2;
        Par_tr->W[2] = 0;
        Zap_par_end_st(Par_tr, 1);
        Par_tr->k_start[1] = 1;
        Par_tr->x_start[1] = 0;
        Par_tr->y_start[1] = 0;
    }

    Par_tr->W[1] += F2;
    if (Par_tr->W[1] > Par_tr->Wmax[1])
        Par_tr->Wmax[1] = Par_tr->W[1];
    if (Par_tr->SW23max - Par_tr->W[1] > Par_to->W23per)
        Par_tr->P = 4;

}

void Zav_3(Par_tr_t *Par_tr, par_to_t *Par_to, double F3)
{
    /***** ET.02.11 */
    int N3;
    if (Par_tr->Npr[2] > Par_to->Npr_max[2]) {
        Par_tr->Nst = 2;
        Zap_par_end(Par_tr, 1);
        Par_tr->P = 7;
//        snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
//            "Z3_Npr=%d", Par_tr->Npr[2]);
    } else {
        Par_tr->W[2] += F3;
        N3 = Par_tr->N - Par_tr->k_end[1];

        if (Par_tr->W[2] <= Par_to->Wzav[2]) {
            Par_tr->Nst = 2;
            Zap_par_end(Par_tr, 1);
            Par_tr->P = 7;
//            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
//                "Z3_Wz=%d", DBL2INT(Par_tr->W[2]));
        } else {
            if (N3 == Par_to->Nmin[2]) {
                if (Par_tr->W[2] < Par_to->Wsopr[2]) {
                    Par_tr->Nst = 2;
                    Zap_par_end(Par_tr, 1);
                    Par_tr->P = 7;
//                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
//                        "Z3_Ws=%d", DBL2INT(Par_tr->W[2]));
                } else {
                    Par_tr->Wmax[2] = Par_tr->W[2];
                    Par_tr->kend = Par_tr->k_end[1];
                    Zap_par_end_st(Par_tr, 2);
                    Par_tr->P = 5;
                }
            }
        }
    }
}

void Sopr_3(sd_ob_t *SD_ob, Par_tr_t *Par_tr, par_to_t *Par_to, double F3)
{
    /***** ET.02.12 */
		//----------
		if(Par_tr->Ndef_pdr_max > Par_to->N_def_pdr_max_vzm){
			Par_tr->Nst = 2;
            Zap_par_end(Par_tr, 1);
			Par_tr->P = 7;
			return;
		}//----------
#ifdef _PKOOI_O2
	if(SD_ob->p_dno)
		if(Par_tr->N_koor_podr >= 24){
			Par_tr->Nst = 2;
			Zap_par_end(Par_tr, 1);
			Par_tr->P = 7;
			return;}
#endif
    Par_tr->W[2] += F3;
    if (Par_tr->W[2] > Par_tr->Wmax[2]) {
        Par_tr->Wmax[2] = Par_tr->W[2];
        Zap_par_end_st(Par_tr, 2);
    } else

        if (Par_tr->Wmax[2] - Par_tr->W[2] > Par_to->Wend)
            Par_tr->P = 6;

}

//#define K_CELEPOD_1NBU 5 /* Обратное к 0.2 */
//#define K_CELEPOD_1BU  2 /* Обратное к 0.5 */

/* Для селекции первой ступени по амплитуде с учетом
 * минимального номера канала отметок траектории и
 * благоприятности условий наблюдения
 */
#define C1_MIN_NBU 10       /* НБУ и есть отметки ниже 6 канала */
#define C1_MIN_BU_SLAB 5    /* БУ и есть отметки ниже 4 канала */
#define C1_MIN_BU 0         /* БУ и есть отметки из 4 или 5 канала */
//#define W_1ST_NBU -0.1
#define W_1ST_NBU -20.1
#define W_1ST_BU_SLAB -300
#define W_1ST_BU -500

#define RMIN_NBU 3.0
#define LRMAX_NBU_SPK 3.5

/* Селекция первой ступени по динамике веса */
#define W_1ST 0
#define Npad_1st 1
#define W_1st_lim2 -100.0

/* Возвращает 1, если в KJV нет места, иначе 0 */
int Selection(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, par_otm_jv_t *par_otm_jv,
    par_com_t *Par_com, par_to_t *Par_to, KJV_t *KJV, par_JV_z_t *Par_JV,
    buf_bao_v_t *BUF_BAO_V, char *Rab)
{
    //******* ET.02.13 **
    double V, R, T, L, Tmax, Vmax, Rmin, LRmax;
    double tn, tk;
    int xn, yn, xk, yk;
    int Nst, P, N_t;
    int N_t_fon;
    int n_okr, pr_nbu;
    double x_shift, y_shift, x_shift_st, y_shift_st;
    double Dxy;
    /* Обеспечение селекции по амплитуде */
    int i, k, Nk_1st;
    double W_1st = 0, c0_1st, c1_1st, Sigm_1st, A_fon_1st;
    double A_1st, SA_1st, Ssigm_1st, St_1st, St2_1st, SAt_1st;
    int k_celepod_1;
    double W_1st_lim;
    double a0, b0, a1, b1, a2, b2;
    double tpad, ti;
    int N_pt, p_soob, Nach_pt, Max_pt;
    double nevx, nevy, nev, Nev_max;
    int retKJV = 0;
	double  d_f, DF, Apr_1st, d_s, DS, W_1st_2;
	int N_s, nn_s, *Can_s, j, p_Can, n_Can;
	double A_s;
	int N_fr_max;
	unsigned int Rab_len = 0;
	to_str_jv_t *to_str_jv;
#ifndef _BAO_PI2
	int pazb;

	double *x_jv, *y_jv;
	double *AT_t,  *AT, *B, *C, *CT, Koaz[3], Kobet[3];
    double alfa, beta;
#endif

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

	if(SD->Tip_inf == SPK_TINF)
		to_str_jv = &SD_ob->to_str_jv_s;
	else
		to_str_jv = &SD_ob->to_str_jv_u;

#ifndef _BAO_PI2
	RABALLOC(AT_t, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC(AT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC(CT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC(B, double, 3*3);
	RABALLOC(C, double, 3*3);
	RABALLOC(x_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC(y_jv, double, Notm_jv_max*N_fr_max);
#endif
	RABALLOC(Can_s, int, 3);


    Dxy=Par_to->Dxy; // Dxy = (double)Par_com->par_kadr.nx / (double)Par_com->par_kadr.ny;

    n_okr = INT_MIN;
    P = Par_tr->P;
    Nst = Par_tr->Nst;
    if (Nst == 1) {
        tk = 0;
        xk = Par_tr->x0;
        yk = Par_tr->y0;
    } else {
        tk = Par_tr->t_end[Nst - 2];
        xk = Par_tr->x_end[Nst - 2];
        yk = Par_tr->y_end[Nst - 2];
    }
    tn = Par_tr->t_end[Nst - 1];
    xn = Par_tr->x_end[Nst - 1];
    yn = Par_tr->y_end[Nst - 1];

	x_shift = Par_tr->Sdelta_tj;
    y_shift = Par_tr->Sdelta_ti;
    if (Par_tr->P <= 2) {
        p_soob = 0;
        Nach_pt = 0;
    } else {
        p_soob = 1;
        Nach_pt = Par_tr->k_end[Nst - 2];
    }

    if (Nach_pt >= Notm_jv_max * N_fr_max) {
        /* Вышли за пределы накопленных данных, оставляем, что было */
		Max_pt = Notm_jv_max * N_fr_max;

        nev = Par_tr->nev;
        a0 = Par_tr->a0_b[p_soob];
        a1 = Par_tr->a1_b[p_soob];
        a2 = Par_tr->a2_b[p_soob];
        b0 = Par_tr->b0_b[p_soob];
        b1 = Par_tr->b1_b[p_soob];
        b2 = Par_tr->b2_b[p_soob];
    } else {

        Max_pt = Par_tr->k_end[Nst - 1];
        if (Max_pt > Notm_jv_max * N_fr_max)
            Max_pt = Notm_jv_max * N_fr_max;
        N_pt = Max_pt - Nach_pt;

#ifndef _BAO_PI2
	for(k = Par_tr->N_per, j = 0; k < Max_pt; k++, j++){
		y_jv[j] = par_otm_jv[k].y;
		x_jv[j] = par_otm_jv[k].x;
	}
	for(k = Par_tr->N_per, j = 0; k < Max_pt; k++, j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[k].t - par_otm_jv[Par_tr->N_per].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
    transmatr(Max_pt, 3,  AT, AT_t);
    mulmatr(3, Max_pt, AT_t, Max_pt, 3, AT, B);
    inv3(B, C);
    mulmatr(3, 3, C, 3, Max_pt, AT_t, CT);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, x_jv, Koaz);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, y_jv, Kobet);
	a0 = Koaz[0];
	a1 = Koaz[1];
	a2 = Koaz[2];

	b0 = Kobet[0];
	b1 = Kobet[1];
	b2 = Kobet[2];
#else

    Polynom(&a0, &b0, &a1, &b1, &a2, &b2, &ti, diff_t, Nach_pt, N_pt,
            Par_tr->par_otm_jv);
#endif
/***************************************************/
        nevx = 0;  nevy = 0; nev = 0;
		if(Par_tr->p_per == 0){

			for (i = Par_tr->N_per; i < Max_pt; i++) {
				ti = par_otm_jv[i].t - par_otm_jv[Par_tr->N_per].t;
#ifdef OLD_NEV_TO
				nevx += pow2(par_otm_jv[i].x - a0 - a1*ti - a2*ti *ti);
				nevy += pow2(par_otm_jv[i].y - b0 - b1*ti - b2*ti *ti);
#else
				nevx = pow2(par_otm_jv[i].x - a0 - a1*ti - a2*ti *ti);
				nevy = pow2(par_otm_jv[i].y - b0 - b1*ti - b2*ti *ti);
				nev +=  sqrt(nevx+ (nevy) * Dxy * Dxy);
#endif
			}
#ifdef OLD_NEV_TO
			nev = nevx / (Max_pt - Par_tr->N_per) + (nevy / (Max_pt - Par_tr->N_per)) * Dxy * Dxy;
#else
			nev = nev/(Max_pt - Par_tr->N_per);
#endif
		}
/***************************************************/
#ifndef _BAO_PI2
	for(j = 0; j < Max_pt; j++){
		y_jv[j] = par_otm_jv[j].y;
		x_jv[j] = par_otm_jv[j].x;
	}
	for(j = 0; j < Max_pt; j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[j].t - par_otm_jv[0].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
    transmatr(Max_pt, 3,  AT, AT_t);
    mulmatr(3, Max_pt, AT_t, Max_pt, 3, AT, B);
    inv3(B, C);
    mulmatr(3, 3, C, 3, Max_pt, AT_t, CT);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, x_jv, Koaz);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, y_jv, Kobet);
	a0 = Koaz[0];
	a1 = Koaz[1];
	a2 = Koaz[2];

	b0 = Kobet[0];
	b1 = Kobet[1];
	b2 = Kobet[2];
#else

    Polynom(&a0, &b0, &a1, &b1, &a2, &b2, &ti, diff_t, Nach_pt, N_pt,
            Par_tr->par_otm_jv);
#endif
      //  a0 -= Par_tr->Sdelta_tj;
      //  b0 -= Par_tr->Sdelta_ti;

        Par_tr->a0_b[p_soob] = a0;
        Par_tr->a1_b[p_soob] = a1;
        Par_tr->a2_b[p_soob] = a2;
        Par_tr->b0_b[p_soob] = b0;
        Par_tr->b1_b[p_soob] = b1;
        Par_tr->b2_b[p_soob] = b2;
    }
    Tmax = Par_to->Tmax[Nst - 1];
    Vmax = Par_to->Vmax[Nst - 1];
    Rmin = Par_to->Rmin[Nst - 1];
    LRmax = Par_to->LRmax[Nst - 1];

   	T = par_otm_jv[Max_pt - 1].t - par_otm_jv[0].t;

    V = sqrt(pow2(a1 + 2 * a2 * T - x_shift / T) +
        pow2((b1 + 2 * b2 * T - y_shift / T) * Dxy));

	x_shift_st = Par_tr->Sdelta_tj * (tn - tk)/T;
    y_shift_st = Par_tr->Sdelta_ti * (tn - tk)/T;

    R = sqrt(pow2(xn - xk - x_shift_st) + pow2((yn - yk - y_shift_st) * Dxy));

    L = Par_tr->L[Nst - 1];



    pr_nbu = Par_tr->pr_pbl ||
        (Par_tr->num_nbu > 0);

    if (P == 2 && Nst == 1) {
        tpad = Par_tr->t_end[0] - Par_tr->t1max;

        /* Уточнение порогов селекции для НБУ */
        if (SD->Tip_inf == SPK_TINF && pr_nbu) {
            if (Rmin < RMIN_NBU) Rmin = RMIN_NBU;
            if (LRmax > LRMAX_NBU_SPK) LRmax = LRMAX_NBU_SPK;
        }
        k_celepod_1 = (pr_nbu)? Par_to->K_CELEPOD_1NBU: Par_to->K_CELEPOD_1BU;

        /* Исключить контроль динамики амплитуды для ФКПЧ */
        if (
#ifdef _PKOOI_O2
           !(

//			SD_ob->p_ono ||

			SD_ob->p_dno) &&
#endif
                SD->Tip_inf == FKP4_TINF)
            Nk_1st = 0;
        else
            Nk_1st = min(Par_tr->K1max, MAX_KADR_1ST);

        /* Уточнение порогов селекции по номеру РОР */
        if (Par_tr->n_ror == 1)
            Tmax = 100;

//*********************************************

		if(Par_tr->Ndef[0] > Par_to->Ndef_max[0])
			P = -1;

#ifdef _NEW_JV
//------------  Доработка 2 по JV ----------
			if(Par_tr->flagJVpod == 0){
				 for(i = 0; i < to_str_jv->Nsis_b; i++){// п.4----tсис < ti < tсис + 60------
					for(j = 0; j < Par_tr->N; j++)
						 if(to_str_jv->par_jv[i].tsis_s < par_otm_jv[j].t &&
							par_otm_jv[j].t < to_str_jv->par_jv[i].tsis_s + Par_to->dT_sis1 &&
							par_otm_jv[j].y > to_str_jv->par_jv[i].imin && par_otm_jv[j].y < to_str_jv->par_jv[i].imax &&
							par_otm_jv[j].x > to_str_jv->par_jv[i].jmin && par_otm_jv[j].x < to_str_jv->par_jv[i].jmax){
								if(to_str_jv->par_jv[i].PrU == 2)
									Par_tr->flagJVpod = 2;//cброс, если строб в BUF_BAO_V временной
								else
									Par_tr->flagJVpod = 1;//в каталог KJV
										break;
						 }					
					 if(Par_tr->flagJVpod)						
						break;
				}
				 if(Par_tr->flagJVpod != 2){
					 for(i = 0; i < to_str_jv->Nsis_b; i++)// п.5----tсис + 60 < t0 < tсис + 90------
						 if(to_str_jv->par_jv[i].tsis_s + Par_to->dT_sis1 < Par_tr->t0 &&
							Par_tr->t0 < to_str_jv->par_jv[i].tsis_s + Par_to->dT_sis2 &&
							Par_tr->y0 > to_str_jv->par_jv[i].imin && Par_tr->y0 < to_str_jv->par_jv[i].imax &&
							Par_tr->x0 > to_str_jv->par_jv[i].jmin && Par_tr->x0 < to_str_jv->par_jv[i].jmax){

								Par_tr->flagJVpod = 2;//cброс
								break;
						 }
				 }
			}
					 		
//--------------------------------
#endif
		if(Par_tr->flagJVpod)
				P = -1;
#ifndef _NEW_JV
	 for(i = 0; i < to_str_jv->Nsis_b; i++){
		 if(to_str_jv->par_jv[i].tsis_s < Par_tr->t0 &&
			 Par_tr->t0 < to_str_jv->par_jv[i].tsis_s + t_pred_sis &&
			Par_tr->y0 > to_str_jv->par_jv[i].imin && Par_tr->y0 < to_str_jv->par_jv[i].imax &&
			Par_tr->x0 > to_str_jv->par_jv[i].jmin && Par_tr->x0 < to_str_jv->par_jv[i].jmax){

				P = -1;
				break;
		 }
		 else
			 P = P;
	 }
#endif

	 if(P != -1){
//*********************************************


       if(T < 100) //Сделать параметрами
		{	Nev_max=Par_to->Nev_max; }

		else
		{ Nev_max=Par_to->Nev_max_2; } //Использовать второй параметр

		 if (nev > Nev_max) {
               P = -1;
            n_okr = 18;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "NEV=%d", DBL2INT(nev));
		 }

        else if (k_celepod_1 * Par_tr->num_ne_celepod[0] >=
                Par_tr->k_end[0]) {
            P = -1;
            n_okr = 14;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "NNC=%d", Par_tr->num_ne_celepod[0]);
/*        } else if (nev > NEVmax) {
               P = -1;
            n_okr = 18;
            sprintf(Par_tr->Sms, "NEV=%d", DBL2INT(nev));
        }
       */
        } else if (T > Tmax) {
            P = -1;
            n_okr = 3;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "T=%d", DBL2INT(T));
        } else {
            if (V > Vmax) {
                P = -1;
                n_okr = 4;
                snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                    "V=%d", DBL2INT(V));
            } else {
                if (R < Rmin) {
                    P = -1;
                    n_okr = 5;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "R=%d", DBL2INT(R));
                } else if (L / R >= LRmax) {
                    P = -1;
                    n_okr = 16;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "L/R=%d", DBL2INT(L / R));
                } else if (Nst==1 && tpad >= Par_to->tpad_max) {
                        P= -1;
                        n_okr = 17;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
						"tpad=%d", DBL2INT(tpad));
                } else {


				 {//Селекция по росту амплитуды


					SA_1st=0; St_1st=0; St2_1st=0;
                    Ssigm_1st=0; SAt_1st=0;
                    if (Nk_1st - Npad_1st >= Par_to->Nmin[0])
                        Nk_1st = Nk_1st - Npad_1st;

                    A_s = 0;
                    for (k = 0; k < Par_to->Nmin[0]; k++) {
					A_s += GetAmpl(Par_tr->N_can_1st[k] - 1, Par_to);
					}
					A_s /= Par_to->Nmin[0];
					N_s = GetNcan(A_s, Par_to);
					nn_s = 0;

                    for (k = 0; k < Nk_1st; k++) {
					   if((nn_s < 2) && (Par_tr->N_can_1st[k] < N_s - 2)){
						   Can_s[nn_s] = k;
							nn_s++;
						   continue;
					   }

                       A_1st = GetAmpl(Par_tr->N_can_1st[k] - 1, Par_to);
                       Sigm_1st = GetSigm(Par_tr->N_can_1st[k] - 1, Par_to);
                       SA_1st += A_1st / (Sigm_1st * Sigm_1st);
                       Ssigm_1st += 1/(Sigm_1st * Sigm_1st);

                       A_s =( (k - nn_s) * A_s +  A_1st) / (k - nn_s + 1) ;
                    }

                    A_fon_1st = SA_1st / Ssigm_1st;

                    DF = 0;  d_f = 0;
                    N_t_fon = GetNcan(A_fon_1st, Par_to);
                    for (k = 0; k < Nk_1st; k++) {
					    p_Can = 0;
						for(j = 0; j < nn_s; j++)
							if(k == Can_s[j]){
								p_Can = 1;
								break;
							}
						if(p_Can)
								continue;
                       if(Par_tr->N_can_1st[k] == N_t_fon)
                        d_f = 0;
                       else  {
                        A_1st = GetAmpl(Par_tr->N_can_1st[k] - 1, Par_to);
                        Sigm_1st = GetSigm(Par_tr->N_can_1st[k] - 1, Par_to);
                        d_f = (A_1st - A_fon_1st) * (A_1st - A_fon_1st) /( 2 * (Sigm_1st * Sigm_1st));
                        }
                        DF += d_f;
                    }

                    SA_1st=0; Ssigm_1st=0; SAt_1st=0; St2_1st=0;
                    n_Can = 0;
                    for (k = 0; k < Nk_1st; k++) {
					  p_Can = 0;
					  for (j = 0; j < nn_s; j++)
                          if (k == Can_s[j]) {
								p_Can = 1;
								n_Can++;
								break;
                          }
                      if(p_Can)
                          continue;
                      A_1st = GetAmpl(Par_tr->N_can_1st[k] - 1, Par_to);
                      Sigm_1st = GetSigm(Par_tr->N_can_1st[k] - 1, Par_to);
                      SA_1st += A_1st / (Sigm_1st * Sigm_1st);
                      Ssigm_1st += 1/(Sigm_1st * Sigm_1st);

                      St_1st += (k - n_Can)/(Sigm_1st * Sigm_1st);
                      St2_1st += (k - n_Can) * (k - n_Can) / (Sigm_1st * Sigm_1st);
                      SAt_1st += A_1st * (k - n_Can) / (Sigm_1st * Sigm_1st);
                   }

                   c0_1st = (SA_1st * St2_1st - SAt_1st * St_1st) /
                        (Ssigm_1st * St2_1st - St_1st * St_1st);

                   c1_1st = (SAt_1st * Ssigm_1st - SA_1st * St_1st) /
                        (St2_1st * Ssigm_1st - St_1st * St_1st);

                   if (c1_1st < Par_to->C1_MIN)
                       c1_1st = Par_to->C1_MIN;

                   DS = 0; d_s = 0;
                   for (k = 0; k < Nk_1st; k++) {
                       Apr_1st = c0_1st + c1_1st * k;
                       N_t = GetNcan(Apr_1st, Par_to);
				       p_Can = 0;
                       for (j = 0; j < nn_s; j++)
                           if(k == Can_s[j]) {
                               p_Can = 1;
                               break;
                           }

                       if(Par_tr->N_can_1st[k] >= N_t || p_Can)
                           d_s = 0;
                       else {
                           A_1st = GetAmpl(Par_tr->N_can_1st[k] - 1, Par_to);
                           Sigm_1st = GetSigm(Par_tr->N_can_1st[k] - 1, Par_to);
                           d_s = (A_1st - Apr_1st) * (A_1st - Apr_1st) /( 2 * (Sigm_1st * Sigm_1st));
                       }
                       DS += d_s;
                   }

                   W_1st_2 = DF - DS;
                   W_1st_lim = W_1ST;

                   if (N_t_fon >= 5 && GetNcan(Par_tr->A1_max, Par_to) >= 6 &&
                       Par_tr->num_nbu == 0) {
						if (W_1st_2 < W_1st_lim2) {
							P = -1; n_okr = 15;
							snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
							"W1=%d", DBL2INT(W_1st_2));
						}
                   } else if (W_1st_2 < W_1st_lim) {
						P = -1; n_okr = 15;
						snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
						"W1=%d", DBL2INT(W_1st_2));
                   }

				  }

                }
            }
        }

        if(Par_tr->Nsb_kd + Par_tr->Nsb_fr + Par_tr->Nsb_po
			+ Par_tr->Nb_sli > Par_to->Nsb_max)
			P = -1;
		if(Par_tr->Nsb_sdv > Par_to->Nsdv_max)
			P = -1;

        if ((P != -1) && Par_tr->flagJVpod) {
            P = -1;
            n_okr = 19;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "JVP=%d", Par_tr->flagJVpod);
        }
}
        if (P != -1) {
            Nst = 2;
            Zap_par_end(Par_tr, 0);
        } else if (SD->Tip_inf == SPK_TINF
#ifdef _NEW_JV
            && Par_tr->flagJVpod != 2
#endif
                ) {
            if (KJV->Ntr < N_KJV_max) {
                KJV->par_tr[KJV->Ntr].nom_tr = Par_tr->nom_tr;
                KJV->par_tr[KJV->Ntr].Notm = Par_tr->k_end[0];
                KJV->par_tr[KJV->Ntr].t0 = Par_tr->t0;
                if (KJV->par_tr[KJV->Ntr].Notm > Notm_jv_max)
                    KJV->par_tr[KJV->Ntr].Notm = Notm_jv_max;
                for (i = 0; i < KJV->par_tr[KJV->Ntr].Notm; i++) {
                    KJV->par_tr[KJV->Ntr].par_otm[i] = par_otm_jv[i];
					if(KJV->par_tr[KJV->Ntr].par_otm[i].A == Kn)
						KJV->par_tr[KJV->Ntr].par_otm[i].A = Par_to->Amax[KJV->par_tr[KJV->Ntr].par_otm[i].A - 1];
					else
						KJV->par_tr[KJV->Ntr].par_otm[i].A = GetAmpl(KJV->par_tr[KJV->Ntr].par_otm[i].A - 1 , Par_to);
                }

#ifndef _BAO_PI2
				XMO_OH_2731(Par_com, (double)Par_tr->y0, (double)Par_tr->x0, &alfa, &beta, &pazb);
				KJV->par_tr[KJV->Ntr].C_Alpha = (float)alfa;
				KJV->par_tr[KJV->Ntr].C_Beta = (float)beta;
#else
				KJV->par_tr[KJV->Ntr].C_Alpha = (float)atan((Par_tr->x0 - Par_com->Nx_cen) * Par_com->d_alfa);
                KJV->par_tr[KJV->Ntr].C_Beta = (float)atan((Par_tr->y0 - Par_com->Ny_cen) * Par_com->d_beta *
					cos(KJV->par_tr[KJV->Ntr].C_Alpha));
#endif
				KJV->par_tr[KJV->Ntr].p_blag = (Par_tr->pr_pbl == 0)? 1: 0;

                KJV->par_tr[KJV->Ntr].p_sb = (Par_tr->Nsb_kd || Par_tr->Nsb_fr ||
					Par_tr->Nsb_pdr || Par_tr->Nsb_sdv);
#ifdef _TEST_TIME
				KJV->par_tr[KJV->Ntr].t0_jv = Par_tr->tk0;
				KJV->par_tr[KJV->Ntr].tk_jv = SD_ob->Tk_prev2;
#endif
                KJV->Ntr++;
            } else {
                retKJV = 1;
            }
        }
    }

    if (P == 4 && Nst == 2) {

       if (nev > Par_to->Nev_max_2) {
            P = 7;
            n_okr = 18;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "NEV=%d", DBL2INT(nev));
        } else if (T > Tmax) {
            P = 7;
            n_okr = 6;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "T=%d", DBL2INT(T));
        } else {
            if (V > Vmax) {
                P = 7;
                n_okr = 7;
                snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                    "V=%d", DBL2INT(V));
            } else {
                if (R < Rmin) {
                    P = 7;
                    n_okr = 8;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "R=%d", DBL2INT(R));
                } else if (L / R >= LRmax) {
                    P = 7;
                    n_okr = 9;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "L/R=%d", DBL2INT((L / R)));
                }
            }
        }

        if(Par_tr->Nsb_kd + Par_tr->Nsb_fr + Par_tr->Nsb_po
			+ Par_tr->Nb_sli > Par_to->Nsb_max)
			P = 7;
		if(Par_tr->Nsb_sdv > Par_to->Nsdv_max)
			P = 7;
		//----------
		if(Par_tr->Ndef[1] > Par_to->Ndef_max[1])
			P = 7;
		//----------
        if (P != 7) {
            Zap_par_end(Par_tr, 1);
            Nst = 3;
		} else {
            Zap_par_end(Par_tr, 0);
            Nst = 1;
        }
    }

    if (P == 6 && Nst == 3) {
        if (nev > Par_to->Nev_max_2) {
            P = 7;
            n_okr = 18;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "NEV=%d", DBL2INT(nev));
        } else if (T > Tmax) {
            P = 7;
            n_okr = 10;
            snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                "T=%d", DBL2INT(T));
        } else {
            if (V > Vmax) {
                P = 7;
                n_okr = 11;
                snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                    "V=%d", DBL2INT(V));
            } else {
                if (R < Rmin) {
                    P = 7;
                    n_okr = 12;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "R=%d", DBL2INT(R));
                } else if (L / R >= LRmax) {
                    P = 7;
                    n_okr = 13;
                    snprintf(Par_tr->Sms, sizeof (Par_tr->Sms),
                        "L/R=%d", DBL2INT((L / R)));
                }
            }
        }

        if(Par_tr->Nsb_kd + Par_tr->Nsb_fr + Par_tr->Nsb_po
			+ Par_tr->Nb_sli > Par_to->Nsb_max)
			P = 7;
		if(Par_tr->Nsb_sdv > Par_to->Nsdv_max)
			P = 7;
		//----------
		if(Par_tr->Ndef[2] > Par_to->Ndef_max[2])
			P = 7;
		//----------
        if (P != 7) {
            Zap_par_end(Par_tr, 2);
            Nst = 3;
            P = 7;
        } else {
            Zap_par_end(Par_tr, 1);
            Nst = 2;
        }
    }
    Par_tr->P = P;
    Par_tr->Nst = Nst;
    //*********************
    if (n_okr != INT_MIN)
        Par_tr->P_okr[n_okr] = 1;

    Par_tr->T = T;
    Par_tr->V = V;
    Par_tr->R = R;
    Par_tr->Lr = (R == 0) ? 100 : L / R;
    Par_tr->W_1st = W_1st;
    Par_tr->nev = nev;

    return retKJV;
}

int Nom_region(double sh, double dl, par_gospr_t *Par_gospr)
{
    int i;
    double D, delta;

    delta = 2 * 300 / 6371.0;

    if (sh >= Par_gospr->SHmin[11] - delta && sh <= Par_gospr->SHmax[11] + delta) {
        i = DBL2INT(Par_gospr->k[11] * (sh - Par_gospr->SHmin[11]) /
            Par_gospr->delta_sh);
        if (dl >= Par_gospr->DLmin[11][i] && dl <= Par_gospr->DLmax[11][i])
            return 1;
    }

    for (i = 18; i <= 23; i++)
        if (sh >= Par_gospr->SHmin[i] - delta && sh <= Par_gospr->SHmax[i] + delta &&
                dl >= Par_gospr->DLmin[i][0] - delta &&
                dl <= Par_gospr->DLmax[i][0] + delta)
            return 1;

    D = acos(sin(sh) * sin(Par_gospr->SHmax[33]) +
        cos(sh) * cos(Par_gospr->SHmax[33]) * cos(dl - Par_gospr->DLmax[33][0]));
    if (D <= delta / 2)
            return 1;

    for (i = 39; i <= 41; i++) {
        D = acos(sin(sh) * sin(Par_gospr->SHmax[i]) +
            cos(sh) * cos(Par_gospr->SHmax[i]) * cos(dl - Par_gospr->DLmax[i][0]));
        if (D <= delta / 2)
            return 1;
    }
    return 0;
}

int Zap_par_tr(sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, Cat_tr_t *CAT_tr, U10_t *U10, int i_tr, int i_lb, int *lost_tr_cnt,
			par_to_t *Par_to, Mb_t *Mb, buf_sli_t *BUF_SLI,
#ifdef _BAO_PI2
            int x_cen, int y_cen, double d_alfa, double d_beta, int x_lev, int y_lev,
#endif
			par_gospr_t *Par_gospr, buf_bao_v_t *BUF_BAO_V, par_JV_z_t *Par_JV)
{
    Par_tr_t *Par_tr;
    par_otm_jv_t *par_otm_jv;
    int /*k2start = 0,*/ c0, i;
    double Af, K2_pbl;
    /* Обеспечение расчета географических условий */
    int x0, y0;
    int pr_pbl = 0, pr, pr_nbu;
    double ef[3], alfa0, beta0, sh, dl;
    double drka, envka[3], A[9];
	int Ncan_min;
	int N_fr_max;
    int Nsopr_max_tinf;
    int JVpod;
	to_str_jv_t *to_str_jv;

#ifdef _TEST_TIME
	struct tm  t_sev;
	time_t ltime;
#endif

    if (U10->Lb[i_lb].p_u == 1)
        return 0;

#ifdef _PKOOI_O2
    if (SD_ob->p_dno)
        if (U10->Lb[i_lb].p_filt == 1)
            return 0;
#endif

#ifdef _EXP_1PIX
    /* По однопиксельным на сопровождение не ставить */
    if (U10->Lb[i_lb].n_pix == 1)
        return 0;
#endif

	if (SD->Tip_inf == SPK_TINF)
		to_str_jv = &SD_ob->to_str_jv_s;
	else
		to_str_jv = &SD_ob->to_str_jv_u;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

    Nsopr_max_tinf = Par_to->Ntr_max;
    if (Nsopr_max_tinf > Ncel_max)
        Nsopr_max_tinf = Ncel_max;

    JVpod = 0;

	for (i = 0; i < to_str_jv->Nsis_b; i++) {
#ifndef _NEW_JV
        if (to_str_jv->par_jv[i].tsis_s < SD_ob->Tk_prev2 &&
            SD_ob->Tk_prev2 < to_str_jv->par_jv[i].tsis_s + t_pred_sis &&
            U10->Lb[i_lb].y > to_str_jv->par_jv[i].imin && U10->Lb[i_lb].y < to_str_jv->par_jv[i].imax &&
			    U10->Lb[i_lb].x > to_str_jv->par_jv[i].jmin && U10->Lb[i_lb].x < to_str_jv->par_jv[i].jmax) {
            JVpod = 1;
#else
        if (to_str_jv->par_jv[i].tsis_s < SD_ob->Tk_prev2 + Par_to->dT_sis &&
            SD_ob->Tk_prev2 < to_str_jv->par_jv[i].tsis_s + Par_to->dT_sis2/*t_pred_sis*/ &&
            U10->Lb[i_lb].y > to_str_jv->par_jv[i].imin && U10->Lb[i_lb].y < to_str_jv->par_jv[i].imax &&
			    U10->Lb[i_lb].x > to_str_jv->par_jv[i].jmin && U10->Lb[i_lb].x < to_str_jv->par_jv[i].jmax) {
				JVpod = 1;
			if(to_str_jv->par_jv[i].tsis_s + Par_to->dT_sis1 < SD_ob->Tk_prev2 &&
										SD_ob->Tk_prev2 < to_str_jv->par_jv[i].tsis_s + Par_to->dT_sis2)
				JVpod = 2;//cброс из KJV (60-90sec)
#endif
            break;
		 }
    }


        if (!U10->Lb[i_lb].pr_celepod.celepod && JVpod == 0) {
                /*
                 * Постановка на сопровождение цели типа ЯВ, если первая точка -
                 * нецелеподобная отметка из канала > 6 c признаком ogrDxDy
                 */
#ifdef _PKOOI_O2
				if (!SD_ob->p_dno) {
#endif
					if (!(U10->Lb[i_lb].pr_celepod.ogrDxDy &&
						    U10->Lb[i_lb].n > 6))
						return 0;
#ifdef _PKOOI_O2
				} else {
					if (!(U10->Lb[i_lb].pr_celepod.ogrDxDy &&
						    U10->Lb[i_lb].n > 150))
						return 0;
				}
#endif
                JVpod = 1;
            }

            x0 = U10->Lb[i_lb].x;
            y0 = U10->Lb[i_lb].y;
#ifndef _BAO_PI2
	        if (SD->Tip_inf == SPK_TINF)
		        XMO_OH_2731(Par_com, (double)y0, (double)x0, &alfa0, &beta0, &pr_pbl);
	        else
		        XMO_OH_2741(Par_com, (double)y0, (double)x0, Mb->psi_Z, Mb->psi_Y, &alfa0, &beta0, &pr_pbl);
#else
            if (SD->Tip_inf != SPK_TINF) {
                x0 = x_lev + DBL2INT(x0 / d_x);
                y0 = y_lev + DBL2INT(y0 / d_y);
            }
            alfa0 = atan((x0 - x_cen) * d_alfa);
            beta0 = atan((y0 - y_cen) * d_beta * cos(alfa0));
#endif
            K2_pbl = Par_com->K2_pbl;
#ifndef _MultiCore
            /* На фильмах c не естественными фоновыми условиями - расширяем область ПБЛ */
            if (Mb->bukvaFU == 'b')
                K2_pbl *= 10000;
#endif
            Calc_pbl(Mb, K2_pbl, alfa0, beta0, &pr_pbl);

            pr_nbu = pr_pbl || (U10->Lb[i_lb].num_nbu > 0);
#ifdef _PKOOI_O2
			if (!SD_ob->p_dno) {
#endif
				if (pr_nbu == 1)
					Ncan_min = NCAN_MIN_NBU;
				else
					Ncan_min = Par_to->Ncan_min;
#ifdef _PKOOI_O2
			} else {
                Ncan_min = NCAN_MIN_DNO;
			}
#endif
            if (U10->Lb[i_lb].n >= Ncan_min) {
                if (!(i_tr < Nsopr_max_tinf)) { // Ncel_max
                    (*lost_tr_cnt)++;
                    return 0;
                }

                Par_tr = &CAT_tr->par_tr[i_tr];
                par_otm_jv = &CAT_tr->par_otm_jv[i_tr * N_fr_max][0];

                memset(Par_tr, 0, sizeof (Par_tr_t));
//                memset(&CAT_tr->par_otm_jv[i_tr * N_fr_max], 0, sizeof(CAT_tr->par_otm_jv[i_tr * N_fr_max]));

                Par_tr->flagJVpod = JVpod;

                Par_tr->tfon = Ncan_min;

                Par_tr->tk0 = SD_ob->Tk_prev2;
#ifdef _TEST_TIME
		 time(&ltime);
		 memcpy(&t_sev, localtime(&ltime), sizeof (t_sev));
		 Par_tr->t0_sev = Tm_in_DBL(t_sev);
#endif
                Par_tr->t_pt = Par_to->Tstr * (U10->Lb[i_lb].y) +
                    Par_to->Totsch * U10->Lb[i_lb].x;
                Par_tr->t0 = SD_ob->Tk_prev2 + Par_tr->t_pt;
                Par_tr->t0_pr = Par_tr->t0;


                Par_tr->x0 = U10->Lb[i_lb].x;
                Par_tr->x_pt = U10->Lb[i_lb].x;
                Par_tr->x_pr = U10->Lb[i_lb].x;
                Par_tr->x_pred = U10->Lb[i_lb].x;

                Par_tr->y0 = U10->Lb[i_lb].y;
                Par_tr->y_pt = U10->Lb[i_lb].y;
                Par_tr->y_pr = U10->Lb[i_lb].y;
                Par_tr->y_pred = U10->Lb[i_lb].y;

                Par_tr->pr_pbl = pr_pbl;
                Par_tr->num_nbu = (U10->Lb[i_lb].num_nbu > 0);

                //****************pod buryakovu********************
                E_OBR_M_03_10(BUF_SLI, Par_tr->t0, &drka, envka, A);
                linecross(alfa0, beta0, drka, envka, A, R_e, &pr, ef);
                perxsdr(ef, &sh, &dl);

                Par_tr->n_ror = Nom_region(
                    sh * 180 / M_PI, dl * 180 / M_PI, Par_gospr);

                Par_tr->Af = U10->Lb[i_lb].Af;
                Par_tr->N_can = U10->Lb[i_lb].n;
                Par_tr->Nst = 1;
#ifdef _PKOOI_O2
			    if (SD_ob->p_dno)
				    c0 = U10->Lb[i_lb].n;
                else
#endif
                    c0 = GetAmpl(Par_tr->N_can - 1, Par_to);

                Par_tr->c0 = c0;

                Par_tr->A_pr = Par_tr->c0;
                Par_tr->A_pt = Par_tr->c0;
                Par_tr->A_prw[0] = Par_tr->c0;
                Par_tr->A1_max = Par_tr->c0;

				Par_tr->a0 = U10->Lb[i_lb].x;  //Убрано +1
                Par_tr->b0 = U10->Lb[i_lb].y; //Убрано +1
                Par_tr->a0_pred = U10->Lb[i_lb].x; //Убрано +1
                Par_tr->b0_pred = U10->Lb[i_lb].y; //Убрано +1

                Par_tr->dx = Par_to->dstr[0].x;
                Par_tr->dy = Par_to->dstr[0].y;
                Par_tr->N = 1;

                Af = U10->Lb[i_lb].Af;

                Par_tr->W[0] = Af;
                Par_tr->W4 = Af;

                Par_tr->SW23max = INT_MIN;
                Par_tr->S1 = 1;
                Par_tr->S1a = 1;
                //************************
                Par_tr->Sdelta_tj = 0.0;
                Par_tr->Sdelta_ti = 0.0;

                Par_tr->cnt_napr_x = 0;
                Par_tr->cnt_napr_y = 0;
                Par_tr->napr_x = 0;
                Par_tr->napr_y = 0;
                //***************************

                Par_tr->Dx = U10->Lb[i_lb].Dx;
                Par_tr->Dy = U10->Lb[i_lb].Dy;
                Par_tr->n_pix = U10->Lb[i_lb].n_pix;

                par_otm_jv[0].da = Par_tr->dx;
                par_otm_jv[0].db= Par_tr->dy;
                par_otm_jv[0].t = Par_tr->t0;
                par_otm_jv[0].A = Par_tr->N_can;
                par_otm_jv[0].R = SD_ob->Rka;

                par_otm_jv[0].x = Par_tr->x_pt;
                par_otm_jv[0].y = Par_tr->y_pt;

                Par_tr->N_can_1st[0] = U10->Lb[i_lb].n;
                Par_tr->Af_1st[0] = U10->Lb[i_lb].Af;
#ifdef HIST_CAN_TO
				Par_tr->hist_can = U10->Lb[i_lb].hist_can;
#endif
#ifdef _PKOOI_O2
                Par_tr->N_Recalc1 = 0;
                /* Для наземной обработки*/
				if (

					SD_ob->p_ono ||

					SD_ob->p_dno) {
				    Par_tr->Sx = U10->Lb[i_lb].x;
				    Par_tr->Sy = U10->Lb[i_lb].y;
				    Par_tr->Sz = 1;
				    Par_tr->SA = c0;
				}
				if (SD_ob->p_dno) {
				    Par_tr->Ssigm = 1 / (GetSigmA(c0) * GetSigmA(c0));
				    Par_tr->SA = c0*Par_tr->Ssigm;
				}
#endif
//-----------------------------
				 if (SD->Tip_inf == SPK_TINF)
					Par_tr->Pvl_upk = 0;
				 if (SD->Tip_inf == UPK_TINF){
					Par_tr->Pvil_upk = 0;
					Par_tr->Pp_upk = 1;
				 }
	return 1;
				}
	return 0;
}

void Add_tr(sd_ob_t *SD_ob, sd_t *SD, Cat_tr_t *CAT_tr, U10_t *U10,
#ifdef _PKOOI_O2
			U10_t *U10_l, P_U10_t *P_U10_l,
#endif
			par_to_t *Par_to, Q_per_t *Q_per,
            par_com_t *Par_com, par_com_t *Par_com_spk, Mb_t *Mb, buf_sli_t *BUF_SLI, par_gospr_t *Par_gospr,
            H_t *H, b_pr_t *B_pr, buf_bao_v_t *BUF_BAO_V, par_JV_z_t *Par_JV)
{
    /****** Добавление новых траекторий в каталог CAT_tr ET.02.17 ********/
    Par_tr_t *Par_tr;
    par_otm_jv_t *par_otm_jv;
    int i, i_tr, i_lb, k2start = 0, k3start;
    int lost_tr_cnt = 0;
#ifdef _BAO_PI2
    int x_cen, y_cen;
    double d_alfa, d_beta;
    int x_lev = 0, y_lev = 0;
	double d_alfa, d_beta, a0_end, b0_end, x_pr, y_pr;
    double frag_M, frag_N;
#endif
    double x_pr, y_pr;
    double a0_end, b0_end;
#ifdef _PKOOI_O2
	int x_0, x_1, y_0, y_1, y_s, N_M, i_M, M_pr[16];
#endif
	double delta_t;
	double a1_end,b1_end,a2_end,b2_end, az, bet;
	int pazb, x_fr, y_fr, N_fr_max;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

#ifdef _BAO_PI2
    if (SD->Tip_inf == SPK_TINF) {
        x_cen = DBL2INT(Par_com->Nx_cen);
        y_cen = DBL2INT(Par_com->Ny_cen);
        d_alfa = Par_com->d_alfa;
        d_beta = Par_com->d_beta;
    } else {
        x_cen = DBL2INT(SD->Nx_cen_sh);
        y_cen = DBL2INT(SD->Ny_cen_sh);
        d_alfa = SD->d_alfa_sh;
        d_beta = SD->d_beta_sh;

        if (SD->Tip_inf == FKP4_TINF) {
            frag_M = Ny_upk;
            frag_N = Nx_max;
        } else {
            frag_M = Par_com->ny;
            frag_N = Par_com->nx;
        }

        x_lev = SD_ob->buf_upr_UPK_p2.Ncol_c -
            DBL2INT(frag_N / 2 / d_x);
        y_lev = SD_ob->buf_upr_UPK_p2.Nstr_c -
            DBL2INT(frag_M / 2 / d_y);
    }
#endif

    if (SD->Tip_inf == SPK_TINF) {
        i_tr = CAT_tr->N_tr;

        for (i_lb = 0; i_lb < U10->n_lb; i_lb++) {

	        if (Zap_par_tr(SD_ob, SD, Par_com, CAT_tr, U10, i_tr, i_lb, &lost_tr_cnt,Par_to, Mb, BUF_SLI,
#ifdef _BAO_PI2
                x_cen, y_cen, d_alfa, d_beta, x_lev, y_lev,
#endif
                    Par_gospr, BUF_BAO_V, Par_JV)) {
#ifdef _PKOOI_O2
		        if (SD_ob->p_dno) {
                    Par_tr = &CAT_tr->par_tr[i_tr];
                    y_0 = DBL2INT(Par_tr->y0 + 0.5) - Par_tr->dy / 2;
                    y_1 = DBL2INT(Par_tr->y0 + 0.5) + Par_tr->dy / 2;
                    x_0 = DBL2INT(Par_tr->x0 + 0.5) - Par_tr->dx / 2;
                    x_1 = DBL2INT(Par_tr->x0 + 0.5) + Par_tr->dx / 2;
	                i_M = 0; N_M= 0;
                    for (y_s = y_0; y_s <= y_1; y_s++)
                        Find_xy(SD_ob, SD, U10_l, P_U10_l, x_0, x_1, y_s, &N_M, M_pr, Par_com);

		        }
#endif

#ifdef _PKOOI_O2
				if (SD_ob->p_ono && SD_ob->nom_tr % N_nom_max == 0)
                    SD_ob->nom_tr = 0;
#endif
                CAT_tr->par_tr[i_tr].nom_tr = ++SD_ob->nom_tr;

                CAT_tr->N_tr++;
                i_tr++;
            }
        }//end po U10

    } else {//ne SPK
  if (Q_per->nom_tr != 0 /* Q не пустой */&& Q_per->p_zap_tr == 0 /* Из Q записи не было */ &&
      SD_ob->p_ok_per /* Перенацеливание закончилось успешно */) {
	if (Q_per->P_cam_na4 == 1) {//UPK -> FKP4

	i_tr = Q_per->i_tr;
	memcpy(&CAT_tr->par_tr[0], &CAT_tr->par_tr[i_tr], sizeof (Par_tr_t));

    CAT_tr->N_tr = 1;
	i_tr = 0;
    Par_tr = &CAT_tr->par_tr[i_tr];
    par_otm_jv = &CAT_tr->par_otm_jv[i_tr * N_fr_max][0];

	x_fr = SD_ob->buf_upr_UPK_p2.x_ug_f;
	y_fr = SD_ob->buf_upr_UPK_p2.y_ug_f;

	//Сделать как в ШПК
		delta_t = SD_ob->Tk_prev2 + Q_per->y_pt_u * (dT_k/Par_com->par_kadr.ny) - Q_per->t0 - Q_per->ts;
		x_pr = Q_per->x_pt_u + delta_t * (Q_per->a1_end + 2*Q_per->a2_end * Q_per->ts) +Q_per->a2_end*delta_t*delta_t;
		y_pr = Q_per->y_pt_u + delta_t * (Q_per->b1_end + 2*Q_per->b2_end * Q_per->ts) +Q_per->b2_end*delta_t*delta_t;

	//x_pr, y_pr - это прогноз в УПК

		Par_tr->p_per = 1;
		Par_tr->P = Q_per->P;
		Par_tr->Nst = Q_per->nom_stp;
		Par_tr->x0 -= x_fr;
		Par_tr->y0 -= y_fr;
		Par_tr->x_pt -= x_fr;
		Par_tr->y_pt -= y_fr;
		Par_tr->x_pr -= x_fr;
		Par_tr->y_pr -= y_fr;
		Par_tr->x_pred -= x_fr;
		Par_tr->y_pred -= y_fr;

        Par_tr->a0 -= x_fr;
        Par_tr->b0 -= y_fr;
        Par_tr->a0_pred -= x_fr;
        Par_tr->b0_pred -= y_fr;

        Par_tr->a1 = Q_per->a1_end + 2*Q_per->a2_end * Q_per->ts;
        Par_tr->b1 = Q_per->b1_end + 2*Q_per->b2_end * Q_per->ts;

		if(Par_tr->xend != 0)
			Par_tr->xend -= x_fr;

		if(Par_tr->yend != 0)
			Par_tr->yend -= y_fr;

		for(i = 0; i < 3; i++){
			if(Par_tr->x_end[i] != 0)
				Par_tr->x_end[i] -= x_fr;

			if(Par_tr->y_end[i] != 0)
				Par_tr->y_end[i] -= y_fr;
		}

		for(i = 0; i < 2; i++){
			if(Par_tr->x_start[i] != 0)
				Par_tr->x_start[i] -= x_fr;

			if(Par_tr->y_start[i] != 0)
				Par_tr->y_start[i] -= y_fr;
		}

		for(i = 0; i < 3; i++){
			if(Par_tr->a0_end[i] != 0)
				Par_tr->a0_end[i] -= x_fr;

			if(Par_tr->b0_end[i] != 0)
				Par_tr->b0_end[i] -= y_fr;
		}

		if(Par_tr->a0end != 0)
			Par_tr->a0end -= x_fr;

		if(Par_tr->b0end != 0)
			Par_tr->b0end -= y_fr;

		for(i = 0; i < Par_tr->N; i++){
			par_otm_jv[i].x -= x_fr;
			par_otm_jv[i].y -= y_fr;
		}
		/*Q_per->pr_zap_n_tr = Q_per->N_tr;*/
		Q_per->nom_tr = 0;

	} else {//   SPK->
        i_tr = 0;
        Par_tr = &CAT_tr->par_tr[i_tr];
        par_otm_jv = &CAT_tr->par_otm_jv[i_tr * N_fr_max][0];
        memset(Par_tr, 0, sizeof (Par_tr_t));

		Par_tr->p_per = 1;
        k3start = 0;
        if (Q_per->nom_stp == 2)
            k2start = 1;
        if (Q_per->nom_stp == 3)
            k3start = 1;

		delta_t = SD_ob->Tk_prev2 + Q_per->y_pt_sh * (dT_k/Par_com_spk->par_kadr.ny) - Q_per->t0 - Q_per->t_1st;

		x_pr = Q_per->x_pt_sh + delta_t * (Q_per->a1_sh + 2*Q_per->a2_sh * Q_per->t_1st) +Q_per->a2_sh*delta_t*delta_t;
		y_pr = Q_per->y_pt_sh + delta_t * (Q_per->b1_sh + 2*Q_per->b2_sh * Q_per->t_1st) +Q_per->b2_sh*delta_t*delta_t;

		XMO_OH_2731(Par_com_spk, y_pr, x_pr, &az, &bet, &pazb);

		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &y_pr, &x_pr, &pazb);


		a1_end = Q_per->a1_end;
		b1_end = Q_per->b1_end;
		a2_end = Q_per->a2_end;
		b2_end = Q_per->b2_end;


	if(	SD->Tip_inf != UPK_TINF){
		x_pr -= SD_ob->buf_upr_UPK_p2.x_ug_f;
		y_pr -= SD_ob->buf_upr_UPK_p2.y_ug_f;
	}

		Par_tr->x_pr = x_pr;
		Par_tr->y_pr = y_pr;

		a0_end = Par_tr->x_pr;
        b0_end = Par_tr->y_pr;

        CAT_tr->N_tr = 1;
        Par_tr->tk0 = SD_ob->Tk_prev2;//************
        Par_tr->nom_tr = Q_per->nom_tr;

       Par_tr->t0 = SD_ob->Tk_prev2 + Par_to->Tstr * y_pr +
            Par_to->Totsch * x_pr;
        Par_tr->t0_pr = SD_ob->Tk_prev2 + Par_to->Tstr * y_pr +
            Par_to->Totsch * x_pr;

        Par_tr->t_pt = Par_to->Tstr * y_pr +
            Par_to->Totsch * x_pr;

        Par_tr->x_pt = DBL2INT(Par_tr->x_pr);
        Par_tr->x_pred = Par_tr->x_pt;

        Par_tr->y_pt = DBL2INT(Par_tr->y_pr);
        Par_tr->y_pred = Par_tr->y_pt;

        Par_tr->c0 = Q_per->A_pr;
        Par_tr->A_pr = Q_per->A_pr;
        Par_tr->A_pt = Q_per->A_pr;
		Par_tr->N_can = GetNcan(Q_per->A_pr, Par_to);//------------------
        Par_tr->A1_max = Q_per->A1_max;
        Par_tr->A2 = Q_per->A_pr;
        Par_tr->A3 = Q_per->A_pr;
        Par_tr->a0 = x_pr;
        Par_tr->a1 = (a1_end + 2*a2_end *  (delta_t + Q_per->t_1st));
        Par_tr->b0 = y_pr;
        Par_tr->b1 = (b1_end + 2*b2_end * (delta_t + Q_per->t_1st));
        Par_tr->a0_pred = Par_tr->a0;
        Par_tr->a1_pred = Par_tr->a1;

        Par_tr->b0_pred = Par_tr->b0;
        Par_tr->b1_pred = Par_tr->b1;
        Par_tr->dx = Par_to->dstr_per[0].x;
        Par_tr->dy = Par_to->dstr_per[0].y;

        Par_tr->N = 1;
        Par_tr->Nst = Q_per->nom_stp;
        Par_tr->P = 2;

        Par_tr->SW23max = INT_MIN;

        Par_tr->k_start[0] = k2start;
        Par_tr->k_start[1] = k3start;
        Par_tr->x_end[0] = DBL2INT(Par_tr->x_pr);
        Par_tr->y_end[0] = DBL2INT(Par_tr->y_pr);

        Par_tr->S1 = 1;
        Par_tr->S1a = 1;

        par_otm_jv[0].da = Par_tr->dx;
        par_otm_jv[0].db= Par_tr->dy;
        par_otm_jv[0].t = Par_tr->t0;
        par_otm_jv[0].A = GetNcan(Par_tr->A_pr, Par_to);
        par_otm_jv[0].R = SD_ob->Rka;

        par_otm_jv[0].x = Par_tr->x_pt;
        par_otm_jv[0].y = Par_tr->y_pt;

        Par_tr->k_start[0] = Par_tr->N;
        Par_tr->x_start[0] = Par_tr->x_pt;
        Par_tr->y_start[0] = Par_tr->y_pt;

#ifdef _PKOOI_O2
        Par_tr->N_Recalc1 = 0;
#endif

        Par_tr->Nsb_kd = 0;
        Par_tr->Nb_sli = 0;
        Par_tr->Nsb_fr = 0;
        Par_tr->Nsb_po = 0;
        Par_tr->Nsb_pdr = 0;

		Par_tr->Nsb_sdv = 0;
		if(SD->P_sb_to.P_no_rez2)
        Par_tr->Nsb_sdv = 1;

        Par_tr->p_shpk = 1;
        Q_per->pr_zap_n_tr = Q_per->nom_tr;
        Q_per->nom_tr = 0;
        SD_ob->p_sdvUPK_prev2 = 0;
		}
	Q_per->p_zap_tr = 1;
    }
	else//без перенацеливания

    if (SD_ob->p_sdvUPK_prev2 == 0) {
        i_tr = CAT_tr->N_tr;

        for (i_lb = 0; i_lb < U10->n_lb; i_lb++) {


			if (Zap_par_tr(SD_ob, SD, Par_com, CAT_tr, U10, i_tr, i_lb, &lost_tr_cnt,Par_to, Mb, BUF_SLI,
#ifdef _BAO_PI2
                x_cen, y_cen, d_alfa, d_beta, x_lev, y_lev,
#endif
                    Par_gospr, BUF_BAO_V, Par_JV)) {
#ifdef _PKOOI_O2
		        if (SD_ob->p_dno) {
                    Par_tr = &CAT_tr->par_tr[i_tr];
                    y_0 = DBL2INT(Par_tr->y0 + 0.5) - Par_tr->dy / 2;
                    y_1 = DBL2INT(Par_tr->y0 + 0.5) + Par_tr->dy / 2;
                    x_0 = DBL2INT(Par_tr->x0 + 0.5) - Par_tr->dx / 2;
                    x_1 = DBL2INT(Par_tr->x0 + 0.5) + Par_tr->dx / 2;
	                i_M = 0; N_M= 0;
                    for (y_s = y_0; y_s <= y_1; y_s++)
                        Find_xy(SD_ob, SD, U10_l, P_U10_l, x_0, x_1, y_s, &N_M, M_pr, Par_com);

		        }
#endif
#ifdef _PKOOI_O2
				if (SD_ob->nom_tr % N_nom_max == 0) {
                    if (SD_ob->p_dno)
						SD_ob->nom_tr = N_nom_max;
                    else if (SD_ob->p_ono)
						SD_ob->nom_tr = 0;
				}
#endif
                CAT_tr->par_tr[i_tr].nom_tr = ++SD_ob->nom_tr;
                CAT_tr->N_tr++;
                i_tr++;
            }
        }//end po U10

#ifdef _PKOOI_O2
	    //Запись новых траекторий из U10_l
		if (SD_ob->p_dno) {
			for (i_lb = 0; i_lb < U10_l->n_lb; i_lb++) {

				if (Zap_par_tr(SD_ob, SD, Par_com, CAT_tr, U10_l, i_tr, i_lb,
					&lost_tr_cnt,Par_to, Mb, BUF_SLI,
#ifdef _BAO_PI2
                    x_cen, y_cen, d_alfa, d_beta, x_lev, y_lev,
#endif
                        Par_gospr, BUF_BAO_V, Par_JV)) {


                    if (SD_ob->nom_tr % N_nom_max == 0)
						SD_ob->nom_tr = N_nom_max;

					CAT_tr->par_tr[i_tr].nom_tr = ++SD_ob->nom_tr;

				    CAT_tr->N_tr++;

                    i_tr++;
				}
			}//end po U10_l
		}
#endif
    }

		}


    CHECK_LOST(SD->lost_tr, SD_ob->Nk, lost_tr_cnt);
}

/***************** ET.02.15 **********/
void Otbor_tr(sd_t *SD, par_to_t *Par_to, Cat_tr_t *CAT_tr)
{
    int i, i_d, i_tr, P_okr;
	int N_fr_max, Notm;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

    i_d = 0;
    CAT_tr->N_tr_okr = 0;
    for (i_tr = 0; i_tr < CAT_tr->N_tr; i_tr++) {
        if (CAT_tr->par_tr[i_tr].P != - 1 && CAT_tr->par_tr[i_tr].P != 7) {
            if (i_d == i_tr) {
                i_d++;
            } else {
                CAT_tr->par_tr[i_d] = CAT_tr->par_tr[i_tr];
                Notm = min(CAT_tr->par_tr[i_tr].N + 1, Notm_jv_max);
				memcpy(&CAT_tr->par_otm_jv[i_d * N_fr_max], &CAT_tr->par_otm_jv[i_tr * N_fr_max],
					sizeof (par_otm_jv_t) * Notm);
				i_d++;
            }
        } else if (CAT_tr->par_tr[i_tr].P == -1 && CAT_tr->par_tr[i_tr].N >= Par_to->Nmin[0]) {
            P_okr = 0;
            for (i = 0; i < NUM_P_OKR; i++)
                P_okr += CAT_tr->par_tr[i_tr].P_okr[i];

            if (P_okr && i_d < (Ncel_max - CAT_tr->N_tr_okr - 1)) {
                CAT_tr->par_tr[Ncel_max - CAT_tr->N_tr_okr - 1] = CAT_tr->par_tr[i_tr];

                CAT_tr->N_tr_okr++;
            }
        }
    }
    CAT_tr->N_tr = CAT_tr->N_tr_s = i_d;
}

void obr_sb_tr(sd_ob_t *SD_ob, sd_t *SD, par_to_t *Par_to, par_com_t *Par_com,
	Cat_tr_t *CAT_tr, buf_sli_t *BUF_SLI, U10_t *U10, P_U10_t *P_U10, Mb_t *Mb, unsigned char *Map_pix_def)
{
    int i_tr;
    Par_tr_t *Par_tr;
    par_otm_jv_t *par_otm_jv;
    double F1, F2, F3, F4;
	int N_fr_max;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

    for (i_tr = 0; i_tr < CAT_tr->N_tr; i_tr++) {
        Par_tr = &CAT_tr->par_tr[i_tr];
        par_otm_jv = &CAT_tr->par_otm_jv[i_tr * N_fr_max][0];
        Prognos(SD_ob, SD, Par_com, Par_to, Par_tr, par_otm_jv, Mb);
        Weight(Par_to, SD_ob, SD, U10, Par_tr,par_otm_jv, NULL, 0,
                &F1, &F2, &F3, &F4, Par_com, BUF_SLI, Map_pix_def);
	}
	Otbor_tr(SD, Par_to, CAT_tr);
}

/* Формирование пиксельной карты дефектных зон */
#define d_i 1
#define d_j 2
void Form_Map_pix_def(sd_t *SD, sd_ob_t *SD_ob, par_com_t *Par_com, par_target_t *Par_target, unsigned char *Map_pix_def)
{
    int i, j, n, k;
#ifdef _RASTR
    int ndef_min, ndef_max;
    int di, dj;
#endif
	int beg_y_range, Ny_range;
	int jmin, jmax;
	int i_fr = 0, j_fr = 0, im, bmap;
    int nx = Par_com->par_kadr.nx;

	/* Память карты обнулена при выделении */

	if (SD->Tip_inf == FKP4_TINF) {
		i_fr = SD_ob->buf_upr_UPK.y_ug_f;
		j_fr = SD_ob->buf_upr_UPK.x_ug_f;
	}
//********************************
	for (k = 0; k < SD->P_sb_to.Num_BM; k++) {
		beg_y_range = SD->P_sb_to.ra[k].beg_y_range;
		Ny_range = SD->P_sb_to.ra[k].Ny_range;

		    /* Учет фона прилегающих полос */
    if (k > 0) {
        beg_y_range -= NUM_STR_dopFON;
        Ny_range += NUM_STR_dopFON;
    }
    if (k < SD->P_sb_to.Num_BM - 1)
        Ny_range += NUM_STR_dopFON;

#ifdef _RASTR
    if (SD->Tip_inf != FKP4_TINF) {
        ndef_min = Par_target->N_def_beg[k];
        ndef_max = Par_target->N_def_end[k];
    } else {
        ndef_min = Par_target->N_def_beg[0];
        ndef_max = Par_target->N_def_end[SD->P_sb_to.Num_BM - 1];
    }
	for (n = ndef_min; n <= ndef_max; n++) {
		di = DBL2INT(SD->bij[k].bi0 + SD->bij[k].bi1 * Par_target->M_def[n].imin + SD->bij[k].bi2* Par_target->M_def[n].jmin + 0.5);
		dj = DBL2INT(SD->bij[k].bj0 + SD->bij[k].bj1 * Par_target->M_def[n].imin + SD->bij[k].bj2 * Par_target->M_def[n].jmin + 0.5);
		for (i = Par_target->M_def[n].imin + di - d_i; i <= Par_target->M_def[n].imax + di + d_i; i++) {
#else
	for (n = 0; n < Par_target->N_def; n++) {
		for (i = Par_target->M_def[n].imin; i <= Par_target->M_def[n].imax; i++) {
#endif
            im = i - i_fr;
			if (im >= beg_y_range && im < beg_y_range + Ny_range) {
				jmin = Par_target->M_def[n].jmin - j_fr; jmax = Par_target->M_def[n].jmax - j_fr;
#ifdef _RASTR
				jmin += dj - d_j; jmax += dj + d_j;
#endif
				if (jmin < 0) jmin = 0;
				if (jmax < 0) jmax = 0;
			    if (jmax >= nx) jmax = nx - 1;
				//сформировать новую карту (по 8 бит за раз)
                while (jmin <= jmax) {
                    j = (i * nx + jmin) >> 3;
                    bmap = (0xFF << (jmin % 8)) & 0xFF;
                    if ((jmin >> 3) == (jmax >> 3)) {
                        // Конец в том же байте
                        bmap &= (0xFF >> (7 - (jmax % 8)));
                    }
                    Map_pix_def[j] = bmap;
                    jmin += 8;
                    jmin &= ~0x7;
                }
			}//end im
		}//end i
	}//end n
	}//end k

}

void Map_h_z_R1(par_com_t *Par_com, H_t *H, toR1_t *R1)
{
    int i, m, n;

    memset(H, 0, sizeof (H_t));

    for (i = 0; i < R1->n_r; i++) {

			Get_mn(Par_com, R1->pix[i].x,R1->pix[i].y, &m, &n);

			if(H->z[m][n].h == 0)
				H->z[m][n].h = R1->pix[i].Af_i;
			else
				H->z[m][n].h = min(H->z[m][n].h, R1->pix[i].Af_i);

			if(H->z[m][n].k == 0)
				H->z[m][n].k = R1->pix[i].n;
			else
				H->z[m][n].k = min(H->z[m][n].k, R1->pix[i].n);
	}
}

void KARTA_NBU(sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, H_t *H){
	int i, j;
	int Nzx, Nzy, Nz;
    int k_min;

	k_min = Par_com->k_min;
#ifdef _PKOOI_O2
	if (SD_ob->p_dno)
	    k_min = 16;
#endif
	Nzx = Par_com->par_kadr.Nzo;
	Nzy = Par_com->par_kadr.Nzs;
	Nz = Nzx * Nzy;

    memset(SD->NBU, 0, sizeof (SD->NBU));

	for(i = 1; i < Nzx - 1; i++){
		if(H->z[0][i].k > k_min || H->z[0][i - 1].k > k_min || H->z[0][i + 1].k > k_min ||
			H->z[1][i].k > k_min || H->z[1][i - 1].k > k_min || H->z[1][i + 1].k > k_min)
			SD->NBU[0][i] = 1;
	}
		if(H->z[0][0].k > k_min || H->z[0][1].k > k_min ||
			H->z[1][0].k > k_min || H->z[1][ 1].k > k_min)
			SD->NBU[0][0] = 1;
		if(H->z[0][Nzx - 1].k > k_min || H->z[0][Nzx - 2].k > k_min ||
			H->z[1][Nzx - 1].k > k_min || H->z[1][Nzx - 2].k > k_min)
			SD->NBU[0][Nzx - 1] = 1;

	for(i = 1; i < Nzx - 1; i++){
		if(H->z[Nzy - 1][i].k > k_min || H->z[Nzy - 1][i - 1].k > k_min || H->z[Nzy - 1][i + 1].k > k_min ||
			H->z[Nzy - 2][i].k > k_min || H->z[Nzy - 2][i - 1].k > k_min || H->z[Nzy - 2][i + 1].k > k_min)
			SD->NBU[Nzy - 1][i] = 1;
	}
		if(H->z[Nzy - 1][0].k > k_min || H->z[Nzy - 1][1].k > k_min ||
			H->z[Nzy - 2][0].k > k_min || H->z[Nzy - 2][1].k > k_min)
			SD->NBU[Nzy - 1][0] = 1;
		if(H->z[Nzy - 1][Nzx - 1].k > k_min || H->z[Nzy - 1][Nzx - 2].k > k_min ||
			H->z[Nzy - 2][Nzx - 1].k > k_min || H->z[Nzy - 2][Nzx - 2].k > k_min)
			SD->NBU[Nzy - 1][Nzx - 1] = 1;

	for(i = 1; i < Nzy - 1; i++){
		if(H->z[i][0].k > k_min || H->z[i - 1][0].k > k_min || H->z[i + 1][0].k > k_min ||
			H->z[i][1].k > k_min || H->z[i - 1][1].k > k_min || H->z[i + 1][1].k > k_min)
			SD->NBU[i][0] = 1;
	}

	for(i = 1; i < Nzy - 1; i++){
		if(H->z[i][Nzx - 1].k > k_min || H->z[i - 1][Nzx - 1].k > k_min || H->z[i + 1][Nzx - 1].k > k_min ||
			H->z[i][Nzx - 2].k > k_min || H->z[i - 1][Nzx - 2].k > k_min || H->z[i + 1][Nzx - 2].k > k_min)
			SD->NBU[i][Nzx - 1] = 1;
	}

    for(i = 1; i < Nzy - 1; i++)
	    for(j = 1; j < Nzx - 1; j++){
		    if(H->z[i][j].k > k_min || H->z[i - 1][j].k > k_min || H->z[i + 1][j].k > k_min ||
			    H->z[i][j - 1].k > k_min || H->z[i - 1][j - 1].k > k_min || H->z[i + 1][j - 1].k > k_min ||
			    H->z[i][j + 1].k > k_min || H->z[i - 1][j + 1].k > k_min || H->z[i + 1][j + 1].k > k_min)
			    SD->NBU[i][j] = 1;
	    }
}

#ifdef _PKOOI_O2
void    Add_tr_SPK(sd_ob_t *SD_ob, sd_t *SD, Cat_tr_t *CAT_tr, Cat_tr_t *CAT_tr_spk,
        par_to_t *Par_to, par_com_t *Par_com, par_com_t *Par_com_spk,
        Mb_t *Mb, buf_sli_t *BUF_SLI, par_gospr_t *Par_gospr, H_t *H, b_pr_t *B_pr, buf_bao_v_t *BUF_BAO_V, par_JV_z_t *Par_JV, char *Rab)
{
int i, i1, j, i_tr, k;
	int x0, y0, x_pt, y_pt, N, x_fr = 0, y_fr = 0, N_fr_max;
	double az, bet, xt, yt;
	int pazb, pazb1;
	Par_tr_t *Par_tr;
    par_otm_jv_t *par_otm_jv;
	double *x_jv, *y_jv, tk;
	double *AT_t,  *AT, *B, *C, *CT, Koaz[3], Kobet[3];
	int Max_pt;
	unsigned int Rab_len = 0;
	double Sz, Sx , Sy , St ,Sxt , Syt , St2 , Sxt2 , Syt2 , St3 , St4 , t_sopr, z;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;
	RABALLOC_0(x_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(y_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(AT_t, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(AT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(CT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(B, double, 3*3);
	RABALLOC_0(C, double, 3*3);

	if(SD->Tip_inf == FKP4_TINF){
		y_fr = SD_ob->buf_upr_UPK.y_ug_f;
		x_fr = SD_ob->buf_upr_UPK.x_ug_f;
	}
	for(i1 = 0; i1 < CAT_tr_spk->N_tr; i1++){
				x0 = CAT_tr_spk->par_tr[i1].x0;
				y0 = CAT_tr_spk->par_tr[i1].y0;
				x_pt = CAT_tr_spk->par_tr[i1].x_pt;
				y_pt = CAT_tr_spk->par_tr[i1].y_pt;
				//Принятие решения о попадании цели в УПК
		        XMO_OH_2731(Par_com_spk, y0, x0, &az, &bet, &pazb);
		        XMO_OH_2742(Par_com, az, bet, SD_ob->buf_upr_UPK.psi_Z, SD_ob->buf_upr_UPK.psi_Y, &yt, &xt, &pazb);

		        XMO_OH_2731(Par_com_spk, y_pt, x_pt, &az, &bet, &pazb1);
		        XMO_OH_2742(Par_com, az, bet, SD_ob->buf_upr_UPK.psi_Z, SD_ob->buf_upr_UPK.psi_Y, &yt, &xt, &pazb1);

				if(pazb1 == 0 && pazb == 0){ //Если цель попала в УПК
					i_tr = CAT_tr->N_tr;
					memcpy(&CAT_tr->par_tr[i_tr], &CAT_tr_spk->par_tr[i1], sizeof (Par_tr_t));
					CAT_tr->N_tr++;
					//   SPK->
//-------------------------------------
		par_otm_jv = &CAT_tr->par_otm_jv[i_tr][0];
		Max_pt = CAT_tr->par_tr[i_tr].N;
	for(j = 0; j < Max_pt; j++){

		XMO_OH_2731(Par_com_spk, CAT_tr_spk->par_otm_jv[i1][j].y, CAT_tr_spk->par_otm_jv[i1][j].x, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		y_jv[j] = yt;
		x_jv[j] = xt;
		par_otm_jv[j].y = (int)y_jv[j] - y_fr;
		par_otm_jv[j].x = (int)x_jv[j] - x_fr;
		par_otm_jv[j].A = CAT_tr_spk->par_otm_jv[i1][j].A;

		tk = CAT_tr_spk->par_otm_jv[i1][j].t - (CAT_tr_spk->par_otm_jv[i1][j].y - 1) * Par_com_spk->Tstr - (CAT_tr_spk->par_otm_jv[i1][j].x - 1) * Par_com_spk->Totsch;
		par_otm_jv[j].t = tk + (par_otm_jv[j].y - 1) * Par_com->Tstr +  (par_otm_jv[j].x - 1) * Par_com->Totsch;
	}

//---------------------------------------
		Par_tr = &CAT_tr->par_tr[i_tr];

		Par_tr->t0 = par_otm_jv[0].t;
		//Пересчет x0 y0 xpt ypt x_pred y_pred x_pr y_pr xend yend
		XMO_OH_2731(Par_com_spk, Par_tr[i_tr].y0, Par_tr[i_tr].x0, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr[i_tr].y0 = (int)yt - y_fr;
		Par_tr[i_tr].x0 = (int)xt - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr[i_tr].y_pt, Par_tr[i_tr].x_pt, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr[i_tr].y_pt = (int)yt - y_fr;
		Par_tr[i_tr].x_pt = (int)xt - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr[i_tr].y_pred, Par_tr[i_tr].x_pred, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr[i_tr].y_pred = (int)yt - y_fr;
		Par_tr[i_tr].x_pred = (int)xt - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr[i_tr].y_pr, Par_tr[i_tr].x_pr, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr[i_tr].y_pr= (int)yt - y_fr;
		Par_tr[i_tr].x_pr = (int)xt - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr[i_tr].yend, Par_tr[i_tr].xend, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr[i_tr].yend = (int)yt - y_fr;
		Par_tr[i_tr].xend = (int)xt - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr[i_tr].b0end, Par_tr[i_tr].a0end, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr[i_tr].b0end = (int)yt - y_fr;
		Par_tr[i_tr].a0end = (int)xt - x_fr;

		//Пересчет x_end[] y_end[] a0_end[] b0_end[] x_start[] y_start[]
		for(j = 0; j < Par_tr[i_tr].Nst; j++){

			if( Par_tr[i_tr].x_end[j] != 0 && Par_tr[i_tr].y_end[j] != 0){
					XMO_OH_2731(Par_com_spk, Par_tr[i_tr].y_end[j], Par_tr[i_tr].x_end[j], &az, &bet, &pazb);
					XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
					Par_tr[i_tr].x_end[j] = (int)xt - x_fr;
					Par_tr[i_tr].y_end[j] = (int)yt - y_fr;
					XMO_OH_2731(Par_com_spk, Par_tr[i_tr].b0_end[j], Par_tr[i_tr].a0_end[j], &az, &bet, &pazb);
					XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
					Par_tr[i_tr].a0_end[j] = xt - x_fr;
					Par_tr[i_tr].b0_end[j] = yt - y_fr;
			}

			if( Par_tr[i_tr].x_start[j] != 0 && Par_tr[i_tr].y_start[j] != 0){
					XMO_OH_2731(Par_com_spk, Par_tr[i_tr].y_start[j], Par_tr[i_tr].x_start[j], &az, &bet, &pazb);
					XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
					Par_tr[i_tr].x_start[j] = (int)xt - x_fr;
					Par_tr[i_tr].y_start[j] = (int)yt - y_fr;
			}

		}

		//Пересчет a1_end[] b1_end[]
		for(i = 0; i < Par_tr[i_tr].Nst; i++){
			Max_pt =  Par_tr[i_tr].k_end[i];

			for(j = 0; j <  Max_pt; j++){
				AT[j * 3 + 0] = 1.0;
				AT[j * 3 + 1] = par_otm_jv[j].t - par_otm_jv[0].t;
				AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
			}
			transmatr(Max_pt, 3,  AT, AT_t);
			mulmatr(3, Max_pt, AT_t, Max_pt, 3, AT, B);
			inv3(B, C);
			mulmatr(3, 3, C, 3, Max_pt, AT_t, CT);
			mulmatr(3, Max_pt, CT,  Max_pt, 1, x_jv, Koaz);
			mulmatr(3, Max_pt, CT,  Max_pt, 1, y_jv, Kobet);

		Par_tr[i_tr].a1_end[i] = Koaz[1];
		Par_tr[i_tr].b1_end[i] = Kobet[1];

		}

		//Пересчет a0 a1 a2 b0 b1 b2 a0_pred a1_pred b0_pred b1_pred
		Max_pt = CAT_tr->par_tr[i_tr].N;

	for(j = 0; j <  Max_pt; j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[j].t - par_otm_jv[0].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
    transmatr(Max_pt, 3,  AT, AT_t);
    mulmatr(3, Max_pt, AT_t, Max_pt, 3, AT, B);
    inv3(B, C);
    mulmatr(3, 3, C, 3, Max_pt, AT_t, CT);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, x_jv, Koaz);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, y_jv, Kobet);

	Par_tr[i_tr].a0 = Koaz[0]; //Прогноз по второй степени
	Par_tr[i_tr].a1 = Koaz[1];
	Par_tr[i_tr].a2 = Koaz[2];

	Par_tr[i_tr].b0 = Kobet[0];
	Par_tr[i_tr].b1 = Kobet[1];
	Par_tr[i_tr].b2 = Kobet[2];

	Par_tr[i_tr].a0_pred = Koaz[0];
	Par_tr[i_tr].a1_pred = Koaz[1];

	Par_tr[i_tr].b0_pred = Kobet[0];
	Par_tr[i_tr].b1_pred = Kobet[1];

	//Пересчет a1end b1end
	Max_pt =  Par_tr[i_tr].kend;

	for(j = 0; j <  Max_pt; j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[j].t - par_otm_jv[0].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
	transmatr(Max_pt, 3,  AT, AT_t);
	mulmatr(3, Max_pt, AT_t, Max_pt, 3, AT, B);
	inv3(B, C);
	mulmatr(3, 3, C, 3, Max_pt, AT_t, CT);
	mulmatr(3, Max_pt, CT,  Max_pt, 1, x_jv, Koaz);
	mulmatr(3, Max_pt, CT,  Max_pt, 1, y_jv, Kobet);

	Par_tr[i_tr].a1end = Koaz[1];
	Par_tr[i_tr].b1end = Kobet[1];

	Par_tr[i_tr].S1 = 1;
	Par_tr[i_tr].S2 = 0;
	Par_tr[i_tr].S3 = 0;


	if(SD->Tip_inf == FKP4_TINF){
		k = 0;
		Max_pt = Par_tr[i_tr].N;
		for(j = 0; j < Max_pt; j++){
			par_otm_jv[k].t = CAT_tr_spk->par_otm_jv[j]->t;
			par_otm_jv[k].x = (int)x_jv[j] - x_fr;
			par_otm_jv[k].y = (int)y_jv[j] - y_fr;
			par_otm_jv[k].A = CAT_tr_spk->par_otm_jv[j]->A;
			k++;
			for(i = 0; i < MAX_FRAGM_FKP4 - 1; i++){
				par_otm_jv[k].t =par_otm_jv[k - 1].t + Par_to->dTk;
				par_otm_jv[k].x = (int)(Par_tr[i_tr].a0 + Par_tr[i_tr].a1 * par_otm_jv[k].t + Par_tr[i_tr].a2 * par_otm_jv[k].t * par_otm_jv[k].t);
				par_otm_jv[k].y = (int)(Par_tr[i_tr].b0 + Par_tr[i_tr].b1 * par_otm_jv[k].t + Par_tr[i_tr].b2 * par_otm_jv[k].t * par_otm_jv[k].t);
				par_otm_jv[k].A = CAT_tr_spk->par_otm_jv[j]->A;
				k++;
			}//i

	}//j

	}//FKP4_TINF

	if(SD->Tip_inf == FKP4_TINF)
		Par_tr[i_tr].N *= MAX_FRAGM_FKP4;

		N = Par_tr[i_tr].N;
	if ( CAT_tr->par_tr[i_tr].Nst == 1) {
        if (N == 1 * N_fr_max)
            i = 0;
        if (N == 2 * N_fr_max)
            i = 1;
        if (N >= 3 * N_fr_max)
            i = 2;

		Par_tr->dx = Par_to->dstr[i].x;
        Par_tr->dy = Par_to->dstr[i].y;

    } else {
        /* Попытка учесть ошибку прогноза при переходе ко 2-ой ступени */

        if (CAT_tr->par_tr[i_tr].Nst == 2) {
		    if (N - Par_tr->k_end[0]== 1 * N_fr_max)
			    i = 0;
		    if (N - Par_tr->k_end[0]== 2 * N_fr_max)
			    i = 1;
		    if (N - Par_tr->k_end[0] >= 3 * N_fr_max)
			    i = 2;

			Par_tr->dx = Par_to->dstr_12[i].x;
			Par_tr->dy = Par_to->dstr_12[i].y;
        } else {
		    if (N - Par_tr->k_end[1] == 1 * N_fr_max)
			    i = 0;
		    if (N - Par_tr->k_end[1] == 2 * N_fr_max)
			    i = 1;
		    if (N - Par_tr->k_end[1] >= 3 * N_fr_max)
			    i = 2;

			Par_tr->dx = Par_to->dstr[i].x;
			Par_tr->dy = Par_to->dstr[i].y;
        }

	}


		//-------------------
		Sz = 0;
		Sx = 0;
        Sy = 0;
        St = 0;
		Sxt = 0;
        Syt = 0;
        St2 = 0;

		Sxt2 = 0;
        Syt2 = 0;
        St3 = 0;

        St4 = 0;
        z = Par_to->z;
		Max_pt = CAT_tr->par_tr[i_tr].N;
	for(j = 0; j < Max_pt; j++){
	    t_sopr = par_otm_jv[j].t - par_otm_jv[0].t ;
        x_pt = par_otm_jv[j].x;
        y_pt = par_otm_jv[j].y;

		Sz = z * Sz + 1;
		Sx = z * Sx + x_pt;
        Sy = z * Sy + y_pt;
        St = z * St + t_sopr;
		Sxt = z * Sxt + t_sopr * x_pt;
        Syt = z * Syt + t_sopr * y_pt;
        St2 = z * St2 + t_sopr * t_sopr;

		Sxt2 = z * Sxt2 + t_sopr * t_sopr * x_pt;
        Syt2 = z * Syt2 + t_sopr * t_sopr * y_pt;
        St3 = z * St3 + t_sopr * t_sopr * t_sopr;

        St4 = z * St4 + t_sopr * t_sopr * t_sopr * t_sopr;
	}

Par_tr[i_tr].Sy = Sy;
Par_tr[i_tr].Sx = Sx;
Par_tr[i_tr].Syt = Syt;
Par_tr[i_tr].Sxt = Sxt;
Par_tr[i_tr].Syt2 = Syt2;
Par_tr[i_tr].Sxt2 = Sxt2;
Par_tr[i_tr].St = St;
Par_tr[i_tr].St2 = St2;
Par_tr[i_tr].St3 = St3;
Par_tr[i_tr].St4 = St4;
Par_tr[i_tr].Sz = Sz;

Par_tr[i_tr].t_sopr = t_sopr;
Par_tr[i_tr].p_per_vn = 1;
Par_tr[i_tr].Pvl_upk_etap=Par_tr->P;
Par_tr[i_tr].psi_Z = Mb->psi_Z;
Par_tr[i_tr].psi_Y = Mb->psi_Y;
Par_tr[i_tr].N_per = Par_tr[i_tr].N;
}
	}
}
#endif

void Zap_par_spk_upk(sd_ob_t *SD_ob, sd_t *SD, Par_tr_t *Par_tr, Par_tr_t *Par_tr_spk,
		par_otm_jv_t *par_otm_jv, par_otm_jv_t *par_otm_jv_spk,
        par_to_t *Par_to, par_com_t *Par_com, par_com_t *Par_com_spk,
        Mb_t *Mb, char *Rab)
{
    int i, j, k;
	int N, x_fr = 0, y_fr = 0, N_fr_max;
	double az, bet, xt, yt;
	int pazb;
	double *x_jv, *y_jv;
	double *AT_t,  *AT, *B, *C, *CT, Koaz[3], Kobet[3];
	int Max_pt;
	unsigned int Rab_len = 0;
	double Sz, Sx , Sy , St ,Sxt , Syt , St2 , Sxt2 , Syt2 , St3 , St4 , t_sopr, z;
	int x_pt, y_pt;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;
	RABALLOC_0(x_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(y_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(AT_t, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(AT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(CT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(B, double, 3*3);
	RABALLOC_0(C, double, 3*3);


	memcpy(Par_tr, Par_tr_spk, sizeof(Par_tr_t));

		XMO_OH_2731(Par_com_spk, Par_tr_spk->y0, Par_tr_spk->x0, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr->y0 = DBL2INT(yt) - y_fr;
		Par_tr->x0 = DBL2INT(xt) - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr_spk->y_pt, Par_tr_spk->x_pt, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr->y_pt = DBL2INT(yt) - y_fr;
		Par_tr->x_pt = DBL2INT(xt) - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr_spk->y_pred, Par_tr_spk->x_pred, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr->y_pred = DBL2INT(yt) - y_fr;
		Par_tr->x_pred = DBL2INT(xt) - x_fr;
		XMO_OH_2731(Par_com_spk, Par_tr_spk->y_pr, Par_tr_spk->x_pr, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		Par_tr->y_pr= DBL2INT(yt) - y_fr;
		Par_tr->x_pr = DBL2INT(xt) - x_fr;

		for(j = 0; j < Par_tr->Nst; j++){

			if( Par_tr_spk->x_end[j] != 0 && Par_tr_spk->y_end[j] != 0){
					XMO_OH_2731(Par_com_spk, Par_tr_spk->y_end[j], Par_tr_spk->x_end[j], &az, &bet, &pazb);
					XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
					Par_tr->x_end[j] = DBL2INT(xt) - x_fr;
					Par_tr->y_end[j] = DBL2INT(yt) - y_fr;
					XMO_OH_2731(Par_com_spk, Par_tr_spk->b0_end[j], Par_tr_spk->a0_end[j], &az, &bet, &pazb);
					XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
					Par_tr->a0_end[j] = xt - x_fr;
					Par_tr->b0_end[j] = yt - y_fr;
			}

			if( Par_tr_spk->x_start[j] != 0 && Par_tr_spk->y_start[j] != 0){
					XMO_OH_2731(Par_com_spk, Par_tr_spk->y_start[j], Par_tr_spk->x_start[j], &az, &bet, &pazb);
					XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
					Par_tr->x_start[j] = DBL2INT(xt) - x_fr;
					Par_tr->y_start[j] = DBL2INT(yt) - y_fr;
			}

		}

	Max_pt = Par_tr->N;
	for(j = 0; j < Max_pt; j++){

		XMO_OH_2731(Par_com_spk, par_otm_jv_spk[j].y, par_otm_jv_spk[j].x, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
		y_jv[j] = yt;
		x_jv[j] = xt;
		par_otm_jv[j].t = par_otm_jv_spk[j].t;
		par_otm_jv[j].y = DBL2INT(y_jv[j]) - y_fr;
		par_otm_jv[j].x = DBL2INT(x_jv[j]) - x_fr;
		par_otm_jv[j].A = par_otm_jv_spk[j].A;
	}
	for(j = 0; j <  Max_pt; j++){
		AT[j * 3 + 0] = 1.0;
		AT[j * 3 + 1] = par_otm_jv[j].t - par_otm_jv[0].t;
		AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
	}
    transmatr(Max_pt, 3,  AT, AT_t);
    mulmatr(3, Max_pt, AT_t, Max_pt, 3, AT, B);
    inv3(B, C);
    mulmatr(3, 3, C, 3, Max_pt, AT_t, CT);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, x_jv, Koaz);
    mulmatr(3, Max_pt, CT,  Max_pt, 1, y_jv, Kobet);

	Par_tr->a0 = Koaz[0]+Koaz[2] * Par_tr->t_sopr * Par_tr->t_sopr;
	Par_tr->a1 = Koaz[1];
	Par_tr->a2 = Koaz[2];

	Par_tr->b0 = Kobet[0]+Kobet[2] * Par_tr->t_sopr * Par_tr->t_sopr;//для прогноза по 1-й степени
	Par_tr->b1 = Kobet[1];
	Par_tr->b2 = Kobet[2];

	Par_tr->a0_pred = Par_tr->a0;
	Par_tr->a1_pred = Par_tr->a1;

	Par_tr->b0_pred = Par_tr->b0;
	Par_tr->b1_pred = Par_tr->b1;

			for(i = 0; i < Par_tr->Nst; i++){
				Max_pt =  Par_tr->k_end[i];

				for(j = 0; j <  Max_pt; j++){
					AT[j * 3 + 0] = 1.0;
					AT[j * 3 + 1] = par_otm_jv[j].t - par_otm_jv[0].t;
					AT[j * 3 + 2] = AT[j * 3 + 1] * AT[j * 3 + 1];
				}
				transmatr(Max_pt, 3,  AT, AT_t);
				mulmatr(3, Max_pt, AT_t, Max_pt, 3, AT, B);
				inv3(B, C);
				mulmatr(3, 3, C, 3, Max_pt, AT_t, CT);
				mulmatr(3, Max_pt, CT,  Max_pt, 1, x_jv, Koaz);
				mulmatr(3, Max_pt, CT,  Max_pt, 1, y_jv, Kobet);

				Par_tr->a1_end[Par_tr->Nst -1] = Koaz[1];

				Par_tr->b1_end[Par_tr->Nst -1] = Kobet[1];
			}
	Par_tr->xend = Par_tr->x_end[ Par_tr->Nst - 1]; //Не совсем корректно, пересичтать то что есть в ШПК
    Par_tr->yend = Par_tr->y_end[ Par_tr->Nst - 1];
    Par_tr->a0end = Par_tr->a0_end[ Par_tr->Nst - 1];
    Par_tr->a1end = Par_tr->a1_end[ Par_tr->Nst - 1];
    Par_tr->b0end = Par_tr->b0_end[ Par_tr->Nst - 1];
    Par_tr->b1end = Par_tr->b1_end[ Par_tr->Nst - 1];

	if(SD->Tip_inf == FKP4_TINF){
		k = 0;
		Max_pt = Par_tr->N;
		for(j = 0; j < Max_pt; j++){
			par_otm_jv[k].t = par_otm_jv_spk[j].t;
			par_otm_jv[k].x = DBL2INT(x_jv[j]) - x_fr;
			par_otm_jv[k].y = DBL2INT(y_jv[j]) - y_fr;
			par_otm_jv[k].A = par_otm_jv_spk[j].A;
			k++;
			for(i = 0; i < MAX_FRAGM_FKP4 - 1; i++){
				par_otm_jv[k].t =par_otm_jv[k - 1].t + Par_to->dTk;
				par_otm_jv[k].x = DBL2INT(Par_tr->a0 + Par_tr->a1 * par_otm_jv[k].t + Par_tr->a2 * par_otm_jv[k].t * par_otm_jv[k].t);
				par_otm_jv[k].y = DBL2INT(Par_tr->b0 + Par_tr->b1 * par_otm_jv[k].t + Par_tr->b2 * par_otm_jv[k].t * par_otm_jv[k].t);
				par_otm_jv[k].A = par_otm_jv_spk[j].A;
				k++;
			}//i

	}//j

	}//FKP4_TINF

	if(SD->Tip_inf == FKP4_TINF)
		Par_tr->N *= MAX_FRAGM_FKP4;

		N = Par_tr->N;
	if ( Par_tr->Nst == 1) {
        if (N == 1 * N_fr_max)
            i = 0;
        if (N == 2 * N_fr_max)
            i = 1;
        if (N >= 3 * N_fr_max)
            i = 2;

		Par_tr->dx = Par_to->dstr[i].x;
        Par_tr->dy = Par_to->dstr[i].y;

    } else {
        /* Попытка учесть ошибку прогноза при переходе ко 2-ой ступени */

        if (Par_tr->Nst == 2) {
		    if (N - Par_tr->k_end[0]== 1 * N_fr_max)
			    i = 0;
		    if (N - Par_tr->k_end[0]== 2 * N_fr_max)
			    i = 1;
		    if (N - Par_tr->k_end[0] >= 3 * N_fr_max)
			    i = 2;

			Par_tr->dx = Par_to->dstr_12[i].x;
			Par_tr->dy = Par_to->dstr_12[i].y;
        } else {
		    if (N - Par_tr->k_end[1] == 1 * N_fr_max)
			    i = 0;
		    if (N - Par_tr->k_end[1] == 2 * N_fr_max)
			    i = 1;
		    if (N - Par_tr->k_end[1] >= 3 * N_fr_max)
			    i = 2;

			Par_tr->dx = Par_to->dstr[i].x;
			Par_tr->dy = Par_to->dstr[i].y;
        }

	}



		//-------------------
		Sz = 0;
		Sx = 0;
        Sy = 0;
        St = 0;
		Sxt = 0;
        Syt = 0;
        St2 = 0;

		Sxt2 = 0;
        Syt2 = 0;
        St3 = 0;

        St4 = 0;
        z = Par_to->z;
		Max_pt = Par_tr->N;
	for(j = 0; j < Max_pt; j++){
	    t_sopr = par_otm_jv[j].t - par_otm_jv[0].t ;
        x_pt = par_otm_jv[j].x;
        y_pt = par_otm_jv[j].y;

		Sz = z * Sz + 1;
		Sx = z * Sx + x_pt;
        Sy = z * Sy + y_pt;
        St = z * St + t_sopr;
		Sxt = z * Sxt + t_sopr * x_pt;
        Syt = z * Syt + t_sopr * y_pt;
        St2 = z * St2 + t_sopr * t_sopr;

		Sxt2 = z * Sxt2 + t_sopr * t_sopr * x_pt;
        Syt2 = z * Syt2 + t_sopr * t_sopr * y_pt;
        St3 = z * St3 + t_sopr * t_sopr * t_sopr;

        St4 = z * St4 + t_sopr * t_sopr * t_sopr * t_sopr;
	}

Par_tr->Sy = Sy;
Par_tr->Sx = Sx;
Par_tr->Syt = Syt;
Par_tr->Sxt = Sxt;
Par_tr->Syt2 = Syt2;
Par_tr->Sxt2 = Sxt2;
Par_tr->St = St;
Par_tr->St2 = St2;
Par_tr->St3 = St3;
Par_tr->St4 = St4;
Par_tr->Sz = Sz;
//-----------------------------------

		Par_tr->S1 = 1;
		Par_tr->S2 = 0;
		Par_tr->S3 = 0;

		Par_tr->Pvl_upk_etap=Par_tr->P;

}

void
Form_str_jv(sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, par_com_t *Par_com_spk,
    buf_bao_v_t *BUF_BAO_V, par_JV_z_t *Par_JV, to_str_jv_t *to_str_jv,	Mb_t *Mb)
{

    int i, j, pazb;
    double x, y;
    double d_is, d_js;
    int P_NB, imin, jmin, imax, jmax;
    int i_fr = 0, j_fr = 0;

    if (SD->Tip_inf == FKP4_TINF) {
        i_fr = SD_ob->buf_upr_UPK.y_ug_f;
        j_fr = SD_ob->buf_upr_UPK.x_ug_f;
    }

    j = 0;
    for (i = 0; i < BUF_BAO_V->Nsis_b; i++) {

		if((BUF_BAO_V->par_buf_v[i].tsis_s - SD_ob->Tk) > 1.0)
			continue;

        if(SD->Tip_inf == SPK_TINF)
            XMO_OH_2732(Par_com_spk, BUF_BAO_V->par_buf_v[i].par_33.alfa,
                BUF_BAO_V->par_buf_v[i].par_33.beta, &y, &x, &pazb);
        else
            XMO_OH_2742(Par_com, BUF_BAO_V->par_buf_v[i].par_33.alfa,
                BUF_BAO_V->par_buf_v[i].par_33.beta, Mb->psi_Z, Mb->psi_Y, &y, &x, &pazb);

        d_is = Par_JV->dalfa/Par_com->di;
        d_js = Par_JV->dbeta/Par_com->dj;

        imin = DBL2INT(y - d_is) - i_fr;
        imax = DBL2INT(y + d_is) - i_fr;

        jmin = DBL2INT(x - d_js) - j_fr;
        jmax = DBL2INT(x + d_js) - j_fr;

        if (imin >= Par_com->par_kadr.ny || imax <= 0 ||
            jmin >= Par_com->par_kadr.nx || jmax <= 0)
            P_NB = 0;
        else {
            P_NB = 1;

            if (imin < 0)
                imin = 0;
            if (imax >= Par_com->par_kadr.ny)
                imax = Par_com->par_kadr.ny - 1;

            if (jmin < 0)
                jmin = 0;
            if (jmax >= Par_com->par_kadr.nx)
                jmax = Par_com->par_kadr.nx - 1;
        }
        if (P_NB == 0)
            continue;
        to_str_jv->par_jv[j].tsis_s = BUF_BAO_V->par_buf_v[i].tsis_s;
#ifdef _NEW_JV
		to_str_jv->par_jv[j].PrU = BUF_BAO_V->par_buf_v[i].PrU;
#endif
        to_str_jv->par_jv[j].P_NB = P_NB;
        to_str_jv->par_jv[j].imin = imin;
        to_str_jv->par_jv[j].imax = imax;
        to_str_jv->par_jv[j].jmin = jmin;
        to_str_jv->par_jv[j].jmax = jmax;
        j++;
        if (j == N_max_NB)
            break;
    }
    to_str_jv->Nsis_b = j;

#ifndef _MultiCore
    if (SD_ob->fout_ctrl.KJV)
        Print_str_jv(SD_ob, SD, to_str_jv, (SD_ob->Nk == 13));
#endif
}


void    Add_tr_SPK_vl(sd_ob_t *SD_ob, sd_t *SD, Cat_tr_t *CAT_tr, Cat_tr_t *CAT_tr_spk,
        par_to_t *Par_to, par_com_t *Par_com, par_com_t *Par_com_spk,U10_t *U10, P_U10_t *P_U10,
        Mb_t *Mb, char *Rab)
{
int i, i1, j, i_tr;
	int x_fr = 0, y_fr = 0, N_fr_max;
	double az, bet, xt, yt;
	int pazb, pazb1, Ncan;
	double *x_jv, *y_jv;
	double *AT_t,  *AT, *B, *C, *CT;
	unsigned int Rab_len = 0;
	int N_tr_1 = 0, *I_tr;
	int M_pr[M_pr_max], N_M;
    int x_0, x_1, y_0, y_1, y_s;
	int i_lb, i_max;

	N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;
	RABALLOC_0(x_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(y_jv, double, Notm_jv_max*N_fr_max);
	RABALLOC_0(AT_t, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(AT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(CT, double, 3*Notm_jv_max*N_fr_max);
	RABALLOC_0(B, double, 3*3);
	RABALLOC_0(C, double, 3*3);
	RABALLOC_0(I_tr, int, 50);

	if(SD->Tip_inf == FKP4_TINF){
		y_fr = SD_ob->buf_upr_UPK.y_ug_f;
		x_fr = SD_ob->buf_upr_UPK.x_ug_f;
	}


for(i = 0; i < CAT_tr_spk->N_tr; i++){
	    XMO_OH_2731(Par_com_spk, (double)CAT_tr_spk->par_tr[i].y_pr, (double)CAT_tr_spk->par_tr[i].x_pr, &az, &bet, &pazb);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb);
	    XMO_OH_2731(Par_com_spk, (double)CAT_tr_spk->par_tr[i].y_pt, (double)CAT_tr_spk->par_tr[i].x_pt, &az, &bet, &pazb1);
		XMO_OH_2742(Par_com, az, bet, Mb->psi_Z, Mb->psi_Y, &yt, &xt, &pazb1);
		if(pazb == 0 && pazb1 != 0)//если y_pr, x_pr в УПК, а y_pt, x_pt не в УПК
			CAT_tr_spk->par_tr[i].Pp_upk = 1;
		else
			CAT_tr_spk->par_tr[i].Pp_upk = 0;

		if(CAT_tr_spk->par_tr[i].Pp_upk && !CAT_tr_spk->par_tr[i].Pvl_upk)
			CAT_tr_spk->par_tr[i].Pvl_upk = 1;

	if(CAT_tr_spk->par_tr[i].Pvl_upk == 1){
		I_tr[N_tr_1++] = i;
		CAT_tr_spk->par_tr[i].Pvl_upk = 2;
	}
}

for(i = 0; i < N_tr_1; i++){//обработка траекторий влетевших в поле зрения УПК

	i1 = I_tr[i];
	i_tr = CAT_tr->N_tr;

	if(CAT_tr->par_tr[i1].p_per_vn)
		continue;

	Zap_par_spk_upk(SD_ob, SD, &CAT_tr->par_tr[i_tr], &CAT_tr_spk->par_tr[i1], CAT_tr->par_otm_jv[i_tr], CAT_tr_spk->par_otm_jv[i1],
        Par_to, Par_com, Par_com_spk, Mb, Rab);
	CAT_tr->par_tr[i_tr].Pvl_upk = 1;
	CAT_tr->N_tr++;

	  N_M = 0;

    y_0 = DBL2INT(CAT_tr->par_tr[i_tr].y_pr + 0.5) - CAT_tr->par_tr[i_tr].dy / 2;
    y_1 = DBL2INT(CAT_tr->par_tr[i_tr].y_pr + 0.5) + CAT_tr->par_tr[i_tr].dy / 2;
    x_0 = DBL2INT(CAT_tr->par_tr[i_tr].x_pr + 0.5) - CAT_tr->par_tr[i_tr].dx / 2;
    x_1 = DBL2INT(CAT_tr->par_tr[i_tr].x_pr + 0.5) + CAT_tr->par_tr[i_tr].dx / 2;

    for (y_s = y_0; y_s <= y_1; y_s++)
        Find_xy(SD_ob, SD, U10, P_U10, x_0, x_1, y_s, &N_M, M_pr, Par_com);

		Ncan = 0;
        for (j = 0; j < N_M; j++) {
            i_lb = M_pr[j];
			U10->Lb[i_lb].p_u = 1;

			if(U10->Lb[i_lb].n > Ncan)
				i_max = i_lb;
		}
}

}

void UPR_TR(sd_ob_t *SD_ob, sd_t *SD, par_to_t *Par_to, Cat_B_t *CAT_B, Cat_B_pix_t *CAT_B_pix,
            R1_t *extR1, H_t *H, Cat_tr_t *CAT_tr, Cat_tr_t *CAT_tr_spk,
			U10_t *extU10, d_pr_t *D_pr, Q_per_t *Q_per,
            par_com_t *Par_com, par_com_t *Par_com_spk, par_target_t *Par_target,
            Mb_t *Mb, par_gospr_t *Par_gospr, KJV_t *KJV, par_JV_z_t *Par_JV,
#ifdef _PKOOI_O2
	    short *extX, R1_t *extR1_l, H_t *H_l, U10_t *extU10_l,
#endif
            buf_sli_t *BUF_SLI, buf_bao_v_t *BUF_BAO_V, char *Rab)
{
	int P_no_kadr;
    int i, i_tr;
    Par_tr_t *Par_tr;
    par_otm_jv_t *par_otm_jv;
    int M_pr[M_pr_max], N_M;
    double F1, F2, F3, F4, Tk_prev2_temp;
    int lost_B_cnt = 0;
    int lost_KJV_cnt = 0;
    Par_Lb_t pr_min;
    int i_fr, N_fr_max, m, n, m1, n1;
    toR1_t toR1, *R1 =  &toR1;
    K_obs_t *K_obs;
    K_str_t *K_str;
    K_otm_t *K_otm;
    P_U10_t *P_U10;
	U10_t   *U10 = extU10;

	unsigned char *Map_pix_def;

#ifdef _PKOOI_O2
    int p_l;
    toR1_t toR1_l, *R1_l =  &toR1_l;
	U10_t   *U10_l = extU10_l;
    P_U10_t *P_U10_l = NULL;
    short *X = NULL;
#endif
    unsigned int Rab_len = 0;
    DEF_TSTAMP();

    /* Чистка каталога Б */
    CAT_B->N_b = CAT_B_pix->N_b = 0;
    U10->n_lb = 0;

	if (
#ifdef _PKOOI_O2
		checkSB(SD_ob->MCPP.p_obx_obr))

#else
		BUF_SLI->p_no_sli)
#endif
		return;

	Tk_prev2_temp = SD_ob->Tk_prev2;

	SD_ob->N_vil_UPK.N = 0;

	RABALLOC_0(Map_pix_def, unsigned char, (Par_com->par_kadr.nx * Par_com->par_kadr.ny / 8));

    RABALLOC_0(K_obs, K_obs_t, 1);
    RABALLOC_0(K_str, K_str_t, 1);
    RABALLOC_0(K_otm, K_otm_t, 1);
    RABALLOC_0(P_U10, P_U10_t, 1);

    if (SD->Tip_inf == FKP4_TINF) {
        /* Во внешнем U10 пофрагментое накопление для отображения */
        RABALLOC_0(U10, U10_t, 1);
        extU10->n_lb = 0;
    }
#ifdef _PKOOI_O2
	if (SD_ob->p_dno) {
        if (SD->Tip_inf != FKP4_TINF) {
            extU10->n_lb = 0;
            extU10_l->n_lb = 0;
            return;
        }
        X = extX + ((SD_ob->Nk - 2) % 3) * Npix_fkp4_buf;
        RABALLOC_0(P_U10_l, P_U10_t, 1);
        /* Во внешнем U10_l пофрагментое накопление для отображения */
        RABALLOC_0(U10_l, U10_t, 1);
        extU10_l->n_lb = 0;
    }
#endif

    if (SD->pbx_to == 0 && SD_ob->buf_upr_UPK.sostSZK == 0)
        return;

    N_fr_max = (SD->Tip_inf == FKP4_TINF)? MAX_FRAGM_FKP4: 1;

  for (i_fr = 0; i_fr < N_fr_max; i_fr++) {

	GET_TSTAMP();

    if (SD->pbx_to == 0) {

		if(Q_per->P_cam_na4 == 1 && Q_per->P_rej == 2)
			CAT_tr->N_tr = 1;
		else
			CAT_tr->N_tr = 0;

		if (SD->Tip_inf != SPK_TINF)
			SD_ob->p_ok_per = 1;

        SD->pbx_to = 1;
    }
	//kat_1

  if (i_fr == 0) {
#ifdef _RASTR
    if (Par_com->iRastr && SD->Tip_inf != FKP4_TINF)
        SD->q = XMO_OH_2_7_8_3(Par_target, SD_ob, SD, Par_com, Par_target->Nd2_end[MAX_BM_PO - 1]);
    else // отключено искажение растра
        memset(SD->C, 0, 8 * sizeof(double));
#endif
	Form_Map_pix_def(SD, SD_ob, Par_com, Par_target, Map_pix_def);
 	OUT_TSTAMP("TO", "Form_Def");
  }

  if (SD->P_sb_to.P_b_sli ||
#if MAX_BM_PO == 3
	    (SD->P_sb_to.P_no_kadr_li[0] && SD->P_sb_to.P_no_kadr_li[1] && SD->P_sb_to.P_no_kadr_li[2])) {
#else /* MAX_BM_PO == 1 */
	    SD->P_sb_to.P_no_kadr_li[0]) {
#endif
	  obr_sb_tr(SD_ob, SD, Par_to, Par_com, CAT_tr, BUF_SLI, U10, P_U10, Mb, Map_pix_def);
 	  OUT_TSTAMP("TO", "OBR_SB");
  } else {

    if (SD->Tip_inf == FKP4_TINF) {

        snprintf(SD_ob->str_Nk, sizeof (SD_ob->str_Nk), "%d_%d", SD_ob->Nk, i_fr);

#ifdef _PKOOI_O2
        if (SD_ob->p_dno && i_fr)
            X += (Par_com->par_kadr.ny * Par_com->par_kadr.nx);
#endif

        for (m = 0; m < Par_com->par_kadr.Nzs; m++)
            for (n = 0; n < Par_com->par_kadr.Nzo; n++) {
                m1 = m + Par_com->par_kadr.Nzs * ((i_fr + 1) / 3);
                n1 = n + Par_com->par_kadr.Nzo * ((i_fr + 1) % 3);

                H->z[m][n]= H->z[m1][n1];
#ifdef _PKOOI_O2
                H_l->z[m][n]= H_l->z[m1][n1];
#endif
                SD->delta_ti[m][n]= SD->delta_ti[m1][n1];
                SD->delta_tj[m][n]= SD->delta_tj[m1][n1];
            }
        R1->n_r = extR1->fr_n_r[i_fr];
        R1->pix = extR1->pix;
        for (i = 0; i < i_fr; i++)
            R1->pix += extR1->fr_n_r[i];
#ifdef _PKOOI_O2
        if (SD_ob->p_dno) {
            R1_l->n_r = extR1_l->fr_n_r[i_fr];
            R1_l->pix = extR1_l->pix;
            for (i = 0; i < i_fr; i++)
                R1_l->pix += extR1_l->fr_n_r[i];
        }
#endif
    } else {
        R1->n_r = extR1->n_r;
        R1->pix = extR1->pix;
    }
#ifdef _PKOOI_O2//_TR------------------?
	if(SD_ob->p_ono || SD_ob->p_kbo)
	Map_h_z_R1(Par_com, H, R1);
#endif

    KARTA_NBU(SD_ob, SD, Par_com, H);
    if (SD->Tip_inf == FKP4_TINF) {
        for (m = 0; m < Par_com->par_kadr.Nzs; m++)
            for (n = 0; n < Par_com->par_kadr.Nzo; n++) {
                m1 = m + Par_com->par_kadr.Nzs * ((i_fr + 1) / 3);
                n1 = n + Par_com->par_kadr.Nzo * ((i_fr + 1) % 3);

                SD->NBU[m1][n1]= SD->NBU[m][n];
            }
    }

    if (SD->Tip_inf == SPK_TINF){
        KJV->Ntr = 0;
		Form_str_jv(SD_ob, SD, Par_com, Par_com_spk, BUF_BAO_V, Par_JV, &SD_ob->to_str_jv_s, Mb);
	}
	else
		if(i_fr == 0)
			Form_str_jv(SD_ob, SD, Par_com, Par_com_spk, BUF_BAO_V, Par_JV, &SD_ob->to_str_jv_u, Mb);

    Con_ots(R1, K_obs, K_str);

    OUT_TSTAMP("TO", "Con_ots");

    Con_str(K_obs, K_str, K_otm);

    OUT_TSTAMP("TO", "Con_str");

    Case_lb(SD_ob, SD, Par_to, Par_com, R1, K_obs, K_otm, U10, P_U10, H,
#ifdef _PKOOI_O2
        X,
#endif
        Rab + Rab_len);

    OUT_TSTAMP("TO", "Form_U10");

    Sort_U10(SD, Par_com, U10, P_U10, &pr_min);

    OUT_TSTAMP("TO", "Sort_U10");

#ifdef _PKOOI_O2
	if (SD_ob->p_dno) {
		Con_ots(R1_l, K_obs, K_str);

		Con_str(K_obs, K_str, K_otm);

		Case_lb(SD_ob, SD, Par_to, Par_com, R1_l, K_obs, K_otm, U10_l, P_U10_l, H_l, X, Rab + Rab_len);

		OUT_TSTAMP("TO", "Form_U10_l");

		Sort_U10(SD, Par_com, U10_l, P_U10_l, &pr_min);

        OUT_TSTAMP("TO", "Sort_U10_l");
	}
#endif

    D_pr->Nobn = U10->n_lb;

    if (CAT_tr->N_tr != 0) {
        for (i_tr = 0; i_tr < CAT_tr->N_tr; i_tr++) {
            Par_tr = &CAT_tr->par_tr[i_tr];
            par_otm_jv = &CAT_tr->par_otm_jv[i_tr * N_fr_max][0];

            /*---- OBR_TR--------*/
            for (i = 0; i < NUM_P_OKR; i++)
                Par_tr->P_okr[i] = 0;

            Prognos(SD_ob, SD, Par_com, Par_to, Par_tr, par_otm_jv, Mb);

			P_no_kadr = 0;
			for(i = 0; i < SD->P_sb_to.Num_BM; i++){
				if(Par_tr->y_pr >= SD->P_sb_to.ra[i].beg_y_range &&
					Par_tr->y_pr < SD->P_sb_to.ra[i].beg_y_range + SD->P_sb_to.ra[i].Ny_range
					&& SD->P_sb_to.P_no_kadr_li[i]){
						P_no_kadr = SD->P_sb_to.P_no_kadr_li[i];
						Weight(Par_to, SD_ob, SD, U10, Par_tr, par_otm_jv, M_pr, 0,
							&F1, &F2, &F3, &F4, Par_com, BUF_SLI, Map_pix_def);
						break;
				}
			}
			if(P_no_kadr)
				continue;//на следующую траекторию i_tr

            Otbor(SD_ob, SD, U10, P_U10,
#ifdef _PKOOI_O2
                U10_l, P_U10_l, &p_l,
#endif
                Par_tr, M_pr, &N_M, Par_com);

#ifdef _PKOOI_O2
            if (SD_ob->p_dno && p_l)
				Weight(Par_to, SD_ob, SD, U10_l, Par_tr, par_otm_jv, M_pr, N_M,
					&F1, &F2, &F3, &F4, Par_com, BUF_SLI, Map_pix_def);
			else
#endif
                Weight(Par_to, SD_ob, SD, U10, Par_tr, par_otm_jv, M_pr, N_M,
                    &F1, &F2, &F3, &F4, Par_com, BUF_SLI, Map_pix_def);

            Sel_po_sb(SD_ob, SD, Par_tr, par_otm_jv, Par_to, Par_com, KJV, Par_JV, D_pr, &lost_KJV_cnt, BUF_BAO_V, Rab + Rab_len);

#ifdef _PKOOI_O2
           if (

				SD_ob->p_ono ||

				SD_ob->p_dno)
                Recalc1(SD_ob, SD, Par_tr, Par_to);
            else
#endif
                Recalc(SD_ob, SD, Par_tr, Par_to);

            switch (Par_tr->P) {

            case 0 :
                Zav_1(SD_ob, SD, Par_tr, Par_to, F1, F4);
                break;
            case 1 :
                Sopr_1(SD_ob, SD, Par_tr, Par_to, F1, F2, F4);
                if (Par_tr->P == 2) {
                    lost_KJV_cnt += Selection(SD_ob, SD, Par_tr, par_otm_jv, Par_com, Par_to, KJV, Par_JV, BUF_BAO_V, Rab + Rab_len);
                    D_pr->Nsb_sel++;
                }
                if (Par_tr->P == 2)
                    lost_B_cnt +=
                        Write_B(SD_ob, SD, Mb, Par_tr, par_otm_jv, CAT_B, CAT_B_pix, Par_to,
                            Par_com, Par_com_spk, 0, Q_per, Rab + Rab_len);
                break;
            case 2 :
                Zav_2(Par_tr, Par_to, F2);
                break;
            case 3 :
                Sopr_2(SD_ob,Par_tr, Par_to, F2, F3);
                if (Par_tr->P == 4) {
                    lost_KJV_cnt += Selection(SD_ob, SD, Par_tr, par_otm_jv, Par_com, Par_to, KJV, Par_JV, BUF_BAO_V, Rab + Rab_len);
                    D_pr->Nsb_sel++;
                }
                break;
            case 4 :
                Zav_3(Par_tr, Par_to, F3);
                break;
            case 5 :
                Sopr_3(SD_ob,Par_tr, Par_to, F3);
                if (Par_tr->P == 6) {
                    lost_KJV_cnt += Selection(SD_ob, SD, Par_tr, par_otm_jv, Par_com, Par_to, KJV, Par_JV, BUF_BAO_V, Rab + Rab_len);
                    D_pr->Nsb_sel++;
                }
                break;
            }
            /*----  End OBR_TR-------- */

            if (Par_tr->P == 7 && (/*(SD->Tip_inf != SPK_TINF) &&*/ Par_tr->p_per != -1))
                   // !(Q_per->pr_zap_n_tr == Par_tr->nom_tr)))
                lost_B_cnt +=
                    Write_B(SD_ob, SD, Mb, Par_tr, par_otm_jv, CAT_B, CAT_B_pix, Par_to,
                        Par_com, Par_com_spk, 1, Q_per, Rab + Rab_len);
        }
    }

    CHECK_LOST(SD->lost_B, SD_ob->Nk, lost_B_cnt);
    CHECK_LOST(SD->lost_KJV, SD_ob->Nk, lost_KJV_cnt);

#if !defined _MultiCore || defined DBG_SPO_BO
    /* Печать состояния сопровождения до отбора снятых */
    Print_CAT_tr_ml(SD_ob, SD, CAT_tr, 0);
    Print_CAT_tr_short(SD, CAT_tr, 0);
#endif

    Otbor_tr(SD, Par_to, CAT_tr);
	//---------------------------------
#ifdef _PKOOI_O2
	if (SD_ob->p_sdvUPK && SD->Tip_inf != SPK_TINF)
		Add_tr_SPK(SD_ob, SD, CAT_tr, CAT_tr_spk,
			Par_to, Par_com, Par_com_spk,
			Mb, BUF_SLI, Par_gospr, H, &BUF_SLI->B_pr, BUF_BAO_V, Par_JV, Rab);

	        for(i_tr = 0; i_tr < CAT_tr->N_tr; i_tr++)
	        if (CAT_tr->par_tr[i_tr].p_per_vn == 1 &&  CAT_tr->par_tr[i_tr].Pvl_upk_etap >=2){
		        lost_B_cnt += Write_B(SD_ob, SD, Mb, &CAT_tr->par_tr[i_tr], CAT_tr->par_otm_jv[i_tr], CAT_B, CAT_B_pix, Par_to,
                    Par_com, Par_com_spk, 0, Q_per, Rab + Rab_len);
		        CAT_tr->par_tr[i_tr].p_per_vn = 2;
	        }
#endif
	//---------------------------------
    if(SD->Tip_inf == UPK_TINF) {
        Add_tr_SPK_vl(SD_ob, SD, CAT_tr, CAT_tr_spk,
            Par_to, Par_com, Par_com_spk, U10, P_U10, Mb, Rab);
        for(i_tr = 0; i_tr < CAT_tr->N_tr; i_tr++)
	        if (CAT_tr->par_tr[i_tr].Pvl_upk == 1 && CAT_tr->par_tr[i_tr].Pvl_upk_etap >=2){
		        lost_B_cnt += Write_B(SD_ob, SD, Mb, &CAT_tr->par_tr[i_tr], CAT_tr->par_otm_jv[i_tr], CAT_B, CAT_B_pix, Par_to,
                    Par_com, Par_com_spk, 0, Q_per, Rab + Rab_len);
		        CAT_tr->par_tr[i_tr].Pvl_upk = 2;
	        }
    }

  if(SD->Tip_inf == SPK_TINF || (SD_ob->p_ok_per && SD->Tip_inf != SPK_TINF))
    Add_tr(SD_ob, SD, CAT_tr, U10,
#ifdef _PKOOI_O2
        U10_l, P_U10_l,
#endif
        Par_to, Q_per, Par_com,Par_com_spk,
        Mb, BUF_SLI, Par_gospr, H, &BUF_SLI->B_pr, BUF_BAO_V, Par_JV);

#if !defined _MultiCore || defined DBG_SPO_BO
    if (CAT_tr->N_tr > CAT_tr->N_tr_s) {
        /* Печать вновь поставленных на сопровождение */
        Print_CAT_tr_ml(SD_ob, SD, CAT_tr, CAT_tr->N_tr_s);
        Print_CAT_tr_short(SD, CAT_tr, CAT_tr->N_tr_s);
    }
#endif

    D_pr->Nsopr = CAT_tr->N_tr;
    D_pr->Nsb_sop = SD->lost_tr.cur_cnt;
    D_pr->Ncat_b = CAT_B->N_b;

    OUT_TSTAMP("TO", "Tr_obr");

//    Print_CAT_K_obs(SD, K_obs);
//    Print_CAT_K_str(SD, K_str);

	if (SD->Tip_inf == FKP4_TINF) {

#ifndef _MultiCore
	    Print_allU10(SD, Par_com, U10, 0);
#endif
#ifdef _PKOOI_O2
        if (SD_ob->p_dno)
            Print_allU10(SD, Par_com, U10_l, 1);
#endif

		/* Во внешнем U10 пофрагментое накопление для отображения */
		memcpy(extU10->Lb + extU10->n_lb, U10->Lb, sizeof (Par_Lb_t)* U10->n_lb);
		extU10->n_lb += U10->n_lb;
#ifdef _PKOOI_O2
        if (SD_ob->p_dno) {
            memcpy(extU10_l->Lb + extU10_l->n_lb, U10_l->Lb, sizeof (Par_Lb_t)* U10_l->n_lb);
            extU10_l->n_lb += U10_l->n_lb;
        }
#endif

		if (i_fr < N_fr_max - 1)
			SD_ob->Tk_prev2 += dTkadr_fkp4;
	}
  }//end P_no_kadr || P_b_sli
  }//end i_fr
  SD_ob->Tk_prev2 = Tk_prev2_temp;
}

