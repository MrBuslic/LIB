#include "MongoFrameDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

const QString MongoFrameDBController::mon_db_name = "frame_db";

MongoFrameDBInterface::MongoFrameDBInterface(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoViewerDBController(_settings_path, _db_name, _db_rusname, parent)
{

}

MongoFrameDBController::MongoFrameDBController(QObject* parent)
: FrameDBController(MongoController::read_delay)
{
	FrameBDInterface = std::shared_ptr<MongoFrameDBInterface>(new MongoFrameDBInterface(QCoreApplication::applicationDirPath() + "/framedb_set.conf", MongoFrameDBController::mon_db_name, "Кадровая информация", parent));
	BDInterface = std::dynamic_pointer_cast<CommonDBInterface>(FrameBDInterface);

	connect(FrameBDInterface.get(), &MongoCommonDBController::finishedReadDataBlock, this, &CommonDBController::finishedReadDataBlock);
	connect(FrameBDInterface.get(), &MongoCommonDBController::changeProgressMsg, this, &CommonDBController::changeProgressMsg);
	connect(FrameBDInterface.get(), &MongoCommonDBController::synchronizeFinished, this, &CommonDBController::synchronizeFinished);
	connect(FrameBDInterface.get(), &MongoController::error, this, &CommonDBController::error);
}

MongoFrameDBController::~MongoFrameDBController()
{

}

QVariant MongoFrameDBInterface::convertObjToMsg(const mongo::BSONObj& obj)
{
	QTime testTime2;
	testTime2.start();

	MsgFromFrameDB msg;
	MsgFromBVDB msg_BV;
	msg.dt = obj.getField("dt").numberLong();
	msg.folder = obj.getStringField("folder");
	msg.frame_num = obj.getIntField("frame_num");
	msg.mode = obj.getStringField("mode");
	msg.arrays = obj.getStringField("arrays");
	msg.kvit = obj.getIntField("kvit");
	qint8 frame_flags = obj.getIntField("frame_flags");
	msg.kks = ((frame_flags & KKS_FLAG) != 0);
	msg.dtk = ((frame_flags & DTK_FLAG) != 0);
	msg.ks = ((frame_flags & KS_FLAG) != 0);
	msg.kfk = obj.getIntField("kfk");
	msg.path = obj.getStringField("path");

	///TODO FIX
	msg.label = "ШВ";

	if (useBV)
	{

		QTime testTime3;
		testTime3.start();
		msg_BV = BVController->getBVbyDT(msg.dt);
		//qDebug("Time to bv_query: %d ms", testTime3.elapsed());
		msg.bv = msg_BV.bv;
	}

	return QVariant::fromValue(msg);
}

QString MongoFrameDBInterface::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

		if (queryList->at(i).contains("MSK1"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK1"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			//tmp_time *= 1000;
			stackQuery += QString("{dt:{$gte: %1}},").arg(QString::number(tmp_time));
		}
		if (queryList->at(i).contains("MSK2"))
		{
			qint64 tmp_time = QDateTime::fromString(queryList->at(i)["MSK2"].toString(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
			//tmp_time *= 1000;
			stackQuery += QString("{dt:{$lte: %1}},").arg(QString::number(tmp_time));
		}
		QString last_id = getLastId();

		switch (rezhim)
		{
		case 1:
			if (last_id.isEmpty())
				last_id = "ObjectId(\"000000000000000000000000\")";
			stackQuery += QString("{_id:{$gt:%1}}").arg(last_id);
			stackQuery = QString("{$and:[%1]},").arg(stackQuery);
			andQuery += stackQuery;
			break;
		case 2:
			// Замедляет работу
			//if (last_id.isEmpty())
			//	last_id = "ObjectId(\"FFFFFFFFFFFFFFFFFFFFFFFF\")";
			//stackQuery += QString("{_id:{$lt:%1}}").arg(last_id);
			//stackQuery = QString("{$and:[%1]},").arg(stackQuery);
			//andQuery += stackQuery;
			break;
		default:
			if (!stackQuery.isEmpty())
			{
				stackQuery.remove(stackQuery.size() - 1, 1); //удалить последнюю запятую
				stackQuery = QString("{$and:[%1]},").arg(stackQuery);
				andQuery += stackQuery;
			}
		}

	}
	if (!andQuery.isEmpty())
	{
		andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
		query = QString("$or:[%1]").arg(andQuery);
	}
	query = QString("{%1}").arg(query);
	qDebug(query.toStdString().c_str());
	return query;
}


bool MongoFrameDBInterface::insertFrameData(MsgFromFrameDB _msg, qint64 dt)
{
	mongo::BSONObjBuilder builder;
	qint8 frame_flags = 0;
	if (_msg.kks)
		frame_flags += KKS_FLAG;
	if (_msg.dtk)
		frame_flags += DTK_FLAG;
	if (_msg.ks)
		frame_flags += KS_FLAG;

	builder << "dt" << ((dt == 0) ? ((long long)(QDateTime::currentMSecsSinceEpoch())) : dt)
		<< "folder" << _msg.folder.toStdString()
		<< "frame_num" << _msg.frame_num
		<< "mode" << _msg.mode.toStdString()
		<< "arrays" << _msg.arrays.toStdString()
		<< "kvit" << _msg.kvit
		<< "frame_flags" << frame_flags
		<< "kfk" << _msg.kfk
		<< "path" << _msg.path.toStdString();

	return insertData(builder.obj());
}





bool MongoFrameDBController::insertFrameData(MsgFromFrameDB _msg, qint64 dt)
{
	return FrameBDInterface->insertFrameData(_msg, dt);
}

