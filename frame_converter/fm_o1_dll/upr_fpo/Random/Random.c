/*************************************************************************
	Проект		:	mmath
	Название	:	Библиотека математических функций
	Файл		:	random.c
	Назначение	:	Функции датчиков псевдослучайных чисел
	Описание	:	Файл содержит математические функции получения
				:	псевдослучайных чисел с различными законами
				:	распределения.
	Язык		:	C
**-----------------------------------------------------------------------
	Требования	:	
**-----------------------------------------------------------------------
	Точки входа	:	SetSeed
				:	GetSeed
				:	PseudoRandom
				:	PseudoNormal
	Зависимости	:	fmod							math.h
**-----------------------------------------------------------------------
	Переменные
	-глобальные	:	нет
	-статические:	seed		- начальное число датчиков
				:				  псевдослучайных чисел
	-внешние	:	нет
*************************************************************************
	Версия		:	Версия 1.00, 10.04.2005
	История		:	Версия 1.00, 10.04.2005	Разработка
				:	Версия 2.00, 05.05.2006	Добавление датчиков
*************************************************************************/
#include <math.h>
#include "mmath.h"

static double		seed;

/************************************************************************
	Функция		:	SetSeed
	Назначение	:	Инициализация датчиков псевдослучайных чисел
	Описание	:	Функция предоставляет возможность установить значение
				:	начального числа датчиков псевдослучайных чисел.
				:	Значение входного параметра должно быть натуральным
				:	нечетным числом. Проверка допустимости значения
				:	входного параметра не производится.
**-----------------------------------------------------------------------
	Вход		:	Seed		- значение начального числа датчиков
				:				  псевдослучайных чисел
	Вход/Выход	:	нет
	Выход		:	нет
	Возврат		:	нет
	Ошибки		:	нет
**-----------------------------------------------------------------------
	Вызовы		:	fmod							math.h
	Переменные
	-глобальные	:	нет
	-статические:	seed		- начальное число датчиков
				:				  псевдослучайных чисел
	-внешние	:	нет
	Макросы		:	нет
*************************************************************************/
void SetSeed(double Seed)
{
	seed = fmod(Seed, PRND_MODULUS);
}

/************************************************************************
	Функция		:	GetSeed
	Назначение	:	Получение значения начального числа датчиков
				:	псевдослучайных чисел
	Описание	:	Функция предоставляет возможность получить значение
				:	начального числа датчиков псевдослучайных чисел.
**-----------------------------------------------------------------------
	Вход		:	нет
	Вход/Выход	:	нет
	Выход		:	нет
	Возврат		:	seed		- начальное число датчиков
				:				  псевдослучайных чисел
	Ошибки		:	нет
**-----------------------------------------------------------------------
	Вызовы		:	нет
	Переменные
	-глобальные	:	нет
	-статические:	seed		- начальное число датчиков
				:				  псевдослучайных чисел
	-внешние	:	нет
	Макросы		:	нет
*************************************************************************/
double GetSeed(void)
{
   return (seed);
}

/************************************************************************
	Функция		:	PseudoRandom
	Назначение	:	Получение значения равномерно распределенного
				:	псевдослучайного числа
	Описание	:	Начальное число датчиков псевдослучайных чисел
				:	изменяется по рекуррентной формуле и используется
				:	при вычислении равномерно распределенного в интервале
				:	(0;1) псевдослучайного числа.
**-----------------------------------------------------------------------
	Вход		:	нет
	Вход/Выход	:	нет
	Выход		:	нет
	Возврат		:	Random		- значение равномерно распределенного в
				:				  интервале (0;1) псевдослучайного числа
	Ошибки		:	нет
**-----------------------------------------------------------------------
	Вызовы		:	fmod							math.h
	Переменные
	-глобальные	:	нет
	-статические:	seed		- начальное число датчиков
				:				  псевдослучайных чисел
	-внешние	:	нет
	Макросы		:	нет
*************************************************************************/
double PseudoRandom(void)
{
   double			Random;

   Random = PRND_FACTOR*seed;
   seed = fmod(Random, PRND_MODULUS);
   Random = seed/PRND_MODULUS;
   return (Random);
}

/************************************************************************
	Функция		:	PseudoNormal
	Назначение	:	Получение значения нормально распределенного
				:	псевдослучайного числа
	Описание	:	Начальное число датчиков псевдослучайных чисел
				:	изменяется по рекуррентной формуле и используется
				:	при вычислении равномерно распределенного в интервале
				:	(0;1) псевдослучайного числа. Псевдослучайное число,
				:	распределенное по нормальному закону со средним
				:	значением 0 и среднеквадратическим отклонением 1
				:	вычисляется с использованием суммирования равномерно
				:	распределенных в интервале (0;1) чисел.
**-----------------------------------------------------------------------
	Вход		:	нет
	Вход/Выход	:	нет
	Выход		:	нет
	Возврат		:	Normal		- значение нормально распределенного
				:				  псевдослучайного числа
	Ошибки		:	нет
**-----------------------------------------------------------------------
	Вызовы		:	fmod							math.h
	Переменные
	-глобальные	:	нет
	-статические:	seed		- начальное число датчиков
				:				  псевдослучайных чисел
	-внешние	:	нет
	Макросы		:	нет
*************************************************************************/
double PseudoNormal(void)
{
   int i;
   double Random;
   double Normal;

   Normal = 0;
   for (i=0; i < PRND_NORMAL_ITER; i++)
   {
      Random = PRND_FACTOR*seed;
      seed = fmod(Random, PRND_MODULUS);
      Random = seed/PRND_MODULUS;
      Normal += Random;
   }
   Normal -= PRND_NORMAL_CONST;
   return (Normal);
}

double PseudoLogNormal(double m, double sigma)
{
   int i;
   double Random;
   double Normal, LogNormal;

   Normal = 0;
   for (i=0; i < PRND_NORMAL_ITER; i++)
   {
      Random = PRND_FACTOR*seed;
      seed = fmod(Random, PRND_MODULUS);
      Random = seed/PRND_MODULUS;
      Normal += Random;
   }
   Normal -= PRND_NORMAL_CONST;
   Normal = sigma*Normal;
   LogNormal = m*exp(Normal);
   return (LogNormal);
}

double PseudoCauchy(void)
{
   double Random;
   double Cauchy;

   Random = PRND_FACTOR*seed;
   seed = fmod(Random, PRND_MODULUS);
   Random = seed/PRND_MODULUS;
   Cauchy = tan(MDM_2PI*Random);
   return (Cauchy);
}

double PseudoExtrem(void)
{
   double Random;
   double Extrem;

   Random = PRND_FACTOR*seed;
   seed = fmod(Random, PRND_MODULUS);
   Random = seed/PRND_MODULUS;
   Extrem = log(-(log(Random)));
   return (Extrem);
}

int PseudoBinom(int n, double p)
{
   int i;
   double Random;
   int Binom;

   Binom = 0;
   for (i=0; i < n; i++)
   {
      Random = PRND_FACTOR*seed;
      seed = fmod(Random, PRND_MODULUS);
      Random = seed/PRND_MODULUS;
	  if (Random < p)
		  Binom++;
   }
   return (Binom);
}

int PseudoPoisson(double lambda)
{
   double Random, Pr, f;
   int Poisson;

   Random = PRND_FACTOR*seed;
   seed = fmod(Random, PRND_MODULUS);
   Random = seed/PRND_MODULUS;
   Pr = 0;
   f = exp(-lambda);
   Poisson = 0;
   do
   {
      Pr += f;
	  Poisson++;
      f = lambda*f/Poisson;
   } while (Pr < Random);
   Poisson--;
   return (Poisson);
}

double PseudoGamma(double c)
{
   int i, N;
   double Random, S1, S2;
   double Gamma, Erlang;

   Gamma = 0;
   N = (int)floor(c+PRND_GAMMA_LIM);
   if (N > 0)
   {
	   Erlang = 1.;
	   for (i=0; i < N; i++)
	   {
		  Random = PRND_FACTOR*seed;
		  seed = fmod(Random, PRND_MODULUS);
		  Random = seed/PRND_MODULUS;
		  Erlang *= Random;
	   }
	   Gamma = -log(Erlang);
	   c -= N;
   }

   if (c >= PRND_GAMMA_LIM)
   {
	   do
	   {
		  Random = PRND_FACTOR*seed;
		  seed = fmod(Random, PRND_MODULUS);
		  Random = seed/PRND_MODULUS;
		  S1 = exp(log(Random)/c);
		  Random = PRND_FACTOR*seed;
		  seed = fmod(Random, PRND_MODULUS);
		  Random = seed/PRND_MODULUS;
		  S2 = exp(log(Random)/(1-c));
	   } while (S1+S2 > 1.);
	   Random = PRND_FACTOR*seed;
	   seed = fmod(Random, PRND_MODULUS);
	   Random = seed/PRND_MODULUS;
	   Gamma = Gamma-S1/(S1+S2)*log(Random);
   }
   return (Gamma);
}

double Norm2LogN(double mu, double sigma, double ksi,
				 double m, double s)
{
	double eta;

	eta = m*exp(s*(ksi-mu)/sigma);
	return eta;
}