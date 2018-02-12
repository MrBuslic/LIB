#include "MongoMonitorDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoMonitorDBController::mon_db_name = "mon_db";


//QMutex MongoMonitorDBController::conn_mtx;


bool MongoMonitorDBController::insertMKOData(const SEQ_Handler::MSGLIST& msg_list)
{
	bool res = false;

	try
	{
		if (!isConnected())
			return res;

		const int n = msg_list.size();
		auto start_itr = msg_list.begin(), end_itr = msg_list.begin();
		std::vector<mongo::BSONObj> vect;
		int size = 0, cur_ind = 0;
		while (end_itr != msg_list.end())
		{
			size = ((cur_ind += max_gr_insert)  < n) ? max_gr_insert
				: (n - cur_ind + max_gr_insert);
			end_itr = std::next(start_itr, size);
			if (vect.size() != size)
				vect.resize(size);

			std::transform(start_itr, end_itr, vect.begin(),
				std::bind(&MongoMonitorDBController::convertToObj, this, std::placeholders::_1));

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

mongo::BSONObj MongoMonitorDBController::convertToObj(const OMNI_msg& msg) const
{
	mongo::BSONObjBuilder builder;
	builder << "dt" << (long long)msg.raw_time_stamp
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
	mongo::BSONArrayBuilder arr_builder;
	foreach(const QVariant w, msg.words)
		//out_stream << static_cast<unsigned short>(w.toUInt());
		arr_builder.append(w.toUInt());
	builder.appendArray("words", arr_builder.obj());

	return builder.obj();
}


MongoMonitorDBController::MongoMonitorDBController(QObject* parent)
: MonitorDBController(read_delay), MongoCommonDBController(QCoreApplication::applicationDirPath() + "/mkodb_set.conf", MongoMonitorDBController::mon_db_name, 0), max_gr_insert(100)
{
	connect(&timer, &QTimer::timeout, this, &MongoMonitorDBController::readDataFromDB);
}

MongoMonitorDBController::~MongoMonitorDBController()
{
	BVController.reset();
}

bool MongoMonitorDBController::tryConnect(QString col_name, QString bd_ip)
{
	QMutexLocker lock(&conn_mtx);
	bool res = false;
	emit chnageProgressMsg(10, "Подключаюсь к БД МКО");
	if (connectToDB(MongoMonitorDBController::mon_db_name, bd_ip/*, "10.44.4.112"*/))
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
		if (BVController->tryConnect(col_name, bd_ip))
		{
			emit chnageProgressMsg(0, "Завершено");
			return res;
		}
	}
	if (!res)
		emit chnageProgressMsg(0, "Ошибка подключения к БД МКО");
	else
		emit chnageProgressMsg(0, "Ошибка подключения к БД БВ");
	return false;
}


void MongoMonitorDBController::readDataFromDB()
{
	try
	{
		std::vector<mongo::BSONObj> ret_vect;
		getNewRecords(ret_vect);
		if (ret_vect.empty())
			return;

		std::list<MsgFromMonitorDB> msg_list;
		std::transform(ret_vect.begin(), ret_vect.end(), std::back_inserter(msg_list),
			std::bind(&MongoMonitorDBController::convertObjToMsg, this, std::placeholders::_1));

		process(msg_list);

		saveLastData();
	}
	catch (std::exception& e)
	{
		emit error(e.what());
	}
}

std::vector<MsgFromMonitorDB> MongoMonitorDBController::getDataBlock()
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

MsgFromMonitorDB MongoMonitorDBController::convertObjToMsg(const mongo::BSONObj& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromMonitorDB msg;
	MsgFromBVDB msg_BV;
	msg.dt = obj.getField("dt").numberLong();
	msg.addr = obj.getIntField("addr");
	msg.saddr = obj.getIntField("saddr");
	msg.chan = obj.getIntField("chan");
	msg.nWords = obj.getIntField("nWords");
	msg.cwd = obj.getIntField("cwd");
	msg.receive = obj.getBoolField("receive");
	msg.swd = obj.getIntField("swd");
	msg.reserveBus = obj.getBoolField("reserveBus");

	int i = 0;
	msg.data.clear();
	mongo::BSONObjIterator fields(obj.getObjectField("words"));
	while (fields.more()) 
	{
		//msg.data.push_back(fields.next().numberInt());
	
		if (i > 0)
		{
			/*if (!(i % 2))
				msg.words += " ";*/

			if (!(i % 12))
				msg.words += "\n";
			else 
				msg.words += " ";
		}
		unsigned short tmp_word = fields.next().numberInt();
		msg.data.push_back(tmp_word);
		msg.words += QString("%1").arg(tmp_word, 4, 16, QChar('0')).toUpper();
		i++;
	}

	if (useBV)
	{

		QTime testTime3;
		testTime3.start();
		msg_BV = BVController->getBVbyDT(msg.dt);
		//qDebug("Time to bv_query: %d ms", testTime3.elapsed());
		msg.bv = msg_BV.bv;
		msg.utc = msg_BV.utc;
	}
	QVariant tmp_var = QVariant::fromValue(msg);
	return msg;
}

QString MongoMonitorDBController::msgToQuery(QList<queryStruct*> *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

		if ((!queryList->at(i)->BT1.isEmpty()) || (!queryList->at(i)->BT2.isEmpty()) || (!queryList->at(i)->UTC1.isEmpty()) || (!queryList->at(i)->UTC2.isEmpty()))
		{
			QString bv_query = "";

			if (!queryList->at(i)->BT1.isEmpty() || !queryList->at(i)->BT2.isEmpty())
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

					//QString dt = dtList.at(dtList.size() - 1);
					//stackQuery += QString("{dt:{$lt: %1}},").arg(dt);
				}
				else
				{
					stackQuery += QString("{dt:{$eq: 0}},"); // Ломаю поиск, если БВ не нашёлся
				}

			}

			if (!queryList->at(i)->UTC1.isEmpty())
			{
				qint64 tmp_time = QDateTime::fromString(queryList->at(i)->UTC1, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
				tmp_time *= 1000;
				bv_query = QString("{utc:{$gte:%1}}").arg(QString::number(tmp_time));
				QStringList dtList = BVController->getDTbyBV(bv_query);
				if (!dtList.isEmpty())
				{

					QString dt = dtList.at(0);
					stackQuery += QString("{dt:{$gte: %1}},").arg(dt);
				}
				else
				{
					stackQuery += QString("{dt:{$eq: 0}},"); // Ломаю поиск, если БВ не нашёлся
				}
			}
			if (!queryList->at(i)->UTC2.isEmpty())
			{
				qint64 tmp_time = QDateTime::fromString(queryList->at(i)->UTC2, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
				tmp_time *= 1000;
				bv_query = QString("{utc:{$lte:%1}}").arg(QString::number(tmp_time));
				QStringList dtList = BVController->getDTbyBV(bv_query);
				if (!dtList.isEmpty())
				{

					QString dt = dtList.at(0);
					stackQuery += QString("{dt:{$lte: %1}},").arg(dt);
				}
				else
				{
					stackQuery += QString("{dt:{$eq: 0}},"); // Ломаю поиск, если БВ не нашёлся
				}
			}
		}
		if (!queryList->at(i)->MSK1.isEmpty())
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)->MSK1, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			tmp_time *= 1000;
			stackQuery += QString("{dt:{$gte: %1}},").arg(QString::number(tmp_time));
		}
		if (!queryList->at(i)->MSK2.isEmpty())
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)->MSK2, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			tmp_time *= 1000;
			stackQuery += QString("{dt:{$lte: %1}},").arg(QString::number(tmp_time));
		}
		if (!queryList->at(i)->addr.isEmpty())
		{
			stackQuery += QString("{addr:{$eq:%1}},").arg(queryList->at(i)->addr);
		}
		if (!queryList->at(i)->paddr.isEmpty())
		{
			stackQuery += QString("{saddr:{$eq:%1}},").arg(queryList->at(i)->paddr);
		}

		if (!queryList->at(i)->countSD.isEmpty())
		{
			stackQuery += QString("{nWords:{$eq:%1}},").arg(queryList->at(i)->countSD);
		}
		if (!queryList->at(i)->SD.isEmpty())
		{
			//"{$or:[{$and:[{addr:{$eq:4}},{saddr:{$eq:4}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]},{$and:[{addr:{$eq:4}},{saddr:{$eq:3}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]}]}";
			QStringList sd_list = queryList->at(i)->SD.split(" ");
			for (int i = 0; i < sd_list.size(); ++i)
			{
				if (sd_list.at(i).size() == 9)	//8000mFF00
				{
					QStringList tmp_sd_list = sd_list.at(i).split("m");
					uint etalon = strToHexOneWord(tmp_sd_list.at(0));
					uint maska = strToHexOneWord(tmp_sd_list.at(1));
					uint res = etalon & maska;
					stackQuery += QString("{$where: \"sdmask(this.words[%1], %2) == %3\"},").arg(QString::number(i)).arg(QString::number(maska)).arg(QString::number(res));
				}

				if (sd_list.at(i).size() == 5)	//!8000
				{
					QString tmp_str = sd_list.at(i);
					tmp_str.remove(0, 1);
					stackQuery += QString("{$where: \"this.words[%1] != testprint(%2)\"},").arg(QString::number(i)).arg(QString::number(strToHexOneWord(tmp_str)));
				}

				if (sd_list.at(i).size() == 4)	//
				{
					if (sd_list.at(i) != "xxxx")	//8000
					{
						stackQuery += QString("{$where: \"this.words[%1] == testprint(%2)\"},").arg(QString::number(i)).arg(QString::number(strToHexOneWord(sd_list.at(i))));
					}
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
		//if (!queryList->at(i)->OK.isEmpty())
		//{
		//	stackQuery += QString("{saddr:{$eq:%1}},").arg(queryList->at(i)->OK);
		//}
		if (!queryList->at(i)->CW.isEmpty()) 
		{
			stackQuery += strToHex("cwd", queryList->at(i)->CW);
			//stackQuery += QString("{cwd:{$eq:%1}},").arg(queryList->at(i)->CW);
		}
		if (!queryList->at(i)->AW.isEmpty())
		{
			stackQuery += strToHex("swd", queryList->at(i)->AW);
			//stackQuery += QString("{swd:{$eq:%1}},").arg(queryList->at(i)->AW);
		}
		if (!((queryList->at(i)->MMKO1) && (queryList->at(i)->MMKO2)))
		{
			if (queryList->at(i)->MMKO1)
				stackQuery += QString("{chan:{$eq: 0}},");
			if (queryList->at(i)->MMKO2)
				stackQuery += QString("{chan:{$eq: 1}},");
		}
		if (!((queryList->at(i)->LMKO1) && (queryList->at(i)->LMKO2)))
		{
			if (queryList->at(i)->LMKO1)
				stackQuery += QString("{reserveBus:{$eq: false}},");
			if (queryList->at(i)->LMKO2)
				stackQuery += QString("{reserveBus:{$eq: true}},");
		}
		if (queryList->at(i)->format3)
			stackQuery += QString("{$or:[{saddr:{$eq: 0}}, {saddr:{$eq: 31}}]},");
		if (!((queryList->at(i)->format1) && (queryList->at(i)->format2)))
		{
			if (queryList->at(i)->format1)
				stackQuery += QString("{receive:{$eq: false}},");
			if (queryList->at(i)->format2)
				stackQuery += QString("{receive:{$eq: true}},");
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

	}  // queryList->size()
	if (!andQuery.isEmpty())
	{
		andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
		query = QString("$or:[%1]").arg(andQuery);
	}
	//query = "{$or:[{$and:[{addr:{$eq:4}},{saddr:{$eq:4}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]},{$and:[{addr:{$eq:4}},{saddr:{$eq:3}},{$where: \"sdmask(this.words[0], 0xFF00) == 2560\"}]}]}";
	query = QString("{%1}").arg(query);
	//mon_th->setQueryString(query);
	qDebug(query.toStdString().c_str());
	return query;
}

QString MongoMonitorDBController::strToHex(QString pole_name, QString pole_data)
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

uint MongoMonitorDBController::strToHexOneWord(QString str)
{
	//QStringRef tmp_str(&str, 0, 4);
	bool ok = false;
	uint hex = str.toUInt(&ok, 16);
	return hex;
}
