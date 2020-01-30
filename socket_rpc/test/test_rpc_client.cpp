#include "test_rpc_client.h"
#include <qtest.h>


//#ifdef WIN32
//#include <windows.h>

//int __stdcall WinMain(HINSTANCE, HINSTANCE, LPSTR cmdLine, int)
//{
//	int argc = __argc;
//	char** argv = __argv;
//
//#else
//int main(int argc, char **argv)
//{
//#endif
//	//if (argc < 3)
//	//	return 1;
//	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
//	QApplication app(argc, argv);
//	//LogWidget log_widget;
//	//log_widget.show();
//	//RPC_test_server_SLOT_Thread* slot_thr = new RPC_test_server_SLOT_Thread;
//	//slot_thr->set_connection_params("127.0.0.1", 20080);
//	//slot_thr->start();
//	//if (!slot_thr->wait_connected(3))
//	//	return 1;
//	//RPC_test_server_SIGNAL_Thread* signal_thr = new RPC_test_server_SIGNAL_Thread;
//	//signal_thr->set_connection_params("127.0.0.1", 20081);
//	//signal_thr->start();
//	//if(!signal_thr->wait_connected(3))
//	//	return 1;
//
// //   auto srv_obj = slot_thr->get_test_server_obj();
//
//
//	//QObject::connect(signal_thr->get_obj().get(), SIGNAL(int_msg(int)), srv_obj.get(), SLOT(int_no_return(int)), Qt::DirectConnection);
//	//Sleep(500);
//	////srv_obj->int_sum(2, 3);
//
//
//	//int u = srv_obj->int_return();
//
//	//SRPCSignalClass::Instance().toLog(QString("u = %1").arg(u));
//	////int uu = 0;
//
//
//	////for (int i = 0; i < 10000; i++)
//	////{
//	////	srv_obj->int_no_return(i);
//	////	if (srv_obj->int_return() != i)
//	////	{
//	////		SRPCSignalClass::Instance().toLog("================FAIL==================");
//	////		break;
//	////	}
//	////}
//	////SRPCSignalClass::Instance().toLog("================SUCCESS==================");
//	return app.exec();
//}



void TestClient::initTestCase()
{
	slot_thr = new RPC_test_server_SLOT_Thread;
	slot_thr->set_connection_params("127.0.0.1", 20080);
	slot_thr->start();
	bool slot_connected = false;
	bool signal_connected = false;
	if (slot_thr->wait_connected(3))
		slot_connected = true;
	signal_thr = new RPC_test_server_SIGNAL_Thread;
	signal_thr->set_connection_params("127.0.0.1", 20081);
	signal_thr->start();
	if(signal_thr->wait_connected(3))
		signal_connected = true;

	QCOMPARE(slot_connected,true);
	QCOMPARE(signal_connected, true);
}

void TestClient::test_int()
{
	auto srv_obj = slot_thr->get_test_server_obj();
	for (int i = 0; i < 100; i++)
	{
		srv_obj->int_no_return(i);
		QCOMPARE(srv_obj->int_return(), i);
	}

}

void TestClient::test_double()
{
	QVERIFY(true);
}


QTEST_MAIN(TestClient)
//#include "testclient.moc"