
#include "structs.h"
#include "SD.h"
#include "par_mod.h"


int GetAmpl(int n, par_to_t *Par_to)
{
    int A;

    A = DBL2INT(ceil((Par_to->Amin[n] + Par_to->Amax[n]) * 0.5));

    return A;
}

void
Calc_pbl(Mb_t *Mb, double K2_pbl, double alfa, double beta, int *pr_pbl)
{
    double x, y;
    double val_K2;


    *pr_pbl = 0;
    if (Mb->pr_tzo == 1) {

        x = cos(Mb->fi) * (alfa - Mb->alfa_tzo) +
            sin(Mb->fi) * (beta - Mb->beta_tzo);
        y = -sin(Mb->fi) * (alfa - Mb->alfa_tzo) +
            cos(Mb->fi) * (beta - Mb->beta_tzo);

        val_K2 = x * x / (Mb->r1 * Mb->r1) + y * y / (Mb->r2 * Mb->r2);
        if (!(val_K2 < K2_pbl)) {
            if (Mb->pr_gor_bl == 1) {
                if (pow2(alfa - Mb->alfa_pb) + pow2(beta - Mb->beta_pb) > pow2(Mb->r_b) &&
                    pow2(alfa - Mb->alfa_b) + pow2(beta - Mb->beta_b) < pow2(Mb->r_b))
                    *pr_pbl = 1;
            }
        } else
            *pr_pbl = 1;
    }
}

int isign(int a)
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

/* Превентивное обращение к exp() для задействования ее кода */
double try_exp(double x)
{
    return exp(x);
}

#ifndef _BAO_PI2
//умножение матриц. универсальная процедура
//обращение: mulmatr(3,3,&M[0][0],3,3, &P[0][0],&X[0][0]); матрицы обрабатываются как одномерный массив
/*Примеры использования:
mulmatr(2, 3, &A_smen[0][0], 3, 3, &M[0][0], &ARk[0][0]); - вычисляет ARk[2][3] = A_smen[2][3]*M[3][3]
mulmatr(2, 3, &Res_temp[0][0], 3, 2, &A_t[0][0], &Res[0][0]); - вычисляет Res[2][2] = Res_temp[2][3]*A_t[3][2]
mulmatr(3, 4, &AP_t[0][0], 4, 4, &IKmaru[0][0], &IKsun_temp[0][0]); - вычисляет IKsun_temp[3][4] = AP_t[3][4]*IKmaru[4][4]
mulmatr(3, 4, &IKsun_temp[0][0], 4, 3, &AP[0][0], &IKsun[0][0]); - вычиляет IKsum[3][3] = IKsun_temp[3][4]*AP[4][3]
и т.д.
также есть возможность умножить матрицу на вектор:
mulmatr(2, 3, &ARk[0][0], 3, 1, &V[0], &ARV[0]); - вычисляет ARV[2] = ARk[2][3]*V[3]
Для вызова подобной процедуры (этой и некоторых из тех, что представлены ниже, матрицы должны быть объявлены статически, причем размерность должна быть известна заранее, если отправлять например [150][10],
а указывать что надо обработать 2 строки 2 столбца, некоторые процедуры посчитают правильно, некоторые собьются. какие к сожалению не помню. так что если размерность не известна, то как нибудь по другому.)*/
void mulmatr(int n, int m, double* A, int n_B, int m_B, double* B, double* C)
{
	int idx, jdx,kdx=0,pdx=0;
	for (pdx=0; pdx<n; pdx++)
		for (idx=0; idx<m_B; idx++,kdx++)
		{
			C[kdx] = 0;
			for (jdx=0; jdx<n_B; jdx++)
				C[kdx] += A[jdx+pdx*m]*B[idx+jdx*m_B];
	    }
}

//транспонирование матрицы. Универсальная процедура
//обращение: transmatr(n, m, &M[0][0], &M_t[0][0]); опять обрабатывается как одномерный массив
void transmatr(int n, int m, double *M, double *M_t)
{
	int idx, jdx;
	for (idx=0; idx<m; idx++)
		for (jdx=0; jdx<n; jdx++)
			M_t[idx*n+jdx]= M[idx+jdx*m];
}

//Процедура "Обращение матрицы 3 порядка"
int
inv3(double *A, double *B)
{
	//промежуточные
	double dtA, Bt[9];
	int idx, jdx;
	int q = 0;
	memset(B,0, sizeof (double) * 3 * 3);
	dtA = A[0 * 3 + 0] * A[1 * 3 + 1] * A[2 * 3 + 2] + A[0 * 3 + 1] * A[1 * 3 + 2] * A[2 * 3 + 0] +
        A[0 * 3 + 2] * A[1 * 3 + 0] * A[2 * 3 + 1] - A[0 * 3 + 2] * A[1 * 3 + 1] * A[2 * 3 + 0] -
        A[0 * 3 + 0] * A[1 * 3 + 2] * A[2 * 3 + 1] - A[0 * 3 + 1] * A[1 * 3 + 0] * A[2 * 3 + 2];
	if (dtA > 1e-10) {
		Bt[0 * 3 + 0] = A[1 * 3 + 1] * A[2 * 3 + 2] - A[2 * 3 + 1] * A[1 * 3 + 2];
		Bt[0 * 3 + 1] = -A[0 * 3 + 1] * A[2 * 3 + 2] + A[2 * 3 + 1] * A[0 * 3 + 2];
		Bt[0 * 3 + 2] = A[0 * 3 + 1] * A[1 * 3 + 2] - A[1 * 3 + 1] * A[0 * 3 + 2];
		Bt[1 * 3 + 0] = -A[1 * 3 + 0] * A[2 * 3 + 2] + A[2 * 3 + 0] * A[1 * 3 + 2];
		Bt[1 * 3 + 1] = A[0 * 3 + 0] * A[2 * 3 + 2] - A[2 * 3 + 0] * A[0 * 3 + 2];
		Bt[1 * 3 + 2] = -A[0 * 3 + 0] * A[1 * 3 + 2] + A[1 * 3 + 0] * A[0 * 3 + 2];
		Bt[2 * 3 + 0] = A[1 * 3 + 0] * A[2 * 3 + 1] - A[2 * 3 + 0] * A[1 * 3 + 1];
		Bt[2 * 3 + 1] = -A[0 * 3 + 0] * A[2 * 3 + 1] + A[2 * 3 + 0] * A[0 * 3 + 1];
		Bt[2 * 3 + 2] = A[0 * 3 + 0] * A[1 * 3 + 1] - A[1 * 3 + 0] * A[0 * 3 + 1];
		q = 1;
		for (idx=0; idx<3; idx++)
			for (jdx=0; jdx<3; jdx++)
				B[idx * 3 + jdx] = Bt[idx * 3 + jdx] / dtA;
	}
	return q;
}
#endif

#ifdef _RASTR

#define m_max 2*MAX_Nd2
#define	m_min 8

/*Процедура "Обращение матрицы 2 порядка"*/
int
inv2(double *A, double *B)
{
	//промежуточные
	double dtA, Bt[4];
	int idx, jdx;
	int q=0; /*q - коеффицент невырожденности*/

	memset(B,0, sizeof (double) * 2 * 2);
	dtA = A[0] * A[3]  - A[1] * A[2];
	if (dtA > 1e-10) {
		Bt[0] = A[3];
		Bt[1] = -A[1];
		Bt[2] = - A[2];
		Bt[3] = A[0];
		q=1;
		for (idx=0; idx<2; idx++)
			for (jdx=0; jdx<2; jdx++)
				B[idx * 2 + jdx] = Bt[idx * 2 + jdx] / dtA;
	}
	return q;
}

/*Процедура "Обращение матрицы 5 порядка"*/
int
inv5(double *A, double *B)
{
	//промежуточные
	double A11[9], A12[6], A21[6], A22[4];
	double OA11[9], OA22[4], OC11[9], OC22[4], C11[9], C12[6], C21[6],C22[4]; 
	int idx=0;
	double C1[9], C[6], Z[6], C_n[6], Y[6], Y_n[4], X[6], X_n[6];
	
	/*Формирование матрицы А11 = A(1:3,1:3)*/
	for (idx=0; idx<3; idx++)
		{
			A11[idx] = A[idx]; 
			A11[idx+3] = A[idx+5]; 
			A11[idx+6] = A[idx+10];
		}

	/*Форирование матрицы А12 = A(1:3,4:5)*/
	for (idx=0; idx<2; idx++)
		{
			A12[idx] = A[idx+3]; 
			A12[idx+2] = A[idx+8]; 
			A12[idx+4] = A[idx+13];
		}

	/*Форирование матрицы А21 = A(4:5,1:3)*/
	for (idx=0; idx<3; idx++)
		{
			A21[idx] = A[idx+15]; 
			A21[idx+3] = A[idx+20]; 
		}

	/*Форирование матрицы А22 = A(4:5,4:5)*/
	for (idx=0; idx<2; idx++)
		{
			A22[idx] = A[idx+18]; 
			A22[idx+2] = A[idx+23]; 
		}
	
		if(inv3(A11, OA11) == 0)
			return 0;

		if(inv2(A22, OA22) == 0)
			return 0;

		/*Вычисление OC11[9]*/
		/*OC11[9] = A11[9]-A12[6]*OA22[4]*A21[6];*/
		
		mulmatr(3, 2, A12, 2, 2, OA22, C/*(3x2)*/);
		mulmatr(3, 2, C, 2, 3, A21, C1/*(3x3)*/);
			
		/*OC11[9] = A11[9]- С1[9];*/
		for (idx=0; idx<9; idx++)
			OC11[idx] = A11[idx]- C1[idx];

		if(inv3(OC11, C11) == 0)
			return 0;

		/*Вычисление C21[6]*/
		/*C21[6] = -OA22[4]*A21[6]*C11[9];*/

		mulmatr(2, 2, OA22, 2, 3, A21,  Z/*(2x3)*/);
		mulmatr(2, 3, Z, 3, 3, C11, C_n/*(2x3)*/);

		/*C21[6]=-C_n[6];*/
		for (idx=0; idx<6; idx++)
			C21[idx] = - C_n[idx];

		/*Вычисление OC22[4]*/
		/*OC22[4] = A22[4]-A21[6]*OA11[9]*A12[6];*/

		mulmatr(2, 3, A21, 3, 3, OA11,  Y/*(2x3)*/);
		mulmatr(2, 3, Y, 3, 2, A12,  Y_n/*(2x2)*/);

		/*OC22[4] = A22[4]-Y_n[4];*/
		for (idx=0; idx<4; idx++)
			OC22[idx] = A22[idx]- Y_n[idx]; 

		if(inv2(OC22, C22) == 0)
			return 0;

		/*Вычисление C12[6]*/
		/*C12[6]=-OA11[9]*A12[6]*C22[4];*/

		mulmatr(3, 3, OA11, 3, 2, A12, X/*(3x2)*/);
		mulmatr(3, 2, X, 2, 2, C22, X_n/*(3x2)*/);

		/*C12[6]=-X_n[6];*/
		for (idx=0; idx<6; idx++)
			C12[idx] = - X_n[idx];

		/*Формирование матрицы В*/	
		/*B=[C11 C12 C21 C22];*/
		for (idx=0; idx<3; idx++)
			{
				B[idx] = C11[idx]; 
				B[idx+5] = C11[idx+3]; 
				B[idx+10] = C11[idx+6];
			}

		for (idx=0; idx<2; idx++)
			{
				 B[idx+3] = C12[idx]; 
				 B[idx+8] = C12[idx+2]; 
				 B[idx+13] = C12[idx+4];
			}

		for (idx=0; idx<3; idx++)
			{
				B[idx+15] = C21[idx]; 
				B[idx+20] = C21[idx+3]; 
			}

		for (idx=0; idx<2; idx++)
			{
				B[idx+18] = C22[idx]; 
				B[idx+23] = C22[idx+2]; 
			}

return 1;
}

/*Умножение матрицы на число*/
void mulmatrCh(int n, int m, double* A, double B, double* C)
{
		int i;
		for (i=0; i<(n*m); i++)
			C[i] = A[i]*B;
}

#ifdef OH_2_7_8_3_data_KZ
void Form_data_KZ(par_target_t *Par_target, sd_t *SD, int *n, double *i0)
{
	//--- for XMO_OH_2_7_8_3
	*i0 = 1019;
	*n = 15;
Par_target->D2[0].ri= 2867;	    Par_target->D2[0].rj=155;	      Par_target->D2[0].rp=1;
Par_target->D2[1].ri= 192.7;    Par_target->D2[1].rj=526.7;	      Par_target->D2[1].rp=1;
Par_target->D2[2].ri= 0;		Par_target->D2[2].rj=0;			  Par_target->D2[2].rp=0;
Par_target->D2[3].ri=4410;		Par_target->D2[3].rj=763;	      Par_target->D2[3].rp=1;
Par_target->D2[4].ri=915.3;		Par_target->D2[4].rj=932.2;	      Par_target->D2[4].rp=1;
Par_target->D2[5].ri=4254;		Par_target->D2[5].rj=1106;	      Par_target->D2[5].rp=1;
Par_target->D2[6].ri=4093;	    Par_target->D2[6].rj=1149;	      Par_target->D2[6].rp=1;
Par_target->D2[7].ri=2304;		Par_target->D2[7].rj=1269;	      Par_target->D2[7].rp=1;
Par_target->D2[8].ri=26.53;		Par_target->D2[8].rj=1404;	      Par_target->D2[8].rp=1;
Par_target->D2[9].ri=1565;		Par_target->D2[9].rj=1464; 	      Par_target->D2[9].rp=1;
Par_target->D2[10].ri=535.5;	Par_target->D2[10].rj=1603;	      Par_target->D2[10].rp=1;
Par_target->D2[11].ri=592.5;	Par_target->D2[11].rj=1739;	      Par_target->D2[11].rp=1;
Par_target->D2[12].ri=1116;		Par_target->D2[12].rj=1837;	      Par_target->D2[12].rp=1;
Par_target->D2[13].ri=1719;		Par_target->D2[13].rj=1914;	      Par_target->D2[13].rp=1;
Par_target->D2[14].ri=1746;	    Par_target->D2[14].rj=2032;	      Par_target->D2[14].rp=1;

SD->D3[0].ri=2863;	    SD->D3[0].rj=163.3;	      SD->D3[0].rp=1;
SD->D3[1].ri= 212;		SD->D3[1].rj=531.2;	      SD->D3[1].rp=1;
SD->D3[2].ri= 4566;		SD->D3[2].rj=634;	      SD->D3[2].rp=1;
SD->D3[3].ri=4393;		SD->D3[3].rj=766;	      SD->D3[3].rp=1;
SD->D3[4].ri=928.6;		SD->D3[4].rj=933.5;	      SD->D3[4].rp=1;
SD->D3[5].ri=4238;		SD->D3[5].rj=1106;	      SD->D3[5].rp=1;
SD->D3[6].ri=4078;	    SD->D3[6].rj=1148;	      SD->D3[6].rp=1;
SD->D3[7].ri=2305;		SD->D3[7].rj=1267;	      SD->D3[7].rp=1;
SD->D3[8].ri=0;			SD->D3[8].rj=0;			  SD->D3[8].rp=0;
SD->D3[9].ri=1572;		SD->D3[9].rj=1461; 		  SD->D3[9].rp=1;
SD->D3[10].ri=551.5;		SD->D3[10].rj=1598;	      SD->D3[10].rp=1;
SD->D3[11].ri=607.5;		SD->D3[11].rj=1734;	      SD->D3[11].rp=1;
SD->D3[12].ri=1127;		SD->D3[12].rj=1831;	      SD->D3[12].rp=1;
SD->D3[13].ri=1723;		SD->D3[13].rj=1908;	      SD->D3[13].rp=1;
SD->D3[14].ri=1751;	    SD->D3[14].rj=2025;	      SD->D3[14].rp=1;
//Выход
//    P =[ 9.2117  8.9425    0.0002 -0.0087  -0.0081]
}

void Form_data_koef_C(par_com_t *Par_com, double *P)
{
		P[0]= 9.1385;
		P[1]= 8.8548;
		P[2]= 0.000107;
		P[3]=-0.00857;
		P[4]=-0.00808;
		Par_com->i0 = 1019;
		Par_com->j0 = 2304;
		Par_com->a1s = 13.11;
		Par_com->a2s = 13.24;
		Par_com->a3s = -0.022;
		Par_com->a4s = -0.0023;
		Par_com->a5s = -0.0050;
		Par_com->a6s = 9.79;
		Par_com->a7s = 8.95;
		Par_com->k1s = 0.00138;
		Par_com->k2s = -0.7854;
		Par_com->k3s = 0.00349;
		Par_com->k4s = -0.8726;
}
#endif

//#define Pe4_rab


/*Компенсация искажений растра ШПК и УПК*/
void form_koef_C(par_com_t *Par_com, double *P, double *C)
{
	double kso;
	float nx, ny, Kstr, Kotc;
#ifdef Pe4_rab
	FILE *f1;
#endif

	nx = Par_com->par_kadr.nx;
	ny = Par_com->par_kadr.ny;
	Kstr = Par_com->par_kadr.ny/2;
	Kotc = Par_com->par_kadr.nx/2;
	kso = ny/nx; 
//-------------------------------------
	//Form_data_koef_C(Par_com, P);
//-------------------------------------
	C[0] = (Par_com->a1s + P[0] + (Par_com->a3s + P[2])*Kstr)/kso - Par_com->j0 + Kotc;
	C[1] = Par_com->a2s + P[1] - (Par_com->a3s + P[2])*Kstr  - Par_com->i0 + Kstr;
	C[2] = Par_com->a4s + P[3];
	C[3] = (Par_com->a3s + P[2])*kso;
	C[4] = - (Par_com->a3s + P[2])/kso;
	C[5] = Par_com->a5s + P[4];
	C[6] = Par_com->a6s/kso;
	C[7] = Par_com->a7s;
#ifdef Pe4_rab
	f1 = fopen("D3/koor2.txt", "a+");
	if (f1 != NULL) 

	fprintf(f1,"C[0] = %7.5f\tC[1] = %7.5f\tC[2] = %7.5f\tC[3] = %7.5f\tC[4] = %7.5f\tC[5] = %7.5f\tC[6] = %7.5f\tC[7] = %7.5f\nP[0] = %7.5f\tP[1] = %7.5f\tP[2] = %7.5f\tP[3] = %7.5f\tP[4] = %7.5f\n\n",
					C[0], C[1], C[2], C[3], C[4], C[5], C[6], C[7], P[0], P[1], P[2], P[3], P[4]);

	fclose(f1);
#endif
}

/*Определение параметров деформации растра БАО*/
int XMO_OH_2_7_8_3 (par_target_t *Par_target, sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, int Nd2)
{
	
	double C[5][5];
	double X[5];
	int i, k, k1, m;/*m - число используемых дефектов для расчета P (m<=nd)*/ 
	double Bdef[MAX_Nd2][4]; 
	double kso, IKap, IK, i0;
	double AP[2*m_max][5], EJI[2*m_max], IKsun[5][5], Ksun[5][5];
	double AP_t[5][2*m_max];

	/***************************Вставка Радькова*/
//	double Pa[5] = {3.3492, -0.3892,  0.0036, -0.0003, 0.0002};
	/****************************/

	float nx, ny;
	int q;
#ifdef Pe4_rab
		FILE *f1;
		char s2[156], sk[15], s3[156], sk2[15];
		int j;
#endif

	memset(AP,0, sizeof (double) * 2 * m_max * 5);
	memset(AP_t,0, sizeof (double) * 5 * 2 * m_max);

	///*Признак первого входа в программу*/
	m = 0;
	q = 0;
	 
	IKap = 0.000001;
	IK = 0.00001;
	nx = Par_com->par_kadr.nx;
	ny = Par_com->par_kadr.ny;
	kso = ny / nx;
	i0 = Par_com->i0;
//---------------------------------
//	Form_data_KZ(Par_target, SD, &Nd2, &i0);
//---------------------------------
/*Формирование массива Bdef идентифицированных координат*/
	for (k=0; k < Nd2; k++)
	{
		if ((Par_target->D2[k].rp != 0) && (SD->D3[k].rp !=0)) {
			Bdef[m][0] = SD->D3[k].rj;
			Bdef[m][1] = SD->D3[k].ri;
			Bdef[m][2] = Par_target->D2[k].rj;
			Bdef[m][3] = Par_target->D2[k].ri; 
			m++;
		}	
	}

if (m >= m_min) 
{
/*Формирование массива АР и ЕJI*/
	for (k=0, k1=0; (k < m); k++, k1+=2)
	{
		AP[k1][0] = 1;
		AP[k1][2] = -Bdef[k][1]+ i0;
		AP[k1][3] = Bdef[k][0]*kso;
		EJI[k1] = (Bdef[k][0]-Bdef[k][2])*kso;

		AP[k1+1][1] = 1;
		AP[k1+1][2] = Bdef[k][0]*kso- i0;
		AP[k1+1][4] = Bdef[k][1];
		EJI[k1+1] = Bdef[k][1]-Bdef[k][3];
	}


/*Определение оценки вектора Р параметров деформации*/
	/*IKsun=(AP_t*AP+IKap)*IK*/
	transmatr(2*m, 5, &AP[0][0], &AP_t[0][0]);  /*AP->AP_t*/
	mulmatr( 5, 2*m, &AP_t[0][0], 2*m, 5, &AP[0][0], &C[0][0]); /*AP_t*AP->*/
	for (i=0; i<5; i++)
		C[i][i] += IKap;/*C+IKap*/

	mulmatrCh(5, 5, &C[0][0], IK, &IKsun[0][0]);
	
	if(inv5(&IKsun[0][0], &Ksun[0][0]))
	{
		mulmatrCh(5, 5, &Ksun[0][0], IK, &Ksun[0][0]);
		mulmatr( 5, 2*m, &AP_t[0][0], 2*m, 1, EJI, X/*5x1*/);
		mulmatr( 5, 5, &Ksun[0][0], 5, 1, X, SD->P/*5x1*/);
		q = 1;
	}

}

//SD->P[0] += Pa[0];
//SD->P[1] += Pa[1];
//SD->P[2] += Pa[2];
//SD->P[3] += Pa[3];
//SD->P[4] += Pa[4];

form_koef_C(Par_com, SD->P, SD->C);



#ifdef Pe4_rab
//--------D3 -------
if(q){
	strcpy(s2, "Ksun/Ksun_");

    (void) sprintf(sk, "%04d.txt", SD_ob->Nk);
    strcat(s2, sk);
	f1 = fopen(s2, "w");
	if (f1 != NULL){ 

		fprintf(f1,"\n D2 = \n");
	for(i = 0; i <= Par_target->Nd2_end[2]; i++)
		fprintf(f1,"%7.2f\t\t%7.2f\t\t%d\n",Par_target->D2[i].rj, Par_target->D2[i].ri, Par_target->D2[i].rp);

		fprintf(f1,"\n D3 = \n");
	for(i = 0; i <= Par_target->Nd2_end[2]; i++)
		fprintf(f1,"%7.2f\t\t%7.2f\t\t%d\n",SD->D3[i].rj, SD->D3[i].ri, SD->D3[i].rp);

		fprintf(f1,"\n Mz = \n");
	for(i = 0; i < 5; i++)
		fprintf(f1,"%e\t",X[i]);

		fprintf(f1,"\n\n Ksun = ");
	for(i = 0; i < 5; i++){
		fprintf(f1,"\n");
		for(j = 0; j < 5; j++)
			fprintf(f1,"%e\t",Ksun[i][j]);//7.4f
	}

	fprintf(f1,"\n\n IKsun = ");
	for(i = 0; i < 5; i++){
		fprintf(f1,"\n");
		for(j = 0; j < 5; j++)
			fprintf(f1,"%e\t",IKsun[i][j]);//7.4f
	}

	fprintf(f1,"\n\n AP = ");
	for(i = 0; i < m/*2*m_max*/; i++){
		fprintf(f1,"\n");
		for(j = 0; j < 5; j++)
			fprintf(f1,"%e\t",AP[i][j]);//7.4f
	}

	fprintf(f1,"\n\n Bdef = ");
	for(i = 0; i < m/*2*m_max*/; i++){
		fprintf(f1,"\n");
		for(j = 0; j < 4; j++)
			fprintf(f1,"%e\t",Bdef[i][j]);//7.4f
	}

	fprintf(f1,"\n\n EJI = \n");
		for(j = 0; j < m; j++)
			fprintf(f1,"%e\n",EJI[j]);//7.4f

		fprintf(f1,"\n\nP = %7.6f\t%7.6f\t%7.6f\t%7.6f\t%7.6f\n",
		SD->P[0], SD->P[1], SD->P[2], SD->P[3], SD->P[4]); //добавляется массив Ра (вставка Радькова)
 	}
	fclose(f1);

	//печать Д3 в отдельную папку (Женя)
	strcpy(s3, "D3/D3_");
    (void) sprintf(sk2, "%04d.txt", SD_ob->Nk);
    strcat(s3, sk2);
	f1 = fopen(s3, "w");
	if (f1 != NULL)
	{
		for(i = 0; i <= Par_target->Nd2_end[2]; i++)
			fprintf(f1,"%f\t%f\t%d\n",SD->D3[i].rj, SD->D3[i].ri, SD->D3[i].rp);
	}
	fclose(f1);
}
#endif
return q;	
}

int XMO_OH_2_7_8_1 (int i, int j, double *C, par_com_t *Par_com, double *ik, double *jk)
{
	double ej,ei;
#ifdef Pe4_rab
		FILE *f1;
		char s2[156], sk[15];

		strcpy(s2, "Ksun/koor");
#endif

	ej = C[0] + C[2]*j + C[4]*i + C[6]*sin(Par_com->k1s*j + Par_com->k2s);
	ei = C[1] + C[3]*j + C[5]*i + C[7]*sin(Par_com->k3s*i + Par_com->k4s);
	*ik = (double)i - ei;
	*jk = (double)j - ej;

#ifdef Pe4_rab
	f1 = fopen(s2, "a+");
	if (f1 != NULL) 

	fprintf(f1,"i = %d\tj = %d\nei = %7.6f\tej = %7.6f\nik = %7.6f\tjk = %7.6f\nC[0] = %7.6f\tC[1] = %7.6f\tC[2] = %7.6f\tC[3] = %7.6f\t"
				"C[4] = %7.6f\tC[5] = %7.6f\tC[6] = %7.6f\tC[7] = %7.6f\n\n",
					i, j, ei, ej, *ik, *jk, C[0], C[1], C[2], C[3], C[4], C[5], C[6], C[7]);

	fclose(f1);
#endif
	return 1;
}
#endif
