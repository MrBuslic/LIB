#include "test_rpc_server.h"
#include <QVariantList>
#include <QFile>
#include <qcoreapplication.h>

int TestServer::SLOZHENIE_CELOE(int A, int B)
{
	toProtocol(QString("%1 + %2 = %3").arg(A).arg(B).arg(A + B));
	return SUCCESS;
}

int TestServer::SLOZHENIE_VESSHESTVENNOE(double A, double B, double& C)
{
	C = A + B;
	toProtocol(QString("%1 + %2 = %3").arg(A).arg(B).arg(C));
	return SUCCESS;
}

int TestServer::MASSIV_CELYX(QVariantList arr, double& result)
{
	result = 0;
	for (int i = 0; i < arr.count(); i++)
		result += arr.at(i).toInt();
	return SUCCESS;
}

int TestServer::OZHIDANIE(int MS)
{
	int packs = MS / 100;
	for (int i = 0; i < packs; i++)
		Sleep(100);
	return SUCCESS;
}

QString TestServer::getXML()
{
	QFile file(QCoreApplication::applicationDirPath() + "/test_server_directives.xml");

	if (file.open(QFile::ReadOnly | QFile::Text))
		return file.readAll();
	else
		return "";
}