#include <QApplication>
#include <socket_rpc.h>

#include "test_server_rpc.h"

#ifdef WIN32
#include <windows.h>

int __stdcall WinMain(HINSTANCE, HINSTANCE, LPSTR cmdLine, int)
{
	int argc = __argc;
	char** argv = __argv;

#else
int main(int argc, char **argv)
{
#endif
	if (argc < 3)
		return 1;
	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QApplication app(argc, argv);
	LogWidget log_widget;
	log_widget.show();
	RPC_test_server_SLOT_Thread* slot_thr = new RPC_test_server_SLOT_Thread;
	slot_thr->set_connection_params("127.0.0.1", QString(argv[1]).toInt());
	slot_thr->start();
	if (!slot_thr->wait_connected(3))
		return 1;
	RPC_test_server_SIGNAL_Thread* signal_thr = new RPC_test_server_SIGNAL_Thread;
	signal_thr->set_connection_params("127.0.0.1", QString(argv[2]).toInt());
	signal_thr->start();
	if(!signal_thr->wait_connected(3))
		return 1;

	auto& srv_obj = slot_thr->get_test_server_obj();

	srv_obj->int_no_return(5);
	int u = srv_obj->int_return();

	double iii;
	srv_obj->double_sum_return(10.2, 4.3, iii);
	int ii = 0;
	return app.exec();
}