#include "MongoUsersDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoUsersDBController::mon_db_name = "users_db";

MongoUsersDBInterface::MongoUsersDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoUsersDBController::MongoUsersDBController(QObject* parent)
: UsersDBController(MongoController::read_delay)
{
	UsersBDInterface = std::shared_ptr<MongoUsersDBInterface>(new MongoUsersDBInterface(QCoreApplication::applicationDirPath() + "/users_set.conf", MongoUsersDBController::mon_db_name, "Пользователи", parent));
	BDInterface = std::dynamic_pointer_cast<CommonDBInterface>(UsersBDInterface);

	connect(UsersBDInterface.get(), &MongoCommonDBController::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(UsersBDInterface.get(), &MongoCommonDBController::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(UsersBDInterface.get(), &MongoController::error, this, &CommonDBController::error);
}

bool MongoUsersDBController::insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, 
	QString subdivision, QString department, int accesss_rigts)
{
	return UsersBDInterface->insertUsersData(firstName, middleName, lastName, tabNumber, password, organization, subdivision, department, accesss_rigts);
}

bool MongoUsersDBController::updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, 
	QString department, QString subdivision, int accesss_rigts)
{
	return UsersBDInterface->updateUserData(userId, firstName, middleName, lastName, tabNumber, organization, department, subdivision, accesss_rigts);
}

bool MongoUsersDBController::updatePassword(int userId, QString old_password, QString new_password)
{
	return UsersBDInterface->updatePassword(userId, old_password, new_password);
}

QMap<QString, int> MongoUsersDBController::getUsersLogins()
{
	return UsersBDInterface->getUsersLogins();
}

bool MongoUsersDBController::authenticateUser(int userId, QString password)
{
	return UsersBDInterface->authenticateUser(userId, password);
}

MsgFromUsersDB MongoUsersDBController::getUserById(int userId)
{
	return UsersBDInterface->getUserById(userId);
}

QList<MsgFromUsersDB> MongoUsersDBController::getAllUsers()
{
	return UsersBDInterface->getAllUsers();
}

bool MongoUsersDBInterface::insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, 
	QString subdivision, QString department, int accesss_rigts)
{
	mongo::BSONObjBuilder builder;
	QList<QMap<QString, QVariant>> query;
	getCountRec(&query);
	int userId;
	int count = getCount();
	if (count == 0){
		userId = 1;
	}
	else{
		std::vector<mongo::BSONObj> ret_vect;
		getNRecords(ret_vect, count-1, 1);
		userId = ret_vect[0].getIntField("userId")+1;
	}
	builder.append("userId", userId);
	builder.append("firstName", firstName.toStdString());
	builder.append("middleName", middleName.toStdString());
	builder.append("lastName", lastName.toStdString());
	builder.append("tabNumber", tabNumber);
	builder.append("email", getEmail(firstName, lastName, organization, subdivision).toStdString());
	QString salt = getSalt();
	QByteArray password_hash = getHash(password, salt);
	builder.append("password_hash", password_hash.toStdString());
	builder.append("salt", salt.toStdString());
	builder.append("organization", organization.toStdString());
	builder.append("subdivision", subdivision.toStdString());
	builder.append("department", department.toStdString());
	builder.append("access_rights", accesss_rigts);
	return insertData(builder.obj());
}

bool MongoUsersDBInterface::updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, 
	QString department, QString subdivision, int accesss_rigts)
{
	mongo::BSONObj tmp_ret;
	getNRecordsSort(tmp_ret, 0, 1, QString("{userId:{$eq:%1}}").arg(userId));
	QByteArray password_hash = tmp_ret.getStringField("password_hash");
	QString salt = tmp_ret.getStringField("salt");
	mongo::BSONObjBuilder builder;
	builder.append("userId", userId);
	builder.append("firstName", firstName.toStdString());
	builder.append("middleName", middleName.toStdString());
	builder.append("lastName", lastName.toStdString());
	builder.append("tabNumber", tabNumber);
	builder.append("email", getEmail(firstName, lastName, organization, subdivision).toStdString());
	builder.append("password_hash", password_hash.toStdString());
	builder.append("salt", salt.toStdString());
	builder.append("organization", organization.toStdString());
	builder.append("subdivision", subdivision.toStdString());
	builder.append("department", department.toStdString());
	builder.append("access_rights", accesss_rigts);
	return updateData(builder.obj(), QString("{userId:{$eq:%1}}").arg(userId));
}

bool MongoUsersDBInterface::updatePassword(int userId, QString old_password, QString new_password)
{
	mongo::BSONObj tmp_ret;
	getNRecordsSort(tmp_ret, 0, 1, QString("{userId:{$eq:%1}}").arg(userId));
	QByteArray db_password_hash = tmp_ret.getStringField("password_hash");
	QString salt = tmp_ret.getStringField("salt");
	QByteArray old_password_hash = getHash(old_password, salt);
	if (old_password_hash == db_password_hash){
		salt = getSalt();
		QByteArray new_password_hash = getHash(new_password, salt);
		mongo::BSONObjBuilder builder;
		builder.append("userId", userId);
		builder.append("firstName", tmp_ret.getStringField("firstName"));
		builder.append("middleName", tmp_ret.getStringField("middleName"));
		builder.append("lastName", tmp_ret.getStringField("lastName"));
		builder.append("tabNumber", tmp_ret.getIntField("tabNumber"));
		builder.append("email", tmp_ret.getStringField("email"));
		builder.append("password_hash", new_password_hash.toStdString());
		builder.append("salt", salt.toStdString());
		builder.append("organization", tmp_ret.getStringField("organization"));
		builder.append("subdivision", tmp_ret.getStringField("subdivision"));
		builder.append("department", tmp_ret.getStringField("department"));
		builder.append("access_rights", tmp_ret.getIntField("access_rights"));
		return updateData(builder.obj(), QString("{userId:{$eq:%1}}").arg(userId));
	}
	else{
		return false;
	}
}

QMap<QString, int> MongoUsersDBInterface::getUsersLogins()
{
	QMap<QString, int> tmp_map;
	std::vector<mongo::BSONObj> ret_vect;
	getAggregateRecords(ret_vect, QStringList());
	for (int i = 0; i < ret_vect.size(); i++)
	{
		MsgFromUsersDB tmp_info;
		QString tmp_string;
		tmp_info.userId = ret_vect[i].getIntField("userId");
		tmp_info.firstName = ret_vect[i].getStringField("firstName");
		tmp_info.middleName = ret_vect[i].getStringField("middleName");
		tmp_info.lastName = ret_vect[i].getStringField("lastName");
		tmp_info.tabNumber = ret_vect[i].getIntField("tabNumber");
		//tmp_info.organization = ret_vect[i].getStringField("organization");
		tmp_info.subdivision = ret_vect[i].getStringField("subdivision");
		tmp_string = QString("%1 %2. %3. %4 - %5").arg(tmp_info.lastName).arg(tmp_info.firstName.at(0)).arg(tmp_info.middleName.at(0)).arg(tmp_info.tabNumber).arg(tmp_info.subdivision);
		tmp_map.insert(tmp_string, tmp_info.userId);
	}
	return tmp_map;
}

bool MongoUsersDBInterface::authenticateUser(int userId, QString password)
{
	mongo::BSONObj tmp_ret;
	getNRecordsSort(tmp_ret, 0, 1, QString("{userId:{$eq:%1}}").arg(userId));
	QString salt = tmp_ret.getStringField("salt");
	QByteArray password_hash = getHash(password, salt);
	if (password_hash == tmp_ret.getStringField("password_hash"))
		return true;
	else
		return false;
}

MsgFromUsersDB MongoUsersDBInterface::getUserById(int userId)
{
	MsgFromUsersDB tmp_info;
	mongo::BSONObj tmp_ret;
	getNRecordsSort(tmp_ret, 0, 1, QString("{userId:{$eq:%1}}").arg(userId));
	tmp_info.userId = tmp_ret.getIntField("userId");
	tmp_info.firstName = tmp_ret.getStringField("firstName");
	tmp_info.middleName = tmp_ret.getStringField("middleName");
	tmp_info.lastName = tmp_ret.getStringField("lastName");
	tmp_info.tabNumber = tmp_ret.getIntField("tabNumber");
	tmp_info.email = tmp_ret.getStringField("email");
	tmp_info.organization = tmp_ret.getStringField("organization");
	tmp_info.subdivision = tmp_ret.getStringField("subdivision");
	tmp_info.department = tmp_ret.getStringField("department");
	tmp_info.access_rights = (ACCESS_RIGHTS)tmp_ret.getIntField("access_rights");
	tmp_info.private_key = tmp_ret.getStringField("private_key");
	tmp_info.public_key = tmp_ret.getStringField("public_key");
	return tmp_info;
}

QList<MsgFromUsersDB> MongoUsersDBInterface::getAllUsers()
{
	QList<MsgFromUsersDB> tmp_ret;
	std::vector<mongo::BSONObj> ret_vect;
	getAggregateRecords(ret_vect, QStringList());
	for (int i = 0; i < ret_vect.size(); i++)
	{
		MsgFromUsersDB tmp_info;
		QString tmp_string;
		tmp_info.userId = ret_vect[i].getIntField("userId");
		tmp_info.firstName = ret_vect[i].getStringField("firstName");
		tmp_info.middleName = ret_vect[i].getStringField("middleName");
		tmp_info.lastName = ret_vect[i].getStringField("lastName");
		tmp_info.tabNumber = ret_vect[i].getIntField("tabNumber");
		tmp_info.organization = ret_vect[i].getStringField("organization");
		tmp_info.subdivision = ret_vect[i].getStringField("subdivision");
		tmp_info.department = ret_vect[i].getStringField("department");
		tmp_info.email = ret_vect[i].getStringField("email");
		tmp_info.access_rights = (ACCESS_RIGHTS)ret_vect[i].getIntField("access_rights");
		tmp_ret << tmp_info;
	}
	return tmp_ret;
}


QString MongoUsersDBInterface::getEmail(QString firstName, QString lastName, QString organization, QString subdivision)
{
	organization = organization.remove(" ", Qt::CaseSensitive);
	organization = organization.remove("\"", Qt::CaseSensitive);
	subdivision = subdivision.remove("-", Qt::CaseSensitive);
	subdivision = subdivision.remove(" ", Qt::CaseSensitive);
	QString email = Translit::cyr2lat(firstName) + "." + Translit::cyr2lat(lastName) + "@" + Translit::cyr2lat(subdivision) + "." + Translit::cyr2lat(organization);
	return email;
}

QByteArray MongoUsersDBInterface::getHash(QString password, QString salt)
{
	password = password + salt + "Cometa"; //перед хэширование добавляем к паролю соль и строку 
	QByteArray password_hash = QCryptographicHash::hash(password.toLocal8Bit(), QCryptographicHash::Algorithm::Sha3_256);
	return password_hash;
}

QString MongoUsersDBInterface::getSalt()
{
	QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
	int randomStringLength = 12;
	QString salt;
	for (int i = 0; i<randomStringLength; i++)
	{
		int index = qrand() % possibleCharacters.length();
		QChar nextChar = possibleCharacters.at(index);
		salt.append(nextChar);
	}
	return salt;
}

mongo::BSONObj MongoUsersDBInterface::convertToObj(const MsgFromUsersDB& msg) const
{
	mongo::BSONObjBuilder builder;
	builder << "userId" << msg.userId
		<< "firstName" << msg.firstName.toStdString()
		<< "middleName" << msg.middleName.toStdString()
		<< "lastName" << msg.lastName.toStdString()
		<< "tabNumber" << msg.tabNumber
		<< "email" << msg.email.toStdString()
		//<< "password_hash" << msg.password_hash.toStdString()
		//<< "salt" << msg.salt.toStdString()
		<< "organization" << msg.organization.toStdString()
		<< "subdivision" << msg.subdivision.toStdString()
		<< "department" << msg.department.toStdString()
		<< "private_key" << msg.private_key.toStdString()
		<< "public_key" << msg.public_key.toStdString()
		<< "access_rights" << msg.access_rights;
	return builder.obj();
}


MongoUsersDBController::~MongoUsersDBController()
{

}


QVariant MongoUsersDBInterface::convertObjToMsg(const mongo::BSONObj& obj)
{
	MsgFromUsersDB msg;
	msg.userId = obj.getIntField("userId");
	msg.firstName = obj.getStringField("firstName");
	msg.middleName = obj.getStringField("middleName");
	msg.lastName = obj.getStringField("lastName");
	msg.tabNumber = obj.getIntField("tabNumber");
	msg.email = obj.getStringField("email");
	//msg.password_hash = obj.getStringField("password_hash");
	//msg.salt = obj.getStringField("salt");
	msg.organization = obj.getStringField("organization");
	msg.subdivision = obj.getStringField("subdivision");
	msg.department = obj.getStringField("department");
	msg.private_key = obj.getStringField("private_key");
	msg.public_key = obj.getStringField("public_key");
	msg.access_rights = (ACCESS_RIGHTS)obj.getIntField("access_rights");
	return QVariant::fromValue(msg);
}

QString MongoUsersDBInterface::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	return "{}";
}
