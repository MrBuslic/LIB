#include "vch_data.h"
#include "qstringlist.h"
#include <bitset>
#include <qcoreapplication.h>
#include <qfile.h>
#include "FrameConverter.h"

QRegExp MDataChecker::include_val_rx("[\\[\\]]");

int MDataChecker::first_col_size = 15;
int MDataChecker::data_col_size = 30;

QString BitsInf::getDesc() const
{
	if(desc.isEmpty())
		return (start_bit - end_bit) ? QString("биты с %1 по %2").arg(start_bit).arg(end_bit) : QString("бит №").arg(start_bit);

	return  desc;
}
	
void BitsInf::addDefVal(WORD val, QString description)
{
	def_vals.insert(val, description);
}

BYTE BitsInf::getEndBit() const
{
	return end_bit;
}

BYTE BitsInf::getStartBit() const
{
	return start_bit;
}

void BitsInf::setTimeFlag(bool flag)
{
	is_time = flag;
}

void WordInf::addBitsInf(BYTE start_bit, BitsInf bits_inf)
{
	bits_map.insert(start_bit, bits_inf);
}

QMap<BYTE, BitsInf> WordInf::getBitsMap() const
{
	return bits_map;
}
	
void WordInf::setDesc(QString _desc)
{
	desc = _desc;
}

void WordInf::setNum(BYTE _num)
{
	num = _num;
}

QString WordInf::getDesc() const
{
	return desc;
}

int WordInf::getFlags() const
{
	return flags;
}

void WordInf::setType(WordInf::TYPES par_type)
{
	type = par_type;
}

WordInf::TYPES WordInf::getType() const 
{
	return type;
}


void MArray::addWordInf(WORD num, WordInf word_inf)//Номер слова
{
	words_map.insert(num, word_inf);
}

QString MArray::getName() const
{
	return name;
}

QString MArray::getDesc() const
{
	return desc;
}

WordInf::TYPES MArray::getWordType(int num) const
{
	if(!words_map.contains(num))
		return WordInf::WORD_TYPE;

	return words_map.value(num).getType();
}

int MArray::getWordFlags(int num) const
{
	if(!words_map.contains(num))
		return 0;

	return words_map.value(num).getFlags();
}

QString MArray::compare(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, 
				ERR_TYPE& err_type, bool only_words) const
{
	QString ret_str = "";
	try
	{
		typedef MDataChecker MDC;
		err_type = SUC;
		
		for(auto itr(et_map.begin()), end(et_map.end()); itr != end; ++itr)
		{
			int key = itr.key();

			if(!m_map.contains(key))
			{
				ret_str += QString("\n\tОшибка нет данных слова %1").arg(key + 1);
				err_type = ABSENT_MSG;
				continue;
			}
			QVariantList et_vals_list;
			if(itr.value().type() == QVariant::String)
			{
				QString sep = UkpDataChecker::getSeparator();
				foreach(QString tmp_val, itr.value().toString().split(sep))
					et_vals_list.push_back(tmp_val);
			}
			else
				et_vals_list.push_back(itr.value());

			foreach(QVariant cur_et_val, et_vals_list)
			{
				WORD word = m_map.value(key);
				QString str = "";
				if(!only_words && words_map.contains(key))
				{
					WordInf word_inf = words_map.value(key);

					auto cur_type = word_inf.getType();

					switch(word_inf.getType())
					{
						case WordInf::UTC_TYPE :
							str = MDC::checkUTC(m_map, cur_et_val, key, word_inf);
						break;
						case WordInf::BV_TYPE :
							str = MDC::checkBV(m_map, cur_et_val, key, word_inf);
						break;
						case WordInf::FLOAT_TYPE :
							str = MDC::checkRealVal<float>(m_map, cur_et_val, cur_type, key, word_inf);
						break;
						case WordInf::DOUBLE_TYPE :
							str = MDC::checkRealVal<double>(m_map, cur_et_val, cur_type, key, word_inf);
						break;
						case WordInf::WORD_TYPE :
						default :
						{
							int flags = word_inf.getFlags();
							if(flags & WordInf::DOUBLE_WORD)
							{
								MDC::WORD_ORDER order = (flags & WordInf::SHIFT_WORDS) ?  MDC::REVERSE : MDC::DIRECT;
								str = MDC::checkWord<int>(m_map, cur_et_val, key, word_inf, order);
							}
							else
								str = MDC::checkWord<WORD>(m_map, cur_et_val, key, word_inf);
						}
					};
				}
				else
				{
					WordInf word_inf;
					if(words_map.contains(key))
						word_inf = words_map.value(key); 
					else
						word_inf.setDesc("Нет описания слова");

					str = MDC::checkWord<WORD>(m_map, cur_et_val, key, word_inf);
				}
				if(!str.isEmpty())
					ret_str += str;
			}
		}
		if((err_type == SUC) && !ret_str.isEmpty())
			err_type = NOT_EQUAL;

		if(!ret_str.isEmpty())
			MDataChecker::addSepTableStr(ret_str, '_');
	}
	catch(const std::exception& e)
	{
		return "\nОтладочная информация: исключение в MArray::compare" + QString(e.what());
	}
	catch(...)
	{
		return "\nОтладочная информация: неизвестное исключение в MArray::compare";
	}
	return ret_str;
}

void MDataChecker::addSepTableStr(QString& str, QChar h_sep, QChar v_sep)
{
	try
	{
		str += QString("\n\t%1%2").arg(v_sep).arg(QString().fill(h_sep, first_col_size));
		str +=	v_sep + QString().fill(h_sep, data_col_size);
		str +=	v_sep + QString().fill(h_sep, data_col_size);
		str +=	v_sep + QString().fill(h_sep, data_col_size * 2);
	}
	catch(const std::exception& e)
	{
		str += "\nОтладочная информация: исключение в MDataChecker::addSepTableStr" + QString(e.what());
	}
	catch(...)
	{
		str += "\nОтладочная информация: неизвестное исключение в MDataChecker::addSepTableStr";
	}
}

void MDataChecker::addTableStrData(QString& str, QString& num_str, QString& val, 
										QString& et, const QString& desc)
{
	try
	{
		num_str += QString().fill(' ', first_col_size - num_str.count());
		val += QString().fill(' ', data_col_size - val.count());
		et += QString().fill(' ', data_col_size - et.count());

		str += QString("\n\t|%1|%2|%3|%4").arg(num_str).arg(val).arg(et).arg(desc);
	}
	catch(const std::exception& e)
	{
		str += "\nОтладочная информация: исключение в MDataChecker::addTableStrData" + QString(e.what());
	}
	catch(...)
	{
		str += "\nОтладочная информация: неизвестное исключение в MDataChecker::addTableStrData";
	}
}

void MDataChecker::createTableHeader(QString& str)
{
	try
	{
		QString num_str = "№", val = "Действ. знач.", et = "Эталон";
		num_str += QString().fill(' ', first_col_size - num_str.count());
		val += QString().fill(' ', data_col_size - val.count());
		et += QString().fill(' ', data_col_size - et.count());
		str += QString("\n\t|%1|%2|%3|Описание\n\t").arg(num_str).arg(val).arg(et);
	}
	catch(const std::exception& e)
	{
		str += "\nОтладочная информация: исключение в MDataChecker::createTableHeader" + QString(e.what());
	}
	catch(...)
	{
		str += "\nОтладочная информация: неизвестное исключение в MDataChecker::createTableHeader";
	}
}

QString MDataChecker::checkUTC(const QMap<WORD, WORD>& m_map, const QVariant& et_val, int key, 
							const WordInf& word_inf)
{
	QString ret_str = "", desc_str = "", tmp_real_val = "", tmp_et_val = "";
	try
	{
		quint32 real_val = m_map[key] | (quint32(m_map[key + 1]) << 16);

		static QRegExp rx("\\d+.\\d\\d.\\d\\d\\s\\d\\d:\\d\\d:\\d\\d");
		QString tmp_str = et_val.toString();
		if(!tmp_str.contains(rx))
			return checkWord<quint16>(m_map, et_val, key, word_inf);

		QString real_str = QString("%1 ").arg(
			BU_Data::BUDate(quint16(real_val >> 16), quint16(real_val))\
			.toQDateTime().toString("yyyy.MM.dd hh:mm:ss")
			);


		BU_Data::BUDate tmp(QDateTime::fromString(tmp_str, "yyyy.MM.d h:mm:ss"));
		quint32 et_val_int = (quint32(tmp.word0()) << 16) | tmp.word1();
			
		if(real_val != et_val) 
		{
			tmp_real_val = QString("%1(0x%2)").arg(real_str).arg(real_val, 8, 16, QChar('0'));
			tmp_et_val = QString("%1(0x%2)").arg(tmp_str).arg(et_val_int, 8, 16, QChar('0'));
			desc_str = QString("UTC(%1)").arg(word_inf.getDesc());
			addSepTableStr(ret_str , '_');			
			QString wordid = QString("Слово №%1").arg(key + 1);
			addTableStrData(ret_str, wordid, tmp_real_val, 
															tmp_et_val, desc_str);
			return ret_str;
		}
		else
			return "";
	}
	catch(const std::exception& e)
	{
		return "\nОтладочная информация: исключение в MDataChecker::checkUTC" + QString(e.what());
	}
	catch(...)
	{
		return "\nОтладочная информация: неизвестное исключение в MDataChecker::checkUTC";
	}
	
};

QString MDataChecker::checkBV(const QMap<WORD, WORD>& m_map, const QVariant& et, int key, 
							const WordInf& word_inf)
{
	try
	{
		quint16 val = m_map[key];
		static QRegExp rx("\\d\\d:\\d\\d:\\d\\d");
		QString tmp_str = et.toString();
		if(!tmp_str.contains(rx))
			return checkWord<quint16>(m_map, et, key, word_inf);

		quint16 bv = QTime(0,0,0,0).secsTo(QTime::fromString(et.toString(), "hh:mm:ss")) / 4;
		if(bv != val)
		{
			QString ret_str ="";
			QString real_val = QString("%1(0x%2)").arg(QTime(0,0,0,0).addSecs(val * 4).toString("hh:mm:ss"))
																			.arg(val * 4, 4, 16, QChar('0'));

			QString et_val = QString("%1(0x%2)").arg(QTime(0,0,0,0).addSecs(bv * 4).toString("hh:mm:ss"))
																			.arg(bv, 4, 16, QChar('0'));
			addSepTableStr(ret_str , '_');
			QString wordid = QString("Слово №%1").arg(key + 1);
			addTableStrData(ret_str, wordid, real_val, et_val, word_inf.getDesc());
			return ret_str;
		}
		else
			return "";
	}
	catch(const std::exception& e)
	{
		return "\nОтладочная информация: исключение в MDataChecker::checkBV" + QString(e.what());
	}
	catch(...)
	{
		return "\nОтладочная информация: неизвестное исключение в MDataChecker::checkBV";
	}
};

QMap<WORD, WORD> UkpFrameParamData::getWordMap(const UkpFrameParamStruct& data,
		const ukp_data::UKP_WORDS& words, const int start_key, bool& ok)
{
	QMap<WORD, WORD> ret_map;
	typedef UkpFrameParamStruct UPS;
	try
	{
		ok = true;
		int n = 1;
		switch(data.data_type)
		{
			
			case UPS::WORD_TYPE : break;
			case UPS::DOUBLE_TYPE :
			{
				n = 4;
				break;
			}
			case UPS::DWORD_TYPE :
			case UPS::FLOAT_TYPE :
			{
				n = 2;
				break;
			}
			case UPS::BIT_TYPE :
			{
				n += (data.bit_len / sizeof(uint16_t) * 8);
				break;
			}
		}

		if(words.count() <= data.st_word + n)
			throw std::logic_error("");

		for(int i = 0; i < n; ++i)
				ret_map.insert(start_key + i, words[data.st_word + i]);

		return ret_map;
	}
	catch(std::exception& ex)
	{
		ok = false;
		return ret_map;
	}
	catch(...)
	{
		ok = false;
		return ret_map;
	}
}

QVariant UkpFrameParamData::getVal(const UkpFrameParamStruct& data, 
						const ukp_data::UKP_WORDS& words, bool& ok)
{
	typedef UkpFrameParamStruct UPS;
	try
	{
		ok = true;
		QByteArray tmp_ba;
			
		switch(data.data_type)
		{
			case UPS::FLOAT_TYPE :
			{
				if(words.count() <= data.st_word + 1)
					throw std::logic_error("");

				floatUn tmp_f;
				std::copy_n(words.begin() + data.st_word, sizeof(float) / 2, &tmp_f.vals[0]);
				return 	tmp_f.f_val;
			}
			case UPS::DOUBLE_TYPE :
			{
				doubleUn tmp_d;
				if(words.count() <= data.st_word + 3)
					throw std::logic_error("");
				std::copy_n(words.begin() + data.st_word, sizeof(double) / 2, &tmp_d.vals[0]);
				return 	tmp_d.d_val;
			}
			case UPS::WORD_TYPE : return words[data.st_word];
			case UPS::DWORD_TYPE :
			{
				if(words.count() <= data.st_word + 1)
					throw std::logic_error("");

					return quint32(quint32(words[data.st_word]) << 16) | words[data.st_word + 1];
			}
			case UPS::BIT_TYPE :
			{
				int n = (data.bit_len / sizeof(uint16_t));
				if(words.count() <= data.st_word + n)
					throw std::logic_error("");

				quint32 val = 0;
				for(int i = 0; i < n; ++i)
				{
					val <<= 16;
					val += words[data.st_word + i];
				}
				int s = sizeof(val) * 8 - (data.st_bit + data.bit_len);
				val = (val << s) >> s + data.st_bit;
				return val;
			}
		}
	}
	catch(std::exception& ex)
	{
		ok = false;
	}
	catch(...)
	{
		ok = false;
	}
	return 0;
}

UkpXmlParser::UkpXmlParser()
{
	ukp_param_types.insert("float", UkpFrameParamStruct::FLOAT_TYPE);
	ukp_param_types.insert("double", UkpFrameParamStruct::DOUBLE_TYPE);
	ukp_param_types.insert("word", UkpFrameParamStruct::WORD_TYPE);
	ukp_param_types.insert("bits", UkpFrameParamStruct::BIT_TYPE);
	ukp_param_types.insert("dword", UkpFrameParamStruct::DWORD_TYPE);
}

void UkpXmlParser::readData(const QString& data_str, QMap<int, UkpFrameData>& ukp_data)
{
	using namespace boost::property_tree;

	int size = data_str.size();
	std::wstringstream dataStream;
	dataStream.write(data_str.toStdWString().c_str(), size);
	read_xml(dataStream, pt);
	auto doc = pt.get_child(L"document");
	BOOST_FOREACH(const wptree::value_type& frame_inf, doc)
	{
		if(frame_inf.first.compare(L"frame"))
			continue;

		int frame_num = frame_inf.second.get<int>(L"<xmlattr>.num", -1);
		int len = frame_inf.second.get<int>(L"<xmlattr>.len", -1);
		QString desc = QString().fromStdWString(frame_inf.second.get<std::wstring>(L"<xmlattr>.desc", L""));
		QList<UkpFrameParamData> frame_params_list;
		BOOST_FOREACH(const wptree::value_type& par_inf, frame_inf.second)
		{
			if(par_inf.first.compare(L"param"))
				continue;

			int st_word = par_inf.second.get<int>(L"<xmlattr>.st_byte", -1) / 2;
			int st_bit = par_inf.second.get<int>(L"<xmlattr>.st_bit", -1);
			int bit_len = par_inf.second.get<int>(L"<xmlattr>.bit_len", -1);
			QString desc = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.desc", L""));
			QString type = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.type", L""));
			UkpFrameParamStruct::TYPE real_type = UkpFrameParamStruct::TYPE(ukp_param_types[type]);
			UkpFrameParamData ufpd(UkpFrameParamStruct(real_type, st_word, st_bit, bit_len, desc));
			frame_params_list.push_back(ufpd);
		}

		ukp_data.insert(frame_num, UkpFrameData(frame_params_list, desc));
	}
}

UkpDataChecker::UkpDataChecker() 
	: ukpVchReceiver(std::unique_ptr<UKP_VCH_Receiver>(new UKP_VCH_Receiver(this)))
{
	disp.setArraySize(0x280);//640 слов, 5 сообщений по 128
	disp.RegisterReceiver(ukpVchReceiver.get());
	//ResourceLoader res_loader;
	///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	QString path = QCoreApplication::applicationDirPath() + "/ukp_tmci.xml";
	QString data_str = "";
	if(FrameConverter::checkDirPath(path))
	{
		QFile file(path);
		file.open(QIODevice::ReadOnly | QIODevice::Text);
		data_str = file.readAll();
		file.close();
	}
	///TODO FIX
	//else
	//	data_str = codec->fromUnicode(static_cast<const char*>(
	//						res_loader.GetResourcePtr(L"IDR_UKP_TMCI", L"UKP_TMCI"))
	//				   );
	
	UkpXmlParser().readData(data_str, ukp_frames_num);
};

void UkpDataChecker::ProcessArray(const QVariantList& msgData, bool with_clear)
{
	if(with_clear)
		ukpVchReceiver->clearFrames();
	disp.AddDataBlock(msgData);
}

void UkpDataChecker::convertStrEtalons(QMap<int, QVariant>& et_map)
{
	for(auto itr(et_map.begin()), end(et_map.end()); itr != end; ++itr)
	{
		QStringList tmp_list = itr.value().toString().split(getSeparator());
		if(tmp_list.count() != 3)
			continue;

		itr.value() = QVariantList() << tmp_list[0].toUInt() << tmp_list[1].toUInt() 
										<< tmp_list[2];
	}
}

QString getParDescStr(QString& tmp_str, const int& frame_num, const int& par_num)
{
	static QRegExp rx("Слово №\\d+\\s+");
	int tmp_ind = rx.indexIn(tmp_str);
	int ind = tmp_str.indexOf('|', (tmp_ind != -1) ? tmp_ind : 5);
	QString str = QString("Кадр %1 Пар.%2").arg(frame_num).arg(par_num);
	str += QString().fill(' ', ind - tmp_ind - str.count());
	if(tmp_ind != -1)
	{
		tmp_str.remove(tmp_ind, ind - tmp_ind);
		tmp_str.insert(tmp_ind, str);
	}
	else
	{
		QString ret_str = "";
		MDataChecker::addSepTableStr(ret_str);
		QString header = QString(" - ");
		MDataChecker::addTableStrData(ret_str, str, header, header, tmp_str);
		return ret_str;
	}
	return tmp_str;
}


QString UkpDataChecker::compareData(const QList<EtalonData>& et_list)
{
	QString ret_str = "";
	const QMap<int, ukp_data::UKP_WORDS>& f_map = ukpVchReceiver->getFramesData();
	foreach(const EtalonData& et_val, et_list)
	{
		typedef UkpFrameParamData UPD;
		typedef UkpFrameParamStruct UPS;
		try
		{
			int frame_num = std::get<0>(et_val) - 1;
			int par_num = std::get<1>(et_val) - 1;

			QString err_str = "";
			if(!ukp_frames_num.contains(frame_num))
			{
				QString desc_str = QString("Нет описания кадра");
				ret_str += getParDescStr(desc_str, frame_num, -1);
				continue;
			}

			QVariant val = std::get<2>(et_val);
				
			const QList<UkpFrameParamData>& param_list_desc = ukp_frames_num[frame_num].getFrameParamList();

			if(param_list_desc.count() <= par_num)
			{
				QString desc_str = QString("Нет описания параметра");
				ret_str += getParDescStr(desc_str, frame_num, par_num);
				continue;
			}

			const UkpFrameParamData& par_desc = param_list_desc[par_num];
			
			if(!f_map.contains(frame_num))
			{
				QString desc_str = QString("Кадр отсутствует.");
				ret_str += getParDescStr(desc_str, frame_num, par_num);
				continue;
			}

			ukp_data::UKP_WORDS ukp_frame_data = f_map.value(frame_num);
			bool ok = true;
			const UPS& par_data = par_desc.getData();

			QMap<WORD, WORD> real_val = UPD::getWordMap(par_data, ukp_frame_data, par_num, ok);
			WordInf w_i(0, par_data.desc);
			QString compare_msg = "";
			switch(par_data.data_type)
			{
				case UPS::FLOAT_TYPE :
				{
					compare_msg = MDataChecker::checkRealVal<float>(real_val, val, 
										WordInf::FLOAT_TYPE, par_num, w_i);
					break;
				}
				case UPS::DOUBLE_TYPE :
				{
					compare_msg = MDataChecker::checkRealVal<double>(real_val, val, 
										WordInf::DOUBLE_TYPE, par_num, w_i);
					break;
				}
				case UPS::BIT_TYPE :
				{
					bool ok = true;
					quint16 tmp_val = UPD::getVal(par_data, ukp_frame_data, ok).toUInt(); 
					real_val.clear();
					real_val.insert(par_num, tmp_val);
				}
				case UPS::WORD_TYPE :
				{
					compare_msg = MDataChecker::checkWord<quint16>(real_val, val, par_num, w_i);
					break;
				}
				case UPS::DWORD_TYPE :
				{
					WordInf w_i(0, par_data.desc, WordInf::DOUBLE_WORD);
					compare_msg = MDataChecker::checkWord<long>(real_val, val, par_num, w_i);
					break;
				}
			}
			
			if(!compare_msg.isEmpty())
				ret_str += getParDescStr(compare_msg, frame_num, par_num);
		}
		catch(const QString& msg)
		{
			toProtocol(msg);
		}
		catch(const std::exception& e)
		{
			toProtocol("\nОтладочная информация: исключение в UkpDataChecker::compareData" + QString(e.what()));
		}
		catch(...)
		{
			toProtocol("\nОтладочная информация: неизвестное исключение в UkpDataChecker::compareData");
		}
	}
	return ret_str;
}
