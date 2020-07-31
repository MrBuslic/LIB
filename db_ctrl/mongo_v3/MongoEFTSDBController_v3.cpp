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
			stackQuery += QString("{\"dt\":{\"$gte\": %1}},").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("MSK2"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK2"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			stackQuery += QString("{\"dt\":{\"$lte\": %1}},").arg(QString::number(tmp_time));
		}
      /*  if (queryList->at(i).contains("AO"))
		{
            int tmp_addr = queryList->at(i)["AO"].toInt();
			if (tmp_addr < 0)
                stackQuery += QString("{\"addr_O\":{\"$ne\":%1}},").arg(-tmp_addr);
			else
                stackQuery += QString("{\"addr_O\":{\"$eq\":%1}},").arg(tmp_addr);
		}
        if (queryList->at(i).contains("AP"))
        {
            int tmp_addr = queryList->at(i)["AP"].toInt();
            if (tmp_addr < 0)
                stackQuery += QString("{\"addr_P\":{\"$ne\":%1}},").arg(-tmp_addr);
            else
                stackQuery += QString("{\"addr_P\":{\"$eq\":%1}},").arg(tmp_addr);
        }*/

		if (queryList->at(i).contains("RNS"))
		{
			stackQuery += QString("{\"RNS\":{\"$eq\":%1}},").arg(queryList->at(i)["RNS"].toInt());
		}

		bool tmp_trakt = true;
		if (queryList->at(i)["num_Tract"].toBool())
			stackQuery += QString("{\"num_Tract\":{\"$eq\": true}},");


       /* if (queryList->at(i).contains("MKO"))
		{
            stackQuery += QString("{\"num_MKO\":{\"$eq\":%1}},").arg(queryList->at(i)["MKO"].toInt());
		}*/
		if (queryList->at(i).contains("descr"))
			stackQuery += QString("{\"$text\": {\"$search\" : \"\\\"%1\\\"\"}},").arg(queryList->at(i)["descr"].toString());

        if (queryList->at(i).contains("filter"))
		{
			//"{$or:[{$and:[{addr:{$eq:4}},{saddr:{$eq:4}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]},{$and:[{addr:{$eq:4}},{saddr:{$eq:3}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]}]}";
            QStringList sd_list = queryList->at(i)["filter"].toString().split(" ");
            for (int i = 0; i < sd_list.size(); ++i)
            {
                if (sd_list.at(i).size() == 5)	//8000mFF00
                {
                    QStringList tmp_sd_list = sd_list.at(i).split("m");
                    uint etalon = strToHexOneWord(tmp_sd_list.at(0));
                    uint maska = strToHexOneWord(tmp_sd_list.at(1));
                    uint one_mask = etalon & maska;
                    uint null_mask = (~etalon) & maska;
                    uint res = etalon & maska;
                    if (one_mask != 0)
                        stackQuery += QString("{\"words.%1\" : {\"$bitsAllSet\" : %2}},").arg(i).arg(one_mask);
                    if (null_mask != 0)
                        stackQuery += QString("{\"words.%1\" : {\"$bitsAllClear\" : %2}},").arg(i).arg(null_mask);
                    //stackQuery += QString("{\"$expr\": {\"$eq\":[ {\"$multiply\":[\"words.%1\", \"NumberDecimal\"(\"%2\")] },\"NumberDecimal\"(\"%3\")]}},").arg(QString::number(i)).arg(QString::number(maska)).arg(QString::number(res));

                    //{"$expr": {"$eq":[{"$multiply":[{"$arrayElemAt":["$words", 0]}, NumberDecimal("1")] }, NumberDecimal("1")]}}
                }

                if (sd_list.at(i).size() == 3)	//!8000
                {
                    QString tmp_str = sd_list.at(i);
                    tmp_str.remove(0, 1);
                    stackQuery += QString("{\"words.%1\" : {\"$ne\" : %2}},").arg(i).arg(strToHexOneWord(tmp_str));
                }

                if (sd_list.at(i).size() == 2)	//
                {
                    if (sd_list.at(i) != "xx")	//8000
                    {
                        stackQuery += QString("{\"words.%1\" : {\"$eq\" : %2}},").arg(i).arg(strToHexOneWord(sd_list.at(i)));
                    }
                }

            }
			
		}

		if (queryList->at(i).contains("fullquery"))
			stackQuery += queryList->at(i)["fullquery"].toString()+",";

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
	uint hex = str.toUInt(&ok, 16);
	return hex;
}
