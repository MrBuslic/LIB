#ifndef MONITORDBCONTROLLER_H
#define MONITORDBCONTROLLER_H


#include "mongo_controller.h"
#include <OMNI_monitor.h>
#include <qtimer.h>
#include <qsettings.h>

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
private:
	const int max_gr_insert;//Максимальный размер посылки в БД(кол-во сообщений)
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
	/**
	*	\brief Установка начальной позиции чтения
	*	\param col_name - имя текущей коллекции(таблицы)
	*/
	void setStartPosition(const QString& col_name);
public slots:
	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
	void readDataFromDB();
private slots:
	///Сохраняет информации о последней прочитанной записи
	void saveLastData();
private:
	///Мьютекс
	QMutex mtx;
	///Таймер запроса и обработки новых сообщений
	QTimer timer;
	///Список функций обратного вызова
	QList<Callback> callback_list;
	///Название записи в настройках для индентификатора последнего прочитанного сообщения
	static const QString last_id_key;
	///Название записи в настройках для имени коллекции на которой завершилась работа
	static const QString col_name_key;
	///Вспомогательные данные (настройки)
	QSettings settings;
};

#endif // MONITORDBCONTROLLER_H