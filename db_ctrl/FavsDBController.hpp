#ifndef FAVSDBCONTROLLER_H
#define FAVSDBCONTROLLER_H

#include "CommonDBController.h"

/**
*	@struct MsgFromFavsDB
*	\brief -- Структура сообщений БД избранных процесов.
*/
struct MsgFromFavsDB
{
	/**
	*	\brief -- Конструктор структуры MsgFromUsersDB;
	*	\param _userId -- ID пользователя;
	*	\param _firstName -- имя;
	*	\param _middle_name -- отчество;
	*	\param _lastName -- фамилия;
	*	\param _tabNumber -- табельный номер;
	*	\param _email -- адрес электронной почты;
	*	\param _orgamization -- организация;
	*	\param _subdivision -- подразделение;
	*	\param _department -- отдел;
	*	\param _access_rights -- права доступа;
	*	\param _private_key -- закрытый ключ;
	*	\param _public_key -- открытый ключ.
	*/
	MsgFromFavsDB(int _userId = 0, QString _favScriptPath = "")
	: userId(_userId), favScriptPath(_favScriptPath)
	{}
	/// -- ID пользователя;
	int userId;
	/// -- Путь до из.
	QString favScriptPath;
};

Q_DECLARE_METATYPE(MsgFromFavsDB);


/**
*!\class UsersDBCtrl
*	\brief Управление БД пользователей
*
*/
class FavsDBController : public CommonDBController
{
public:
	/**
	*	\brief Конструктор класса UsersDBController
	*	\param _read_delay - задержка чтения
	*/
	FavsDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief Добавление нового пользователя в БД
	*	\param firstName - имя
	*	\param middleName - отчество
	*	\param lastName - фамилия
	*	\param tabNumber - табельный номер
	*	\param password - пароль
	*	\param organization - организация
	*	\param subdivision - подразделение
	*	\param department - отдел
	*	\param accesss_rigts - права доступа
	*	\return Флаг успешности добавления нового пользователя
	*/
	virtual bool insertFavsData(int userId, QString favScriptPath) = 0;
	/**
	*	\brief Аутентификация пользователя
	*	\param userId - ID пользователя
	*	\param password - пароль
	*	\return Флаг успешности прохождения аутентификации
	*/
	virtual bool removeFavsData(int userId, QString favScriptPath) = 0;
	virtual QStringList getUserFavsScripts(int userId) = 0;
};

#include "mongo/MongoFavsDBController.h"
#endif // USERSDBCONTROLLER_H