#ifndef MAINSERVERDBCONTROLLER_H
#define MAINSERVERDBCONTROLLER_H

#include "mongo_controller.h"

/**
*!\class MainSrvDBCtrl
*	\brief Управление БД
*
*/
class MainSrvDBCtrl : public MongoController
{
public:
	///Имя БД
	static const QString main_srv_db_name;
	/**
	*	\brief Конструктор класса MainSrvDBCtrl
	*	\param parent - родительский объект
	*/
	MainSrvDBCtrl(QObject* parent = 0);
	/**
	*	\brief Подключение к БД
	*	\return Флаг успешности подключения
	*/
	bool tryConnect();

};

#endif // MAINSERVERDBCONTROLLER_H