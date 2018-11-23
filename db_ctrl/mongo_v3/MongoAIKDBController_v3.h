#ifndef MONGOAIKDBCONTROLLERV3_H
#define MONGOAIKDBCONTROLLERV3_H


#include "mongo_controller_v3.h"
#include "MongoCommonDBController_v3.h"
#include "../AIKDBController.hpp"
#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MongoAIKDBInterface
*	\brief -- Интерфейс связи с БД ТМ АИК.
*
*/
class MongoAIKDBInterface_v3 : public MongoViewerDBController_v3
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
	MongoAIKDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertMapToMsg(const QVariantMap& obj);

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
*!\class MongoAIKDBController
*	\brief -- Контроллер БД ТМ АИК.
*
*/
class MongoAIKDBController_v3 : public AIKDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoAIKDBController;
	*	\param parent -- родительский объект.
	*/
	MongoAIKDBController_v3(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MongoAIKDBController;
	*/
	~MongoAIKDBController_v3();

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
	std::shared_ptr<MongoAIKDBInterface_v3> AIKBDInterface;
};

#endif // MONGOAIKDBCONTROLLERV3_H