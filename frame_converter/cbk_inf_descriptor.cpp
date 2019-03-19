#include "cbk_inf_descriptor.h"
#include <algorithm>
#include <QSet>

quint32 SCHBKData::convertSCHBKArrToDWORD(const QByteArray& ba, QString& ret_str)
{
	quint32 ret_schbk = 0;
	static QVector<quint8> one_vals_vect;
	one_vals_vect << 0xF0 << 0xE0 << 0xD0 << 0xB0 << 0x70 << 0xF1 << 0xF2 << 0xF4 << 0xF8;
	
	static QVector<quint8> zero_vals_vect;
	zero_vals_vect << 0x0F << 0x0E << 0x0D << 0x0B << 0x07 << 0x1F << 0x2F << 0x4F << 0x8F;

	for(auto itr(ba.begin()), end(ba.end()); itr != end; ++itr)
	{
		BYTE val = *itr;
		if((++itr) == ba.end())
			break;

		BYTE val2 = *itr;

		bool res1 = !one_vals_vect.contains(val) && !zero_vals_vect.contains(val);
		bool res2 = !one_vals_vect.contains(val2) && !zero_vals_vect.contains(val2);
		if(res1 || res2)
		{
			ret_str += QString("\nОшибка символа СЧБК. Получен %1. Требуется 0x0f или 0xf0").arg(res1 ? val : val2);
			return false;
		}

		ret_schbk = (ret_schbk << 1) + one_vals_vect.contains(val2);
		ret_schbk = (ret_schbk << 1) + one_vals_vect.contains(val);
	}

	return ret_schbk;
}

bool FrameInf::checkKFK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str)
{
	int cur_CHBN = 0;
	int cur_PSP_CHBN = 0;
	try
	{
		for(int j = par_rez[14] - 1, end = par_rez[14] + par_rez[15] - 1; j < end; ++j)
		{
			BYTE val = receive_inf[j * par_rez[1] + par_rez[16] - 1];
			BYTE val2 = receive_inf[j * par_rez[1] + par_rez[16]];
			cur_CHBN += 8 - std::bitset<8>(val).count();
			cur_CHBN += 8 - std::bitset<8>(val2).count();
			kfk.push_back(val);
			kfk.push_back(val2);

			for (int k = par_rez[16]+1; k < par_rez[1]; k++)
			{
				BYTE psp_val = receive_inf[j * par_rez[1] + k];
				cur_PSP_CHBN += std::bitset<8>(psp_val).count();
			}
		}
		ret_str = QString("\nКонтроль КФК: число бит несравнения %1").arg(cur_CHBN);
		if (cur_PSP_CHBN != 0)
			ret_str += QString("\nКонтроль ПСП: число бит несравнения %1").arg(cur_PSP_CHBN);
		CHBN = cur_CHBN;
	}
	catch(const std::exception& e)
	{
		ret_str = "Отладочная информация: исключение в FrameInf::checkKFK" + QString(e.what());
	}
	catch(...)
	{
		ret_str = "Отладочная информация: неизвестное исключение в FrameInf::checkKFK";
	}
	return (!cur_CHBN);
}

bool FrameInf::checkDTK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str)
{
	bool res = false;
	try
	{
		BYTE val1 = receive_inf[(par_rez[0] - 1) * par_rez[1]];
		BYTE val2 = receive_inf[(par_rez[0] - 1) * par_rez[1] + 1];
		dtk = (WORD(val1) << 8) | val2;
		res = (dtk == 0x0FF0);

		ret_str = !res ? QString("\nКонтроль ДТК: НЕ НОРМА первый байт 0x%2 второй байт 0x%3")
									.arg(val1, 2, 16, QChar('0'))
									.arg(val2, 2, 16, QChar('0')).toStdString().c_str()
					  : "\nКонтроль ДТК: НОРМА";
	}
	catch(const std::exception& e)
	{
		ret_str = "Отладочная информация: исключение в FrameInf::checkDTK" + QString(e.what());
	}
	catch(...)
	{
		ret_str = "Отладочная информация: неизвестное исключение в FrameInf::checkDTK";
	}
	return res;
}

QString FrameInf::fetchAndCheck(const QByteArray& receive_inf, const QList<int>& par_rez, \
	bool is_pi15, bool imit_inf, QString& err_str)
{
	QString ret_str = "";
	try
	{
		int bytes_in_str = par_rez[1], str_count = par_rez[0]; 

		if(!checkDTK(receive_inf, par_rez, ret_str))
			err_str += ret_str;

		QString tmp_str = "";
		if(!checkKFK(receive_inf, par_rez, tmp_str))
			err_str += tmp_str;

		ret_str += tmp_str;

		tmp_str.clear();
		firstStr.resize(bytes_in_str);
		std::copy(receive_inf.begin(), receive_inf.begin() + bytes_in_str, firstStr.begin());
		
		secondStr.resize(bytes_in_str);
		std::copy(receive_inf.begin() + bytes_in_str, receive_inf.begin() + \
					bytes_in_str * 2, secondStr.begin());

		ret_str += fetchDataAndFindKvit(receive_inf, par_rez);
	
		if(!fetchDataSCHBK(receive_inf, par_rez, is_pi15, tmp_str))
			err_str += tmp_str;

		ret_str += tmp_str;

		/*for(int j = par_rez[2] - 1; j < par_rez[2] + par_rez[3] - 1; ++j)
			for(int k = par_rez[4] - 1, end = par_rez[5] + par_rez[4] - 1; k < end; ++k)
				sp.push_back(receive_inf[bytes_in_str * j + k]);*/

		if(imit_inf)
		{
			for(int j = par_rez[6] - 1, end_j = par_rez[6] + par_rez[7] - 1; (j < end_j); ++j)
			{
				int start = par_rez[8] - 1;
				int ind = (j * (bytes_in_str)) + start;
				if((ind + 64) >= receive_inf.count())
					break;

				for(int k = ind, end_k = ind + 64; k < end_k; ++k)
				{
					WORD first = WORD(receive_inf[k]) << 8;
					WORD word = first | WORD(receive_inf[++k]);

					cbk_imit_inf.push_back(word);
				}
			}
			
		}
		is_empty = false;
	}
	catch(const std::exception& e)
	{
		err_str = "Отладочная информация: исключение в FrameInf::fetchAndCheck" + QString(e.what());
	}
	catch(...)
	{
		err_str = "Отладочная информация: неизвестное исключение в FrameInf::fetchAndCheck";
	}
	return ret_str;
}

QString FrameInf::fetchDataAndFindKvit(const QByteArray& receive_inf, const QList<int>& par_rez)
{
	QString ret_str = "";
	try
	{
		find_kvits = 0;
		int bytes_in_str = par_rez[1], str_count = par_rez[0]; 

		for(int i = 0; i < str_count; ++i)
		{
			BYTE schzk_val = receive_inf[bytes_in_str * i + par_rez[12] - 1];
			if(schzk_val == 0x0f)
			{
				find_kvits |= NET_SCHZK;
				ret_str += "\nнайдена квитация НЕТ_СЧЗК";
			}
			if(schzk_val == 0xf0)
			{
				find_kvits |= DA_SCHZK; 
				ret_str += "\nнайдена квитация ДА_СЧЗК";
			}
			BYTE kpi_val = receive_inf[bytes_in_str * i + par_rez[13] - 1];
			if(kpi_val == 0x0f)
			{
				find_kvits |= NET_KPI; 
				ret_str += "\nнайдена квитация НЕТ_КПИ";
			}
			if(kpi_val == 0xf0)
			{
				find_kvits |= DA_KPI; 
				ret_str += "\nнайдена квитация ДА_КПИ";
			}

			kvit.push_back(schzk_val);
			kvit.push_back(kpi_val);
		}
		is_empty = false;
	}
	catch(const std::exception& e)
	{
		ret_str += "\nОтладочная информация: исключение в FrameInf::fetchDataAndFindKvit" + QString(e.what());
	}
	catch(...)
	{
		ret_str += "\nОтладочная информация: неизвестное исключение в FrameInf::fetchDataAndFindKvit";
	}
	return ret_str;
}

bool FrameInf::checkDataSCHBK(const QByteArray& in_schbk_arr, const QList<int>& par_rez, 
								QList<SCHBKData>& ret_list, QString& ret_str)
{
	try
	{
		ret_list.clear();
		QVector<quint8> find_zero_vect;
		find_zero_vect << 0x00 << 0x01 << 0x02 << 0x04 << 0x08
			<< 0x10 << 0x20 << 0x40 << 0x80;

		int bytes_in_str = par_rez[1], str_count = par_rez[0], 
			schbk_byte = par_rez[22] - 1; 

		auto cur_itr = in_schbk_arr.begin();
		while(cur_itr != in_schbk_arr.end())//Для всей длины кадра
		{
			
			QByteArray tmp_shcbk_arr;
			quint32 tmp_word = 0;
			//Ищем не нулевой элемент
			auto tmp_itr = std::find_if(cur_itr, in_schbk_arr.end(), 
				[&find_zero_vect](const BYTE& val)

			{return !find_zero_vect.contains(quint8(val));}
			);
			if(tmp_itr == in_schbk_arr.end())
				return true;//Остались ток нули;
			
			//Ищем окончание порции информации СЧБК, т.е. нулевой элемент
			auto tmp_end_itr = std::find_if(tmp_itr, in_schbk_arr.end(), 
				[&find_zero_vect](const BYTE& val)
			{return find_zero_vect.contains(quint8(val));}
			);
			int len = std::distance(tmp_itr, tmp_end_itr);
			cur_itr = tmp_end_itr;
			if(len > 32)
			{
				ret_str += QString("\nПревышение допустимой длины СЧБК %1 вместо 32.").arg(len);
				continue;
			}
			if(len == 0)
				continue;

			tmp_shcbk_arr.resize(len);

			std::copy(tmp_itr, tmp_end_itr, tmp_shcbk_arr.begin());
			SCHBKData schbk(tmp_shcbk_arr, ret_str);
			ret_list.push_back(schbk);

			//Пытаемся собрать СЧБК полностью
			tmp_word = schbk.getWORD();

			if(len < 31)
				ret_str += QString("\nНайдено СЧБК длинной %1: 0x%2").arg(len)
											.arg(tmp_word, 8, 16, QChar('0'));
			else
				ret_str += QString("\nНайдено СЧБК: 0x%1").arg(tmp_word, 8, 16, QChar('0'));
		}
	}
	catch(const std::exception& e)
	{
		ret_str += "\nОтладочная информация: исключение в FrameInf::checkDataSCHBK" + QString(e.what());
	}
	catch(...)
	{
		ret_str += "\nОтладочная информация: неизвестное исключение в FrameInf::checkDataSCHBK";
	}
	return true;
}

bool FrameInf::fetchDataSCHBK(const QByteArray& receive_inf, const QList<int>& par_rez, 
	bool is_pi15, QString& ret_str)
{
	bool res = false;
	try
	{	
		schbk_arr.clear();
		int bytes_in_str = par_rez[1], str_count = par_rez[0], schbk_byte = par_rez[22] - 1; 
		if(!is_pi15)
		{
			schbk_arr.resize(32);
			std::copy(receive_inf.begin() + schbk_byte, receive_inf.begin() + schbk_byte + 32, 
						schbk_arr.begin());
		}
		else
		{
			for(int i = 0; i < str_count; ++i)
				schbk_arr.push_back(receive_inf[bytes_in_str * i + schbk_byte]);
		}
	
		res = checkDataSCHBK(schbk_arr, par_rez, schbk_arr_list, ret_str);
	}
	catch(const std::exception& e)
	{
		ret_str += "\nОтладочная информация: исключение в FrameInf::fetchDataSCHBK" + QString(e.what());
	}
	catch(...)
	{
		ret_str += "\nОтладочная информация: неизвестное исключение в FrameInf::fetchDataSCHBK";
	}
	return res;
}

ProcessFrameInf::ProcessFrameInf(QObject* parent) 
	: QObject(parent), prev_bv(0),
	frames_max(getMaxFrames("ПИ8"))
{
	modes << "ПИ8" << "ПИ15" << "ВТФ" << "ПИ8_БРТК";
	frames_inf = boost::circular_buffer<FrameInf>(frames_max);
}

QString ProcessFrameInf::setModeParams(QString mode, QList<int> params)
{
	if(modes.contains(mode))
	{
		bkoi_desc.setMode(mode);
		par_rez = params;
		return setMode(mode);
	}
	else
		return QString("Ошибка: неизвестный режим %1").arg(mode);
}
	
QString ProcessFrameInf::getINFCBK(const QByteArray& frame_data, \
									QVector<QByteArray>& cbk_inf_arr, bool& not_full)
{
	try
	{
		
		int byteNum = par_rez[8], startStr = par_rez[6], bytesInStr = par_rez[1], endStr = par_rez[7];
		
		int n = par_rez[0] * bytesInStr;
		
		if(frame_data.count() < n)
			return  QString("Размер файла %1 не соотвествует ожидаемому %2").arg(frame_data.count()).arg(n);

		QByteArray cbk_frame_inf;
			
		bool find_zero = false, is_null = false;
		if((cur_mode == "ПИ15") || (cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"))
		{	
			QVector<BYTE> cbk_byte_inf;
			int byte_ind = (byteNum - 1 + (startStr - 1) * bytesInStr);

			bool pi8 = ((cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"));
			//Если ПИ15 то на одну строку меньше, спасибо Сан Санычу!!!
			for(int j = startStr - 1, end_j = startStr + endStr - 1 - !pi8; j < end_j; ++j)
			{	
				if(!WORD(WORD(frame_data[byte_ind] <<8) | (frame_data[byte_ind + 1])))
				{
					find_zero = true;
					if(!cbk_frame_inf.isEmpty())
						cbk_inf_arr.push_back(cbk_frame_inf);

					/*if(pi8 && is_null)
						throw QString("Ошибка : нулевая информация ЦБК в более чем одной \
						строке(допустимо только в ПИ15)");*/

					is_null = true;
					cbk_frame_inf.clear();
				}
				else if(find_zero || pi8)
				{
					int tmp_ind = cbk_frame_inf.size();
					cbk_frame_inf.resize(tmp_ind + 64);
					std::copy(frame_data.begin() + byte_ind, frame_data.begin() + byte_ind + 64, \
								cbk_frame_inf.begin() + tmp_ind);
				}

				byte_ind += bytesInStr;
			}
			
			if(!find_zero && !pi8)
				throw QString("Не найдено строк без информации ЦБК.");

			if(!cbk_frame_inf.isEmpty())//если информация ЦБК не закончилась
			{
				cbk_inf_arr.push_back(cbk_frame_inf);
				if(!pi8)
					not_full = true;
			}
		}
		if(cur_mode == "ВТФ")
		{
			for(int j = startStr - 1, end_j = startStr + endStr - 1; j < end_j; ++j)
				for(int k = 0; k < 8; ++k)			
				{
					int byte_ind = (byteNum - 1 + j * bytesInStr + 2 + k * 74);//самый первый индекс

					if(!WORD((WORD(frame_data[byte_ind]) << 8) | (frame_data[byte_ind + 1])))
					{
						find_zero = true;
						if(!cbk_frame_inf.isEmpty())
							cbk_inf_arr.push_back(cbk_frame_inf);
							
						/*if(is_null)
							throw QString("Нулевая информация ЦБК в более чем одной строке");*/
							
						is_null = true;
						cbk_frame_inf.clear();
					}
					else/* if(find_zero)*/
					{
						is_null = false;
						int tmp_ind = cbk_frame_inf.size();
						cbk_frame_inf.resize(tmp_ind + 64);
						std::copy(frame_data.begin() + byte_ind, frame_data.begin() + byte_ind + 64, \
									cbk_frame_inf.begin() + tmp_ind);
					}
				}

			if(!cbk_frame_inf.isEmpty())//если информация ЦБК не закончилась
				cbk_inf_arr.push_back(cbk_frame_inf);
		}
	}
	catch(const QString& str)
	{
		return str;
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getINFCBK" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getINFCBK");
	}
	if(cbk_inf_arr.isEmpty())
		return QString("Отсутствует информация ЦБК в кадре");

	return "";
}

void ProcessFrameInf::sortCBKInfToArrays(const QByteArray& cbk_arr_list, FrameInf::CBK_DATA_M& cbk_data, \
	int block_count, QString& inf_str)
{
	try
	{
		/*QString f_name = QCoreApplication::applicationDirPath() + "/CBK_ARR.bin";
		QFile frame_file2(f_name);
		if(frame_file2.open(QIODevice::WriteOnly))
		{
			frame_file2.write(cbk_arr_list);
			frame_file2.close();
		}*/

		int M1_count = 0;
		FrameInf::M_ARR_DATA bv_frame_data;
		for(int i = 0, n = cbk_arr_list.count(); i < n; i += 64)
		{
			BYTE first = cbk_arr_list[i];
			if((i + 1) == n)
				break;

			BYTE second = cbk_arr_list[i + 1];
			WORD cur_word = second | (WORD(first) << 8);//first  | (WORD(second) << 8);

			if(cur_word && m_id_arr.contains(cur_word))
			{
				QPair<int, int> msg_info = m_id_arr.value(cur_word);

				int m_ind = msg_info.first, msg_num = msg_info.second - 1;

				QMap<WORD, WORD> M_data = bv_frame_data.contains(m_ind) 
												? bv_frame_data.value(m_ind) 
												: QMap<WORD, WORD>();

				if((m_ind == M1) && (msg_num == 0))//текущее бортовое время из массива М1
				{
					++M1_count;
					
					if((i + 3) >= n)
						break;

					BYTE bv_first = cbk_arr_list[i + 2];
					BYTE bv_second = cbk_arr_list[i + 3];
					int tbv = bv_second | (WORD(bv_first) << 8);
					if(!bv_frame_data.isEmpty() && (block_count == 1) && (prev_bv >= 0))
					{
						
						if(cbk_data.contains(prev_bv))
							mergeCBKInfMaps(bv_frame_data, cbk_data.value(prev_bv));

						cbk_data.insert(prev_bv, bv_frame_data);

						bv_frame_data = FrameInf::M_ARR_DATA();

						if(!M_data.isEmpty())
							M_data = QMap<WORD, WORD>();
					}

					prev_bv = tbv;
					QTime time = QTime(0,0,0,0).addSecs(prev_bv * 4);
					inf_str += "\nБлок информации ЦБК ";
					inf_str += QString("БВ: %1 (0x%2).")
						.arg(time.toString("hh:mm:ss"))
						.arg(prev_bv, 4, 16, QChar('0'));
				}
				if(prev_bv == -1)
					continue;
		
				int ind = (first == 2) ? M_data.count() : msg_num * 32;
					
				M_data.insert(ind, cur_word);
				for(int j = 2; j < 64; ++j)//первые 2 байта индентификатор
				{
					if((i + j + 1) >= n)
						break;

					BYTE data_first = cbk_arr_list[i + j];
					BYTE data_second = cbk_arr_list[i + (++j)];
					M_data.insert(++ind, WORD(data_second | (WORD(data_first) << 8)));
				}
				bv_frame_data.insert(m_ind, M_data);
			}
		}
		if(!bv_frame_data.isEmpty())
		{
			inf_str += " Массивы блока данных: ";
			for(auto itr(bv_frame_data.begin()), end(bv_frame_data.end()); itr != end; ++itr)
			{
				int ind = itr.key();
				auto tmp_msgs = itr.value();
				int need_msgs = getArrayNeedMsgs(ind);
				QString m_arr_str = "";
				/*if(!tmp_msgs.isEmpty())
				{
					QList<WORD> keys = tmp_msgs.keys();
					int n = keys.count() / 32;
					if((ind == M2) || (ind == M3))
						m_arr_str += QString("(принято %1 сообщ.)").arg(n);
					else
					{
						if(n != need_msgs)
						{
							m_arr_str += "(принято ";
							for(int i = 0; i < n; ++i)
								m_arr_str += QString("%1,").arg((keys[i * 32] / 32) + 1);

							m_arr_str.chop(1);
							m_arr_str += " сообщ.)";
						}
					}
				}*/
				inf_str += QString("М%1%2 ").arg(itr.key() + 1).arg(m_arr_str);
			}
		}
		if(prev_bv >= 0)
		{
			if(cbk_data.contains(prev_bv))
				mergeCBKInfMaps(bv_frame_data, cbk_data.value(prev_bv));

			cbk_data.insert(prev_bv, bv_frame_data);
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol(QString("Ошибка в sortCBKInfToArrays: %1").arg(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Неизвестная ошибка при обработке инф. ЦБК");
	}
}
QString ProcessFrameInf::compareData(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, \
									 int M_num, MArray::ERR_TYPE& err_type) const
{
	try
	{
		MArray m_arr_desc  = mca_desc_map.contains(M_num) ? mca_desc_map[M_num] 
														  : MArray("", "Отсутствует описание"); 
	
		QString tmp_str = m_arr_desc.compare(m_map, et_map, err_type).trimmed();
		QString desc = m_arr_desc.getDesc().isEmpty() ? "" 
						: QString("(%2)").arg(m_arr_desc.getDesc());
		if(!tmp_str.isEmpty())
		{
			QString ret_str = QString("Массив M%1%2").arg(M_num + 1).arg(desc);
			MDataChecker::createTableHeader(ret_str);
			ret_str += tmp_str;
			return ret_str;
		}
	}
	catch(const std::exception& e)
	{
		return "Отладочная информация: исключение в ProcessFrameInf::compareData" + QString(e.what());
	}
	catch(...)
	{
		return "Отладочная информация: неизвестное исключение в ProcessFrameInf::compareData";
	}
	return  ""; 
}

QString ProcessFrameInf::compareData(const QMap<WORD, WORD>& m_map, const QMap<WORD, WORD>& et_map, \
									int M_num, MArray::ERR_TYPE& err_type) const
{
	try
	{
		MArray m_arr_desc  = mca_desc_map.contains(M_num) ? mca_desc_map[M_num] 
														  : MArray("", "Отсутствует описание"); 

		QMap<int, QVariant> tmp_et_map;
		for(auto itr(et_map.begin()), end(et_map.end()); itr != end; ++itr)
			tmp_et_map.insert(itr.key(), QVariant(itr.value()));

		QString ret_str = m_arr_desc.compare(m_map, tmp_et_map, err_type, true);

		return ret_str.isEmpty() ? ret_str : QString("Массив M%1(%2)")
												.arg(M_num + 1)
												.arg(m_arr_desc.getDesc()) 
											+ ret_str;
	}
	catch(const std::exception& e)
	{
		return "Отладочная информация: исключение в ProcessFrameInf::compareData2" + QString(e.what());
	}
	catch(...)
	{
		return "Отладочная информация: неизвестное исключение в ProcessFrameInf::compareData2";
	}
}

void ProcessFrameInf::clearData()
{
	QMutexLocker lock(&mutex);
	frames_inf.clear();
	frames_max = getMaxFrames(cur_mode);
	if (frames_inf.capacity() != frames_max)
		frames_inf.set_capacity(frames_max);
	prev_bv = -1;
}

void ProcessFrameInf::getSortCBKData(int tbv, FrameInf::M_ARR_DATA& ret_inf)
{
	try
	{
		QMutexLocker lock(&mutex);
		auto end = frames_inf.end();
		auto itr = std::find_if(frames_inf.begin(), end, 
									[tbv](const FrameInf& fi){return fi.containsTBV(tbv);}
							   );
		if(itr != end)
		{
			ret_inf = itr->getCBKInf().value(tbv);
			//ищем в след кадре эту же временную метку
			if((++itr != end) && itr->containsTBV(tbv))
				mergeCBKInfMaps(ret_inf, itr->getCBKInf().value(tbv));
		}
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getSortCBKData" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getSortCBKData");
	}
}

void ProcessFrameInf::getReceiveData(QList<FrameInf>& list)
{
	list.clear();
	QMutexLocker lock(&mutex);
	std::copy(frames_inf.begin(), frames_inf.end(), std::back_inserter(list));
}

QString ProcessFrameInf::setMode(const QString& mode)
{
	CBK_INF_XMLParser xml_parser;
	QString err_str = "";
	mca_desc_map = xml_parser.getFrameDescription(mode, err_str);
	m_id_arr = xml_parser.getIDMap();
	m_msg_count = xml_parser.getMsgsCountMap();
	cur_mode = mode;
	
	return err_str;
}
void ProcessFrameInf::mergeCBKInfMaps(QMap<int, QMap<WORD, WORD> >& main_map, \
									  const QMap<int, QMap<WORD, WORD> >& add_map) const
{
	for(auto itr(add_map.begin()), end(add_map.end()); itr != end; ++itr)
	{
		int ind = itr.key();
		if(main_map.contains(ind))
		{
			QMap<WORD, WORD> tmp_map = main_map.value(ind);

			for(auto m_itr(itr.value().begin()), m_end(itr.value().end()); m_itr != m_end; ++m_itr)
				tmp_map.insert(m_itr.key(), m_itr.value());

			main_map.insert(ind, tmp_map);
		}
		else
			main_map.insert(ind, itr.value());
	}
}

QString ProcessFrameInf::fetchCBKInf(const QByteArray& receive_inf, FrameInf& fi)
{
	QString ret_str = "", err_str = "";
	try
	{
		QVector<QByteArray> cbk_inf_arr;
		err_str = getINFCBK(receive_inf, cbk_inf_arr, not_full);

		if(err_str.isEmpty())
		{
			int cbk_inf_blocks_in_frame = cbk_inf_arr.count();
			for(auto itr(cbk_inf_arr.begin()), end(cbk_inf_arr.end()); itr != end; ++itr)
				sortCBKInfToArrays(*itr, fi.getCBKInfForUpdate(), cbk_inf_blocks_in_frame, ret_str);
		}
		else
		{
			QString tmp_str = err_str;
			if(!ret_str.isEmpty())
				tmp_str += "\n" + ret_str;
			//emit toProtocol(err_str);
			return tmp_str;
		}
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::fetchCBKInf" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::fetchCBKInf");
	}
	return ret_str;
}

QString ProcessFrameInf::fetchInf(const QByteArray& receive_inf, bool need_sync, bool imit_inf,
																const QString& fname_with_psp)
{

	QString ret_str = "", err_str = "";
	try
	{
		int bytes_in_str = par_rez[1], str_count = par_rez[0]; 
		if(receive_inf.count() != (bytes_in_str  *str_count))
			return QString("Размер кадра %1 не соответствует требуемому кадр %2")
						.arg(receive_inf.count()).arg(bytes_in_str * str_count);
		FrameInf fi;
		ret_str += fetchCBKInf(receive_inf, fi);
		ret_str += "\n" + fi.fetchAndCheck(	receive_inf, 
											par_rez, 
											(cur_mode == "ПИ15"), 
											imit_inf, 
											err_str
										  );
		CHBN_cnt += fi.CHBN;
		QString inf_str = "";
		fi.bkoi_res = true;
		if((cur_mode == "ПИ8") || (cur_mode == "ПИ15"))
		{
			typedef MessagesData MD;
			typedef MessagesData_2 MD_2;
			const QList<int> show_si_par_list = QList<int>() << MD::N_CEL << MD::SHST 
															 << MD::DLST << MD::T_OBN 
															 << MD::AZST << MD::DAZST;
			const QList<int> show_si_par_list_2 = QList<int>() << MD_2::N_CEL << MD_2::SHST
															<< MD_2::DLST << MD_2::T_OBN_S;
												
			
			QString bkoi_str = "";
			fi.bkoi_res = getBKOIDesc().checkTextInf(receive_inf, bkoi_str);

			inf_str += "\n-------------Результат анализа информации БКОИ-------------\n";
			
			if(!fname_with_psp.isEmpty())//Поиск и вывод целей
			{
				
				MessagesData msg_data;
				MessagesData_2 msg_data_2;
				catchMessagesFromOneFrame(fname_with_psp.toStdString(), &msg_data, &msg_data_2);
				if(!msg_data.data.empty())
				{
					inf_str += "\n-------------Обнаруженные цели 1-го типа-------------";
					for(auto itr(msg_data.data.begin()), end(msg_data.data.end()); itr != end; ++itr)
					{
						inf_str += "\n-----------------------------------------------------------\n";
						inf_str += mdcc.msgToString(*itr, show_si_par_list);
						inf_str += "\n-----------------------------------------------------------\n";
					}
				}
				if (!msg_data_2.data.empty())
				{
					inf_str += "\n-------------Обнаруженные цели 2-го типа-------------";
					for (auto itr(msg_data_2.data.begin()), end(msg_data_2.data.end()); itr != end; ++itr)
					{
						inf_str += "\n-----------------------------------------------------------\n";
						inf_str += mdcc.msgToString(*itr, show_si_par_list_2, true);
						inf_str += "\n-----------------------------------------------------------\n";
					}
				}
			}

			inf_str += fi.bkoi_res ? "\nУСПЕШНО: ошибок анализа нет." : bkoi_str;
			inf_str += "\n-----------------------------------------------------------\n";
		}

		ret_str += "\n" + inf_str;
		/*if(!err_str.isEmpty())
			emit toProtocol(err_str);*/

		QMutexLocker lock(&mutex);
		frames_inf.push_back(fi);
		emit frameReceived(&frames_inf[frames_inf.size() - 1], need_sync);
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::fetchInf" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::fetchInf");
	}
	return ret_str;
}

QList<int> ProcessFrameInf::getBVList()
{
	QMutexLocker lock(&mutex);
	QList<int> bv_list;
	std::for_each(frames_inf.begin(), frames_inf.end(), 
						[&bv_list](FrameInf fi){bv_list.append(fi.getBVList());}
				 );

	return QSet<int>::fromList(bv_list).toList();
}

bool ProcessFrameInf::getRealBV(int& tbv1, int& tbv2, int& start_ind, int& end_ind, QStringList& ret_str_list)
{
	try
	{
		if(!frames_inf.size())
		{
			toProtocol("Отсутствуют принятые кадры.");
			return false;
		}

		if(tbv1 > tbv2)
		{
			int tmp = tbv2;
			tbv2 = tbv1;
			tbv1 = tmp;
		}

		auto end_itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
								[tbv2](const FrameInf& fi) {return fi.getBVList().contains(tbv2);}
								);

		auto start_itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
								[tbv1](const FrameInf& fi) {return fi.getBVList().contains(tbv1);}
								);

		/*if((start_itr == frames_inf.end()) && (end_itr == frames_inf.end()))
		{
			ret_str_list.push_back("Отсутствует БВ для обеих границ заданного интервала");
			return false;
		}*/
		if((tbv1 == 0) || (start_itr == frames_inf.end()))
		{
			QList<int> vals;//Ищем первый кадр с данными ЦБК
			start_itr = frames_inf.begin();
			while(vals.isEmpty())
			{
				vals = start_itr->getBVList();
				if(vals.isEmpty() && (++start_itr == frames_inf.end()))
				{
					toProtocol("Отсутствуют массивы ЦБК в кадрах.");
					return false;
				}
			}
		}
		
		int old_tbv = tbv1;
		if(tbv1 != 0)
		{
			if(start_itr != frames_inf.end())//поиск границы
			{
				QList<int> frame_bv_list = start_itr->getBVList();

				//поиск следующего кадра с дискретом БВ
				if(tbv1 > frame_bv_list.last())
				{
					while(frames_inf.end() != (++start_itr))
					{
						frame_bv_list = start_itr->getBVList();
						if(tbv1 <= frame_bv_list.last())
						{
							auto tmp_bv_itr = std::find_if(frame_bv_list.begin(), frame_bv_list.end(), \
										[tbv1](const int& val) {return tbv1 < val;}
									);

							if(tmp_bv_itr == frame_bv_list.end())
								tbv1 = frame_bv_list.last();
							else
								tbv1 = *tmp_bv_itr;
							
							break;
						}
					}
				}
				else if(!frame_bv_list.contains(tbv1))
				{
					tbv1 = *(std::find_if(frame_bv_list.begin(), frame_bv_list.end(), \
										[tbv1](const int& val) {return tbv1 < val;}
									));
				}

				if(old_tbv != tbv1)
					ret_str_list.push_back(QString("Отсутствует заданное БВ %1 контроль c %2")
								.arg(QTime(0,0,0,0).addSecs(old_tbv * 4).toString("hh:mm:ss"))
								.arg(QTime(0,0,0,0).addSecs(tbv1 * 4).toString("hh:mm:ss")));
			}
		}
		else
			tbv1 = start_itr->getBVList().first();

		if((start_itr == frames_inf.end()) || (tbv1 > tbv2))
		{
			ret_str_list.push_back(QString("Нет данных в интервале БВ %1 - %2")
							.arg(QTime(0,0,0,0).addSecs( ((tbv1 > tbv2) ? old_tbv : tbv1) * 4).toString("hh:mm:ss"))
							.arg(QTime(0,0,0,0).addSecs(tbv2 * 4).toString("hh:mm:ss")));
			return false;
		}
	
		if(end_itr == frames_inf.end())//поиск правой границы
		{
			int old_tbv = tbv2;
			QList<int> frame_bv_list = (frames_inf.end() - 1)->getBVList();
			int end_tbv = frame_bv_list.last();
			//поиск следующего кадра с предыдущим дискретом БВ
			if(end_tbv > tbv2)
			{
				while(start_itr != (--end_itr))
				{
					frame_bv_list = end_itr->getBVList();
					if(frame_bv_list.isEmpty())
						continue;

					if(tbv2 <= end_itr->getBVList().last())
					{
						auto internal_tmp_bv_itr = std::find_if(frame_bv_list.begin(), frame_bv_list.end(), \
																[tbv2](const int& val) {return tbv2 >= val;});

						if(frame_bv_list.end() == internal_tmp_bv_itr)
							continue;

						tbv2 = *(internal_tmp_bv_itr);
						break;
					}
				}

				++end_itr;
			}
			else
				tbv2 = end_tbv;

			ret_str_list.push_back(QString("Отсутствует заданное БВ %1 контроль до %2")
						.arg(QTime(0,0,0,0).addSecs(old_tbv * 4).toString("hh:mm:ss"))
						.arg(QTime(0,0,0,0).addSecs(tbv2 * 4).toString("hh:mm:ss")));
		}
		else
			++end_itr;

		start_ind = std::distance(frames_inf.begin(), start_itr);
		end_ind = std::distance(frames_inf.begin(), end_itr);

		return true;
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getRealBV" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getRealBV");
	}
	return false;
}

bool ProcessFrameInf::getFullMArrayBeforeBV(int tbv1, int tbv2, QList<int> num_list, 
	FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list)
{
	try
	{
		QMutexLocker lock(&mutex);

		int start_ind = -1, end_ind = -1, start_bv_rec = -1, end_bv_rec = -1;
		if(!getRealBV(tbv1, tbv2, start_ind, end_ind, ret_str_list))
			return false;

		auto start_itr = frames_inf.begin();
		if(start_ind != -1)
			std::advance(start_itr, start_ind);

		auto end_itr = frames_inf.begin();

		if((end_ind == frames_inf.size()) || (end_ind == -1))
			end_itr = frames_inf.end();
		else
			std::advance(end_itr, end_ind);

		ret_map.clear();
		foreach(int m_num, num_list)
		{
			auto itr = start_itr;
			QMap<WORD, WORD> tmp_arr, ret_arr;
			bool first = true;
		
			while(itr != end_itr)
			{
				int cur_bv_ind = 0;
				QList<int> cur_bv_list = itr->getBVList();
				auto cbk_inf = itr->getCBKInf();
				auto cbk_itr = 	cbk_inf.begin(), end = cbk_inf.end();
				if(first)
				{
					cbk_itr = cbk_inf.find(tbv1);
					cur_bv_ind = std::distance(cbk_inf.begin(), cbk_itr);
					first = false;
				}
				if((itr + 1)== end_itr)
				{
					auto tmp_itr = std::find_if(cur_bv_list.begin(), cur_bv_list.end(), \
								[tbv2](const int& val) {return tbv2 <= val;}
							);

					int ind = std::distance(cur_bv_list.begin(), tmp_itr) + 1;
					end = cbk_inf.begin() + ind;
				}
				for(; cbk_itr != end; ++cbk_itr)
				{
					FrameInf::M_ARR_DATA  bv_inf = cbk_itr.value();

					if(!bv_inf.contains(m_num))
						continue;

					QMap<WORD, WORD> m_map = bv_inf.value(m_num);

					if(tmp_arr.isEmpty())
					{
						start_bv_rec = cur_bv_list.at(cur_bv_ind);
						tmp_arr = m_map;
					}
					else
					{
						for(auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
						{
							//если появились данные которые уже есть
							if(tmp_arr.contains(itr.key()))
							{
								//проверка что массив полностью собран
								if(tmp_arr.count() >= (getArrayNeedMsgs(m_num) * 32))
								{
									if(m_num == ProcessFrameInf::M3)//Специально для Паши Филатова
									{
										for(auto itr(tmp_arr.begin()), end(tmp_arr.end()); itr != end; ++itr)
															ret_arr[itr.key()] = tmp_arr[itr.key()];
									}
									else
										ret_arr = tmp_arr;

									end_bv_rec = cur_bv_list.at(cur_bv_ind);
									tmp_arr.clear();//данные старой порции удаляем
								}
							}
			
							tmp_arr.insert(itr.key(), itr.value());
						}
					}
				}
				if(tmp_arr.count() >= (getArrayNeedMsgs(m_num) * 32))
				{
					if(m_num == ProcessFrameInf::M3)//Специально для Паши Филатова
					{
						for(auto itr(tmp_arr.begin()), end(tmp_arr.end()); itr != end; ++itr)
											ret_arr[itr.key()] = tmp_arr[itr.key()];
					}
					else
						ret_arr = tmp_arr;
					end_bv_rec = cur_bv_list.at(cur_bv_ind);
					tmp_arr.clear();
				}
				++itr;
				++cur_bv_ind;
			}
			if(!ret_arr.isEmpty())
			{
				QString ret_str = "";
				ret_str += QString("Массив М%1\n").arg(m_num + 1);
				int i = 0;
				for(auto itr(ret_arr.begin()), end(ret_arr.end()); itr != end; ++itr)
				{
					if((i > 0) && (i % 4))
						ret_str += "\t";

					QString tmp_str_val = QString("%1 ").arg(itr.value(), 4, 16, QChar('0'));
					ret_str += "0x" + tmp_str_val;
					if(++i == 32)
					{
						ret_str += "\n";
						i = 0;
					}
				}
				ret_str_list.push_back(ret_str);
				ret_map.insert(m_num, ret_arr);
			}
			if(end_bv_rec != -1)
			{
				QString tmp = "";
				if(start_bv_rec != end_bv_rec)
				{
					tmp = QString("%1 - %2")
					.arg(QTime(0,0,0,0).addSecs(start_bv_rec * 4).toString("hh:mm:ss"))
					.arg(QTime(0,0,0,0).addSecs(end_bv_rec* 4).toString("hh:mm:ss"));
				}
				else
					tmp = QTime(0,0,0,0).addSecs(start_bv_rec * 4).toString("hh:mm:ss");

				tbv.push_back(tmp);
			}
			else
				tbv.push_back("");
		}
		return true;
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getFullMArrayBeforeBV" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getFullMArrayBeforeBV");
	}
	return false;
}

bool ProcessFrameInf::getPartialMArrayBeforeBV(int tbv1, int tbv2, QMap<int, int> arrays,
	FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list)
{
	try
	{
		QMutexLocker lock(&mutex);

		int start_ind = -1, end_ind = -1, start_bv_rec = -1, end_bv_rec = -1;
		if (!getRealBV(tbv1, tbv2, start_ind, end_ind, ret_str_list))
			return false;

		auto start_itr = frames_inf.begin();
		if (start_ind != -1)
			std::advance(start_itr, start_ind);

		auto end_itr = frames_inf.begin();

		if ((end_ind == frames_inf.size()) || (end_ind == -1))
			end_itr = frames_inf.end();
		else
			std::advance(end_itr, end_ind);

		ret_map.clear();
		foreach(int m_num, arrays.keys())
		{
			const int needed_words = arrays[m_num];
			auto itr = start_itr;
			QMap<WORD, WORD> tmp_arr, ret_arr;
			bool first = true;

			while (itr != end_itr)
			{
				int cur_bv_ind = 0;
				QList<int> cur_bv_list = itr->getBVList();
				auto cbk_inf = itr->getCBKInf();
				auto cbk_itr = cbk_inf.begin(), end = cbk_inf.end();
				if (first)
				{
					cbk_itr = cbk_inf.find(tbv1);
					cur_bv_ind = std::distance(cbk_inf.begin(), cbk_itr);
					first = false;
				}
				if ((itr + 1) == end_itr)
				{
					auto tmp_itr = std::find_if(cur_bv_list.begin(), cur_bv_list.end(), \
						[tbv2](const int& val) {return tbv2 <= val; }
					);

					int ind = std::distance(cur_bv_list.begin(), tmp_itr) + 1;
					end = cbk_inf.begin() + ind;
				}
				for (; cbk_itr != end; ++cbk_itr)
				{
					FrameInf::M_ARR_DATA  bv_inf = cbk_itr.value();

					if (!bv_inf.contains(m_num))
						continue;

					QMap<WORD, WORD> m_map = bv_inf.value(m_num);

					if (tmp_arr.isEmpty())
					{
						start_bv_rec = cur_bv_list.at(cur_bv_ind);
						tmp_arr = m_map;
					}
					else
					{
						for (auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
						{
							//если появились данные которые уже есть
							if (tmp_arr.contains(itr.key()))
							{
								//проверка что массив полностью собран
								if (tmp_arr.count() >= needed_words)
								{
									if (m_num == ProcessFrameInf::M3)//Специально для Паши Филатова
									{
										for (auto itr(tmp_arr.begin()), end(tmp_arr.end()); itr != end; ++itr)
											ret_arr[itr.key()] = tmp_arr[itr.key()];
									}
									else
										ret_arr = tmp_arr;

									end_bv_rec = cur_bv_list.at(cur_bv_ind);
									tmp_arr.clear();//данные старой порции удаляем
								}
							}

							tmp_arr.insert(itr.key(), itr.value());
						}
					}
				}
				if (tmp_arr.count() >= needed_words)
				{
					if (m_num == ProcessFrameInf::M3)//Специально для Паши Филатова
					{
						for (auto itr(tmp_arr.begin()), end(tmp_arr.end()); itr != end; ++itr)
							ret_arr[itr.key()] = tmp_arr[itr.key()];
					}
					else
						ret_arr = tmp_arr;
					end_bv_rec = cur_bv_list.at(cur_bv_ind);
					tmp_arr.clear();
				}
				++itr;
				++cur_bv_ind;
			}
			if (!ret_arr.isEmpty())
			{
				QString ret_str = "";
				ret_str += QString("Массив М%1\n").arg(m_num + 1);
				int i = 0;
				for (auto itr(ret_arr.begin()), end(ret_arr.end()); itr != end; ++itr)
				{
					if ((i > 0) && (i % 4))
						ret_str += "\t";

					QString tmp_str_val = QString("%1 ").arg(itr.value(), 4, 16, QChar('0'));
					ret_str += "0x" + tmp_str_val;
					if (++i == 32)
					{
						ret_str += "\n";
						i = 0;
					}
				}
				ret_str_list.push_back(ret_str);
				ret_map.insert(m_num, ret_arr);
			}
			if (end_bv_rec != -1)
			{
				QString tmp = "";
				if (start_bv_rec != end_bv_rec)
				{
					tmp = QString("%1 - %2")
						.arg(QTime(0, 0, 0, 0).addSecs(start_bv_rec * 4).toString("hh:mm:ss"))
						.arg(QTime(0, 0, 0, 0).addSecs(end_bv_rec * 4).toString("hh:mm:ss"));
				}
				else
					tmp = QTime(0, 0, 0, 0).addSecs(start_bv_rec * 4).toString("hh:mm:ss");

				tbv.push_back(tmp);
			}
			else
				tbv.push_back("");
		}
		return true;
	}
	catch (const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getFullMArrayBeforeBV" + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getFullMArrayBeforeBV");
	}
	return false;
}

bool ProcessFrameInf::getAllFullDataFromIntervalBV(int tbv1, int tbv2, int m_num, QList<QMap<WORD, WORD> >&  full_arr_list)
{
	try
	{
		QMutexLocker lock(&mutex);

		int start_ind = -1, end_ind = -1;
		if(!getRealBV(tbv1, tbv2, start_ind, end_ind, QStringList()))
			return false;

		auto start_itr = frames_inf.begin();
		if(start_ind != -1)
			std::advance(start_itr, start_ind);

		auto end_itr = frames_inf.begin();

		if((end_ind == frames_inf.size()) || (end_ind == -1))
			end_itr = frames_inf.end();
		else
		std::advance(end_itr, end_ind);

		auto itr = start_itr;
		QMap<WORD, WORD> tmp_arr, ret_arr;
		bool first = true;
		
		while(itr != end_itr)
		{
			int cur_bv_ind = 0;
			QList<int> cur_bv_list = itr->getBVList();
			auto cbk_inf = itr->getCBKInf();
			auto cbk_itr = 	cbk_inf.begin(), end = cbk_inf.end();
			if(first)
			{
				cbk_itr = cbk_inf.find(tbv1);
				cur_bv_ind = std::distance(cbk_inf.begin(), cbk_itr);
				first = false;
			}
			if((itr + 1)== end_itr)
			{
				auto tmp_itr = std::find_if(cur_bv_list.begin(), cur_bv_list.end(), \
							[tbv2](const int& val) {return tbv2 <= val;}
						);

				int ind = std::distance(cur_bv_list.begin(), tmp_itr) + 1;
				end = cbk_inf.begin() + ind;
			}
			for(; cbk_itr != end; ++cbk_itr)
			{
				FrameInf::M_ARR_DATA  bv_inf = cbk_itr.value();

				if(!bv_inf.contains(m_num))
					continue;

				QMap<WORD, WORD> m_map = bv_inf.value(m_num);

				if(tmp_arr.isEmpty())
					tmp_arr = m_map;
				else
				{
					for(auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
					{
						//если появились данные которые уже есть
						if(tmp_arr.contains(itr.key()))
						{
							//проверка что массив полностью собран
							if(tmp_arr.count() == (getArrayNeedMsgs(m_num) * 32))
								full_arr_list.push_back(tmp_arr);

							tmp_arr.clear();//данные старой порции удаляем
						}
			
						tmp_arr.insert(itr.key(), itr.value());
					}
				}
			}
			if(tmp_arr.count() >= (getArrayNeedMsgs(m_num) * 32))
			{
				full_arr_list.push_back(tmp_arr);
				tmp_arr.clear();
			}
			++itr;
			++cur_bv_ind;
		}
		return true;
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getAllFullDataFromIntervalBV" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getAllFullDataFromIntervalBV");
	}
	return false;
}

void ProcessFrameInf::getMArrayForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map)
{
	try
	{
		QMutexLocker lock(&mutex);
		auto itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
								[tbv](const FrameInf& fi) {return fi.getBVList().contains(tbv);}
	
						);

		bool first = true;
		while(itr != frames_inf.end())
		{
			auto cbk_inf = itr->getCBKInf();
			auto cbk_itr = 	cbk_inf.begin(), end = cbk_inf.end();
			if(first)
			{
				cbk_itr = cbk_inf.find(tbv);
				first = false;
			}
			for(; cbk_itr != end; ++cbk_itr)
			{
				FrameInf::M_ARR_DATA& bv_inf = cbk_itr.value();

				if(!bv_inf.contains(m_num))
					continue;

				QMap<WORD, WORD> m_map = bv_inf.value(m_num);

				if(ret_map.isEmpty())
					ret_map = m_map;
				else
				{
					for(auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
					{
						if(ret_map.contains(itr.key()))
							return;
			
						ret_map.insert(itr.key(), itr.value());
					}
				}
			}
		}
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getMArrayForBV" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getMArrayForBV");
	}
}

BKOIInfDescriptor& ProcessFrameInf::getBKOIDesc()
{
	return bkoi_desc;
}

void ProcessFrameInf::getM23ForBV(int m23_sec, QMap<WORD, WORD>& ret_map, int stop_bv)
{
	try
	{
		QMutexLocker lock(&mutex);
		auto itr = (stop_bv == -1) ? frames_inf.begin() 
				: std::find_if(frames_inf.begin(), frames_inf.end(), \
				[stop_bv](const FrameInf& fi) {return fi.getBVList().contains(stop_bv); }

				);
		while(itr != frames_inf.end())
		{
			const auto& cbk_inf = itr->getCBKInf();
			auto cbk_itr = 	cbk_inf.begin(), end = cbk_inf.end();
			
			for(; cbk_itr != end; ++cbk_itr)
			{
				if (!cbk_itr.value().contains(ProcessFrameInf::M23) || (cbk_itr.key() != stop_bv))
					continue;

				QMap<WORD, WORD> m_map = cbk_itr.value().value(ProcessFrameInf::M23);
				if(m_map.contains(1) && m_map.contains(2))
				{
					if(!ret_map.isEmpty())
						return;

					quint32 sec = ((quint32(m_map[2]) << 16) + m_map[1]);//в секундах, а не дискретах
					
					if (m23_sec == sec)
						ret_map = m_map;
				}
				else if(!ret_map.isEmpty())
				{
					for(auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
					{
						if(ret_map.contains(itr.key()))
							return;

						ret_map.insert(itr.key(), itr.value());
					}
				}
				if(ret_map.count() == (getArrayNeedMsgs(ProcessFrameInf::M23) * 32))
					return;
			}
			++itr;
		}
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в ProcessFrameInf::getM23ForBV" + QString(e.what()));
	}
	catch(...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в ProcessFrameInf::getM23ForBV");
	}
}

QString ProcessFrameInf::compareUkpData(const QMap<int, QVariant>& et_map, 
										const QList<QMap<WORD, WORD> >& receive_vals)
{
	try
	{
		QList<EtalonData> et_ukp_list;
		for(auto et_itr(et_map.begin()), et_end(et_map.end()); 
							et_itr != et_end; ++et_itr)
		{
			QVariantList tmp_list = et_itr.value().toList();
			if(tmp_list.count() == 3)
			{
				et_ukp_list.push_back(EtalonData(tmp_list[0].toUInt(), tmp_list[1].toUInt(), 
																		tmp_list[2].toString())
										);
			}
		}

		QVariantList msgData;
		//int ind = 0;
		for(auto itr(receive_vals.begin()), end(receive_vals.end()); itr != end; ++itr)
		{
			int i = 0;
			for(auto in_itr(itr->begin()), in_end(itr->end()); in_itr != in_end; ++in_itr, ++i)
			{
				if(i % 32)
					msgData.push_back(quint16(in_itr.value()));
			}
			
			//убираем 11 «нулевых» слова в последнем сообщении М6
			for(int j = 0; j < UKP_RESERVE_WORD_COUNT; ++j)
				msgData.removeLast();

			/*if(ukp_checker.block_size == ind)
			{
				
			}*/
			ukp_checker.ProcessArray(msgData);
			//ind = 0;
			msgData.clear();
		}
		
		return ukp_checker.compareData(et_ukp_list);
	}
	catch(const std::exception& e)
	{
		return "\nОтладочная информация: исключение в ProcessFrameInf::compareUkpData" + QString(e.what());
	}
	catch(...)
	{
		return "\nОтладочная информация: неизвестное исключение в ProcessFrameInf::compareUkpData";
	}
}

bool ProcessFrameInf::checkUKPData(const QMap<int, QVariant>& et_map, int start_bv, 
									int end_bv, QString& ret_str)
{
	QList<QMap<WORD, WORD> > full_data_list;
	if(!getAllFullDataFromIntervalBV(start_bv, end_bv, M6, full_data_list))
	{
		ret_str += "\nОшибка при сборе исходных данных.";
		return false;
	}
	ret_str = compareUkpData(et_map, full_data_list);
	return ret_str.isEmpty();
}
