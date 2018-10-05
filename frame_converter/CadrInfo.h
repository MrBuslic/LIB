#ifndef CADRINFO_H
#define CADRINFO_H
#include "MsgStructInfo.h"
#include "Proc_vosst_adapter.h"
#include <qxmlstream.h>
#include <qlinkedlist.h>
#include <stdint.h>


//Класс с описанием структуры одного сообщения
class Message
{
public:
	//Имя сообщения
	QString name;
	//Длина одного сообщения в битах
	unsigned int BitLength;
	//Имя ключевого элемента
	QString key_element_name;
	//Значение ключевого элемента
	QString key_element_value;
	//Массив с описанием элементов сообщения
	QVector<ElementPositionSet> element_array;

	//Конструктор
	Message() 
		{
		name = "";
		BitLength = 0;
		key_element_name = "";
		key_element_value = "";
	};
	//Процедура чтения информации о структуре сообщения (возвращает истину при отсутствии ошибок)
	bool ReadMessageInfo(QXmlStreamReader& xml_reader);
};

//Класс с для описания структуры массива сообщения
class BM
{
public:
	//Начальный байт
	unsigned int BeginByte;
	//Начальный бит в начальном байте
	unsigned char BeginBit;
	//Длина массива в битах
	unsigned int BitLength;
	//Массив с описанием структуры сообщения
	QVector<Message> bm_array;
	//Массив с максимальным числом сообщений каждого типа
	QVector<ElementPositionSet> element_array;

	//Конструктор
	BM () {
		BeginByte = 0;
		BeginBit = 0;
		BitLength = 0;
	};

	//Процедура чтения информации о структуре массива сообщения (возвращает истину при отсутствии ошибок)
	bool ReadBMInfo(QXmlStreamReader& xml_reader);
};

//Класс с параметрами контрольной суммы
class KS {
public:
	QString name;
	//Начальный байт
	unsigned int BeginByte;
	//Начальный бит в начальном байте
	unsigned char BeginBit;
	//Длина поля в битах
	unsigned int BitLength;
	//Тип алгоритма расчета констрольной суммы
	enum Type {Direct, Reverse} Type;
	//Полином контрольной суммы
	unsigned int CRC_polynome;
	//Начальное значение регистра контрольной суммы
	unsigned int Initial_value;
	//Начальный байт сверяемой контрольной суммы
	unsigned int CRCBeginByte;
	//Начальный бит начального байта сверяемой контрольной суммы
	unsigned char CRCBeginBit;

	//Конструктор
	KS () 
	{
		BeginByte = 0;
		BeginBit = 0;
		BitLength = 0;
		CRC_polynome = 0x4C11DB7;
		Initial_value = 0x4C11DB7;
		CRCBeginByte = 0;
		CRCBeginBit = 0;
	};

	//Чтение структуры для расчета контрольной суммы (возвращает истину при отсутствии ошибок)
	bool ReadKSInfo(QXmlStreamReader& xml_reader, const QString& cur_text);
};

//Класс для сравнения массива с нулями
class IsNull 
{
public:
	QString name;
	//Начальный байт
	unsigned int BeginByte;
	//Начальный бит в начальном байте
	unsigned char BeginBit;
	//Длина поля в битах
	unsigned int BitLength;

	//Конструктор
	IsNull () {
		BeginByte = 0;
		BeginBit = 0;
		BitLength = 0;
	};

	//Процедура чтения информации о структуре массива сообщения (возвращает истину при отсутствии ошибок)
	bool ReadIsNullInfo(QXmlStreamReader& xml_reader, const QString& cur_text);

	//Производим сравнение с нулем
	//Процедура сравнения массива с нулем, возвращает истину, если массив содержит только нули
	bool ArrayIsNull(const QVector<quint8>& stream) const;
};

//Структура с данными картинки
class PictStruct 
{
public:
	//Длина строки картинки
	unsigned short string_length;
	//Количество строк картинки
	unsigned short string_count;
	//Количество картинок упаковываемых в исходный кадр
	unsigned short kadr_count;
	//Количество отсчетов в зоне
	unsigned short zone_count_number;
	//Максимальное количестов зон в полосу
	unsigned short max_zone_number;
	//Количество строк в полосе
	unsigned short string_strip_number;
	//Количество строк картинки упаковываемых совместно
	unsigned short koef_string_number;
	//Отношение горизонтали пикселя к вертикали пиксыеля
	float koef_v_to_h_pixel;

	//Конструктор
	PictStruct()
	{
		string_length = 0;
		string_count = 0;
		kadr_count = 1;
		zone_count_number = 0;
		max_zone_number = 0;
		string_strip_number = 0;
		koef_string_number = 1;
		koef_v_to_h_pixel = 1;
	};

	//Задание параметров, считанных из файла xml
	void Set (QXmlStreamReader& xml_reader);
};

//Структура с параметрами зависящими от состояния флага ФКПЧ
class ParamDependFromFKPCH
{
public:
	//Значение флага ФКПЧ
	bool FKPCH_flag;

	//Номер первой строки с видеоинформацией
	unsigned short begin_string_video;
	//Номер псследней строки с видеоинформацией
	unsigned short end_string_video;
	//Номер первого символа в строке с видеоинформацией
	unsigned short begin_video_character;
	//Номер последнего символа в строке с видеоинформцией
	unsigned short end_video_character;

	//Длина строки для преобразования
	unsigned int length_compression_string;

	//Конструктор
	ParamDependFromFKPCH() {
		FKPCH_flag = false;
		begin_string_video = 0;
		end_string_video = 0;
		begin_video_character = 0;
		end_video_character = 0;
		length_compression_string = 0;
	};

	//Процедура чтения параметров, возвращает ложь в случае ошибки
	bool ReadFKPCHDependParamInfo(QXmlStreamReader& xml_reader);
};


//Тип картинки (ШПК, УПК, ФКПЧ)
enum PictureType {SPK, UPK, FKPCH};

//Класс с параметрами режима упаковки видеоинформации в исходном кадре
class VideoParams 
{
public:
	//Значение переменной режима
	unsigned char mode_value;
	//Режим
	ConversionData::CadrConversionMode mode;
	//Тип преобразуемой картики
	PictureType picture_type;

	QVector<ParamDependFromFKPCH> param_depend_from_FKPCH;

	//Конструктор
	VideoParams () {
		mode_value = 0;
		mode = ConversionData::A1;
		picture_type = SPK;
		param_depend_from_FKPCH.resize(2);
		param_depend_from_FKPCH[0].FKPCH_flag = false;
		param_depend_from_FKPCH[1].FKPCH_flag = true;
	};

	//Деструктор
	~VideoParams () {
//			for (int i = 0; i < param_depend_from_FKPCH.size(); delete param_depend_from_FKPCH[i++]);
//			delete param_depend_from_FKPCH;
	};

	//Чтение параметров из файла настроек, возвращает ложь в случае ошибки
	bool ReadVideoParamsInfo(QXmlStreamReader& xml_reader);
};

//Класс для извлечения текстовой (служебной информации)
class TextInfo
{
public:
	//Элементы с общими параметрами текстовой информации
	//Номер первой строки с текстовой информацией
	unsigned short begin_string_text;
	//Номер псследней строки с видеоинформацией
	unsigned short end_string_text;
	//Номер первого символа в строке с видеоинформацией
	unsigned short begin_text_character;
	//Номер последнего символа в строке с видеоинформцией
	unsigned short end_text_character;
	//Признак прямого порядка байт в текстовом поле
	bool direct_byte_order;
	enum INF_TYPES{EL_INF = 1, BM_INF = 2, KS_ALL_INF = 4, IS_NULL_INF = 8, R1_INF = 16, ALL_INF = 0xFF};
	//Массив для отобображения текстовых элементов в исходном кадре
	QString cur_text;
	QMap<QString, ElementPositionSet> element_array_list;
	QMap<QString, KS> ks_list;
	QList<BM> bm_list;
	QList<IsNull> isnull_list;
	//Конструктор класса
	TextInfo()
	{
		begin_string_text = 0;
		end_string_text = 0;
		begin_text_character = 0;
		end_text_character = 0;
		direct_byte_order = true;
	};
	//Деструктор
	~TextInfo() 
	{
		
	};
	//Конструктор класса из структуры xml
	TextInfo(QXmlStreamReader& xml_reader); //Структура с параметрами
private:
	//Процедура сравнения массива с нулем, возвращает истину, если массив содержит только нули
	bool ArrayIsNull(const QVector<quint8>& stream,					//Поток из которого извлекается анализируемая информация
						unsigned short begin_byte,		//Начальный байт анализируемой информации
						unsigned char begin_bit,		//Начальный бит в байте анализируемой информации
						unsigned int bit_length) const;

	QString GetBM(const QVector<quint8>& text_stream,	//Поток из которого извлекается информация
					BM bm) const;
public:
	//Процедура получения результата анализа, возвращает строку с результатом анализа
	bool GetAnalysisResult (QVector<quint8>& text_stream,		//Текстовый массив для анализа
								QString &string_result, QString& err_str, INF_TYPES inf_types) const;

	QVariant GetElementVal(QVector<quint8>& text_stream,		//Текстовый массив для анализа
		QString el_name) const;

	QVector<quint8> GetKSStream(const QVector<quint8>& stream, QString ks_name) const;
};

struct BitStruct
{
	quint8		kn : 3;
	quint16		xn : 13;
	quint16		yn : 11;
	quint16		an : 16;
	
};


#pragma pack(push, 1)
struct BitStruct_test
{
	// TODO: проверить порядок полей, мб перевернуть?
	quint32		xn : 13;
	quint32		yn : 11;
	quint32		an_hi : 8;
	quint8		an_lo;
	quint8		kn : 3;
	quint8		_fill : 5;

	static const int DATA_BITS = 43;

	quint16 an() const
	{
		return (an_hi << 8) | an_lo;
	}
};
#pragma pack(pop)

void shift_buffer(QVector<quint32>& in, const quint32 start_offs, const quint8 n_bits);

//void shift_buffer(quint32 *in, quint32 buf_len, const quint8 n_bits)
//{
//	for (int i = 0; i < buf_len; ++i)
//	{
//		in[i] = (in[i] << n_bits);
//		if (i < (buf_len - 1))
//		{
//			in[i] |= (in[i + 1]) >> (32 - n_bits);
//		}
//	}
//}

static_assert(sizeof(BitStruct_test) == 6, "wrong sizeof(BitStruct_test)!");

struct BitStruct_my
{
	char raw_data[6];
	quint16 xn() const
	{
		return 0;
	}
	quint16 yn() const
	{
		return 0;
	}
	quint16 an() const
	{
		return 0;
	}
	quint16 kn() const
	{
		return 0;
	}
};

static_assert(sizeof(BitStruct_my) == 6, "wrong sizeof(BitStruct)!");

//static_assert(sizeof(BitStruct) == 6, "wrong sizeof(BitStruct)!");

QDataStream &operator >>(QDataStream &st, BitStruct &a);

struct ZagR1sStruct
{
	quint16		Notm : 16;
	quint16		pr_s : 16;
};
static_assert(sizeof(ZagR1sStruct) == 4, "wrong sizeof(ZagR1sStruct)!");

QDataStream &operator >>(QDataStream &st, ZagR1sStruct &a);

struct TestStruct
{
	uint64_t	test;

};

QDataStream &operator >>(QDataStream &st, TestStruct &a);

//Класс для описания структуры исходного кадра
class KadrStruct
{
public:
	//Конструктор класса из файла xml
	KadrStruct(const QString& file_data);
	~KadrStruct()
	{
		clear();
	}

	//Процедура чтения видео информации (возвращает истину при отсутствии ошибок)
	bool ReadVideoInfo(QXmlStreamReader& xml_reader);
	//Процедура чтения из файла потока и снятия с него ПСП, возвращает истину, если операция выполнена успешно
	bool GetStreamWithoutPSP (	QString filename,
								QVector<quint8>& output_stream);
	bool GetStreamWithoutPSP (const QByteArray& ba,
		QVector<quint8>& output_stream);

	//Процедура чтения массива из потока, возвращает истину, если массив успешно считан из потока
	bool GetStreamFromStream (const QVector<quint8>& input_stream,			//Поток из которого производится чтение
								unsigned short string_length,	//Длина строки
								unsigned short begin_string,	//Номер начальной строки
								unsigned short end_string,		//Номер конечной строки
								unsigned short begin_character,	//Начальный символ в строке
								unsigned short end_character,	//Конечный символ в строке
								QVector<quint8> &output_stream);

private:
	//Вспомогательная функция для получения 8 битового беззнакового целого, возвращает истину в случае успеха
	bool GetVideoParam(	ElementPositionSet element,	//Преобразуемый элемент
						int index,					//Индекс преобразуемого элемента
						const QVector<quint8>& stream,				//Массив байт, из которого читается элемент
						unsigned char &result);

	//Переопределение вспомогательной функции для получения 8 битового беззнакового целого, возвращает истину в случае успеха
	bool GetVideoParam(	ElementPositionSet element,	//Преобразуемый элемент
						const QVector<quint8>& stream,				//Массив байт, из которого читается элемент
						unsigned char &result) 
	{	//Результат преобразования
		return GetVideoParam(element, 0, stream, result);
	};

	//Переопределение вспомогательной функции для получения массива 8 битовых беззнаковых целых, возвращает истину в случае успеха
	bool GetVideoParam(	ElementPositionSet element,	//Преобразуемый элемент
						const QVector<quint8>& stream,				//Массив байт, из которого читается элемент
						QVector<quint8> &result);

	//Процедура анализа массива байтов Р1. KCR1s - массив байтов Р1(без шапки), Notm - реальное количество точек в массиве
	QVector<BitStruct> AnalizBytesR1(QVector<quint8> KCR1s, quint16 Notm,
		QVector<QPair<quint16, quint16>>& XYPairVector);

public:
	const QLinkedList<VideoCadrInfo*>& getVideoInf() const 
	{
		return vci_vect;
	}
	void setRemovePSP(bool flag)
	{
		flag_remove_PSP = flag;
	}
	enum INF_TYPES{TEXT_INF = 1, VIDEO_INF = 2};
	//Процедура получения результата анализа, возвращает код ошибки
	bool KadrStruct::GetAnalysisResult (const QByteArray& ba,								//Имя кадрового файла
		QString &result,									//Строка с результатом анализа
		QString &error_message, 
		int inf_types, 
		int ti_types);							//Строка с ошибками
	//Процедура получения результата анализа, возвращает код ошибки
	bool KadrStruct::GetAnalysisResultR1(const QByteArray& ba,								//Имя кадрового файла
		QString &result,									//Строка с результатом анализа
		QString &error_message,
		int inf_types,
		int ti_types, QString REZHIM,
		QVector<BitStruct>& R1PointVector,
		QVector<QPair<quint16, quint16>>& XYPairVector);
	//Процедура анализа видеоинформации
	bool GetVideoAnalysis (const QVector<quint8>& cadr_stream,								//Поток байт из кадрового файла (без ПСП)
							QString &result,									//Строка с результатом анализа
							QString &error_message,
							QLinkedList<VideoCadrInfo*>& vci_vect);
	void clear();
	unsigned short getStringLength()
	{
		return string_length;
	}
	quint32 frameSize()
	{
		return string_length * string_count;
	}
	int getStrLength(const QString& type)
	{
		return (type == "SPK") ? SPK.string_length : UPK.string_length;
	}
	int getStrCount(const QString& type)
	{
		return (type == "SPK") ? SPK.string_count : UPK.string_count;
	}
private:
	//Длина строки в исходном кадре
	unsigned short string_length;
	//Число строк в исходном кадре
	unsigned short string_count;
	//Значение флажка снятия ПСП по умолчнию
	bool flag_remove_PSP;
	//Номер строки с ПСП
	unsigned short PSP_string;

	//Массив для чтения и разбора текстовых массивов в исходном кадре
	QList<TextInfo> text_array_list;

	//Элементы с параметрами расположения данных о видеоинформации
	//Номер строки с параметрами видеоинформации
	unsigned short string_param_video;
	//Начальный отсчет в строке с видеоинформацией
	unsigned short begin_param_video_character;

	//ШПК
	//Признаки режима сжатия
	ElementPositionSet spk_compression;
	//Признак семплирования
	ElementPositionSet spk_sample;
	//Режим обработки
	ElementPositionSet spk_mode;
	//Левые границы
	ElementPositionSet spk_border;

	//УПК
	//Признак фрагментарного режима
	ElementPositionSet upk_fkpch;
	//Признаки режима сжатия
	ElementPositionSet upk_compression;
	//Признак семплирования
	ElementPositionSet upk_sample;
	//Режим обработки
	ElementPositionSet upk_mode;
	//Левые границы
	ElementPositionSet upk_border;

	//Полином контрольной суммы
	unsigned int CRC_polynome;

	//Массив с параметрами упаковки информации в исходном кадре
	QVector<VideoParams> video_params_array;
	//Массив видео информации
	QLinkedList<VideoCadrInfo*> vci_vect;

	PictStruct SPK;
	PictStruct UPK;
	PictStruct FKPCH;
};

#endif