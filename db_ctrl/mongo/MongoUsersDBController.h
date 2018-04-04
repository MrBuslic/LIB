#ifndef MONGOUSERSDBCONTROLLER_H
#define MONGOUSERSDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../UsersDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>
#include <QCryptographicHash>
#include "Translit.h"

/**
*!\class UsersDBController
*	\brief Управление БД пользователей под MongoDB
*
*/
class MongoUsersDBInterface : public MongoCommonDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса UsersDBReader
	*	\param parent - родительский объект
	*/
	MongoUsersDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);

	QVariant convertObjToMsg(const mongo::BSONObj& obj);


	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	bool insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, QString department, QString subdivision, int accesss_rigts);
	bool updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, QString department, QString subdivision, int accesss_rigts);
	bool updatePassword(int userId, QString old_password, QString new_password);
	QMap<QString, int> getUsersLogins();
	bool authenticateUser(int userId, QString password);
	MsgFromUsersDB getUserById(int userId);
	QList<MsgFromUsersDB> getAllUsers();
	mongo::BSONObj convertToObj(const MsgFromUsersDB& msg) const;
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
private:
	QByteArray getHash(QString password, QString salt);
	QString getSalt();
	QString getEmail(QString firstName, QString lastName, QString organization, QString subdivision);
	///Максимальный размер посылки в БД(кол-во сообщений)
	const int max_gr_insert;
};

/**
*!\class UsersDBController
*	\brief Управление БД пользователей под MongoDB
*
*/
class MongoUsersDBController : public UsersDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса UsersDBReader
	*	\param parent - родительский объект
	*/
	MongoUsersDBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MonitorDBReader
	*/
	~MongoUsersDBController();
	

	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	bool insertUsersData(QString firstName, QString middleName, QString lastName, int tabNumber, QString password, QString organization, QString subdivision, QString department, int accesss_rigts);
	bool updateUserData(int userId, QString firstName, QString middleName, QString lastName, int tabNumber, QString organization, QString department, QString subdivision, int accesss_rigts);
	bool updatePassword(int userId, QString old_password, QString new_password);
	QMap<QString, int> getUsersLogins();
	bool authenticateUser(int userId, QString password);
	MsgFromUsersDB getUserById(int userId);
	QList<MsgFromUsersDB> getAllUsers();
private:
	std::shared_ptr<MongoUsersDBInterface> UsersBDInterface;
};

#endif // MONGOUSERSDBCONTROLLER_H