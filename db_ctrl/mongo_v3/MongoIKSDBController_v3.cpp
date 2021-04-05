#include "MongoIKSDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

#include "instruments.h"

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoIKSDBController_v3::mon_db_name = "iks_db";

MongoIKSDBInterface_v3::MongoIKSDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
	: MongoViewerDBController_v3(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoIKSDBController_v3::MongoIKSDBController_v3(QObject* parent)
	: IKSDBController(MongoController_v3::read_delay)
{
	IKSBDInterface = std::shared_ptr<MongoIKSDBInterface_v3>(new MongoIKSDBInterface_v3(QCoreApplication::applicationDirPath() + "/IKSdb_set.conf", MongoIKSDBController_v3::mon_db_name, "ИКС", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(IKSBDInterface);

	connect(IKSBDInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(IKSBDInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(IKSBDInterface.get(), &MongoCommonDBController_v3::synchronizeFinished, this, &CommonDBController::synchronizeFinished);
	connect(IKSBDInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

bool MongoIKSDBController_v3::insertIKSData(MsgFromIKSDB  _msg, qint64 dt)
{
	return IKSBDInterface->insertIKSData(_msg, dt);
}

void MongoIKSDBController_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
	return IKSBDInterface->readBlockData(_start_pos, _block_size, queryList, needCount, rezh);
}

bool MongoIKSDBInterface_v3::insertIKSData(MsgFromIKSDB _msg, qint64 dt)
{
	bsoncxx::document::value obj = make_document(
		kvp("dt", ((dt == 0) ? ((int64_t)(QDateTime::currentMSecsSinceEpoch())) : (int64_t)dt)),
		kvp("ip_recipient_P", _msg.ip_recipient_P.toStdString()),
		kvp("ip_sender_O", _msg.ip_sender_O.toStdString()),
		kvp("data", _msg.data.toStdString())
	);
	
	return insertData(obj.view());
}

MongoIKSDBController_v3::~MongoIKSDBController_v3()
{

}


QVariant MongoIKSDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromIKSDB msg;
	MsgFromBVDB msg_BV;

	msg.dt = obj["dt"].toLongLong();
	msg.ip_recipient_P = obj["ip_recipient_P"].toString();
	msg.ip_sender_O = obj["ip_sender_O"].toString();
	msg.data = obj["data"].toString();

	return QVariant::fromValue(msg);
}

void MongoIKSDBInterface_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
	QMutexLocker lock(&mtx);

	rezhim = rezh;
	QString query_str = msgToQuery(queryList);

	int sort = 0;
	//foreach (QMap<QString, QVariant> var, *queryList)
	for (int i = 0; i < queryList->size(); ++i)
		if (queryList->at(i).contains("MSK1"))
			if (queryList->at(i)["MSK1"] == "0")	// время или "0"
				sort = -1;

	if (needCount)
		count = getCountRecords(query_str);

	start_pos = _start_pos;
	block_size = _block_size;
	last_block.clear();
	if (!block_size)
		return;

	if (sort < 0)
	{
		start_pos = 0;
		block_size = 1;
	}

	testTime.start();
	getNRecords(last_block, (rezh == 1) ? 0 : start_pos, block_size, query_str, sort, "dt");
	lock.unlock();
	emit finishedReadDataBlock();
}

QString MongoIKSDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant>> *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

		if (queryList->at(i).contains("MSK1"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK1"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			stackQuery += QString(R"({"dt":{"$gte": %1}},)").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("MSK2"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK2"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			stackQuery += QString(R"({"dt":{"$lte": %1}},)").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("ip_recipient_P"))
			stackQuery += QString(R"({"ip_recipient_P":{"$eq":"%1"}},)").arg(queryList->at(i)["ip_recipient_P"].toString());

		if (queryList->at(i).contains("ip_sender_O"))
			stackQuery += QString(R"({"ip_sender_O":{"$eq":"%1"}},)").arg(queryList->at(i)["ip_sender_O"].toString());

		if (queryList->at(i).contains("data"))
			stackQuery += QString(R"({"data":{"$eq":%1}},)").arg(queryList->at(i)["data"].toString());

		/*if (queryList->at(i).contains("RNS"))
			stackQuery += QString(R"({"RNS":{"$eq":%1}},)").arg(queryList->at(i)["RNS"].toString());

		if (queryList->at(i).contains("kvit_rns"))
			stackQuery += QString(R"({"kvit_rns":{"$eq":%1}},)").arg(queryList->at(i)["kvit_rns"].toString());

		if (queryList->at(i).contains("virtual_chnl"))
			stackQuery += QString(R"({"virtual_chnl":{"$eq":%1}},)").arg(queryList->at(i)["virtual_chnl"].toString());*/
			/*
			if (queryList->at(i).contains("num_Tract"))
			{
			if (queryList->at(i)["num_Tract"].toBool())
			stackQuery += QString(R"({"num_Tract":{"$eq": true}},)");
			else
			stackQuery += QString(R"({"num_Tract":{"$eq": false}},)");
			}
			*/
			/* if (queryList->at(i).contains("MKO"))
			{
			stackQuery += QString("{\"num_MKO\":{\"$eq\":%1}},").arg(queryList->at(i)["MKO"].toInt());
			}*/
			/*if (queryList->at(i).contains("descr"))
				stackQuery += QString(R"({"$text": {"$search" : "%1"}},)").arg(queryList->at(i)["descr"].toString());*/

				//if (queryList->at(i).contains("filter"))
				//{
				//	//"{$or:[{$and:[{addr:{$eq:4}},{saddr:{$eq:4}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]},{$and:[{addr:{$eq:4}},{saddr:{$eq:3}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]}]}";
				//	QStringList sd_list = queryList->at(i)["filter"].toString().split(" ");
				//	for (int i = 0; i < sd_list.size(); ++i)
				//	{
				//		if (sd_list.at(i).size() == 5 || sd_list.at(i).size() == 7 || sd_list.at(i).size() == 8)	//02m0F - младшая тетрада первого байта равна 2 || 3:02m0F - младшая тетрада третьего байта равна 2
				//		{
				//			QStringList tmp_sd_list;
				//			QStringList tmp_cur_byte_list;
				//			int nWord = -1;
				//			QString cur_byte_mask = "";
				//			QString tmp_str = sd_list.at(i);
				//			if (tmp_str.contains(":"))
				//			{
				//				tmp_cur_byte_list = tmp_str.split(":");
				//				nWord += tmp_cur_byte_list[0].toInt();
				//				cur_byte_mask = tmp_cur_byte_list[1];
				//			}

				//			if ((cur_byte_mask.contains("m") && !cur_byte_mask.contains("-"))
				//				|| (sd_list.at(i).contains("m") && !sd_list.at(i).contains("-"))
				//				)
				//			{
				//				if (cur_byte_mask != "")
				//					tmp_sd_list = cur_byte_mask.split("m");
				//				else
				//					tmp_sd_list = sd_list.at(i).split("m");

				//				uint etalon = strToHexOneWord(tmp_sd_list.at(0));
				//				uint maska = strToHexOneWord(tmp_sd_list.at(1));
				//				uint one_mask = etalon & maska;
				//				uint null_mask = (~etalon) & maska;
				//				uint res = etalon & maska;
				//				if (one_mask != 0)
				//					stackQuery += QString(R"({"words.%1" : {"$bitsAllSet" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(one_mask);
				//				if (null_mask != 0)
				//					stackQuery += QString(R"({"words.%1" : {"$bitsAllClear" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(null_mask);
				//				//stackQuery += QString("{\"$expr\": {\"$eq\":[ {\"$multiply\":[\"words.%1\", \"NumberDecimal\"(\"%2\")] },\"NumberDecimal\"(\"%3\")]}},").arg(QString::number(i)).arg(QString::number(maska)).arg(QString::number(res));

				//				//{"$expr": {"$eq":[{"$multiply":[{"$arrayElemAt":["$words", 0]}, NumberDecimal("1")] }, NumberDecimal("1")]}}
				//			}
				//		}

				//		/* if (sd_list.at(i).size() == 5)	//!8000
				//		{
				//		QString tmp_str = sd_list.at(i);
				//		tmp_str.remove(0, 1);
				//		stackQuery += QString(R"({"words.%1" : {"$ne" : %2}},)").arg(i+1).arg(strToHexOneWord(tmp_str));
				//		}*/

				//		if (sd_list.at(i).size() == 5 || sd_list.at(i).size() == 7 || sd_list.at(i).size() == 8)	// 11-17 34 || 1:01-07 || 10:01-07
				//		{
				//			if (sd_list.at(i).contains("-") && !sd_list.at(i).contains("m"))
				//			{
				//				QStringList tmp_sd_list;
				//				QStringList tmp_cur_byte_list;
				//				int nWord = -1;
				//				QString cur_byte_diapozon = "";
				//				QString tmp_str = sd_list.at(i);
				//				if (tmp_str.contains(":"))
				//				{
				//					tmp_cur_byte_list = tmp_str.split(":");
				//					nWord += tmp_cur_byte_list[0].toInt();
				//					cur_byte_diapozon = tmp_cur_byte_list[1];
				//				}

				//				if (cur_byte_diapozon != "")
				//					tmp_sd_list = cur_byte_diapozon.split("-");
				//				else
				//					tmp_sd_list = sd_list.at(i).split("-");

				//				stackQuery += QString(R"({"words.%1" : {"$gte" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(strToHexOneWord(tmp_sd_list[0]));
				//				stackQuery += QString(R"({"words.%1" : {"$lte" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(strToHexOneWord(tmp_sd_list[1]));
				//			}
				//		}

				//		if (sd_list.at(i).size() == 4 || sd_list.at(i).size() == 5)	// 1:FF || 10:FF
				//		{
				//			QString tmp_str = sd_list.at(i);
				//			if (!tmp_str.contains("m") && tmp_str.contains(":"))
				//			{
				//				QStringList tmp_list = tmp_str.split(":");
				//				stackQuery += QString(R"({"words.%1" : {"$eq" : %2}},)").arg(tmp_list[0].toInt() - 1).arg(strToHexOneWord(tmp_list[1]));
				//			}
				//		}

				//		if (sd_list.at(i).size() == 2)	// 
				//		{
				//			if (sd_list.at(i) == "xx")	// >= 0
				//				stackQuery += QString(R"({"words.%1" : {"$gte" : %2}},)").arg(i).arg(strToHexOneWord("0"));
				//			else // == FF
				//				stackQuery += QString(R"({"words.%1" : {"$eq" : %2}},)").arg(i).arg(strToHexOneWord(sd_list.at(i)));
				//		}
				//	}
				//}

		QString last_id = getLastId();

		switch (rezhim)
		{
		case 1:
			if (last_id.isEmpty())
				last_id = "ObjectId(\"000000000000000000000000\")";
			stackQuery += QString(R"({"_id":{"$gt": {"$oid" : "%1"}}})").arg(last_id);
			stackQuery = QString(R"({"$and":[%1]},)").arg(stackQuery);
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
				stackQuery = QString(R"({"$and":[%1]},)").arg(stackQuery);
				andQuery += stackQuery;
			}
		}

	}  // queryList->size()
	if (!andQuery.isEmpty())
	{
		andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
		query = QString(R"("$or":[%1])").arg(andQuery);
	}
	//query = "{$or:[{$and:[{addr:{$eq:4}},{saddr:{$eq:4}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]},{$and:[{addr:{$eq:4}},{saddr:{$eq:3}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]}]}";
	query = QString("{%1}").arg(query);
	//mon_th->setQueryString(query);
	qDebug(query.toStdString().c_str());
	return query;
}