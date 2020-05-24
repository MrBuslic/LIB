#ifndef SOCKET_RPC_H
#define SOCKET_RPC_H

#ifdef _AFXDLL
#include <afxmt.h>
#endif

#ifdef _WIN32
#include "winsock2.h"
#endif

#include <QtCore>
#include <QtGui>
#include <QTime>
#include <QApplication>
#include <QTcpSocket>
#include <QWaitCondition>
#include <QVariantList>
#include "rpc_loger.h"

#define AIK_RPC_VERSION 5

struct SignalData
{
	SignalData() : signal_needed(false) {}
	SignalData(const SignalData&) {}
	QWaitCondition cond;
	QMutex mutex;
	QVariantList signal_data;
	bool signal_needed;
};

/**
* \class -- Основной класс для представления слотов.
*/
class RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	/// -- Конструктор;
	RPC_SLOT_Object(QString _addr, int _port) : QObject(), addr(_addr), port(_port), connected(false), thread_stopped(false), reconnect_count(0)
	{
		connect(this, SIGNAL(dynamic_call_signal(QString)), this, SLOT(dynamic_call_slot(QString)), Qt::BlockingQueuedConnection);
		connect(&reconnect_timer, &QTimer::timeout, this, &RPC_SLOT_Object::reconnect_timer_slot);
	}
	/**
	* \brief -- Вызов слота по имени;
	* \param name -- имя слота;
	* \param params -- параметры выполнения слота;
	* \return -- результат выполнения слота.
	*/
	QVariant dynamic_call(QString name, QVariantList& params);
	/**
	* \brief -- Получение списка доступных слотов;
	* \return -- список доступных слотов.
	*/
	QString get_slots();
	/**
	* \brief -- Получение текущего состояния подключения;
	* \return -- текущее состояние подключения.
	*/
	virtual bool is_connected() {return connected;}
	/// -- Подключение к серверу;
	virtual void connect_to_server();
	/// -- Передача сообщения об остановке потока.
	void stop_thread();
public slots:
	/// -- Обработчик новых данных, поступающих в сокет;
	void read_data();
	/**
	* \brief -- Обработчик сигнала на вызов слота;
	* \param name - имя слота.
	*/
	void dynamic_call_slot(QString name);
	/// -- Обработчик таймера переподключения.
	void reconnect_timer_slot();

	void sock_error(QAbstractSocket::SocketError _err);
signals:
	/**
	* \brief -- Сигнал на вызов слота;
	* \param name - имя слота.
	*/
	void dynamic_call_signal(QString name);

protected:
	/// -- Сокет для связи с сервером;
	std::shared_ptr<QTcpSocket> _sock;
	/// -- Состояние подключения;
	bool connected;
	/// -- Признак получения результата выполнения слота;
	bool got_res;
	/// -- Признак получения данных для возврата из слота;
	bool got_data;
	/// -- Параметры и возвращенные данные;
	QVariantList resp_data;
	/// -- Результат выполнения слота;
	QVariant res;
	/// -- IP адрес сервера;
	QString addr;
	/// -- Порт слотов на сервере;
	int port;
	/// -- Номер вызова слота;
	static int call_number;
	/// -- Сообщение об остановке обслуживающего потока;
	bool thread_stopped;
	/// -- Мьютекс для синхронизации;
	QMutex slot_mutex;
	/// -- Таймер переподклчения;
	QTimer reconnect_timer;
	/// -- Счетчик переподключений.
	int reconnect_count;
};

/**
* \class -- Основной класс для представления сигналов.
*/
class RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	/// -- Конструктор;
	RPC_SIGNAL_Object(QString _addr, int _port) : QObject(), addr(_addr), port(_port), connected(false), thread_stopped(false), reconnect_count(0)
	{
		connect(&reconnect_timer, &QTimer::timeout, this, &RPC_SIGNAL_Object::reconnect_timer_slot);
		connect(this, SIGNAL(connect_signal_s(QString, bool)), this, SLOT(send_connect(QString, bool)), Qt::BlockingQueuedConnection);
	}
	/**
	* \brief -- Получение текущего состояния подключения;
	* \return -- текущее состояние подключения.
	*/
	virtual bool is_connected() { return connected; }
	/// -- Подключение к серверу;
	virtual void connect_to_server();
	/// -- Передача сообщения об остановке потока.
	void stop_thread();
public slots:
	void sock_error(QAbstractSocket::SocketError _err);
	/// -- Обработчик таймера переподключения.
	void reconnect_timer_slot();
	void send_connect(QString signal_name, bool _connect);
protected:
	/// -- Сокет для связи с сервером;
	std::shared_ptr<QTcpSocket> _sock;
	/// -- Состояние подключения;
	bool connected;
	QStringList connected_signals;

	void connect_signal(QString signal_name, bool _connect);
	/// -- IP адрес сервера;
	QString addr;
	/// -- Порт сигналов на сервере;
	int port;
	/// -- Сообщение об остановке обслуживающего потока.
	bool thread_stopped;
	/// -- Таймер переподклчения;
	QTimer reconnect_timer;
	/// -- Счетчик переподключений.
	int reconnect_count;
signals:
	void connect_signal_s(QString signal_name, bool _connect);
};

/**
* \class -- Класс потока для объекта, описывающего слоты.
*/
class RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	/// -- Конструктор;
	RPC_SLOT_Thread() : QThread() {}
	/// -- Тип для указателя на объект, описывающий слоты
	typedef std::shared_ptr<RPC_SLOT_Object> SLOT_OBJ_PTR;
	/**
	* \brief -- Получение указателя на объект;
	* \return -- указатель на объект.
	*/
	virtual SLOT_OBJ_PTR get_obj() = 0;
	/**
	* \brief -- Установка параметров соединения;
	* \param _addr -- IP адрес сервера;
	* \param _port -- порт слотов на сервере.
	*/
	virtual void set_connection_params(QString _addr, int _port) {addr = _addr; port = _port;}
	/**
	* \brief -- Ожидание подключения к серверу.
	* \param _timeout -- время ожидания подключения;
	* \return -- результат подключения.
	*/
	virtual bool wait_connected(int _timeout);
signals:
	/**
	* \brief -- Сигнал об ошибках при обменах с сокетом сервера.
	* \param _err - тип ошибки.
	*/
	void thr_error(QAbstractSocket::SocketError _err);
protected:
	/// -- IP адрес сервера;
	QString addr;
	/// -- Порт слотов на сервере;
	int port;
};


/**
* \class -- Класс потока для объекта описывающего сигналы.
*/
class RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	/// -- Конструктор;
	RPC_SIGNAL_Thread() : QThread() {}
	/// -- Тип для указателя на объект, описывающий сигналы
	typedef std::shared_ptr<RPC_SIGNAL_Object> SIGNAL_OBJ_PTR;
	/**
	* \brief -- Получение указателя на объект;
	* \return -- указатель на объект.
	*/
	virtual SIGNAL_OBJ_PTR get_obj() = 0;
	/**
	* \brief -- Установка параметров соединения;
	* \param _addr -- IP адрес сервера;
	* \param _port -- порт слотов на сервере.
	*/
	virtual void set_connection_params(QString _addr, int _port) {addr = _addr; port = _port;}
	/**
	* \brief -- Ожидание подключения к серверу.
	* \param _timeout -- время ожидания подключения;
	* \return -- результат подключения.
	*/
	virtual bool wait_connected(int _timeout);
signals:
	/**
	* \brief -- Сигнал об ошибках при обменах с сокетом сервера.
	* \param _err - тип ошибки.
	*/
	void thr_error(QAbstractSocket::SocketError _err);
protected:
	/// -- IP адрес сервера;
	QString addr;
	/// -- Порт сигналов на сервере;
	int port;
};


/**
* \class -- Класс, объединяющий подключение к порту слотов и к порту сигналов.
*/
class SrvData
{
public:
	/// -- Конструктор по умолчанию;
	SrvData(){}
	/**
	* \brief -- Конструктор с передачей объектов потоков;
	* \param _slot_thr -- указатеь на поток слотов;
	* \param _signal_thr -- указатеь на поток сигналов.
	*/
	SrvData(std::shared_ptr<RPC_SLOT_Thread> _slot_thr, std::shared_ptr<RPC_SIGNAL_Thread> _signal_thr): slot_thr(_slot_thr), signal_thr(_signal_thr) 
	{
	}
	/**
	* \brief -- Запрос на наличие оператора;
	* \param dir -- имя оператора для проверки;
	* \param is_property -- признак оператор/свойство;
	* \return -- ИСТИНА, если оператор доступен для выполнения.
	*/
	bool containsDirective(const QString& dir, bool is_property)
	{
		std::shared_ptr<RPC_SLOT_Object> slot_obj = slot_thr->get_obj();
		if ((!slot_obj)||(!slot_obj->is_connected()))
			return false;
		if (doc == "")
			generateDocs();

		//return doc.contains(is_property ? QString("object->property(\"%1\")").arg(dir) : dir);
		return doc.contains(dir);
	}
	/**
	* \brief -- Получение списка доступных операторов;
	* \return -- список доступных операторов.
	*/
	QString generateDocs()
	{
		std::shared_ptr<RPC_SLOT_Object> slot_obj = slot_thr->get_obj();
		if ((!slot_obj)||(!slot_obj->is_connected()))
			return "";

		doc = slot_obj->get_slots();
		return doc;
	}
	/**
	* \brief -- Получение указателя на объект, описывающий слоты;
	* \return -- указатель на объект, описывающий слоты.
	*/
	std::shared_ptr<RPC_SLOT_Object> getSLOTObj()
	{
		return slot_thr->get_obj();
	}
	/**
	* \brief -- Получение указателя на поток, описывающий слоты;
	* \return -- указатель на поток, описывающий слоты.
	*/
	std::shared_ptr<RPC_SLOT_Thread> getSLOTThr()
	{
		return slot_thr;
	}
	/**
	* \brief -- Получение указателя на объект, описывающий сигналы;
	* \return -- указатель на объект, описывающий сигналы.
	*/
	std::shared_ptr<RPC_SIGNAL_Object> getSIGNALObj()
	{
		return signal_thr->get_obj();
	}
	/**
	* \brief -- Получение указателя на поток, описывающий сигналы;
	* \return -- указатель на поток, описывающий сигналы.
	*/
	std::shared_ptr<RPC_SIGNAL_Thread> getSIGNALThr()
	{
		return signal_thr;
	}
	/**
	* \brief -- Соединение с серверами;
	* \return -- результат соединения.
	*/
	bool connect_to_srv();
	/**
	* \brief -- Соединение с серверами с указанием портов.
	* \param ip -- IP адрес;
	* \param slot_port -- порт для слотов;
	* \param signal_port -- порт для сигналов;
	* \return -- результат соединения.
	*/
	bool connect_to_srv(const QString& ip, int slot_port, int signal_port);
private:
	/// -- Указатель на поток для слотов;
	std::shared_ptr<RPC_SLOT_Thread> slot_thr;
	/// -- Указатель на поток для сигналов;
	std::shared_ptr<RPC_SIGNAL_Thread> signal_thr;
	/// -- Признак наличия оператора в списке;
	bool found;
	/// -- Список операторов.
	QString doc;
};

/**
* \class -- Интерфейс для связи с сервером.
*/
class ServerInterface : public QObject
{
	Q_OBJECT
public:
	/// -- Конструктор по умолчанию;
	ServerInterface(): connected(false), doc(""), slot_doc(""){}
	/**
	* \brief -- Конструктор с передачей объектов потоков;
	* \param _slot_thr_dialog -- указатеь на поток слотов для диалога;
	* \param _slot_thr_auto -- указатеь на поток слотов для автомата;
	* \param _signal_thr -- указатеь на поток сигналов.
	*/
	ServerInterface(std::shared_ptr<RPC_SLOT_Thread> _slot_thr_dialog,
		std::shared_ptr<RPC_SLOT_Thread> _slot_thr_auto,
		std::shared_ptr<RPC_SIGNAL_Thread> _signal_thr);
	/**
	* \brief -- Запрос на наличие оператора;
	* \param dir -- имя оператора для проверки;
	* \param is_property -- признак оператор/свойство;
	* \return -- ИСТИНА, если оператор доступен для выполнения.
	*/
	bool containsDirective(const QString& dir, bool is_property);
	/**
	* \brief -- Получение списка доступных операторов;
	* \return -- список доступных операторов.
	*/
	QString generateDocs();
	/**
	* \brief -- Получение xml описания операторов;
	* \return -- текст xml файла с описанием орператоров.
	*/
	QString getXml();
	/**
	* \brief -- Соединение с серверами.
	* \param ip -- IP адрес сервера;
	* \param slot_port -- порт для слотов;
	* \param signal_port -- порт для сигналов;
	* \return -- результат соединения.
	*/
	bool connect_to_srv(const QString& ip, int slot_port = 20001, int signal_port = 20002);
	///Разрыв соединения с сервером;
	void disconnect_from_srv();
	/**
	* \brief -- Вызов слота по имени из диалога;
	* \param name -- имя слота;
	* \param params -- параметры выполнения слота;
	* \return -- результат выполнения слота.
	*/
	QVariant dynamicCallDialog(QString name, QVariantList& params);
	/**
	* \brief -- Вызов слота по имени из автомата;
	* \param name -- имя слота;
	* \param params -- параметры выполнения слота;
	* \return -- результат выполнения слота.
	*/
	QVariant dynamicCallAuto(QString name, QVariantList& params);
	RPC_SIGNAL_Thread::SIGNAL_OBJ_PTR get_signal_obj();
	bool is_connected() { return connected; }
private:
	/// -- Указатель на поток объекта слотов для диалога;
	std::shared_ptr<RPC_SLOT_Thread> slot_thr_dialog;
	/// -- Указатель на поток объекта слотов для автомата;
	std::shared_ptr<RPC_SLOT_Thread> slot_thr_auto;
	/// -- Указатель на поток объекта сигналов;
	std::shared_ptr<RPC_SIGNAL_Thread> signal_thr;
	/// -- Признак наличия оператора в списке;
	bool found;
	/// -- Состояние подключения;
	bool connected;
	/// -- Список операторов;
	QString doc;
	/// -- Список слотов.
	QString slot_doc;
};


#endif
