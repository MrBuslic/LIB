#ifndef LMATH_H

#define LMATH_H

#include "mdmkdef.h"

#if	defined	__cplusplus
extern	"C"	{				//	Assume C declarations for C++
#endif	//	__cplusplus


/* Определение используемых математических констант                     */

/* Точностные константы*/
#define CALC_MIN						1.0e-40
#define CALC_INT						0.5
#define CALC_FLOAT						0.000001
#define CALC_PRECISION		            0.000000000001

/* Коды ошибок															*/
#define MMATH_OK                0		/* Код отсутствия ошибки */
#define MMATH_INVM_NOMEM        11001   /* Не выделяется память при обращении матрицы */
#define MMATH_INVM_DETZ         11002   /* Детерминант матрицы равен нулю */
#define MMATH_RK1_NOMEM         11003   /* Не выделяется память в RK_1STEP */
#define MMATH_FELB_NOMEM        11004   /* Не выделяется память в FELB */
#define MMATH_INVFFTSIZE        11005   /* Недопустимый размер изображения для двумерного БПФ */
#define MMATH_FFT2_NOMEM        11006   /* Не выделяется память для двумерного БПФ */
#define MMATH_INVIMAGESIZE      11007   /* Размер изображения не соответствует среде двумерного БПФ */
#define MMATH_INVSPECTRUMSIZE   11008   /* Размер спектра не соответствует среде двумерного БПФ */
#define MMATH_HARMNUM			11009   /* Малое число для гармонического среднего */
#define MMATH_HARMZERO			11010   /* Нулевой знаменатель для гармонического среднего */
#define MMATH_NOSMOOTH          11011   /* Недостаточное количество отсчетов для сглаживания */
#define MMATH_ITERINFIN			11012   /* Итерационный процесс решения уравнения расходится */
#define MMATH_ROOTOUT			11013   /* Корень уравнения вне отрезка */
#define MMATH_NOPREC			11014   /* Не достигнута заданная точность */
#define MMATH_INVGAMMA			11015   /* Отрицательный аргумент гамма-функции */
#define MMATH_GAMMAOVER			11016   /* Переполнение при вычислении гамма-функции */
#define MMATH_INVBETA			11017   /* Отрицательный аргумент бета-функции */
#define MMATH_BETAOVER			11018   /* Переполнение при вычислении бета-функции */
#define MMATH_INVPSDSIZE		11019   /* Размер спектральной ПМ не соответствует среде двумерного БПФ */
#define MMATH_INVAPSSIZE		11020   /* Рассогласование размеров периодограммы, амплитудного и фазового спектров */
#define MMATH_INVPOLY			11021   /* Многоугольник не существует */
#define MMATH_IPOLY_NOMEM       11022   /* Не выделяется память при закрашивании многоугольника */
#define MMATH_IPOLY_INTERSECT   11023   /* Самопересечение контура многоугольника */

/* Макросы																*/
#define ENTIER(a,b)       ((a)/(b))

/*======================================================================*/
/* Алгебра                                                              */

/* Функции                                                              */
int FSign(double x);
int OMATR(double a[][6]);
void ADJUST(int n, double** A, int i, int j, double d, double** B);
void TRAN_KM(int N, double** A);
int INVERS_SM(int N, double** A);

/* (PI/180.0)     Radians in one angular degree                         */
#define MDM_RAD_PER_DEGREE              0.01745329251994329577
#define MDM_DEGREE_PER_RAD              57.2957795130823208768

/* Microradians in one radian                                           */
#define MDM_MCRAD_PER_RAD               1000000.

/*======================================================================*/
/* Геометрия                                                            */

/* Константы описания положения отрезка:
    (X1,Y1) - координаты начала отрезка;
    (X2,Y2) - кординаты конца отрезка;
    Z -> ноль; N -> значение меньше нуля; P -> значение больше нуля
 */
#define PIP_XZERO                 0
#define PIP_XNEGATIVE             1
#define PIP_XPOSITIVE             2
#define PIP_YZERO                 0
#define PIP_YNEGATIVE             10
#define PIP_YPOSITIVE             20
#define PIP_POINT_BASE            100
#define PIP_ZY1_PX1_ZY2_NX2       102
#define PIP_NY1_ZX1_ZY2_NX2       110
#define PIP_NY1_PX1_ZY2_NX2       112
#define PIP_PY1_ZX1_ZY2_NX2       120
#define PIP_PY1_PX1_ZY2_NX2       122
#define PIP_ZY1_NX1_ZY2_PX2       201
#define PIP_NY1_ZX1_ZY2_PX2       210
#define PIP_NY1_NX1_ZY2_PX2       211
#define PIP_PY1_ZX1_ZY2_PX2       220
#define PIP_PY1_NX1_ZY2_PX2       221
#define PIP_ZY1_NX1_NY2_ZX2       1001
#define PIP_ZY1_PX1_NY2_ZX2       1002
#define PIP_PY1_ZX1_NY2_ZX2       1020
#define PIP_PY1_NX1_NY2_ZX2       1021
#define PIP_PY1_PX1_NY2_ZX2       1022
#define PIP_ZY1_NX1_NY2_NX2       1101
#define PIP_ZY1_PX1_NY2_NX2       1102
#define PIP_NY1_ZX1_NY2_NX2       1110
#define PIP_NY1_PX1_NY2_NX2       1112
#define PIP_PY1_ZX1_NY2_NX2       1120
#define PIP_PY1_NX1_NY2_NX2       1121
#define PIP_PY1_PX1_NY2_NX2       1122
#define PIP_ZY1_NX1_NY2_PX2       1201
#define PIP_ZY1_PX1_NY2_PX2       1202
#define PIP_NY1_ZX1_NY2_PX2       1210
#define PIP_NY1_NX1_NY2_PX2       1211
#define PIP_PY1_ZX1_NY2_PX2       1220
#define PIP_PY1_NX1_NY2_PX2       1221
#define PIP_PY1_PX1_NY2_PX2       1222
#define PIP_ZY1_NX1_PY2_ZX2       2001
#define PIP_ZY1_PX1_PY2_ZX2       2002
#define PIP_NY1_ZX1_PY2_ZX2       2010
#define PIP_NY1_NX1_PY2_ZX2       2011
#define PIP_NY1_PX1_PY2_ZX2       2012
#define PIP_ZY1_NX1_PY2_NX2       2101
#define PIP_ZY1_PX1_PY2_NX2       2102
#define PIP_NY1_ZX1_PY2_NX2       2110
#define PIP_NY1_NX1_PY2_NX2       2111
#define PIP_NY1_PX1_PY2_NX2       2112
#define PIP_PY1_ZX1_PY2_NX2       2120
#define PIP_PY1_PX1_PY2_NX2       2122
#define PIP_ZY1_NX1_PY2_PX2       2201
#define PIP_ZY1_PX1_PY2_PX2       2202
#define PIP_NY1_ZX1_PY2_PX2       2210
#define PIP_NY1_NX1_PY2_PX2       2211
#define PIP_NY1_PX1_PY2_PX2       2212
#define PIP_PY1_ZX1_PY2_PX2       2220
#define PIP_PY1_NX1_PY2_PX2       2221

/* Индексы осей трехмерного пространства                                */
#define X_AXIS                  0
#define Y_AXIS                  1
#define Z_AXIS                  2

/* Functions                                                            */
MBOOL PointInPolygon(double xp, double yp, int n, MdmPOINT *Poly);
int IndicatePoly(int NV, MdmPOINT *vertex, BYTE Code, BIMG *img);

/*======================================================================*/
/* Стереометрия                                                         */

/* Функции                                                              */
int RayCrossSphere(double Upoint[], double Rpoint, double Vray[],
				   double Rsphere, double Ucross[]);
int RayCrossEllipsoid(double Upoint[], double Rpoint, double Vray[],
					  double Semiaxis[], double Ucross[]);
int PointInRegion(double Longitude, double Latitude,
				  int n, MdmPOINT *Region);

/*======================================================================*/
/* Тригонометрия                                                        */

/* Допустимая точность sin(pi/2) и sin(0)                               */
#define MDM_PREC_SINE				1.0e-14

/* Функции                                                              */
void UGOLM(double y, double x, double *alpha);
double Angle1pi(double alpha);
double Angle2pi(double alpha);
void G2GMS(double gg, int *g, int *m, double *s);
void GMS2G(int g, int m, double s, double *gg);

/*======================================================================*/
/* Векторный анализ                                                     */

/* Функции                                                              */
double VectLength(double V[]);
void VectNorm(double V[]);
void LinearComb(double Cu, double U[], double Cv, double V[], double W[]);
double ScalarProduct(double V1[], double V2[]);
void VectProduct(double V1[], double V2[], double V3[]);
void UM_MV_3(double M[][3], double U[], double V[]);
void UM_VM_3(double U[], double M[][3], double V[]);
void UM_MV_6(double M[][6], double U[], double V[]);
void UM_MM_3(double a[][3], double b[][3], double c[][3]);
void UM_MM_6(double a[][6], double b[][6], double c[][6]);
double UGOL_VEKT(double V1[], double V2[]);

/*======================================================================*/
/* Датчики псевдослучайных чисел                                        */

/* Константы                                                            */
#define PRND_MASK						1073741824L
#define PRND_BITS_NUMBER				31
#define PRND_MODULUS					2147483647.0
#define PRND_FACTOR						16807.0
#define PRND_NORMAL_CONST				6.
#define PRND_NORMAL_ITER				12
#define PRND_GAMMA_LIM					1.0e-06

/* Функции                                                              */
void SetSeed(double Seed);
double GetSeed(void);
double PseudoRandom(void);
double PseudoNormal(void);
double PseudoLogNormal(double m, double sigma);
double PseudoCauchy(void);
double PseudoExtrem(void);
int PseudoBinom(int n, double p);
int PseudoPoisson(double lambda);
double PseudoGamma(double c);
double Norm2LogN(double mu, double sigma, double ksi,
				 double m, double s);


/* ERF constants                                                        */
#define MERF_BOUNDARY					3.0
#define MERF_NUM1						26
#define MERF_NUM2						23
#define MIERF_STEP						1.0
#define MIERF_PREC						1.0e-15

double Erf(double arg);
double InvErf(double arg);

#define GAMMA_OVERFLOW					55.0
int Gamma(double x, double *Gamma);
int Beta(double p, double q, double *Beta);
double arcsn(double x);
double arccs(double x);

void RotationXMatrix(double alpha, double m[][3]);
void RotationYMatrix(double alpha, double m[][3]);
void RotationZMatrix(double alpha, double m[][3]);
void Cart2Spher(double V[], double *R, double *lambda, double *phi);
void Spher2Cart(double R, double lambda, double phi, double V[]);
void GCCS2ENLMatrix(double U[], double M[][3]);

int RK_1STEP(double x, double* y, double h, int n,
			 int (F)(double x, int n, double* r, double* z),
			 double* x1, double* y1);
int RK_FELB_5_1STEP(double x, double* y, double h, int n,
					int (F)(double x, int n, double* r, double* z),
					double* x1, double* y1, double* te);

#pragma pack (1)

/* FFT environment parameters                                           */
typedef struct {
   MBOOL ASFFTflag;			    /* arbitrary size FFT flag              */
   int SequenceSize;            /* sequence size in real number         */
   UINT FFTIterations;          /* number of FFT iterations             */
   UINT FFTSize;                /* FFT sequence size in complex numbers */
   double *RotationCoefs;       /* complex FFT rotations coefficients   */
   double *FilterCoefs;         /* filter coefficients                  */
   double *FilterFourierCoefs;  /* filter Fourier coefficients          */
   double *cx;                  /* sequence of FFTsize complex numbers  */
}  FFT_ENVIRONMENT;

/* Image FFT environment parameters                                     */
typedef struct {
   FFT_ENVIRONMENT LineEnv;
   FFT_ENVIRONMENT ColumnEnv;
}  FFT2_ENVIRONMENT;

#pragma pack ()

void SetRotationCoefs(int SequenceSize, double *RotationCoefs);
void SetASFFTCoefs(int SequenceSize, UINT FFTIterations,
				   double *RotationCoefs, double *FilterCoefs,
				   double *FilterFourierCoefs);
void VFFT(MBOOL FFTflag, UINT IterationsNumber,
		  double *RotationCoefs, double *cx);
void ASFFT(MBOOL FFTflag, int SequenceSize, double *FilterCoefs,
		   UINT IterationsNumber, double *RotationCoefs,
		   double *FilterFourierCoefs, double *cx);
int DefFFT2Env(int ImageYsize, int ImageXsize, FFT2_ENVIRONMENT *Env,
			   FIMG *Image, FIMG *Spectrum);
void DstrFFT2Env(FFT2_ENVIRONMENT *Env, FIMG *Image, FIMG *Spectrum);
int ImageFFT(MBOOL FFTflag, FFT2_ENVIRONMENT *Env,
			 FIMG *src, FIMG *dst);

void FLI(float *Y1, float *Y2, float Kin, int n, float *Y);
void InterpolationIndex(int N, float *A, float *argument, int *INumber);
double Polynom(int n, double *c, double x);
void SR_ARIFM(int n, double *M, double *SRED_ARIFM);
void SR_GEOM(int n, double *M, double *SRED_GEOM);
int SR_HARM(int n, double *M, double *SRED_GARM);
void SR_KVADR(int n, double *M, double *SRED_KVADR);
double SIMPSON(int N, double A, double B, double *y);
int SMOOTH(int N, double *x);
int ROOT(double (*F)(double x), double A, double EPS, int N,
		 double *G, double *C);
int BISECTIA(double (*F)(double x), double A, double B, double EPS,
			 double *G);
int MXORD(double (*F)(double x), double A, double B, double EPS,
		  double *t);
int MSTEFENSEN(double (*F)(double x), double A, double EPS, int N,
			   double *G);
void ImageSort(FIMG *img);


/* GEO spectral window coefficients                                     */
#define GEO_SW0                   1.0
#define GEO_SW1                   0.1817
#define GEO_SW2                   -0.1707
#define GEO_SW3                   0.1476

/* PSD centre coordinate calculating                                    */
#define PSD_CENTRE(n)     (n-ENTIER(n,2)-1)

int PSD(FIMG *Image, FFT2_ENVIRONMENT *Env,
		FIMG *Spectrum, FIMG *PSD);
int AmPh2Sp(FIMG *Amp, FIMG *Phase, FIMG *Spectrum);
int Sp2AmPh(FIMG *Spectrum, FIMG *Amp, FIMG *Phase);
void meanrms(FIMG *img, double *m, double *s);

#if	defined	__cplusplus
	}						//	Assume C declarations for C++
#endif	//	__cplusplus

#endif


