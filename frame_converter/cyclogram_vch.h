#ifndef CYCLOGRAM_VCH_H
#define CYCLOGRAM_VCH_H

#pragma warning (push, 0)
#include <QVariant>
#include <QString>
#include <QMap>
#include <QMutexLocker>
#pragma warning (pop)

#ifdef _WIN32
#include <WinSock2.h>
#include <Windows.h>
#endif

#include "vch_data.h"
#include "cbk_inf_descriptor.h"
#include <boost/property_tree/ptree.hpp>

class VchMArrRes
{
public:
	VchMArrRes() : found(false)
	{}
	void addRes(int ev_num, const QString& res, const QString& desc, const QString& fname)
	{
		if(!found)
			found = true;

		if(!res.isEmpty())
			res_map.insert(ev_num, QString("\n==== |%1| Пункт %2 (%3)====\n%4")
								.arg(fname).arg(ev_num).arg(desc).arg(res));
	}
	QStringList getRes() const
	{
		QStringList ret_list;

		return res_map.values(); 
	}
	QList<int> getEvents() const
	{
		return res_map.keys();
	}
	bool isFound() const
	{
		return found;
	}
private:
	bool found;
	QMap<int, QString> res_map;
};

class VchEventData
{
public:
	typedef QMap<int /*номер массива*/, QMap<int /*номер значения*/, QVariant /*значение*/> /*эталоны*/> M_CI_ET;
	typedef QMap<int /*номер массива*/, QList<int> /*макс. номер слова*/> M_NWORD_MAX_VALIDATE;
	VchEventData(const M_CI_ET& vch_data,  int start_bv = -1, int stop_bv = 0, 
					int ev_num = 0, QString desc = "") 
	{
		if((stop_bv > 10) && !start_bv)
			start_bv = stop_bv - 10;

		this->start_bv = start_bv;
		this->stop_bv = stop_bv;
		this->vch_data = vch_data;
		this->desc = desc;
		this->ev_num = ev_num;

		foreach(int n_array, vch_data.keys())
		{
			vch_max_words[n_array] = vch_data[n_array].keys();
		}
	}
	const M_CI_ET& getVCHData() const
	{
		return vch_data;
	}
	const M_NWORD_MAX_VALIDATE& getValidationMinimumWords() const
	{
		return vch_max_words;
	}
	int getStopBV() const
	{
		return stop_bv;
	}
	int getStartBV() const
	{
		return start_bv;
	}
	QString getDesc() const
	{
		return desc;
	}
	int getEvNum() const
	{
		return ev_num;
	}
private:
	QString desc;
	int start_bv;
	int stop_bv;
	int ev_num;
	M_CI_ET vch_data;
	M_NWORD_MAX_VALIDATE vch_max_words;
};


class CtrlVchClass : public QObject
{
	Q_OBJECT
public:
	CtrlVchClass(QObject* parent = 0);
	void stopCheck();
	bool readData(const QString& fname, const QVariantList& steps);
	bool setData(const QList<VchEventData>& data)
	{
		QMutexLocker lock(&mtx);
		vch_ev_list = data;
	}
	bool isRunning()
	{
		QMutexLocker lock(&mtx);
		return !vch_ev_list.isEmpty();
	}
	void setMcaDescMap(const MCA_DESC_MAP& desc_map)
	{
		this->desc_map = desc_map;
	}
	int stepsErrorCount(const QVariantList& steps);
	bool mArrFullCompareRes(int ind, QStringList& ret_list);
	QString getName() const
	{
		return name;
	}
private:
	int prev_bv;
	Mchi_Descriptor mchi;
	boost::property_tree::wptree pt;
	QMap<int, int> steps_res;
	QMap<int, VchMArrRes> m_res_list;
	QMutex mtx;
	QString header_str;
	QString end_str;
	QString name;
	MCA_DESC_MAP desc_map;
	QList<VchEventData> vch_ev_list;
	bool checkData(const VchEventData& vch_data, ProcessFrameInf& pfi, QString& ret_str);
	bool checkM23Data(const VchEventData& vch_data, const QMap<int, QVariant>& m23_et_map,
						ProcessFrameInf& pfi, QString& ret_str);
	bool readXML(QString fname);
										
public slots:
	void ctrlData(ProcessFrameInf& pfi, int bv);
signals:
	void toProtocol(QString msg);
};



#endif