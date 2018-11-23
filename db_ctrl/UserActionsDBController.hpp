#ifndef USERACTIONSDBCONTROLLER_H
#define USERACTIONSDBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <QDateTime>
#include <QFile>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"

/// -- Перечисление типов событий.
enum ACTION_TYPE
{
	/// -- Фиксация скрипта;
	SCRIPT_COMMIT = 0,
	/// -- Удаление скрипта;
	SCRIPT_DEL,
	/// -- Запуск скрипта;
	SCRIPT_RUN,
	/// -- Метка для журнала.
	LOG_STAMP
};

/// -- Структура данных обновления.
struct ItemUpdate
{
	/// -- Конструктор по-умолчанию;
	ItemUpdate() :user_id(0), update_time(QDate(0, 0, 0), QTime(0, 0)) {}
	/**
	*	\brief -- Конструктор с параметрами;
	*	\param _user_id -- ID пользователя;
	*	\param _update_time -- время обновления.
	*/
	ItemUpdate(int _user_id, QDateTime _update_time) :user_id(_user_id), update_time(_update_time) {}
	/// -- ID пользователя;
	int user_id;
	/// -- Время обновления.
	QDateTime update_time;
};

/// -- Структура с данными по скрипту.
struct ScriptInfo
{
	/**
	*	\brief -- Конструктор;
	*	\param script_name -- имя скрипта.
	*/
	ScriptInfo(QString script_name) : script_file(script_name), commit_update(), last_launch(){}
	/// -- Копирующий конструктор;
	ScriptInfo(const ScriptInfo &other) : script_file(other.script_file), commit_update(other.commit_update), last_launch(other.last_launch){}
	/// -- Имя скрипта;
	QString script_file;
	/// -- Данные последней фиксации;
	ItemUpdate commit_update;
	/// -- Дфнные последнего запуска.
	ItemUpdate last_launch;
};


/// -- Структура сообщений для БД событий.
struct MsgFromUserActionsDB
{
	/**
	*	\brief -- Конструктор;
	*	\param _dt -- метка времени;
	*	\param _action_code -- код действия;
	*	\param _user_id -- ID пользователя;
	*	\param _data -- данные события.
	*/
	MsgFromUserActionsDB(long long _dt = 0, int _action_code = 0, int _user_id = 0, QString _data = "") :
		dt(_dt), action_code((ACTION_TYPE)_action_code), user_id(_user_id), data(_data) {}
	/// -- Метка времени;
	long long dt;
	/// -- Код действия;
	ACTION_TYPE action_code;
	/// -- ID пользователя;
	int user_id;
	/// -- Данные события.
	QString data;
};
Q_DECLARE_METATYPE(MsgFromUserActionsDB);

/**
*!\class UserActionsDBController
*	\brief -- Управление БД событий.
*
*/
class UserActionsDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	UserActionsDBController(int _read_delay) : CommonDBController(_read_delay) {}

	/**
	*	\brief -- Запись события в базу;
	*	\param action_code -- тип события;
	*	\param user_id -- id пользователя;
	*	\param data -- строка с данными. для скриптов - имя скрипта;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt = 0) = 0;
	/**
	*	\brief -- Получение данных о скрипте;
	*	\param script_name -- имя скрипта;
	*	\return -- данные о фиксации и запуске скрипта.
	*/
	virtual ScriptInfo getScriptInfo(QString script_name) = 0;
	/**
	*	\brief -- Получение списка последних запущенных скриптов.
	*	\return -- список последних запущенных скриптов.
	*/
	virtual QList<ScriptInfo> getRecentProcesses() = 0;
};

#include "mongo/MongoUserActionsDBController.h"
#include "mongo_v3/MongoUserActionsDBController_v3.h"
#endif // USERACTIONSDBCONTROLLER_H