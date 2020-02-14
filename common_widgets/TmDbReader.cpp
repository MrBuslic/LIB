#include "TmDbReader.h"
#include "instruments.h"

MCA_TM_Db_Reader::MCA_TM_Db_Reader(QObject *parent) : QObject(parent)
{
	err = false;
	errText = "";
	mca_ctrl = std::make_unique<MongoTMDBController_v3>("tm_mca_db", "ТМ МЦА");
	connect(this, &MCA_TM_Db_Reader::error, this, &MCA_TM_Db_Reader::errorIn);
	connect(mca_ctrl.get(), &MongoTMDBController_v3::error, this, &MCA_TM_Db_Reader::errorIn);

	QString conn = instr::GetIpFromSettings("tm_MCA_db");
	
	if (!mca_ctrl->tryConnect("", conn, false))
		emit error("Ошибка подключения к БД MCA_db");
}

QVariant MCA_TM_Db_Reader::GetValueByTMCode(int tm_code, QString DATA_NACHALA, QString DATA_OKONCHANIYA, QString field, QString orderBy, int sort)
{
	QString query = getQueryStr(tm_code, DATA_NACHALA, DATA_OKONCHANIYA);
	QVariant res = mca_ctrl->selectFieldOrderBy(query, field, orderBy, sort);
	return res;
}

QVariantMap MCA_TM_Db_Reader::GetMapByTMCode(int tm_code, QString DATA_NACHALA, QString DATA_OKONCHANIYA, QString field, QString orderBy, int sort)
{
	QString query = getQueryStr(tm_code, DATA_NACHALA, DATA_OKONCHANIYA);
	QVariantMap res = mca_ctrl->selectMapOrderBy(query, field, orderBy, sort);
	return res;
}

bool MCA_TM_Db_Reader::isErr()
{
	return err;
}

QString MCA_TM_Db_Reader::getErrText()
{
	return errText;
}

QString MCA_TM_Db_Reader::getQueryStr(int tm_code, QString DATA_NACHALA, QString DATA_OKONCHANIYA)
{
	QString dt1 = "";
	if (DATA_NACHALA != "")
	{
		//int pos = DATA_NACHALA.indexOf(".", 18);
		//if (pos != -1)
		//	DATA_NACHALA = DATA_NACHALA.left(pos);
		qint64 tmp_time1 = QDateTime::fromString(DATA_NACHALA, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
		if (tmp_time1 < 0)
			tmp_time1 = QDateTime::fromString(DATA_NACHALA, "dd.MM.yyyy hh:mm").toMSecsSinceEpoch();
		dt1 = QString(",{\"dt\":{\"$gte\":%1}}").arg(tmp_time1);
	}

	QString dt2 = "";
	if (DATA_OKONCHANIYA != "")
	{
		qint64 tmp_time2 = QDateTime::fromString(DATA_OKONCHANIYA, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
		if (tmp_time2 < 0)
			tmp_time2 = QDateTime::fromString(DATA_OKONCHANIYA, "dd.MM.yyyy hh:mm").toMSecsSinceEpoch();
		dt2 = QString(",{\"dt\":{\"$lte\":%1}}").arg(tmp_time2);
	}


	QString query = QString("{\"$and\":[{\"tm_code\":{\"$eq\":%1}}%2%3]}").arg(tm_code).arg(dt1).arg(dt2);
	return query;
}

MCA_TM_Db_Reader::~MCA_TM_Db_Reader() 
{

}

void MCA_TM_Db_Reader::errorIn(QString msg)
{
	err = true;
	errText = msg;
}