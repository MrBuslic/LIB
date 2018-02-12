#ifndef MONGOAIKDBCONTROLLER_H
#define MONGOAIKDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../AIKDBController.hpp"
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
class MongoAIKDBController : public MongoCommonDBController, public AIKDBController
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
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	bool tryConnect(QString col_name = "", QString bd_ip = "");

	std::vector<MsgFromAIKDB> getDataBlock();
	MsgFromAIKDB convertObjToMsg(const mongo::BSONObj& obj);
	std::vector<MsgFromAIKDB> msgVector;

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
public slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	void readDataFromDB();
private:
	QString msgToQuery(QList<queryStruct*> *queryList);
};

#endif // MONGOAIKDBCONTROLLER_H