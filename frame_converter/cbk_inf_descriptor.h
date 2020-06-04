#ifndef CBKINF_DESCRIPTOR_H
#define CBKINF_DESCRIPTOR_H

#ifdef _WIN32
#include <WinSock2.h>
#include <Windows.h>
#else
// FIXME: ASTRAPORT
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef unsigned long DWORD;
#endif
#include "frame_inf_xmlparser.hpp"
#include "bkoi_inf_descriptor.h"
#include "msg_data.h"
#include <boost/circular_buffer.hpp>
#pragma warning (push, 0)
#include "qstringlist.h"
#include <qmutex.h>
#include <qthread.h>
#pragma warning (pop)

//максимальное количество кадров
static int MAX_FRAMES_IN_MEMORY = 2000;

/**
*	\class данные СЧБК
*
*/
class SCHBKData
{
public:
	/**
	*	\brief конструктор
	*
	*/
	SCHBKData(const QByteArray& ba, QString& ret_str) : schbk_arr(ba)
	{
		schbk = convertSCHBKArrToDWORD(ba, ret_str);
	}
	/**
	*	\brief получить массив
	*
	*/
	const QByteArray& getArr() const
	{
		return schbk_arr;
	}
	/**
	*	\brief получить длину
	*
	*/
	int getLen() const
	{
		return schbk_arr.count();
	}
	/**
	*	\brief получить слово
	*
	*/
	quint32 getWORD() const
	{
		return schbk;
	}
	/**
	*	\brief конвертирование счбк
	*
	*/
	static quint32 convertSCHBKArrToDWORD(const QByteArray& ba, QString& ret_str);
private:
	quint32 schbk;
	QByteArray schbk_arr;
};
/**
*	\class информация кадра
*
*/
//FIXME: ASTRAPORT
static QString dummy_string;

class FrameInf
{
public:
	/**
	*	\brief конструктор
	*
	*/
	FrameInf() : CHBN(0), find_kvits(0)
	{
		is_empty = true;
	}
	typedef QMap<int, QMap<WORD, WORD> > M_ARR_DATA;//номер массива, номер слова, слово
	typedef QMap<int, M_ARR_DATA> CBK_DATA_M;//бортовое время, номер массива, номер слова, слово
	/**
	*	\brief проверка данных
	*
	*/
	QString fetchAndCheck(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15, \
						  bool imit_inf = false, QString& err_str = dummy_string);
	int CHBN;
	bool bkoi_res;
	/**
	*	\brief получить счбк
	*
	*/
	const QList<SCHBKData>& getSCHBKData() const
	{
		return schbk_arr_list;
	}
	/**
	*	\brief получить полный массив счбк
	*
	*/
	const QByteArray getSCHBKFullByteArray() const
	{
		return schbk_arr;
	}
	/**
	*	\brief получить строку счбк
	*
	*/
	const QByteArray& getSCHBIStr() const
	{
		return firstStr;
	}
	/**
	*	\brief получить СХИ
	*
	*/
	const QByteArray& getSHIStr() const
	{
		return secondStr;
	}
	/**
	*	\brief получить квитанцию
	*
	*/
	const QByteArray& getKVITData() const
	{
		return kvit;
	}
	/**
	*	\brief получить ДТК
	*
	*/
	const WORD getDTKData() const
	{
		return dtk;
	}
	/**
	*	\brief получить КФК
	*
	*/
	const QByteArray& getKFKData() const
	{
		return kfk;
	}
	/*const QByteArray& getSPInf()
	{
		return sp;
	}*/
	enum KVIT_FLAGS{NET_KPI = 1, DA_KPI = 2, NET_SCHZK = 4, DA_SCHZK = 8};
	/**
	*	\brief найти квитанции
	*
	*/
	int getFindKvit() const
	{
		return find_kvits;
	}
	/**
	*	\brief получить информацию имитации ЦБК
	*
	*/
	const QList<WORD>& getImitCBKInf() const
	{
		return cbk_imit_inf;
	}
	/**
	*	\brief проверка на пустоту
	*
	*/
	bool isEmpty() const
	{
		return is_empty;
	}
	/**
	*	\brief получить число СЧБК
	*
	*/
	int getSHCBKCount()
	{
		return schbk_arr_list.count();
	}
	/**
	*	\brief получить информацию ЦБК
	*
	*/
	const CBK_DATA_M& getCBKInf() const
	{
		return frame_cbk_inf;
	}
	/**
	*	\brief проверка на ТБВ
	*
	*/
	bool containsTBV(const int& tbv) const
	{
		return frame_cbk_inf.contains(tbv);
	}
	/**
	*	\brief получить список БВ
	*
	*/
	QList<int> getBVList() const
	{
		return frame_cbk_inf.keys();
	}
	/**
	*	\brief проверка данных СЧБК
	*
	*/
	static bool checkDataSCHBK(const QByteArray& schbk_arr, const QList<int>& par_rez, 
								QList<SCHBKData>& ret_list, QString& ret_str);
	/**
	*	\brief обновление СЧБК
	*
	*/
	CBK_DATA_M& getCBKInfForUpdate()
	{
		return frame_cbk_inf;
	}
private:
	QByteArray schbk_arr;//Для операторов Широкова
	CBK_DATA_M frame_cbk_inf;
	bool is_empty;
	int find_kvits;
	QByteArray firstStr;//СЧБИ
	QByteArray secondStr;//SHI
	QByteArray kvit;//par_rez[12], par_rez[13] каждой строки
	QList<SCHBKData> schbk_arr_list;//массив порций СЧБК
	//QByteArray sp;//СП
	WORD dtk;//DTK
	QByteArray kfk;//KFK
	
	QList<WORD> cbk_imit_inf;
	/**
	*	\brief проверка ДТК
	*
	*/
	bool checkDTK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str);
	/**
	*	\brief проверка КФК
	*
	*/
	bool checkKFK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str);
	/**
	*	\brief поиск квитанций
	*
	*/
	QString fetchDataAndFindKvit(const QByteArray& receive_inf, const QList<int>& par_rez);
	/**
	*	\brief поиск СЧБК
	*
	*/
	bool fetchDataSCHBK(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15, QString& ret_str);
};
/**
*	\class процесс кадров
*
*/

template <typename T>
class ArrayParamsExtractor;

class ProcessFrameInf : public QObject
{
	Q_OBJECT
public:
	/**
	*	\brief конструктор
	*
	*/
	ProcessFrameInf(QObject* parent = 0);
	/**
	*	\brief деструктор
	*
	*/
	~ProcessFrameInf()
	{
		//delete mutex;
		clearData();
	}
	enum M_Arrays {	M1 = 0, M2, M3, M4, M5, M6, M7, M8, M9, M10, M11, M12, M13, M14, M15, M16, M17, \
					M18, M19, M20, M21, M22, M23, M24, M25, M26, M27, M28, M29, M30, M31, M32, M33, \
					M34, M35, M36, M37, M38, M39, M40, M_FINISH};
	/**
	*	\brief установить максимальное число кадров
	*
	*/
	void setMaxFrames(quint32 max)
	{
		frames_max = max;
	}
	/**
	*	\brief получить максимальное число кадров
	*
	*/
	quint32 getMaxFrames() const
	{
		return frames_max;
	}

	static quint32 getMaxFrames(const QString& _mode)
	{
		if (_mode == "ПИ15")
		{
			return 2000;
		}
		else
		if (_mode == "ВТФ")
		{
			return 3000;
		}
		else
		{
			return 22000;
		}
	}

	/**
	*	\brief установить параметры режима
	*
	*/
	QString setModeParams(QString mode, QList<int> params);
	/**
	*	\brief сравнить данные
	*
	*/
	QString compareData(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, int M_num, \
						MArray::ERR_TYPE& err_type) const;
	/**
	*	\brief сравнить данные
	*
	*/
	QString compareData(const QMap<WORD, WORD>& m_map, const QMap<WORD, WORD>& et_map, int M_num, \
						MArray::ERR_TYPE& err_type) const;
	/**
	*	\brief очистка данных
	*
	*/
	void clearData();
	/**
	*	\brief получить информацию
	*
	*/
	QString fetchInf(const QByteArray& receive_inf,	bool need_sync, bool imit_inf, 
													const QString& fname_with_psp);
	/**
	*	\brief получить принятые данные
	*
	*/
	void getReceiveData(QList<FrameInf>& list);
	/**
	*	\brief сортировка массивов ЦБК
	*
	*/
	void sortCBKInfToArrays(const QByteArray& cbk_arr_list, FrameInf::CBK_DATA_M& cbk_data, \
							int block_count, QString& err_str);
	/**
	*	\brief получить информацию ЦБК
	*
	*/
	QString getINFCBK(const QByteArray& frame_data, QVector<QByteArray>& cbk_inf_arr, bool& not_full);
	/**
	*	\brief получить сортированную информацию ЦБК
	*
	*/
	void getSortCBKData(int tbv, FrameInf::M_ARR_DATA& ret_inf);
	/**
	*	\brief получить список кадров
	*
	*/
	int receiveFramesCount()
	{
		QMutexLocker lock(&mutex);
		return frames_inf.size();
	}
	FrameInf* getFrameInf(int _ind = -1)
	{
		QMutexLocker lock(&mutex);
		if (frames_inf.empty())
			return NULL;
		if (_ind == -1)
			return &frames_inf[frames_inf.size() - 1];
		return &frames_inf[_ind];
	}
	/**
	*	\brief получить дескриптор массива
	*
	*/
	QString getMArrayDesc(int M_num) const
	{
		return mca_desc_map.contains(M_num) ? mca_desc_map[M_num].getDesc()  : "Отсутствует описание";
	}
	/**
	*	\brief получить список БВ
	*
	*/
	QList<int> getBVList();
	/**
	*	\brief получить массив сообщений
	*
	*/
	int getArrayNeedMsgs(int M_num)
	{
		return m_msg_count.value(M_num, 0);
	}
	/**
	*	\brief получить массив для БВ
	*
	*/
	void getMArrayForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map);
	/**
	*	\brief получить массив 23 для БВ
	*
	*/
	void getM23ForBV(int m23_sec, QMap<WORD, WORD>& ret_map, int stop_bv = -1);
	/**
	*	\brief получить массив УКП 
	*
	*/
	bool getUKPMarrayBeforeBV(int tbv1, int tbv2, QMap<WORD, WORD>& ret_map);
	/**
	*	\brief получить полный массив 
	*
	*/
	bool getFullMArrayBeforeBV(int tbv1, int tbv2, QList<int> num_list, 
			FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list);

	bool getPartialMArrayBeforeBV(int tbv1, int tbv2, QMap<int, QList<int> > arrays,
		FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list);


	bool getAllFullDataFromIntervalBV(int tbv1, int tbv2, int m_num,
							QList<QMap<WORD, WORD> >& full_arr_list);
	/**
	*	\brief получить дескриптор БКОИ
	*
	*/
	BKOIInfDescriptor& getBKOIDesc();
	/**
	*	\brief проверить данные УКП
	*
	*/
	bool checkUKPData(const QMap<int, QVariant>& et_map, int start_bv, 
										int end_bv, QString& ret_str);
	/**
	*	\brief сравнить данные
	*
	*/
	QString compareUkpData(const QMap<int, QVariant>& et_map, 
				const QList<QMap<WORD, WORD> >& receive_vals);
	const MCA_DESC_MAP& getMCADescMap() const
	{
		return mca_desc_map;
	}
	/**
	*	\brief получить сравнитель укп
	*
	*/
	UkpDataChecker& getUkpChecker()
	{
		return ukp_checker;
	}
	/**
	*	\brief очистка чбн
	*
	*/
	void clear_chbn()
	{
		CHBN_cnt = 0;
	}
	/**
	*	\brief получить чбн
	*
	*/
	int get_chbn()
	{
		return CHBN_cnt;
	}
private:
	/**
	*	\brief получить бв
	*
	*/
	bool getRealBV(int& tbv1, int& tbv2, int& start_ind, int& end_ind, 
										QStringList& ret_str_list);

	template<class T>
	bool getMArrayBeforeBV(int tbv1, int tbv2, T array_params,
		FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list)
	{
		try
		{
			QMutexLocker lock(&mutex);

			ArrayParamsExtractor<T> param_extractor(this, array_params);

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
			foreach(int m_num, param_extractor.get_arrays())
			{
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

						int ind = std::distance(cur_bv_list.begin(), tmp_itr);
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
									if (param_extractor.check_keys(m_num, tmp_arr.keys()))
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
					if (param_extractor.check_keys(m_num, tmp_arr.keys()))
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

	UkpDataChecker ukp_checker;
	BKOIInfDescriptor bkoi_desc;
	quint32 frames_max;
	QMutex mutex;
	QString fetchCBKInf(const QByteArray& receive_inf, FrameInf& fi);
	bool not_full;
	int prev_bv;
	QString setMode(const QString& mode);
	void mergeCBKInfMaps(QMap<int, QMap<WORD, WORD> >& main_map, 
					const QMap<int, QMap<WORD, WORD> >& add_map) const;
	boost::circular_buffer<FrameInf> frames_inf;
	QList<int> par_rez;
	MCA_DESC_MAP mca_desc_map;
	//Массив связи номера массива М с типом индентификатора(ИД/ИДП) и номером слова;
	QMap<int, QPair<int, int> > m_id_arr;
	QMap<int, int> m_msg_count;
	QStringList modes;
	QString cur_mode;
	MsgDataCompareClass mdcc;
	static const int UKP_RESERVE_WORD_COUNT = 11;
	///Число бит несравнения с накоплением
	int CHBN_cnt;
signals:
	void toProtocol(QString str);
	void frameReceived(FrameInf* fi, bool sync_flag);
};


/**
*	\class для добавления в БА
*
*/
class BA_Inserter
{
public:
	template <typename T>
	/**
	*	\brief целое в БА
	* \param ba - массив БА
	* \param data - данные
	* \param start_ind - начальный индекс
	*/
	static void numberIntoBA(QByteArray& ba, T data, const int& start_ind)
	{
		int count = sizeof(T);

		if (start_ind + count > ba.size())
			ba.resize(start_ind + count);

		for (int i = 0; i < count; ++i)
		{
			ba[start_ind + i] = (unsigned char)(data);
			data = data >> 8;
		}
	}
	template <typename T>
	/**
	*	\brief номер из БА
	* \param ba - массив БА
	* \param start_ind - начальный индекс
	* \param bytes_count - количество байт
	*/
	static T numberFromBA(const QByteArray& ba, const int& start_ind, const int bytes_count = 0)
	{
		QDataStream tmp(ba);
		tmp.setByteOrder(QDataStream::LittleEndian);
		tmp.skipRawData(start_ind);

		T data = 0;
		tmp >> data;
		/*int count = bytes_count ? bytes_count : sizeof(T);
		if(start_ind + count > ba.size())
		return -1;

		T data = 0;
		for(int i = start_ind + count - 1, end = start_ind; i >= end; --i)
		data = (data << 8) | unsigned char(ba.at(i));
		*/
		return data;
	}
};

#endif