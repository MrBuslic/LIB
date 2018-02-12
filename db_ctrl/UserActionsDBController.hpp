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
#include "CommonDBController.hpp"
#include "mongo/MongoUserActionsDBCtrl.h"

enum ACTION_TYPE
{
	SCRIPT_COMMIT = 0,
	SCRIPT_DEL,
	SCRIPT_RUN,
	LOG_STAMP
};

struct ItemUpdate
{
	ItemUpdate() :user_id(0), update_time(QDate(0, 0, 0), QTime(0, 0)) {}
	ItemUpdate(int _user_id, QDateTime _update_time) :user_id(_user_id), update_time(_update_time) {}
	int user_id;
	QDateTime update_time;
};

struct ScriptInfo
{
	ScriptInfo(QString script_name) : script_file(script_name), commit_update(), last_launch(){}
	ScriptInfo(const ScriptInfo &other) : script_file(other.script_file), commit_update(other.commit_update), last_launch(other.last_launch){}

	QString script_file;
	ItemUpdate commit_update;
	ItemUpdate last_launch;
};

struct MsgFromUserActionsDB
{
	MsgFromUserActionsDB(long long _dt = 0, int _action_code = 0, int _user_id = 0, QString _data = "") :
		dt(_dt), action_code((ACTION_TYPE)_action_code), user_id(_user_id), data(_data) {}
	long long dt;
	ACTION_TYPE action_code;
	int user_id;
	QString data;
};

/**
*!\class MainSrvDBCtrl
*	\brief Управление БД монитора
*
*/
class UserActionsDBController : public CommonDBController<MsgFromUserActionsDB>
{
public:
	UserActionsDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	virtual bool tryConnect()
	{ 
		return false; 
	}
	/**
	*	\brief Запись события в базу
	*	\param action_code - тип события
	*	\param user_id - id пользователя
	*	\param data - строка с данными. для скриптов - имя скрипта
	*/
	virtual bool insertActionData(ACTION_TYPE action_code, int user_id, QString data, long long dt = 0) = 0;
	virtual ScriptInfo getScriptInfo(QString script_name) = 0;
	virtual QList<ScriptInfo> getRecentProcesses() = 0;
};

//struct MsgFromMainSrvDB
//{
//	MsgFromMainSrvDB(long long _dt = 0, int _tm_code = 0, double _value = 0.0)
//	: dt(_dt), tm_code(_tm_code), value(_value)
//	{}
//	long long dt = 0;
//	int tm_code = 0;
//	double value = 0.0;
//};

//typedef std::function<void(const std::list<MsgFromMainSrvDB>& msg_list)> MainSrvDBCallback;

//
//class UserActionsDBReader
//{
//public:
//	/**
//	*	\brief Подключение к БД
//	*	\return Флаг успешности подключения
//	*/
//	virtual bool tryConnect()
//	{
//		return false;
//	};
//	///Запуск таймера запроса новых сообщений
//	virtual void startRead(){};
//	///Остановка таймера запроса новых сообщений
//	virtual void stopRead(){};
//	/**
//	*	\brief Добавление функции обратного вызова в список
//	*	\param func - функция обратного вызова
//	*/
//	void addCallBack(MainSrvDBCallback& func)
//	{
//		QMutexLocker lock(&mtx);
//		callback_list.push_back(func);
//	};
//	///Очистка списка функций обратного вызова
//	void clearCallBackList()
//	{
//		QMutexLocker lock(&mtx);
//		callback_list.clear();
//	};
//	/**
//	*	\brief Установка начальной позиции чтения
//	*	\param col_name - имя текущей коллекции(таблицы)
//	*/
//	virtual void setCurrentTable(const QString& table_name){}
//protected:
//	void process(const std::list<MsgFromMainSrvDB>& msg_list)
//	{
//		QMutexLocker lock(&mtx);
//		foreach(MainSrvDBCallback func, callback_list)
//			func(msg_list);
//	}
//public slots:
//	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
//	virtual void readDataFromDB(){}
//private:
//	QMutex mtx;
//	///Список функций обратного вызова
//	QList<MainSrvDBCallback> callback_list;
//};

#endif // USERACTIONSDBCONTROLLER_H