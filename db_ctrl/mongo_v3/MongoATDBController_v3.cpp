#include "MongoATDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoATDBController_v3::mon_db_name = "at_db";

MongoATDBInterface_v3::MongoATDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoViewerDBController_v3(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoATDBController_v3::MongoATDBController_v3(QObject* parent)
: ATDBController(MongoController_v3::read_delay)
{
	ATDBInterface = std::shared_ptr<MongoATDBInterface_v3>(new MongoATDBInterface_v3(QCoreApplication::applicationDirPath() + "/ATdb_set.conf", MongoATDBController_v3::mon_db_name, "БД АТ", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(ATDBInterface);

	connect(ATDBInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(ATDBInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(ATDBInterface.get(), &MongoCommonDBController_v3::synchronizeFinished, this, &CommonDBController::synchronizeFinished);
	connect(ATDBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

MongoATDBController_v3::~MongoATDBController_v3()
{

}

QVariant MongoATDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromATDB msg;
	MsgFromBVDB msg_BV;
	msg.dt = obj["dt"].toLongLong();
	msg.frame_type = obj["frame_type"].toString();
	msg.num_rd = obj["num_rd"].toInt();
	msg.repeat_num = obj["repeat_num"].toInt();
	msg.inversion = obj["inversion"].toString();
	msg.mode_code = obj["mode_code"].toString();
	msg.rezh = obj["rezh"].toString();
	msg.num_lb = obj["num_lb"].toString();
	msg.num_pack = obj["num_pack"].toString();
	msg.unk = obj["unk"].toString();
	msg.data = obj["data"].toString();

	///TODO FIX
	//msg.label = "ШВ";

	//if (useBV)
	//{

	//	std::vector<MsgFromBVDB>::iterator bv_itr = std::find_if(bv_vector.begin(), bv_vector.end(), [msg](MsgFromBVDB bv_msg)
	//	{return bv_msg.time_stamp <= msg.dt; });

	//	if (bv_itr == bv_vector.end())
	//	{
	//		msg.bv = 0;
	//	}
	//	else
	//	{
	//		msg.bv = bv_itr->bv;
	//	}
	//}

	return QVariant::fromValue(msg);
}

void MongoATDBInterface_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
	QMutexLocker lock(&mtx);

	rezhim = rezh;
	QString query_str = msgToQuery(queryList);

	int sort = 0;
	//foreach (QMap<QString, QVariant> var, *queryList)
	for (int i = 0; i < queryList->size(); ++i)
		if (queryList->at(i).contains("MSK1"))
			if (queryList->at(i)["MSK1"] == "0")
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
	//	QString query_str = msgToQuery(queryList);
	getNRecords(last_block, (rezh == 1) ? 0 : start_pos, block_size, query_str, sort, "dt");
	lock.unlock();
	emit finishedReadDataBlock();
}

QString MongoATDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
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
		if (queryList->at(i).contains("frame_type"))
			stackQuery += QString(R"({"frame_type":{"$eq":"%1"}},)").arg(queryList->at(i)["frame_type"].toString());

		if (queryList->at(i).contains("num_rd"))
			stackQuery += QString(R"({"num_rd":{"$eq":"%1"}},)").arg(queryList->at(i)["num_rd"].toString());

		if (queryList->at(i).contains("repeat_num"))
			stackQuery += QString(R"({"repeat_num":{"$eq":%1}},)").arg(queryList->at(i)["repeat_num"].toString());

		if (queryList->at(i).contains("inversion"))
			stackQuery += QString(R"({"inversion":{"$eq":%1}},)").arg(queryList->at(i)["inversion"].toString());

		if (queryList->at(i).contains("mode_code"))
			stackQuery += QString(R"({"mode_code":{"$eq":%1}},)").arg(queryList->at(i)["mode_code"].toString());

		if (queryList->at(i).contains("rezh"))
			stackQuery += QString(R"({"rezh":{"$eq":%1}},)").arg(queryList->at(i)["rezh"].toString());

		if (queryList->at(i).contains("num_lb"))
			stackQuery += QString(R"({"num_lb":{"$eq":%1}},)").arg(queryList->at(i)["num_lb"].toString());

		if (queryList->at(i).contains("num_pack"))
			stackQuery += QString(R"({"num_pack":{"$eq":%1}},)").arg(queryList->at(i)["num_pack"].toString());

		if (queryList->at(i).contains("unk"))
			stackQuery += QString(R"({"unk":{"$eq":%1}},)").arg(queryList->at(i)["unk"].toString());

		if (queryList->at(i).contains("data"))
			stackQuery += QString(R"({"data":{"$eq":%1}},)").arg(queryList->at(i)["data"].toString());

		//TO DO: SEARCH and FILTER! Make it, Niggaaaaaaa!

		//if (queryList->at(i).contains("descr"))
		//	stackQuery += QString(R"({"$text": {"$search" : "%1"}},)").arg(queryList->at(i)["descr"].toString());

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
		//			}
		//		}




		//	}
		//}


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
	qDebug(query.toStdString().c_str());
	return query;
}


bool MongoATDBInterface_v3::insertATData(MsgFromATDB _msg, qint64 dt)
{

	bsoncxx::document::value obj = make_document(
		kvp("dt", ((dt == 0) ? ((int64_t)(QDateTime::currentMSecsSinceEpoch())) : (int64_t)dt)),
		kvp("frame_type", _msg.frame_type.toStdString()),
		kvp("num_rd", _msg.num_rd),
		kvp("repeat_num", _msg.repeat_num),
		kvp("inversion", _msg.inversion.toStdString()),
		kvp("mode_code", _msg.mode_code.toStdString()),
		kvp("rezh", _msg.rezh.toStdString()),
		kvp("num_lb", _msg.num_lb.toStdString()),
		kvp("num_pack", _msg.num_pack.toStdString()),
		kvp("unk", _msg.unk.toStdString()),
		kvp("data", _msg.data.toStdString())
	
	);


	return insertData(obj.view());
}

void MongoATDBController_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
	ATDBInterface->readBlockData(_start_pos, _block_size, queryList, needCount, rezh);
}




bool MongoATDBController_v3::insertATData(MsgFromATDB _msg, qint64 dt)
{
	return ATDBInterface->insertATData(_msg, dt);
}

