#ifndef FM_O1_DLL_H
#define FM_O1_DLL_H 

#include <vector>
#include <map>

#if defined(_MSC_VER)
    //  Microsoft 
    #define FM_EXPORT __declspec(dllexport)
    #define FM_IMPORT __declspec(dllimport)
#elif defined(__GNUC__)
    //  GCC
    #define FM_EXPORT __attribute__((visibility("default")))
    #define FM_IMPORT
#endif
/*
 * Параметры накопления данных в технологических циклических
 * буферах покадрово формируемых однотипных выходных структур
 * (ОВС, например записи каталогов М32). Кроме параметров,
 * структура данных буфера содержит циклически заполняемые
 * подмассив атрибутов покадровых записей и подмассив ОВС.
 */
typedef struct
{
    int init_flag; /* флаг инициализации буфера */
    int max1;      /* предельное число кадров для покадровых записей */
    int max2;      /* предельное число однотипных выходных структур */
    int count_nk_cel; /* общее число кадров с записями */
    int buf_nk_cel;/* число кадров с записями в буфере */
    int count_cel; /* общее число экземляров ОВС за период накопления */
    int buf_cel;   /* текущее число экземляров ОВС в буфере */
    int start_attr;/* начальный индекс по подмассиву атрибутов */
    int last_attr; /* конечный индекс по подмассиву атрибутов */
    int start_ind; /* начальный индекс по подмассиву ОВС */
    int last_ind;  /* конечный индекс по подмассиву ОВС */
} MSG_service;

class MsgParam
{
public:
	enum TYPES {MDT_INT = 0, MDT_FLOAT, MDT_DOUBLE, MDT_TIME};
	MsgParam(){}
	explicit MsgParam(int int_val, int _err = 0)
		: i_val(int_val), d_val(int_val), err(_err), type(MDT_INT)
	{}
	explicit MsgParam(double dbl_val, TYPES _type = MDT_DOUBLE, double _err = 0.0001)
		: i_val(dbl_val), d_val(dbl_val), err(_err), type(_type)
	{}
	explicit MsgParam(float dbl_val, TYPES _type = MDT_FLOAT, double _err = 0.0001)
		: i_val(dbl_val), d_val(dbl_val), err(_err), type(_type)
	{}
	TYPES type;
	int i_val;
	double d_val;
	double err;
};


struct MessagesData_2
{
	enum MSG_DATA_2 {
		N_CEL = 0, NOM_JV, P_SOOB, NN_JV, PR_K,
		SHST, DLST, EE, AE, BE, T_OBN_S, T_OBN_DS, TNAB,
		P_DS, P_BAO, NOM_TR, Q_MIN, Q_MAX, H_MIN, H_MAX,
		ALFA, BETA, P_CAM, P_VOSST, P_SB, P_BLAG, PID, PARAMS_COUNT
	};

	MSG_service service;
	std::vector<std::vector<MsgParam> > data;
};


struct MessagesData
{
	/*
	NCEL	Номер цели (int)
	N_K		Номер кадра (int)
	nom_b	Номер объекта в Cat_B (int)
	nom_M	Номер объекта в M32 (int)
	p_soob	Признак типа сообщения (0 – предварительное, 1 – окончательное, 2 – ложное) (int)
	p_tr	Признак типа объекта (0 – одиночный, 1 - НГЦ) (int)
	shst	Оценка широты точки старта (double)
	dlst	Оценка долготы точки старта (double)
	ee	Угол наклона большой полуоси (double)
	ae	Большая полуось доверительного эллипса (double)
	be	Малая полуось доверительного эллипса (double)
	t_obn	Время обнаружения (double)
	t_sopr	Время сопровождения (double)
	t[4]	Массив времен сопровождения первой, второй, третьей и четвертой ступени траектории (double)
	azst	Точечная оценка азимута (double)
	dazst	Полуразмер интервала для азимута (double)
	p_cam	Признак первой камеры (0 – ШПК, 1 – УПК) (int)
	p_cam1	Признак второй камеры (0 – ШПК, 1 – УПК) (int)
	p_ident0	Признак идентификации (int)
	p_blag	Признак обнаружения первой отметки траектории вне зоны предблика (int)
	n_n	Нижняя граница оценки количества обнаруженных объектов (int)
	n_v	Верхняя граница оценки количества обнаруженных объектов (int)
	Pd	Признак достоверности обнаружения в M32 (int)
	n_st	Нижняя граница оценки времени старта (int)
	x0	Координата первой точки траектории по отсчетам (int)
	y0	Координата первой точки траектории по строкам (int)
	tmin	Нижняя граница оценки времени старта (double)
	tmax	Верхняя граница оценки времени старта (double)
	a01	Коэффициент нулевой степени полинома, аппроксимирующего движение объекта по азимуту в начале траектории (double)
	a11	Коэффициент первой степени полинома, аппроксимирующего движение объекта по азимуту в начале траектории (double)
	a21	Коэффициент второй степени полинома, аппроксимирующего движение объекта по азимуту в начале траектории (double)
	b01	Коэффициент нулевой степени полинома, аппроксимирующего движение объекта по углу места в начале траектории (double)
	b11	Коэффициент первой степени полинома, аппроксимирующего движение объекта по углу места в начале траектории (double)
	b21	Коэффициент второй степени полинома, аппроксимирующего движение объекта по углу места в начале траектории (double)
	a02	Коэффициент нулевой степени полинома, аппроксимирующего движение объекта по азимуту в конце траектории (double)
	a12	Коэффициент первой степени полинома, аппроксимирующего движение объекта по азимуту в конце траектории (double)
	a22	Коэффициент второй степени полинома, аппроксимирующего движение объекта по азимуту в конце траектории (double)
	b02	Коэффициент нулевой степени полинома, аппроксимирующего движение объекта по углу места в конце траектории (double)
	b12	Коэффициент первой степени полинома, аппроксимирующего движение объекта по углу места в конце траектории (double)
	b22	Коэффициент второй степени полинома, аппроксимирующего движение объекта по углу места в конце траектории (double)
	tip	Тип объекта (int)
	kl	Класс (int)
	gos	Госпринадлежность (int)
	p_vosst	Признак восстановленной служебной информации (0 – нет, 1 - есть) (int)
	p_sb	Признак наличия сбоев (int)
	Nsbkdr	Общее количество пропущенных кадров (int)
	Nsbfr	Общее количество сбойных фреймов (int)
	NsbPO	Общее количество сбоев в ПО (int)
	NB_SLI	Общее количество сбоев отсутствия служебной информации (int)
	n_aM32	Число авангардных объектов (int)
	p_azim	Признак определения азимута (0 – азимут не определяется, 1 – азимут определяется) (int)
	Pr	Признак объекта (0 – действительный, 2 - ложный) (int)
	R	????(int)
	ROR	Район (int)
	*/
	//ПОРЯДОК НЕ МЕНЯТЬ!!! иначе типы проставлять руками
	enum MSG_DATA {N_CEL = 0, N_K,		NOM_B,	NOM_M,	P_SOOB,	P_TR,	SHST,	 DLST,	EE,		AE, 
			  BE,		 T_OBN,		T_SOPR, T1,		T2,		T3,		T4,		 AZST,	DAZST,	P_CAM, 
			  P_CAM1,	 P_IDENT0,	P_BLAG, N_N,	N_V,	PD,		N_ST,	 X0,	Y0,		T_MIN, 
			  T_MAX,	 A01,		A11,	A21,	B01,	B11,	B21,	 A02,	A12,	A22, 
			  B02,		 B12,		B22,	TIP,	KL,		GOS,	P_VOSST, P_SB,	NSBKDR, NSBFR, 
			  NSBPO,	 NB_SLI,	N_AM32,	P_AZIM, PR, R, ROR, PARAMS_COUNT};
	MSG_service service;
	std::vector<std::vector<MsgParam> > data;
};

#ifdef __cplusplus
extern "C" {
#endif
FM_EXPORT void setMinDecimalsInFname(int min_dec);
FM_EXPORT int catchMessages(char* dir, int start_num, int end_num, 
											MessagesData* msgs_data, int need_xls = 0);
FM_EXPORT int catchMessagesFromOneFrame(const std::string& fname, MessagesData* msgs_data, MessagesData_2* msgs_data_2, int need_xls = 0);
#ifdef __cplusplus
}
#endif
#endif