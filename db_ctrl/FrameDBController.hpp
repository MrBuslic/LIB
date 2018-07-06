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

enum FRAME_FLAGS
{
	KKS_FLAG = 1,
	DTK_FLAG = 2,
	KS_FLAG = 4
};

struct MsgFromFrameDB
{
	MsgFromFrameDB() {}
	qint64 dt = 0;
	QString label = "";
	QString folder = "";
	qint32 frame_num = 0;
	QString mode = "";
	QString arrays = "";
	qint32 kvit;
	bool kks = false;
	bool dtk = false;
	bool ks = false;
	qint32 kfk = 0;
	QString path = "";
	bool q10_exist = false;
	unsigned short bv = 0;
	QString kvit_string()
	{
		QString ret_str = "";
		if (kvit & 1)
			ret_str += "Õ≈“  œ» ";

		if (kvit & 2)
			ret_str += "ƒ¿  œ» ";

		if (kvit & 4)
			ret_str += "Õ≈“ —◊«  ";

		if (kvit & 8)
			ret_str += "ƒ¿ —◊«  ";
		return ret_str;
	}
};
Q_DECLARE_METATYPE(MsgFromFrameDB);

class FrameDBController : public CommonDBController
{
public:
	FrameDBController(int _read_delay) : CommonDBController(_read_delay) {}

	virtual bool insertFrameData(MsgFromFrameDB _msg, qint64 dt = 0) = 0;

};

#include "mongo/MongoFrameDBController.h"

#endif // FRAMEDBCONTROLLER_H