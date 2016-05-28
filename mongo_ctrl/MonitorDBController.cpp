#include "MonitorDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>

const QString MonitorDBCtrl::mon_db_name = "mon_db";
const int MonitorDBReader::read_delay = 500;

const QString MonitorDBReader::last_id_key = "last_read_id";
const QString MonitorDBReader::col_name_key = "last_col_name";

MonitorDBCtrl::MonitorDBCtrl(QObject* parent) 
	: MongoController(parent), max_gr_insert(100)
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
		
		std::vector<mongo::BSONObj> obj_vect;

		int j = -1;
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

			obj_vect.push_back(builder.obj());

			if (++j == max_gr_insert)
			{
				j = -1;
				res = insertData(obj_vect);
				obj_vect.clear();
			}
		}
		if (j != -1)
		{
			res = insertData(obj_vect);
			obj_vect.clear();
		}
	}
	catch (std::exception& exp)
	{
		emit error(QString("Ошибка добавления данных сообщений MSGLIST") + exp.what());
	}
	return res;
}


MonitorDBReader::MonitorDBReader(QObject* parent) 
	: settings(QCoreApplication::applicationDirPath() + "/db_set.conf", QSettings::IniFormat)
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

		QString col_name = QString::fromStdString(col_list.back());
		bool res = setCurrentCollection(col_name);

		setStartPosition(col_name);

		return res;
	}

	return false;
}

void MonitorDBReader::readDataFromDB()
{
	QMutexLocker lock(&mtx);

	std::vector<mongo::BSONObj> ret_vect;
	getNewRecords(ret_vect);
	if (ret_vect.empty())
		return;

	foreach(Callback func, callback_list)
		func(&ret_vect);

	saveLastData();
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

void MonitorDBReader::saveLastData()
{
	settings.setValue(last_id_key, lastReadID());
	settings.sync();
}

void MonitorDBReader::setStartPosition(const QString& col_name)
{
	if (col_name == settings.value(col_name_key).toString())
		setLastID(settings.value(last_id_key).toString());

	///Сохраняем имя коллекции(таблицы) с которой работаем(нужно если упадет)
	settings.setValue(col_name_key, col_name);
	settings.sync();

}
