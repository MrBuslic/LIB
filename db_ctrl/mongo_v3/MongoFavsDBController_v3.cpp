#include "MongoFavsDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoFavsDBController_v3::mon_db_name = "favs_db";

MongoFavsDBInterface_v3::MongoFavsDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController_v3(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoFavsDBController_v3::MongoFavsDBController_v3(QObject* parent)
: FavsDBController(MongoController_v3::read_delay)
{
	FavsDBInterface = std::shared_ptr<MongoFavsDBInterface_v3>(new MongoFavsDBInterface_v3(QCoreApplication::applicationDirPath() + "/favs_set.conf", MongoFavsDBController_v3::mon_db_name, "Избранное", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(FavsDBInterface);

	connect(FavsDBInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(FavsDBInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(FavsDBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

bool MongoFavsDBController_v3::insertFavsData(int userId, QString favScriptPath)
{
	return FavsDBInterface->insertFavsData(userId, favScriptPath);
}

bool MongoFavsDBController_v3::removeFavsData(int userId, QString favScriptPath)
{
	return FavsDBInterface->removeFavsData(userId, favScriptPath);
}

QStringList MongoFavsDBController_v3::getUserFavsScripts(int userId)
{
	return FavsDBInterface->getUserFavsScripts(userId);
}

bool MongoFavsDBInterface_v3::insertFavsData(int userId, QString favScriptPath)
{
	bsoncxx::document::value obj = make_document(
		kvp("userId", userId),
		kvp("favScriptPath", favScriptPath.toStdString())
	);
	return insertData(obj.view());
}

bool MongoFavsDBInterface_v3::removeFavsData(int userId, QString favScriptPath)
{
	return removeData(QString("{\"$and\":[{\"userId\":{\"$eq\":%1}},{\"favScriptPath\":{\"$eq\":\"%2\"}}]}").arg(userId).arg(favScriptPath));
}

QStringList MongoFavsDBInterface_v3::getUserFavsScripts(int userId)
{
	QStringList tmp_info;
	std::vector<QVariantMap> ret_vect;
	query(bsoncxx::from_json(QString("{\"userId\":%1}").arg(userId).toStdString()), ret_vect);
	for (int i = 0; i < ret_vect.size(); i++)
	{
		tmp_info.push_back(ret_vect[i]["favScriptPath"].toString());
	}
	return tmp_info;
}

bsoncxx::document::view_or_value MongoFavsDBInterface_v3::convertToObj(const MsgFromFavsDB& msg) const
{
	bsoncxx::document::value obj = make_document(
		kvp("userId", msg.userId),
		kvp("favScriptPath", msg.favScriptPath.toStdString())
	);
	return std::move(obj);
}

MongoFavsDBController_v3::~MongoFavsDBController_v3()
{

}

QVariant MongoFavsDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	MsgFromFavsDB msg;
	msg.userId = obj["userId"].toInt();
	msg.favScriptPath = QString(obj["favsScriptPath"].toString());
	return QVariant::fromValue(msg);
}

QString MongoFavsDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	return "{}";
}
