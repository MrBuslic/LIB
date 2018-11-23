#ifndef USERSDBCONTROLLER_H
#define USERSDBCONTROLLER_H

#include "CommonDBController.h"

/**
*	@enum ACCESS_RIGHTS
*	\brief -- Перечисление категорий пользователей.
*/
enum ACCESS_RIGHTS
{
	/// -- Представитель МО\ОТК;
	GUEST = 0,
	/// -- Оператор;
	USER,
	/// -- Руководитель работ;
	SUPERUSER,
	/// -- Администратор;
	ADMIN,
	/// -- Главный администратор.
	SUPERADMIN
};

/**
*	@struct MsgFromUsersDB
*	\brief -- Структура сообщений БД пользователей.
*/
struct MsgFromUsersDB
{
	/**
	*	\brief -- Конструктор структуры MsgFromUsersDB.
	*	\param _userId -- ID пользователя;
	*	\param _firstName -- имя;
	*	\param _middle_name -- отчество;
	*	\param _lastName -- фамилия;;
	*	\param _tabNumber -- табельный номер;
	*	\param _email -- адрес электронной почты;
	*	\param _orgamization -- организация;
	*	\param _subdivision -- подразделение;
	*	\param _department -- отдел;
	*	\param _access_rights -- права доступа;
	*	\param _private_key -- закрытый ключ;
	*	\param _public_key -- открытый ключ.
	*/
	MsgFromUsersDB(int _userId = 0, QString _firstName = "", QString _middle_name = "", QString _lastName = "", int _tabNumber = 0, QString _email = "",
	 QString _orgamization = "", QString _subdivision = "", QString _department = "", int _access_rights = 0, QByteArray _private_key = "",
	QByteArray _public_key = "")
	: userId(_userId), firstName(_firstName), middleName(_middle_name), lastName(_lastName), tabNumber(_tabNumber), email(_email),
	organization(_orgamization), subdivision(_subdivision), department(_department), access_rights((ACCESS_RIGHTS)_access_rights), private_key(_private_key), public_key(_public_key)
	{}
	/// -- ID пользователя;
	int userId = 0;
	/// -- Имя;
	QString firstName = "";
	/// -- Отчество;
	QString middleName = "";
	/// -- Фамилия;
	QString lastName = "";
	/// -- Табельный номер;
	int tabNumber = 0;
	/// -- Адрес электронной почты;
	QString email = "";
	/// -- Организация;
	QString organization = "";
	/// -- Подразделение;
	QString subdivision = "";
	/// -- Отдел;
	QString department = "";
	/// -- Права доступа;
	ACCESS_RIGHTS access_rights = (ACCESS_RIGHTS)0;
	/// -- Закрытый ключ;
	QByteArray private_key = "";
	/// -- Открытый ключ;
	QByteArray public_key = "";
	/**
	*	\brief -- Получение логина пользователя.
	*	\return -- логин пользователя.
	*/
	QString getLogin(){ return QString("%1 %2. %3. %4").arg(lastName).arg(firstName.at(0)).arg(middleName.at(0)).arg(subdivision); }
};

Q_DECLARE_METATYPE(MsgFromUsersDB);


/**
*!\class UsersDBCtrl
*	\brief -- Управление БД пользователей.
*
*/
class UsersDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор класса UsersDBController;
	*	\param _read_delay -- задержка чтения.
	*/
	UsersDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление нового пользователя в БД;
	*	\param firstName -- имя;
	*	\param middleName -- отчество;
	*	\param lastName -- фамилия;
	*	\param tabNumber -- табельный номер;
	*	\param password -- пароль;
	*	\param organization -- организация;
	*	\param subdivision -- подразделение;
	*	\param department -- отдел;
	*	\param accesss_rigts -- права доступа;
	*	\return -- флаг успешности добавления нового пользователя.
	*/
	virtual bool insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, QString subdivision, QString department, int accesss_rigts) = 0;
	/**
	*	\brief -- Получение связки логин-ID всех пользователей;
	*	\return -- связки логин-ID.
	*/
	virtual QMap<QString, int> getUsersLogins() = 0;
	/**
	*	\brief -- Аутентификация пользователя;
	*	\param userId -- ID пользователя;
	*	\param password -- пароль;
	*	\return -- флаг успешности прохождения аутентификации.
	*/
	virtual bool authenticateUser(int userId, QString password) = 0;
	/**
	*	\brief -- Получение данных выбранного пользователя;
	*	\param userId -- ID пользователя;
	*	\return -- данные выбранного пользователя.
	*/
	virtual MsgFromUsersDB getUserById(int userId) = 0;
	/**
	*	\brief -- Получение данных всех пользователей;
	*	\return -- данные всех пользователей.
	*/
	virtual QList<MsgFromUsersDB> getAllUsers() = 0;
	/**
	*	\brief -- Обновление данных существующего пользователя в БД;
	*	\param userId -- ID пользователя;
	*	\param firstName -- имя;
	*	\param middleName -- отчество;
	*	\param lastName -- фамилия;
	*	\param tabNumber -- табельный номер;
	*	\param organization -- организация;
	*	\param department -- отдел;
	*	\param subdivision -- подразделение;
	*	\param accesss_rigts -- права доступа;
	*	\return -- флаг успешности изменения данных пользователя.
	*/
	virtual bool updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, QString department, QString subdivision, int accesss_rigts) = 0;
	/**
	*	\brief -- Изменение пароля пользователя;
	*	\param userId -- ID пользователя;
	*	\param password -- новый пароль;
	*	\return -- флаг успешности изменения пароля пользователя.
	*/
	virtual bool updatePassword(int userId, QString new_password) = 0;
};

#include "mongo/MongoUsersDBController.h"
#include "mongo_v3/MongoUsersDBController_v3.h"
#endif // USERSDBCONTROLLER_H