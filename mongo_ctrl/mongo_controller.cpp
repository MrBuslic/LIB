#include "mongo_controller.h"

#include <boost/exception/diagnostic_information.hpp>
#include <boost/exception/exception.hpp>

#include <qdatetime.h>
#include <exception>

MongoSingleton* MongoSingleton::_instance = 0;
QMutex* MongoSingleton::mutex = new QMutex();
MongoSingleton::MongoSingleton()
{

}

MongoSingleton::~MongoSingleton()
{
	delete mutex;
}


MongoSingleton* MongoSingleton::Instance()
{
	QMutexLocker lock(mutex);
	if (_instance == 0)
		_instance = new MongoSingleton;
	return _instance;
}

MongoController::MongoController(QObject* parent) 
	: db_connect(NULL), last_id(""), ns(""),
	new_records_count(0), cur_rec_readed(0),
	cur_server("")
{
	MongoSingleton::Instance();
}

MongoController::~MongoController()
{
	disconnectFromDB();
	//mongo::client::shutdown();
}

void MongoController::disconnectFromDB()
{
	if (db_connect != NULL)
	{
		delete db_connect;
		db_connect = nullptr;
	}
	new_records_count = 0;
}

std::string MongoController::fullColName(const QString& col_name)
{
	return QString("%1.%2").arg(db_name).arg(col_name).toStdString();
}

bool MongoController::connectToDB(const QString& database_name, const QString& socket)
{
	QString err_msg = "Ошибка подключения к БД: ";
	try
	{
		//system("taskkill /IM mongod.exe /F");
		db_name = database_name;
		disconnectFromDB();
		db_connect = new mongo::DBClientConnection(true);
		cur_server = socket.isEmpty() ? "localhost" : socket.toStdString();

		std::string internal_rr_msg;

		if (!db_connect->connect(cur_server, internal_rr_msg))
			throw std::runtime_error(internal_rr_msg.c_str());

		return true;

	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + QString(boost::diagnostic_information(exp).c_str()));
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + QString(exp.what()));
	}
	return false;
}

bool MongoController::hasCollection(const QString& col_name)
{
	try
	{
		if (db_connect == NULL)
			throw std::runtime_error("Ошибка: отсутствует подключение к БД");

		std::list<std::string> cols = db_connect->getCollectionNames(db_name.toStdString());
		return (std::find(cols.begin(), cols.end(), col_name.toStdString()) != cols.end());
	}
	catch (boost::exception& exp)
	{
		emit error(boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(exp.what());
	}
	return false;
}

std::list<std::string> MongoController::getCollectionList()
{
	QMutexLocker lock(&mtx);
	std::list<std::string> collectionList = db_connect->getCollectionNames(db_name.toStdString());
	collectionList.sort();
	return collectionList;
}

bool MongoController::createCollection(QString col_name)
{
	QString err_msg = "Ошибка создания таблицы БД: ";
	try
	{
		if (!hasCollection(col_name))
		{
			bool res = db_connect->createCollection(fullColName(col_name));
			std::string last_err = db_connect->getLastError();
			return res;
		}
		return true;
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	return false;
}

bool MongoController::removeCollection(QString col_name)
{
	QString err_msg = "Ошибка удаления таблицы БД: ";
	try
	{
		if (hasCollection(col_name))
			return db_connect->dropCollection(fullColName(col_name));

		return true;
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	return false;
}

bool MongoController::setCurrentCollection(const QString& col_name)
{
	bool res = true;
	if (cur_col == col_name)
		return res;

	cur_col = col_name;
	if (!hasCollection(col_name))
		res = createCollection(col_name);

	ns = fullColName(cur_col);

	QMutexLocker lock(&mtx);
	if (db_connect)
	{
		if (last_id.empty())
			new_records_count = db_connect->count(ns);
	}
	return res;
}


bool MongoController::insertData(const mongo::BSONObj & data)
{
	QMutexLocker lock(&mtx);
	QString err_msg = QString("Ошибка добавления данных в таблицу \"%1\": ").arg(cur_col);
	try
	{
		if (!cur_col.isEmpty())
		{
			if (!hasCollection(cur_col) && !createCollection(cur_col))
				return false;

			db_connect->insert(ns, data);
			++new_records_count;
			return true;
		}
		else
			throw std::runtime_error(QString("Таблица %1 не задана")
							.arg(cur_col).toStdString().c_str());
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	return false;
}

bool MongoController::insertData(const std::vector<mongo::BSONObj>& data)
{
	QMutexLocker lock(&mtx);
	QString err_msg = QString("Ошибка добавления данных в таблицу \"%1\": ").arg(cur_col);
	try
	{
		if (!cur_col.isEmpty())
		{
			if (!hasCollection(cur_col) && !createCollection(cur_col))
				return false;

			db_connect->insert(ns, data);
			++new_records_count;
			return true;
		}
		else
			throw std::runtime_error(QString("Таблица %1 не задана")
							.arg(cur_col).toStdString().c_str());
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	return false;
}

bool MongoController::insertData(const QString& data)
{
	QMutexLocker lock(&mtx);
	QString err_msg = QString("Ошибка добавления данных в таблицу \"%1\": ").arg(cur_col);
	try
	{
		if (!cur_col.isEmpty())
		{
			if (!hasCollection(cur_col) && !createCollection(cur_col))
				return false;

			db_connect->insert(ns, mongo::fromjson(data.toStdString()));
			++new_records_count;
			return true;
		}
		else
			throw std::runtime_error(QString("Таблица %1 не задана")
								.arg(cur_col).toStdString().c_str());
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	return false;
}

bool MongoController::query(mongo::Query query, std::vector<mongo::BSONObj>& ret_vect)
{
	QString err_msg = QString("Ошибка запроса данных из таблицы \"%1\": ").arg(cur_col);
	try
	{
		ret_vect.clear();
		if (!cur_col.isEmpty())
		{
			if (!hasCollection(cur_col) && !createCollection(cur_col))
				return false;

			std::auto_ptr<mongo::DBClientCursor> cursor = db_connect->query(ns, query);
			while (cursor->more())
				ret_vect.push_back(cursor->next());
		}
		else
			throw std::runtime_error(QString("Таблица %1 не задана")
								.arg(cur_col).toStdString().c_str());
		return true;
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	return false;
}


bool MongoController::getNRecordsSort(mongo::BSONObj &res,
	const int start_pos, const int n, long long dt, int sort)
{
	QString err_msg = QString("Ошибка запроса данных из таблицы \"%1\": ").arg(cur_col);
	try
	{
		if (!cur_col.isEmpty())
		{
			if (!hasCollection(cur_col) && !createCollection(cur_col))
				return false;

			//db_connect->findN(ret_vect, ns, query, n, start_pos);
			//mongo::BSONArray pipeline = BSON_ARRAY(
			//	BSON("$sort" << "sort_string.toStdString().c_str()" << BSON("$match" << query))
			//	);
			//mongo::fromjson("{$match:{dt:{$lte:1437132046563175}}},{$sort:{dt:-1}}");
			//mongo::BSONObj pipeline = BSON("$sort" << BSON(sort_string.toStdString().c_str() << BSON("$match" << query)));
			//mongo::BSONObj match = BSON("$match" << query);
			//mongo::BSONObj match = BSON("$match" << BSON("bv" << mongo::GT << "1"));
			//mongo::BSONObj pipeline = BSON("$group" << BSON("_id" << "null" << "totalAmount" << BSON("$sum" << "$amount")));

			//db_connect->aggregate(ns, pipeline);
		////mongo::BSONObj res;
			//{$match:{dt:{$lte:1437132046563175}}}, { $sort:{dt:-1} }
			//std::vector<mongo::BSONObj> pipeline;
			//pipeline.push_back(BSON("$match" << BSON("bv" << mongo::LTE << "1437132046563175")));
			//pipeline.push_back(BSON("$sort" << BSON("dt" << -1)));

			//db_connect->runCommand(ns, BSON("aggregate" << "nac" <<"pipeline" << pipeline), res);	//err
			//db_connect->runCommand(ns, BSON("aggregate" << pipeline), res); //ERR
			//db_connect->runCommand(ns, BSON("aggregate" << match << "$sort" << "-1"), res);	//err
			//db_connect->runCommand(ns, BSON("aggregate" << match), res);	//err
			//db_connect->runCommand(ns, BSON("aggregate" << "$match" <<"dt" << mongo::GTE << 1437132046563175 << "$sort" << -1), res);	//err
			//db_connect->runCommand(ns, BSON("bv" << mongo::GTE << "1" ), res);	//err


			mongo::BSONArrayBuilder arrayBuilder;
			arrayBuilder.append(BSON("$match" << BSON("dt" << mongo::LTE << dt/*1437132046563175*/)));
			arrayBuilder.append(BSON("$sort" << BSON("dt" << sort)));
			arrayBuilder.append(BSON("$limit" << 1));
			auto pipeline = arrayBuilder.obj();
			mongo::BSONObj aggregateOptions;// = BSON("explain" << true);
			std::auto_ptr<mongo::DBClientCursor> cursor = db_connect->aggregate(ns, pipeline, &aggregateOptions);

			if (cursor->more())
				res = cursor->next().getOwned();

			return true;
		}
		else
			throw std::runtime_error(QString("Таблица %1 не задана")
			.arg(cur_col).toStdString().c_str());
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	return false;
}

bool MongoController::getNRecords(std::vector<mongo::BSONObj>& ret_vect,
	const int start_pos, const int n, QString query_str)
{
	QString err_msg = QString("Ошибка запроса данных из таблицы \"%1\": ").arg(cur_col);
	try
	{
		mongo::Query query;
		//if (!last_id.empty())
		query = mongo::Query(mongo::fromjson(query_str.toStdString()));

		if (!cur_col.isEmpty())
		{
			if (!hasCollection(cur_col) && !createCollection(cur_col))
				return false;

			db_connect->findN(ret_vect, ns, query, (n == -1) ? 2147483647 : n, start_pos);
			if (!ret_vect.empty())
			{
				last_id = ret_vect.back().getField("_id").toString();
				last_id.erase(last_id.begin(), last_id.begin() + 5);
			}
			return true;
		}
		else
			throw std::runtime_error(QString("Таблица %1 не задана")
			.arg(cur_col).toStdString().c_str());
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	ret_vect.clear();
	return false;
}

bool MongoController::getNLastRecords(std::vector<mongo::BSONObj>& ret_vect, const int n, QString query_str)
{
	QString err_msg = QString("Ошибка запроса данных из таблицы \"%1\": ").arg(cur_col);
	try
	{
		mongo::Query query;
		if (!last_id.empty())
		{
			if (query_str == "{}")
				query = mongo::Query(mongo::fromjson("{_id: {$gt: " + last_id + "}}"));
			else
			{
				query_str.remove(0, 1);	//т.к. query_str уже обёрнут в {}, которые конкретно тут лишние
				query_str.remove(query_str.size() - 1, 1);

				std::string tmp = "{_id: {$gt: " + last_id + "}," + query_str.toStdString() + "}";
				query = mongo::Query(mongo::fromjson("{_id: {$gt: " + last_id + "}," + query_str.toStdString() + "}"));
			}
		}

		if (!cur_col.isEmpty())
		{
			if (!hasCollection(cur_col) && !createCollection(cur_col))
				return false;

			db_connect->findN(ret_vect, ns, query, n);
			if (!ret_vect.empty())
			{
				last_id = ret_vect.back().getField("_id").toString();
				last_id.erase(last_id.begin(), last_id.begin() + 5);
			}
			return true;
		}
		else
			throw std::runtime_error(QString("Таблица %1 не задана")
							.arg(cur_col).toStdString().c_str());
	}
	catch (boost::exception& exp)
	{
		emit error(err_msg + boost::diagnostic_information(exp).c_str());
	}
	catch (std::exception& exp)
	{
		emit error(err_msg + exp.what());
	}
	ret_vect.clear();
	return false;
}

bool MongoController::getNewRecords(std::vector<mongo::BSONObj>& ret_vect, QString query_str)
{
	QMutexLocker lock(&mtx);
	if (cur_col.isEmpty())
		return false;

	new_records_count = db_connect->count(ns) - cur_rec_readed;
	if (!new_records_count)
		return true;

	bool res = getNLastRecords(ret_vect, new_records_count, query_str);
	if (res)
		cur_rec_readed += new_records_count;

	return res;
}

int MongoController::getCountRecords(QString query_str)
{
	try
	{

		QMutexLocker lock(&mtx);
		if (cur_col.isEmpty())
			return 0;

		//mongo::Query query = mongo::Query(query_str.toStdString());
		mongo::Query query = mongo::Query(mongo::fromjson(query_str.toStdString()));
		return db_connect->count(ns, query);
	}
	catch (const std::exception& err)
	{
	}
	catch (...)
	{
	}
	return 0;
}

bool MongoController::isConnected() const
{
	return !db_connect->isFailed();
}

mongo::DBClientConnection* MongoController::getConnectPtr() const
{
	return db_connect;
}

void MongoController::getCurCollectionsNames(std::list<std::string>& col_list) const
{
	col_list.clear();
	if (db_connect)
		col_list = db_connect->getCollectionNames(db_name.toStdString());

	col_list.sort();
}

QString MongoController::genColNameFroCurDB()
{
	if (!db_connect)
		return "";

	int size = 	db_connect->getCollectionNames(db_name.toStdString()).size();
	QString index = QString("%1").arg(size, 6, 10, QChar('0'));
	QString cur_dt = QDateTime::currentDateTime().toString("hh_mm_ss_dd_MM_yyyy");

	return QString("col_%1_%2").arg(index).arg(cur_dt);
}

QString MongoController::lastReadID()
{
	QMutexLocker lock(&mtx);
	return QString::fromStdString(last_id);
}

void MongoController::setLastID(const QString& lastID)
{
	QMutexLocker lock(&mtx);
	last_id = lastID.toStdString();
}

/*
bool MongoController::getWords(const mongo::BSONObj& b_obj, std::vector<unsigned short>& ret_vect)
{
	try
	{
		const std::string filed_name = "words";
		ret_vect.clear();
		QList<unsigned short> words;
		int len = 0;
		if (!b_obj.hasField(filed_name))
			throw std::exception(("Отсутствует поле " + filed_name).c_str());
		
		const char* bytes = b_obj.getField(filed_name).binData(len);
		for (int i = 0; i < len; i += 2)
			words.push_back((unsigned short(bytes[i]) << 8) | bytes[i + 1]);

		return true;
	}
	catch (std::exception& exp)
	{
		emit error(exp.what());
	}
	
	return false;
}*/
