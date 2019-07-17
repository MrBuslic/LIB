#include "FrameConverter.h"
#include <qtextcodec.h>
#include <QTextStream>

bool FrameConverter::CadrAnalysis(const QByteArray& ba, QString& res_str, 
	int inf_types, int ti_types)
{
	kadr_struct.clear();
	//Создаем переменные для получения результатов преобразования
	QString error_string = "", result_string = "";
	bool res = kadr_struct.GetAnalysisResult(ba, result_string, error_string, inf_types, ti_types);
	//Записываем итоговый результат анализа
	res_str = res ? "Нет ошибок анализа.\n" + result_string 
				  : "Есть ошибки анализа.\n Ошибки:\n" + error_string;
	return res;
}

bool FrameConverter::CadrAnalysisR1(const QByteArray& ba, QString& res_str,
	int inf_types, int ti_types, QString REZHIM, QVector<BitStruct>& R1PointVector,
	QVector<QPair<quint16, quint16>>& XYPairVector)
{
	kadr_struct.clear();
	//Создаем переменные для получения результатов преобразования
	QString error_string = "", result_string = "";
	bool res = kadr_struct.GetAnalysisResultR1(ba, result_string, error_string, inf_types, ti_types, REZHIM, R1PointVector,
		XYPairVector);
	//Записываем итоговый результат анализа
	res_str = res ? "Превышений порога нет.\n" + result_string
		: "Есть ошибки анализа.\n Ошибки:\n" + error_string;
	return res;
}

bool FrameConverter::CadrAnalysisR1(const QString& fileName, QString& res_str,
	int inf_types, int ti_types, QString REZHIM, QVector<BitStruct>& R1PointVector,
	QVector<QPair<quint16, quint16>>& XYPairVector)
{

	QString fname = QDir::toNativeSeparators(fileName);
	if (!fname.contains(QDir::separator()))
		fname = QCoreApplication::applicationDirPath() + "/" + fname;

	QFile file(fname);
	if (!file.exists())
	{
		res_str = QString("Ошибка: файл %1 не существует").arg(fname);
		return false;
	}
	if (!file.open(QIODevice::ReadOnly))
	{
		res_str = QString("Ошибка при открытии файла %1").arg(fname);
		return false;
	}
	QByteArray ba = file.readAll();
	file.close();

	kadr_struct.clear();
	//Создаем переменные для получения результатов преобразования
	QString error_string = "", result_string = "";
	bool res = kadr_struct.GetAnalysisResultR1(ba, result_string, error_string, inf_types, ti_types, REZHIM, R1PointVector,
		XYPairVector);
	//Записываем итоговый результат анализа
	res_str = res ? "Превышений порога нет.\n" + result_string
		: "Есть ошибки анализа.\n Ошибки:\n" + error_string;
	return res;
}

//Процедура анализа файлов
bool FrameConverter::CadrAnalysis(const QString& fileName, QString& res_str, 
	int inf_types, int ti_types)
{
	kadr_struct.clear();

	QString fname = QDir::toNativeSeparators(fileName);
	if(!fname.contains(QDir::separator()))
		fname = QCoreApplication::applicationDirPath() + "/" + fname;

	QFile file(fname);
	if(!file.exists())
	{
		res_str =  QString("Ошибка: файл %1 не существует").arg(fname);
		return false;
	}
	if(!file.open(QIODevice::ReadOnly))
	{
		res_str = QString("Ошибка при открытии файла %1").arg(fname);
		return false;
	}
	QByteArray ba = file.readAll();
	file.close();
	QString error_string = "", result_string = "";
	//Проводим анализ выбранного кадрового файла
	bool res = kadr_struct.GetAnalysisResult(ba, result_string, error_string, inf_types, ti_types);
	//Записываем итоговый результат анализа
	res_str = res ? "Нет ошибок анализа." + result_string 
				  : "Есть ошибки анализа." + error_string;
	return res;
}

const QLinkedList<VideoCadrInfo*>& FrameConverter::getVideoInfVect() const
{
	return kadr_struct.getVideoInf();
}

void FrameConverter::setPSPRemoveFlag(bool flag)
{
	kadr_struct.setRemovePSP(flag);
}

bool FrameConverter::checkDirPath(const QString& path)
{
	QString tempPath = path.trimmed();
	if (tempPath.isEmpty())
		tempPath = QCoreApplication::applicationDirPath();
			
	if (!tempPath.contains(QRegExp("^\\w\\:.*")))
		tempPath = QCoreApplication::applicationDirPath() + ((tempPath.at(0) != '/') ? "/" : "") + tempPath;
			
	return QFileInfo(tempPath).exists();
}

bool FrameConverter::setMode(QString _mode)
{
	if(mode == _mode)
		return true;

	if((_mode != "ПИ8") && (_mode != "ПИ15")) 
		return false;

	///TODO FIX
	//ResourceLoader res_loader;
	///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	mode = _mode;

	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	int mode_num = (mode == "ПИ15") ? 15 : 8;
	QString path = QCoreApplication::applicationDirPath() + QString("/ikadr%1.xml").arg(mode_num);
	QString res_data_str = "";
	if(!checkDirPath(path))
		path = QCoreApplication::applicationDirPath() + QString("/ikadr%1.xml").arg(mode_num);

	QFile file(path);
	file.open(QIODevice::ReadOnly | QIODevice::Text);
	res_data_str = file.readAll();
	file.close();

	kadr_struct = KadrStruct(res_data_str);

	return true;
}