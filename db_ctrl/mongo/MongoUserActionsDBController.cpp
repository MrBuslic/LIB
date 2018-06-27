#include "MongoUserActionsDBController.h"
#include <QDateTime>
#include <QCoreApplication>

const QString MongoUserActionsDBController::user_actions_db_name = "user_actions";

MongoUserActionsDBInterface::MongoUserActionsDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoUserActionsDBController::MongoUserActionsDBController(QObject* parent)
: UserActionsDBController(MongoController::read_delay)
{
	UserActionsBDInterface = std::shared_ptr<MongoUserActionsDBInterface>(new MongoUserActionsDBInterface(QCoreApplication::applicationDirPath() + "/user_actionsdb_set.conf", MongoUserActionsDBController::user_actions_db_name, "событий", parent));
	BDInterface = std::dynamic_pointer_cast<CommonDBInterface>(UserActionsBDInterface);

	connect(UserActionsBDInterface.get(), &MongoCommonDBController::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(UserActionsBDInterface.get(), &MongoCommonDBController::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(UserActionsBDInterface.get(), &MongoController::error, this, &CommonDBController::error);
}


QVariant MongoUserActionsDBInterface::convertObjToMsg(const mongo::BSONObj& obj)
{
	//FIXFIX
	return QVariant();
}

QString MongoUserActionsDBInterface::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	return "FIXFIX";
}

bool MongoUserActionsDBInterface::insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt)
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

ScriptInfo MongoUserActionsDBInterface::getScriptInfo(QString script_name)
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
	mongo::BSONObj tmp_ret_last_launch; //Не нашел метода для чистки, поэтому создаем новый, т.к. скрипт мог ни разу не запускаться 
	getNRecordsSort(tmp_ret_last_launch, 0, 1, QString("{$and:[{action_code:{$eq:%1}},{data:{$eq:\"%2\"}}]}").arg(SCRIPT_RUN).arg(script_name), -1);
	tmp_info.last_launch = ItemUpdate(tmp_ret_last_launch.getIntField("user_id"), QDateTime::fromMSecsSinceEpoch(tmp_ret_last_launch.getField("dt").numberLong()));

	return tmp_info;
}

QList<ScriptInfo> MongoUserActionsDBInterface::getRecentProcesses()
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


bool MongoUserActionsDBController::insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt)
{
	return UserActionsBDInterface->insertActionData(action_code, user_id, data, dt);
}

ScriptInfo MongoUserActionsDBController::getScriptInfo(QString script_name)
{
	return UserActionsBDInterface->getScriptInfo(script_name);
}
QList<ScriptInfo> MongoUserActionsDBController::getRecentProcesses()
{
	return UserActionsBDInterface->getRecentProcesses();
}