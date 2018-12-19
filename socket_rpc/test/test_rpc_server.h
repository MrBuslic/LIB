#ifndef TEST_RPC_SERVER_H
#define TEST_RPC_SERVER_H
#ifdef WIN32
#include "winsock2.h"
#endif
#include <QObject>

class TestServer : public QObject
{
	Q_OBJECT
public:
	TestServer(int slot_port, int signal_port);
public slots:
	void int_no_return(int _a);
	void string_no_return(QString _str);
	int int_return();
	void double_sum_return(double _a, double _b, double& _c);
	QString string_return();
	void int_return_reference(int& _a);
	void string_return_refernce(QString& _str);
private:
	int a;
	QString str;
signals:
	void string_msg(QString _msg);
	void int_msg(int _msg);
};


#endif //TEST_RPC_SERVER_H