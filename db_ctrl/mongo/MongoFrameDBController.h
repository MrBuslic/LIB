#ifndef MONGOFRAMEDBCONTROLLER_H
#define MONGOFRAMEDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../FrameDBController.hpp"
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
class MongoFrameDBInterface : public MongoViewerDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoFrameDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);

	QVariant convertObjToMsg(const mongo::BSONObj& obj);

	virtual bool insertFrameData(QString _msg, qint64 dt = 0);

	virtual bool insertFrameDataArr(const std::vector<MsgFromFrameDB> msg_list);
	QString msgToQuery(QList<queryStruct*> *queryList);
private:
	mongo::BSONObj convertToObj(const MsgFromFrameDB& msg) const;
	///Максимальный размер посылки в БД(кол-во сообщений)
	const int max_gr_insert;
};

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoFrameDBController : public FrameDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoFrameDBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MonitorDBReader
	*/
	~MongoFrameDBController();

	virtual bool insertFrameData(QString _msg, qint64 dt = 0);

	virtual bool insertFrameDataArr(const std::vector<MsgFromFrameDB> msg_list);
private:
	std::shared_ptr<MongoFrameDBInterface> FrameBDInterface;
};

#endif // MONGOFRAMEDBCONTROLLER_H