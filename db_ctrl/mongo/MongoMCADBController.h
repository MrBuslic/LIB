#ifndef MONGOMCADBCONTROLLER_H
#define MONGOMCADBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../MCADBController.hpp"
#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>


/**
*!\class MongoMCADBInterface
*	\brief -- Интерфейс связи с БД ТМ МЦА.
*
*/
class MongoMCADBInterface : public MongoViewerDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MongoMCADBInterface
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoMCADBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertObjToMsg(const mongo::BSONObj& obj);

	/**
	*	\brief -- Запись значения ТМ в базу;
	*	\param tm_code -- код сигнала;
	*	\param value -- значение;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertTMData(int tm_code, const QVariant& value);
	/**
	*	\brief -- Чтение ТМ сигнала из БД АИК;
	*	\param tm_code -- код сигнала;
	*	\return -- значение ТМ.
	*/
	virtual QVariant getTMData(int tm_code);
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
};

/**
*!\class MongoMCADBController
*	\brief -- Контроллер БД ТМ МЦА.
*
*/
class MongoMCADBController : public MCADBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoMCADBController;
	*	\param parent -- родительский объект.
	*/
	MongoMCADBController(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoMCADBController;
	*/
	~MongoMCADBController();
	/**
	*	\brief -- Запись значения ТМ в базу;
	*	\param tm_code -- код сигнала;
	*	\param value -- значение;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertTMData(int tm_code, const QVariant& value);
	/**
	*	\brief -- Чтение ТМ сигнала из БД АИК.
	*	\param tm_code -- код сигнала;
	*	\return -- значение ТМ.
	*/
	virtual QVariant getTMData(int tm_code);
private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoMCADBInterface> MCABDInterface;

};

#endif // MONGOMCADBCONTROLLER_H