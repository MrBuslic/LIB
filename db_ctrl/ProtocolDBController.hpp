#ifndef PROTOCOLDBCONTROLLER_H
#define PROTOCOLDBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"

struct MsgFromProtocolDB
{
	MsgFromProtocolDB(qint64 _dt = 0, QString _msg = "", unsigned short _bv = 0)
	:dt(_dt), msg(_msg), bv(_bv)
	{}
	qint64 dt = 0;
	QString msg = "";
	unsigned short bv = 0;
};
Q_DECLARE_METATYPE(MsgFromProtocolDB);


class ProtocolDBController : public CommonDBController
{
public:
	ProtocolDBController(int _read_delay) : CommonDBController(_read_delay) {}

	virtual bool insertProtocolData(QString _msg, qint64 dt = 0) = 0;

	virtual bool insertProtocolDataArr(const std::vector<MsgFromProtocolDB> msg_list) = 0;
};

#include "mongo/MongoProtocolDBController.h"

#endif // PROTOCOLDBCONTROLLER_H