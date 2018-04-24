#include "MongoBVDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoBVDBController::mon_db_name = "bv_db";


MongoBVDBInterface::MongoBVDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoBVDBController::MongoBVDBController(QObject* parent)
: BVDBController(MongoController::read_delay)
{
	BVBDInterface = std::shared_ptr<MongoBVDBInterface>(new MongoBVDBInterface(QCoreApplication::applicationDirPath() + "/bvdb_set.conf", MongoBVDBController::mon_db_name, "БВ", parent));
	BDInterface = std::dynamic_pointer_cast<CommonDBInterface>(BVBDInterface);

	connect(BVBDInterface.get(), &MongoCommonDBController::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(BVBDInterface.get(), &MongoCommonDBController::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(BVBDInterface.get(), &MongoController::error, this, &CommonDBController::error);
}



QVariant MongoBVDBInterface::convertObjToMsg(const mongo::BSONObj& obj)
{
	return QVariant::fromValue(convertObjToMsgBV(obj));
}

MsgFromBVDB MongoBVDBInterface::convertObjToMsgBV(const mongo::BSONObj& obj)
{
	//QMutexLocker lock(&mtx);
	MsgFromBVDB msg;
	msg.time_stamp = obj.getField("dt").numberLong();
	msg.bv = obj.getField("bv").numberInt();
	msg.utc = obj.getField("utc").numberLong();
	return msg;
}

QString MongoBVDBInterface::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	return "FIXFIX";
}

MsgFromBVDB MongoBVDBInterface::getBVbyDT(long long dt)
{
	QMutexLocker lock(&mtx);
	MsgFromBVDB tmp{ 0, 0, 0 };
	last_block.clear();
	//count = getCountRecords("{}");
	//getNRecords(last_block, 0, 1, QString("{dt:{$lte:%1}}").arg(dt));
	//getNRecordsSort(last_block, 0, 1, -1, QString("{dt:{$lte:%1}}").arg(dt));
	mongo::BSONObj obj;
	getNRecordsSort(obj, 0, 1, QString("{dt:{$lte:%1}}").arg(dt), -1);
	return qvariant_cast<MsgFromBVDB>(convertObjToMsg(obj));
}

QStringList MongoBVDBInterface::getDTbyBV(QString query)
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
		msg = convertObjToMsgBV(obj);
		listQuery.push_back(QString::number(msg.time_stamp));
	}
	//return_query.remove(return_query.size() - 1, 1); // del ","
	//return_query = QString("{$or:[%1]}").arg(return_query);
	return listQuery;
}

QStringList MongoBVDBInterface::getDTbyBV(int BV1, int BV2)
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
		msg = convertObjToMsgBV(obj);
		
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

bool MongoBVDBInterface::insertBVData(long long time_stamp, unsigned short bv, long long utc)
{

	mongo::BSONObjBuilder builder;
	builder << "dt" << time_stamp << "bv" << bv << "utc" << utc;
	return insertData(builder.obj());
}

bool MongoBVDBController::insertBVData(long long time_stamp, unsigned short bv, long long utc)
{
	return BVBDInterface->insertBVData(time_stamp, bv, utc);
}
// Возвращает MSG с bv и utc по МСК.
MsgFromBVDB MongoBVDBController::getBVbyDT(long long dt)
{
	return BVBDInterface->getBVbyDT(dt);
}
QStringList MongoBVDBController::getDTbyBV(QString query)
{
	return BVBDInterface->getDTbyBV(query);
}
QStringList MongoBVDBController::getDTbyBV(int BV1, int BV2)
{
	return BVBDInterface->getDTbyBV(BV1, BV2);
}