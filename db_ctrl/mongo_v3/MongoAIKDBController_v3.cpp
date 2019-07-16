#include "MongoAIKDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoAIKDBController_v3::mon_db_name = "tm_aik_db";

MongoAIKDBInterface_v3::MongoAIKDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoViewerDBController_v3(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoAIKDBController_v3::MongoAIKDBController_v3(QObject* parent)
: AIKDBController(MongoController_v3::read_delay)
{
	AIKBDInterface = std::shared_ptr<MongoAIKDBInterface_v3>(new MongoAIKDBInterface_v3(QCoreApplication::applicationDirPath() + "/aikdb_set.conf", MongoAIKDBController_v3::mon_db_name, "ТМ АИК", parent));
	BDInterface = std::dynamic_pointer_cast<CommonDBInterface>(AIKBDInterface);

	connect(AIKBDInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(AIKBDInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(AIKBDInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

MongoAIKDBController_v3::~MongoAIKDBController_v3()
{

}

QVariant MongoAIKDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromAIKDB msg;
	MsgFromBVDB msg_BV;
	msg.dt = obj["dt"].toLongLong();
	msg.tm_code = obj["tm_code"].toInt();
	msg.value = obj["value"].toDouble();

	if (useBV)
	{

		std::vector<MsgFromBVDB>::iterator bv_itr = std::find_if(bv_vector.begin(), bv_vector.end(), [msg](MsgFromBVDB bv_msg)
		{return bv_msg.time_stamp <= msg.dt; });

		if (bv_itr == bv_vector.end())
		{
			msg.bv = 0;
		}
		else
		{
			msg.bv = bv_itr->bv;
		}
	}

	return QVariant::fromValue(msg);
}

QString MongoAIKDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

		if (queryList->at(i).contains("BT1") || queryList->at(i).contains("BT2"))
		{
			QTime c = QTime::fromString(queryList->at(i)["BT1"].toString(), "hh:mm:ss");
			int BVDiscret1 = c.second() + c.minute() * 60 + c.hour() * 3600;
			queryList->at(i).contains("BT1") ? BVDiscret1 /= 4 : BVDiscret1 = 0;
			c = QTime::fromString(queryList->at(i)["BT2"].toString(), "hh:mm:ss");
			int BVDiscret2 = c.second() + c.minute() * 60 + c.hour() * 3600;
			queryList->at(i).contains("BT2") ? BVDiscret2 /= 4 : BVDiscret2 = 21600;
			BVDiscret2 += 1;	// на дискрет больше, чтобы отображать все обмены введёного дискрета, а не один
			QStringList dtList = BVController->getDTbyBV(BVDiscret1, BVDiscret2);

			QString tmp_string = "";
			QString and_string = "";
			bool and_flag = false;	// Если в листе нечётное количество, последний dt останется без {$and}
			if (!dtList.isEmpty())
			{
				for (int i = 0; i <= dtList.size() - 1; i++)
				{
					and_flag = false;
					if (i % 2 == 0)
						tmp_string += QString("{\"dt\":{\"$gte\":%1}},").arg(dtList.at(i));
					else
					{
						and_flag = true;
						tmp_string += QString("{\"dt\":{\"$lte\":%1}},").arg(dtList.at(i));
						tmp_string.remove(tmp_string.size() - 1, 1);
						and_string += QString("{\"$and\":[%1]},").arg(tmp_string);
						tmp_string.clear();
					}
						
				}
				if (!and_flag)
				{
					tmp_string.remove(tmp_string.size() - 1, 1);
					and_string += QString("{\"$and\":[%1]},").arg(tmp_string);
				}
				and_string.remove(and_string.size() - 1, 1);
				stackQuery += QString("{\"$or\":[%1]},").arg(and_string);
			}
			else
			{
				stackQuery += QString("{\"dt\":{\"$eq\": 0}},"); // Ломаю поиск, если БВ не нашёлся
			}
		}
		if (queryList->at(i).contains("MSK1"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK1"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			//tmp_time *= 1000;
			stackQuery += QString("{\"dt\":{\"$gte\": %1}},").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("MSK2"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK2"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			//tmp_time *= 1000;
			stackQuery += QString("{\"dt\":{\"$lte\": %1}},").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("signalTM1"))
		{
			stackQuery += QString("{\"tm_code\":{\"$gte\":%1}},").arg(queryList->at(i)["signalTM1"].toString());
		}
		if (queryList->at(i).contains("signalTM2"))
		{
			stackQuery += QString("{\"tm_code\":{\"$lte\":%1}},").arg(queryList->at(i)["signalTM2"].toString());
		}
		if (queryList->at(i).contains("signalValue1"))
		{
			stackQuery += QString("{\"value\":{\"$gte\":%1}},").arg(queryList->at(i)["signalValue1"].toString());
		}
		if (queryList->at(i).contains("signalValue2"))
		{
			stackQuery += QString("{\"value\":{\"$lte\":%1}},").arg(queryList->at(i)["signalValue2"].toString());
		}

		QString last_id = getLastId();

		switch (rezhim)
		{
		case 1:
			if (last_id.isEmpty())
				last_id = "ObjectId(\"000000000000000000000000\")";
			stackQuery += QString("{\"_id\":{\"$gt\": {\"$oid\" : \"%1\"}}}").arg(last_id);
			stackQuery = QString("{\"$and\":[%1]},").arg(stackQuery);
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
				stackQuery = QString("{\"$and\":[%1]},").arg(stackQuery);
				andQuery += stackQuery;
			}
		}

	}
	if (!andQuery.isEmpty())
	{
		andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
		query = QString("\"$or\":[%1]").arg(andQuery);
	}
	query = QString("{%1}").arg(query);
	//mon_th->setQueryString(query);
	qDebug(query.toStdString().c_str());
	return query;
}


bool MongoAIKDBInterface_v3::insertTMData(int tm_code, const QVariant& value)
{
	bsoncxx::builder::basic::document doc{};
	doc.append(kvp("dt", (int64_t)(QDateTime::currentMSecsSinceEpoch())));
	doc.append(kvp("tm_code", tm_code));


	switch (value.type())
	{
	case QVariant::Double: doc.append(kvp("value", value.toDouble())); break;
	case QVariant::Int: doc.append(kvp("value", value.toInt())); break;
	case QVariant::UInt: doc.append(kvp("value", (int)(value.toUInt()))); break;
	case QVariant::ULongLong:
	case QVariant::LongLong: doc.append(kvp("value", (int64_t)(value.toLongLong()))); break;
	case QVariant::String: doc.append(kvp("value", value.toString().toStdString())); break;
	case QVariant::Bool: doc.append(kvp("value", value.toBool())); break;
	default:
	{
			   //QByteArray ba = value.toByteArray();
			   //builder.appendBinData("value", ba.count(), mongo::BinDataGeneral, ba.data());
	}
	}

	return insertData(doc.extract());
}

QVariant MongoAIKDBInterface_v3::getTMData(int tm_code)
{
	QVariantMap tmp_data;
	get1Record(tmp_data, 0, QString("{{\"tm_code\":{\"$eq\":%1}}}").arg(tm_code), -1, "dt");
	return tmp_data["value"];
}

bool MongoAIKDBController_v3::insertTMData(int tm_code, const QVariant& value)
{
	return AIKBDInterface->insertTMData(tm_code, value);
}


QVariant MongoAIKDBController_v3::getTMData(int tm_code)
{
	return AIKBDInterface->getTMData(tm_code);
}