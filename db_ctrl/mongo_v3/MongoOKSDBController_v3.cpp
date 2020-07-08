#include "MongoOKSDBController_v3.h"
#include <qiodevice.h>
#include <qdatastream.h>
#include <qcoreapplication.h>
#include <qfile.h>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::sub_array;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;
using bsoncxx::decimal128;

const QString MongoOKSDBController_v3::oks_db_name = "oks_db";

MongoOKSDBInterface_v3::MongoOKSDBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent)
: MongoCommonDBController_v3(_settings_path, _db_name, _db_rusname, parent), max_gr_insert(100)
{

}

MongoOKSDBController_v3::MongoOKSDBController_v3(QObject* parent)
: OKSDBController(MongoController_v3::read_delay)
{
	OKSDBInterface = std::shared_ptr<MongoOKSDBInterface_v3>(new MongoOKSDBInterface_v3(QCoreApplication::applicationDirPath() + "/oksdb_set.conf", MongoOKSDBController_v3::oks_db_name, "ОКи", parent));
	DBInterface = std::dynamic_pointer_cast<CommonDBInterface>(OKSDBInterface);

	connect(OKSDBInterface.get(), &MongoController_v3::error, this, &CommonDBController::error);
}

MongoOKSDBController_v3::~MongoOKSDBController_v3()
{

}

QVariant MongoOKSDBInterface_v3::convertMapToMsg(const QVariantMap& obj)
{
	MsgFromOKSDB msg;
	msg.id = obj["id"].toInt();
	msg.name = obj["name"].toString();
	msg.descr = obj["descr"].toString();
	msg.device = obj["device"].toString();
	msg.addr = obj["addr"].toInt();
	msg.saddr = obj["saddr"].toInt();
	msg.mkoWord = obj["mkoWord"].toInt();
	msg.bitStart = obj["bitStart"].toInt();
	msg.bitCount = obj["bitCount"].toInt();
	msg.cbkMsg = obj["cbkMsg"].toInt();
	msg.cbkWord = obj["cbkWord"].toInt();
	msg.formula = convertFormulaMap(obj["formula"].toMap());
	return QVariant::fromValue(msg);
}

okFormula MongoOKSDBInterface_v3::convertFormulaMap(const QVariantMap& obj)
{
	okFormula form;
	form.available = obj["available"].toBool();
	form.form = obj["form"].toString();
	form.ci = obj["ci"].toString();
	form.cc = obj["cc"].toString();
	form.ogran_poluch_min = obj["ogran_poluch_min"].toString();
	form.ogran_poluch_max = obj["ogran_poluch_max"].toString();
	form.ogran_res_min = obj["ogran_res_min"].toString();
	form.ogran_res_max = obj["ogran_res_max"].toString();
	QVariantList const_poluch_list = obj["const_poluch_list"].toList();
	QList<okState> _poluch_list;
	foreach (auto& _poluch, const_poluch_list)
	{
		_poluch_list << convertStateMap(_poluch.toMap());
	}
	form.const_poluch_list = _poluch_list;

	QVariantList const_res_list = obj["const_res_list"].toList();
	QList<okState> _res_list;
	foreach(auto& _res, const_res_list)
	{
		_res_list << convertStateMap(_res.toMap());
	}
	form.const_poluch_list = _res_list;
	return form;
}

okState MongoOKSDBInterface_v3::convertStateMap(const QVariantMap& obj)
{
	okState _state;
	_state.value = obj["value"].toString();
	_state.descr = obj["descr"].toString();
	return _state;
}

QString MongoOKSDBInterface_v3::msgToQuery(QList<QMap<QString, QVariant> > *queryList)
{
	QString stackQuery;
	QString andQuery;
	QString query;
	for (int i = 0; i < queryList->size(); i++)
	{
		stackQuery.clear();

		if (queryList->at(i).contains("addr"))
		{
			stackQuery += QString("{\"addr\":{\"$eq\": %1}},").arg(queryList->at(i)["addr"].toInt());
		}
		if (queryList->at(i).contains("saddr"))
		{
			stackQuery += QString("{\"saddr\":{\"$eq\": %1}},").arg(queryList->at(i)["saddr"].toInt());
		}
		if (queryList->at(i).contains("mkoWord"))
		{
			stackQuery += QString("{\"mkoWord\":{\"$eq\": %1}},").arg(queryList->at(i)["mkoWord"].toInt());
		}
		if (queryList->at(i).contains("cbkMsg"))
		{
			stackQuery += QString("{\"cbkMsg\":{\"$eq\": %1}},").arg(queryList->at(i)["cbkMsg"].toInt());
		}
		if (queryList->at(i).contains("cbkWord"))
		{
			stackQuery += QString("{\"cbkWord\":{\"$eq\": %1}},").arg(queryList->at(i)["cbkWord"].toInt());
		}


		if (queryList->at(i).contains("fullquery"))
			stackQuery += queryList->at(i)["fullquery"].toString() + ",";

		if (queryList->at(i).contains("name"))
			stackQuery += QString("{\"$name\": {\"$search\" : \"\\\"%1\\\"\"}},").arg(queryList->at(i)["name"].toString());


		QString last_id = getLastId();

		switch (rezhim)
		{
		case 1:
			if (last_id.isEmpty())
				last_id = "ObjectId(\"000000000000000000000000\")";
			stackQuery += QString("{\"_id\":{\"$gt\": {\"$oid\" : \"%1\"}}}").arg(last_id);
			stackQuery = QString("{\"$and\":[%1]},").arg(stackQuery);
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
				stackQuery = QString("{\"$and\":[%1]},").arg(stackQuery);
				andQuery += stackQuery;
			}
		}

	}
	if (!andQuery.isEmpty())
	{
		andQuery.remove(andQuery.size() - 1, 1); //удалить последнюю запятую
		query = QString("\"$or\":[%1]").arg(andQuery);
	}
	query = QString("{%1}").arg(query);
	qDebug(query.toStdString().c_str());
	return query;
}


bool MongoOKSDBInterface_v3::insertOK(const MsgFromOKSDB& msg)
{
	return insertData(convertToObj(msg));
}


bool MongoOKSDBInterface_v3::insertOKList(const std::vector<MsgFromOKSDB>& msg_list)
{

	bool res = false;

	try
	{
		if (!isConnected())
			return res;

		const int n = msg_list.size();
		auto start_itr = msg_list.begin(), end_itr = msg_list.begin();
		std::vector<bsoncxx::document::view_or_value> vect;
		int size = 0, cur_ind = 0;
		while (end_itr != msg_list.end())
		{
			size = ((cur_ind += max_gr_insert)  < n) ? max_gr_insert
				: (n - cur_ind + max_gr_insert);
			end_itr = std::next(start_itr, size);
			if (vect.size() != size)
				vect.resize(size);

			std::transform(start_itr, end_itr, vect.begin(),
				std::bind(&MongoOKSDBInterface_v3::convertToObj, this, std::placeholders::_1));

			if (!vect.empty())
				res = insertData(vect);

			start_itr = end_itr;
		}
		return res;
	}
	catch (std::exception& exp)
	{
		emit error(QString("Ошибка добавления данных сообщений MSGLIST") + exp.what());
	}
	return false;

}

std::vector<MsgFromOKSDB> MongoOKSDBInterface_v3::getOKSforSaddr(int addr, int saddr, int sd_num)
{
	std::vector<MsgFromOKSDB> msgs;

	QString ok_query = QString("{\"$and\":[{\"addr\":{\"$eq\":%1}, \"saddr\":{\"$eq\":%2}}, \"mkoWord\":{\"$eq\":%3}}]}").arg(addr).arg(saddr).arg(sd_num);
	count = getCountRecords(ok_query);

	getNRecords(last_block, 0, count, ok_query);

	foreach(const  QVariant& obj, last_block)
	{
		MsgFromOKSDB msg = qvariant_cast<MsgFromOKSDB>(obj);
		msgs.push_back(msg);
	}

	return msgs;
}

bsoncxx::document::view_or_value MongoOKSDBInterface_v3::convertToObj(const MsgFromOKSDB& msg) const
{
	bsoncxx::builder::basic::document doc{};
	doc.append(kvp("id", msg.id));
	doc.append(kvp("name", msg.name.toStdString()));
	doc.append(kvp("descr", msg.descr.toStdString()));
	doc.append(kvp("device", msg.device.toStdString()));
	doc.append(kvp("addr", msg.addr));
	doc.append(kvp("saddr", msg.saddr));
	doc.append(kvp("mkoWord", msg.mkoWord));
	doc.append(kvp("bitStart", msg.bitStart));
	doc.append(kvp("bitCount", msg.bitCount));
	doc.append(kvp("cbkMsg", msg.cbkMsg));
	doc.append(kvp("cbkWord", msg.cbkWord));

	const okFormula& formula = msg.formula;
	bsoncxx::builder::basic::document formula_doc{};
	formula_doc.append(kvp("available", formula.available));
	formula_doc.append(kvp("form", formula.form.toStdString()));
	formula_doc.append(kvp("ci", formula.ci.toStdString()));
	formula_doc.append(kvp("cc", formula.cc.toStdString()));
	formula_doc.append(kvp("ogran_poluch_min", formula.ogran_poluch_min.toStdString()));
	formula_doc.append(kvp("ogran_poluch_max", formula.ogran_poluch_max.toStdString()));
	formula_doc.append(kvp("ogran_res_min", formula.ogran_res_min.toStdString()));
	formula_doc.append(kvp("ogran_res_max", formula.ogran_res_max.toStdString()));

	const QList<okState>& poluch_list = formula.const_poluch_list;
	doc.append(kvp("const_poluch_list", [&poluch_list](sub_array child) {
		foreach(okState state, poluch_list)
		{
			bsoncxx::builder::basic::document ok_doc{};
			ok_doc.append(kvp("value", state.value.toStdString()));
			ok_doc.append(kvp("descr", state.descr.toStdString()));
			child.append(ok_doc.extract());
		}
	}));


	const QList<okState>& res_list = formula.const_res_list;
	doc.append(kvp("const_res_list", [&res_list](sub_array child) {
		foreach(okState state, res_list)
		{
			bsoncxx::builder::basic::document ok_doc{};
			ok_doc.append(kvp("value", state.value.toStdString()));
			ok_doc.append(kvp("descr", state.descr.toStdString()));
			child.append(ok_doc.extract());
		}
	}));

	doc.append(kvp("formula", formula_doc.extract()));

	return doc.extract();
}


bool MongoOKSDBController_v3::insertOKList(const std::vector<MsgFromOKSDB>& msg_list)
{
	return OKSDBInterface->insertOKList(msg_list);
}

bool MongoOKSDBController_v3::insertOK(const MsgFromOKSDB& msg)
{
	return OKSDBInterface->insertOK(msg);
}

std::vector<MsgFromOKSDB> MongoOKSDBController_v3::getOKSforSaddr(int addr, int saddr, int sd_num)
{
	return OKSDBInterface->getOKSforSaddr(addr, saddr, sd_num);
}
