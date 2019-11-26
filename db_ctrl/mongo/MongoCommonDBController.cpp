#include "MongoCommonDBController.h"
#include "MongoBVDBController.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>
#include <qdebug.h>
#include "instruments.h"


MongoCommonDBController::MongoCommonDBController(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoController(_settings_path, parent), db_name(_db_name), db_rus_name(_db_rusname), useBV(true)
{
	QFile::remove(settings.fileName());
	
}


MongoViewerDBController::MongoViewerDBController(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController(_settings_path, _db_name, _db_rusname, parent)
{
	BVController = std::dynamic_pointer_cast<BVDBController>(std::shared_ptr<MongoBVDBController>(new MongoBVDBController()));
}

MongoViewerDBController::~MongoViewerDBController()
{
	BVController.reset();
}


bool MongoCommonDBController::isConnected()
{
	return isStillConnected();
}

bool MongoCommonDBController::tryConnect(QString col_name, QString bd_ip, bool create)
{
	QMutexLocker lock(&conn_mtx);
	bool res = false;
	emit changeProgressMsg(10, "Подключаюсь к БД " + db_rus_name);
	if (connectToDB(db_name, bd_ip))
	{
		int pos_col_list = 0;
		std::list<std::string> col_list = getCollectionList(db_name);

		if (col_list.empty()&&!create)
			return false;

		if (col_name.isEmpty())
		{
			if (create)
			{
				col_name = genColNameForCurDB();
			}
			else
			{
				col_name = QString::fromStdString(col_list.back());
				if (col_name == "system.js")
				{
					col_list.pop_back();
					if (col_list.size() > 0)
					{

						col_name = QString::fromStdString(col_list.back());
					}
					else return false;
				}
			}
		}

		qDebug() << db_name << " " << col_name;
		res = setCurrentCollection(col_name);

		setStartPosition(col_name);
	}
	if (!res)
		emit changeProgressMsg(0, "Ошибка подключения к БД " + db_rus_name);
	return res;
}

bool MongoViewerDBController::tryConnect(QString col_name, QString bd_ip, bool create)
{
	QMutexLocker lock(&conn_mtx);
	bool res = false;
	emit changeProgressMsg(10, "Подключаюсь к БД " + db_rus_name);
	if (connectToDB(db_name, bd_ip))
	{
		int pos_col_list = 0;
		std::list<std::string> col_list = getCollectionList(db_name);

		if (col_list.empty()&&!create)
			return false;

		if (col_name.isEmpty())
		{
			if (create)
			{
				col_name = genColNameForCurDB();
			}
			else
			{
				col_name = QString::fromStdString(col_list.back());
				if (col_name == "system.js")
				{
					col_list.pop_back();
					if (col_list.size() > 0)
					{

						col_name = QString::fromStdString(col_list.back());
					}
					else return false;
				}
			}
		}
		qDebug() << db_name << " " << col_name;
		res = setCurrentCollection(col_name);

		setStartPosition(col_name);
		emit changeProgressMsg(20, "Подключаюсь к БД БВ");
		if (BVController->tryConnect(col_name, instr::GetIpFromSettings("BV_bd")))
		{
			emit changeProgressMsg(0, "Завершено");
			return res;
		}
	}
	if (!res)
		emit changeProgressMsg(0, "Ошибка подключения к БД " + db_rus_name);
	else
		emit changeProgressMsg(0, "Ошибка подключения к БД БВ");
	return false;
}

void MongoCommonDBController::readDataFromDBQuery(QList<QMap<QString, QVariant> > *queryList)
{
	try
	{
		QMutexLocker lock(&mtx);
		last_block.clear();
		QString query_str = msgToQuery(queryList);
		getNewRecords(last_block, query_str, INTERVAL_DATA_SIZE);
		if (last_block.empty())
			return;
		std::vector<QVariant> msg_list;

		foreach(const mongo::BSONObj& obj, last_block)
			msg_list.push_back(convertObjToMsg(obj));



		addIntervalDataBlock(msg_list);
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

void MongoCommonDBController::readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh)
{
	QMutexLocker lock(&mtx);
	
	rezhim = rezh;
	QString query_str = msgToQuery(queryList);

	if (needCount)
	{
		emit changeProgressMsg(30, "Запрашиваю количество данных из БД " + db_rus_name);
		count = getCountRecords(query_str);
	}

	emit changeProgressMsg(35, "Запрашиваю данные из БД "+db_rus_name);
	
	start_pos = _start_pos;
	block_size = _block_size;
	last_block.clear();
	if (!block_size)
		return;

	testTime.start();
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

QString MongoCommonDBController::getQueryString(QList<QMap<QString, QVariant> > *list)
{
	QMutexLocker lock(&mtx);
	return msgToQuery(list);
	
}

void MongoCommonDBController::getCountRec(QList<QMap<QString, QVariant> > *queryList)
{
	emit changeProgressMsg(30, "Запрашиваю количество данных из БД " + db_rus_name);
	QMutexLocker lock(&mtx);
	QString query_str = msgToQuery(queryList);
	count = getCountRecords(query_str);

}

void MongoCommonDBController::synchronize(QList<QMap<QString, QVariant> > *queryList)
{
	QMutexLocker lock(&mtx);
	QString query_str = msgToQuery(queryList);
	int tmp_count = getCountRecords(query_str);
	emit synchronizeFinished(tmp_count);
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

std::vector<QVariant> MongoCommonDBController::getDataBlock()
{
	QMutexLocker lock(&mtx);
	msgVector.clear();
	msgVector.resize(last_block.size());
	int ind = 0;
	foreach(const mongo::BSONObj& obj, last_block)
	{
		msgVector[ind] = convertObjToMsg(obj);
		ind++;
		QCoreApplication::processEvents();
	}
	qDebug("Time readBlockData : %d ms", testTime.elapsed());
	return msgVector;
}

void MongoCommonDBController::readDataFromDB()
{
	try
	{
		std::vector<mongo::BSONObj> ret_vect;
		getNewRecords(ret_vect);
		if (ret_vect.empty())
			return;

		std::vector<QVariant> msg_list;

		foreach(mongo::BSONObj obj, ret_vect)
			msg_list.push_back(convertObjToMsg(obj));

		process(msg_list);

		saveLastData();
	}
	catch (std::exception& e)
	{
		emit error(e.what());
	}
}