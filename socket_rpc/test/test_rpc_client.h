#include <QApplication>
#include <socket_rpc.h>

#include "test_server_rpc.h"
#include <QtTest/QtTest>

class TestClient : public QObject
{
	Q_OBJECT
private:
	RPC_test_server_SLOT_Thread* slot_thr;
	RPC_test_server_SIGNAL_Thread* signal_thr;

	QProcess* srv_process;

private slots:
	void initTestCase();
	void test_int();
	void test_double();
	void test_db();
	void cleanupTestCase();
};