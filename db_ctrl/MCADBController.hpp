#ifndef MCADBCONTROLLER_H
#define MCADBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"

struct MsgFromMCADB : public MsgFromDB
{
	MsgFromMCADB(long long _dt = 0, int _tm_code = 0, double _value = 0.0, unsigned short _bv = 0)
	: dt(_dt), tm_code(_tm_code), value(_value), bv(_bv)
	{}
	long long dt = 0;
	int tm_code = 0;
	double value = 0.0;
	unsigned short bv = 0;
};
Q_DECLARE_METATYPE(MsgFromMCADB);

/**
*!\class MainSrvDBCtrl
*	\brief Управление БД монитора
*
*/
class MCADBController : public CommonDBController
{
public:
	MCADBController(int _read_delay) : CommonDBController(_read_delay) {}

	/**
	*	\brief Запись значения ТМ в базу
	*	\param tm_code - номер ТМ
	*	\param value - значение
	*/
	virtual bool insertTMData(int tm_code, const QVariant& value) = 0;
	/**
	*	\brief Запись значения ТМ в базу
	*	\param tm_code - номер ТМ
	*	\param value - значение
	*/
	virtual QVariant getTMData(int tm_code) = 0;
};

#include "mongo/MongoMCADBController.h"

#endif // MCADBCONTROLLER_H