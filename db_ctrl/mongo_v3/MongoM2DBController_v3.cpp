#include "MongoM2DBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::sub_document;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoM2DBController_v3::mon_db_name = "m2_db";

MongoM2DBInterface_v3::MongoM2DBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoViewerDBController_v3(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoM2DBController_v3::MongoM2DBController_v3(QObject* parent)
: M2DBController(MongoController_v3::read_delay)
{
	M2DBInterface = std::shared_ptr<MongoM2DBInterface_v3>(new MongoM2DBInterface_v3(QCoreApplication::applicationDirPath() + "/iksadb_set.conf", MongoM2DBController_v3::mon_db_name, "Журнал М2", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(M2DBInterface);

	connect(M2DBInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(M2DBInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(M2DBInterface.get(), &MongoCommonDBController_v3::synchronizeFinished, this, &CommonDBController::synchronizeFinished);
	connect(M2DBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

bool MongoM2DBController_v3::insertM2Data(std::vector<MsgFromM2DB>& msg_list)
{
	return M2DBInterface->insertM2Data(msg_list);
}

void MongoM2DBController_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
    M2DBInterface->readBlockData(_start_pos, _block_size, queryList, needCount, rezh);
}

bool MongoM2DBInterface_v3::insertM2Data(std::vector<MsgFromM2DB>& msg_list)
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
		/*
		while (end_itr != msg_list.end())
		{
			auto date_time = QDateTime::currentMSecsSinceEpoch();
			qsrand(start_itr->addr_O + time(NULL));
			auto rand_part = rand();
			QByteArray tmp_id_array;
			QByteArray tmp_time_array;
			QByteArray tmp_random_array;
			tmp_random_array.resize(4);
			tmp_time_array.resize(8);
			tmp_time_array.setNum(date_time, 16);
			tmp_random_array.setNum(rand_part, 16);
			tmp_id_array.append(tmp_time_array);
			tmp_id_array.append(tmp_random_array);
			start_itr->_id.clear();
			start_itr->_id.push_back(tmp_id_array);
			end_itr++;
		}

		end_itr = start_itr;
		*/
		while (end_itr != msg_list.end())
		{
			size = ((cur_ind += max_gr_insert)  < n) ? max_gr_insert
				: (n - cur_ind + max_gr_insert);
			end_itr = std::next(start_itr, size);
			if (vect.size() != size)
				vect.resize(size);

			std::transform(start_itr, end_itr, vect.begin(),
				std::bind(&MongoM2DBInterface_v3::convertToObj, this, std::placeholders::_1));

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

bsoncxx::document::view_or_value MongoM2DBInterface_v3::convertToObj(const MsgFromM2DB& msg) const
{
	bsoncxx::builder::basic::document doc{};
	//doc.append(kvp("_id", msg._id));
	//doc.append(kvp("_id", (bsoncxx::oid(msg._id.toLocal8Bit().data(), msg._id.size()))));
	//doc.append(kvp("_id", (bsoncxx::oid(msg._id.toLocal8Bit().data(), msg._id.size()))));
	doc.append(kvp("_id", msg._id.toStdString()));
	doc.append(kvp("value", bsoncxx::types::b_code(R"(function(seqName) {
		var seqDoc = db.inc_id.findAndModify({
		query: { _id: seqName },
			   update : { $inc: { num_MKO: 1}},
						new : true
		});
		return seqDoc.num_MKO
	})")));
	/*
	doc.append(kvp("value", [](sub_document sub_doc) {
		sub_doc.append(kvp("code", R"(function(seqName) {
		var seqDoc = db.inc_func.findAndModify({
		query: { descr: seqName },
			   update : { $inc: { num_MKO: 1}},
						new : true
		});
		return seqDoc.num_MKO
	})"));
	}));
	*/
	//doc.append(kvp("_id", (bsoncxx::oid(msg._id, sizeof(msg._id)))));
	doc.append(kvp("num_MKO", msg.num_MKO));
	doc.append(kvp("inc", bsoncxx::types::b_code(msg.inc.toStdString())));
	/*
	doc.append(kvp("dt", (int64_t)msg.dt));
	doc.append(kvp("addr_O", msg.addr_O));
	doc.append(kvp("addr_P", msg.addr_P));
	const QByteArray& tmp_words = msg.data;//почему так?
	doc.append(kvp("data", [&tmp_words](sub_array child) {
			foreach(const auto& w, tmp_words)
			{
				child.append(w);
			}
		}));
	doc.append(kvp("words", msg.words.toStdString()));
	doc.append(kvp("descr", msg.descr.toStdString()));
	*/
	//auto code_part = kvp());
	//const QString& tmp_values = msg.value;
	/*
	auto js_func = QString(R"(function(seqName) {
		var seqDoc = db.inc_func.findAndModify({
		query: { descr: seqName },
			   update : { $inc: { num_MKO: 1}},
						new : true
		});
		return seqDoc.num_MKO
	})");
	doc.append(kvp("value", [](sub_document sub_doc) {
		sub_doc.append(kvp("code", js_func.toStdString()));
	}));
	*/
	
	return doc.extract();
}


MongoM2DBController_v3::~MongoM2DBController_v3()
{

}


QVariant MongoM2DBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromM2DB msg;
	MsgFromBVDB msg_BV;

	msg.dt = obj["dt"].toLongLong();
	msg.num_MKO = obj["num_MKO"].toInt();
	msg.addr_O = obj["addr_O"].toInt();
	msg.addr_P = obj["addr_P"].toInt();
	const QVariantList& _words = obj["words"].toList();
	msg.descr = obj["descr"].toString();

	int i = 0;
	msg.data.clear();
	for (auto& _word : _words)
	{
		//msg.data.push_back(fields.next().numberInt());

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
		unsigned char tmp_word = _word.toInt();
		msg.data.push_back(tmp_word);
		msg.words += QString("%1").arg(tmp_word, 2, 16, QChar('0')).toUpper();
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

void MongoM2DBInterface_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
    QMutexLocker lock(&mtx);

    rezhim = rezh;
    QString query_str = msgToQuery(queryList);

    int sort = 0;
    //foreach (QMap<QString, QVariant> var, *queryList)
    for(int i = 0; i < queryList->size(); ++i)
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

QString MongoM2DBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

        if (queryList->at(i).contains("MSK1"))
		{
			auto str = queryList->at(i)["MSK1"].toString();
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK1"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			stackQuery += QString(R"({"dt":{"$gte": %1}},)").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("MSK2"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK2"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			stackQuery += QString(R"({"dt":{"$lte": %1}},)").arg(QString::number(tmp_time));
		}
        if (queryList->at(i).contains("AO"))
		{
            int tmp_addr = queryList->at(i)["AO"].toInt();
			if (tmp_addr < 0)
                stackQuery += QString(R"({"addr_O":{"$ne":%1}},)").arg(-tmp_addr);
			else
                stackQuery += QString(R"({"addr_O":{"$eq":%1}},)").arg(tmp_addr);
		}
        if (queryList->at(i).contains("AP"))
        {
            int tmp_addr = queryList->at(i)["AP"].toInt();
            if (tmp_addr < 0)
                stackQuery += QString(R"({"addr_P":{"$ne":%1}},)").arg(-tmp_addr);
            else
                stackQuery += QString(R"({"addr_P":{"$eq":%1}},)").arg(tmp_addr);
        }

        if (queryList->at(i).contains("MKO"))
		{
            stackQuery += QString(R"({"num_MKO":{"$eq":%1}},)").arg(queryList->at(i)["MKO"].toInt());
		}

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
					
					if ( ( cur_byte_mask.contains("m") && !cur_byte_mask.contains("-"))
						|| ( sd_list.at(i).contains("m") && !sd_list.at(i).contains("-") ) 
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
			//QString tmp = queryList->at(i)->SD;
			//int q = tmp.size();
			//while (tmp.size() % 4)
			//	tmp += "0";
			//stackQuery += QString("{words:[");
			//for (int pos = 0; pos <= tmp.size() - 1; pos += 4)
			//{
			//	QStringRef str(&tmp, pos, 4);
			//	bool ok = false;
			//	uint hex = str.toUInt(&ok, 16);
			//	stackQuery += QString("%1,").arg(QString::number(hex));
			//}
			//stackQuery.remove(stackQuery.size() - 1, 1); //удалить последнюю запятую
			//stackQuery += QString("]},");
		}

		if (queryList->at(i).contains("fullquery"))
			stackQuery += queryList->at(i)["fullquery"].toString()+",";

		if (queryList->at(i).contains("descr"))
			stackQuery += QString(R"({"$text": {"$search" : "\"%1\""}},)").arg(queryList->at(i)["descr"].toString());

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
				stackQuery = QString("{\"$and\":[%1]},").arg(stackQuery);
				andQuery += stackQuery;
			}
		}

	}  // queryList->size()
	if (!andQuery.isEmpty())
	{
		andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
		query = QString("\"$or\":[%1]").arg(andQuery);
	}
	//query = "{$or:[{$and:[{addr:{$eq:4}},{saddr:{$eq:4}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]},{$and:[{addr:{$eq:4}},{saddr:{$eq:3}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]}]}";
	query = QString("{%1}").arg(query);
	//mon_th->setQueryString(query);
	qDebug(query.toStdString().c_str());
	return query;
}

bool MongoM2DBInterface_v3::tryConnect(QString col_name, QString db_ip, bool create)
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

QString MongoM2DBInterface_v3::strToHex(QString pole_name, QString pole_data)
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

int MongoM2DBInterface_v3::strToHexOneWord(QString str)
{
	//QStringRef tmp_str(&str, 0, 4);
	bool ok = false;
    int hex = str.toUInt(&ok, 16);

    if(hex > 127)
    {
        //hex = (((hex << 1) & 0xFF) >> 1) - 128;
		hex = (hex & 0x7F) - 128;
    }


	return hex;
}
