#include "MongoUserActionsDBCtrl.h"
#include <QDateTime>
#include <QCoreApplication>

const QString MongoUserActionsDBCtrl::user_actions_db_name = "user_actions";

MongoUserActionsDBCtrl::MongoUserActionsDBCtrl(QObject* parent)
	: UserActionsDBController(read_delay), MongoController(QCoreApplication::applicationDirPath() + "/useractionsdb_set.conf", parent)
{
	//connect(&timer, &QTimer::timeout, this, &MongoUserActionsDBCtrl::readDataFromDB);
}


bool MongoUserActionsDBCtrl::tryConnect()
{
	bool res = connectToDB(user_actions_db_name);
	if (res)
		res &= setCurrentCollection("actions");

	return res;
}

bool MongoUserActionsDBCtrl::insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt)
{
	mongo::BSONObjBuilder builder;
	if (dt)
		builder.append("dt", dt);
	else
		builder.append("dt", (long long)(QDateTime::currentMSecsSinceEpoch()));
	builder.append("action_code", (int)action_code);
	builder.append("user_id", user_id);
	builder.append("data", data.toStdString());
	
	return insertData(builder.obj());
}

ScriptInfo MongoUserActionsDBCtrl::getScriptInfo(QString script_name)
{
	ScriptInfo tmp_info(script_name);

	mongo::BSONObj tmp_ret;
	//запрос коммита
	//getNRecords(tmp_ret, 0, 1, QString("{$query{{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}},{$orderby:{dt:-1}}}").arg(SCRIPT_COMMIT).arg(script_name));
	getNRecordsSort(tmp_ret, 0, 1, QString("{$and:[{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}]}").arg(SCRIPT_COMMIT).arg(script_name), -1);
	//getNRecords(tmp_ret, 0, 1, QString("{$query{$and:[{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}]},{$orderby:{dt:-1}}").arg(SCRIPT_COMMIT).arg(script_name));
	tmp_info.commit_update = ItemUpdate(tmp_ret.getIntField("user_id"), QDateTime::fromMSecsSinceEpoch(tmp_ret.getField("dt").numberLong()));
	//запрос запуска
	//getNRecords(tmp_ret, 0, 1, QString("{$query{$and:[{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}]},{$orderby:{dt:-1}}").arg(SCRIPT_RUN).arg(script_name));
	getNRecordsSort(tmp_ret, 0, 1, QString("{$and:[{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}]}").arg(SCRIPT_RUN).arg(script_name), -1);
	tmp_info.last_launch = ItemUpdate(tmp_ret.getIntField("user_id"), QDateTime::fromMSecsSinceEpoch(tmp_ret.getField("dt").numberLong()));

	return tmp_info;
}

QList<ScriptInfo> MongoUserActionsDBCtrl::getRecentProcesses()
{
	std::vector<mongo::BSONObj> ret_vect;
	QList<ScriptInfo> tmp_ret;
	getAggregateRecords(ret_vect, QStringList() << QString("{$match:{action_code:%1}}").arg(SCRIPT_RUN) << "{$sort:{dt:-1}}" << "{$group:{_id:\"$data\", last_user_id:{$first:\"$user_id\"}, last_dt:{$first:\"$dt\"}}}");
	for (int i = 0; i < ret_vect.size(); i++)
	{
		ScriptInfo tmp_info(ret_vect[i].getStringField("_id"));
		tmp_info.last_launch = ItemUpdate(ret_vect[i].getIntField("last_user_id"), QDateTime::fromMSecsSinceEpoch(ret_vect[i].getField("last_dt").numberLong()));
		tmp_ret << tmp_info;
	}
	return tmp_ret;
}

//
//MongoMainSrvDBReader::MongoMainSrvDBReader(QObject* parent)
//: settings(QCoreApplication::applicationDirPath() + "/main_srv_db_set.conf", QSettings::IniFormat)
//{
//	QObject::connect(&timer, &QTimer::timeout, this, &MongoMainSrvDBReader::readDataFromDB);
//}
//
//bool MongoMainSrvDBReader::tryConnect()
//{
//	if (connectToDB(MongoMainSrvDBCtrl::main_srv_db_name))
//	{
//		std::list<std::string> col_list;
//		getCurCollectionsNames(col_list);
//		if (col_list.empty())
//			return false;
//
//		QString col_name = QString::fromStdString(col_list.back());
//		bool res = setCurrentCollection(col_name);
//
//		setStartPosition(col_name);
//
//		return res;
//	}
//
//	return false;
//}
//
//void MongoMainSrvDBReader::readDataFromDB()
//{
//	try
//	{
//		std::vector<mongo::BSONObj> ret_vect;
//		getNewRecords(ret_vect);
//		if (ret_vect.empty())
//			return;
//
//		std::list<MsgFromMainSrvDB> msg_list;
//		std::transform(ret_vect.begin(), ret_vect.end(), std::back_inserter(msg_list),
//			std::bind(&MongoMainSrvDBReader::convertObjToMsg, this, std::placeholders::_1));
//
//		process(msg_list);
//
//		saveLastData();
//	}
//	catch (std::exception& e)
//	{
//		emit error(e.what());
//	}
//}
//
//void MongoMainSrvDBReader::startRead()
//{
//	timer.start(read_delay);
//}
//
//void MongoMainSrvDBReader::stopRead()
//{
//	timer.stop();
//}
//
//void MongoMainSrvDBReader::saveLastData()
//{
//	settings.setValue(last_id_key, lastReadID());
//	settings.sync();
//}
//
//void MongoMainSrvDBReader::setStartPosition(const QString& col_name)
//{
//	if (col_name == settings.value(col_name_key).toString())
//		setLastID(settings.value(last_id_key).toString());
//
//	///Сохраняем имя коллекции(таблицы) с которой работаем(нужно если упадет)
//	settings.setValue(col_name_key, col_name);
//	settings.sync();
//
//}
//
//MsgFromMainSrvDB MongoMainSrvDBReader::convertObjToMsg(const mongo::BSONObj& obj)
//{
//	MsgFromMainSrvDB msg;
//	msg.dt = obj.getField("dt").numberLong();
//	msg.tm_code = obj.getIntField("tm_code");
//	msg.value = obj.getField("value").Double();
//	return msg;
//}