#ifndef MONGOMCADBCONTROLLER_H
#define MONGOMCADBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../MCADBController.hpp"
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
class MongoMCADBInterface : public MongoViewerDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoMCADBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);

	QVariant convertObjToMsg(const mongo::BSONObj& obj);

	/**
	*	\brief Запись значения ТМ в базу
	*	\param tm_code - номер ТМ
	*	\param value - значение
	*/
	virtual bool insertTMData(int tm_code, const QVariant& value);
	/**
	*	\brief Чтение значения ТМ из базы
	*	\param tm_code - номер ТМ
	*	\param value - значение
	*/
	virtual QVariant getTMData(int tm_code);
	QString msgToQuery(QList<queryStruct*> *queryList);
};

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoMCADBController : public MCADBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoMCADBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MonitorDBReader
	*/
	~MongoMCADBController();

	/**
	*	\brief Запись значения ТМ в базу
	*	\param tm_code - номер ТМ
	*	\param value - значение
	*/
	virtual bool insertTMData(int tm_code, const QVariant& value);
	/**
	*	\brief Чтение значения ТМ из базы
	*	\param tm_code - номер ТМ
	*	\param value - значение
	*/
	virtual QVariant getTMData(int tm_code);
private:
	std::shared_ptr<MongoMCADBInterface> MCABDInterface;

};

#endif // MONGOMCADBCONTROLLER_H