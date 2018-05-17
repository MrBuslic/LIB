#ifndef COMMONDBCONTROLLER_H
#define COMMONDBCONTROLLER_H
#include <QTimer>
#include <QObject>
#include <QMutexLocker>
#include <QList>
#include <QObject>
#include <QVariant>
#include <functional>
#include <memory>

///Тип обработчика новых сообщений
typedef std::function<void(const std::vector<QVariant>& msg_list)> DBCallback;

class CommonDBInterface
{
public:
	CommonDBInterface(){}

	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	virtual bool tryConnect(QString col_name = "", QString bd_ip = "", bool create = false) = 0;
	///Получение блока данных
	virtual std::vector<QVariant> getDataBlock() = 0;
	/**
	*	\brief Добавление функции обратного вызова в список
	*	\param func - функция обратного вызова
	*/
	void addCallBack(DBCallback& func);
	///Очистка списка функций обратного вызова
	void clearCallBackList();
	///Обработка списка сообщений
	void process(const std::vector<QVariant>& msg_list);
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	virtual void readDataFromDB() = 0;


	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	virtual void readDataFromDBQuery(QList<QMap<QString, QVariant> > *queryList) = 0;
	/**
	*	brief Слот запроса и обработки сообщений
	*	\param _start_pos - стартовая позиция блока
	*	\param _block_size - количество блоков
	*	\param queryList - структура с данными для запроса
	*	\param rezh - режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз
	*	\param BV -
	*  \return
	*/
	virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0) = 0;
	//Слот запроса количесва записей
	//void getCountRec(QString query_str);
	virtual void getCountRec(QList<QMap<QString, QVariant> > *queryList) = 0;
	///Слот запроса коллекций
	virtual void getCollectionNames() = 0;
	///Сохраняет информации о последней прочитанной записи
	virtual void saveLastData() = 0;
	virtual std::list<std::string> getCollList() = 0;
	virtual int getCount() = 0;
	virtual QString getQueryString(QList<QMap<QString, QVariant> > *queryList) = 0;
private:
	///Список функций обратного вызова
	QList<DBCallback> callback_list;
	///Мьютекс обработчиков
	QMutex callback_mtx;
};


/**
*!\class CommonDBController
*	\brief Шаблонный класс управления БД
*
*/
class CommonDBController : public QObject
{
	Q_OBJECT
public:
	CommonDBController(int _read_delay) : bd_read_delay(_read_delay)
	{
		connect(&timer, &QTimer::timeout, this, &CommonDBController::readDataFromDB);
		connect(this, SIGNAL(startIntervalSignal()), &timer, SLOT(start(int)));
		connect(this, &CommonDBController::stopIntervalSignal, &timer, &QTimer::stop);
	}
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	virtual bool tryConnect(QString col_name = "", QString bd_ip = "", bool create = false);
	///Получение блока данных
	virtual std::vector<QVariant> getDataBlock();
	///Запуск таймера запроса новых сообщений
	virtual void startRead();
	///Остановка таймера запроса новых сообщений
	virtual void stopRead();
	/**
	*	\brief Добавление функции обратного вызова в список
	*	\param func - функция обратного вызова
	*/
	void addCallBack(DBCallback& func);
	///Очистка списка функций обратного вызова
	void clearCallBackList();
	virtual std::list<std::string> getCollList();
	virtual int getCount();
	virtual QString getQueryString(QList<QMap<QString, QVariant> > *list);
public:
	std::shared_ptr<CommonDBInterface> BDInterface;
private slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	void readDataFromDB();
private:
	int bd_read_delay;
	///Таймер запроса и обработки новых сообщений
	QTimer timer;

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
	/**
	*	\brief Функция сигнализации об ошибках БД
	*	\param err_str - информация об ошибке
	*/
	void error(QString err_str);

	void startIntervalSignal(int ms);
	void stopIntervalSignal();
};


#endif // MONITORDBCONTROLLER_H