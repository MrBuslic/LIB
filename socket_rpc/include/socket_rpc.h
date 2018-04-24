#ifndef SOCKET_RPC_H
#define SOCKET_RPC_H
#ifdef WIN32
#include "winsock2.h"
#endif
#include <QtCore>
#include <QTime>
#include <QtGui>
#include <QApplication>
#include <QTcpSocket>
#include <QWaitCondition>
#include "rpc_loger.h"

class RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	RPC_SLOT_Object(QString _addr, int _port) : QObject(), addr(_addr), port(_port), connected(false), thread_stopped(false) 
	{
		connect(this, SIGNAL(dynamic_call_signal(QString)), this, SLOT(dynamic_call_slot(QString)), Qt::BlockingQueuedConnection);
		connect(&reconnect_timer, &QTimer::timeout, this, &RPC_SLOT_Object::reconnect_timer_slot);
	}
	QVariant dynamic_call(QString name, QVariantList& params);
	QString get_slots();
	virtual bool is_connected() {return connected;}
	virtual void connect_to_server() = 0;
	void stop_thread();
public slots:
	void read_data();
	void dynamic_call_slot(QString name);
	void reconnect_timer_slot();
signals:
	void dynamic_call_signal(QString name);
	void sock_error(QAbstractSocket::SocketError _err);
protected:
	std::shared_ptr<QTcpSocket> _sock;
	bool connected;
	bool got_res;
	bool got_data;
	QVariantList resp_data;
	QVariant res;
	QString addr;
	int port;
	static int call_number;
	bool thread_stopped;
	QMutex slot_mutex;
	QTimer reconnect_timer;
	int reconnect_count;
};

class RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	RPC_SIGNAL_Object(QString _addr, int _port) : QObject(), addr(_addr), port(_port), connected(false), thread_stopped(false) {}
	virtual bool is_connected() {return connected;}
	virtual void connect_to_server() = 0;
	void stop_thread();
signals:
	void sock_error(QAbstractSocket::SocketError _err);
protected:
	std::shared_ptr<QTcpSocket> _sock;
	bool connected;
	QString addr;
	int port;
	bool thread_stopped;
};

class RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	RPC_SLOT_Thread() : QThread() {}
	typedef std::shared_ptr<RPC_SLOT_Object> SLOT_OBJ_PTR;
	virtual SLOT_OBJ_PTR get_obj() = 0;
	virtual void set_connection_params(QString _addr, int _port) {addr = _addr; port = _port;}
	virtual bool wait_connected(int _timeout);
signals:
	void thr_error(QAbstractSocket::SocketError _err);
public slots:
	void sock_error(QAbstractSocket::SocketError _err);
protected:
	QString addr;
	int port;
};

class RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	RPC_SIGNAL_Thread() : QThread() {}
	typedef std::shared_ptr<RPC_SIGNAL_Object> SIGNAL_OBJ_PTR;
	virtual SIGNAL_OBJ_PTR get_obj() = 0;
	virtual void set_connection_params(QString _addr, int _port) {addr = _addr; port = _port;}
	virtual bool wait_connected(int _timeout);
signals:
	void thr_error(QAbstractSocket::SocketError _err);
public slots:
	void sock_error(QAbstractSocket::SocketError _err);
protected:
	QString addr;
	int port;
};


class SrvData
{
public:
	SrvData(){}
	SrvData(std::shared_ptr<RPC_SLOT_Thread> _slot_thr, std::shared_ptr<RPC_SIGNAL_Thread> _signal_thr): slot_thr(_slot_thr), signal_thr(_signal_thr) 
	{
	}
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
	QString generateDocs()
	{
		std::shared_ptr<RPC_SLOT_Object> slot_obj = slot_thr->get_obj();
		if ((!slot_obj)||(!slot_obj->is_connected()))
			return "";

		doc = slot_obj->get_slots();
		return doc;
	}
	std::shared_ptr<RPC_SLOT_Object> getSLOTObj()
	{
		return slot_thr->get_obj();
	}
	std::shared_ptr<RPC_SLOT_Thread> getSLOTThr()
	{
		return slot_thr;
	}
	std::shared_ptr<RPC_SIGNAL_Object> getSIGNALObj()
	{
		return signal_thr->get_obj();
	}
	std::shared_ptr<RPC_SIGNAL_Thread> getSIGNALThr()
	{
		return signal_thr;
	}
	bool connect_to_srv();
private:
	std::shared_ptr<RPC_SLOT_Thread> slot_thr;
	std::shared_ptr<RPC_SIGNAL_Thread> signal_thr;
	bool found;
	QString doc;
};

class ServerInterface : public QObject
{
	Q_OBJECT
public:
	ServerInterface(){}
	ServerInterface(std::shared_ptr<RPC_SLOT_Thread> _slot_thr_dialog,
		std::shared_ptr<RPC_SLOT_Thread> _slot_thr_auto,
		std::shared_ptr<RPC_SIGNAL_Thread> _signal_thr);
	bool containsDirective(const QString& dir, bool is_property);
	QString generateDocs();
	QString getXml();
	bool connect_to_srv(const QString& ip, int slot_port = 20001, int signal_port = 20002);
	void disconnect_from_srv();
	QVariant dynamicCallDialog(QString name, QVariantList& params);
	QVariant dynamicCallAuto(QString name, QVariantList& params);
	RPC_SIGNAL_Thread::SIGNAL_OBJ_PTR get_signal_obj();
	bool is_connected() { return connected; }
private:
	std::shared_ptr<RPC_SLOT_Thread> slot_thr_dialog;
	std::shared_ptr<RPC_SLOT_Thread> slot_thr_auto;
	std::shared_ptr<RPC_SIGNAL_Thread> signal_thr;
	bool found;
	bool connected;
	QString doc;
};


#endif
