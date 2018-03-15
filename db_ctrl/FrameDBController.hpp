#ifndef FRAMEDBCONTROLLER_H
#define FRAMEDBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"

struct MsgFromFrameDB
{
	MsgFromFrameDB(qint64 _dt = 0, QString _msg = "", unsigned short _bv = 0)
	:dt(_dt), msg(_msg), bv(_bv)
	{}
	qint64 dt = 0;
	QString msg = "";
	unsigned short bv = 0;
};
Q_DECLARE_METATYPE(MsgFromFrameDB);


class FrameDBController : public CommonDBController
{
public:
	FrameDBController(int _read_delay) : CommonDBController(_read_delay) {}

	virtual bool insertFrameData(QString _msg, qint64 dt = 0) = 0;

	virtual bool insertFrameDataArr(const std::vector<MsgFromFrameDB> msg_list) = 0;
};

#include "mongo/MongoFrameDBController.h"

#endif // FRAMEDBCONTROLLER_H