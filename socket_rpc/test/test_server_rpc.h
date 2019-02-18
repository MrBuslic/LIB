#ifndef TEST_SERVER_RPC_H
#define TEST_SERVER_RPC_H
#include "socket_rpc.h"


class RPC_test_server_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_test_server_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("test_server_slot_obj");}
	virtual void connect_to_server();
	////////////////////////////////////
public slots:
	void int_no_return(int _a);
	void string_no_return(QString _str);
	int int_return();
	void double_sum_return(double _a, double _b, double& _c);
	QString string_return();
	void int_return_reference(int& _a);
	void string_return_refernce(QString& _str);
	void int_sum(int _a, int _b);
	int SLOZHENIE_CELOE(int A, int B);
	int SLOZHENIE_VESSHESTVENNOE(double A, double B, double& C);
	int MASSIV_CELYX(QVariantList arr, double& result);
	int OZHIDANIE(int MS);
	QString getXML();
	////////////////////////////////////
};

class RPC_test_server_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_test_server_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("test_server_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_test_server_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_test_server_SLOT_Object> get_test_server_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_test_server_SLOT_Object> rpc_obj;

};

class RPC_test_server_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_test_server_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("test_server_signal_obj");
		connect(this, SIGNAL(connect_signal(QString, bool)), this, SLOT(send_connect(QString, bool)), Qt::BlockingQueuedConnection); 
	}
	virtual void connect_to_server();
public slots:
	void read_data();
	void send_connect(QString signal_name, bool _connect);
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void connect_signal(QString signal_name, bool _connect);
	void string_msg(QString _msg);
	void int_msg(int _msg);
	void int_return_signal(int& ret_int);
	void toLog(QString message);
	void toProtocol(QString message);
};

class RPC_test_server_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_test_server_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("test_server_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_test_server_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_test_server_SIGNAL_Object> rpc_obj;
};

#endif
