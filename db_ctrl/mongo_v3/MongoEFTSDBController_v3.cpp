#include "MongoEFTSDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

#include "instruments.h"

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoEFTSDBController_v3::mon_db_name = "efts_db";

MongoEFTSDBInterface_v3::MongoEFTSDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoViewerDBController_v3(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoEFTSDBController_v3::MongoEFTSDBController_v3(QObject* parent)
: EFTSDBController(MongoController_v3::read_delay)
{
	EFTSBDInterface = std::shared_ptr<MongoEFTSDBInterface_v3>(new MongoEFTSDBInterface_v3(QCoreApplication::applicationDirPath() + "/eftsdb_set.conf", MongoEFTSDBController_v3::mon_db_name, "ЕФТС", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(EFTSBDInterface);

	connect(EFTSBDInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(EFTSBDInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(EFTSBDInterface.get(), &MongoCommonDBController_v3::synchronizeFinished, this, &CommonDBController::synchronizeFinished);
	connect(EFTSBDInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

bool MongoEFTSDBController_v3::insertEFTSData(const std::vector<MsgFromEFTSDB>& msg_list)
{
	return EFTSBDInterface->insertEFTSData(msg_list);
}

void MongoEFTSDBController_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
	return EFTSBDInterface->readBlockData(_start_pos, _block_size, queryList, needCount, rezh);
}

bool MongoEFTSDBInterface_v3::insertEFTSData(const std::vector<MsgFromEFTSDB>& msg_list)
{
	bool res = false;

	try
	{
		if (!isConnected())
			return res;

		const int n = msg_list.size();
		auto start_itr = msg_list.begin(), end_itr = msg_list.begin();
		std::vector<bsoncxx::document::view_or_value> vect;
		int size = 0, cur_ind = 0;
		while (end_itr != msg_list.end())
		{
			size = ((cur_ind += max_gr_insert)  < n) ? max_gr_insert
				: (n - cur_ind + max_gr_insert);
			end_itr = std::next(start_itr, size);
			if (vect.size() != size)
				vect.resize(size);

			std::transform(start_itr, end_itr, vect.begin(),
				std::bind(&MongoEFTSDBInterface_v3::convertToObj, this, std::placeholders::_1));

			if (!vect.empty())
				res = insertData(vect);

			start_itr = end_itr;
		}
		return res;
	}
	catch (std::exception& exp)
	{
		emit error(QString("Ошибка добавления данных сообщений MSGLIST") + exp.what());
	}
	return false;
}

bsoncxx::document::view_or_value MongoEFTSDBInterface_v3::convertToObj(const MsgFromEFTSDB& msg) const
{

	bsoncxx::builder::basic::document doc{};
	doc.append(kvp("dt", (int64_t)msg.dt));
	doc.append(kvp("num_Tract", msg.num_Tract));
	doc.append(kvp("sender_O", msg.sender_O.toHex().toStdString()));
	doc.append(kvp("recipient_P", msg.recipient_P.toHex().toStdString()));
	doc.append(kvp("RNS",msg.RNS));
	doc.append(kvp("kvit_rns", msg.kvit_rns));
	doc.append(kvp("msg_type", msg.msg_type));
	doc.append(kvp("virtual_chnl", msg.virtual_chnl));
	//Bytearray
	doc.append(kvp("descr", msg.arr_msg.toStdString()));

	//Текст как в М2
	const QByteArray& tmp_words = msg.data;
	doc.append(kvp("words", [&tmp_words](sub_array child) {
			foreach(const auto& w, tmp_words)
			{
				child.append(w);
			}
		}));

	const QByteArray& tmp_header1 = msg.header_1;
	doc.append(kvp("header1", [&tmp_header1](sub_array child) {
		foreach(const auto& w, tmp_header1)
		{
			child.append(w);
		}
	}));

	const QByteArray& tmp_header2 = msg.header_2;
	doc.append(kvp("header2", [&tmp_header2](sub_array child) {
		foreach(const auto& w, tmp_header2)
		{
			child.append(w);
		}
	}));

	const QByteArray& checksum = msg.checksum;
	doc.append(kvp("checksum", [&checksum](sub_array child) {
		foreach(const auto& w, checksum)
		{
			child.append(w);
		}
	}));

	return doc.extract();
}


MongoEFTSDBController_v3::~MongoEFTSDBController_v3()
{

}


QVariant MongoEFTSDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromEFTSDB msg;
	MsgFromBVDB msg_BV;

	msg.dt = obj["dt"].toLongLong();
	msg.num_Tract = obj["num_Tract"].toBool();
	msg.sender_O = QByteArray::fromHex(obj["sender_O"].toByteArray());
	msg.recipient_P = QByteArray::fromHex(obj["recipient_P"].toByteArray());
	msg.RNS = obj["RNS"].toInt();
	msg.kvit_rns = obj["kvit_rns"].toInt();
	msg.kvit_rns = obj["kvit_rns"].toInt();
	msg.virtual_chnl = obj["virtual_chnl"].toInt();
	msg.msg_type = obj["msg_type"].toInt();
	msg.arr_msg = obj["descr"].toString();
	msg.data = instr::listToArr(obj["words"].toList());
	msg.header_1 = instr::listToArr(obj["header1"].toList());
	msg.header_2 = instr::listToArr(obj["header2"].toList());
	msg.checksum = instr::listToArr(obj["checksum"].toList());

	int i = 0;
	for (auto& _word : msg.data)
	{
		if (i > 0)
		{
			/*if (!(i % 2))
			msg.words += " ";*/

			if (!(i % 8))
				msg.words += "\n";
			else
			{
				if (!(i % 4))
					msg.words += " ";
				msg.words += " ";
			}
		}
		msg.words += QString("%1").arg((unsigned char)_word, 2, 16, QChar('0')).toUpper();
		i++;
	}
	if (useBV)
	{

		std::vector<MsgFromBVDB>::iterator bv_itr = std::find_if(bv_vector.begin(), bv_vector.end(), [msg](MsgFromBVDB bv_msg)
		{return bv_msg.time_stamp <= (msg.dt/1000); });

		if (bv_itr == bv_vector.end())
		{
			msg.bv = 0;
			//msg.utc = 0;
			//msg.bv_dev = 0;
		}
		else
		{
			msg.bv = bv_itr->bv;
			/*msg.utc = bv_itr->utc;
			if (bv_itr == (bv_vector.end()-1))
				msg.bv_dev = 0;
			else
			{
				std::vector<MsgFromBVDB>::iterator prev_bv = bv_itr + 1;
				msg.bv_dev = bv_itr->time_stamp - prev_bv->time_stamp;
			}*/
		}
	}
	return QVariant::fromValue(msg);
}

void MongoEFTSDBInterface_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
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

QString MongoEFTSDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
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
        if (queryList->at(i).contains("sender_O"))
			stackQuery += QString(R"({"sender_O":{"$eq":"%1"}},)").arg(queryList->at(i)["sender_O"].toString());

        if (queryList->at(i).contains("recipient_P"))
			stackQuery += QString(R"({"recipient_P":{"$eq":"%1"}},)").arg(queryList->at(i)["recipient_P"].toString());

		if (queryList->at(i).contains("RNS"))
			stackQuery += QString(R"({"RNS":{"$eq":%1}},)").arg(queryList->at(i)["RNS"].toString());

		if (queryList->at(i).contains("kvit_rns"))
			stackQuery += QString(R"({"kvit_rns":{"$eq":%1}},)").arg(queryList->at(i)["kvit_rns"].toString());

		if (queryList->at(i).contains("virtual_chnl"))
			stackQuery += QString(R"({"virtual_chnl":{"$eq":%1}},)").arg(queryList->at(i)["virtual_chnl"].toString());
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
		if (queryList->at(i).contains("descr"))
			stackQuery += QString(R"({"$text": {"$search" : "%1"}},)").arg(queryList->at(i)["descr"].toString());

		if (queryList->at(i).contains("filter"))
		{
			//"{$or:[{$and:[{addr:{$eq:4}},{saddr:{$eq:4}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]},{$and:[{addr:{$eq:4}},{saddr:{$eq:3}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]}]}";
			QStringList sd_list = queryList->at(i)["filter"].toString().split(" ");
			for (int i = 0; i < sd_list.size(); ++i)
			{
				if (sd_list.at(i).size() == 5 || sd_list.at(i).size() == 7 || sd_list.at(i).size() == 8)	//02m0F - младшая тетрада первого байта равна 2 || 3:02m0F - младшая тетрада третьего байта равна 2
				{
					QStringList tmp_sd_list;
					QStringList tmp_cur_byte_list;
					int nWord = -1;
					QString cur_byte_mask = "";
					QString tmp_str = sd_list.at(i);
					if (tmp_str.contains(":"))
					{
						tmp_cur_byte_list = tmp_str.split(":");
						nWord += tmp_cur_byte_list[0].toInt();
						cur_byte_mask = tmp_cur_byte_list[1];
					}

					if ((cur_byte_mask.contains("m") && !cur_byte_mask.contains("-"))
						|| (sd_list.at(i).contains("m") && !sd_list.at(i).contains("-"))
						)
					{
						if (cur_byte_mask != "")
							tmp_sd_list = cur_byte_mask.split("m");
						else
							tmp_sd_list = sd_list.at(i).split("m");

						uint etalon = strToHexOneWord(tmp_sd_list.at(0));
						uint maska = strToHexOneWord(tmp_sd_list.at(1));
						uint one_mask = etalon & maska;
						uint null_mask = (~etalon) & maska;
						uint res = etalon & maska;
						if (one_mask != 0)
							stackQuery += QString(R"({"words.%1" : {"$bitsAllSet" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(one_mask);
						if (null_mask != 0)
							stackQuery += QString(R"({"words.%1" : {"$bitsAllClear" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(null_mask);
						//stackQuery += QString("{\"$expr\": {\"$eq\":[ {\"$multiply\":[\"words.%1\", \"NumberDecimal\"(\"%2\")] },\"NumberDecimal\"(\"%3\")]}},").arg(QString::number(i)).arg(QString::number(maska)).arg(QString::number(res));

						//{"$expr": {"$eq":[{"$multiply":[{"$arrayElemAt":["$words", 0]}, NumberDecimal("1")] }, NumberDecimal("1")]}}
					}
				}

				/* if (sd_list.at(i).size() == 5)	//!8000
				{
				QString tmp_str = sd_list.at(i);
				tmp_str.remove(0, 1);
				stackQuery += QString(R"({"words.%1" : {"$ne" : %2}},)").arg(i+1).arg(strToHexOneWord(tmp_str));
				}*/

				if (sd_list.at(i).size() == 5 || sd_list.at(i).size() == 7 || sd_list.at(i).size() == 8)	// 11-17 34 || 1:01-07 || 10:01-07
				{
					if (sd_list.at(i).contains("-") && !sd_list.at(i).contains("m"))
					{
						QStringList tmp_sd_list;
						QStringList tmp_cur_byte_list;
						int nWord = -1;
						QString cur_byte_diapozon = "";
						QString tmp_str = sd_list.at(i);
						if (tmp_str.contains(":"))
						{
							tmp_cur_byte_list = tmp_str.split(":");
							nWord += tmp_cur_byte_list[0].toInt();
							cur_byte_diapozon = tmp_cur_byte_list[1];
						}

						if (cur_byte_diapozon != "")
							tmp_sd_list = cur_byte_diapozon.split("-");
						else
							tmp_sd_list = sd_list.at(i).split("-");

						stackQuery += QString(R"({"words.%1" : {"$gte" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(strToHexOneWord(tmp_sd_list[0]));
						stackQuery += QString(R"({"words.%1" : {"$lte" : %2}},)").arg(nWord == -1 ? i : nWord - 1).arg(strToHexOneWord(tmp_sd_list[1]));
					}
				}

				if (sd_list.at(i).size() == 4 || sd_list.at(i).size() == 5)	// 1:FF || 10:FF
				{
					QString tmp_str = sd_list.at(i);
					if (!tmp_str.contains("m") && tmp_str.contains(":"))
					{
						QStringList tmp_list = tmp_str.split(":");
						stackQuery += QString(R"({"words.%1" : {"$eq" : %2}},)").arg(tmp_list[0].toInt() - 1).arg(strToHexOneWord(tmp_list[1]));
					}
				}

				if (sd_list.at(i).size() == 2)	// 
				{
					if (sd_list.at(i) == "xx")	// >= 0
						stackQuery += QString(R"({"words.%1" : {"$gte" : %2}},)").arg(i).arg(strToHexOneWord("0"));
					else // == FF
						stackQuery += QString(R"({"words.%1" : {"$eq" : %2}},)").arg(i).arg(strToHexOneWord(sd_list.at(i)));
				}
			}
		}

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

bool MongoEFTSDBInterface_v3::tryConnect(QString col_name, QString db_ip, bool create)
{
	bool res = MongoViewerDBController_v3::tryConnect(col_name, db_ip, create);
	if (res)
	{
		QStringList ind_list = getIndexesList();
		bool contains_msg_ind = false;
		for (auto& _ind : ind_list)
		{
			if (_ind.contains("descr"))
				contains_msg_ind = true;
			qDebug() << _ind;
		}

		if (!contains_msg_ind)
		{
			createIndex(bsoncxx::from_json("{\"descr\":\"text\"}"));
			qDebug() << "created msg index";
		}
	}
	return res;
}

QString MongoEFTSDBInterface_v3::strToHex(QString pole_name, QString pole_data)
{
	QString res_str;
	QString tmp = pole_data;
	int q = tmp.size();
	while (tmp.size() % 4)
		tmp += "0";
	res_str += QString("{%1:").arg(pole_name);
	for (int pos = 0; pos < tmp.size(); pos += 4)
	{
		QStringRef str(&tmp, pos, 4);
		bool ok = false;
		uint hex = str.toUInt(&ok, 16);
		res_str += QString("%1,").arg(QString::number(hex));
	}
	res_str.remove(res_str.size() - 1, 1); //удалить последнюю запятую
	res_str += QString("},");
	return res_str;
}

uint MongoEFTSDBInterface_v3::strToHexOneWord(QString str)
{
	//QStringRef tmp_str(&str, 0, 4);
	bool ok = false;
	int hex = str.toUInt(&ok, 16);

	if (hex > 127)
		//hex = (((hex << 1) & 0xFF) >> 1) - 128;
		hex = (hex & 0x7F) - 128;

	return hex;
}
