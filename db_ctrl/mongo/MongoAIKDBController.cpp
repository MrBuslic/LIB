#include "MongoAIKDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoAIKDBController::mon_db_name = "tm_aik_db";

MongoAIKDBController::MongoAIKDBController(QObject* parent)
: AIKDBController(read_delay), MongoCommonDBController(QCoreApplication::applicationDirPath() + "/aikdb_set.conf", MongoAIKDBController::mon_db_name, 0)
{
	connect(&timer, &QTimer::timeout, this, &MongoAIKDBController::readDataFromDB);
}

MongoAIKDBController::~MongoAIKDBController()
{

}

bool MongoAIKDBController::tryConnect(QString col_name, QString mon_ip)
{
	bool res = false;
	emit chnageProgressMsg(10, "Подключаюсь к БД ТМ АИК");
	if (connectToDB(MongoAIKDBController::mon_db_name, mon_ip/*, "10.44.4.112"*/))
	{
		int pos_col_list = 0;
		std::list<std::string> col_list;

		getCurCollectionsNames(col_list);
		if (col_list.empty())
			return false;

		if (col_name.isEmpty())
		{
			col_name = QString::fromStdString(col_list.back());
			if (col_name == "system.js")
			{
				col_list.pop_back();
				if (col_list.size() > 0)
				{
					col_name = QString::fromStdString(col_list.back());
				}
				else return false;
			}
		}

		res = setCurrentCollection(col_name);

		setStartPosition(col_name);
		emit chnageProgressMsg(20, "Подключаюсь к БД БВ");
		if (BVController->tryConnect(col_name, mon_ip))
			return res;
	}
	if (!res)
		emit chnageProgressMsg(0, "Ошибка подключения к БД ТМ АИК");
	else
		emit chnageProgressMsg(0, "Ошибка подключения к БД БВ");
	return false;
}

void MongoAIKDBController::readDataFromDB()
{
	try
	{
		std::vector<mongo::BSONObj> ret_vect;
		getNewRecords(ret_vect);
		if (ret_vect.empty())
			return;

		std::list<MsgFromAIKDB> msg_list;
		std::transform(ret_vect.begin(), ret_vect.end(), std::back_inserter(msg_list),
			std::bind(&MongoAIKDBController::convertObjToMsg, this, std::placeholders::_1));

		process(msg_list);

		saveLastData();
	}
	catch (std::exception& e)
	{
		emit error(e.what());
	}
}

std::vector<MsgFromAIKDB> MongoAIKDBController::getDataBlock()
{
	QMutexLocker lock(&mtx);
	msgVector.clear();
	foreach(const mongo::BSONObj& obj, last_block)
	{ 
		msgVector.push_back(convertObjToMsg(obj));
	}
	qDebug("Time readBlockData : %d ms", testTime.elapsed());
	return msgVector;
}



MsgFromAIKDB MongoAIKDBController::convertObjToMsg(const mongo::BSONObj& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromAIKDB msg;
	MsgFromBVDB msg_BV;
	msg.dt = obj.getField("dt").numberLong();
	msg.tm_code = obj.getIntField("tm_code");
	msg.value = obj.getField("value").Double();

	if (useBV)
	{

		QTime testTime3;
		testTime3.start();
		msg_BV = BVController->getBVbyDT(msg.dt);
		//qDebug("Time to bv_query: %d ms", testTime3.elapsed());
		msg.bv = msg_BV.bv;
	}

	return msg;
}

QString MongoAIKDBController::msgToQuery(QList<queryStruct*> *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

		if (!queryList->at(i)->BT1.isEmpty() || !queryList->at(i)->BT2.isEmpty() )
		{
			QTime c = QTime::fromString(queryList->at(i)->BT1, "hh:mm:ss");
			int BVDiscret1 = c.second() + c.minute() * 60 + c.hour() * 3600;
			queryList->at(i)->BT1.isEmpty() ? BVDiscret1 = 0 : BVDiscret1 /= 4;
			c = QTime::fromString(queryList->at(i)->BT2, "hh:mm:ss");
			int BVDiscret2 = c.second() + c.minute() * 60 + c.hour() * 3600;
			queryList->at(i)->BT2.isEmpty() ? BVDiscret2 = 21600 : BVDiscret2 /= 4;
			BVDiscret2 += 1;	// на дискрет больше, чтобы отображать все обмены введёного дискрета, а не один
			QStringList dtList = BVController->getDTbyBV(BVDiscret1, BVDiscret2);

			QString tmp_string = "";
			QString and_string = "";
			bool and = false;	// Если в листе нечётное количество, последний dt останется без {$and}
			if (!dtList.isEmpty())
			{
				for (int i = 0; i <= dtList.size() - 1; i++)
				{
					and = false;
					if (i % 2 == 0)
						tmp_string += QString("{dt:{$gte:%1}},").arg(dtList.at(i));
					else
					{
						and = true;
						tmp_string += QString("{dt:{$lte:%1}},").arg(dtList.at(i));
						tmp_string.remove(tmp_string.size() - 1, 1);
						and_string += QString("{$and:[%1]},").arg(tmp_string);
						tmp_string.clear();
					}
						
				}
				if (!and)
				{
					tmp_string.remove(tmp_string.size() - 1, 1);
					and_string += QString("{$and:[%1]},").arg(tmp_string);
				}
				and_string.remove(and_string.size() - 1, 1);
				stackQuery += QString("{$or:[%1]},").arg(and_string);
			}
			else
			{
				stackQuery += QString("{dt:{$eq: 0}},"); // Ломаю поиск, если БВ не нашёлся
			}
		}
		if (!queryList->at(i)->MSK1.isEmpty())
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)->MSK1, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			//tmp_time *= 1000;
			stackQuery += QString("{dt:{$gte: %1}},").arg(QString::number(tmp_time));
		}
		if (!queryList->at(i)->MSK2.isEmpty())
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)->MSK2, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			//tmp_time *= 1000;
			stackQuery += QString("{dt:{$lte: %1}},").arg(QString::number(tmp_time));
		}
		if (!queryList->at(i)->signalTM1.isEmpty())
		{
			stackQuery += QString("{tm_code:{$gte:%1}},").arg(queryList->at(i)->signalTM1);
		}
		if (!queryList->at(i)->signalTM2.isEmpty())
		{
			stackQuery += QString("{tm_code:{$lte:%1}},").arg(queryList->at(i)->signalTM2);
		}
		if (!queryList->at(i)->signalValue1.isEmpty())
		{
			stackQuery += QString("{value:{$gte:%1}},").arg(queryList->at(i)->signalValue1);
		}
		if (!queryList->at(i)->signalValue2.isEmpty())
		{
			stackQuery += QString("{value:{$lte:%1}},").arg(queryList->at(i)->signalValue2);
		}

		QString last_id = getLastId();

		switch (rezhim)
		{
		case 1:
			if (last_id.isEmpty())
				last_id = "ObjectId(\"000000000000000000000000\")";
			stackQuery += QString("{_id:{$gt:%1}}").arg(last_id);
			stackQuery = QString("{$and:[%1]},").arg(stackQuery);
			andQuery += stackQuery;
			break;
		case 2:
			// Замедляет работу
			//if (last_id.isEmpty())
			//	last_id = "ObjectId(\"FFFFFFFFFFFFFFFFFFFFFFFF\")";
			//stackQuery += QString("{_id:{$lt:%1}}").arg(last_id);
			//stackQuery = QString("{$and:[%1]},").arg(stackQuery);
			//andQuery += stackQuery;
			break;
		default:
			if (!stackQuery.isEmpty())
			{
				stackQuery.remove(stackQuery.size() - 1, 1); //удалить последнюю запятую
				stackQuery = QString("{$and:[%1]},").arg(stackQuery);
				andQuery += stackQuery;
			}
		}

	}
	if (!andQuery.isEmpty())
	{
		andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
		query = QString("$or:[%1]").arg(andQuery);
	}
	query = QString("{%1}").arg(query);
	//mon_th->setQueryString(query);
	qDebug(query.toStdString().c_str());
	return query;
}


bool MongoAIKDBController::insertTMData(int tm_code, const QVariant& value)
{
	mongo::BSONObjBuilder builder;
	builder << "dt" << (long long)(QDateTime::currentMSecsSinceEpoch()) << "tm_code" << tm_code;
	switch (value.type())
	{
	case QVariant::Double: builder.append("value", value.toDouble()); break;
	case QVariant::Int: builder.append("value", value.toInt()); break;
	case QVariant::UInt: builder.append("value", value.toUInt()); break;
	case QVariant::ULongLong:
	case QVariant::LongLong: builder.append("value", value.toLongLong()); break;
	case QVariant::String: builder.append("value", value.toString().toStdString()); break;
	case QVariant::Bool: builder.append("value", value.toBool()); break;
	default:
	{
			   QByteArray ba = value.toByteArray();
			   builder.appendBinData("value", ba.count(), mongo::BinDataGeneral, ba.data());
	}
	}

	return insertData(builder.obj());
}

QVariant MongoAIKDBController::getTMData(int tm_code)
{
	std::vector<mongo::BSONObj> tmp_ret;
	getNRecords(tmp_ret, 0, 1, QString("{{tm_code:{$eq:%1}}}").arg(tm_code));
	return QVariant();
}