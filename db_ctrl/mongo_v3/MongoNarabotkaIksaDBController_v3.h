#ifndef MongoNarabotkaIksaDBController_v3_H
#define MongoNarabotkaIksaDBController_v3_H


#include "mongo_controller_v3.h"
#include "MongoCommonDBController_v3.h"
#include "../NarabotkaDBController.hpp"
//#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoNarabotkaIksaDBInterface_v3 : public MongoViewerDBController_v3
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoNarabotkaIksaDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertMapToMsg(const QVariantMap& obj);
	/**
	*	\brief -- Добавление новых данных в БД ;
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromATDB;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertNarabotkaData(MsgFromNarabotkaDB _msg);
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
	/**
	*	\brief -- Обновление  данных о приборе - наработка в БД ;
	*	\param imya_pt -- имя прибора;
	*	\param  time_new-- наработка;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool updatePriborData(QString pribor_num, QString time_new);
	virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);
};

/**
*!\class MongoATDBController
*	\brief Управление БД монитора
*
*/
class MongoNarabotkaIksaDBController_v3 : public NarabotkaDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoATDBController;
	*	\param parent -- родительский объект.
	*/
	MongoNarabotkaIksaDBController_v3(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoATDBController;
	*/
	~MongoNarabotkaIksaDBController_v3();
	/**
	*	\brief -- Добавление новых данных в БД ИК.
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromATDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertNarabotkaData(MsgFromNarabotkaDB _msg);
	/**
	*	\brief -- Обновление  данных о приборе - наработка в БД ;
	*	\param imya_pt -- имя прибора;
	*	\param  time_new-- наработка;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool updatePriborData(QString pribor_num, QString time_new);

	virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);

private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoNarabotkaIksaDBInterface_v3> NarabotkaIksaDBInterface;
};

#endif // MONGOATDBCONTROLLER_H