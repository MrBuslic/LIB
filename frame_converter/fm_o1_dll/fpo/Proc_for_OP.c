

#include "structs.h"
#include "SD.h"
#include "par_mod.h"

#define aez       6378.136
#define bez       6356.751
#define dtMG	  0

#define uzenmax   1.55
#define P1        0.3935
double eZ[3] = {0, 0, 1};

void vectumn(double a[], double b[], double c[]);
double ugol(double a[], double b[], int p);
double zwrem(int Nsut, double tsut);
double umnvectvT(double V[3], double W[3]);
void umnvTvect(double V[3], double W[3], double A[3][3]);
void umnvectm(double V[3], double A[3][3], double W[3]);
void umnmm(double V[3][3], double A[3][3], double W[3][3]);
double stD(double x, int st);
void doubSut(double T, int *Nsut, double *tsut);
void	//0 - Gr->Iner, 1 - Iner->Gr
	peres4etSK(int p, double T, double rka1[3], double rka2[3]);
void gringeod(double R[3], double *sh, double *dl, double *h);
void wizprm(double r, double az, double bet, double R[3]);
void ellkor(double a, double b, double f, double p, double K[2][2]);
void korell(double K[2][2], double p, double *a, double *b, double *f);
void parell(double R0[3], double Rk[3], double K[3][3], double su, double sh, double P,
	   double *ae, double *be, double *fie);
void peresEll(double R[3], double W[3], double h, int *p_prs,
	  double *Rp1, double *Rp2, double *Rm);
void orbiner(double R[3], double V[3], double M[3][3]);
double norm(double c[3]);
void linecross(double az, double ugm, double drvka, double e[3], double ma[9],
          double rsf, int *pr, double ef[3]);
double arcsnt(double x);
double arccnt(double x);
int sign(double a);
int preobr(int Nsut, double tsut, double Ai[9], double rkai[3],
       double A[9], double rka[3], double *m2);
void rotx(double u, double M[3][3]);
void roty(double u, double M[3][3]);
void rotz(double u, double M[3][3]);
void wizshprm(double r, double az, double bet, double R[3]);

//***********************************************************************************

//***********************************************************************************

#ifdef _TEST_TIME
//***********************************************************************************
double Tm_in_DBL(struct tm Tm)
{
    double t = 0;
    int A1, A2, A3, d, i;
    int k[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	A1 = A2 = A3 = d = i = 0;

    A1 = (Tm.tm_year - 100) * 365;
    A2 = (Tm.tm_year - 100) / 4;
    A3 = (Tm.tm_year + 1900) / 4;
    if ((A3 * 4) == Tm.tm_year)
        k[2] += 1;
    A3 = 0;
	for (i = 1; i < Tm.tm_mon + 1; i++)
        A3 += k[i];
	d = A1 + A2 + A3 + Tm.tm_mday;
	t = d * 86400 + Tm.tm_hour * 3600 + Tm.tm_min * 60 + Tm.tm_sec;
    return t;
}
#endif

//***********************************************************************************
double kds2000(T_sev_t *T_sev)
{
    double t;
    int A1, A2, A3, d, i;
    int k[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    A1 = (T_sev->Y - 2000) * 365;
    A2 = (T_sev->Y - 1) / 4;
    A2 -= 500;
    A3 = T_sev->Y / 4;
    if ((A3 * 4) == T_sev->Y)
        k[2] += 1;
    A3 = 0;
    for (i = 1; i < T_sev->M; i++)
        A3 += k[i];
    d = A1 + A2 + A3 + T_sev->D;
    t = d * 86400 + T_sev->h * 3600 + T_sev->m * 60 + T_sev->s;
    return t;
}

//***********************************************************************************

int mod_Namb(int x, int y)
{
    int f;

    f = x % y;
    if (f < 0)
        f += y;
    return f;
}

//***********************************************************************************

/****** Преобразование матрицы перехода от геоц.инерц.СК к ССК *****************
 ****** в матрицу перехода геоц.неинерц.СК к ССК *******************************
 ****** Пересчет координат КА из ИГСК в ГЦСК ***********************************
 */
int
preobr(int Nsut, double tsut,
       double Ai[9], double rkai[3],
       double A[9], double rka[3], double *m2)
{
    double zvtime, m[2];

    //    zvtime = (Par_op->zvt0 + Par_op->zvt1 * Nsut) * 2 * M_PI + Par_op->omegaz * tsut;
    zvtime = (zvt1_ + zvt2_ * Nsut) * 2 * M_PI + omegaz_ * tsut;
    m[0] = cos(zvtime);
    m[1] = sin(zvtime);
    A[0] = Ai[0] * m[0] + Ai[1] * m[1];
    A[1] = Ai[1] * m[0] - Ai[0] * m[1];
    A[2] = Ai[2];
    A[3] = Ai[3] * m[0] + Ai[4] * m[1];
    A[4] = Ai[4] * m[0] - Ai[3] * m[1];
    A[5] = Ai[5];
    A[6] = Ai[6] * m[0] + Ai[7] * m[1];
    A[7] = Ai[7] * m[0] - Ai[6] * m[1];
    A[8] = Ai[8];

	rka[0] = m[0] * rkai[0] + m[1] * rkai[1];
    rka[1] = m[0] * rkai[1] - m[1] * rkai[0];
    rka[2] = rkai[2];
    if (m2) {
        m2[0] = m[0];
        m2[1] = m[1];
    }
    return 1;
}


//***********************************************************************************

/*
 * Расчет по е.н.в. соответствующих широты s и долготы d
 * (с приведением долготы к интервалу [-M_PI, M_PI])
 */
void
perxsdr(double x[3], double *sh, double *dl)
{
    double r, R, sh_v, dl_v;
    int signx1;

    r = x[0] * x[0] + x[1] * x[1];
    R = sqrt(x[2] * x[2] + r);
    r = sqrt(r);
    if (R < 0.0000001) {
        sh_v = dl_v = 0.0;
    } else {
		if (r < 1e-10) {
			sh_v = M_PI_2;
			dl_v = 0;
		} else {
	        signx1 = sign(x[1]);
	        sh_v = arcsnt(x[2] / R);
		    dl_v = signx1 * arccnt(x[0] / r) - M_PI * (signx1 - 1);
			if (dl_v > M_PI)
				dl_v -= 2 * M_PI;
		}
    }
    STORE_DBL(sh, &sh_v);
    STORE_DBL(dl, &dl_v);
}

//***********************************************************************************

/* Знак числа */
int
sign(double a)
{
    int cc = 0;

    if (a < 0.0)
        cc = -1;
    else if (a > 0.0)
        cc = 1;
    return (cc);
}

//***********************************************************************************
/* Вычисление asin с защитой */
double
arcsnt(double x)
{
    if ( fabs(x) < 0.9999999999)
        return asin(x);
    else if (x > 0)
        return M_PI_2;
    else
        return -M_PI_2;
}

/* Вычисление acos с защитой */
double
arccnt(double x)
{
    return (M_PI_2 - arcsnt(x));
}

//***********************************************************************************
/* Норма вектора */
double
norm(double c[3])
{
    int i;
    double nc = 0.0;

    for (i = 0; i < 3; i++)
        nc += c[i] * c[i];
    nc = sqrt(nc);
    return nc;
}

//***********************************************************************************
/* Векторное произведение векторов a, b */
void
vectumn(double a[], double b[], double c[])
{
    c[0] = a[1] * b[2] - a[2] * b[1];
    c[1] = a[2] * b[0] - a[0] * b[2];
    c[2] = a[0] * b[1] - a[1] * b[0];
}

//************************************************************************************
/* Угол между векторами a, b (через скалярное произведение) */
double
ugol(double a[], double b[], int p)
{
    double c = 0.0, na, nb;
    int i;

    for (i = 0; i < 3; i++)
        c += a[i] * b[i];
    c *= p;
    na = norm(a);
    nb = norm(b);
    if (na < 0.000001 || nb < 0.000001) {
        c = 0.0;
    } else {
        c = c / (norm(a) * norm(b));
        c = arccnt(c);
    }
    return (c);
}

//**********************************************************************************
void
doubSut(double T, int *Nsut, double *tsut)
{
	*Nsut = (int)(T / Nss);

	*tsut = T - (*Nsut) * Nss;

}

//**********************************************************************************
double
zwrem(int Nsut, double tsut)
{
    double zvt;

    zvt = (zvt1_ + zvt2_ * Nsut) * 2 * M_PI + omegaz_ * (tsut + dtMG);

	zvt = zvt - (int)(zvt / (2 * M_PI)) * 2 * M_PI;

	return zvt;
}
//**********************************************************************************
void
wizprm(double r, double az, double bet, double R[3])
{

	R[0] = r * cos(az) * cos(bet);
	R[1] = r * sin(az);
	R[2] = r * cos(az) * sin(bet);

/*	R[0] = r * cos(az) * cos(bet);
	R[1] = r * sin(az) * cos(bet);
	R[2] = r * sin(bet);*/
}

//**********************************************************************************

void
peresEll(double R[3], double W[3], double h, int *p_prs,
	  double *Rp1, double *Rp2, double *Rm)
{
    double e, c, a, b, p, q, ww, x, d, t1, t2, Rp10[3], Rp20[3], R1[3], R2[3], R0[3];
	int i;

#ifdef _DBG_peresEll
    FILE *f1;

    f1 = fopen("_DBG_peresEll.txt", "at+");
    fprintf(f1, "\nПроцедура peresEll()\nВход: h=%.9lf\n", h);
    fprintf(f1, "R[0]=%.9lf, R[1]=%.9lf, R[2]=%.9lf,\n", R[0], R[1], R[2]);
    fprintf(f1, "W[0]=%.9lf, W[1]=%.9lf, W[2]=%.9lf,\n", W[0], W[1], W[2]);
    fclose(f1);
#endif

	memset(Rp1, 0, 3 * sizeof(double));
	memset(Rp2, 0, 3 * sizeof(double));
	*p_prs = 0;

    e = R[0] * W[0] + R[1] * W[1] + R[2] * W[2];

	c = W[0] * W[0] + W[1] * W[1] + W[2] * W[2];

	for(i = 0; i < 3; i++)
		Rm[i] = R[i] - W[i] * e / c;

	a = (aez + h) / R_e;

	b = (bez + h) / R_e;

	for(i = 0; i < 3; i++)
		R0[i] = R[i] / R_e;

	p = b * b * (W[0] * W[0] + W[1] * W[1]) + a * a * W[2] * W[2];

	q = 2 * (b * b * (R0[0] * W[0] + R0[1] * W[1]) + a * a * R0[2] * W[2]);

	ww = b * b * (R0[0] * R0[0] + R0[1] * R0[1]) + a * a * R0[2] * R0[2] - a * a * b * b;

	x = q * q - 4 * p * ww;

	if(x >= 0)
	{
		*p_prs = 1;
		d = sqrt(x);

		t1 = (-1 *q + d) / 2 / p;

		t2 = (-1 *q - d) / 2 / p;

        for(i = 0; i < 3; i++)
		{Rp10[i] = (R0[i] + t1 * W[i]) * R_e;
		 Rp20[i] = (R0[i] + t2 * W[i]) * R_e;
		 R1[i] = R[i] - Rp10[i];
		 R2[i] = R[i] - Rp20[i];
		}

		if(norm(R1) <= norm(R2))
		{memcpy(Rp1, Rp10, 3 * sizeof(double));
		 memcpy(Rp2, Rp20, 3 * sizeof(double));
		}
		else
		{memcpy(Rp1, Rp20, 3 * sizeof(double));
		 memcpy(Rp2, Rp10, 3 * sizeof(double));
		}
	}
#ifdef _DBG_peresEll
    f1 = fopen("_DBG_peresEll.txt", "at+");
    fprintf(f1, "\nВыход: p_prs=%d\n", *p_prs);
    fprintf(f1, "Rm[0]=%.9lf, Rm[1]=%.9lf, Rm[2]=%.9lf,\n", Rm[0], Rm[1], Rm[2]);
    fprintf(f1, "Rp1[0]=%.9lf, Rp1[1]=%.9lf, Rp1[2]=%.9lf,\n", Rp1[0], Rp1[1], Rp1[2]);
    fprintf(f1, "Rp2[0]=%.9lf, Rp2[1]=%.9lf, Rp2[2]=%.9lf,\n", Rp2[0], Rp2[1], Rp2[2]);
    fclose(f1);
#endif
}

//**********************************************************************************
void
gringeod(double R[3], double *sh, double *dl, double *h)
{
    double e, e1, r1, r2, th;

	*sh = *dl = *h = 0;

    e = sqrt(1 - (bez * bez) / (aez * aez));
	e1 = sqrt(1 - e * e);

	r1 = sqrt(R[0] * R[0] + R[1] * R[1]);

	if(r1 > 0)
		th = atan(R[2] / r1 / e1);
	else
		th = M_PI_2 * sign(R[2]);

	r2 = r1 - aez * e * e * stD(cos(th), 3);

	if(r2 != 0)
		*sh = atan((R[2] + aez * e * e * sin(th) * sin(th) * sin(th)/ e1) / r2);
	else
		*sh = M_PI_2 * sign(R[2]);

	*dl = atan2(R[1], R[0]);

	r1 = stD(sin(*sh), 2);
	r2 = aez / sqrt(1 - r1 * e * e);

	r1 = (1 - e * e) * r2 * sin(*sh);
	if(fabs(*sh) > eps)
		*h = (R[2] - (1 - e * e) * r2 * sin(*sh)) / sin(*sh);
	else
		*h = sqrt(stD(R[0],2) + stD(R[1],2) + stD(R[2],2)) - aez;
}

//**********************************************************************************
void
rotx(double u, double M[3][3])
{

  M[0][1] = M[0][2] = M[1][0] = M[2][0] = 0.0;
  M[0][0] = 1;



  M[1][1] = cos(u);
  M[1][2] = sin(u);
  M[2][1] = -M[1][2];
  M[2][2] = M[1][1];

}
//**********************************************************************************
void
roty(double u, double M[3][3])
{

  M[0][1] = M[1][0] = M[1][2] = M[2][1] = 0.0;
  M[0][0] = cos(u);
  M[2][0] = sin(u);
  M[0][2] = -M[2][0];
  M[1][1] = 1;
  M[2][2] = M[0][0];

}
//**********************************************************************************
void
rotz(double u, double M[3][3])
{

  M[0][2] = M[1][2] = M[2][0] = M[2][1] = 0.0;
  M[0][0] = cos(u);
  M[0][1] = sin(u);
  M[1][0] = -M[0][1];
  M[1][1] = M[0][0];
  M[2][2] = 1;

}

//**********************************************************************************

void	//0 - Gr -> Iner, 1 - Iner -> Gr
peres4etSK(int p, double T, double rka1[3], double rka2[3])
{
    double zvt, tsut = 0, M[3][3];
	int Nsut = 0;

    doubSut(T, &Nsut, &tsut);
	zvt = (p == 0) ? zwrem(Nsut, tsut) : (-1) * zwrem(Nsut, tsut);

	rotz(zvt, M);

	umnvectm(rka1, M, rka2);

}


//**********************************************************************************
void
umnmm(double V[3][3], double A[3][3], double W[3][3])
{
	int i, j, k;
	memset(W, 0, sizeof(double) * 3 * 3);
	for(i = 0; i < 3; i++)
		for(j = 0; j < 3; j++)
			for(k = 0; k < 3; k++)
			W[i][j] += V[i][k] * A[k][j];

}
//**********************************************************************************
void
orbiner(double R[3], double V[3], double M[3][3])
{
	double C[3], Mx[3], Myy[3], My[3], Mz[3];
	int i;

	vectumn(R, V, C);

	for(i = 0; i < 3; i++)
		 Mx[i] = R[i] / norm(R);

	vectumn(C, R, Myy);

	for(i = 0; i < 3; i++)
		 My[i] = Myy[i] / norm(Myy);

    vectumn(Mx, My, Mz);

	memcpy(M, Mx, sizeof(double) *3);
    memcpy(M + 1, My, sizeof(double) *3);
	memcpy(M + 2, Mz, sizeof(double) *3);


}

//**********************************************************************************
double
stD(double x, int st)
{
	double x_pr;
	int i;

	x_pr = 1;

	for(i = 0; i < st; i++)
		x_pr *= x;

	return x_pr;
}
//**********************************************************************************
double
umnvectvT(double V[3], double W[3])
{
	double t;

	t = 0;

	t = V[0] * W[0] + V[1] * W[1] + V[2] * W[2];

	return t;

}

//**********************************************************************************
void
umnvTvect(double V[3], double W[3], double A[3][3])
{
	int i, j;

	for(i = 0; i < 3; i++)
		for(j = 0; j < 3; j++)
			A[i][j] = V[i] * W[j];

}
//**********************************************************************************
void
umnvectm(double V[3], double A[3][3], double W[3])
{
	int i, j;
	memset(W, 0, sizeof(double) * 3);
	for(i = 0; i < 3; i++)
		for(j = 0; j < 3; j++)
			W[i] += V[j] * A[j][i];

}
//**********************************************************************************
void
ellkor(double a, double b, double f, double p, double K[2][2])
{
	double Kl;

	Kl = (-2) * log(1 - p);
	K[0][0] = (stD(a * cos(f), 2) + stD(b * sin(f), 2)) / Kl;
	K[0][1] = (a * a - b * b) * cos(f) * sin(f) / Kl;
	K[1][0] = K[0][1];
	K[1][1] = (stD(a * sin(f), 2) + stD(b * cos(f), 2)) / Kl;


}

//**********************************************************************************
void
korell(double K[2][2], double p, double *a, double *b, double *f)
{
	double c, detK, aw11, aw22, aw12, i, d, a1, dd, m1, m2;

    #define _ee       0.000001

	*a = *b = *f = 0.0;
	c = 2 * log(1 - p);

	if(fabs(K[0][0] - K[1][1]) < _ee)
		K[0][0] = K[1][1] + _ee * 10;

	if(fabs(K[0][1] - K[1][0]) < _ee)
	{
		detK = K[0][0] * K[1][1] - K[0][1] * K[1][0];

		if(detK > _ee)
		{
			aw11 = K[1][1] / detK;
			aw22 = K[0][0] / detK;
			aw12 = -1 * K[0][1] / detK;
			i = aw11 + aw22;
			d = aw11 * aw22 - aw12 * aw12;
			a1 = d * c;
			dd = (i * i - 4 * d);

			if((dd >= 0) && ((a1 / i) < 0))
			{
				m1 = 0.5 * (i + sqrt(dd));
				m2 = 0.5 * (i - sqrt(dd));
				*a = sqrt(-1 * a1 / m2 / d);
				*b = sqrt(-1 * a1 / m1 / d);

				*f = 0.5 * atan(2 * aw12 / (aw11 - aw22));

				if(K[0][0] < K[1][1])
				*f += M_PI_2;

			}
		}
	}
}

//**********************************************************************************
void
parell(double R0[3], double Rk[3], double K[3][3], double su, double sh, double P,
	   double *ae, double *be, double *fie)
{
	double Rk0[3], uzen, dka, r0, S[3], W[3], sw, Wn0[3], Wn0r[3], We[3], Wer[3], Wnr[3],
		A0[3][3], A[3][3], B1[3], B2[3], B3[3], B4[3], Kkor[2][2], R0c[3],
		azc, Kh[2][2], Ku[2][2], ae0, be0;
	int i, j;

	double E[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};

	*ae = aemax;
	*be = bemax;
	*fie = 0;

	for(i = 0; i < 3; i++)
		Rk0[i] = Rk[i] - R0[i];

	uzen = ugol(R0, Rk0, 1);

	dka = norm(Rk0);

	if(uzen < uzenmax)
	{
		r0 = norm(R0);

		for(i = 0; i < 3; i++)
		{S[i] = R0[i] / r0;
		 W[i] =  -1 * Rk0[i] / dka;
		}

		sw = umnvectvT(S, W);
		vectumn(eZ, R0, Wn0);

		for(i = 0; i < 3; i++)
			Wn0r[i] = Wn0[i] / norm(Wn0);

		//vectumn(R0, Wn0r, We);

		vectumn(R0, Wn0, We);

		for(i = 0; i < 3; i++)
			Wer[i] = We[i] / norm(We);

		vectumn(Wer, S, Wnr);

		umnvTvect(W, S, A0);

		for(i = 0; i < 3; i++)
			for(j = 0; j < 3; j++)
				A[i][j] = E[i][j] - A0[i][j] / sw;

		umnvectm(Wn0r, A, B1);
        umnvectm(Wer, A, B2);

		umnvectm(B1, K, B3);
		umnvectm(B2, K, B4);

		Kkor[0][0] = umnvectvT(B1, B3);
        Kkor[0][1] = umnvectvT(B1, B4);
		Kkor[1][0] = umnvectvT(B2, B3);
        Kkor[1][1] = umnvectvT(B2, B4);

		vectumn(R0, Rk, R0c);

		azc = ugol(Wer, R0c, 1) + M_PI_2;

		if(R0[2] < 0)
			azc = M_PI - azc;
		else
			azc = M_PI_2 - azc;

		ellkor(sh * tan(uzen), 0, azc, P1, Kh);

		ellkor(su * dka / cos(uzen), su * dka, azc, P1, Ku);

		for(i = 0; i < 2; i++)
			for(j = 0; j < 2; j++)
				Kkor[i][j] += Kh[i][j] + Ku[i][j];

		korell(Kkor, P, &ae0, &be0, fie);

		if(ae0 < be0)
		{*ae = be0;
		 *be = ae0;
		// *fie += M_PI_2;
		}
		else
		{*ae = ae0;
	     *be = be0;
		 *fie -= M_PI_2;
		}

		if(*ae > aemax)
		{*ae = aemax;
		 *be = bemax;
		}

	}

}
/******************************************************************************/

/*
 * Выбор ячейки, время ячейки - ближайшее меньшее, чем заданное время t
 */
void E_OBR_M_03_01(buf_sli_t *BUF_SLI, double t,
                   int *n_ich_p, int *n_ich_sm, int *n_ich_or)
{
    int d_n, n_ich;

    *n_ich_p = *n_ich_sm = *n_ich_or = 0;

    n_ich = mod_Namb(BUF_SLI->Nz_sli_p - 1, Nsli_p_max);
    if (t >= BUF_SLI->BUF_SLI_p[n_ich].ts) {
        *n_ich_p = n_ich;
    } else {
        d_n = DBL2INT(floor((BUF_SLI->BUF_SLI_p[n_ich].ts - t) / delta_p)) + 1;
        if (d_n >= BUF_SLI->n_p || d_n >= Nsli_p_max)
            d_n = BUF_SLI->Nz_sli_p * (BUF_SLI->n_p < Nsli_p_max) - 1;
        *n_ich_p = mod_Namb(BUF_SLI->Nz_sli_p - 1 - d_n, Nsli_p_max);
    }

    n_ich = mod_Namb(BUF_SLI->Nz_sli_sm - 1, Nsli_sm_max);
    if (t > BUF_SLI->BUF_SLI_sm[n_ich].ts) {
        *n_ich_sm = n_ich;
    } else {
        d_n = DBL2INT(floor((BUF_SLI->BUF_SLI_sm[n_ich].ts - t) / delta_sm)) + 1;
        if (d_n >= BUF_SLI->n_sm || d_n >= Nsli_sm_max)
            d_n = BUF_SLI->Nz_sli_sm * (BUF_SLI->n_sm < Nsli_sm_max) - 1;
        *n_ich_sm = mod_Namb(BUF_SLI->Nz_sli_sm - 1 - d_n, Nsli_sm_max);
    }

    n_ich = mod_Namb(BUF_SLI->Nz_sli_or - 1, Nsli_or_max * Npar_or);
    if (t > BUF_SLI->BUF_SLI_or[n_ich].t_matr) {
        *n_ich_or = n_ich;
    } else {
        d_n = DBL2INT(floor((BUF_SLI->BUF_SLI_or[n_ich].t_matr - t) / delta_or)) + 1;
        if (d_n >= BUF_SLI->n_or || d_n >= (Nsli_or_max * Npar_or))
            d_n = BUF_SLI->Nz_sli_or * (BUF_SLI->n_or < (Nsli_or_max * Npar_or)) - 1;
        *n_ich_or = mod_Namb(BUF_SLI->Nz_sli_or - 1 - d_n, Nsli_or_max * Npar_or);
    }
}

/******************************************************************************/
void E_OBR_M_03_10(buf_sli_t *BUF_SLI,
                   double t, double *drka, double envka[3], double A[9])
{
    buf_sli_p_t *BUF_SLI_p = BUF_SLI->BUF_SLI_p;
    buf_sli_or_t *BUF_SLI_or = BUF_SLI->BUF_SLI_or;
    int nom_ich_p, nom_ich_sm, nom_ich_or, i, Nc;
    double rkai[3], rka[3], Ai[9];
    double delta;
    double drka_v;


    E_OBR_M_03_01(BUF_SLI, t, &nom_ich_p, &nom_ich_sm, &nom_ich_or);

    delta = t - BUF_SLI_p[nom_ich_p].ts;

    rkai[0] = BUF_SLI_p[nom_ich_p].par_m_sli_p.Coor_KA.X +
              BUF_SLI_p[nom_ich_p].par_m_sli_p.V_KA.X * delta;
    rkai[1] = BUF_SLI_p[nom_ich_p].par_m_sli_p.Coor_KA.Y +
              BUF_SLI_p[nom_ich_p].par_m_sli_p.V_KA.Y * delta;
    rkai[2] = BUF_SLI_p[nom_ich_p].par_m_sli_p.Coor_KA.Z +
              BUF_SLI_p[nom_ich_p].par_m_sli_p.V_KA.Z * delta;

    for (i = 0; i < 9; i++)
        Ai[i] = BUF_SLI_or[nom_ich_or].par_or.M[i];

    Nc = DBL2INT(kds2000(&BUF_SLI_p[nom_ich_p].par_m_sli_p.T_sev) / 86400);

    preobr(Nc, kds2000(&BUF_SLI_p[nom_ich_p].par_m_sli_p.T_sev) - Nc * 86400,
           Ai, rkai, A, rka, NULL);

    drka_v = norm(rka);
    for (i = 0;i < 3;i++)
        envka[i] = rka[i] / drka_v;
    STORE_DBL(drka, &drka_v);
}

/******Построение точки пересечения линии визирования со сферой****************/
void
linecross(double az, double ugm, double drvka, double e[3], double ma[9],
          double rsf, int *pr, double ef[3])
{
    double envp[3], envpg[3], tau0 = 0.0, tau1, tau, norm_e;
#ifdef _BAO_PI2
    double a;
#endif
    int i;

#ifndef _BAO_PI2
	wizshprm(1, az, ugm, envp);
#else
    a = cos(ugm);
    envp[0] = a * cos(az);
    envp[1] = a * sin(az);
    envp[2] = sin(ugm);
#endif

    tau0 = 0;

    for (i = 0; i < 3; i++)
        envpg[i] = ma[i] * envp[0] + ma[i + 3] * envp[1] + ma[i + 6] * envp[2];
    for (i = 0; i < 3; i++)
        tau0 += -drvka * (e[i] * envpg[i]);
    tau1 = tau0 * tau0 + rsf * rsf - drvka * drvka;
    if (tau1 > 0.0) {
        tau = tau0 - sqrt(tau1);
        *pr = 1;
    } else {
        *pr = 0;
        tau = tau0;
    }
    for (i = 0; i < 3; i++)
        envp[i] = e[i] * drvka + tau * envpg[i];
    norm_e = norm(envp);
    for (i = 0; i < 3; i++)
        ef[i] = envp[i] / norm_e;
}
