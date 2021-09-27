#ifndef DBTHREAD_H
#define DBTHREAD_H

#include <qthread.h>
#include <qmutex.h>
#include <QEventLoop>

#include "MonitorDBController.hpp"
#include "TMDBController.hpp"
#include "BVDBController.hpp"
#include "ProtocolDBController.hpp"
#include "FrameDBController.hpp"
#include "M2DBController.hpp"
#include "EFTSDBController.hpp"
#include "ATDBController.hpp"
#include "IKSDBController.hpp"
#include "MTDBController.hpp"
#include "NarabotkaDBController.hpp"
/// -- Класс, описывающий поток для связи с БД.
class DBReaderThread : public QThread
{
	Q_OBJECT
public:
	/**
	*	\brief -- Конструктор;
	*	\param _DB -- название БД;
	*	\param parent -- родительский объект.
	*/
	DBReaderThread(QString _DB, QString _ip = "", QObject* parent = 0);
	/**
	*	\brief -- Получение последнего блока данных;
	*	\return -- последний блок данных.
	*/
	std::vector<QVariant> getDataBlock() const;
	/**
	*	\brief -- Получение последнего блока данных интервального поиска;
	*	\return -- последний блок данных.
	*/
	std::vector<QVariant> getIntervalDataBlock() const;
	/// -- Получение числа записей, соответствующих последнему запросу;
	int getCount();
	/**
	*	\brief -- Преобразование структуры запроса в строку;
	*	\param list структура запроса;
	*	\return -- запрос в виде строки.
	*/
	QString getQueryString(QList<QMap<QString, QVariant> > *list);
	/**
	*	\brief -- Получение списка коллекций;
	*	\return -- список коллекций.
	*/
	std::list<std::string> getCollList();
	/**
	*	\brief -- Соединение с заданной коллекцией;
	*	\param collectionName -- имя коллекции;
	*	\mon_ip -- IP сервера БД.
	*/
	bool connectWithCollection(QString collectionName, QString mon_ip = "");

	/// -- Счетчик;
	//int i = 0;
	//void runInterval();
	//void offInterval();
	/**
	*	\brief -- Установка текущего запроса в виде строки;
	*	\param query_string -- запрос в виде строки.
	*/
	void setQueryString(QString query_string);
	/**
	*	\brief -- Установка запроса в виде структуры;
	*	\param list -- запрос в виде запроса.
	*/
	void setQueryList(QList<QMap<QString, QVariant> > list);
	/// -- Таймер опроса;
	QTimer* timer;
	/**
	*	\brief -- Установка имени БД;
	*	\param DB -- имя БД.
	*/
	void setDB(QString DB);
	/**
	*	\brief -- Добавление обработчика;
	*	\param func -- обработчик новых данных.
	*/
	void addCallBackFunction(DBCallback& func);
	/**
	*	\brief -- Запуск чтения новых данных;
	*/
	void startRead();
	/**
	*	\brief -- Ожидание соединения.
	*/
	void waitForConnection();
	void setIp(QString _ip);
	std::shared_ptr<CommonDBController> get_DB_controller()
	{
		return DB_controller;
	}
protected:
	/// -- Основная функция потока;
	void run();
	//QTimer* timer;
//private:
	/// -- Указатель на контроллер доступа к БД;
	std::shared_ptr<CommonDBController> DB_controller;
	/// -- Текущая строа запроса;
	QString query_str;
	/// -- Текущая структура запроса;
	QList<QMap<QString, QVariant> > queryList;
	/// -- Имя БД;
	QString currentDB;
	QString ip;
	/// -- Список обработчиков;
	QList<DBCallback> cb_list;
	/// -- Признак успешности соединения с СУБД;
	bool connected;
	/// -- Мьютекс, защищающий подключение.
	QMutex conn_mutex;
signals:
	/**
	*	\brief -- СИгнал об ошибке обмена с СУБД;
	*	\param msg -- сообщение об ошибке.
	*/
	void error(QString msg);
	/// -- Сигнал об окончании чтения данных;
	void finishedRead();
	///Сигнал окончания синхронизации
	void synchronizeFinished(int count);
	//void needCount(QString query_str = "");
	
	void needSynchronizeSignal(QList<QMap<QString, QVariant> > *queryList);
	/**
	*	\brief -- Сигнал на получение числа записей, соответствующих запросу;
	*	\param queryList -- запрос в виде структуры.
	*/
	void needCountNow(QList<QMap<QString, QVariant> > *queryList);
	/// -- Сигнал на получение имен коллекций;
	void needCollectionNames();
	/**
	*	\brief -- Сигнал на получение блока данных по таймеру;
	*	\param queryList -- запрос в виде структуры.
	*/
	void needIntervalDataBlock(QList<QMap<QString, QVariant> > *queryList);
	/**
	*	\brief -- Сигнал на запуск таймера опроса;
	*	\param ms -- интервал для таймера опроса.
	*/
	void startIntervalSignal(int ms);
	/// --Сигнал на остановку таймера опроса;
	void stopIntervalSignal();
	/**
	*	\brief -- Сигнал оповещения о ходе запроса;
	*	\param value -- проценты выполнения;
	*	\param msg -- сообщение о ходе запроса.
	*/
	void changeProgressMsg(int value, QString msg);
	/**
	*	\brief -- Сигнал на получение блока данных.
	*	\param start_pos -- номер первой записи;
	*	\param n -- число записей для запроса;
	*	\param queryList -- запрос в виде структуры;
	*	\param rezh -- режим запроса;
	*	\param BV -- признак необходимости дозапроса БВ.
	*/
	void needDataBlockSignal(int start_pos, int n, QList<QMap<QString, QVariant> > *queryList, int rezh, bool BV);
public slots:
	/// -- Обработчик таймера опроса;
	void interval();
	/**
	*	\brief -- Запуск таймера опроса;
	*	\param ms -- интервал для таймера опроса.
	*/
	void runInterval(int ms = 4000);
	/// -- Остановка таймера опроса;
	void offInterval();
	/**
	*	\brief -- Соединение с сервером БД по новому IP адресу;
	*	\param ip -- новый IP адрес.
	*/
	void tryConnectWithMonIp(QString ip);
	/**
	*	\brief -- Получение блока данных.
	*	\param start_pos -- номер первой записи;
	*	\param n -- число записей для запроса;
	*	\param queryList -- запрос в виде структуры;
	*	\param needCount -- признак необходимости запроса числа записей;
	*	\param rezh -- режим запроса;
	*/
	void needDataBlock(int start_pos, int n, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);
	/**
	*	\brief -- Получение числа записей, соответствующих запросу;
	*	\param queryList -- запрос в виде структуры.
	*/
	void needCount(QList<QMap<QString, QVariant> > *queryList);
	void synchronize(QList<QMap<QString, QVariant> > *queryList);
};


#endif //DBTHREAD_H