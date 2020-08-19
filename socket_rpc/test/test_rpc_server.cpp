
#include "test_rpc_server.h"
#include <QApplication>
#include <QTextCodec>
#include "test_server_socket_rpc.h"
#include "instruments.h"

TestServer::TestServer(int slot_port, int signal_port)
{
	QString ip_str = "192.168.1.44";
	test_server_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new test_server_Socket_RPC_SLOT_Server_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	test_server_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new test_server_Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();

	db_ctrl = std::dynamic_pointer_cast<TMDBController>(std::shared_ptr<MongoTMDBController_v3>(new MongoTMDBController_v3("tm_test_db", "ÒÌ ÒÅÑÒ")));
	db_ctrl->tryConnect("", instr::GetIpFromSettings("tm_test_db"), false);
}

void TestServer::int_no_return(int _a)
{
	a = _a;	
}
void TestServer::string_no_return(QString _str)
{
	str = _str;
}
int TestServer::int_return()
{
	return a;
}
QString TestServer::string_return()
{
	return str;
}
void TestServer::int_return_reference(int& _a)
{
	_a = a;
}
void TestServer::string_return_refernce(QString& _str)
{
	_str = str;
}

void TestServer::double_sum_return(double _a, double _b, double& _c)
{
	_c = _a + _b;
}


void TestServer::int_sum(int _a, int _b)
{
	int _c = _a + _b;
	emit int_msg(_c);
}

#ifdef WIN32

int __stdcall WinMain(HINSTANCE, HINSTANCE, LPSTR cmdLine, int)
{
	int argc = __argc;
	char** argv = __argv;

#else
int main(int argc, char **argv)
{
#endif

	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QApplication app(argc, argv);
	SMongoSingleton_v3::Instance();
#ifdef WIN32

	LogWidget log_widget;
	log_widget.show();
#endif
    LogWidget log_widget;
	log_widget.show();
	TestServer test_server(20080, 20081);

	return app.exec();
}
