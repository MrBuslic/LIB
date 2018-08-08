#ifndef MONGOUSERACTIONSDBCTRL_H
#define MONGOUSERACTIONSDBCTRL_H

#include "mongo_controller.h"
#include "../UserActionsDBController.hpp"
#include "MongoCommonDBController.h"
#include <QSettings>
#include <QTimer>
/**
*!\class MongoUserActionsDBInterface
*	\brief -- Интерфейс связи с БД действий пользователей.
*
*/
class MongoUserActionsDBInterface : public MongoCommonDBController
{
public:
	/**
	*	\brief -- Конструктор класса MongoUserActionsDBInterface;
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoUserActionsDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertObjToMsg(const mongo::BSONObj& obj);
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);

	/**
	*	\brief -- Запись события в базу;
	*	\param action_code -- тип события;
	*	\param user_id -- id пользователя;
	*	\param data -- строка с данными. для скриптов - имя скрипта;
	*	\return -- признак успешности добавления данных.
	*/
	bool insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt = 0);
	/**
	*	\brief -- Получение данных о скрипте;
	*	\param script_name -- имя скрипта;
	*	\return -- данные о фиксации и запуске скрипта.
	*/
	ScriptInfo getScriptInfo(QString script_name);
	/**
	*	\brief -- Получение списка последних запущенных скриптов.
	*	\return -- список последних запущенных скриптов.
	*/
	QList<ScriptInfo> getRecentProcesses();
};


/**
*!\class MongoUserActionsDBController
*	\brief -- Управление БД действий пользователей.
*
*/
class MongoUserActionsDBController : public UserActionsDBController
{
public:
	/// -- Имя БД;
	static const QString user_actions_db_name;
	/**
	*	\brief -- Конструктор класса MongoUserActionsDBController;
	*	\param parent -- родительский объект.
	*/
	MongoUserActionsDBController(QObject* parent = 0);
	/**
	*	\brief -- Запись события в базу;
	*	\param action_code -- тип события;
	*	\param user_id -- id пользователя;
	*	\param data -- строка с данными. для скриптов - имя скрипта;
	*	\return -- признак успешности добавления данных.
	*/
	bool insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt = 0);
	/**
	*	\brief -- Получение данных о скрипте;
	*	\param script_name -- имя скрипта;
	*	\return -- данные о фиксации и запуске скрипта.
	*/
	ScriptInfo getScriptInfo(QString script_name);
	/**
	*	\brief -- Получение списка последних запущенных скриптов.
	*	\return -- список последних запущенных скриптов.
	*/
	QList<ScriptInfo> getRecentProcesses();
private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoUserActionsDBInterface> UserActionsBDInterface;
};
#endif // MONGOUSERACTIONSDBCTRL_H