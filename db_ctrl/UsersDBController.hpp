#ifndef USERSDBCONTROLLER_H
#define USERSDBCONTROLLER_H

#include "CommonDBController.h"

enum ACCESS_RIGHTS
{
	 GUEST = 0,
	 USER,
	 SUPERUSER,
	 ADMIN,
	 SUPERADMIN
};

struct MsgFromUsersDB
{
	MsgFromUsersDB(int _userId = 0, QString _firstName = "", QString _middle_name = "", QString _lastName = "", int _tabNumber = 0, QString _email = "",
	/*QByteArray _password_hash = "", QString _salt = "",*/ QString _orgamization = "", QString _subdivision = "", QString _department = "", int _access_rights = 0, QByteArray _private_key = "",
	QByteArray _public_key = "")
	: userId(_userId), firstName(_firstName), middleName(_middle_name), lastName(_lastName), tabNumber(_tabNumber), email(_email),/* password_hash(_password_hash),
	salt(_salt),*/ organization(_orgamization), subdivision(_subdivision), department(_department), access_rights((ACCESS_RIGHTS)_access_rights), private_key(_private_key), public_key(_public_key)
	{}
	int userId = 0;
	QString firstName = "";
	QString middleName = "";
	QString lastName = "";
	int tabNumber = 0;
	QString email = "";
	//QByteArray password_hash = "";
	//QString salt = "";
	QString organization = "";
	QString subdivision = "";
	QString department = "";
	ACCESS_RIGHTS access_rights = (ACCESS_RIGHTS)0;
	QByteArray private_key = "";
	QByteArray public_key = "";
	QString getLogin(){ return QString("%1 %2. %3. %4").arg(lastName).arg(firstName.at(0)).arg(middleName.at(0)).arg(subdivision); }
};

Q_DECLARE_METATYPE(MsgFromUsersDB);


/**
*!\class UsersDBCtrl
*	\brief Управление БД пользователей
*
*/
class UsersDBController : public CommonDBController
{
public:
	UsersDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	//virtual bool insertUsersData(const std::vector<MsgFromUsersDB>& msg_list) = 0;
	virtual bool insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, QString subdivision, QString department, int accesss_rigts) = 0;
	virtual QMap<QString, int> getUsersLogins() = 0;
	virtual bool authenticateUser(int userId, QString password) = 0;
	virtual MsgFromUsersDB getUserById(int userId) = 0;
	virtual QList<MsgFromUsersDB> getAllUsers() = 0;
	virtual bool updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, QString department, QString subdivision, int accesss_rigts) = 0;
	virtual bool updatePassword(int userId, QString old_password, QString new_password) = 0;
};

#include "mongo/MongoUsersDBController.h"
#endif // USERSDBCONTROLLER_H