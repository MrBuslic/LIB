#include "MongoBVDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoBVDBController::mon_db_name = "bv_db";


MongoBVDBController::MongoBVDBController(QObject* parent)
: BVDBController(read_delay), MongoController(QCoreApplication::applicationDirPath() + "/bvdb_set.conf", 0)
{
	QFile::remove(settings.fileName());
}

bool MongoBVDBController::tryConnect(QString col_name, QString bd_ip)
{
	if (connectToDB(MongoBVDBController::mon_db_name, bd_ip))
	{
		//if (col_name.isEmpty())
		//{
		//	std::list<std::string> col_list;
		//	getCurCollectionsNames(col_list);
		//	if (col_list.empty())
		//		return false;

		//	col_name = QString::fromStdString(col_list.back());
		//}

		if (col_name.isEmpty())
			return false;

		bool res = setCurrentCollection(col_name);

		setStartPosition(col_name);

		return res;
	}

	return false;
}

bool MongoBVDBController::insertBVData(long long time_stamp, unsigned short bv, long long utc)
{

	mongo::BSONObjBuilder builder;
	builder << "dt" << time_stamp << "bv" << bv << "utc" << utc;
	return insertData(builder.obj());
}

std::vector<MsgFromDB> MongoBVDBController::getDataBlock()
{
	return std::vector<MsgFromDB>();
}


//
//void MongoBVDBController::readDataFromDB(QString query_str)
//{
//	try
//	{
//		QMutexLocker lock(&mtx);
//		last_block.clear();
//		getNewRecords(last_block, query_str);
//		if (last_block.empty())
//			return;
//
//		saveLastData();
//
//		emit finishedReadDataBlock();
//	}
//	catch (std::exception& e)
//	{
//		emit error(e.what());
//	}
//}
//
//void MongoDBViewerBVDBReader::startRead()
//{
//
//}
//
//void MongoDBViewerBVDBReader::stopRead()
//{
//
//}

void MongoBVDBController::saveLastData()
{
	settings.setValue(last_id_key, lastReadID());
	settings.sync();
}

void MongoBVDBController::setStartPosition(const QString& col_name)
{
	if (col_name == settings.value(col_name_key).toString())
		setLastID(settings.value(last_id_key).toString());

	///Сохраняем имя коллекции(таблицы) с которой работаем(нужно если упадет)
	settings.setValue(col_name_key, col_name);
	settings.sync();

}

//std::vector<MsgFromBVDB> MongoBVDBController::getDataBlock()
//{
//	QMutexLocker lock(&mtx);
//	BVvector.clear();
//	foreach(mongo::BSONObj obj, last_block)
//	{
//		BVvector.push_back(convertObjToMsg(obj));
//	}
//
//	return BVvector;
//}

//void MongoBVDBController::readBlockData(int start_pos, int block_size, QString query_str)
//{
//	QMutexLocker lock(&mtx);
//	last_block.clear();
//	if (!block_size)
//		return;
//
//	getNRecords(last_block, start_pos, block_size, query_str);
//
//	emit finishedReadDataBlock();
//}

int MongoBVDBController::getCount()
{
	QMutexLocker lock(&mtx);
	return count;
}

void MongoBVDBController::getCountRec(QString query_str)
{
	QMutexLocker lock(&mtx);
	count = getCountRecords(query_str);

}

void MongoBVDBController::getCollectionNames()
{
	QMutexLocker lock(&mtx);
	collectionList = getCollectionList(mon_db_name);
}

std::list<std::string> MongoBVDBController::getCollList()
{
	//QMutexLocker lock(&mtx);
	return collectionList;
}

MsgFromBVDB MongoBVDBController::convertObjToMsg(const mongo::BSONObj& obj)
{
	//QMutexLocker lock(&mtx);
	MsgFromBVDB msg;
	msg.time_stamp = obj.getField("dt").numberLong();
	msg.bv = obj.getField("bv").numberInt();
	msg.utc = obj.getField("utc").numberLong();
	return msg;
}

MsgFromBVDB MongoBVDBController::getBVbyDT(long long dt)
{
	QMutexLocker lock(&mtx);
	MsgFromBVDB tmp{ 0, 0, 0 };
	last_block.clear();
	//count = getCountRecords("{}");
	//getNRecords(last_block, 0, 1, QString("{dt:{$lte:%1}}").arg(dt));
	//getNRecordsSort(last_block, 0, 1, -1, QString("{dt:{$lte:%1}}").arg(dt));
	mongo::BSONObj obj;
	getNRecordsSort(obj, 0, 1, QString("{dt:{$lte:%1}}").arg(dt), -1);
	return convertObjToMsg(obj);
}

QStringList MongoBVDBController::getDTbyBV(QString query)
{
	QMutexLocker lock(&mtx);
	QStringList listQuery;
	listQuery.clear();
	last_block.clear();
	count = getCountRecords(query);
	getNRecords(last_block, 0, count, QString(query));

	MsgFromBVDB msg;
	foreach(mongo::BSONObj obj, last_block)
	{
		msg = convertObjToMsg(obj);
		listQuery.push_back(QString::number(msg.time_stamp));
	}
	//return_query.remove(return_query.size() - 1, 1); // del ","
	//return_query = QString("{$or:[%1]}").arg(return_query);
	return listQuery;
}

QStringList MongoBVDBController::getDTbyBV(int BV1, int BV2)
{
	QMutexLocker lock(&mtx);
	QStringList listQuery;
	last_block.clear();
	QString bv_query = QString("{$and:[{bv:{$gte:%1}, bv:{$lte:%2}}]}").arg(QString::number(BV1)).arg(QString::number(BV2));//{bv:{$gte:%1}, bv:{$lte:%2}}
	count = getCountRecords(bv_query);
	
	getNRecords(last_block, 0, count, bv_query);
	MsgFromBVDB msg;
	bool leftBV = true;		// БВ от
	bool rightBV = false;	// БВ до
	bool go = true;			// Защита для "БВ от". Смысл: т.к. "БВ от" ищется >=, то после нахождения "БВ до" сработает сразу на следующем дискрете. А надо дождаться дискрета <= "БВ от"
	bool find = false;		// Поиск go
	/// Для ситуации, когда бортовое время обнуляетя, не достигнув BV2
	long long  second_dt;	
	int second_BV2;		
	///
	foreach(mongo::BSONObj obj, last_block)
	{
		msg = convertObjToMsg(obj);
		
		if (find)
			if (msg.bv <= BV1 || msg.bv == 1)
				go = true;

		if (go)
		{

			if (leftBV)
			{
				if (msg.bv >= BV1)
				{
					
					listQuery.push_back(QString::number(msg.time_stamp));
					leftBV = false;
					rightBV = true;
					find = false;
					second_BV2 = msg.bv;
				}
			}

			if (rightBV)
			{
				if (msg.bv >= BV2)
				{
					
					listQuery.push_back(QString::number(msg.time_stamp));
					leftBV = true;
					rightBV = false;

					go = false;
					find = true;
				}
				else
				{
					if (msg.bv > second_BV2)
					{
						second_BV2 = msg.bv;
						second_dt = msg.time_stamp;
					}
					// Если бортовое время обнулилось, не достигнув BV2 - берём в качесте пары к первому БВ предыдущий дискрет(second_dt)
					if (msg.bv < second_BV2)
					{
						listQuery.push_back(QString::number(second_dt));
						//listQuery.push_back(QString::number(msg.time_stamp));
						leftBV = true;
						rightBV = false;
						go = false;
						find = true;
					}
				}
			}
		}	//go

	}
	// Если для БВ1 не нашлось пары, берём наибольший дискрет после него
	if (listQuery.size() % 2 != 0)
		listQuery.push_back(QString::number(second_dt));
	return listQuery;
}

/*
MsgFromDB MongoBVDBController::convertObjToMsg(const mongo::BSONObj& obj)
{
MsgFromDB msg;
msg.dt = obj.getStringField("dt");
msg.addr = obj.getIntField("addr");
msg.saddr = obj.getIntField("saddr");
msg.chan = obj.getIntField("chan");
msg.nWords = obj.getIntField("nWords");
msg.cwd = obj.getIntField("cwd");
msg.receive = obj.getBoolField("receive");
msg.swd = obj.getIntField("swd");
msg.reserveBus = obj.getBoolField("reserveBus");

int len = 0;
const char* data = obj.getField("words").binData(len);
msg.data.resize(len);
std::copy(data, data + len, msg.data.begin());
//msg.data = std::vector<unsigned char>(data, data + len); msg.data.
return msg;
}*/

