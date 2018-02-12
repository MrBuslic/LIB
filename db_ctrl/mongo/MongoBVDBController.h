#ifndef MONGOBVDBCONTROLLER_H
#define MONGOBVDBCONTROLLER_H

#include "mongo_controller.h"
#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QDateTime>

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoBVDBController : public MongoController, public BVDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;

	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoBVDBController(QObject* parent = 0);
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	bool tryConnect(QString col_name = "", QString bd_ip = "");
	///Запуск таймера запроса новых сообщений
	//void startRead();
	///Остановка таймера запроса новых сообщений
	//void stopRead();
	/**
	*	\brief Установка начальной позиции чтения
	*	\param col_name - имя текущей коллекции(таблицы)
	*/
	void setStartPosition(const QString& col_name);
	//std::vector<MsgFromBVDB> getDataBlock();
	int getCount();
	std::list<std::string> collectionList;
	std::list<std::string> getCollList();
	MsgFromBVDB convertObjToMsg(const mongo::BSONObj& obj);

	std::vector<MsgFromDB> getDataBlock();
//	std::vector<MsgFromBVDB> BVvector;
	/**
	*	\brief Запись значения БВ в базу
	*	\param time_stamp - метка времени прихода БВ
	*	\param bv - значение БВ в числе дискретов
	*	\param utc - значение UTC в формате time_t
	*/
	virtual bool insertBVData(long long time_stamp, unsigned short bv, long long utc);
public slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	//void readDataFromDB(QString query_str = "");
	///Слот запроса и обработки сообщений
	//void readBlockData(int start_pos, int block_size, QString query_str);
	//Слот запроса количесва записей
	void getCountRec(QString query_str);
	//Слот запроса коллекций
	void getCollectionNames();
	// Возвращает MSG с bv и utc по МСК.
	virtual MsgFromBVDB getBVbyDT(long long dt);
	virtual QStringList getDTbyBV(QString query);
	virtual QStringList getDTbyBV(int BV1, int BV2);
private slots:
	///Сохраняет информации о последней прочитанной записи
	void saveLastData();
	void readDataFromDB(){}
signals:
	//void finishedReadDataBlock();
};

#endif // MONGOBVDBCONTROLLER_H