#ifndef MONGOFAVSDBCONTROLLER_H
#define MONGOFAVSDBCONTROLLER_H


#include "mongo_controller.h"
#include "MongoCommonDBController.h"
#include "../FavsDBController.hpp"
//#include <qtimer.h>
//#include <qsettings.h>
//#include <QTime>
#include <QTcpSocket>

/**
*!\class MongoUsersDBInterface
*	\brief Интерфейс для управления БД пользователей под MongoDB
*
*/
class MongoFavsDBInterface : public MongoCommonDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MongoUsersDBInterface
	*	\param _settings_path - путь до файла с настройками
	*	\param _db_name - имя базы
	*	\param _db_rusname - русское имя базы
	*	\param parent - родительский объект
	*/
	MongoFavsDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief Конвертация объекта BSON в сообщение 
	*	\param obj - объект для конвертации
	*	\return Сообщение, полученное после конвертации 
	*/
	QVariant convertObjToMsg(const mongo::BSONObj& obj);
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
	bool insertFavsData(int userId, QString favScriptPath);
	/**
	*	\brief Обновление данных существующего пользователя в БД
	*	\param userId - ID пользователя
	*	\param firstName - имя
	*	\param middleName - отчество
	*	\param lastName - фамилия
	*	\param tabNumber - табельный номер
	*	\param organization - организация
	*	\param department - отдел
	*	\param subdivision - подразделение
	*	\param accesss_rigts - права доступа
	*	\return Флаг успешности изменения данных пользователя
	*/
	bool removeFavsData(int userId, QString favScriptPath);
	QStringList getUserFavsScripts(int userId);
	/**
	*	\brief Конвертация сообщения в объект BSON
	*	\param msg - сообщение для конвертации
	*	\return Объект BSON, полученный после конвертации
	*/
	mongo::BSONObj convertToObj(const MsgFromFavsDB& msg) const;
	/**
	*	\brief Конвертация сообщения в запрос
	*	\param msg - сообщение для конвертации
	*	\return Запрос, полученный после конвертации
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
private:
	///Максимальный размер посылки в БД(кол-во сообщений)
	const int max_gr_insert;
};

/**
*!\class MongoUsersDBController
*	\brief Управление БД пользователей под MongoDB
*
*/
class MongoFavsDBController : public FavsDBController
{
	Q_OBJECT
public:
	///Имя БД
	static const QString mon_db_name;
	/**
	*	\brief Конструктор класса MongoUsersDBController
	*	\param parent - родительский объект
	*/
	MongoFavsDBController(QObject* parent = 0);
	/**
	*	\brief Деструктор класса MongoUsersDBController
	*/
	~MongoFavsDBController();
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
	bool insertFavsData(int userId, QString favScriptPath);
	/**
	*	\brief Обновление данных существующего пользователя в БД
	*	\param userId - ID пользователя
	*	\param firstName - имя
	*	\param middleName - отчество
	*	\param lastName - фамилия
	*	\param tabNumber - табельный номер
	*	\param organization - организация
	*	\param department - отдел
	*	\param subdivision - подразделение
	*	\param accesss_rigts - права доступа
	*	\return Флаг успешности изменения данных пользователя
	*/
	bool removeFavsData(int userId, QString favScriptPath);
	QStringList getUserFavsScripts(int userId);
private:
	///Объект интерфейса для управления БД пользователей
	std::shared_ptr<MongoFavsDBInterface> FavsBDInterface;
};

#endif // MONGOFAVSDBCONTROLLER_H