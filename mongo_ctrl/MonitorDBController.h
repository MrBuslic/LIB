#ifndef MONITORDBCONTROLLER_H
#define MONITORDBCONTROLLER_H


#include "mongo_controller.h"
#include <OMNI_monitor.h>
#include <qtimer.h>

/**
*!\class MonitorDBCtrl
*	\brief Управление БД монитора
*
*/
class MonitorDBCtrl : public MongoController
{
public:
	///Имя БД монитора
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MonitorDBCtrl
	*	\param parent - родительский объект
	*/
	MonitorDBCtrl(QObject* parent = 0);
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	bool tryConnect();
	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	bool insertMKOData(const SEQ_Handler::MSGLIST& msg_list);
};


/**
*	\brief Шаблон функции обратного вызова
*	\param ret_vect - записи БД
*/
typedef std::function<void(std::vector<mongo::BSONObj>* ret_vect)> Callback;

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MonitorDBReader : public MongoController
{
public:
	///Время задержки опроса БД на наличие новых записей
	static const int read_delay;
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MonitorDBReader(QObject* parent = 0);
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	bool tryConnect();
	///Запуск таймера запроса новых сообщений
	void startRead();
	///Остановка таймера запроса новых сообщений
	void stopRead();
	/**
	*	\brief Добавление функции обратного вызова в список
	*	\param func - функция обратного вызова
	*/
	void addCallBack(Callback& func);
	///Очистка списка функций обратного вызова
	void clearCallBackList();
public slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	void readDataFromDB();
private:
	///Мьютекс
	QMutex mtx;
	///Таймер запроса и обработки новых сообщений
	QTimer timer;
	///Список функций обратного вызова
	QList<Callback> callback_list;
};

#endif // MONITORDBCONTROLLER_H