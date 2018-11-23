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
	*	\brief -- Конструктор структуры MsgFromFavsDB;
	*	\param _userId -- ID пользователя;
	*	\param _favScriptPath -- имя процесса;
	*/
	MsgFromFavsDB(int _userId = 0, QString _favScriptPath = "")
	: userId(_userId), favScriptPath(_favScriptPath)
	{}
	/// -- ID пользователя;
	int userId;
	/// -- Имя процесса.
	QString favScriptPath;
};

Q_DECLARE_METATYPE(MsgFromFavsDB);


/**
*!\class FavsDBController
*	\brief -- Управление БД избранных процессов.
*
*/
class FavsDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор класса FavsDBController;
	*	\param _read_delay -- задержка чтения.
	*/
	FavsDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление избранного процесса;
	*	\param _userId -- ID пользователя;
	*	\param _favScriptPath -- имя процесса;
	*	\return -- флаг успешности добавления нового избранного процесса.
	*/
	virtual bool insertFavsData(int userId, QString favScriptPath) = 0;
	/**
	*	\brief -- Удаление избранного процесса;
	*	\param userId -- ID пользователя;
	*	\param password -- пароль;
	*	\return -- флаг успешности прохождения аутентификации.
	*/
	virtual bool removeFavsData(int userId, QString favScriptPath) = 0;
	/**
	*	\brief -- Получение списка избранных процессов.
	*	\param userId -- ID пользователя;
	*	\return -- список избранных процессов.
	*/
	virtual QStringList getUserFavsScripts(int userId) = 0;
};

#include "mongo/MongoFavsDBController.h"
#include "mongo_v3/MongoFavsDBController_v3.h"
#endif // USERSDBCONTROLLER_H