#ifndef MONGOOKSDBCONTROLLERV3_H
#define MONGOOKSDBCONTROLLERV3_H


#include "mongo_controller_v3.h"
#include "MongoCommonDBController_v3.h"
#include "../OKSDBController.hpp"

#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MongoProtocolDBInterface
*	\brief -- Интерфейс связи с БД протокола.
*
*/
class MongoOKSDBInterface_v3 : public MongoCommonDBController_v3
{
	Q_OBJECT
public:
	/**
	*	\brief -- Конструктор класса MongoProtocolDBInterface
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoOKSDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertMapToMsg(const QVariantMap& obj);
	okFormula convertFormulaMap(const QVariantMap& obj);
	okState convertStateMap(const QVariantMap& obj);
	virtual bool insertOKList(const std::vector<MsgFromOKSDB>& msg_list);
	virtual bool insertOK(const MsgFromOKSDB& msg);
	virtual std::vector<MsgFromOKSDB> getOKSforSaddr(int addr, int saddr, int sd_num);
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
private:
	/**
	*	\brief -- Конвертация сообщения в объект BSON;
	*	\param msg -- сообщение для конвертации;
	*	\return -- объект BSON, полученный после конвертации.
	*/
	bsoncxx::document::view_or_value convertToObj(const MsgFromOKSDB& msg) const;
	/// -- Максимальный размер посылки в БД(кол-во сообщений).
	const int max_gr_insert;
};

/**
*!\class MongoProtocolDBController
*	\brief -- Управление БД протокола.
*
*/
class MongoOKSDBController_v3 : public OKSDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString oks_db_name;
	/**
	*	\brief -- Конструктор класса MongoProtocolDBController;
	*	\param parent -- родительский объект.
	*/
	MongoOKSDBController_v3(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoProtocolDBController;
	*/
	~MongoOKSDBController_v3();
	virtual bool insertOKList(const std::vector<MsgFromOKSDB>& msg_list);
	virtual bool insertOK(const MsgFromOKSDB& msg);
	virtual std::vector<MsgFromOKSDB> getOKSforSaddr(int addr, int saddr, int sd_num);
private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoOKSDBInterface_v3> OKSDBInterface;
};

#endif // MONGOOKSDBCONTROLLERV3_H