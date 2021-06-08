#ifndef MONGOMTDBCONTROLLERV3_H
#define MONGOMTDBCONTROLLERV3_H


#include "mongo_controller_v3.h"
#include "MongoCommonDBController_v3.h"
#include "../MTDBController.hpp"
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
class MongoMTDBInterface_v3 : public MongoViewerDBController_v3
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoMTDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertMapToMsg(const QVariantMap& obj);
	/**
	*	\brief -- Добавление новых данных в БД МТ;
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromMTDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertMTData(MsgFromMTDB _msg, qint64 dt = 0);
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);


	virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);
};

/**
*!\class MongoMTDBController
*	\brief Управление БД монитора
*
*/
class MongoMTDBController_v3 : public MTDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoMTDBController;
	*	\param parent -- родительский объект.
	*/
	MongoMTDBController_v3(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoMTDBController;
	*/
	~MongoMTDBController_v3();
	/**
	*	\brief -- Добавление новых данных в БД МТ.
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromMTDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertMTData(MsgFromMTDB _msg, qint64 dt = 0);

	virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);

private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoMTDBInterface_v3> MTDBInterface;
};

#endif // MONGOMTDBCONTROLLER_H