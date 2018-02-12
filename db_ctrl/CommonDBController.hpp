#ifndef COMMONDBCONTROLLER_H
#define COMMONDBCONTROLLER_H
#include <QTimer>
#include <QObject>
#include <QMutexLocker>
#include <QList>

/**
*!\class CommonDBController
*	\brief Шаблонный класс управления БД
*
*/
template <class T>
class CommonDBController
{
public:
	CommonDBController(int _read_delay) : bd_read_delay(_read_delay)
	{
		
	}
	///Тип обработчика новых сообщений
	typedef std::function<void(const std::list<T>& msg_list)> DBCallback;
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	virtual bool tryConnect(QString col_name = "", QString bd_ip = "") = 0;
	///Запуск таймера запроса новых сообщений
	virtual void startRead()
	{
		timer.start(bd_read_delay);
	}
	///Остановка таймера запроса новых сообщений
	virtual void stopRead()
	{
		timer.stop();
	}
	/**
	*	\brief Добавление функции обратного вызова в список
	*	\param func - функция обратного вызова
	*/
	void addCallBack(DBCallback& func)
	{
		QMutexLocker lock(&callback_mtx);
		callback_list.push_back(func);
	}
	///Очистка списка функций обратного вызова
	void clearCallBackList()
	{
		QMutexLocker lock(&callback_mtx);
		callback_list.clear();
	}
	///Обработка списка сообщений
	void process(const std::list<T>& msg_list)
	{
		QMutexLocker lock(&callback_mtx);
		foreach(DBCallback func, callback_list)
			func(msg_list);
	}
private:
	int bd_read_delay;
public:
	///Таймер запроса и обработки новых сообщений
	QTimer timer;
	///Список функций обратного вызова
	QList<DBCallback> callback_list;
	///Мьютекс обработчиков
	QMutex callback_mtx;
};

#endif // MONITORDBCONTROLLER_H