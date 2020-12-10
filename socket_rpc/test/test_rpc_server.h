#ifndef TEST_RPC_SERVER_H
#define TEST_RPC_SERVER_H
#ifdef WIN32
#include "winsock2.h"
#endif
#include <QObject>
#include "TMDBController.hpp"
enum ERROR_CODES
{
	SUCCESS = 0,
	OTHER_ERROR,
	NOT_IMPLEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR,
};

class TestServer : public QObject
{
	Q_OBJECT
public:
	TestServer(int slot_port, int signal_port);

	void toProtocol_send(QString message)
	{
		emit toProtocol(message);
	}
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

	int get_tm_data(int tm_code, QVariant& tm_data);
	int ZAPISAT_TM(int tm_code, int value);
	QString getXML();
private:
	int a;
	QString str;
	std::shared_ptr<TMDBController> db_ctrl;
signals:
	void string_msg(QString _msg);
	void int_msg(int _msg);
	void int_return_signal(int& ret_int);
	/**
	*	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	*	\param message - текст сообщения
	*/
	void toLog(QString message);
	//exception
	void toProtocol(QString message);

};


#endif //TEST_RPC_SERVER_H