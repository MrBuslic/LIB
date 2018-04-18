#ifndef MONGOBVDBCONTROLLER_H
#define MONGOBVDBCONTROLLER_H

#include "mongo_controller.h"
#include "../BVDBController.hpp"
#include "MongoCommonDBController.h"
#include <qtimer.h>
#include <qsettings.h>
#include <QDateTime>


class MongoBVDBInterface : public MongoCommonDBController
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoBVDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);


	QVariant convertObjToMsg(const mongo::BSONObj& obj);
	MsgFromBVDB convertObjToMsgBV(const mongo::BSONObj& obj);
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
	//	std::vector<MsgFromBVDB> BVvector;
	/**
	*	\brief Запись значения БВ в базу
	*	\param time_stamp - метка времени прихода БВ
	*	\param bv - значение БВ в числе дискретов
	*	\param utc - значение UTC в формате time_t
	*/
	virtual bool insertBVData(long long time_stamp, unsigned short bv, long long utc);
	// Возвращает MSG с bv и utc по МСК.
	virtual MsgFromBVDB getBVbyDT(long long dt);
	virtual QStringList getDTbyBV(QString query);
	virtual QStringList getDTbyBV(int BV1, int BV2);

};

/**
*!\class MonitorDBReader
*	\brief Управление БД монитора
*
*/
class MongoBVDBController : public BVDBController
{
	Q_OBJECT
public:
	static const QString mon_db_name;

	/**
	*	\brief Конструктор класса MonitorDBReader
	*	\param parent - родительский объект
	*/
	MongoBVDBController(QObject* parent = 0);

	/**
	*	\brief Запись значения БВ в базу
	*	\param time_stamp - метка времени прихода БВ
	*	\param bv - значение БВ в числе дискретов
	*	\param utc - значение UTC в формате time_t
	*/
	virtual bool insertBVData(long long time_stamp, unsigned short bv, long long utc);
	// Возвращает MSG с bv и utc по МСК.
	virtual MsgFromBVDB getBVbyDT(long long dt);
	virtual QStringList getDTbyBV(QString query);
	virtual QStringList getDTbyBV(int BV1, int BV2);
private:
	std::shared_ptr<MongoBVDBInterface> BVBDInterface;
};

#endif // MONGOBVDBCONTROLLER_H