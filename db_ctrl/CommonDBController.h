#ifndef COMMONDBCONTROLLER_H
#define COMMONDBCONTROLLER_H
#include <QTimer>
#include <QObject>
#include <QMutexLocker>
#include <QList>
#include <QObject>
#include <functional>

class MsgFromDB
{
public:
	MsgFromDB(){}
};
/**
*!\class CommonDBController
*	\brief Шаблонный класс управления БД
*
*/
class CommonDBController
{
public:
	CommonDBController(int _read_delay) : bd_read_delay(_read_delay)
	{
	}
	///Тип обработчика новых сообщений
	typedef std::function<void(const std::list<MsgFromDB>& msg_list)> DBCallback;
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	virtual bool tryConnect(QString col_name = "", QString bd_ip = "") = 0;
	///Получение блока данных
	virtual std::vector<MsgFromDB> getDataBlock() = 0;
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
	///Обработка списка сообщений
	void process(const std::list<MsgFromDB>& msg_list);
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