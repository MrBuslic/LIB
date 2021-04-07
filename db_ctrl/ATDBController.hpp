#ifndef ATDBCONTROLLER_H
#define ATDBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"

/**
*	\brief -- Перечисление битовых флагов нормы сигнала.
*/
//enum AT_FLAGS
//{
//	/// -- Флаг ККС;
//	ZIR = 0,
//	/// -- Флаг ДТК;
//	OIR96 = 1,
//	/// -- Флаг КС СП.
//	OIR97 = 2
//};


/**
*	@struct MsgFromATDB
*	\brief -- Структура сообщений БД AT.
*/
struct MsgFromATDB
{

	/// -- Конструктор;
	MsgFromATDB(qint64 _dt = 0, QString _frame_type = "", qint32 _num_rd = 0, qint32 _repeat_num = 0, QString _inversion = "", QString _mode_code = "", QString _rezh = "", qint32 _num_lb = 0, qint32 _num_pack = 0, qint32 _unk = 0, QString _data = "") 
	:dt(_dt), frame_type(_frame_type), num_rd(_num_rd), repeat_num(_repeat_num), inversion(_inversion), mode_code(_mode_code), rezh(_rezh), num_lb(_num_lb), num_pack(_num_pack), unk(_unk), data(_data)
	{}
	/// -- Метка времени;
	qint64 dt = 0;
	/// -- тип кадра;
	QString frame_type = "";
	/// -- номер радиоданных;
	qint32 num_rd = 0;
	/// -- номер повторов;
	qint32 repeat_num = 0;
	/// -- инверсия;
	QString inversion = "";
	/// -- код преобразования;
	QString mode_code = "";
	/// -- режим;
	QString rezh = "";
	/// -- номер линейного блока;
	QString num_lb = 0;
	/// -- номер пакеты;
	QString num_pack = 0;
	/// -- УНК;
	QString unk = 0;
	/// -- данные; 
	QString data = "";


	/// -- Получение строки с обнаруженными квитанциями.
//	QString frame_type()
//	{
//		QString ret_str = "";
//		if (tinf & 0)
//			ret_str += "НЕТ КПИ ";
//
//		if (tinf & 1)
//			ret_str += "ДА КПИ ";
//
//		if (tinf & 2)
//			ret_str += "НЕТ СЧЗК ";
//
//		if (kvit & 8)
//			ret_str += "ДА СЧЗК ";
//		return ret_str;
//	}
};
Q_DECLARE_METATYPE(MsgFromATDB);


/**
*!\class ATDBController
*	\brief -- Управление БД АТ.
*
*/
class ATDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор класса ATDBController;
	*	\param _read_delay -- задержка чтения.
	*/
	ATDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление новых данных в БД АТ.
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromATDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertATData(MsgFromATDB _msg, qint64 dt = 0) = 0;

};


#include "mongo_v3/MongoATDBController_v3.h"

#endif // ATDBCONTROLLER_H