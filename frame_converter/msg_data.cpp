#include "msg_data.h"

#include <string>
#include <algorithm>

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qcoreapplication.h>
#include <Qfile>

MsgDataCompareClass::MsgDataCompareClass()
{
	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	QString path = QString(QCoreApplication::applicationDirPath() + "/bkoi_si_data.xml"); ///TODO FIX PATH
	QFile file(path);
	file.open(QIODevice::ReadOnly | QIODevice::Text);
	QString res_data_str = file.readAll();
	file.close();

	readParamsDesc(res_data_str);
}

double MsgDataCompareClass::checkTime(double T)
{
	if (T < 0) 
		return 0;

	return T - int(T / 86400) * 86400;
}

QString MsgDataCompareClass::dblTimeToStr(double T)
{
    int h, m, s;

	T = checkTime(T);
	h = int(T / 3600.0);
	m = int((T - h * 3600.0) / 60.0);
	s = int(T - h * 3600.0 - m * 60.0);

	return QString("%1:%2:%3").arg(h, 2, 10, QChar('0'))
							  .arg(m, 2, 10, QChar('0'))
							  .arg(s, 2, 10, QChar('0'));
}

void MsgDataCompareClass::readParamsDesc(const QString& data_str)
{
	createXmlNamesMap();

	boost::property_tree::wptree pt;

	typedef MessagesData  MD;

	et_vect.clear();

	using namespace boost::property_tree;
	
	int size = data_str.size();
	std::wstringstream dataStream;
	dataStream.write(data_str.toStdWString().c_str(), size);
	read_xml(dataStream, pt);
	auto doc = pt.get_child(L"document");

	QMap<int, QString>* tmp_desc_map = &desc_map;
	QMap<int, MsgParam::TYPES>* tmp_type_map = &type_map;
	QMap<QString, int>* tmp_xml_names_map = &xml_names_map;

	BOOST_FOREACH(const wptree::value_type& etalon, doc)
	{

		if (etalon.first.compare(L"BKOI_SI_2") == 0)
		{
			tmp_desc_map = &desc_map_2;
			tmp_type_map = &type_map_2;
			tmp_xml_names_map = &xml_names_map_2;
		}

		BOOST_FOREACH(const wptree::value_type& valNode, etalon.second)
		{
			if(valNode.first.compare(L"val"))
				continue;

			QString name = QString().fromStdWString(valNode.second.get<std::wstring>
												(L"<xmlattr>.name", L"")).toUpper();
			if(tmp_xml_names_map->contains(name))
			{
				int ind = tmp_xml_names_map->value(name);
				QString type_str = QString().fromStdWString(valNode.second.get<std::wstring>
														(L"<xmlattr>.type", L"")).toLower();
				(*tmp_type_map)[ind] = MsgParam::MDT_INT;
				if(type_str == "double") 
					(*tmp_type_map)[ind] = MsgParam::MDT_DOUBLE;
				else if (type_str == "float")
					(*tmp_type_map)[ind] = MsgParam::MDT_FLOAT;
				else if(type_str == "time")
					(*tmp_type_map)[ind] = MsgParam::MDT_TIME;

				(*tmp_desc_map)[ind] = QString().fromStdWString(valNode.second.get<std::wstring>
																(L"<xmlattr>.desc", L""));
			}
			else
			{
				QMessageBox::critical(0, "Ошибка", QString("Ошибка в файле bkoi_si_data.xml."\
										" Отсутствует параметр %1 в функции "\
										"MsgDataCompareClass::createXmlNamesMap()")
										.arg(name).toUpper());
			}
		}
	}
}

void MsgDataCompareClass::createXmlNamesMap()
{
	typedef MessagesData MD;
	xml_names_map["N_CEL"] = MD::N_CEL;
	xml_names_map["N_K"] = MD::N_K;
	xml_names_map["NOM_B"] = MD::NOM_B;
	xml_names_map["NOM_M"] = MD::NOM_M;
	xml_names_map["P_SOOB"] = MD::P_SOOB;
	xml_names_map["P_TR"] = MD::P_TR;
	xml_names_map["SHST"] = MD::SHST;
	xml_names_map["DLST"] = MD::DLST;
	xml_names_map["EE"] = MD::EE;
	xml_names_map["AE"] = MD::AE;
	xml_names_map["BE"] = MD::BE;
	xml_names_map["T_OBN"] = MD::T_OBN;
	xml_names_map["T_SOPR"] = MD::T_SOPR;
	xml_names_map["T1"] = MD::T1;
	xml_names_map["T2"] = MD::T2;
	xml_names_map["T3"] = MD::T3;
	xml_names_map["T4"] = MD::T4;
	xml_names_map["AZST"] = MD::AZST;
	xml_names_map["DAZST"] = MD::DAZST;
	xml_names_map["P_CAM"] = MD::P_CAM;
	xml_names_map["P_CAM1"] = MD::P_CAM1;
	xml_names_map["P_IDENT0"] = MD::P_IDENT0;
	xml_names_map["P_BLAG"] = MD::P_BLAG;
	xml_names_map["N_N"] = MD::N_N;
	xml_names_map["N_V"] = MD::N_V;
	xml_names_map["PD"] = MD::PD;
	xml_names_map["N_ST"] = MD::N_ST;
	xml_names_map["X0"] = MD::X0;
	xml_names_map["Y0"] = MD::Y0;
	xml_names_map["T_MIN"] = MD::T_MIN;
	xml_names_map["T_MAX"] = MD::T_MAX;
	xml_names_map["A01"] = MD::A01;
	xml_names_map["A11"] = MD::A11;
	xml_names_map["A21"] = MD::A21;
	xml_names_map["B01"] = MD::B01;
	xml_names_map["B11"] = MD::B11;
	xml_names_map["B21"] = MD::B21;
	xml_names_map["A02"] = MD::A02;
	xml_names_map["A12"] = MD::A12;
	xml_names_map["A22"] = MD::A22;
	xml_names_map["B02"] = MD::B02;
	xml_names_map["B12"] = MD::B12;
	xml_names_map["B22"] = MD::B22;
	xml_names_map["TIP"] = MD::TIP;
	xml_names_map["KL"] = MD::KL;
	xml_names_map["GOS"] = MD::GOS;
	xml_names_map["P_VOSST"] = MD::P_VOSST;
	xml_names_map["P_SB"] = MD::P_SB;
	xml_names_map["NSBKDR"] = MD::NSBKDR;
	xml_names_map["NSBFR"] = MD::NSBFR;
	xml_names_map["NSBPO"] = MD::NSBPO;
	xml_names_map["NB_SLI"] = MD::NB_SLI;
	xml_names_map["N_AM32"] = MD::N_AM32;
	xml_names_map["P_AZIM"] = MD::P_AZIM;
	xml_names_map["PR"] = MD::PR;
	xml_names_map["R"] = MD::R;
	xml_names_map["ROR"] = MD::ROR;

	typedef MessagesData_2 MD_2;
	xml_names_map_2["N_CEL"] = MD_2::N_CEL;
	xml_names_map_2["NOM_JV"] = MD_2::NOM_JV;
	xml_names_map_2["P_SOOB"] = MD_2::P_SOOB;
	xml_names_map_2["NN_JV"] = MD_2::NN_JV;
	xml_names_map_2["PR_K"] = MD_2::PR_K;
	xml_names_map_2["SHST"] = MD_2::SHST;
	xml_names_map_2["DLST"] = MD_2::DLST;
	xml_names_map_2["EE"] = MD_2::EE;
	xml_names_map_2["AE"] = MD_2::AE;
	xml_names_map_2["BE"] = MD_2::BE;
	xml_names_map_2["T_OBN_S"] = MD_2::T_OBN_S;
	xml_names_map_2["T_OBN_DS"] = MD_2::T_OBN_DS;
	xml_names_map_2["TNAB"] = MD_2::TNAB;
	xml_names_map_2["P_DS"] = MD_2::P_DS;
	xml_names_map_2["P_BAO"] = MD_2::P_BAO;
	xml_names_map_2["NOM_TR"] = MD_2::NOM_TR;
	xml_names_map_2["Q_MIN"] = MD_2::Q_MIN;
	xml_names_map_2["Q_MAX"] = MD_2::Q_MAX;
	xml_names_map_2["H_MIN"] = MD_2::H_MIN;
	xml_names_map_2["H_MAX"] = MD_2::H_MAX;
	xml_names_map_2["ALFA"] = MD_2::ALFA;
	xml_names_map_2["BETA"] = MD_2::BETA;
	xml_names_map_2["P_CAM"] = MD_2::P_CAM;
	xml_names_map_2["P_VOSST"] = MD_2::P_VOSST;
	xml_names_map_2["P_SB"] = MD_2::P_SB;
	xml_names_map_2["P_BLAG"] = MD_2::P_BLAG;
	xml_names_map_2["PID"] = MD_2::PID;
}

QString MsgDataCompareClass::compareData(const QList<int>& compare_params, 
											const std::map<int, MsgParam>& et,
											const std::vector<MsgParam>& aim_data, bool second_type)
{
	QString str = "";
	for(auto itr(compare_params.begin()), end(compare_params.end()); 
			itr != end; ++itr)
	{
		int ind = *itr;
		MsgParam par, et_par;
		try
		{
			par = aim_data.at(ind);
			et_par = et.at(ind);
		}
		catch (std::exception&)
		{
			throw std::invalid_argument(QString("Ошибка получения параметра цели #%1! Проверьте XML-файлы.").arg(ind).toStdString());
		}
		bool cmp_res = false;
		if(par.type == MsgParam::MDT_INT)
		{
			if(	(par.i_val <= et_par.i_val + et_par.err) && 
				(par.i_val >= et_par.i_val - et_par.err)
			  )
				cmp_res = true;
		}
		if(par.type == MsgParam::MDT_DOUBLE)
		{
			if(	(par.d_val <= et_par.d_val + et_par.err) && 
				(par.d_val >= et_par.d_val - et_par.err)
			  )
				cmp_res = true;
		}
		if(par.type == MsgParam::MDT_TIME)
		{
			if(	(int)checkTime(par.d_val) <= int(et_par.d_val + et_par.err) && 
				(int)checkTime(par.d_val) >= int(et_par.d_val - et_par.err)
			  )
				cmp_res = true;
		}
		if(!cmp_res)
		{
			QString tmp = "";

			switch(par.type)
			{
				case MsgParam::MDT_INT : 
				{
					tmp = QString("действ. зн. %1 эталон c %2 до %3").arg(par.i_val)
													.arg(et_par.i_val - et_par.err)
													.arg(et_par.i_val + et_par.err);
					}
				break;
				case MsgParam::MDT_DOUBLE : 
				{
					tmp = QString("действ. зн. %1 эталон c %2 до %3").arg(par.d_val)
													.arg(et_par.d_val - et_par.err)
													.arg(et_par.d_val + et_par.err);
				}
				break;
				case MsgParam::MDT_TIME : 
				{
					tmp = QString("действ. зн. %1 эталон c %2 до %3")
							.arg(dblTimeToStr(par.d_val))
							.arg(dblTimeToStr(et_par.d_val - et_par.err))
							.arg(dblTimeToStr(et_par.d_val + et_par.err));
				}
				break;
			}
			str += QString("\n%1 действ. зн. %2").arg((second_type ? desc_map_2 : desc_map).value(ind)).arg(tmp);
		}
	}

	return str;
}

void MsgDataCompareClass::setEtalon(const std::vector<std::map<int, MsgParam> >& etalon)
{
	et_vect = etalon;
}

void MsgDataCompareClass::etalonFromXml(const QString& data_str, std::vector<std::map<int, MsgParam> >& et_vect, std::vector<std::map<int, MsgParam> >& et_vect_2)
{
	boost::property_tree::wptree pt;

	typedef MessagesData  MD;

	et_vect.clear();
	int last_aim_num = 0;
	using namespace boost::property_tree;
	
	QRegExp time_re("([0-9]{1,2}):([0-9]{1,2}):([0-9]{1,2})");
	int size = data_str.size();
	std::wstringstream dataStream;
	dataStream.write(data_str.toStdWString().c_str(), size);
	read_xml(dataStream, pt);
	auto doc = pt.get_child(L"document");

	QMap<int, QString>* tmp_desc_map = &desc_map;
	QMap<int, MsgParam::TYPES>* tmp_type_map = &type_map;
	QMap<QString, int>* tmp_xml_names_map = &xml_names_map;
	std::vector<std::map<int, MsgParam> >* tmp_et_vect = &et_vect;

	BOOST_FOREACH(const wptree::value_type& type, doc)
	{
		if (type.first.compare(L"type2") == 0)
		{
			tmp_desc_map = &desc_map_2;
			tmp_type_map = &type_map_2;
			tmp_xml_names_map = &xml_names_map_2;
			tmp_et_vect = &et_vect_2;
			last_aim_num = 0;
		}
		BOOST_FOREACH(const wptree::value_type& etalon, type.second)
		{
			if (etalon.first.compare(L"etalon"))
				continue;


			std::map<int, MsgParam> msg_pars;

			BOOST_FOREACH(const wptree::value_type& valNode, etalon.second)
			{
				if (valNode.first.compare(L"val"))
					continue;

				QString name = QString().fromStdWString(valNode.second.get<std::wstring>
					(L"<xmlattr>.name", L"")).toUpper();
				if (tmp_xml_names_map->contains(name))
				{
					int ind = tmp_xml_names_map->value(name);
					switch (tmp_type_map->value(ind))
					{
					case MsgParam::MDT_INT:
					{
						int val = valNode.second.get<int>(L"<xmlattr>.val", 0);
						int err = valNode.second.get<int>(L"<xmlattr>.err", 0);
						msg_pars[tmp_xml_names_map->value(name)] = MsgParam(val, err);
						if (ind == MessagesData::MSG_DATA::N_CEL)
							last_aim_num = val;
					}
					break;
					case MsgParam::MDT_DOUBLE:
					{
						double val = valNode.second.get<double>(L"<xmlattr>.val", 0);
						double err = valNode.second.get<double>(L"<xmlattr>.err", 0.00001);
						msg_pars[tmp_xml_names_map->value(name)] = MsgParam(val, MsgParam::MDT_DOUBLE, err);
					}
					break;
					case MsgParam::MDT_TIME:
					{

						QString time = QString().fromStdWString(valNode.second.get<std::wstring>
							(L"<xmlattr>.val", L""));


						double val = 0;
						if (time_re.indexIn(time) != -1)
						{
							val += time_re.cap(1).toUInt() * 3600.0;
							val += time_re.cap(2).toUInt() * 60.0;
							val += time_re.cap(3).toUInt();

							double err = valNode.second.get<double>(L"<xmlattr>.err", 1);
							msg_pars[tmp_xml_names_map->value(name)] = MsgParam(val, MsgParam::MDT_TIME, err);
						}
					}
					break;
					}
				}
			}
			if (msg_pars.end() == std::find_if(msg_pars.begin(), msg_pars.end(),
				[](const std::pair<const int, MsgParam>& val)
			{return (val.first == MessagesData::MSG_DATA::N_CEL); })
				)
			{
				msg_pars[MessagesData::MSG_DATA::N_CEL] = MsgParam(++last_aim_num);
			}
			tmp_et_vect->push_back(msg_pars);
		}
	}
}




