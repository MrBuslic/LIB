#ifndef MONGOMONITORDBCONTROLLER_H
#define MONGOMONITORDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../MonitorDBController.hpp"
#include "../BVDBController.hpp"
#include "../QueryClass.h"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MonitorDBController
*	\brief Управление БД монитора под MongoDB
*
*/
class MongoMonitorDBInterface : public MongoViewerDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoMonitorDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);

	QVariant convertObjToMsg(const mongo::BSONObj& obj);


	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	bool insertMKOData(const std::vector<MsgFromMonitorDB>& msg_list);
	mongo::BSONObj convertToObj(const MsgFromMonitorDB& msg) const;
	QString msgToQuery(QList<queryStruct*> *queryList);
private:
	QString strToHex(QString pole_name, QString pole_data);
	uint strToHexOneWord(QString str);
	///Максимальный размер посылки в БД(кол-во сообщений)
	const int max_gr_insert;
};

/**
*!\class MonitorDBController
*	\brief Управление БД монитора под MongoDB
*
*/
class MongoMonitorDBController : public MonitorDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoMonitorDBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MonitorDBReader
	*/
	~MongoMonitorDBController();
	

	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	bool insertMKOData(const std::vector<MsgFromMonitorDB>& msg_list);
private:
	std::shared_ptr<MongoMonitorDBInterface> MonitorBDInterface;
};

#endif // MONGOMONITORDBCONTROLLER_H