#include "test_rpc_server.h"
#include <QVariantList>
#include <QFile>
#include <QThread>
#include <qcoreapplication.h>
#include "rpc_loger.h"

int TestServer::SLOZHENIE_CELOE(int A, int B)
{
	int res = A + B;
	toProtocol(QString("%1 + %2 = %3").arg(A).arg(B).arg(res));
	db_ctrl->insertTMData(1, res);
	return SUCCESS;
}

int TestServer::SLOZHENIE_VESSHESTVENNOE(double A, double B, double& C)
{
	C = A + B;
	toProtocol(QString("%1 + %2 = %3").arg(A).arg(B).arg(C));
	db_ctrl->insertTMData(2, C);
	QVariantList tmp_list;
	tmp_list << A << B;
	db_ctrl->insertTMData(3, tmp_list);
	return SUCCESS;
}

int TestServer::MASSIV_CELYX(QVariantList arr, double& result)
{
	result = 0;
	for (int i = 0; i < arr.count(); i++)
		result += arr.at(i).toInt();
	toProtocol(QString("Результат сложения: %1").arg(result));
	return SUCCESS;
}

int TestServer::OZHIDANIE(int MS)
{
	int packs = MS / 100;
	for (int i = 0; i < packs; i++)
		QThread::msleep(100);
	return SUCCESS;
}


int TestServer::get_tm_data(int tm_code, QVariant& tm_data)
{
	tm_data = db_ctrl->getTMData(tm_code);
	SRPCSignalClass::Instance().toLog(QString("считан сигнал %1: %2").arg(tm_code).arg(RPCSignalClass::QVariantToString(tm_data)));
	return SUCCESS;
}

int TestServer::ZAPISAT_TM(int tm_code, int value)
{
	return !db_ctrl->insertTMData(tm_code, value);
}

QString TestServer::getXML()
{
	QFile file(QCoreApplication::applicationDirPath() + "/test_server_directives.xml");

	if (file.open(QFile::ReadOnly | QFile::Text))
		return file.readAll();
	else
		return "";
}