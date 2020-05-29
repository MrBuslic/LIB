#include "MongoOKSDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoOKSDBController_v3::oks_db_name = "oks_db";

MongoOKSDBInterface_v3::MongoOKSDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController_v3(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoOKSDBController_v3::MongoOKSDBController_v3(QObject* parent)
: OKSDBController(MongoController_v3::read_delay)
{
	OKSDBInterface = std::shared_ptr<MongoOKSDBInterface_v3>(new MongoOKSDBInterface_v3(QCoreApplication::applicationDirPath() + "/oksdb_set.conf", MongoOKSDBController_v3::oks_db_name, "ОКи", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(OKSDBInterface);

	connect(OKSDBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

MongoOKSDBController_v3::~MongoOKSDBController_v3()
{

}

QVariant MongoOKSDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{

	MsgFromOKSDB msg;
	MsgFromBVDB msg_BV;

	//msg.dt = obj["dt"].toLongLong();
	//msg.msg = obj["msg"].toString();


	return QVariant::fromValue(msg);
}

QString MongoOKSDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	//for (int i = 0; i < queryList->size(); i++)
	//{
	//	stackQuery.clear();

	//	if (queryList->at(i).contains("MSK1"))
	//	{
	//		qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK1"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
	//		//tmp_time *= 1000;
	//		stackQuery += QString("{\"dt\":{\"$gte\": %1}},").arg(QString::number(tmp_time));
	//	}
	//	if (queryList->at(i).contains("MSK2"))
	//	{
	//		qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK2"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
	//		//tmp_time *= 1000;
	//		stackQuery += QString("{\"dt\":{\"$lte\": %1}},").arg(QString::number(tmp_time));
	//	}

	//	if (queryList->at(i).contains("fullquery"))
	//		stackQuery += queryList->at(i)["fullquery"].toString() + ",";

	//	if (queryList->at(i).contains("MSG"))
	//		stackQuery += QString("{\"$text\": {\"$search\" : \"\\\"%1\\\"\"}},").arg(queryList->at(i)["MSG"].toString());


	//	QString last_id = getLastId();

	//	switch (rezhim)
	//	{
	//	case 1:
	//		if (last_id.isEmpty())
	//			last_id = "ObjectId(\"000000000000000000000000\")";
	//		stackQuery += QString("{\"_id\":{\"$gt\": {\"$oid\" : \"%1\"}}}").arg(last_id);
	//		stackQuery = QString("{\"$and\":[%1]},").arg(stackQuery);
	//		andQuery += stackQuery;
	//		break;
	//	case 2:
	//		// Замедляет работу
	//		//if (last_id.isEmpty())
	//		//	last_id = "ObjectId(\"FFFFFFFFFFFFFFFFFFFFFFFF\")";
	//		//stackQuery += QString("{_id:{$lt:%1}}").arg(last_id);
	//		//stackQuery = QString("{$and:[%1]},").arg(stackQuery);
	//		//andQuery += stackQuery;
	//		break;
	//	default:
	//		if (!stackQuery.isEmpty())
	//		{
	//			stackQuery.remove(stackQuery.size() - 1, 1); //удалить последнюю запятую
	//			stackQuery = QString("{\"$and\":[%1]},").arg(stackQuery);
	//			andQuery += stackQuery;
	//		}
	//	}

	//}
	//if (!andQuery.isEmpty())
	//{
	//	andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
	//	query = QString("\"$or\":[%1]").arg(andQuery);
	//}
	//query = QString("{%1}").arg(query);
	//qDebug(query.toStdString().c_str());
	return query;
}


bool MongoOKSDBInterface_v3::insertOK(const MsgFromOKSDB& msg)
{
	return insertData(convertToObj(msg));
}


bool MongoOKSDBInterface_v3::insertOKList(const std::vector<MsgFromOKSDB>& msg_list)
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
				std::bind(&MongoOKSDBInterface_v3::convertToObj, this, std::placeholders::_1));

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

bsoncxx::document::view_or_value MongoOKSDBInterface_v3::convertToObj(const MsgFromOKSDB& msg) const
{
	bsoncxx::document::value obj = make_document(
		kvp("id", msg.id),
		kvp("name", msg.name.toStdString())
		//////
	);

	return std::move(obj);
}


bool MongoOKSDBController_v3::insertOKList(const std::vector<MsgFromOKSDB>& msg_list)
{
	return OKSDBInterface->insertOKList(msg_list);
}

bool MongoOKSDBController_v3::insertOK(const MsgFromOKSDB& msg)
{
	return OKSDBInterface->insertOK(msg);
}

std::vector<MsgFromOKSDB> MongoOKSDBController_v3::getOKSforSaddr(int addr, int saddr)
{
	return OKSDBInterface->getOKSforSaddr(addr, saddr);
}