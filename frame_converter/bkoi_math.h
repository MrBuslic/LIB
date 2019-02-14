#ifndef BKOI_MATH_H
#define BKOI_MATH_H
#include <numeric>
#include <qbytearray.h>
#include <qstring.h>
#include <qlist.h>
#include <qvector.h>
#include <math.h>
#include <qstringlist.h>
#include "Proc_vosst_adapter.h"
#include "easy_frame_io.h"

struct BKOI_D_val
{
	BKOI_D_val(int _x = -1, int _y = -1, quint16 _A = 0) 
		: x(_x), y(_y), A(_A)
	{}
	int x;
	int y;
	quint16 A;
};

class BKOIMath
{
public:
	BKOIMath(){}
	/**
	*	\brief Функция установки количества байт в строке
	*	\param b_str - количество байт в строке
	*/
	void setWordsInStr(int b_str)
	{
		word_in_str = b_str;
	}
	/**
	*	\brief установка размера кадра
	*
	*/
	void setFrameSize(quint32 size)
	{
		frame_size = size;
	}
	/**
	*	\brief подсчет маски
	*
	*/
	static void calcMask(const QByteArray& ba, QByteArray& Mask);

	//Для новой методики
	bool BKOIMath::expectedValueSKONew(const QStringList& S_list, 
								const QStringList& S2_list, 
								const double& delta_M2, const double& delta_sigma2,
								const QByteArray& def_mask, QString& msg) const;

	//Для новой методики
	int calcDefectNew(const QVector<BKOI_D_val>& D, const QString& path, 
		const QString& type, QStringList& msg_list, const QByteArray& g_ba);
	/**
	*	\brief получение размера ку10
	*
	*/
	static int getQ10HeaderSize() 
	{
		return 48;
	}
	//Для новой методики
	void setDefectParams(int delta_n, int delta_m, int delta_A)
	{
		 this->delta_n = delta_n;
		 this->delta_m = delta_m;
		 this->delta_A = delta_A;
	}
	/**
	*	\brief подсчет главной маски
	*
	*/
	static bool calcGeneralMask(const QString& path, const QString& type, 
				QByteArray& mask, QStringList& err_list, int max_count = -1);

	QString implDeterminateValsFiles(const QStringList& S_list, const QByteArray& Mask, 
									double& M_d, double& sigma_d, 
									int& count_work,
									QVector<double>& D) const;
	/**
	*	\brief перевод из ку10 в вектор ворд
	*
	*/
	static bool fileQ10ToVideoInf(const QString& fname, QByteArray& header_data, 
									VideoCadrInfo& inf);

	static bool applySDToMask(const QVector<double>& in_sd, QByteArray& mask, quint64* nDead);
	/**
	*	\brief подсчет даных
	*
	*/
	bool extinguishCalcNew(const QString& path, const QString& out_path, 
							const QStringList& еt_files, QStringList& msg_list) const;

	static bool mergeMaskFromQ10Frame(QByteArray& mask, Q10File& added_file);

private:
	QByteArray calcG(const QVector<quint16>& S) const;
	/**
	*	\brief Функция вычичсления мат. ожидания и СКО суммарной помехи
	*	\param arr - кадр
	*	\param Mask - маска серии кадров с закрытым и открытым модулятором
	*	\param count_work - количество рабочих отсчетов
	*	\param M - мат. ожидание
	*	\param sigma - СКО
	*/
	template <typename T>
	void sigmaMCalc(const T* arr, const QByteArray& Mask, 
			const quint32& count_work, double& M, double& sigma) const
	{
		double sum_mask = 0.0, sum_mask_squared = 0.0;
		auto mask_itr(Mask.begin());
		for(auto itr(arr->begin()), end(arr->end()); itr != end; 
			++itr, ++mask_itr)
		{
			double tmp = (*itr) * (1 - (*mask_itr));
			sum_mask += tmp;
			sum_mask_squared += tmp * tmp;
		}

		M = sum_mask / count_work;
		sigma = std::sqrt( (sum_mask_squared - ((sum_mask * sum_mask) / count_work)) 
							/ (count_work - 1)
						);
	}
	template <typename T> int sgn(T val) 
	{
		return (T(0) < val) - (val < T(0));
	}
private:
	int delta_n;
	int delta_m;
	int delta_A;
	quint32 frame_size;
	int word_in_str;
};

#endif