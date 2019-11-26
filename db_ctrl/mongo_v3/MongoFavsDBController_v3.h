#ifndef MONGOFAVSDBCONTROLLERV3_H
#define MONGOFAVSDBCONTROLLERV3_H


#include "mongo_controller_v3.h"
#include "MongoCommonDBController_v3.h"
#include "../FavsDBController.hpp"
//#include <qtimer.h>
//#include <qsettings.h>
//#include <QTime>
#include <QTcpSocket>

/**
*!\class MongoFavsDBInterface
*	\brief -- Интерфейс для управления БД избранных процессов под MongoDB.
*
*/
class MongoFavsDBInterface_v3 : public MongoCommonDBController_v3
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MongoUsersDBInterface
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoFavsDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация объекта BSON в сообщение;
	*	\param obj -- объект для конвертации;
	*	\return -- сообщение, полученное после конвертации.
	*/
	QVariant convertMapToMsg(const QVariantMap& obj);
	/**
	*	\brief -- Добавление избранного процесса;
	*	\param _userId -- ID пользователя;
	*	\param _favScriptPath -- имя процесса;
	*	\return -- флаг успешности добавления нового избранного процесса.
	*/
	bool insertFavsData(int userId, QString favScriptPath);
	/**
	*	\brief -- Удаление избранного процесса;
	*	\param userId -- ID пользователя;
	*	\param password -- пароль;
	*	\return -- флаг успешности прохождения аутентификации.
	*/
	bool removeFavsData(int userId, QString favScriptPath);
	/**
	*	\brief -- Получение списка избранных процессов.
	*	\param userId -- ID пользователя;
	*	\return -- список избранных процессов.
	*/
	QStringList getUserFavsScripts(int userId);
	/**
	*	\brief -- Конвертация сообщения в объект BSON;
	*	\param msg -- сообщение для конвертации;
	*	\return -- объект BSON, полученный после конвертации.
	*/
	bsoncxx::document::view_or_value convertToObj(const MsgFromFavsDB& msg) const;
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
private:
	/// -- Максимальный размер посылки в БД(кол-во сообщений).
	const int max_gr_insert;
};

/**
*!\class MongoFavsDBController
*	\brief -- Управление БД избранных процессов под MongoDB.
*
*/
class MongoFavsDBController_v3 : public FavsDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MongoUsersDBController
	*	\param parent - родительский объект
	*/
	MongoFavsDBController_v3(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MongoUsersDBController
	*/
	~MongoFavsDBController_v3();
	/**
	*	\brief -- Добавление избранного процесса;
	*	\param _userId -- ID пользователя;
	*	\param _favScriptPath -- имя процесса;
	*	\return -- флаг успешности добавления нового избранного процесса.
	*/
	bool insertFavsData(int userId, QString favScriptPath);
	/**
	*	\brief -- Удаление избранного процесса;
	*	\param userId -- ID пользователя;
	*	\param password -- пароль;
	*	\return -- флаг успешности прохождения аутентификации.
	*/
	bool removeFavsData(int userId, QString favScriptPath);
	/**
	*	\brief -- Получение списка избранных процессов.
	*	\param userId -- ID пользователя;
	*	\return -- список избранных процессов.
	*/
	QStringList getUserFavsScripts(int userId);
private:
	/// -- Объект интерфейса для управления БД пользователей.
	std::shared_ptr<MongoFavsDBInterface_v3> FavsDBInterface;
};

#endif // MONGOFAVSDBCONTROLLER_H