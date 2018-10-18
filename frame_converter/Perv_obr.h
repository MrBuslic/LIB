#ifndef PERV_OBR_H

#include <iostream>   
#include <cstdlib> 
#include <QString> 
#include <QFile> 
#include <QIODevice> 
#include <QDataStream> 

#define PERV_OBR_H

#define Nzs_max 6		// Количество зон по горизонтали
#define Nzo_max 6		// Количество зон по вертикали


#define N_def_max 53	// ????

typedef struct
{
	/* Размеры кадра по столбцам и строкам */
	int nx, ny;
	/* Число зон кадра по строкам и столбцам*/
	int Nzs, Nzo;
	/* Размер поля зрения для крайних элементов центральных строки и столбца */
	double omega_x, omega_y; /* В градусах */


#ifndef _BAO_PI2
	double ftrub, sin_ftrub, cos_ftrub, di, dj, K3, K5, K03, K05, i0, j0, ux, uy, uz;
	double etta0, etta1, etta2, etta3, etta4, etta5, etta6, etta7;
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


#ifdef _RASTR
	int N_def_beg[MAX_BM_PO], N_def_end[MAX_BM_PO];
#else
	int N_def;
#endif


	struct
	{
		int jmin, jmax, imin, imax;
	}
	M_def[N_def_max];

#ifdef _PKOOI_O2
	int m; //Исходное число расчетных точек на одной грани кадра (для XKO.OH.5.5)
	int mk; //Число строк в массиве Ipp равное числу расчетных точек на всех гранях кадра (для XKO.OH.5.5)
	int Nug[4]; //массив номеров угловых точек (для XKO.OH.5.5)
	double hz; //Высота обнаруживаемой цели при загоризонтном старте (для XKO.OH.5.5)
	int Ipp[16][2];// Массив Ipp[16x2]. Каждая строка состоит из двух чисел – номеров строки и номера столбца пикселей расчетных точек  границ кадра (для XKO.OH.5.5)

	int X0;
	double Tn[Vs];
#endif

	int Q;		// Разрядность, максимальная амплитуда
	int Qt;		// Число уровенй квантования сигнала после кусочно-линейного преобразования
	int X0;		// Значение амплитуды фона
	int D;		// Общее количество отметок на кадр
	int D1;		// Количество отметок в одной зоне
	int nk;		// количество каналов Тнп
	int nf;		// количество функций Тнп

	int d[4];	// Массив констант фильтров
	int a[4][4][4], b[4][4][4], c[4][4][4];		// Параметры обработки фильтрации

}
par_com_t;


typedef struct {
	unsigned short stroka;
	unsigned short otschet;
	unsigned short ampl;
	unsigned short kanal;
} struct_R1;

typedef struct {
	unsigned int Logging;		// Варианты отображения лога
	unsigned int F1_file;		// Запись промежуточных результатов фильтрации в файлы
	unsigned int F_file;		// Запись промежуточных результатов фона в файлы
	unsigned int X2_file;		// Запись промежуточных результатов вычитания фона в файлы

	// Память
	unsigned short *ADDR_X;
	unsigned short *ADDR_X2;
	unsigned short *ADDR_F1;
	unsigned short *ADDR_F;
	unsigned short *ADDR_K;
	unsigned short *ADDR_TNP;
	struct_R1 *ADDR_R1;

} Film_Param_t;

/**
*	\class Обработка файла КИА БАО
*
*/
class Perv_obr
{
public:
	Perv_obr(QString fileName, QString REZHIM, QString _FileNameToSave)
	{
		filename = fileName;
		rezhim = REZHIM;
		FileNameToSave = _FileNameToSave;
	};
	~Perv_obr(){};

	
	void calc();
	void CadrToQ10();
private:
	QString filename;
	QString rezhim;
	QString FileNameToSave;
	short *ADDR_X;
	par_com_t *Par_com;		// Параметры кадра
	Film_Param_t *Film_Param;	// Параметры фильма
	int N_kadr;				// номер текущего кадра
	//
	// Выход
	int *D;					// количество точечных отметок в массиве R1
	struct_R1 *ADDR_R1;		// Массив R1

	void get_cadr(par_com_t *par_com, unsigned short *ADDR_X);
	// Главная функция обработки
	int Obr_Perv_main(
		// Вход
		unsigned short *ADDR_X
		, par_com_t *Par_com		// Параметры кадра
		, int N_kadr				// номер текущего кадра
		, Film_Param_t *Film_Param	// Параметры фильма
		// Выход
		, struct_R1 *ADDR_R1		// Массив R1
		);
	int MezhKadr(
		par_com_t *Par_com		// Параметры кадра
		// Вход
		, unsigned short *ADDR_X			// Входной кадр после вычитания карты темнового тока
		, unsigned short *ADDR_F			// Входная карта фона
		// Выход
		, unsigned short *ADDR_X2			// Выходной кадр
		);
	int Filtration(
		// вход
		par_com_t *Par_com	// Параметры кадра
		, unsigned short *ADDR_TNP		// Таблица нелинейных преобразований
		, unsigned short *ADDR_X		// входной кадр

		// выход
		, unsigned short *ADDR_F1	// Выходной кадр после фильтрации
		, unsigned short *ADDR_K		// Карта каналов

		);
	
};

#endif