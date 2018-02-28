#ifndef MONGOPROTOCOLDBCONTROLLER_H
#define MONGOPROTOCOLDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../ProtocolDBController.hpp"
#include "../BVDBController.hpp"
#include "../QueryClass.h"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoProtocolDBInterface : public MongoViewerDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoProtocolDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);

	QVariant convertObjToMsg(const mongo::BSONObj& obj);

	virtual bool insertProtocolData(QString _msg, qint64 dt = 0);

	virtual bool insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list);
	QString msgToQuery(QList<queryStruct*> *queryList);
private:
	mongo::BSONObj convertToObj(const MsgFromProtocolDB& msg) const;
	///Максимальный размер посылки в БД(кол-во сообщений)
	const int max_gr_insert;
};

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoProtocolDBController : public ProtocolDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoProtocolDBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MonitorDBReader
	*/
	~MongoProtocolDBController();

	virtual bool insertProtocolData(QString _msg, qint64 dt = 0);

	virtual bool insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list);
private:
	std::shared_ptr<MongoProtocolDBInterface> ProtocolBDInterface;
};

#endif // MONGOPROTOCOLDBCONTROLLER_H