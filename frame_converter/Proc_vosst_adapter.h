#pragma once
//Заголовочный файл с процедурами подключения процедур распаковки файла
#include <qlist.h>
#include <vector>
#include <qmessagebox.h>

//Структура с левой и правой границей для каждой полосы
struct Border {
	unsigned int left_border;
	unsigned int right_border;
};


class PictStruct;

//Класс с параметрами видоинформации кадра
class VideoCadrInfo {
public:
	QString type;
	//PictStruct* type;
	//Число строк в кадре
	unsigned int string_number;
	//Число отсчетов в строке кадра
	unsigned int count_number;
	//Число строк в полосе
	unsigned int string_strip_number;
	//Число зон в полосу
	unsigned int zone_strip_number;
	//Число кадров (1 для ШПК или УПК 8 для ФКПЧ)
	unsigned short kadr_number;
	//Число строк кадра обрабатываемых совместно
	unsigned short koef_string_number;
	//Массив левых границ
	QByteArray array_left_border;
	//Массив признаков ошибки контрольной суммы
	QVector<short> array_CRC_error;
	//Массив с отсчетами (с результатом)
	QVector<unsigned short> array_video;
	//Массив с подкадрами для ФКПЧ
	QVector <QVector<unsigned short> > sub_frames;
	//Количество строк, размещенных в исходном кадре
	unsigned int string_number_extract;
	//режим сжатия
	QString conversion_mode;
	//Массив с правыми и левыми границами для каждой полосы (в пикселях)
	QVector<Border> border_array;
	//Фоновый цвет
	unsigned short background;
	//Признак сжатия
	bool compression;
	//маска
	QByteArray mask;
	//Конструктор
	VideoCadrInfo () 
	{
	};
};

//Класс с параметрами для восстановления видеоинформации
class ConversionData {
public:
	//Класс с перечислением режимов сжатия
	enum CadrConversionMode {A1, A2, A4};
	//Режим сжатия
	CadrConversionMode mode;
	//Признак ФКПЧ
	bool flag_FKPCH;
	//Признак сжатия
	bool compression;
	//Признак семплирования
	unsigned char sample; //(0 - 10 бит, 1 - 8 бит)
	//Количество байт занимаемых строкой (3 для ФКПЧ) в исходном кадре
	unsigned int byte_for_output_string;
	//Количество байт в строке исходного кадра
	unsigned int string_length;
	//Начальная строка в исходном кадре
	unsigned int begin_string;
	//Конечная строка в исходном кадре
	unsigned int end_string;
	//Начальный байт в исходном кадре
	unsigned int begin_count;
	//Конечный байт в исходном кадре
	unsigned int end_count;
	//Полином контрольной суммы
	unsigned int CRC_polynome;
	//Массив с необработанной информацией
	QVector<quint8> input_cadr;

	//Конструктор
	ConversionData() {

	};
};

//Класс для процедуры восстановления видеоинформации
class Proc_vosst_adapter
{
public:
	//Процедура-адаптер восстановления видеоинформации, возвращает истину в случае успеха
	static bool Proc_vosst_procedure (	ConversionData input_data,	//Структура с данными для преобразовани
										VideoCadrInfo* output_data);	//Структура с данными для отображения
		
	static unsigned int _CRC32(unsigned int init, unsigned long polynome, const QVector<quint8>& byte_array);
};
