#ifndef VCHCOMPAREFUNCTION_HPP
#define VCHCOMPAREFUNCTION_HPP

#pragma warning (push, 0)
#include <QVariant>
#include <qstringlist.h>
#include <QMap>
#include <QtMath>
#include <qregexp.h>
#pragma warning (pop)

#ifdef _WIN32
#include <Windows.h>
#else
// FIXME: ASTRAPORT
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef unsigned long DWORD;
#endif

#include <bitset>
#include <tuple>
#include <map>
#include <vector>
#include "mchi_descriptor.hpp"
#include "ukp_data.h"
#include "ukp_receiver.h"


//class WordInf;
//enum WordInf::TYPES {DOUBLE_TYPE = 0, FLOAT_TYPE, WORD_TYPE, UTC_TYPE, BV_TYPE};


/**
*	\class побитовая информация
*
*/
class BitsInf
{
public:
	/**
	*	\brief конструктор
	*
	*/
	BitsInf(BYTE startBit=0, BYTE endBit=0, QString _desc="", double _dim = 0, QString _abbr ="")  
		: start_bit(startBit), end_bit(endBit), desc(_desc), dim(_dim), abbr(_abbr)
	{
	}
	QString getDesc() const;
	template<typename T>
	QString getValDesc(T value) const
	{
		const BYTE size = sizeof(T) * 8;
		BYTE left_shift =  (size - end_bit - 1);
		value = (value <<  left_shift);
		value = (value >> (start_bit + left_shift));

		QMap<QString, int> time_map;
		time_map.insert("с", 1);
		time_map.insert("мин", 60);
		time_map.insert("ч", 1440);

		if(is_time && time_map.contains(abbr))
			return QTime(0,0,0,0).addSecs(int(value* time_map[abbr] * dim)).toString("hh:mm:ss");

		if(def_vals.contains(value))
			return def_vals.value(value);
		
		if(dim)
			return QString("%1 %2").arg(value * dim).arg(abbr);

		return QString("0x%1").arg(value, sizeof(T), 16, QChar('0'));
	}
	/**
	*	\brief добавить значение
	*\ param val - значение
	*\ param description - обозначение
	*/
	void addDefVal(WORD val, QString description);
	/**
	*	\brief получение конца информаци
	*
	*/
	BYTE getEndBit() const;
	/**
	*	\brief получение начала информации
	*
	*/
	BYTE getStartBit() const;
	/**
	*	\brief установка флага времени
	*\ param flag - флаг
	*/
	void setTimeFlag(bool flag);
private:
	bool is_time;
	BYTE start_bit;
	BYTE end_bit;
	double dim;
	QString abbr;
	QString desc;
	QMap<DWORD, QString> def_vals;
};


class WordInf
{
public:
	WordInf(BYTE _num = 0, QString _desc="", int word_flags = 0) 
	: num(_num), desc(_desc), flags(word_flags), type(WordInf::WORD_TYPE) 
	{
	}
	enum FLAGS {DOUBLE_WORD = 1, SHIFT_WORDS= 2};
	enum TYPES {DOUBLE_TYPE = 0, FLOAT_TYPE, WORD_TYPE, UTC_TYPE, BV_TYPE};
	typedef QMap<BYTE, std::tuple<BYTE, BYTE, BYTE> > FriendInfo;
	void addBitsInf(BYTE start_bit, BitsInf bits_inf);
	QMap<BYTE, BitsInf> getBitsMap() const;
	template <typename T>
	union convert_ints
	{
		static const int DATA_LEN = sizeof(T) / 2;
		explicit convert_ints(QVariantList int_vals)
		{
			if(int_vals.count() != DATA_LEN)
				throw std::runtime_error("Неправильный формат входных данных");

			std::transform(int_vals.begin(), int_vals.end(), s, [](const QVariant& val){return val.toUInt();});
		}
		explicit convert_ints(T f_val)
		{
			f = f_val;
		}
		unsigned short s[DATA_LEN];
		quint32 b32;
		quint64 b64;
		T f;
	};
	template <typename T>
	QString compare(const T& left, const T& right) const;
	void setDesc(QString _desc);
	void setNum(BYTE _num);
	QString getDesc() const;
	int getFlags() const;
	void setType(WordInf::TYPES par_type);
	WordInf::TYPES getType() const;
private:
	int flags;
	BYTE num;
	QString desc;
	QMap<BYTE, BitsInf> bits_map;
	TYPES type;
};

class MDataChecker
{
public:
	enum WORD_ORDER {DIRECT = 0, REVERSE};
	static int first_col_size;
	static int data_col_size;
	/**
	*	\brief добавить строку
	*\ param str - строка
	*\ param h_sep - горизонтальный разделитель
	*\ param v_sep - вертикальный разделитель
	*/
	static void addSepTableStr(QString& str, QChar h_sep = '_', QChar v_sep = '|');
	/**
	*	\brief добавить данные
	*\ param str - данные
	*\ param num_str - номер строки
	*\ param val - значение
	*\ param et - эталон
	*\ param desc - описание
	*/
	static void addTableStrData(QString& str, QString& num_str, QString& val, 
								QString& et, const QString& desc);
	/**
	*	\brief создание заголовка
	*\ param
	*/
	static void createTableHeader(QString& str);
	static QRegExp include_val_rx;
	/**
	*	\brief проверка UTC
	*\ param m_map - данные
	*\ param et_val - эталонные значения
	*\ param key - ключ
	*\ param word_inf - информация
	*/
	static QString checkUTC(const QMap<WORD, WORD>& m_map, const QVariant& et_val, int key, 
							const WordInf& word_inf);
	/**
	*	\brief проверка БВ
	*\ param m_map - данные
	*\ param et_val - эталонные значения
	*\ param key - ключ
	*\ param word_inf - информация
	*/
	static QString checkBV(const QMap<WORD, WORD>& m_map, const QVariant& et, int key, 
							const WordInf& word_inf);
	template <typename T>
	/**
	*	\brief конвертирвоание данных
	*\ param val - значение
	*\ param words_val
	*\ param mask
	*\ param base
	*\ param including
	*/
	static bool convertStrToWordsVal(const QString& val, T& words_val, T& mask, int& base, 
										bool* including = 0)
	{
		words_val = 0;
		QString str = val;
		
		int mask_ind = str.indexOf('m');
		bool mask_ok = true;
		if(mask_ind > 0)
		{
			QString mask_str = str.mid(mask_ind + 1);
			str.remove(mask_ind, mask_str.count() + 1);
			mask_str.remove("0x");
			mask = mask_str.toULongLong(&mask_ok, 16);
		}

		bool inc = str.contains(include_val_rx);
		if(inc)
			str.remove(include_val_rx);
		
		if(including)
			*including = inc;

		static QRegExp rx("[a-fA-F]");

		if(str.contains("0x") || str.contains(rx))
			base = 16;
		
		str.remove("0x");

		bool ok = true;
		words_val = str.toULongLong(&ok, base);
		return ok & mask_ok; 
	};
	template <typename T>
	/**
	*	\brief перевод в вещественные
	*\ param val
	*\ param ret_val 
	*\ param type
	*\ param including
	*/
	static bool convertStrToRealVal(const QString& val, T& ret_val, const WordInf::TYPES& type, 
							bool* including = 0)
	{
		ret_val = 0.0;
		QString str = val;
		
		bool inc = false;
		if(inc = str.contains(include_val_rx))
			str.remove(include_val_rx);
		
		if(including)
			*including = inc;

		bool ok = true;
		ret_val = (type == WordInf::FLOAT_TYPE) ? str.toFloat(&ok) : str.toDouble(&ok);
		return ok; 
	};
	template <typename T>
	/**
	*	\brief проверка данных
	*\ param m_map - данные
	*\ param et - эталонные значения
	*\ param key - ключ
	*\ param word_inf - информация
	*\ param order - описание
	*/
	static QString checkWord(const QMap<WORD, WORD>& m_map, const QVariant& et, 
								int key, const WordInf& word_inf, WORD_ORDER order = DIRECT)
	{
		QString ret_str = "";
		try
		{
			T real_val = 0, full_et_val = 0;
			int word_count = sizeof(T) / 2;
			int start_w = 0, end_w = word_count - 1;
			if(order == REVERSE)
			{
				start_w = end_w;
				end_w = 0;
			}
			for(int i = start_w; i <= end_w; ++i)
			{
				if(!m_map.contains(key + i))
					return QString("Слово №%1 Невозможно преобразовать в число: "\
							"недостаточное количество слов").arg(key + 1);

				real_val = (real_val << 16) | m_map[key + i];
			}

			QString et_str_for_msg = "", real_val_str = "", desc_str = "";
			int base = 10;
			QVariantList compare_list;
			if(et.type() == QVariant::String)
			{
				QString main_et_str = et.toString();

				T left = 0.0, right = 0.0;
				bool inc_l = false, inc_r = false;
				int word_count = sizeof(T);

				QStringList main_et_list;
				main_et_list.append(main_et_str.contains('/') ? main_et_str.split('/') : QStringList() << main_et_str);
				foreach(QString et_str, main_et_list)
				{
					bool compare_res = true;
					if(et_str.contains(';'))
					{
						T tmp_real_val = real_val;
						QStringList str_list = et_str.split(';');
	
						bool ok = true;
						T mask = 0;

						if(et_str.contains("m"))
							base = 16;

						ok &= convertStrToWordsVal<T>(str_list.at(0), left, mask, base, &inc_l);
						ok &= convertStrToWordsVal<T>(str_list.at(1), right, mask, base, &inc_r);
						if(!ok)
							return QString("Слово №%1 %2; Ошибка: неверный формат входных данных")
																.arg(key + 1).arg(word_inf.getDesc());
						QString mask_str = "";
						if(mask)
						{
							left &= mask;
							right &= mask;
							tmp_real_val &= mask;
							mask_str = QString("(маска 0x%1) " ).arg(mask, 0, 16, QChar('0'));
						}

						compare_res &= bool(inc_l ? (tmp_real_val >= left) : (tmp_real_val > left));
						compare_res &= bool(inc_r ? (tmp_real_val <= right) : (tmp_real_val < right));
				
						et_str_for_msg = QString("%1%2%3 - %4%5%6")
												.arg(inc_l ? "[" : "")
												.arg((base == 16) ? "0x" : "")
												.arg(left, 0, base)
												.arg((base == 16) ? "0x" : "")
												.arg(right, 0, base)
												.arg(inc_r ? "]" : "");

						real_val_str = QString("%1%2").arg((base == 16) ? "0x" : "").arg(tmp_real_val, 0, base);
						desc_str = mask_str + word_inf.getDesc();
					}
					else
					{
						T et_val = 0, mask = 0;
						bool ok = convertStrToWordsVal<T>(et_str, et_val, mask, base);
						if(!ok)
							return QString("\nСлово №%1 %2; Ошибка: неверный формат входных данных")
															.arg(key + 1).arg(word_inf.getDesc());

						QString mask_str = "";
						T tmp_et_val = et_val;
						T tmp_real_val = real_val;
						//int n = (word_count + 1) * 2;

						if(mask)
						{
							tmp_et_val &= mask;
							tmp_real_val &= mask;
							mask_str = QString("(маска 0x%1) " ).arg(mask, 0, 16, QChar('0'));
						}

						QString word_internal_comp = word_inf.compare<T>(tmp_real_val, tmp_et_val);
						compare_res = word_internal_comp.isEmpty();

						et_str_for_msg = QString("%1%2")
											.arg((base == 16) ? "0x" : "")
											.arg(tmp_et_val, 0, base);

				
						real_val_str = QString("%1%2").arg((base == 16) ? "0x" : "").arg(tmp_real_val, 0, base);
						desc_str = mask_str + word_inf.getDesc() + word_internal_comp;
					}
					compare_list.push_back(QVariantList() << compare_res << real_val_str << et_str_for_msg << desc_str);
				}
			}
			else
			{
				T et_val = et.value<T>();

				QString word_internal_comp = word_inf.compare<T>(real_val, et_val);
				bool compare_res = word_internal_comp.isEmpty();

				et_str_for_msg = QString("%1").arg(et_val);
				real_val_str = QString("%1").arg(real_val);
				compare_list.push_back(QVariantList() << compare_res << real_val_str << et_str_for_msg << "");
			}
			
			for(auto itr(compare_list.begin()), end(compare_list.end()); itr != end; ++itr)
			{
				QVariantList vals = itr->toList();
				if((vals.count() == 4) && !vals[0].toBool())
				{
					MDataChecker::addSepTableStr(ret_str , '_');	
					QString a2 = QString("Слово №%1").arg(key + 1);
					QString a3 = vals[1].toString();
					QString a4 = vals[2].toString();
					QString a5 = vals[3].toString();
					MDataChecker::addTableStrData(ret_str, a2, 
									a3, a4, a5);
				}
			}
			return ret_str;
		}
		catch(const std::exception& e)
		{
			return (ret_str += "\nОтладочная информация: исключение в MDataChecker::checkWord" + QString(e.what()));
		}
		catch(...)
		{
			return (ret_str += "Отладочная информация: неизвестное исключение в MDataChecker::checkWord");
		}
	};
	template <typename T>
	/**
	*	\brief проверка вещественных
	*\ param m_map - данные
	*\ param et - эталонные значения
	*\ param type - тип
	*\ param key - ключ
	*\ param word_inf - информация
	*/
	static QString checkRealVal(const QMap<WORD, WORD>& m_map, const QVariant& et, 
		WordInf::TYPES type, const int& key, const WordInf& word_inf)
	{
		try
		{
			const QString desc = word_inf.getDesc();
			T real_val = 0.0;
			QString et_str_for_msg = "";

			int word_count = sizeof(T) / 2;

			QVariantList real_words;
			for(int i = 0; i < word_count; ++i)
			{
				if(!m_map.contains(key + i))
					return QString("Слово №%1 Невозможно преобразовать в действительно число: "\
					"недостаточное количество слов").arg(key + 1);

				real_words << m_map[key + i];
			}

			real_val = WordInf::convert_ints<T>(real_words).f;

			bool compare_res = true;
			if(et.type() == QVariant::String)
			{
				QString et_str = et.toString();

				if(et_str.contains("0x"))
				{
					if(type == WordInf::FLOAT_TYPE)
						return checkWord<int>(m_map, et, key, word_inf);
					else
						return checkWord<quint64>(m_map, et, key, word_inf);
				}
				T left = 0.0, right = 0.0;
				bool inc_l = false, inc_r = false;
			
				if(et_str.contains(';'))
				{
					QStringList str_list = et_str.split(';');
	
					bool ok = true;
					ok &= convertStrToRealVal<T>(str_list.at(0), left, type, &inc_l);
					ok &= convertStrToRealVal<T>(str_list.at(1), right, type, &inc_r);
					if(!ok)
						return QString("Слово №%1 %2; Ошибка преобразования в вещественное: "\
										"неверный формат входных данных").arg(key + 1).arg(desc);


					compare_res &= (inc_l ? (real_val >= left) : (real_val > left));
					compare_res &= (inc_r ? (real_val <= right) : (real_val < right));

					et_str_for_msg = QString("%1%2 - %3%4")
											.arg(inc_l ? "[" : "")
											.arg(left)
											.arg(right)
											.arg(inc_r ? "]" : "");
				}
				else
				{
					T et_val = 0.0;
					bool ok = convertStrToRealVal<T>(et.toString(), et_val, type);
					if(!ok)
						return QString("Слово №%1 %2; Ошибка преобразования в вещественное: "\
										"неверный формат входных данных").arg(key + 1).arg(desc);

					// нельзя сравнивать на равенство числа с плавающей запятой
					T epsilon = et_val * 1E-3; // TODO: использовать фиксированное значение?
					compare_res = (qFabs(et_val - real_val) <= qFabs(epsilon));

					et_str_for_msg = QString("%1").arg(et_val);
				}
			}
			else
			{
				T et_val = et.value<T>();
				// нельзя сравнивать на равенство числа с плавающей запятой
				T epsilon = et_val * 1E-3; // TODO: использовать фиксированное значение?
				compare_res = (qFabs(et_val - real_val) <= qFabs(epsilon));

				et_str_for_msg = QString("%1").arg(et_val);
			}
			if(!compare_res)
			{
				QString ret_str = "";
				addSepTableStr(ret_str , '_');
				QString a2 = QString("Слово №%1").arg(key + 1);
				QString a3 = QString("%1").arg(real_val);
				addTableStrData(ret_str, a2, a3, 
						et_str_for_msg, desc);
				return ret_str;
			}
			else
				return "";
		}
		catch(const std::exception& e)
		{
			return "Отладочная информация: исключение в MDataChecker::checkRealVal" + QString(e.what());
		}
		catch(...)
		{
			return "Отладочная информация: неизвестное исключение в MDataChecker::checkRealVal";
		}
	};
};


/**
*	\class информация данных
*
*/
/**
*	\class массив данных
*
*/
class MArray
{
public:
	enum ERR_TYPE {SUC = 0, ABSENT_ARRAY, ABSENT_MSG, NOT_EQUAL};
	/**
	*	\brief конструктор
	*
	*/
	MArray(QString _name = "", QString _desc="") : name(_name), desc(_desc)
	{
	}
	/**
	*	\brief добавление данных
	*\ param num - число данных
	*\ param word_inf - данные
	*/
	void addWordInf(WORD num, WordInf word_inf);
	/**
	*	\brief получить имя
	*
	*/
	QString getName() const;
	/**
	*	\brief получить дескриптор
	*
	*/
	QString getDesc() const;
	/**
	*	\brief получить тип данных
	*\ param num - номер
	*/
	WordInf::TYPES getWordType(int num) const;
	/**
	*	\brief получить флаги
	*
	*/
	int getWordFlags(int num) const;
	/**
	*	\brief сравнить данные
	*\ param m_map - данные
	*\ param et_map - эталоны
	*\ param err_type - код ошибки
	*\ param only_words - флаг слов
	*/
	QString compare(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, 
					ERR_TYPE& err_type, bool only_words = false) const;
private:
	QString name;
	QString desc;
	QMap<WORD, WordInf> words_map;
};

typedef QMap<int, MArray> MCA_DESC_MAP;

/**
*	\brief структура параметров кадра
*
*/
struct UkpFrameParamStruct
{
public:
	enum TYPE {WORD_TYPE = 0, DWORD_TYPE, FLOAT_TYPE, DOUBLE_TYPE, BIT_TYPE};
	UkpFrameParamStruct(TYPE _data_type = WORD_TYPE, int _st_word = 0, 
				int _st_bit = 0, int _bit_len = 0, QString _desc = "")
		: data_type(_data_type), st_word(_st_word), st_bit(_st_bit), bit_len(_bit_len), 
		desc(_desc.isEmpty() ? "нет описания" : _desc)
	{
	}
 TYPE data_type;
     int st_word;
     int st_bit;
     int bit_len;
     QString desc;
};
/**
*	\class параметры кадров
*
*/
class UkpFrameParamData
{
public:
	/**
	*	\brief конструктор
	*
	*/
	UkpFrameParamData(const UkpFrameParamStruct& inf_data = UkpFrameParamStruct()) : ups(inf_data)
	{}
	/**
	*	\brief получить список слов
	*\ param 
	*\ param 
	*\ param 
	*\ param 
	*/
	static QMap<WORD, WORD> getWordMap(const UkpFrameParamStruct& data, 
			const ukp_data::UKP_WORDS& words, const int start_key, bool& ok);
	/**
	*	\brief получить значение
	*\ param 
	*\ param 
	*\ param 
	*\ param 
	*/
	static QVariant getVal(const UkpFrameParamStruct& data, 
				const ukp_data::UKP_WORDS& words, bool& ok);
	/**
	*	\brief получить данные
	*
	*/
	const UkpFrameParamStruct& getData() const 
	{
		return ups;
	}
	union floatUn
	{
		uint16_t vals[2];
		float f_val;
	};
	union doubleUn
	{
		uint16_t vals[4];
		float d_val;
	};
private:
	UkpFrameParamStruct ups;
};
/**
*	\class данные кадра УКП
*
*/
class UkpFrameData
{
public:
	typedef QList<UkpFrameParamData> ParamList;
	/**
	*	\brief конструктор
	*
	*/
	UkpFrameData(const ParamList& _vals_list = ParamList(), const QString& _desc = QString())
		: vals_list(_vals_list), desc(_desc)
	{}
	enum TYPE {INF = 0, ADR = 1};
	/**
	*	\brief получить список параметров
	*
	*/
	const QList<UkpFrameParamData>& getFrameParamList() const
	{
		return vals_list;
	}
	/**
	*	\brief установить дескриптор
	*\ param 
	*/
	void setDesc(const QString& desc)
	{
		this->desc = desc;
	}
	/**
	*	\brief получить дескриптор
	*
	*/
	QString getDesc() const
	{
		return desc;
	}
private:
	QString desc;
	QList<UkpFrameParamData> vals_list;
};

//номер фрейма, номер параметра, значение
typedef std::tuple<int, int, QVariant> EtalonData;
/**
*	\class проверки данных УКП
*
*/
class UkpDataChecker;
/**
*	\class для приёма УКП
*
*/
class UKP_VCH_Receiver : public ukp_data::TMCI_Array_Receiver
{
public:
	/**
	*	\brief конструктор
	*
	*/
	UKP_VCH_Receiver(QObject* _parent = 0) : parent(_parent)
	{
	}
	/**
	*	\brief процесс
	*\ param arr 
	*/
	void Process(const ukp_data::TMCI_Array* arr) override 
	{ }
	/**
	*	\brief процесс для кадров
	*\ param arr 
	*/
	void ProcessFrame(const ukp_data::TMCI_Frame_base* frame) override
	{	
		f_map.insert(frame->GetDescr().NM, frame->GetData());
	}
	/**
	*	\brief очистка кадров
	*
	*/
	void clearFrames()
	{
		f_map.clear();
	}
	/**
	*	\brief получить данные
	*
	*/
	const QMap<int, ukp_data::UKP_WORDS>& getFramesData() const
	{
		return f_map;
	}
private:
	QMap<int, ukp_data::UKP_WORDS> f_map;
	QObject* parent;
};
/**
*	\class парсер укп xml
*
*/
class UkpXmlParser
{
public:
	/**
	*	\brief конструктор
	*
	*/
	UkpXmlParser();
	/**
	*	\brief чтение данных
	*\ param 
	*\ param 
	*/
	void readData(const QString& data_str, QMap<int, UkpFrameData>& ukp_data);
private:
	boost::property_tree::wptree pt;
	QMap<QString, int> ukp_param_types;
};
/**
*	\class проверки УКП
*
*/
class UkpDataChecker : public QObject
{
	Q_OBJECT

public:
	/**
	*	\brief  конструктор
	*
	*/
	UkpDataChecker();
	/**
	*	\brief установка данных кадра
	*\ param 
	*/
	void setFrameInfData(const QMap<int, UkpFrameData>& ukp_frames_num)
	{
		this->ukp_frames_num = ukp_frames_num;
	}
	/**
	*	\brief массив процессов
	*\ param 
	*\ param
	*/
	void ProcessArray(const QVariantList& msgData, bool with_clear = true);
	static QChar getSeparator()
	{
		return QChar('|');
	}
	/**
	*	\brief сравнить данные
	*\ param 
	*/
	QString compareData(const QList<EtalonData>& et_list);
	/**
	*	\brief конвертировать эталон
	*
	*/
	static void convertStrEtalons(QMap<int, QVariant>& et_map);
	static const int block_size = 0x280;//640 слов, 5 сообщений по 128
private:
	std::unique_ptr<UKP_VCH_Receiver> ukpVchReceiver;
	ukp_data::Ukp_Dispatcher disp;
	QMap<int, UkpFrameData> ukp_frames_num;
signals:
	/**
	*	\brief занести в протокол
	* \param msg - сообщение 
	*/
	void toProtocol(QString msg);
};


	template <typename T>
	QString WordInf::compare(const T& left, const T& right) const
	{
		QString ret_str = "";
		try
		{
			if((left == right))
				return "";

			if(bits_map.isEmpty())
				return " ";

			
			const BYTE size = sizeof(T) * 8;
			std::bitset<size> word_bs = std::bitset<size>(left);
			std::bitset<size> etalon_bs = std::bitset<size>(right);

			for(int i = 0; i < size; ++i)
				if(word_bs[i] != etalon_bs[i])
				{

					auto bits_inf = std::find_if(bits_map.begin(), bits_map.end(), 
												[i](const BitsInf& bits_inf)
												{
													return (i >= bits_inf.getStartBit()) && (i <= bits_inf.getEndBit());
												});

					int st = bits_inf->getStartBit(), en = bits_inf->getEndBit();
					QString num_str = QString("Разряд %1").arg(st);
						if(st != en)
							num_str = QString("Разряды %1-%2").arg(st).arg(en);

					MDataChecker::addSepTableStr(ret_str);
					if(bits_inf != bits_map.end())
					{
						if(size == 32)
						{
							QString tmp_desc1 = bits_inf->getValDesc(DWORD(left));
							QString tmp_desc2 = bits_inf->getValDesc(DWORD(right));
							QString tmp_desc3 = bits_inf->getDesc();
							MDataChecker::addTableStrData(	ret_str, 
															num_str, 
															tmp_desc1, 
															tmp_desc2, 
															tmp_desc3);
						}
						else
						{
							QString tmp_desc1 = bits_inf->getValDesc(DWORD(left));
							QString tmp_desc2 = bits_inf->getValDesc(DWORD(right));
							QString tmp_desc3 = bits_inf->getDesc();
							MDataChecker::addTableStrData(	ret_str, 
															num_str, 
															tmp_desc1, 
															tmp_desc2, 
															tmp_desc3);
						}

						i = bits_inf->getEndBit();
					}
					else
					{
						QString tmp_desc1 = QString("0x%1").arg(word_bs[i], 4, 16, QChar('0'));
						QString tmp_desc2 = QString("0x%1").arg(etalon_bs[i], 4, 16, QChar('0'));
						QString tmp_desc3 = QString("Нет описания бита");
						MDataChecker::addTableStrData(	ret_str, 
														num_str, 
	    													tmp_desc1, 
														tmp_desc2, 
														tmp_desc3);
					}	
				}
		}
		catch(const std::exception& e)
		{
			ret_str = "Отладочная информация: исключение в WordInf::compare" + QString(e.what());
		}
		catch(...)
		{
			ret_str = "Отладочная информация: неизвестное исключение в WordInf::compare";
		}
		return ret_str;
	}

#endif
