#include "MongoUsersDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

const QString MongoUsersDBController_v3::mon_db_name = "users_db";

MongoUsersDBInterface_v3::MongoUsersDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController_v3(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoUsersDBController_v3::MongoUsersDBController_v3(QObject* parent)
: UsersDBController(MongoController_v3::read_delay)
{
	UsersDBInterface = std::shared_ptr<MongoUsersDBInterface_v3>(new MongoUsersDBInterface_v3(QCoreApplication::applicationDirPath() + "/users_set.conf", MongoUsersDBController_v3::mon_db_name, "Пользователи", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(UsersDBInterface);

	connect(UsersDBInterface.get(), &MongoCommonDBController_v3::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(UsersDBInterface.get(), &MongoCommonDBController_v3::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(UsersDBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

bool MongoUsersDBController_v3::insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization,
	QString subdivision, QString department, int accesss_rigts)
{
	return UsersDBInterface->insertUsersData(firstName, middleName, lastName, tabNumber, password, organization, subdivision, department, accesss_rigts);
}

bool MongoUsersDBController_v3::updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization,
	QString department, QString subdivision, int accesss_rigts)
{
	return UsersDBInterface->updateUserData(userId, firstName, middleName, lastName, tabNumber, organization, department, subdivision, accesss_rigts);
}

bool MongoUsersDBController_v3::updatePassword(int userId, QString new_password)
{
	return UsersDBInterface->updatePassword(userId, new_password);
}

QMap<QString, int> MongoUsersDBController_v3::getUsersLogins()
{
	return UsersDBInterface->getUsersLogins();
}

bool MongoUsersDBController_v3::authenticateUser(int userId, QString password)
{
	return UsersDBInterface->authenticateUser(userId, password);
}

MsgFromUsersDB MongoUsersDBController_v3::getUserById(int userId)
{
	return UsersDBInterface->getUserById(userId);
}

QList<MsgFromUsersDB> MongoUsersDBController_v3::getAllUsers()
{
	return UsersDBInterface->getAllUsers();
}

bool MongoUsersDBInterface_v3::insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization,
	QString subdivision, QString department, int accesss_rigts)
{
	QList<QMap<QString, QVariant>> query;
	getCountRec(&query);
	int userId;
	int count = getCount();
	if (count == 0){
		userId = 1;
	}
	else{
		QVariantMap ret_id;
		get1Record(ret_id, 0, "{}", -1, "userId");
		userId = ret_id["userId"].toInt() + 1;
	}

	QString salt = getSalt();
	QByteArray password_hash = getHash(password, salt);

	bsoncxx::document::value obj = make_document(


	kvp("userId", userId),
	kvp("firstName", firstName.toStdString()),
	kvp("middleName", middleName.toStdString()),
	kvp("lastName", lastName.toStdString()),
	kvp("tabNumber", tabNumber),
	kvp("email", getEmail(firstName, lastName, organization, subdivision).toStdString()),

	kvp("password_hash", password_hash.toStdString()),
	kvp("salt", salt.toStdString()),
	kvp("organization", organization.toStdString()),
	kvp("subdivision", subdivision.toStdString()),
	kvp("department", department.toStdString()),
	kvp("access_rights", accesss_rigts)

	);

	return insertData(obj.view());
}

bool MongoUsersDBInterface_v3::updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization,
	QString department, QString subdivision, int accesss_rigts)
{
	QVariantMap tmp_ret;
	get1Record(tmp_ret, 0, QString("{\"userId\":{\"$eq\":%1}}").arg(userId));
	QString password_hash = tmp_ret["password_hash"].toString();
	QString salt = tmp_ret["salt"].toString();
	bsoncxx::document::value obj = make_document(


		kvp("userId", userId),
		kvp("firstName", firstName.toStdString()),
		kvp("middleName", middleName.toStdString()),
		kvp("lastName", lastName.toStdString()),
		kvp("tabNumber", tabNumber),
		kvp("email", getEmail(firstName, lastName, organization, subdivision).toStdString()),

		kvp("password_hash", password_hash.toStdString()),
		kvp("salt", salt.toStdString()),
		kvp("organization", organization.toStdString()),
		kvp("subdivision", subdivision.toStdString()),
		kvp("department", department.toStdString()),
		kvp("access_rights", accesss_rigts)

	);

	return updateData(obj.view(), QString("{\"userId\":{\"$eq\":%1}}").arg(userId));
}

bool MongoUsersDBInterface_v3::updatePassword(int userId, QString new_password)
{
	QVariantMap tmp_ret;
	get1Record(tmp_ret, 0, QString("{\"userId\":{\"$eq\":%1}}").arg(userId));
	QString salt = getSalt();
	QByteArray new_password_hash = getHash(new_password, salt);

	bsoncxx::document::value obj = make_document(


		kvp("userId", userId),
		kvp("firstName", tmp_ret["firstName"].toString().toStdString()),
		kvp("middleName", tmp_ret["middleName"].toString().toStdString()),
		kvp("lastName", tmp_ret["lastName"].toString().toStdString()),
		kvp("tabNumber", tmp_ret["tabNumber"].toInt()),
		kvp("email", tmp_ret["email"].toString().toStdString()),

		kvp("password_hash", new_password_hash.toStdString()),
		kvp("salt", salt.toStdString()),
		kvp("organization", tmp_ret["organization"].toString().toStdString()),
		kvp("subdivision", tmp_ret["subdivision"].toString().toStdString()),
		kvp("department", tmp_ret["department"].toString().toStdString()),
		kvp("access_rights", tmp_ret["access_rights"].toInt())

	);

	return updateData(obj.view(), QString("{\"userId\":{\"$eq\":%1}}").arg(userId));
}

QMap<QString, int> MongoUsersDBInterface_v3::getUsersLogins()
{
	QMap<QString, int> tmp_map;
	std::vector<QVariantMap> ret_vect;
	query(bsoncxx::from_json("{}"), ret_vect);
	if (ret_vect.empty())
		tmp_map.insert("admin", -1);
	for (int i = 0; i < ret_vect.size(); i++)
	{
		MsgFromUsersDB tmp_info;
		QString tmp_string;
		tmp_info = convertObjToMsgUsers(ret_vect[i]);
		tmp_string = tmp_info.getLogin();
		tmp_map.insert(tmp_string, tmp_info.userId);
	}
	return tmp_map;
}

bool MongoUsersDBInterface_v3::authenticateUser(int userId, QString password)
{
	if (userId == -1)
	{
		if (password == "admin")
			return true;
		else
			return false;
	}
	QVariantMap tmp_ret;
	get1Record(tmp_ret, 0, QString("{\"userId\":{\"$eq\":%1}}").arg(userId));
	QString password_hash_bd = tmp_ret["password_hash"].toString();
	QString salt = tmp_ret["salt"].toString();

	QByteArray password_hash = getHash(password, salt);
	if (password_hash_bd == password_hash)
		return true;
	else
		return false;
}

MsgFromUsersDB MongoUsersDBInterface_v3::getUserById(int userId)
{
	MsgFromUsersDB tmp_info;
	if (userId == -1)
	{
		tmp_info.access_rights = ACCESS_RIGHTS::SUPERADMIN;
	}
	else
	{
		QVariantMap tmp_ret;
		get1Record(tmp_ret, 0, QString("{\"userId\":{\"$eq\":%1}}").arg(userId));
		tmp_info = convertObjToMsgUsers(tmp_ret);
		tmp_info.private_key = tmp_ret["private_key"].toByteArray();
		tmp_info.public_key = tmp_ret["public_key"].toByteArray();
	}
	return tmp_info;
}

QList<MsgFromUsersDB> MongoUsersDBInterface_v3::getAllUsers()
{
	QList<MsgFromUsersDB> tmp_ret;
	std::vector<QVariantMap> ret_vect;
	query(bsoncxx::from_json("{}"), ret_vect);
	for (int i = 0; i < ret_vect.size(); i++)
	{
		tmp_ret << convertObjToMsgUsers(ret_vect[i]);
	}
	return tmp_ret;
}


QString MongoUsersDBInterface_v3::getEmail(QString firstName, QString lastName, QString organization, QString subdivision) const
{
	organization = organization.remove(" ", Qt::CaseSensitive);
	organization = organization.remove("\"", Qt::CaseSensitive);
	subdivision = subdivision.remove("-", Qt::CaseSensitive);
	subdivision = subdivision.remove(" ", Qt::CaseSensitive);
	QString email = STranslit::Instance().cyr2lat(firstName) + "." + STranslit::Instance().cyr2lat(lastName) + "@" + STranslit::Instance().cyr2lat(subdivision) + "." + STranslit::Instance().cyr2lat(organization);
	return email;
}

QByteArray MongoUsersDBInterface_v3::getHash(QString password, QString salt)
{
	password = password + salt + "Cometa"; //перед хэширование добавляем к паролю соль и строку 
	QByteArray password_hash = QCryptographicHash::hash(password.toLocal8Bit(), QCryptographicHash::Algorithm::Sha3_256);
	return password_hash.toHex();
}

QString MongoUsersDBInterface_v3::getSalt()
{
	QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
	int randomStringLength = 12;
	QString salt;
	for (int i = 0; i < randomStringLength; i++)
	{
		int index = qrand() % possibleCharacters.length();
		QChar nextChar = possibleCharacters.at(index);
		salt.append(nextChar);
	}
	return salt;
}

bsoncxx::document::view_or_value MongoUsersDBInterface_v3::convertToObj(const MsgFromUsersDB& msg) const
{
	bsoncxx::document::value obj = make_document(


		kvp("userId", msg.userId),
		kvp("firstName", msg.firstName.toStdString()),
		kvp("middleName", msg.middleName.toStdString()),
		kvp("lastName", msg.lastName.toStdString()),
		kvp("tabNumber", msg.tabNumber),
		kvp("email", getEmail(msg.firstName, msg.lastName, msg.organization, msg.subdivision).toStdString()),
		kvp("organization", msg.organization.toStdString()),
		kvp("subdivision", msg.subdivision.toStdString()),
		kvp("department", msg.department.toStdString()),
		kvp("access_rights", msg.access_rights)

	);

	return obj;
}


MongoUsersDBController_v3::~MongoUsersDBController_v3()
{

}


QVariant MongoUsersDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	return QVariant::fromValue(convertObjToMsgUsers(obj));
}

MsgFromUsersDB MongoUsersDBInterface_v3::convertObjToMsgUsers(const QVariantMap& obj)
{
	MsgFromUsersDB msg;

	msg.userId = obj["userId"].toInt();
	msg.firstName = obj["firstName"].toString();
	msg.middleName = obj["middleName"].toString();
	msg.lastName = obj["lastName"].toString();
	msg.tabNumber = obj["tabNumber"].toInt();
	msg.email = obj["email"].toString();
	msg.organization = obj["organization"].toString();
	msg.subdivision = obj["subdivision"].toString();
	msg.department = obj["department"].toString();
	msg.access_rights = (ACCESS_RIGHTS)(obj["access_rights"].toInt());

	return msg;
}

QString MongoUsersDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	return "{}";
}
