#ifndef FRAMECONVERTER_H
#define FRAMECONVERTER_H
#include "CadrInfo.h"
#include <qfileinfo.h>
#include <qdir.h>
#include <qcoreapplication.h>

class FrameConverter
{
public:
	FrameConverter() : kadr_struct("")
	{
		setMode("ПИ15");
	}
	//Устанавливаем значение флага снятия ПСП
	void setPSPRemoveFlag(bool flag);
	//Процедура анализа файлов
	bool CadrAnalysis(const QString& fileName, QString& res_str, 
		int inf_types, int ti_types);
	bool CadrAnalysisR1(const QByteArray& ba, QString& res_str,
		int inf_types, int ti_types, QString REZHIM, QVector<BitStruct>& R1PointVector,
		QVector<QPair<quint16, quint16>>& XYPairVector);
	bool CadrAnalysisR1(const QString& fileName, QString& res_str,
		int inf_types, int ti_types, QString REZHIM, QVector<BitStruct>& R1PointVector,
		QVector<QPair<quint16, quint16>>& XYPairVector);
	bool CadrAnalysis(const QByteArray& ba, QString& res_str, 
		int inf_types, int ti_types = TextInfo::ALL_INF);
	/**
	*	\brief очистка видео
	*
	*/
	void clearFrameVideoData()
	{
		kadr_struct.clear();
	}
	const QLinkedList<VideoCadrInfo*>& getVideoInfVect() const;
	/**
	*	\brief установить режим
	* \param _mode - режим
	*/
	bool setMode(QString _mode);
	/**
	*	\brief проверка пути
	* \param path - путь
	*/
	static bool checkDirPath(const QString& path);

	const PictStruct* const getPictParams(const QString& type) const
	{
		return kadr_struct.getPictParams(type);
	}

	const PictStruct* const getPictParams(const PictureType type) const
	{
		return kadr_struct.getPictParams(type);
	}

	///**
	//*	\brief получение длины строки
	//* \param type - длина
	//*/
	//int getStrLength(const QString& type)
	//{
	//	return kadr_struct.getStrLength(type);
	//}
	///**
	//*	\brief получение числа строк
	//* \param type - количество
	//*/
	//int getStrCount(const QString& type)
	//{
	//	return kadr_struct.getStrCount(type);
	//}
private:
	QString mode;
	//Флажок снятия ПСП
	bool flag_remove_PSP;
	//Массив со структурами кадровых файлов
	KadrStruct kadr_struct;
};


#endif