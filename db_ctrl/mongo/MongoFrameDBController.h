#ifndef MONGOFRAMEDBCONTROLLER_H
#define MONGOFRAMEDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../FrameDBController.hpp"
#include "../BVDBController.hpp"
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
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertObjToMsg(const mongo::BSONObj& obj);
	/**
	*	\brief -- Добавление новых данных в БД ИК;
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromFrameDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertFrameData(MsgFromFrameDB _msg, qint64 dt = 0);
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);

};

/**
*!\class MongoFrameDBController
*	\brief Управление БД монитора
*
*/
class MongoFrameDBController : public FrameDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoFrameDBController;
	*	\param parent -- родительский объект.
	*/
	MongoFrameDBController(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoFrameDBController;
	*/
	~MongoFrameDBController();
	/**
	*	\brief -- Добавление новых данных в БД ИК.
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromFrameDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertFrameData(MsgFromFrameDB _msg, qint64 dt = 0);

private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoFrameDBInterface> FrameBDInterface;
};

#endif // MONGOFRAMEDBCONTROLLER_H