#ifndef MONGOUSERSDBCONTROLLER_H
#define MONGOUSERSDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../UsersDBController.hpp"
//#include <qtimer.h>
//#include <qsettings.h>
//#include <QTime>
#include <QTcpSocket>
#include <QCryptographicHash>
#include "Translit.h"

/**
*!\class MongoUsersDBInterface
*	\brief -- Интерфейс для управления БД пользователей под MongoDB.
*
*/
class MongoUsersDBInterface : public MongoCommonDBController
{
	Q_OBJECT
public:
	/**
	*	\brief  -- Конструктор класса MongoUsersDBInterface;
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoUsersDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertObjToMsg(const mongo::BSONObj& obj);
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
	bool insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, QString department, QString subdivision, int accesss_rigts);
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
	bool updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, QString department, QString subdivision, int accesss_rigts);
	/**
	*	\brief -- Изменение пароля пользователя;
	*	\param userId -- ID пользователя;
	*	\param password -- новый пароль;
	*	\return -- флаг успешности изменения пароля пользователя.
	*/
	bool updatePassword(int userId, QString new_password);
	/**
	*	\brief -- Получение связки логин-ID всех пользователей;
	*	\return -- связки логин-ID.
	*/
	QMap<QString, int> getUsersLogins();
	/**
	*	\brief -- Аутентификация пользователя;
	*	\param userId -- ID пользователя;
	*	\param password -- пароль;
	*	\return -- флаг успешности прохождения аутентификации.
	*/
	bool authenticateUser(int userId, QString password);
	/**
	*	\brief -- Получение данных выбранного пользователя;
	*	\param userId -- ID пользователя;
	*	\return -- данные выбранного пользователя.
	*/
	MsgFromUsersDB getUserById(int userId);
	/**
	*	\brief -- Получение данных всех пользователей;
	*	\return -- данные всех пользователей.
	*/
	QList<MsgFromUsersDB> getAllUsers();
	/**
	*	\brief -- Конвертация сообщения в объект BSON;
	*	\param msg -- сообщение для конвертации;
	*	\return -- объект BSON, полученный после конвертации.
	*/
	mongo::BSONObj convertToObj(const MsgFromUsersDB& msg) const;
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
private:
	/**
	*	\brief -- Вычисление хеша пароля;
	*	\param password -- пароль;
	*	\param salt -- "соль";
	*	\return -- вычисленный хеш.
	*/
	QByteArray getHash(QString password, QString salt);
	/**
	*	\brief -- Генерация "соли" для вычисления хеша;
	*	\return -- сгенерированная "соль".
	*/
	QString getSalt();
	/**
	*	\brief -- Генерация адреса электронной почты;
	*	\param firstName -- имя;
	*	\param lastName -- фамилия;
	*	\param organization -- организация;
	*	\param subdivision -- подразделение;
	*	\return -- сгенерированный адрес электронной почты.
	*/
	QString getEmail(QString firstName, QString lastName, QString organization, QString subdivision);
	/// -- Максимальный размер посылки в БД(кол-во сообщений).
	const int max_gr_insert;
};

/**
*!\class MongoUsersDBController
*	\brief Управление БД пользователей под MongoDB
*
*/
class MongoUsersDBController : public UsersDBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoUsersDBController;
	*	\param parent -- родительский объект.
	*/
	MongoUsersDBController(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoUsersDBController;
	*/
	~MongoUsersDBController();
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
	bool insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, QString subdivision, QString department, int accesss_rigts);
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
	bool updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, QString department, QString subdivision, int accesss_rigts);
	/**
	*	\brief -- Изменение пароля пользователя;
	*	\param userId -- ID пользователя;
	*	\param password -- новый пароль;
	*	\return -- флаг успешности изменения пароля пользователя.
	*/
	bool updatePassword(int userId, QString new_password);
	/**
	*	\brief -- Получение связки логин-ID всех пользователей;
	*	\return -- связки логин-ID.
	*/
	QMap<QString, int> getUsersLogins();
	/**
	*	\brief -- Аутентификация пользователя;
	*	\param userId -- ID пользователя;
	*	\param password -- пароль;
	*	\return -- флаг успешности прохождения аутентификации.
	*/
	bool authenticateUser(int userId, QString password);
	/**
	*	\brief -- Получение данных выбранного пользователя;
	*	\param userId -- ID пользователя;
	*	\return -- данные выбранного пользователя.
	*/
	MsgFromUsersDB getUserById(int userId);
	/**
	*	\brief -- Получение данных всех пользователей;
	*	\return -- данные всех пользователей.
	*/
	QList<MsgFromUsersDB> getAllUsers();
private:
	/// -- Объект интерфейса для управления БД пользователей.
	std::shared_ptr<MongoUsersDBInterface> UsersBDInterface;
};

#endif // MONGOUSERSDBCONTROLLER_H