#ifndef MTDBCONTROLLER_H
#define MTDBCONTROLLER_H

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
*	@struct MsgFromMTDB
*	\brief -- Структура сообщений БД МT.
*/
struct MsgFromMTDB
{

	/// -- Конструктор;
	MsgFromMTDB(qint64 _dt = 0, qint32 _channel = 0, QString _type = "", QString _AO = "", QString _AP = "", QString _CNK = "", QString _CNN = "", QString _PP = "", QString _num_LBI = "", QString _data_PK = "", QString _data_OK = "")
	:dt(_dt), channel(_channel), type(_type), AO(_AO), AP(_AP), CNK(_CNK), CNN(_CNN), PP(_PP), num_LBI(_num_LBI), data_PK(_data_PK), data_OK(_data_OK)
	{}
	/// -- Метка времени;
	qint64 dt = 0;
	/// -- Канал;
	qint32 channel = 0;
	/// -- Тип;
	QString type = "";
	/// -- АО;
	QString AO = "";
	/// -- АП;
	QString AP = "";
	/// -- ЦНК;
	QString CNK = "";
	/// -- ЦНН;
	QString CNN = "";
	/// -- ПП;
	QString PP = "";
	/// -- Число ЛБИ;
	QString num_LBI = "";
	/// -- Данные прямого канала;
	QString data_PK = "";
	/// -- Данные обратного канала; 
	QString data_OK = "";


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
Q_DECLARE_METATYPE(MsgFromMTDB);


/**
*!\class MTDBController
*	\brief -- Управление БД МТ.
*
*/
class MTDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор класса MTDBController;
	*	\param _read_delay -- задержка чтения.
	*/
	MTDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление новых данных в БД МТ.
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromMTDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertMTData(MsgFromMTDB _msg, qint64 dt = 0) = 0;

};


#include "mongo_v3/MongoMTDBController_v3.h"

#endif // MTDBCONTROLLER_H