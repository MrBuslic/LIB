#include "MongoProtocolDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoProtocolDBController::mon_db_name = "protocol_db";

MongoProtocolDBInterface::MongoProtocolDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoViewerDBController(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoProtocolDBController::MongoProtocolDBController(QObject* parent)
: ProtocolDBController(MongoController::read_delay)
{
	ProtocolBDInterface = std::shared_ptr<MongoProtocolDBInterface>(new MongoProtocolDBInterface(QCoreApplication::applicationDirPath() + "/protocoldb_set.conf", MongoProtocolDBController::mon_db_name, "Протокол", parent));
	BDInterface = std::dynamic_pointer_cast<CommonDBInterface>(ProtocolBDInterface);

	connect(ProtocolBDInterface.get(), &MongoCommonDBController::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(ProtocolBDInterface.get(), &MongoCommonDBController::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(ProtocolBDInterface.get(), &MongoCommonDBController::synchronizeFinished, this, &CommonDBController::synchronizeFinished);
	connect(ProtocolBDInterface.get(), &MongoController::error, this, &CommonDBController::error);
}

MongoProtocolDBController::~MongoProtocolDBController()
{

}

QVariant MongoProtocolDBInterface::convertObjToMsg(const mongo::BSONObj& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromProtocolDB msg;
	MsgFromBVDB msg_BV;
	msg.dt = obj.getField("dt").numberLong();
	msg.msg = obj.getStringField("msg");

	if (useBV)
	{

		QTime testTime3;
		testTime3.start();
		msg_BV = BVController->getBVbyDT(msg.dt);
		//qDebug("Time to bv_query: %d ms", testTime3.elapsed());
		msg.bv = msg_BV.bv;
	}

	return QVariant::fromValue(msg);
}

QString MongoProtocolDBInterface::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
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
			//tmp_time *= 1000;
			stackQuery += QString("{dt:{$gte: %1}},").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("MSK2"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK2"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			//tmp_time *= 1000;
			stackQuery += QString("{dt:{$lte: %1}},").arg(QString::number(tmp_time));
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
	qDebug(query.toStdString().c_str());
	return query;
}


bool MongoProtocolDBInterface::insertProtocolData(QString _msg, qint64 dt)
{
	mongo::BSONObjBuilder builder;
	builder << "dt" << ((dt==0) ? ((long long)(QDateTime::currentMSecsSinceEpoch())) : dt) << "msg" << _msg.toStdString();

	return insertData(builder.obj());
}


bool MongoProtocolDBInterface::insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list)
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
				std::bind(&MongoProtocolDBInterface::convertToObj, this, std::placeholders::_1));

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

mongo::BSONObj MongoProtocolDBInterface::convertToObj(const MsgFromProtocolDB& msg) const
{
	mongo::BSONObjBuilder builder;
	builder << "dt" << (long long)msg.dt
		<< "msg" << msg.msg.toStdString();

	return builder.obj();
}


bool MongoProtocolDBController::insertProtocolData(QString _msg, qint64 dt)
{
	return ProtocolBDInterface->insertProtocolData(_msg, dt);
}

bool MongoProtocolDBController::insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list)
{
	return ProtocolBDInterface->insertProtocolDataArr(msg_list);
}