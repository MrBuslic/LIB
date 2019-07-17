#ifndef FRAME_INF_PARSER_HPP
#define FRAME_INF_PARSER_HPP

#ifdef _WIN32
#include <atlbase.h> // Includes CComVariant and CComBSTR.
#endif
#include <bitset>
#include <tuple>

#pragma warning (push, 0)
#include <QVariant>
#include <QString>
#include <QMap>
#include <QXmlStreamReader>
#include <QFile>
#include "qstringlist.h"
#include <qcoreapplication.h>
#include <qdatetime.h>
#include "mchi_descriptor.hpp"
#include "vch_data.h"

#pragma warning (pop)


class CBK_INF_XMLParser
{
public:
	CBK_INF_XMLParser()
	{
		mca_data_types.insert("float", WordInf::FLOAT_TYPE);
		mca_data_types.insert("double", WordInf::DOUBLE_TYPE);
		mca_data_types.insert("utc", WordInf::UTC_TYPE);
		mca_data_types.insert("bv", WordInf::BV_TYPE);
	}
	MCA_DESC_MAP getFrameDescription(QString mode, QString& err_str)
	{
		cur_frames_mode = mode;

		///TODO FIX
		//ResourceLoader res_loader;
		////QTextCodec::setCodecForLocale(QTextCodec::codecForName("cp1251"));
		//QString res_data_str = QString(/*).fromAscii(*/static_cast<const char*>(res_loader.GetResourcePtr(L"IDR_M_ARRAYS", L"M_ARRAYS")));
		//if (res_data_str.isEmpty())
		//	err_str = "Ошибка чтения данных файла с описаниями массивов(mca_desc.xml) - нет данных";
		//else
		//{
		//	err_str = "";
		//	processXmlStr(res_data_str, "Файл с описаниями массивов.", err_str);
		//}
		err_str = "";
		QFile mca_desc(QCoreApplication::applicationDirPath() + "/mca_desc.xml");///TODO FIX FIX FIX FIX
		mca_desc.open(QIODevice::ReadOnly);
		QString res_data_str = mca_desc.readAll();
		processXmlStr(res_data_str, "Файл с описаниями массивов.", err_str);

		return desc_map;
	}

	//
	QMap<int, QPair<int, int> > getIDMap()
	{
		return id_MArr_map;
	}
	QMap<int , int> getMsgsCountMap()
	{
		return m_msg_count;
	}
		/**
	*	\brief Проверка XML - файла на синтаксические ошибки
	*	\param fileName - имя файла
	*	\param err_str - строка ошибок
	*	\return Таблицу соотвествия имен команд и их заголовков
	*/
	static bool xmlValidate(QString xml_str, const QString msg, QString& err_str)
	{
		try
		{
			//err_str = "";
			//::CoInitialize(NULL);

			//CComPtr<IXMLDOMDocument> spXMLDom;
			//IXMLDOMParseError *spXMLErr = NULL;

			//HRESULT hr = spXMLDom.CoCreateInstance(__uuidof(DOMDocument));

			//if ( FAILED(hr) || spXMLDom.p == NULL)
			//	throw std::exception("Ошибка запуска процесса проверки XML");

			//VARIANT_BOOL bSuccess = false;
			//BSTR bstr = SysAllocString((const OLECHAR*)(xml_str.utf16()));
			//spXMLDom->loadXML(bstr, &bSuccess);
			//SysFreeString(bstr);

			//if (FAILED(hr) || bSuccess != VARIANT_TRUE)
			//{
			//	spXMLDom->get_parseError(&spXMLErr);

			//	long line = 0, line_pos = 0;
			//	spXMLErr->get_line(&line);
			//	spXMLErr->get_linepos(&line_pos);

			//	BSTR bstrErr = L"", bstrSrcText = L"";
			//	spXMLErr->get_srcText(&bstrSrcText);
			//	spXMLErr->get_reason(&bstrErr);

			//	QString tmp_str = QString("Ошибка синтаксического анализа XML:\n%1Адрес: %2\nСтрока: %3, символ: %4\n%5")
			//							.arg(QString((QChar*)bstrErr, ::SysStringLen(bstrErr)))
			//							.arg(msg)
			//							.arg(line)
			//							.arg(line_pos)
			//							.arg(QString((QChar*)bstrSrcText, ::SysStringLen(bstrSrcText)));
			//	throw std::exception(tmp_str.toStdString().c_str());
			//}
			////::CoUninitialize();
			return true;
		}
		catch(std::exception exp) 
		{
			err_str = exp.what();
		}

		return false;
	}
private:
	bool processXmlStr(QString xml_str, const QString& msg, QString& err_str)
	{
		try
		{
			
			err_str="";
			if(!xmlValidate(xml_str, msg, err_str))
				throw std::runtime_error(err_str.toStdString().c_str());

			///TODO FIX!!! VALIDATE!!		
			//::CoUninitialize();

			if (!read(xml_str))
				 throw std::runtime_error(QString("Ошибка обработки строки XML %1:\n\n%2")
										.arg(msg).arg(errorString()).toStdString().c_str()
									 );
			return true;
		}
		catch(std::exception exp) 
		{
			err_str = exp.what();
		}
		return false;
	}
	/**
	*	\brief Функция чтения документа
	*	\param device - указатель на устройство ввода-вывода(файл)
	*	\return Реультат успешности чтения документа
	*/
	bool read(const QString& str)
	{
		try
		{
			xml.clear();
			xml.addData(str);//.setDevice(device);
			if (xml.readNextStartElement())
				readXML(cur_frames_mode);
			else
				xml.raiseError("Ошибка при чтении элемента!");
			return !xml.error();
		}
		catch(std::exception exp) 
		{
			exp.what();
		}
		return false;
	}
	/**
	*	\brief Функция формирования сообщения об ошибках
	*	\return Строку с информацией об ошибках
	*/
    QString errorString() const
	{
		return QString("%1\nLine %2, column %3")
				.arg(xml.errorString())
				.arg(xml.lineNumber())
				.arg(xml.columnNumber());
	}
	/**
	*	\brief Чтение данных документа
	*/
    void readXML(QString mode)
	{
		try
		{
			desc_map.clear();
			Q_ASSERT(xml.isStartElement());
			while(!xml.atEnd())
			{
				xml.readNext();
				if ((xml.name() =="MODE") && (xml.attributes().value("type") == mode) && xml.isStartElement())
					while(!(xml.name()=="MODE" && xml.isEndElement()))
					{
						xml.readNext();
						if(xml.name() == "M" && xml.isStartElement())
						{
							int num = xml.attributes().value("num").toString().toInt() - 1;
							QString desc = xml.attributes().value("desc").toString();
							MArray m_array(QString("M%1").arg(num + 1), desc);
						
							readMsgs(m_array, num);
							desc_map.insert(num, m_array);
						}
					}
			}
		}
		catch(std::exception exp) 
		{
			exp.what();
		}
	}
	void readDefVals(BitsInf& bits_inf)
	{
		while(!(xml.name()=="BIT" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "DEF" && xml.isStartElement())
			{
				QString str_val = xml.attributes().value("val").toString();
				QString desc = xml.readElementText();
				bits_inf.addDefVal(str_val.toInt(), desc);
			}
		}
	}
	void readBits(WordInf& word_inf)
	{
		while(!(xml.name()=="WORD" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "BIT" && xml.isStartElement())
			{
				int	st_bit = xml.attributes().value("lsb").toString().toInt();
				int	end_bit = xml.attributes().value("msb").toString().toInt();
				QString desc = xml.attributes().value("desc").toString();
				double dim = xml.attributes().hasAttribute("dim") ? xml.attributes().value("dim").toString().toFloat() : 0.0;
				QString abbr = xml.attributes().hasAttribute("abbr") ? xml.attributes().value("abbr").toString() : "";
				BitsInf bits_inf(st_bit, end_bit, desc, dim, abbr);
				bits_inf.setTimeFlag(xml.attributes().hasAttribute("time"));
				readDefVals(bits_inf);
				word_inf.addBitsInf(st_bit, bits_inf);
			}
		
		}
	}
	void readWords(MArray& m_array, QVector<WordInf>& read_words, int msg_num)
	{
		while(!(xml.name()=="MSG" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "WORD" && xml.isStartElement())
			{
				int num = xml.attributes().value("num").toString().toInt();
				int m_arr_word_ind = num - 1 + 32 * (msg_num - 1);

				WordInf::TYPES type = WordInf::WORD_TYPE;
				if(xml.attributes().hasAttribute("type"))
				{
					QString str_type = xml.attributes().value("type").toString().toLower();
					type = mca_data_types.value(str_type);
				}
					
				QString desc = xml.attributes().value("desc").toString();
				if(xml.attributes().hasAttribute("ok"))
				{
					WordInf word_inf(num, desc);
					int ok_num = xml.attributes().value("ok").toString().toInt();
					for(int i = 0; i < 16; ++i)
					{
						BitsInf bits_inf(i, i, QString("ОК №%1").arg(ok_num + i));
						word_inf.addBitsInf(i, bits_inf);
					}
					m_array.addWordInf(m_arr_word_ind, word_inf);
					read_words.push_back(word_inf);
					continue;
				}

				if(xml.attributes().hasAttribute("last_bits_build"))
				{
					last_word_inf.setNum(num);
					last_word_inf.setDesc(desc);
					last_word_inf.setType(type);
					m_array.addWordInf(m_arr_word_ind, last_word_inf);
					read_words.push_back(last_word_inf);
					continue;
				}
		
				int flags = 0;
				if(xml.attributes().hasAttribute("dbl"))
					flags |= WordInf::DOUBLE_WORD;
				if(xml.attributes().hasAttribute("shift"))
					flags |= WordInf::SHIFT_WORDS;
					
				int	end_num = xml.attributes().value("end_num").toString().toInt() + 32 * (msg_num - 1);
				WordInf word_inf(num, desc, flags);
				word_inf.setType(type);
				if(type == WordInf::WORD_TYPE)
				readBits(word_inf);
	
				m_array.addWordInf(m_arr_word_ind, word_inf);
				read_words.push_back(word_inf);
				last_word_inf = word_inf;

				for(int i = m_arr_word_ind + 1; i <= end_num - 1; ++i)
				{
					word_inf.setNum(i);
					m_array.addWordInf(i, word_inf);
					if(flags & WordInf::SHIFT_WORDS)
						++i;
						
					read_words.push_back(word_inf);
				}
			}
		}
	}
	void readMsgs(MArray& m_array, int cur_arr_num)
	{
		while(!(xml.name()=="M" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "MSG" && xml.isStartElement())
			{
				QString ind_str = xml.attributes().value("ind").toString();
				int msg_num = xml.attributes().value("num").toString().toInt();
				bool is_idp = (xml.attributes().value("type").toString() == "IDP");
				int fix_num = xml.attributes().hasAttribute("fix_num") ? xml.attributes().value("fix_num").toString().toInt() : -1;
				int	end_num =  xml.attributes().hasAttribute("end_num") ? xml.attributes().value("end_num").toString().toInt() : 1;

				WORD id = strToId(ind_str, is_idp);
				id_MArr_map.insert(id, QPair<int, int>(cur_arr_num, msg_num));
				m_msg_count.insert(cur_arr_num, ((fix_num != -1) ? fix_num : m_msg_count.value(cur_arr_num, 0) + 1));
				QVector<WordInf> read_words;
				readWords(m_array, read_words, msg_num);

				for(int i = msg_num + 1; i <= end_num; ++i)
				{
					int msg_pos = 32 * (((fix_num != -1) ? fix_num : i) - 1);
					id_MArr_map.insert(++id, QPair<int, int>(cur_arr_num, (fix_num != -1) ? fix_num : i));
					m_msg_count.insert(cur_arr_num, ((fix_num != -1) ? fix_num : m_msg_count.value(cur_arr_num, 0) + 1) );
					for(auto itr(read_words.begin()), end(read_words.end()); itr != end; ++itr)
						m_array.addWordInf(msg_pos++, *itr);
				}
			}
		}
	}
	WORD strToId(QString id, bool idp, int* msg_num = 0)
	{
		QStringList tmp_list = id.split(".");
		//if(idp && (tmp_list.count() > 1))
		//{
			unsigned short i = (unsigned short)(tmp_list[0].toInt());
			unsigned short sd = (unsigned short)(tmp_list[1].toInt());
		
			if(msg_num)
				*msg_num = sd;

			return ((i << 8) | sd);//((i > 2) && (i < 8)) ? ((i << 8) | sd) & 0x7FF : (i << 8) & 0x7FF;
		//}
		/*else if(tmp_list.count() > 2)
		{
			unsigned short a = unsigned short(tmp_list[0].toInt());
			unsigned short sa = unsigned short(tmp_list[1].toInt());
			unsigned short wn = unsigned short(tmp_list[2].toInt());

			if(msg_num)
				*msg_num = wn;

			return (a << 11) | (sa << 6) | wn;
		}
		return 0;	*/
	}
	///Синтаксический анализатор
	QXmlStreamReader xml;
	QString cur_frames_mode;
	MCA_DESC_MAP desc_map;
	QMap<int, QPair<int, int> > id_MArr_map;
	QMap<int, int> m_msg_count;
	WordInf last_word_inf;
	QMap<QString, WordInf::TYPES> mca_data_types;
};

#endif