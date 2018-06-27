/************************************************************************
	Файл		:	mdmkdef.h
	Назначение	:	Заголовочный файл объявлений
	Описание	:	Этот файл содержит определения констант и объявления
				:	типов и переменных для библиотек и приложений.
	Язык		:	C
-------------------------------------------------------------------------
	Требования	:
-------------------------------------------------------------------------
	Зависимости	:
*************************************************************************
	Версия		:	Версия 1.00, 10.12.05
	История		:	Версия 1.00, 10.12.05	Создание
*************************************************************************/

#ifndef		_MDMKDEF_H

#define		_MDMKDEF_H

#if			!defined(_WIN32)
#error ERROR: Поддерживаются только приложения WIN32!
#endif

#if	defined	__cplusplus
extern	"C"	{				//	Assume C declarations for C++
#endif	//	__cplusplus

/* Определение используемых системных констант							*/
#define MAXFILENAME				4096	/* максимальная длина файла		*/

/* Определение используемых математических констант
	MDM_SQRT2			- sqrt(2)
	MDM_SQRT3			- sqrt(3)
	MDM_1_SQRT2			- 1/sqrt(2)
	MDM_1_SQRT3			- 1/sqrt(3)
	MDM_LN2				- ln(2)
	MDM_LN3				- ln(3)
	MDM_LN10			- ln(10)
	MDM_PI				- pi			(число Пифагора)
	MDM_2PI				- 2*pi
	MDM_PI_2			- pi/2
	MDM_PI_4			- pi/4
	MDM_1_PI			- 1/pi
	MDM_1_2PI			- 1/(2*pi)
	MDM_2_PI			- 2/pi
	MDM_4_PI			- 4/pi
	MDM_SQRTPI			- sqrt(pi)
	MDM_SQRTPI_2		- sqrt(pi)/2
	MDM_SQRT2PI			- sqrt(2*pi)
	MDM_SQRTPI_SQRT2	- sqrt(pi/2)
	MDM_1_SQRTPI		- 1/sqrt(pi)
	MDM_2_SQRTPI		- 2/sqrt(pi)
	MDM_1_SQRT2PI		- 1/sqrt(2*pi)
	MDM_SQRT2_SQRTPI	- 1/sqrt(pi/2)
	MDM_E				- e				(число Эйлера)
	MDM_1_E				- 1/e
	MDM_LOG2E			- log2(e)
	MDM_LOG10E			- log10(e)
 */
#define MDM_SQRT2                       1.41421356237309504880
#define MDM_SQRT3                       1.73205080756887729353
#define MDM_1_SQRT2                     0.707106781186547524401
#define MDM_1_SQRT3                     0.57735026918962576451
#define MDM_LN2                         0.693147180559945309417
#define MDM_LN3                         1.09861228866810969140
#define MDM_LN10                        2.30258509299404568402
#define MDM_PI                          3.14159265358979323846
#define MDM_2PI                         6.28318530717958647692
#define MDM_PI_2                        1.57079632679489661923
#define MDM_PI_3                        1.047197551196597746154
#define MDM_PI_4                        0.785398163397448309616
#define MDM_1_PI                        0.318309886183790671538
#define MDM_1_2PI                       0.15915494309189533577
#define MDM_2_PI                        0.636619772367581343076
#define MDM_4_PI                        1.27323954473516268615
#define MDM_SQRTPI                      1.77245385090551602730
#define MDM_SQRTPI_2                    0.88622692545275851365
#define MDM_SQRT2PI                     2.506628274631000502416
#define MDM_SQRTPI_SQRT2                1.25331413731550025121
#define MDM_1_SQRTPI                    0.56418958354775628695
#define MDM_2_SQRTPI                    1.12837916709551257390
#define MDM_1_SQRT2PI                   0.39894228040143267794
#define MDM_SQRT2_SQRTPI                0.79788456080286535588
#define MDM_E                           2.71828182845904523536
#define MDM_1_E                         0.36787944117144232160
#define MDM_LOG2E                       1.44269504088896340736
#define MDM_LOG10E                      0.434294481903251827651

/*	Константы возвращаемых значений                                     */
#ifndef		RC_OK

#define		RC_OK				0
#define		RC_FAIL				-1

#endif		/* #ifndef RC_OK */

/*	Константы булевых значений                                          */
#ifndef		MTRUE

typedef		unsigned int		MBOOL;	/* Тип для булевых переменных   */
#define		MTRUE				1
#define		MFALSE				0

#endif		/* #ifndef MTRUE */

/*	Типы данных															*/
typedef unsigned char			BYTE;
typedef unsigned short			UWORD;
typedef unsigned int			UINT;
typedef unsigned long			ULONG;
typedef unsigned char*			PBYTE;
typedef unsigned short*			PUWORD;
typedef unsigned int*			PUINT;
typedef char*					PCHAR;
typedef int*					PINT;
typedef float*					PFLOAT;
typedef double*					PDOUBLE;
typedef unsigned char**			PPBYTE;
typedef unsigned short**		PPUWORD;
typedef float**					PPFLOAT;
typedef double**				PPDOUBLE;

#pragma pack (1)

///* Точка на плоскости                                                   */
typedef struct {
	double		x;
	double		y;
} MdmPOINT;

/* Изображение типа FLOAT												*/
typedef struct {
	int			Nl;				/*	количество строк					*/
	int			Nc;				/*	количество столбцов					*/
	PPFLOAT		ppimg;			/*	изображение							*/
} FIMG;

/* Изображение типа BYTE												*/
typedef struct {
	int			Nl;				/*	количество строк					*/
	int			Nc;				/*	количество столбцов					*/
	PPBYTE		ppimg;			/*	изображение							*/
} BIMG;

/* Cистемное время														*/
typedef struct
{
	int		d;			/* сутки */
	double	s;			/* секунды */
}KU_TimeDATA;

/*  календарная дата во времени СЕВ */
typedef struct
{
	int		y;          /* год */
	int		m;          /* месяц */
	int		d;          /* день */
	int		h;          /* часы */
	int		min;        /* минуты */
	double	sec;        /* секунды */
}KU_DateDATA;

typedef struct
{
	double	e,a; /* эксцентриситет, большая полуось*/
	double	tosk;/*оскулирующий период*/
	double	i,om,u,w,wm;
	double	hap,hpi;
}KU_OskPar;

typedef struct
{
 int	d;
 double	s;
 double	u;
}TimeDATA_u;

/* 09.06.2009 для алгоритмов общего назначения 2-этап - июнь-сентябрь 2009г. */
typedef struct
{
 double	e;     /* эксцентриситет                  */
 double	tosk;  /* оскулирующий период             */
 double	i;     /* наклонение орбиты               */
 double	om;    /* инерциальная долгота ВУО в ЭСК  */
 double	u;     /* аргумент широты в ЭСК           */
 double	wpi;   /* экваториальный аргумент перигея */
}KU_OSKP;

typedef struct
{
 double	e,a; /* эксцентриситет, большая полуось*/
 double	tosk,tdr;/*оскулирующий период и драконический период*/
 double	ig,omg,ug,wpg;
 double	hap,hpi;
 double	lg,fg;
}KU_INFOE;

/* 18.02.2010 для прогноза с массивами коррекции */
typedef struct              /* структура  массива коррекций */
{
 int n_kor;                 /* заданное число  коррекций                      */
 KU_TimeDATA Mtkor[360][2]; /* массив времён начала и конца коррекций(tn и tk)*/
 double MW[360][3];         /* массив возмущающих ускорений (Ws Wt Wb)
                               в орбитальной СК                               */
 int    TIPkor[360];        /* массив типа коррекции:
                                      0 - нет коррекции, 1 - ODУ, 2 - DDУ     */
}KU_MKOR;

#pragma pack ()

#if	defined	__cplusplus
	}						//	Assume C declarations for C++
#endif	//	__cplusplus

#endif		/* #ifndef _MDMKDEF_H */



