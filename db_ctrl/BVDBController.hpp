#ifndef BVDBCONTROLLER_H
#define BVDBCONTROLLER_H

#include "CommonDBController.h"

#include <QString>
#include <QObject>
#include <exception>
#include <list>
#include <string>
#include <functional>

struct MsgFromBVDB : public MsgFromDB
{
	MsgFromBVDB(long long _time_stamp = 0, unsigned short _bv = 0, long long _utc = 0)
	: time_stamp(_time_stamp), bv(_bv), utc(_utc)
	{}
	long long time_stamp = 0;
	unsigned short bv = 0;
	long long utc = 0;
};

typedef std::function<void(const std::list<MsgFromBVDB>& msg_list)> BVDBCallback;

/**
*!\class BVDBCtrl
*	\brief Управление БД БВ
*
*/
class BVDBController : public CommonDBController
{
public:
	BVDBController(int _read_delay) : CommonDBController(_read_delay) {}

	/**
	*	\brief Запись значения БВ в базу
	*	\param time_stamp - метка времени прихода БВ
	*	\param bv - значение БВ в числе дискретов
	*	\param utc - значение UTC в формате time_t
	*/
	virtual bool insertBVData(long long time_stamp, unsigned short bv, long long utc) = 0;
	// Возвращает MSG с bv и utc по МСК.
	virtual MsgFromBVDB getBVbyDT(long long dt) = 0;
	virtual QStringList getDTbyBV(QString query) = 0;
	virtual QStringList getDTbyBV(int BV1, int BV2) = 0;
};

#endif // MAINSERVERDBCONTROLLER_H