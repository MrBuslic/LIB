#ifndef AIKDBCONTROLLER_H
#define AIKDBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"

/// -- Структура сообщений для БД ТМ АИК.
struct MsgFromAIKDB
{
	/**
	*	\brief -- Конструктор;
	*	\param _dt -- метка времени;
	*	\param _tm_code -- код сигнала;
	*	\param _value -- значение;
	*	\param _bv -- бортовое время.
	*/
	MsgFromAIKDB(long long _dt = 0, int _tm_code = 0, double _value = 0.0, unsigned short _bv = 0)
	: dt(_dt), tm_code(_tm_code), value(_value), bv(_bv)
	{}
	/// -- Метка времени;
	long long dt = 0;
	/// -- Код сигнала;
	int tm_code = 0;
	/// -- Значение;
	double value = 0.0;
	/// -- Бортовое время.
	unsigned short bv = 0;
};
Q_DECLARE_METATYPE(MsgFromAIKDB);

/**
*!\class MainSrvDBCtrl
*	\brief -- Управление БД АИК.
*
*/
class AIKDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	AIKDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Запись значения ТМ в базу;
	*	\param tm_code -- код сигнала;
	*	\param value -- значение;
	*	\return -- признак успешности добавления данных.
	*/
	virtual bool insertTMData(int tm_code, const QVariant& value) = 0;
	/**
	*	\brief -- Чтение ТМ сигнала из БД АИК.
	*	\param tm_code -- код сигнала;
	*	\return -- значение ТМ.
	*/
	virtual QVariant getTMData(int tm_code) = 0;
};

#include "mongo/MongoAIKDBController.h"
#include "mongo_v3/MongoAIKDBController_v3.h"

#endif // AIKDBCONTROLLER_H