#ifndef MONGOAIKDBCONTROLLER_H
#define MONGOAIKDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../AIKDBController.hpp"
#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MongoAIKDBInterface
*	\brief -- Управление БД ТМ АИК.
*
*/
class MongoAIKDBInterface : public MongoViewerDBController
{
	Q_OBJECT
public:
	/**
	*	\brief -- Конструктор класса MongoAIKDBInterface;
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoAIKDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру.
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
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
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
};

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoAIKDBController : public AIKDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoAIKDBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MonitorDBReader
	*/
	~MongoAIKDBController();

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
	std::shared_ptr<MongoAIKDBInterface> AIKBDInterface;
};

#endif // MONGOAIKDBCONTROLLER_H