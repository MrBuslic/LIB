#ifndef TEST_SERVER_SOCKET_RPC_H
#define TEST_SERVER_SOCKET_RPC_H

#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>
#include "test_rpc_server.h"

#include <QWidget>
#include <QTextEdit>
#include <QWaitCondition>

#include "rpc_loger.h"
#include "socket_rpc.h"
class test_server_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	test_server_Socket_RPC_SIGNAL_Object();
	~test_server_Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(TestServer* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
	void string_msg(QString _msg);
	void int_msg(int _msg);
	void int_return_signal(int& ret_int);
	void toLog(QString message);
	void toProtocol(QString message);

	void send_signal_slot(QByteArray* _arr);
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	void send_signal_func(QByteArray* _arr);
	QTcpSocket* rpc_socket;
	QMutex signal_mutex;
	TestServer* app;
	static int obj_num;
	static int call_number;
	QMap<QString, std::shared_ptr<SignalData> > data_map;
};


class test_server_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	test_server_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(TestServer* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	TestServer* app;
	QList<std::shared_ptr<test_server_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class test_server_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	test_server_Socket_RPC_SIGNAL_Thread();
	void set_app(TestServer* _app)
	{
		app = _app;
	}
	void set_params(QString _conn_ip, int _conn_port)
	{
		conn_ip = _conn_ip;
		conn_port = _conn_port;
	}
	void run();
private:
	test_server_Socket_RPC_SIGNAL_Server* rpc_srv;
	TestServer* app;
	QString conn_ip;
	int conn_port;
};

class test_server_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	test_server_Socket_RPC_SLOT_Object(TestServer* _app, int socketDescriptor);
	~test_server_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (test_server_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant int_no_return(QVariantList& _values);
	QVariant string_no_return(QVariantList& _values);
	QVariant int_return(QVariantList& _values);
	QVariant double_sum_return(QVariantList& _values);
	QVariant string_return(QVariantList& _values);
	QVariant int_return_reference(QVariantList& _values);
	QVariant string_return_refernce(QVariantList& _values);
	QVariant int_sum(QVariantList& _values);
	QVariant SLOZHENIE_CELOE(QVariantList& _values);
	QVariant SLOZHENIE_VESSHESTVENNOE(QVariantList& _values);
	QVariant MASSIV_CELYX(QVariantList& _values);
	QVariant OZHIDANIE(QVariantList& _values);
	QVariant get_tm_data(QVariantList& _values);
	QVariant getXML(QVariantList& _values);
public slots:
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	OPERATORS_MAP operators_map;
	QTcpSocket* rpc_socket;
	TestServer* app;
	bool with_return;
	static int obj_num;
};

class test_server_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	test_server_Socket_RPC_SLOT_Thread(TestServer* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<test_server_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
	private:
	std::shared_ptr<test_server_Socket_RPC_SLOT_Object> rpc_obj;
	TestServer* app;
	int socketDescriptor;
};

class test_server_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	test_server_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, TestServer* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	TestServer* app;
	QList<std::shared_ptr<test_server_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class test_server_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	test_server_Socket_RPC_SLOT_Server_Thread();
	void set_app(TestServer* _app)
	{
		app = _app;
	}
	void set_params(QString _conn_ip, int _conn_port)
	{
		conn_ip = _conn_ip;
		conn_port = _conn_port;
	}
	void run();
private:
	test_server_Socket_RPC_SLOT_Server* rpc_srv;
	TestServer* app;
	QString conn_ip;
	int conn_port;

};
#endif
