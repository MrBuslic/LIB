#include "cyclogram_vch.h"
#include <qfile.h>

CtrlVchClass::CtrlVchClass(QObject* parent) : QObject(parent)
{
	header_str =	"\n*** ------------- *** КОНТРОЛЬ ЦИКЛОГРАММЫ ВЧ *** ------------- ***";
	end_str =		"*** ------------- *** ----------------------- *** ------------- *** ";
}

bool CtrlVchClass::checkM23Data(const VchEventData& vch_data, const QMap<int, QVariant>& m23_et_map, 
		ProcessFrameInf& pfi, QString& ret_str)
{
	bool res = true;
	try
	{
		QMap<WORD, WORD> ret_map;
		if(m23_et_map.contains(0))
			pfi.getM23ForBV(m23_et_map.value(0).toString().toInt(), ret_map, vch_data.getStopBV());
		else
		{
			FrameInf::M_ARR_DATA values;
			QStringList tmp_list1, tmp_list2;
			//если не задано время в эталоне ищем просто последний массив в интервале
			pfi.getFullMArrayBeforeBV(vch_data.getStartBV(), vch_data.getStopBV(),
				QList<int>() << ProcessFrameInf::M23, values, tmp_list1, tmp_list2);
			if(!values.isEmpty())
				ret_map = values.value(ProcessFrameInf::M23);
			/*for(int i = vch_data.getStopBV(); i > vch_data.getStartBV(); --i)
			{
				pfi.getM23ForBV(i, ret_map);
				if(!ret_map.isEmpty())
					break;
			}*/
		}
		if(ret_map.isEmpty())
		{
			ret_str += "\nОтсутствует массив М23(МЧИ) в заданном интервале.";
			res = false;
		}
		else
		{
			QString err_str = "";
			mchi.checkM23Data(ret_map, m23_et_map, err_str);
			ret_str += "\n" + err_str;
			if (!err_str.isEmpty())
				res = false;
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в CtrlVchClass::checkM23Data" + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в CtrlVchClass::checkM23Data");
		return false;
	}
	return res;
}

bool CtrlVchClass::checkData(const VchEventData& vch_data, ProcessFrameInf& pfi, QString& ret_str)
{
	bool tmp_res = true;
	try
	{
		ret_str += header_str;

		const VchEventData::M_CI_ET& etalon = vch_data.getVCHData();
		VchEventData::M_NWORD_MAX_VALIDATE min_words = vch_data.getValidationMinimumWords();

		if(etalon.isEmpty())
		{
			toProtocol("Отсутствуют эталоны.");
			return false;
		}

		FrameInf::M_ARR_DATA values;
		QStringList tbv, res_list;
		QList<int> m_list = etalon.keys();
		/*if(etalon.contains(ProcessFrameInf::M6))
		{
			tmp_res = pfi.checkUKPData(etalon[ProcessFrameInf::M6], vch_data.getStartBV(), 
													vch_data.getStopBV(), ret_str);
			m_list.removeOne(ProcessFrameInf::M6);
		}*/
		if(m_list.contains(ProcessFrameInf::M23))//МЧИ, тут все по-другому
		{
			QString err_str = "";
			int M23 = ProcessFrameInf::M23;
			tmp_res &= checkM23Data(vch_data, etalon[M23], pfi, err_str);
			m_list.removeAll(M23);
			min_words.remove(M23);
			ret_str += err_str;
		}
	
		if(!m_list.isEmpty())
		{
			//bool tmp = pfi.getFullMArrayBeforeBV(vch_data.getStartBV(), vch_data.getStopBV(), m_list, values, tbv, res_list);
			bool tmp = pfi.getPartialMArrayBeforeBV(vch_data.getStartBV(), vch_data.getStopBV(), min_words, values, tbv, res_list);
			if(!tmp && !values.isEmpty())
			{
				//ret_str += res_list.join("\n");
				ret_str += "\nОшибка при сборе исходных данных.";
				tmp_res = false;
			}
			else
			{
				for(auto et_itr(etalon.begin()), et_end(etalon.end());  et_itr != et_end; ++et_itr)
				{
					int ind = et_itr.key();

					if(!m_res_list.contains(ind))
							m_res_list.insert(ind, VchMArrRes());

					if(!values.contains(ind))
					{
						QString tmp = QString("\nОтсутствует массив М%1").arg(ind + 1);
						ret_str += tmp;
						m_res_list[ind].addRes(vch_data.getEvNum(), tmp, vch_data.getDesc(), name);
						tmp_res = false;
						continue;
					}

					MArray::ERR_TYPE err;
					QString compare_res = pfi.compareData(values.value(ind), et_itr.value(), ind, err);					
					m_res_list[ind].addRes(vch_data.getEvNum(), compare_res, vch_data.getDesc(), name);

					if(!compare_res.isEmpty())
					{
						ret_str += "\n" + compare_res;
						tmp_res = false;
						continue;
					}
					/*else
					{
						ret_str += QString*("\n" + "Контроль массива М%1 - успех");
					}*/
				}
			}
		}
		ret_str += QString("\n==== |%1| Пункт %2 (%3) - %4\n%5")
							.arg(name)
							.arg(vch_data.getEvNum())
							.arg(vch_data.getDesc())
							.arg(tmp_res ? "УСПЕХ" : "ОШИБКА")
							.arg(end_str);
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в CtrlVchClass::checkData" + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в CtrlVchClass::checkData");
		return false;
	}
	return tmp_res;
}

void CtrlVchClass::ctrlData(ProcessFrameInf& pfi, int bv)
{
	try
	{
		QMutexLocker lock(&mtx);
		if(vch_ev_list.isEmpty())
			return;


		int first_bv = vch_ev_list.begin()->getStopBV();
		if(bv <= first_bv)
		{
			prev_bv = bv;
			return;
		}

		const int bv_22_30 = 0x4f1A, bv_00_15 = 0xe1;
		///Смотрим не было ли перехода через 0(тестовая)
		if((bv > (first_bv + bv_00_15)) && ((bv > bv_22_30) && (first_bv < bv_22_30)))
		{
			prev_bv = bv;
			return;
		}
		bool last_skip = false;

		VchEventData itr = vch_ev_list.takeFirst();
	
		/*while(bv > first_bv)
		{
			QString ret_str = header_str;
			ret_str += QString("==== |%1| Пункт %2 (%3) - ПРОПУЩЕН\nБортовое время %4(кол. дискрет %5) "\
								"превысило ожидаемое %6(кол. дискрет %7)\n%8")
								.arg(name)
								.arg(itr.getEvNum())
								.arg(itr.getDesc())
								.arg(QTime(0,0,0,0).addSecs(bv * 4).toString("hh:mm:ss"))
								.arg(bv)
								.arg(QTime(0,0,0,0).addSecs(first_bv * 4).toString("hh:mm:ss"))
								.arg(first_bv)
								.arg(end_str);
		
			steps_res.insert(itr.getEvNum(), 1);

			toProtocol(ret_str);
			if(!vch_ev_list.isEmpty())
			{
				itr = vch_ev_list.takeFirst();
				first_bv = itr.getStopBV();
			}
			else
			{
				last_skip = true;
				break;
			}
		}*/

		QString ret_str = "";
		if(!last_skip)
			steps_res.insert(itr.getEvNum(), !checkData(itr, pfi, ret_str));
	
		QList<int> vals = steps_res.values();
		int count_err = std::accumulate(vals.begin(), vals.end(),  0);

		if(vch_ev_list.isEmpty())
		{
			ret_str += QString("\n%3\nКонтроль циклограммы |%1| - ЗАВЕРШЕН. %2НОРМА\n%3")
							.arg(name).arg(count_err ? "НЕ " : "").arg(end_str.replace('-', '='));
			if(count_err)
			{
				ret_str += "\nОтчет по массивам: ";
				for(auto itr(m_res_list.begin()), end(m_res_list.end()); itr != end; ++itr)
				{
					if(itr.value().isFound())
					{
						QList<int> ev_ind_list = itr.value().getEvents();
						if(ev_ind_list.isEmpty())
							ret_str += QString("\n\tМ%1 - НОРМА").arg(itr.key() + 1);
						else
						{
							QString ev_str;
							foreach(int ev_i, ev_ind_list)
								ev_str += QString("%1,").arg(ev_i);
							ev_str.chop(1);

							ret_str += QString("\n\tМ%1 - НЕ НОРМА в шагах %2")
														.arg(itr.key() + 1).arg(ev_str);
						}
					}
					else
						ret_str += QString("\n\tМ%1 - отсутствует").arg(itr.key() + 1);
				}
				ret_str += "\n" + end_str.replace('-', '=');
			}
		}

		toProtocol(ret_str);
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в CtrlVchClass::ctrlData" + QString(e.what()));
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в CtrlVchClass::ctrlData");
	}
	prev_bv = bv;
}


bool CtrlVchClass::readData(const QString& fname, const QVariantList& steps)
{
	QMutexLocker lock(&mtx);
	//для новой циклограммы очищаем список результатов и сбрасывается счетчик пунктов
	steps_res.clear();
	vch_ev_list.clear();

	mchi.readXML();
	
	//ResourceLoader res_loader;
	QString path = fname;
	if(!fname.contains(QRegExp("^\\w\\:.*")))
			path = QCoreApplication::applicationDirPath() + "/" + fname;

	///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	QFile file(path);
	if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		toProtocol(QString("Ошибка открытия файла %1:\n%2").arg(file.fileName()).arg(file.errorString()));
		return false;
	}
	name = fname;

	header_str += QString("\n*** ------------- *** ЦИКЛОГРАММА |%1| *** ------------- ***").arg(name);

	QString res_data_str = file.readAll();
	file.close();
			
	if (res_data_str.isEmpty())
		return false;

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
			if(par_inf.first.compare(L"step"))
				continue;
			
			int step_num = par_inf.second.get<int>(L"<xmlattr>.num", -1);

			if(!steps.contains(step_num))
				continue;

			int start_bv = par_inf.second.get<int>(L"<xmlattr>.start_bv", 0);
			int stop_bv = par_inf.second.get<int>(L"<xmlattr>.stop_bv", 0);
			QString desc = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.desc", L""));

			VchEventData::M_CI_ET arr_data;

			BOOST_FOREACH(const wptree::value_type& mNode, par_inf.second)
			{
				if(mNode.first.compare(L"m"))
					continue;

				int m_num = mNode.second.get<int>(L"<xmlattr>.num", 0) - 1;
				QMap<int, QVariant> m_arr_data;

				BOOST_FOREACH(const wptree::value_type& valNode, mNode.second)
				{
					if(valNode.first.compare(L"etalon"))
						continue;

					int word_num = valNode.second.get<int>(L"<xmlattr>.word", 0) - 1;
					QString value = QString().fromStdWString(valNode.second.get<std::wstring>(L"<xmlattr>.value", L""));
					//if(m_num != ProcessFrameInf::M6)
					//{
						WordInf::TYPES et_type = WordInf::WORD_TYPE;
						int et_flags = 0;
					
						if(desc_map.contains(m_num))
						{
							et_type = desc_map.value(m_num).getWordType(word_num);

							if(et_type == WordInf::WORD_TYPE)
								et_flags =  desc_map.value(m_num).getWordFlags(word_num);
						}
						m_arr_data.insert(word_num, value);
					/*}
					else
					{
						
						QStringList vals = value.split(UkpDataChecker::getSeparator());
						if(vals.count() == 3)
						{
							m_arr_data.insert(word_num, QVariantList()	<< vals[0].toUInt() 
																		<< vals[1].toUInt() 
																		<< vals[2]);
						}
						else
							toProtocol(QString("Неправильный формат эталона для УКП %1(слово %2) " \
								", требуется : номер кадра|номер параметра|эталон")
											.arg(value).arg(word_num));
					}*/
					
				}

				arr_data.insert(m_num, m_arr_data);
			}

			unsigned short start_bv_word = start_bv / 4;
			unsigned short stop_bv_word = stop_bv/ 4;

			vch_ev_list.push_back(VchEventData(arr_data, start_bv_word, stop_bv_word, step_num,  
									QString("БВ(%1-%2) %3")
									.arg(QTime(0,0,0,0).addSecs(start_bv).toString("hh:mm:ss"))
									.arg(QTime(0,0,0,0).addSecs(stop_bv).toString("hh:mm:ss"))
									.arg(desc)));
		}
		return true;
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в CtrlVchClass::ctrlData" + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в CtrlVchClass::ctrlData");
	}
	return true;
}

void CtrlVchClass::stopCheck()
{	
	try
	{
		QMutexLocker lock(&mtx);

		if(vch_ev_list.isEmpty())
			toProtocol(QString("Контроль циклограммы |%1| - УЖЕ завершен.").arg(name));
		else
		{
			vch_ev_list.clear();
			QList<int> vals = steps_res.values();
			int count_err = std::accumulate(vals.begin(), vals.end(),  0);
			toProtocol(QString("Контроль циклограммы |%1| - прерван. \nТекущий результат проверки %2НОРМА")
							.arg(name).arg(count_err ? "НЕ " : ""));
		}		
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в CtrlVchClass::stopCheck" + QString(e.what()));
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в CtrlVchClass::stopCheck");
	}
}

int CtrlVchClass::stepsErrorCount(const QVariantList& steps)
{
	int res = 0;
	try
	{
		QMutexLocker lock(&mtx);

		if(steps_res.isEmpty())
		{
			toProtocol(QString("Результаты проверки циклограммы |%1| отсутствуют." \
						"Возможно оператор ЦИКЛОГРАММА_ВЧ_КОНТРОЛЬ не запускался").arg(name));
			return 1;
		}

		foreach(const QVariant& step, steps)
		{
			int ind = step.toInt();
			if(!steps_res.contains(ind))
			{
				toProtocol(QString("Результат проверки пункта %1 циклограммы |%2| отсутствует.")
								.arg(ind).arg(name));
				++res;
			}
			else
				res += steps_res.value(ind);
		}
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в CtrlVchClass::stepsErrorCount" + QString(e.what()));
		res = 1;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в CtrlVchClass::stepsErrorCount");
		res = 1;
	}
	return res;
}

bool CtrlVchClass::mArrFullCompareRes(int ind, QStringList& ret_list)
{
	try
	{
		ret_list.clear();

		QMutexLocker lock(&mtx);

		if(m_res_list.contains(ind) && m_res_list[ind].isFound())
		{
			ret_list = m_res_list.value(ind).getRes();
			return true;
		}
	}
	catch(const std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в CtrlVchClass::mArrFullCompareRes" + QString(e.what()));
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в CtrlVchClass::mArrFullCompareRes");
	}
	return false;
}

