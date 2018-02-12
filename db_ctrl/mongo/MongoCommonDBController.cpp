#include "MongoCommonDBController.h"
#include "MongoBVDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>


MongoCommonDBController::MongoCommonDBController(QString _settings_path, QString _db_name, QObject* parent)
: MongoController(_settings_path, parent), db_name(_db_name)
{
	QFile::remove(settings.fileName());
	BVController = std::dynamic_pointer_cast<BVDBController>(std::shared_ptr<MongoBVDBController>(new MongoBVDBController()));
}




void MongoCommonDBController::readDataFromDBQuery(QList<queryStruct*> *queryList)
{
	try
	{
		QMutexLocker lock(&mtx);
		last_block.clear();
		QString query_str = msgToQuery(queryList);
		getNewRecords(last_block, query_str);
		//if (last_block.empty())
		//	return;

		saveLastData();

		emit finishedReadDataBlock();
	}
	catch (std::exception& e)
	{
		emit error(e.what());
	}
}

void MongoCommonDBController::saveLastData()
{
	settings.setValue(last_id_key, lastReadID());
	settings.sync();
}

void MongoCommonDBController::setStartPosition(const QString& col_name)
{
	if (col_name == settings.value(col_name_key).toString())
		setLastID(settings.value(last_id_key).toString());

	///Сохраняем имя коллекции(таблицы) с которой работаем(нужно если упадет)
	settings.setValue(col_name_key, col_name);
	settings.sync();

}

void MongoCommonDBController::readBlockData(int _start_pos, int _block_size, QList<queryStruct*> *queryList, int rezh, bool BV)
{
	QMutexLocker lock(&mtx);
	emit chnageProgressMsg(30, "Запрашиваю количество данных");
	QString query_str = msgToQuery(queryList);
	count = getCountRecords(query_str);

	emit chnageProgressMsg(35, "Запрашиваю данные из БД");
	useBV = BV;
	start_pos = _start_pos;
	block_size = _block_size;
	last_block.clear();
	if (!block_size)
		return;

	testTime.start();
	rezhim = rezh;
	//	QString query_str = msgToQuery(queryList);
	getNRecords(last_block, start_pos, block_size, query_str, rezh);
	lock.unlock();
	emit finishedReadDataBlock();
}

int MongoCommonDBController::getCount()
{
	QMutexLocker lock(&mtx);
	return count;
}

void MongoCommonDBController::getCountRec(QList<queryStruct*> *queryList)
{
	emit chnageProgressMsg(30, "Запрашиваю количество данных");
	QMutexLocker lock(&mtx);
	QString query_str = msgToQuery(queryList);
	count = getCountRecords(query_str);

}

void MongoCommonDBController::getCollectionNames()
{
	QMutexLocker lock(&mtx);
	collectionList = getCollectionList(db_name);
}

std::list<std::string> MongoCommonDBController::getCollList()
{
	//QMutexLocker lock(&mtx);
	return collectionList;
}

bool MongoCommonDBController::setIpMon(QString ip_str)
{
	return true;
}

std::vector<MsgFromDB> MongoCommonDBController::getDataBlock()
{
	QMutexLocker lock(&mtx);
	msgVector.clear();
	foreach(const mongo::BSONObj& obj, last_block)
	{
		msgVector.push_back(convertObjToMsg(obj));
	}
	qDebug("Time readBlockData : %d ms", testTime.elapsed());
	return msgVector;
}