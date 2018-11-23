#ifndef PROTOCOLDBCONTROLLER_H
#define PROTOCOLDBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"

/// -- Структура сообщений для БД протокола.
struct MsgFromProtocolDB
{
	/**
	*	\brief -- Конструктор;
	*	\param _dt -- метка времени;
	*	\param _msg -- сообщение;
	*	\param _bv -- бортовое время.
	*/
	MsgFromProtocolDB(qint64 _dt = 0, QString _msg = "", unsigned short _bv = 0)
	:dt(_dt), msg(_msg), bv(_bv)
	{}
	/// -- Метка времени;
	qint64 dt = 0;
	/// -- Текстовое сообщение;
	QString msg = "";
	/// -- Бортовое время.
	unsigned short bv = 0;
};
Q_DECLARE_METATYPE(MsgFromProtocolDB);

/**
*!\class MainSrvDBCtrl
*	\brief Управление БД протокола.
*
*/
class ProtocolDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	ProtocolDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление новых данных;
	*	\param _msg -- сообщение;
	*	\param dt -- метка времени;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertProtocolData(QString _msg, qint64 dt = 0) = 0;
	/**
	*	\bried -- Добавление массива новых данных.
	*	\param msg_list -- массив новых записей;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list) = 0;
};

#include "mongo/MongoProtocolDBController.h"
#include "mongo_v3/MongoProtocolDBController_v3.h"

#endif // PROTOCOLDBCONTROLLER_H