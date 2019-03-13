#ifndef MSG_DATA_H
#define MSG_DATA_H 

#include "fm_o1_dll/functions_dll.h"
#include <qstringlist.h>
#include <qmap.h>

/**
*	\class данных сообщений
*
*/
class MsgDataCompareClass
{
public:
	MsgDataCompareClass();
	//bool findInEtalons(const std::map<int, MsgParam>& aim_data);
	QString compareData(const QList<int>& compare_params, 
						const std::map<int, MsgParam>& et,
						const std::vector<MsgParam>& aim_data, bool second_type = false);
	/**
	*	\brief установка эталона
	*
	*/
	void setEtalon(const std::vector<std::map<int, MsgParam> >& etalon);
	template<typename T>
	/**
	*	\brief сообщение в строку
	*
	*/
	QString msgToString(const T& msg, 
						const QList<int>& compare_params, bool second_type = false)
	{
		QMap<int, QString> & tmp_desc_map = second_type ? desc_map_2 : desc_map;
		QString str = "";
		for(auto itr(compare_params.begin()), end(compare_params.end()); 
				itr != end; ++itr)
		{
			int ind = *itr;
		
			MsgParam par = msg.at(ind);
			switch(par.type)
			{
				case MsgParam::MDT_INT : 
				{
					str += QString("\n %1: %2").arg(tmp_desc_map.value(ind)).arg(par.i_val);
				}
				break;
				case MsgParam::MDT_DOUBLE : 
				{
					str += QString("\n %1: %2").arg(tmp_desc_map.value(ind)).arg(par.d_val);
				}
				break;
				case MsgParam::MDT_TIME : 
				{
					str += QString("\n %1: %2").arg(tmp_desc_map.value(ind))
											.arg(dblTimeToStr(par.d_val));
				}
				break;
			}
		}
		return str;
	}
	/**
	*	\brief получение эталона их xml
	*
	*/
	void etalonFromXml(const QString& data_str, 
			std::vector<std::map<int, MsgParam> >& et_vect, std::vector<std::map<int, MsgParam> >& et_vect_2);
private:
	/**
	*	\brief проверка времени
	*
	*/
	double checkTime(double T);
	/**
	*	\brief перевод времени в строку
	*
	*/
	QString dblTimeToStr(double T);
	QMap<int, QString> desc_map;
	QMap<int, QString> desc_map_2;
	QMap<int, MsgParam::TYPES> type_map;
	QMap<int, MsgParam::TYPES> type_map_2;
	QMap<QString, int> xml_names_map;
	QMap<QString, int> xml_names_map_2;
	std::vector<std::map<int, MsgParam> > et_vect;
	std::vector<std::map<int, MsgParam> > et_vect_2;
private:
	void readParamsDesc(const QString& data_str);
	void createXmlNamesMap();
	//void createDescMap();
	//void createTypeMap();
};

#endif