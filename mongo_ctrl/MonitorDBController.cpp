#include "MonitorDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>

const QString MonitorDBCtrl::mon_db_name = "mon_db";
const int MonitorDBReader::read_delay = 500;

MonitorDBCtrl::MonitorDBCtrl(QObject* parent) 
	: MongoController(parent)
{

}


bool MonitorDBCtrl::tryConnect()
{
	bool res = connectToDB(mon_db_name);
	res &= setCurrentCollection(genColNameFroCurDB());

	return res;
}

bool MonitorDBCtrl::insertMKOData(const SEQ_Handler::MSGLIST& msg_list)
{
	bool res = false;

	try
	{
		//mongo::BSONArrayBuilder bArr;
		if (!isConnected())
			return res;

		foreach(const OMNI_msg& msg, msg_list)
		{
			mongo::BSONObjBuilder builder;
			builder << "dt" << msg.time_stamp
				<< "addr" << msg.addr
				<< "saddr" << msg.saddr
				<< "chan" << msg.chan
				<< "nWords" << msg.nWords
				<< "cwd" << msg.cwd
				//<< "cwd2" << msg.cwd2
				<< "receive" << msg.receive
				<< "swd" << msg.swd
				//<< "swd2" << msg.swd2
				//<< "isF4" << msg.isF4
				//<< "F4code" << msg.F4code
				<< "reserveBus" << msg.reserveBus;

			QByteArray ba;
			QDataStream out_stream(&ba, QIODevice::WriteOnly);
			foreach(const QVariant w, msg.words)
			   out_stream << static_cast<unsigned short>(w.toUInt());


			builder.appendBinData("words", ba.size(), mongo::BinDataGeneral, ba.data());

			res = insertData(builder.obj());
		}
	}
	catch (std::exception& exp)
	{
		emit error(QString("Ошибка добавления данных сообщений MSGLIST") + exp.what());
	}
	return res;
}


MonitorDBReader::MonitorDBReader(QObject* parent)
{
	connect(&timer, &QTimer::timeout, this, &MonitorDBReader::readDataFromDB);
}

bool MonitorDBReader::tryConnect()
{
	if (connectToDB(MonitorDBCtrl::mon_db_name))
	{
		std::list<std::string> col_list;
		getCurCollectionsNames(col_list);
		if (col_list.empty())
			return false;

		setCurrentCollection(QString::fromStdString(col_list.back()));
		
		return true;
	}

	return false;
}

void MonitorDBReader::readDataFromDB()
{
	QMutexLocker lock(&mtx);

	std::vector<mongo::BSONObj> ret_vect;
	if (!getNewRecords(ret_vect))
		return;

	foreach(Callback func, callback_list)
		func(&ret_vect);
}

void MonitorDBReader::startRead()
{
	timer.start(read_delay);
}

void MonitorDBReader::stopRead()
{
	timer.stop();
}

void MonitorDBReader::addCallBack(Callback& func)
{
	QMutexLocker lock(&mtx);
	callback_list.push_back(func);
}

void MonitorDBReader::clearCallBackList()
{
	QMutexLocker lock(&mtx);
	callback_list.clear();
}