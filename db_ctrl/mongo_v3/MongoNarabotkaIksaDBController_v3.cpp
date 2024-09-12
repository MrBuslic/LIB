#include "MongoNarabotkaIksaDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoNarabotkaIksaDBController_v3::mon_db_name = "Narabotka_iksa_db";

MongoNarabotkaIksaDBInterface_v3::MongoNarabotkaIksaDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoViewerDBController_v3(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoNarabotkaIksaDBController_v3::MongoNarabotkaIksaDBController_v3(QObject* parent)
: NarabotkaDBController(MongoController_v3::read_delay)
{
	NarabotkaIksaDBInterface = std::shared_ptr<MongoNarabotkaIksaDBInterface_v3>(new MongoNarabotkaIksaDBInterface_v3(QCoreApplication::applicationDirPath() + "/Narabotka_iksadb_set.conf", MongoNarabotkaIksaDBController_v3::mon_db_name, "БД НАРАБОТКИ ИКСА", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(NarabotkaIksaDBInterface);

	connect(NarabotkaIksaDBInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(NarabotkaIksaDBInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(NarabotkaIksaDBInterface.get(), &MongoCommonDBController_v3::synchronizeFinished, this, &CommonDBController::synchronizeFinished);
	connect(NarabotkaIksaDBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

MongoNarabotkaIksaDBController_v3::~MongoNarabotkaIksaDBController_v3()
{

}

QVariant MongoNarabotkaIksaDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	MsgFromNarabotkaDB msg;
	msg.Name_pr = obj["Name_pr"].toString();
	msg.Nomer_pr = obj["Nomer_pr"].toString();
	msg.used = obj["used"].toInt();
	msg.narabotka = obj["narabotka"].toString();


	return QVariant::fromValue(msg);
}
bool MongoNarabotkaIksaDBInterface_v3::updatePriborData(QString pribor_num, QString time_new)
{	
		QVariantMap tmp_ret;
		get1Record(tmp_ret, 0, QString("{\"Nomer_pr\":{\"$eq\":\"%1\"}}").arg(pribor_num));
		bsoncxx::document::value obj = make_document(

			kvp("Name_pr", tmp_ret["Name_pr"].toString().toStdString()),
			kvp("Nomer_pr", pribor_num.toStdString()),
			kvp("used", tmp_ret["used"].toBool()),
			kvp("narabotka", time_new.toStdString())

		);

		return updateData(obj.view(), QString("{\"Nomer_pr\":{\"$eq\":\"%1\"}}").arg(pribor_num));

	}
void MongoNarabotkaIksaDBInterface_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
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

QString MongoNarabotkaIksaDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

		if (queryList->at(i).contains("Name_pr"))
			stackQuery += QString(R"({"Name_pr":{"$eq": %1}},)").arg(queryList->at(i)["Name_pr"].toString());
		
		if (queryList->at(i).contains("Nomer_pr"))
			stackQuery += QString(R"({"Nomer_pr":{"$eq": %1}},)").arg(queryList->at(i)["Nomer_pr"].toString());
		if (queryList->at(i).contains("used"))
			stackQuery += QString(R"({"used":{"$eq": %1}},)").arg(queryList->at(i)["used"].toString());
		if (queryList->at(i).contains("narabotka"))
			stackQuery += QString(R"({"narabotka":{"$eq": %1}},)").arg(queryList->at(i)["narabotka"].toString());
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


bool MongoNarabotkaIksaDBInterface_v3::insertNarabotkaData(MsgFromNarabotkaDB _msg)
{
	bsoncxx::document::value obj = make_document(
		kvp("Name_pr",_msg.Name_pr.toStdString()),
		kvp("Nomer_pr", _msg.Nomer_pr.toStdString()),
		kvp("used", _msg.used),
		kvp("narabotka",_msg.narabotka.toStdString())
	);
	
	return insertData(obj.view());
}

void MongoNarabotkaIksaDBController_v3::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
	NarabotkaIksaDBInterface->readBlockData(_start_pos, _block_size, queryList, needCount, rezh);
}

bool MongoNarabotkaIksaDBController_v3::updatePriborData( QString pribor_num, QString time_new)
{
	return NarabotkaIksaDBInterface->updatePriborData(pribor_num, time_new);
}




bool MongoNarabotkaIksaDBController_v3::insertNarabotkaData(MsgFromNarabotkaDB _msg)
{
	return NarabotkaIksaDBInterface->insertNarabotkaData(_msg);
}

