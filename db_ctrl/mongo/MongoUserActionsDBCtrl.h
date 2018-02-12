#ifndef MONGOUSERACTIONSDBCTRL_H
#define MONGOUSERACTIONSDBCTRL_H

#include "mongo_controller.h"
#include "../UserActionsDBController.hpp"
#include <QSettings>
#include <QTimer>
/**
*!\class MainSrvDBCtrl
*	\brief Управление БД
*
*/
class MongoUserActionsDBCtrl : public MongoController, public UserActionsDBController
{
public:
	///Имя БД
	static const QString user_actions_db_name;
	/**
	*	\brief Конструктор класса MainSrvDBCtrl
	*	\param parent - родительский объект
	*/
	MongoUserActionsDBCtrl(QObject* parent = 0);
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	bool tryConnect();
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


//
///**
//*!\class MongoMainSrvDBReader
//*	\brief Управление БД монитора
//*
//*/
//class MongoMainSrvDBReader : public MongoController, public MainSrvDBReader
//{
//	Q_OBJECT
//public:
//	///Время задержки опроса БД на наличие новых записей
//	static const int read_delay;
//	/**
//	*	\brief Конструктор класса MongoMainSrvDBReader
//	*	\param parent - родительский объект
//	*/
//	MongoMainSrvDBReader(QObject* parent = 0);
//	/**
//	*	\brief Подключение к БД
//	*	\return Флаг успешности подключения
//	*/
//	bool tryConnect();
//	///Запуск таймера запроса новых сообщений
//	void startRead();
//	///Остановка таймера запроса новых сообщений
//	void stopRead();
//	/**
//	*	\brief Установка начальной позиции чтения
//	*	\param col_name - имя текущей коллекции(таблицы)
//	*/
//	void setStartPosition(const QString& col_name);
//	MsgFromMainSrvDB convertObjToMsg(const mongo::BSONObj& obj);
//	public slots:
//	///Слот запроса и обработки новых сообщений(вызывается по таймеру)
//	void readDataFromDB();
//	private slots:
//	///Сохраняет информации о последней прочитанной записи
//	void saveLastData();
//private:
//	///Таймер запроса и обработки новых сообщений
//	QTimer timer;
//	///Название записи в настройках для индентификатора последнего прочитанного сообщения
//	static const QString last_id_key;
//	///Название записи в настройках для имени коллекции на которой завершилась работа
//	static const QString col_name_key;
//	///Вспомогательные данные (настройки)
//	QSettings settings;
//};

#endif // MONGOUSERACTIONSDBCTRL_H