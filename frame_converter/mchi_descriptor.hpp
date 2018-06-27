#ifndef MCHI_DESCRIPTOR_HPP
#define MCHI_DESCRIPTOR_HPP

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>
#include <string>
#include <map>
#pragma warning (push, 0)
#include <qmap.h>
#include <qtextcodec.h>
#include "BU_DataTypes.hpp"
#include <QVector>

#pragma warning (pop)

struct ParInfBase
{
public:
	ParInfBase(){}
	std::string name;//имя
	std::string desc;//описание
	double dem;//ЦМР
	std::string abbr;//размерность
	QMap<WORD, QString> def_vals;
};

struct MchiParInf : public ParInfBase
{
public:
	MchiParInf()
	{
	}
	enum TYPES {INT= 0, DOUBLE = 1, UTC = 2};
	int msg_num;//номер сообщения
	int st_word;//номер начального слова
	int end_word;//номер конечного слова
	int st_bit;//номер начального бита
	int end_bit;//номер конечного бита
	double err;//погрешность
	TYPES data_type;
};


class Mchi_Descriptor
{
public:
	Mchi_Descriptor()
	{
		mchi_data_types.insert("dbl", MchiParInf::DOUBLE);
		mchi_data_types.insert("int", MchiParInf::INT);
		mchi_data_types.insert("utc", MchiParInf::UTC);
	}
	bool readXML()
	{
		//ResourceLoader res_loader;
		/////QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
		//QTextCodec* codec = QTextCodec::codecForName("UTF-8");
		//
		//QString res_data_str = codec->fromUnicode(static_cast<const char*>(res_loader.GetResourcePtr(L"IDR_MCHI", L"MCHI")));
		//if (res_data_str.isEmpty())
		//	return false;

		QString res_data_str = "mchi_desc.xml";

		int size = res_data_str.size();
		std::wstringstream dataStream;
		dataStream.write(res_data_str.toStdWString().c_str(), size);

		using namespace boost::property_tree;
		try
		{
			read_xml(dataStream, pt);
			auto doc = pt.get_child(L"document");

			BOOST_FOREACH(const wptree::value_type& par_inf, doc)
			{
				if(par_inf.first.compare(L"PAR"))
					continue;
			
				MchiParInf mpi;
				int num = par_inf.second.get<int>(L"<xmlattr>.num", -1);
				mpi.name = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.name", L"")).toStdString();
				mpi.desc = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.desc", L"")).toStdString();
				mpi.msg_num = par_inf.second.get<int>(L"<xmlattr>.msg_num", -1) - 1;
				mpi.st_word = par_inf.second.get<int>(L"<xmlattr>.st_word", -1) - 1;
				mpi.end_word = par_inf.second.get<int>(L"<xmlattr>.end_word", -1) - 1;
				mpi.st_bit = par_inf.second.get<int>(L"<xmlattr>.st_bit", -1);
				mpi.end_bit = par_inf.second.get<int>(L"<xmlattr>.end_bit", -1);
				mpi.dem = par_inf.second.get<double>(L"<xmlattr>.dem", 1.0);
				mpi.abbr = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.abbr", L"")).toStdString();
				std::string type = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.type", L"dbl"))
															.toLower().toStdString();
				mpi.data_type = mchi_data_types[type];
				if ((mpi.data_type == MchiParInf::DOUBLE) && (mpi.st_word == mpi.end_word))
					mpi.data_type = MchiParInf::INT;

				mpi.err = par_inf.second.get<double>(L"<xmlattr>.err", 0);

				BOOST_FOREACH(const wptree::value_type& valNode, par_inf.second)
				{
					if(valNode.first.compare(L"VALUE"))
						continue;

					int def_val = valNode.second.get<int>(L"<xmlattr>.val", -1);
					std::wstring def_val_desc = valNode.second.data();
					mpi.def_vals.insert(def_val, QString().fromStdWString(def_val_desc));
				}

				mchi_inf_map[num] = mpi;
			}
			return true;
		}
		catch(const std::exception& e)
		{
			errStr = "\nОтладочная информация: исключение в Mchi_Descriptor::readXML" + QString(e.what());
			return false;
		}
		catch(...)
		{
			errStr = "\nОтладочная информация: неизвестное исключение в Mchi_Descriptor::readXML";
			return false;
		}

	}
	std::map<int, MchiParInf> getMCHIInf() const
	{
		return mchi_inf_map;
	}
	int checkM23Data(const QMap<WORD, WORD>& mchi_inf, const QMap<int, QVariant>& et, QString& err_str)
	{
		int res = 0;
		WORD num = 0;
		try
		{
			QVariantList word_list;

			err_str = "";
			std::copy(mchi_inf.begin(), mchi_inf.end(), std::back_inserter(word_list));

			for(auto et_itr(et.begin()), et_end(et.end());  et_itr != et_end; ++et_itr)
			{
				num = et_itr.key() + 1;
				if(mchi_inf_map.find(num) == mchi_inf_map.end())
				{
					err_str += QString("\nНеправильный номер параметра %1(допустимые значение от 1 до %2)").arg(num).arg(mchi_inf_map.size());
					res = 2;
					continue;
				}
				MchiParInf mpi = mchi_inf_map[num];

				if(mpi.msg_num  < 0 || mpi.msg_num  > 15)
				{
					err_str += QString("\nНомер параметра %1. Неправильный номер сообщения %2(допустимые значение от 1 до 16)").arg(num).arg(mpi.msg_num + 1);
					res = 1;
					continue;
				}
				int start_ind = mpi.msg_num * 32;
				if(word_list.count() < start_ind)
				{
					err_str += QString("\nНомер параметра %1. Количества принятых данных недостаточно. Проверка невозможна")
										.arg(num);
					res = 1;
					continue;
				}
				if((mpi.st_word == -1) || (mpi.end_word == -1))
				{
					err_str +=  QString("\nНомер параметра %1. Не заданы номер слова в описании параметра №%1(%2)")
										.arg(num).arg(QString().fromStdString(mpi.name));
					res = 1;
					continue;
				}

				if((mpi.st_bit == -1) || (mpi.end_bit == -1))
				{
					quint64 val = 0;
					bool two_msg = (mpi.st_word > mpi.end_word);
					int tmp_end_word = two_msg ? 32 + mpi.end_word : mpi.end_word;
					QVector<quint16> b_arr(4);
					for (int i = mpi.st_word, j = 0; i <= tmp_end_word; ++i, ++j)
					{
						if (two_msg && (i == 32))//пропускаем первое слово следующего сообщения
							++i;

						quint64 tmp = WORD(word_list[i + start_ind].toInt());
						if (mpi.data_type == MchiParInf::DOUBLE)
							b_arr[j] = tmp;
						else
							val = val | tmp << (16 * j);
					}
					
					if(mpi.data_type == MchiParInf::INT)
						err_str += compareWithLimit<quint64>(val, et_itr.value(), mpi.err, mpi);


					if (mpi.data_type == MchiParInf::DOUBLE)
					{
						if ((tmp_end_word - mpi.st_word) == 1)
							err_str += compareWithLimit<float>(BU_Data::BUFloat(b_arr[0], b_arr[1]).value(),
																				et_itr.value(), mpi.err, mpi);
						else
							err_str += compareWithLimit<double>(BU_Data::BUDouble(b_arr[0], b_arr[1],
													b_arr[2], b_arr[3]).value(), et_itr.value(), mpi.err, mpi);
					}
						

					if(mpi.data_type == MchiParInf::UTC)
						err_str += compareUTC(val, et_itr.value(), 
									QString::fromStdString(mpi.name), QString::fromStdString(mpi.desc));
				}
				else
				{
					if((mpi.st_bit > 15) || (mpi.end_word > 32) || (mpi.end_word < mpi.st_word) 
										 || (mpi.st_word > mpi.end_word) || (mpi.st_bit < 0) 
										 || (mpi.st_word < 0))
					{
						err_str += QString("Не правильно заданы номера бит в описании параметра №%1(%2)")
											.arg(num).arg(QString().fromStdString(mpi.name));
					}
					else
					{
						WORD val = WORD(word_list[mpi.st_word + start_ind].toUInt());
						val = val << (15 - mpi.end_bit);
						val = val >> (15 - mpi.end_bit + mpi.st_bit);
						err_str += compareWithLimit<WORD>(val, et_itr.value(), mpi.err, mpi);
					}
				}
			}
		}
		catch(const std::exception& e)
		{
			err_str = QString("\nНомер параметра %1. Отладочная информация : исключение в Mchi_Descriptor::checkM23Data %2")
									.arg(num).arg(e.what());
			return false;
		}
		catch(...)
		{
			err_str = QString("\nНомер параметра %1. Отладочная информация : неизвестное "\
								"исключение в Mchi_Descriptor::checkM23Data").arg(num);
			return false;
		}
		return res;
	}
	static QString compareUTC(const QVariant& val, const QVariant& et, const QString& name, const QString& desc)
	{
		try
		{
			QRegExp rx("^\\d{1,2}.\\d{2}.\\d{4}\\s\\d{1,2}:\\d{2}:\\d{2}$");
			quint32 real_val = val.value<quint32>(), et_val = 0;
			QString et_str = et.toString(), real_str = "";

			real_str = (real_val == 0) ? "0" : QString("%1 ").arg(
				BU_Data::BUDate(quint16(real_val >> 16), quint16(real_val))\
				.toQDateTime().toString("dd.MM.yyyy hh:mm:ss")
				);
			
			if (!rx.exactMatch(et_str.trimmed()))
				et_val = et_str.toInt();
			else
			{
				QDateTime dt = QDateTime::fromString(et_str, "d.MM.yyyy h:mm:ss");
				BU_Data::BUDate tmp(dt);
				et_val = (quint32(tmp.word0()) << 16) | tmp.word1();
			}
			
			return (real_val != et_val) 
				? QString("\nНесовпадение параметра %1(%2) действ. знач. %3(0x%4)"\
				"с эталоном %5(0x%6)")
				.arg(name)
				.arg(desc)
				.arg(real_str)
				.arg(real_val, 8, 16, QChar('0'))
				.arg(et_str)
				.arg(et_val, 8, 16, QChar('0'))
				: "";
		}
		catch(const std::exception& e)
		{
			return QString("\nПараметр %1(%2). Отладочная информация: исключение "\
				"в Mchi_Descriptor::compareUTC %3").arg(name).arg(desc).arg(e.what());
		}
		catch(...)
		{
			return QString("\nПараметр %1(%2).  Отладочная информация: неизвестное "\
					"исключение в Mchi_Descriptor::compareUTC").arg(name).arg(desc);
		}
	}
	template<typename T>
	static QString compareWithLimit(const QVariant& val, const QVariant& et, const QVariant& err, const ParInfBase& mpi)
	{
		QString err_str = "";
		try
		{
			T real_val = val.value<T>() * T(mpi.dem);
			T et_val =  et.value<T>() * T(mpi.dem);
			T tmp_err = err.value<T>();
			if((real_val < (et_val - tmp_err)) || (real_val > (et_val + tmp_err)))
			{
				QString str_val = "", et_str_val = "";
				if(!mpi.def_vals.isEmpty())
				{
					et_str_val = QString("%1(%2)").arg(et_val).arg(mpi.def_vals.contains(WORD(et_val)) ? mpi.def_vals[WORD(et_val)] : "Неизвестное значение");
					if(!mpi.def_vals.contains(WORD(real_val)))
					{
						str_val = QString("%1(%2)").arg(real_val).arg("Неизвестное значение");
						et_str_val = "\nДопустимые значения:";
						for(auto itr(mpi.def_vals.begin()), end(mpi.def_vals.end()); itr != end; ++itr)
							et_str_val += QString("\n%1(%2)").arg(itr.key()).arg(itr.value());
					}
					else
						str_val = QString("%1(%2)").arg(real_val).arg(mpi.def_vals[WORD(real_val)]);

					err_str = QString("\nНесовпадение параметра %1(%2) действ. знач. %3 с эталоном %4").arg(QString().fromStdString(mpi.name)).arg(QString().fromStdString(mpi.desc)).arg(str_val).arg(et_str_val);
				}
				else
				{
					str_val = QString("%1%2").arg(real_val).arg(QString::fromStdString(mpi.abbr));
					if(tmp_err)
					{
						err_str = QString("\nВыход параметра %1(%2) действ. знач. %3 за пределы при текущем эталоне(от %4 до %5)")
							.arg(QString().fromStdString(mpi.name))
							.arg(QString().fromStdString(mpi.desc))
							.arg(str_val)
							.arg(et_val - tmp_err)
							.arg(et_val + tmp_err);
					}
					else
					{

						err_str = QString("\nНесовпадение параметра %1(%2) действ. знач. %3 эталон %4")
							.arg(QString().fromStdString(mpi.name))
							.arg(QString().fromStdString(mpi.desc))
							.arg(str_val)
							.arg(et_val);
					
					}
				}
			}
		}
		catch(const std::exception& e)
		{
			err_str = QString("\nПараметр %1(%2). Отладочная информация: исключение "\
				"в Mchi_Descriptor::compareWithLimit %3").arg(QString().fromStdString(mpi.name))
											.arg(QString().fromStdString(mpi.desc)).arg(e.what());
		}
		catch(...)
		{
			err_str = QString("\nПараметр %1(%2). Отладочная информация: неизвестное "\
				"исключение в Mchi_Descriptor::compareWithLimit")
						.arg(QString().fromStdString(mpi.name)).arg(QString().fromStdString(mpi.desc));
		}
		return err_str;
	}
	QString getErrStr() const
	{
		return errStr;
	}
private:
	boost::property_tree::wptree pt;
	std::map<int, MchiParInf> mchi_inf_map;
	QString errStr;
	QMap<std::string, MchiParInf::TYPES> mchi_data_types;
};

#endif