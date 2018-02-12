#ifndef MONGOCOMMONDBCONTROLLER_H
#define MONGOCOMMONDBCONTROLLER_H

#include "mongo_controller.h"
#include "../BVDBController.hpp"
#include "../QueryClass.h"
#include <qtimer.h>
#include <qsettings.h>
#include <QDateTime>

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoCommonDBController : public MongoController
{
	Q_OBJECT
public:

	/**
	*	\brief Конструктор класса MongoCommonDBController
	*	\param parent - родительский объект
	*/
	MongoCommonDBController(QString _settings_path, QString db_name, QObject* parent = 0);
	/**
	*	\brief Установка начальной позиции чтения
	*	\param col_name - имя текущей коллекции(таблицы)
	*/
	void setStartPosition(const QString& col_name);
	int getCount();
	std::list<std::string> collectionList;
	std::list<std::string> getCollList();
	bool setIpMon(QString ip_str);
	std::vector<MsgFromDB> getDataBlock();
	std::vector<MsgFromDB> msgVector;
	virtual MsgFromDB convertObjToMsg(const mongo::BSONObj& obj) = 0;
protected:
	std::shared_ptr<BVDBController> BVController;
	QMutex conn_mtx;
	int start_pos;
	int block_size;
	QTime testTime;
	virtual QString msgToQuery(QList<queryStruct*> *queryList) = 0;
	// Флаг, отвечающий за дозапрос БВ
	bool useBV;
	QString db_name;
	/// режим  режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз
	int rezhim;
public slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	void readDataFromDBQuery(QList<queryStruct*> *queryList);
	/**
	*	brief Слот запроса и обработки сообщений
	*	\param _start_pos - стартовая позиция блока
	*	\param _block_size - количество блоков
	*	\param queryList - структура с данными для запроса
	*	\param rezh - режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз
	*	\param BV -
	*  \return
	*/
	void readBlockData(int _start_pos, int _block_size, QList<queryStruct*> *queryList, int rezh = 0, bool BV = true);
	//Слот запроса количесва записей
	//void getCountRec(QString query_str);
	void getCountRec(QList<queryStruct*> *queryList);
	///Слот запроса коллекций
	void getCollectionNames();
	///Сохраняет информации о последней прочитанной записи
	void saveLastData();
signals:
	void finishedReadDataBlock();
	void chnageProgressMsg(int value, QString msg);
};

#endif // MONGOCOMMONDBCONTROLLER_H