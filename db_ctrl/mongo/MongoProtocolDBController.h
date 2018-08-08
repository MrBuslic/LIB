#ifndef MONGOPROTOCOLDBCONTROLLER_H
#define MONGOPROTOCOLDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../ProtocolDBController.hpp"
#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MongoProtocolDBInterface
*	\brief -- Интерфейс связи с БД протокола.
*
*/
class MongoProtocolDBInterface : public MongoViewerDBController
{
	Q_OBJECT
public:
	/**
	*	\brief -- Конструктор класса MongoProtocolDBInterface
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoProtocolDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertObjToMsg(const mongo::BSONObj& obj);
	/**
	*	\brief -- Добавление новых данных;
	*	\param _msg -- сообщение;
	*	\param dt -- метка времени;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertProtocolData(QString _msg, qint64 dt = 0);
	/**
	*	\bried -- Добавление массива новых данных;
	*	\param msg_list -- массив новых записей;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list);
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
private:
	/**
	*	\brief -- Конвертация сообщения в объект BSON;
	*	\param msg -- сообщение для конвертации;
	*	\return -- объект BSON, полученный после конвертации.
	*/
	mongo::BSONObj convertToObj(const MsgFromProtocolDB& msg) const;
	/// -- Максимальный размер посылки в БД(кол-во сообщений).
	const int max_gr_insert;
};

/**
*!\class MongoProtocolDBController
*	\brief -- Управление БД протокола.
*
*/
class MongoProtocolDBController : public ProtocolDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoProtocolDBController;
	*	\param parent -- родительский объект.
	*/
	MongoProtocolDBController(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoProtocolDBController;
	*/
	~MongoProtocolDBController();
	/**
	*	\brief -- Добавление новых данных;
	*	\param _msg -- сообщение;
	*	\param dt -- метка времени;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertProtocolData(QString _msg, qint64 dt = 0);
	/**
	*	\bried -- Добавление массива новых данных.
	*	\param msg_list -- массив новых записей;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list);
private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoProtocolDBInterface> ProtocolBDInterface;
};

#endif // MONGOPROTOCOLDBCONTROLLER_H