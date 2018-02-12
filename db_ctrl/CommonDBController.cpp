
#include "CommonDBController.h"

void CommonDBController::startRead()
{
	timer.start(bd_read_delay);
}

void CommonDBController::stopRead()
{
	timer.stop();
}
/**
*	\brief Добавление функции обратного вызова в список
*	\param func - функция обратного вызова
*/
void CommonDBController::addCallBack(DBCallback& func)
{
	QMutexLocker lock(&callback_mtx);
	callback_list.push_back(func);
}
///Очистка списка функций обратного вызова
void CommonDBController::clearCallBackList()
{
	QMutexLocker lock(&callback_mtx);
	callback_list.clear();
}
///Обработка списка сообщений
void CommonDBController::process(const std::list<MsgFromDB>& msg_list)
{
	QMutexLocker lock(&callback_mtx);
	foreach(DBCallback func, callback_list)
		func(msg_list);
}
