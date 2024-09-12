#ifndef MONGOIKSDBCONTROLLERV3_H
#define MONGOIKSDBCONTROLLERV3_H


#include "mongo_controller_v3.h"
#include "MongoCommonDBController_v3.h"
#include "../IKSDBController.hpp"
//#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MonitorDBController
*	\brief -- Управление БД монитора под MongoDB.
*
*/
class MongoIKSDBInterface_v3 : public MongoViewerDBController_v3
{
	Q_OBJECT
public:
	/**
	*	\brief -- Конструктор класса MonitorDBReader;
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoIKSDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertMapToMsg(const QVariantMap& obj);
	/**
	*	\brief -- Добавление сообщений в БД;
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
	bool insertIKSData(MsgFromIKSDB _msg, qint64 dt = 0);
	/**
	*	\brief -- Конвертация сообщения в объект BSON;
	*	\param msg -- сообщение для конвертации;
	*	\return -- объект BSON, полученный после конвертации.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant>> *queryList);
	/**
	*	brief -- Слот запроса и обработки сообщений;
	*	\param _start_pos -- стартовая позиция блока;
	*	\param _block_size -- количество блоков;
	*	\param queryList -- структура с данными для запроса;
	*	\param needCount -- признак необходимости запроса числа записей;
	*	\param rezh -- режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз.
	*/
	virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);
};

/**
*!\class MonitorDBController
*	\brief Управление БД монитора под MongoDB
*
*/
class MongoIKSDBController_v3 : public IKSDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoMonitorDBController;
	*	\param parent -- родительский объект.
	*/
	MongoIKSDBController_v3(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoMonitorDBController;
	*/
	~MongoIKSDBController_v3();

	/**
	*	\brief -- Добавление сообщений в БД.
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
	bool insertIKSData(MsgFromIKSDB _msg, qint64 dt = 0);

	/**
	*	brief -- Слот запроса и обработки сообщений;
	*	\param _start_pos -- стартовая позиция блока;
	*	\param _block_size -- количество блоков;
	*	\param queryList -- структура с данными для запроса;
	*	\param needCount -- признак необходимости запроса числа записей;
	*	\param rezh -- режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз.
	*/
	virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);
private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoIKSDBInterface_v3> IKSBDInterface;
};

#endif // MONGOIKSDBCONTROLLER_H