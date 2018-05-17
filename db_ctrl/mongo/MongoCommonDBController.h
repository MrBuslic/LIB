#ifndef MONGOCOMMONDBCONTROLLER_H
#define MONGOCOMMONDBCONTROLLER_H

#include "../CommonDBController.h"
#include "mongo_controller.h"
#include <qtimer.h>
#include <qsettings.h>
#include <QDateTime>

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoCommonDBController : public MongoController, public CommonDBInterface
{
	Q_OBJECT
public:

	/**
	*	\brief Конструктор класса MongoCommonDBController
	*	\param parent - родительский объект
	*/
	MongoCommonDBController(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief Установка начальной позиции чтения
	*	\param col_name - имя текущей коллекции(таблицы)
	*/
	void setStartPosition(const QString& col_name);
	int getCount();
	QString getQueryString(QList<QMap<QString, QVariant> > *list);
	std::list<std::string> collectionList;
	std::list<std::string> getCollList();
	bool setIpMon(QString ip_str);
	void readDataFromDB();
	std::vector<QVariant> getDataBlock();
	std::vector<QVariant> msgVector;
	virtual QVariant convertObjToMsg(const mongo::BSONObj& obj) = 0;
	virtual bool tryConnect(QString col_name = "", QString bd_ip = "", bool create = false);
	///Мьютекс
	QMutex mtx;
	QMutex conn_mtx;
	int start_pos;
	int block_size;
	QTime testTime;
	virtual QString msgToQuery(QList<QMap<QString, QVariant> > *queryList) = 0;
	// Флаг, отвечающий за дозапрос БВ
	bool useBV;
	QString db_name;
	QString db_rus_name;
	/// режим  режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз
	int rezhim;
public slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	void readDataFromDBQuery(QList<QMap<QString, QVariant> > *queryList);
	/**
	*	brief Слот запроса и обработки сообщений
	*	\param _start_pos - стартовая позиция блока
	*	\param _block_size - количество блоков
	*	\param queryList - структура с данными для запроса
	*	\param rezh - режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз
	*	\param BV -
	*  \return
	*/
	void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);
	//Слот запроса количесва записей
	//void getCountRec(QString query_str);
	void getCountRec(QList<QMap<QString, QVariant> > *queryList);
	///Слот запроса коллекций
	void getCollectionNames();
	///Сохраняет информации о последней прочитанной записи
	void saveLastData();
signals:
	void finishedReadDataBlock();
	void changeProgressMsg(int value, QString msg);
};
#include "../BVDBController.hpp"
class MongoViewerDBController : public MongoCommonDBController
{
public:
	MongoViewerDBController(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	~MongoViewerDBController();
	virtual bool tryConnect(QString col_name = "", QString bd_ip = "", bool create = false);
protected:
	std::shared_ptr<BVDBController> BVController;


};
#endif // MONGOCOMMONDBCONTROLLER_H