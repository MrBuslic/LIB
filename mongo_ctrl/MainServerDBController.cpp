#include "MainServerDBController.h"

const QString MainSrvDBCtrl::main_srv_db_name = "main_srv_db_name";

MainSrvDBCtrl::MainSrvDBCtrl(QObject* parent)
	: MongoController(parent)
{
	
}


bool MainSrvDBCtrl::tryConnect()
{
	bool res = connectToDB(main_srv_db_name);
	res &= setCurrentCollection(genColNameFroCurDB());

	return res;
}
