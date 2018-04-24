#ifndef MONGOUSERACTIONSDBCTRL_H
#define MONGOUSERACTIONSDBCTRL_H

#include "mongo_controller.h"
#include "../UserActionsDBController.hpp"
#include "MongoCommonDBController.h"
#include <QSettings>
#include <QTimer>
/**
*!\class MainSrvDBCtrl
*	\brief Управление БД
*
*/
class MongoUserActionsDBInterface : public MongoCommonDBController
{
public:
	/**
	*	\brief Конструктор класса MainSrvDBCtrl
	*	\param parent - родительский объект
	*/
	MongoUserActionsDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);

	QVariant convertObjToMsg(const mongo::BSONObj& obj);
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);

	/**
	*	\brief Запись события в базу
	*	\param action_code - тип события
	*	\param user_id - id пользователя
	*	\param data - строка с данными. для скриптов - имя скрипта
	*/
	bool insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt = 0);

	ScriptInfo getScriptInfo(QString script_name);
	QList<ScriptInfo> getRecentProcesses();
};


/**
*!\class MainSrvDBCtrl
*	\brief Управление БД
*
*/
class MongoUserActionsDBController : public UserActionsDBController
{
public:
	///Имя БД
	static const QString user_actions_db_name;
	/**
	*	\brief Конструктор класса MainSrvDBCtrl
	*	\param parent - родительский объект
	*/
	MongoUserActionsDBController(QObject* parent = 0);
	/**
	*	\brief Запись события в базу
	*	\param action_code - тип события
	*	\param user_id - id пользователя
	*	\param data - строка с данными. для скриптов - имя скрипта
	*/
	bool insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt = 0);

	ScriptInfo getScriptInfo(QString script_name);
	QList<ScriptInfo> getRecentProcesses();
private:
	std::shared_ptr<MongoUserActionsDBInterface> UserActionsBDInterface;
};
#endif // MONGOUSERACTIONSDBCTRL_H