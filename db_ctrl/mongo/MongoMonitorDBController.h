#ifndef MONGOMONITORDBCONTROLLER_H
#define MONGOMONITORDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../MonitorDBController.hpp"
#include "../BVDBController.hpp"
#include "../QueryClass.h"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

typedef std::function<void(const std::list<MsgFromMonitorDB>& msg_list)> MonitorDBCallback;

/**
*!\class MonitorDBController
*	\brief Управление БД монитора под MongoDB
*
*/
class MongoMonitorDBController : public MongoCommonDBController, public MonitorDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoMonitorDBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MonitorDBReader
	*/
	~MongoMonitorDBController();
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	bool tryConnect(QString col_name = "", QString bd_ip = "");
	std::vector<MsgFromMonitorDB> getDataBlock();
	MsgFromMonitorDB convertObjToMsg(const mongo::BSONObj& obj);
	std::vector<MsgFromMonitorDB> msgVector;

	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	bool insertMKOData(const SEQ_Handler::MSGLIST& msg_list);
	mongo::BSONObj convertToObj(const OMNI_msg& msg) const;
public slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	void readDataFromDB();
private:
	QString msgToQuery(QList<queryStruct*> *queryList);
	QString strToHex(QString pole_name, QString pole_data);
	uint strToHexOneWord(QString str);
	///Максимальный размер посылки в БД(кол-во сообщений)
	const int max_gr_insert;
};

#endif // MONGOMONITORDBCONTROLLER_H