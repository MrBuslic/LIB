#include "MongoFavsDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoFavsDBController::mon_db_name = "favs_db";

MongoFavsDBInterface::MongoFavsDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoFavsDBController::MongoFavsDBController(QObject* parent)
: FavsDBController(MongoController::read_delay)
{
	FavsBDInterface = std::shared_ptr<MongoFavsDBInterface>(new MongoFavsDBInterface(QCoreApplication::applicationDirPath() + "/favs_set.conf", MongoFavsDBController::mon_db_name, "Избранное", parent));
	BDInterface = std::dynamic_pointer_cast<CommonDBInterface>(FavsBDInterface);

	connect(FavsBDInterface.get(), &MongoCommonDBController::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(FavsBDInterface.get(), &MongoCommonDBController::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(FavsBDInterface.get(), &MongoController::error, this, &CommonDBController::error);
}

bool MongoFavsDBController::insertFavsData(int userId, QString favScriptPath)
{
	return FavsBDInterface->insertFavsData(userId, favScriptPath);
}

bool MongoFavsDBController::removeFavsData(int userId, QString favScriptPath)
{
	return FavsBDInterface->removeFavsData(userId, favScriptPath);
}

QStringList MongoFavsDBController::getUserFavsScripts(int userId)
{
	return FavsBDInterface->getUserFavsScripts(userId);
}

bool MongoFavsDBInterface::insertFavsData(int userId, QString favScriptPath)
{
	mongo::BSONObjBuilder builder;
	builder.append("userId", userId);
	builder.append("favScriptPath", favScriptPath.toStdString());
	return insertData(builder.obj());
}

bool MongoFavsDBInterface::removeFavsData(int userId, QString favScriptPath)
{
	return removeData(QString("{$and:[{userId:{$eq:%1}},{favScriptPath:{$eq:\"%2\"}}]}").arg(userId).arg(favScriptPath));
}

QStringList MongoFavsDBInterface::getUserFavsScripts(int userId)
{
	QStringList tmp_info;
	std::vector<mongo::BSONObj> ret_vect;
	getAggregateRecords(ret_vect, QStringList() << QString("{$match:{userId:%1}}").arg(userId));
	for (int i = 0; i < ret_vect.size(); i++)
	{
		tmp_info.push_back(ret_vect[i].getStringField("favScriptPath"));
	}
	return tmp_info;
}

mongo::BSONObj MongoFavsDBInterface::convertToObj(const MsgFromFavsDB& msg) const
{
	mongo::BSONObjBuilder builder;
	builder << "userId" << msg.userId
		<< "favScriptPath" << msg.favScriptPath.toStdString();
	return builder.obj();
}

MongoFavsDBController::~MongoFavsDBController()
{

}

QVariant MongoFavsDBInterface::convertObjToMsg(const mongo::BSONObj& obj)
{
	MsgFromFavsDB msg;
	msg.userId = obj.getIntField("userId");
	msg.favScriptPath = obj.getStringField("favsScriptPath");
	return QVariant::fromValue(msg);
}

QString MongoFavsDBInterface::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	return "{}";
}
