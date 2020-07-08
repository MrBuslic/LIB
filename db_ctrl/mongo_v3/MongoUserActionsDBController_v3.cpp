#include "MongoUserActionsDBController_v3.h"
#include <QDateTime>
#include <QCoreApplication>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoUserActionsDBController_v3::user_actions_db_name = "user_actions";

MongoUserActionsDBInterface_v3::MongoUserActionsDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController_v3(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoUserActionsDBController_v3::MongoUserActionsDBController_v3(QObject* parent)
: UserActionsDBController(MongoController_v3::read_delay)
{
	UserActionsDBInterface = std::shared_ptr<MongoUserActionsDBInterface_v3>(new MongoUserActionsDBInterface_v3(QCoreApplication::applicationDirPath() + "/user_actionsdb_set.conf", MongoUserActionsDBController_v3::user_actions_db_name, "событий", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(UserActionsDBInterface);

	connect(UserActionsDBInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(UserActionsDBInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(UserActionsDBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}


QVariant MongoUserActionsDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	//FIXFIX
	return QVariant();
}

QString MongoUserActionsDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	return "FIXFIX";
}

bool MongoUserActionsDBInterface_v3::insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt)
{

	bsoncxx::document::value obj = make_document(
		kvp("dt", ((dt == 0) ? ((int64_t)(QDateTime::currentMSecsSinceEpoch())) : (int64_t)dt)),
		kvp("action_code", (int)action_code),
		kvp("user_id", user_id),
		kvp("data", data.toStdString())
	);

	return insertData(obj.view());
}

ScriptInfo MongoUserActionsDBInterface_v3::getScriptInfo(QString script_name)
{
	ScriptInfo tmp_info(script_name);

	QVariantMap tmp_ret;
	//запрос коммита
	//getNRecords(tmp_ret, 0, 1, QString("{$query{{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}},{$orderby:{dt:-1}}}").arg(SCRIPT_COMMIT).arg(script_name));
	get1Record(tmp_ret, 0, QString("{\"$and\":[{\"action_code\":{\"$eq\":%1}},{\"data\":{\"$eq\":\"%2\"}}]}").arg(SCRIPT_COMMIT).arg(script_name), -1, "dt");
	//getNRecords(tmp_ret, 0, 1, QString("{$query{$and:[{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}]},{$orderby:{dt:-1}}").arg(SCRIPT_COMMIT).arg(script_name));
	tmp_info.commit_update = ItemUpdate(tmp_ret["user_id"].toInt(), QDateTime::fromMSecsSinceEpoch(tmp_ret["dt"].toLongLong()));
	//запрос запуска
	//getNRecords(tmp_ret, 0, 1, QString("{$query{$and:[{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}]},{$orderby:{dt:-1}}").arg(SCRIPT_RUN).arg(script_name));
	QVariantMap tmp_ret_last_launch; //Не нашел метода для чистки, поэтому создаем новый, т.к. скрипт мог ни разу не запускаться 
	get1Record(tmp_ret_last_launch, 0, QString("{\"$and\":[{\"action_code\":{\"$eq\":%1}},{\"data\":{\"$eq\":\"%2\"}}]}").arg(SCRIPT_RUN).arg(script_name), -1, "dt");
	tmp_info.last_launch = ItemUpdate(tmp_ret_last_launch["user_id"].toInt(), QDateTime::fromMSecsSinceEpoch(tmp_ret_last_launch["dt"].toLongLong()));

	return tmp_info;
}

QList<ScriptInfo> MongoUserActionsDBInterface_v3::getRecentProcesses()
{
	std::vector<QVariantMap> ret_vect;
	QList<ScriptInfo> tmp_ret;
	QList<QPair<int, QString>> aggregate_query;

	aggregate_query.push_back(QPair<int, QString>(AggregateCodes::AGG_MATCH, QString(R"({"action_code":%1})").arg(SCRIPT_RUN)));
	aggregate_query.push_back(QPair<int, QString>(AggregateCodes::AGG_SORT, R"({"dt":-1})"));
	aggregate_query.push_back(QPair<int, QString>(AggregateCodes::AGG_GROUP, R"({"_id":"$data", "last_user_id":{"$first":"$user_id"}, "last_dt":{"$first":"$dt"}})"));
	aggregate_query.push_back(QPair<int, QString>(AggregateCodes::AGG_SORT, "{\"last_dt\":-1}"));
	
	getAggregateRecords(ret_vect, aggregate_query);
	//getAggregateRecords(ret_vect, QStringList() << QString("{$match:{action_code:%1}}").arg(SCRIPT_RUN) << "{$sort:{dt:-1}}" << "{$group:{_id:\"$data\", last_user_id:{$first:\"$user_id\"}, last_dt:{$first:\"$dt\"}}}");
	for (QVariantMap& tmp_msg : ret_vect)
	{
		ScriptInfo tmp_info(tmp_msg["_id"].toString());
		tmp_info.last_launch = ItemUpdate(tmp_msg["last_user_id"].toInt(), QDateTime::fromMSecsSinceEpoch(tmp_msg["last_dt"].toLongLong()));
		tmp_ret << tmp_info;
	}
	return tmp_ret;
}


bool MongoUserActionsDBController_v3::insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt)
{
	return UserActionsDBInterface->insertActionData(action_code, user_id, data, dt);
}

ScriptInfo MongoUserActionsDBController_v3::getScriptInfo(QString script_name)
{
	return UserActionsDBInterface->getScriptInfo(script_name);
}
QList<ScriptInfo> MongoUserActionsDBController_v3::getRecentProcesses()
{
	return UserActionsDBInterface->getRecentProcesses();
}