#ifndef BKOI_INF_DESCRIPTOR_H
#define BKOI_INF_DESCRIPTOR_H
#include "frameSettings.hpp"
#include <qbytearray.h>
#include "bkoi_math.h"
#include <tuple>
#include "FrameConverter.h"

/**
*	\class BKOIDataForMath
*	\brief Данные бкои
*/
class BKOIDataForMath
{
public:
	/**
	*	\brief конструктор
	*	
	*/
	BKOIDataForMath(){};
	/**
	*	\brief деструктор
	*
	*/
	~BKOIDataForMath()
	{
		clear();
	}
	/**
	*	\brief добавление ветора
	*
	*/
	void addVector(QVector<quint16>* vect)
	{
		frames_vect.push_back(vect);
	}
	/**
	*	\brief проверка на содержание
	*
	*/
	bool isEmpty() const
	{
		return frames_vect.isEmpty();
	}
	/**
	*	\brief очистка
	*
	*/
	void clear()
	{
		mask.clear();
		foreach(QVector<quint16>* val, frames_vect)
			delete val;

		frames_vect.clear();
	}
	/**
	*	\brief конструктор вектора
	*
	*/
	const QList<QVector<quint16>* >& getFramesVect() const
	{
		return frames_vect;
	}
	//размер кадра
	quint32 frame_size;
	//длинна
	int count_in_str;
	//маска
	QByteArray mask;
private:
	QList<QVector<quint16>* > frames_vect;
};

/**
*	\class информация бкои
*
*/
class BKOIInfDescriptor
{
public :
	//дескриптор
	BKOIInfDescriptor();
	BKOIInfDescriptor(const BKOIInfDescriptor&) = delete;
	/**
	*	\brief установить режим
	*
	*/
	bool setMode(QString mode);
	/**
	*	\brief переключение параметров кадра
	*
	*/
	void switchFrameParams(const QString& type);

	const PictStruct* const getPictParams(const QString& type) const
	{
		return frame_converter.getPictParams(type);
	}

	const PictStruct* const getPictParams(const PictureType type) const
	{
		return frame_converter.getPictParams(type);
	}

	/**
	*	\brief проверка информации
	*
	*/
	bool checkTextInf(const QByteArray& ba, QString& str, int flags = 0);
	/**
	*	\brief проверка информации R1
	*
	*/
	bool checkR1(const QByteArray& ba, QString& str, int flags, QString REZHIM, QVector<BitStruct>& R1PointVector,
		QVector<QPair<quint16, quint16>>& XYPairVector);
	/**
	*	\brief проверка видео и конфертирование
	*
	*/
	bool checkVideoInfAndConvert(const QByteArray& ba, 
									QString& str, 
									QLinkedList<VideoCadrInfo*>& video_inf);
	/**
	*	\brief проверка всего и конвертирование
	*
	*/
	bool checkAllAndConvert(const QByteArray& ba, QString& str, QLinkedList<VideoCadrInfo*>& video_inf);
	/**
	*	\brief очиска видео
	*
	*/
	void clearVideoInf()
	{
		frame_converter.clearFrameVideoData();
	}
	/**
	*	\brief получение размера ку10
	*
	*/
	int getQ10HeaderSize() const 
	{
		return bkoi_math.getQ10HeaderSize();
	}
	/**
	*	\brief подсчет для новой методики
	*
	*/
	bool calcMath(const QString& path, const QString& et_path, const QString& type, 
					double m_delta, double sigma_delta,	const QByteArray& g_ba, 
					QStringList& err_list);
	/**
	*	\brief подсчет дефекта
	*
	*/
	static int calcDefect(const QVector<BKOI_D_val>& D, int d1, int d2, int d3, VideoCadrInfo* vci, 
							QVector<BKOI_D_val>& Df);
	/**
	*	\brief подсчет дефекта для новой методики
	*
	*/
	int calcDefectNew(const QVector<BKOI_D_val>& D, const QString& path, 
							const QString& type, QStringList& msg_list, const QByteArray& g_ba);
	/**
	*	\brief установка дефекта
	*
	*/
	void setDefectParams(int delta_n, int delta_m, int delta_A)
	{
		 bkoi_math.setDefectParams(delta_n, delta_m, delta_A);
	}
	/**
	*	\brief подсчетдля новой методики
	*
	*/
	bool extinguishCalcNew(const QString& in_path, const QString& out_path, 
				const QString& et_path, QStringList& msg_list) const;
private:
	//BKOIXMLParser xml_parser;
	BKOIMath bkoi_math;
	
	FrameConverter frame_converter;
};

#endif