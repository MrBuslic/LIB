
#define ROOT_AUTOCOMPLETE_TEG "AutoComplete" //Корневой тег структуры автозаполнения сообщений
#define FILE_SET_TEG "FileSet" //Тег структуры файлового набора
#define MSG_AUTOCOMPLETE_TEG "MsgAutoComplete" //Тег структуры автозаполнения сообщения
#define INFO_NAME_AUTOCOMPLETE_TEG "InfoName" //Тег имени информации
#define PERIOD_TYPE_AUTOCOMPLETE_TEG "PeriodType" //Тег типа периодичности
#define BEGIN_TIME_AUTOCOMPLETE_TEG "BeginTime" //Тег времени передачи (начального времени)
#define PERIOD_TIME_AUTOCOMPLETE_TEG "PeriodTime" //Тег периода выдачи
#define REPEAT_COUNT_AUTOCOMPLETE_TEG "RepeatCount" //Тег количества повторов
#define SPAN_TIME_AUTOCOMPLETE_TEG "SpanTime" //Тег интервала времени между сообщениями в группе
#define ANCHOR_AUTOCOMPLETE_TEG "Anchor" //Тег привязки сообщений
#define ID_FILM_TYPE_AUTOCOMPLETE_TEG "IDFilmType" //Тег идентификатора файлового набора определения типа фильма

#define INNER_TIME_AUTOCOMPLETE_TEG "InnerTime" //Тег внутреннего времени сообщения (для задания времени внутри сообщений)
#define CONVERT_TYPE_INNER_TIME_TEG "ConvertType" //Тег необходимости преобразования внутреннего времени времени (для задания времени внутри сообщений)
#define BEGIN_INNER_TIME_TEG "BeginTime" //Тег начального времени (для задания времени внутри сообщений)
#define PERIOD_INNER_TIME_TEG "PeriodTime" //Тег периода времени (для задания времени внутри сообщений)

#define YEAR_INNER_TIME_TEG "Year" //Имя элемента с годом
#define MONTH_INNER_TIME_TEG "Month" //Имя элемента с месяцем
#define DAY_INNER_TIME_TEG "Day" //Имя элемента с днем
#define HOUR_INNER_TIME_TEG "Hour" //Имя элемента с часом
#define MINUTE_INNER_TIME_TEG "Minute" //Имя элемента с минутой
#define SECOND_INNER_TIME_TEG "Second" //Имя элемента с секундой
#define MILLISECOND_INNER_TIME_TEG "Millisecond" //Имя элемента с миллисекундой

//Константы задания типа преобразования внутреннего времени
#define NO_CONVERT "None" //Преобразование не требуется
#define SEV_TO_UTC_CONVERT "SevToUtc" //Преобразование из СЕВ в UTC
#define UTC_TO_SEV_CONVERT "UtcToSev" //Преобразование из UTC в СЕВ

#define YEAR_NAME_TEG "YearName" //Имя переменной с годом в сообщении
#define MONTH_NAME_TEG "MonthName" //Имя переменной с месяцем в сообщении
#define DAY_NAME_TEG "DayName" //Имя переменной с днем в сообщении
#define HOUR_NAME_TEG "HourName" //Имя переменной с часом в сообщении
#define MINUTE_NAME_TEG "MinuteName" //Имя переменной с минутой в сообщении
#define SECOND_NAME_TEG "SecondName" //Имя переменной с секундой в сообщении
#define MILLISECOND_NAME_TEG "MillisecondName" //Имя переменной с миллисекундой в сообщении

//Теги привязки сообщений
#define ANCHOR_TYPE_TEG "AnchorType" //Тег типа привязки сообщений
#define ANCHOR_INDEX_VALUE "IndexValue" //Тег значения начального индекса
#define ANCHOR_TIME_TEG "AnchorTime" //Время привязки
#define MAX_ANCHOR_INDEX_TEG "MaximumAnchorIndex" //Максимальный индекс привязки при определении привязки по внутреннему времени

//Константы привязки сообщений
#define ANCHOR_BY_INDEX "Index" //Привязка по индексу
#define ANCHOR_BY_INNER_TIME "InnerTime" //Привязка по внутреннему времени

//Теги файлового набора
#define ID_FILE_SET_TEG "FileSetID" //Тег идентификатора файлового набора
#define TYPE_FILE_SET_TEG "FileSetType" //Тег типа файлов
#define NAME_FILE_SET_TEG "FileName" //Тег имени файла
#define FILM_TYPE_FILE_SET_TEG "FilmType" //Тег типа фильма

//Константы типов файлов фильма
#define FILM_TYPE_SPK "ШПК" //Тип файла ШПК
#define FILM_TYPE_UPK "УПК" //Тип файла УПК
#define FILM_TYPE_FKPCH "ФКПЧ" //Тип файла ФКПЧ
#define FILM_TYPE_SPKandUPK "ШПКиУПК" //Тип файла ШПК и УПК
#define FILM_TYPE_UPKandFKPCH "УПКиФКПЧ" //Тип файла УПК и ФКПЧ
#define FILM_TYPE_SPKandFKPCH "ШПКиФКПЧ" //Тип файла ШПК и ФКПЧ
#define FILM_TYPE_ANY "Любой" //Тип файла любой

//Типы файлов
#define TEXT_FILE_TYPE "Text" //Текстовый файл
#define BINARY_FILE_TYPE "Binary" //Бинарный файл

#define ELEMENT_TEG "Element" //Тег элемента
#define NAME_ELEMENT_TEG "Name" //Тег имени элемента
#define TYPE_ELEMENT_TEG "Type" //Тег типа элемента
#define VALUE_ELEMENT_TEG "Value" //Тег значения элемента
#define TEXT_NAME_ELEMENT_TEG "TextName" //Тег текстового имени элемента в файле
#define BYTE_POSITION_ELEMENT_TEG "BytePosition" //Тег начального байта элемента в файле
#define BYTE_STEP_ELEMENT_TEG "ByteStep" //Тег шага изменения номера байта
#define BYTE_COUNT_ELEMENT_TEG "ByteCount" //Тег количества номеров байт в массиве
#define BIT_POSITION_ELEMENT_TEG "BitPosition" //Тег начального бита элемента в байте
#define BIT_STEP_ELEMENT_TEG "BitStep" //Тег шага изменения номера бита
#define BIT_COUNT_ELEMENT_TEG "BitCount" //Тег количества номеров бит в массиве
#define BIT_LENGTH_ELEMENT_TEG "BitLength" //Тег количества бит элемента в файле
#define INVERSE_TEG "Inverse" //Тег инверсии элемента (true - старшим байтом вперед, false - младшим байтом вперед)
#define INVERSE_BIT_TEG "InverseBit" //Тег инверсии порядка бит (true - младшим битом вперед, false - старшим битом вперед)

//Типы элементов
#define BIT_TYPE "Bit" //Бит
#define BYTE_TYPE "Byte" //Байт (8 разрядное целое без знака)
#define INT16_TYPE "Int16" //16 разрядное целое со знаком
#define UINT16_TYPE "UInt16" //16 разрядное целое без знака
#define INT32_TYPE "Int32" //32 разрядное целое со знаком
#define UINT32_TYPE "UInt32" //32 разрядное целое без знака
#define BINARY_TYPE "Binary" //Битовое представление поля
#define BINARY_WORD_TYPE "BinaryWord" //Битовое представление поля (младший байт в файле хранится первым)
#define FLOAT_TYPE "Float" //Число с плавающей точкой
#define DOUBLE_TYPE "Double" //Число с плавающей точкой (двойной точности)

#define VALUE_TEG "Value" //Тег значения

#define ONCE_PERIOD_TYPE "Once" //Однократная передача сообщений
#define PERIODIC_PERIOD_TYPE "Periodic" //Периодическая передача сообщений

#include "MsgStructInfo.h"


QString ElementPositionSet::GetTypestring() 
{
	switch (var_type)
	{
	//Тип не задан
	case None:
		return "";
	//Бит
	case Bit:
		return "Бит";
	//Байт
	case Byte:
		return "Байт";
	//Бинарный
	case Binary:
		return "Бинарный";
	//16 разрядное знаковое целое
	case Int16:
		return "Int16";
	//16 разрядное беззнаковое целое
	case UInt16:
		return "UInt16";
	//32 разрядное знаковое целое
	case Int32:
		return "Int32";
	//32 разрядное беззнаковое целое
	case UInt32:
		return "UInt32";
	//С плавающей точкой
	case Float:
		return "Float";
	//С плавающей точкой (двойной точности)
	case Double:
		return "Double";
	default:
		return "";
	}
}

//Получение данных из xml структуры
//Возвращает истину, если набор данных достаточен
bool ElementPositionSet::SetElement(QXmlStreamReader& xml_reader)
{
	//Создаем массив для текстовых параметров 
	int string_count = 0;
	//Создаем массивы для бинарных файлов
	int byte_position_count = 0, bit_position_count = 0;
	//Временные переменные для задания массива номеров байт
	int byte_step = 0, byte_length = 0;
	//Временные переменные для задания массива номеров бит
	unsigned int bit_step = 0, bit_length = 0;

	//Флажки наличия минимальной информации
	bool flag_file = false, flag_string = false, flag_byte = false, flag_bit_position = false,
		flag_bit_count = false;

	//Читаем в цикле содержимое
	while (!((xml_reader.name() == ELEMENT_TEG) && xml_reader.isEndElement()))
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Имя элемента
			if (xml_reader.name() == NAME_ELEMENT_TEG)
			{
				element_name = xml_reader.readElementText().trimmed();
			}
			//Идентикатор файлового набора
			else if (xml_reader.name() == ID_FILE_SET_TEG)
			{
					
				int integer = (unsigned char)xml_reader.readElementText().toUInt();
				if (integer < 0)
				{
					file_set_id = 0;
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + ID_FILE_SET_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					file_set_id = (unsigned int)integer;
					flag_file = true;
				}
			}
			//Тип параметра
			else if (xml_reader.name() == TYPE_ELEMENT_TEG)
			{
				QString string = xml_reader.readElementText().trimmed();
				//Бит
				if (string == BIT_TYPE)
					var_type = Bit;
				//Байт
				else if (string == BYTE_TYPE)
					var_type = Byte;
				//16 разрядное целое со знаком
				else if (string == INT16_TYPE)
					var_type = Int16;
				//16 разрядное целое без знака
				else if (string == UINT16_TYPE)
					var_type = UInt16;
				//32 разрядное целое без знака
				else if (string == UINT32_TYPE)
					var_type = UInt32;
				//32 разрядное целое со знаком
				else if (string == INT32_TYPE)
					var_type = Int32;
				//Битовое представление поля
				else if (string == BINARY_TYPE)
					var_type = Binary;
				//Битовое представление поля (младший байт слова хранится первым)
				else if (string == BINARY_WORD_TYPE)
					var_type = BinaryWord;
				//Число с плавающей точкой
				else if (string == FLOAT_TYPE)
					var_type = Float;
				//Число с плавающей точкой (двойной точности)
				else if (string == DOUBLE_TYPE)
					var_type = Double;
				else
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + TYPE_ELEMENT_TEG + " должен содержать тип переменной");
					return false;
				}
			}
			//Значение элемента
			else if (xml_reader.name() == VALUE_ELEMENT_TEG)
			{
				value = xml_reader.readElementText().trimmed();
				value_is = true;
			}
			//Массив строк с именами параметров (для текстовых файлов)
			else if (xml_reader.name() == TEXT_NAME_ELEMENT_TEG)
			{
				QString string = xml_reader.readElementText();
				string_count++;
				string_name.push_back(string);
			}
			//Массив номеров байт
			else if (xml_reader.name() == BYTE_POSITION_ELEMENT_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
								
				if (integer < 0)
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + BYTE_POSITION_ELEMENT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					if (byte_length > 0)
					{
						byte_position[0] = integer;
						byte_position.resize(byte_length);
						for (int i = 1; i < byte_length; i++)
						{
							byte_position[i] = byte_position[i - 1] + byte_step;
						}
					}
					else
					{
						byte_position_count++;
						byte_position.push_back(integer);
					}
				}
			}
			//Длина массива номеров байт
			else if (xml_reader.name() == BYTE_COUNT_ELEMENT_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + BYTE_COUNT_ELEMENT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					byte_length = integer;
					if (byte_length > 0)
					{
						byte_position.resize(byte_length);
						for (int i = 1; i < byte_length; i++)
						{
							byte_position[i] = byte_position[i - 1] + byte_step;
						}
					}
					byte_position_count = byte_length;
				}
			}
			//Шаг массива номеров байт
			else if (xml_reader.name() == BYTE_STEP_ELEMENT_TEG)
			{

				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + BYTE_STEP_ELEMENT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					byte_step = integer;
					if (byte_length > 0)
					{
						byte_position.resize(byte_length);
						for (int i = 1; i < byte_length; i++)
						{
							byte_position[i] = byte_position[i - 1] + byte_step;
						}
					}
					byte_position_count = byte_length;
				}
			}
			//Массив номеров бит
			else if (xml_reader.name() == BIT_POSITION_ELEMENT_TEG)
			{
				int integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + BIT_POSITION_ELEMENT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					if (bit_length > 0)
					{
						bit_position.resize(bit_length);
						bit_position[0] = (unsigned int)integer;
						for (unsigned int i = 1; i < bit_length; i++)
						{
							bit_position[i] = bit_position[i - 1] + bit_step;
						}
					}
					else
					{
						bit_position_count++;
						bit_position.push_back((unsigned char)(integer));
					}
				}
			}
			//Длина массива номеров бит
			else if (xml_reader.name() == BIT_COUNT_ELEMENT_TEG)
			{
	
				unsigned int integer = (unsigned int)xml_reader.readElementText().toUInt();
								
				if (integer < 0)
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + BIT_COUNT_ELEMENT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					bit_length = (unsigned int) integer;
					if (bit_length > 0)
					{
						bit_position.resize(bit_length);
						for (unsigned int i = 1; i < bit_length; i++)
						{
							bit_position[i] = bit_position[i - 1] + bit_step;
						}
					}
					bit_position_count = bit_length;
				}
			}
			//Шаг массива номеров бит
			else if (xml_reader.name() == BIT_STEP_ELEMENT_TEG)
			{
				int	integer = (unsigned int)xml_reader.readElementText().toUInt();
				if (integer < 0)
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + BIT_STEP_ELEMENT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					bit_step = (unsigned char) integer;
					if (bit_length > 0)
					{
						bit_position.resize(bit_length);
						for (unsigned int i = 1; i < bit_length; i++)
						{
							bit_position[i] = bit_position[i - 1] + bit_step;
						}
					}
					bit_position_count = bit_length;
				}
			}
			//Количество бит
			else if (xml_reader.name() == BIT_LENGTH_ELEMENT_TEG)
			{
				int	integer = (unsigned int)xml_reader.readElementText().toUInt();
				if (integer < 0)
				{
					QMessageBox::critical(0, "Ошибка в содержании файла xml.", QString("Тег ") + BIT_COUNT_ELEMENT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
				{
					bit_count = (unsigned int)integer;
					flag_bit_count = true;
				}
			}
			//Инверсия порядка байты
			else if (xml_reader.name() == INVERSE_TEG)
			{
				QString string = xml_reader.readElementText().trimmed();
				//Порядок байт - старшим вперед
				if (string.toUpper() == "TRUE")
					inverse = true;
				else
					inverse = false;
			}
			//Инверсия порядка бит
			else if (xml_reader.name() == INVERSE_BIT_TEG)
			{
				QString string = xml_reader.readElementText().trimmed();
				//Порядок байт - старшим вперед
				if (string.toUpper() == "TRUE")
					inverse_bit = true;
				else
					inverse_bit = false;
			}
		}
	}

	if (byte_position_count > 0)
		flag_byte = true;
				
	if (bit_position_count > 0)
		flag_bit_position = true;

	//Проверяем достаточность данных
	if ((var_type != None) && (element_name != "") && (flag_file == true) && ((flag_string == true) || ((flag_byte == true) &&
		(flag_bit_position == true) && (flag_bit_count == true))))
		return true;
	//Для явного задания значения
	else if ((element_name != "") && (value_is == true))
		return true;
	else
		return false;
};

//Получение массива байт из бинарного файла, возвращает истину в случае успеха
bool ElementPositionSet::GetByteArray(const QVector<quint8>& ba,						//Указатель на файл, из которого читаются значения
					int index,							//Индекс для массивов положения байта, бита, строки, предшествующей занчению
					QVector<quint8>& byte_array) const//Ссылка на указатель с формируемым массивом байт из файла
{
	//Количество бит для преобразования не может быть нулевым
	if (bit_count == 0)
	{
		QMessageBox::critical(0, "", "Количество бит для преобразования нед должно быть нулевым");
		return false;
	}
	//Определяем реальный номер байта и бита
	unsigned int real_byte_position = byte_position[index] + bit_position[index] / 8;
	unsigned int real_bit_position = bit_position[index] % 8; 
	//Определяем количество байт для считывания
	unsigned int byte_number = (real_bit_position + bit_count + 7)/8;
	//Создаем массив байт
	//Считываем нужное количество байт
	int end = real_byte_position + byte_number;
	if (ba.size() < end)
	{
		QMessageBox::critical(0, "", "Ошибка чтения из файла. Достигнут конец файла.");
		return false;
	}
	std::copy(ba.begin() + real_byte_position, ba.begin() + end, std::back_inserter(byte_array));
	//Инвертируем биты в байтах при необходимости
	if (inverse_bit == true)
	{
		for (unsigned int i = 0; i < byte_number; i++)
		{
			unsigned char temp_byte = 0;
			for (unsigned char j = 0; j < 8; j++)
				temp_byte |= (byte_array[i] & (1 << j))? 1 << (7 - j): 0;

			byte_array[i] = temp_byte;
		}
	}

	//Накладываем маску
	unsigned int shift = real_bit_position;
	unsigned char mask = 255;
	mask = mask >> shift;
	byte_array[0] = byte_array.at(0) & mask;
	//Делаем смещение
	shift = (unsigned char)(byte_number*8 - real_bit_position - bit_count);
	for (int i = byte_number - 1; i >= 1; i--)
	{
		unsigned short temp = byte_array[i] + (byte_array[i - 1] * 256);
		temp = temp >> shift;
		byte_array[i] = temp & 255;
	}
	byte_array[0] = byte_array[0] >> shift;
	return true;
};

//Извлечение значения бита из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetBitValue(const QVector<quint8>& /*FileStream^*/ file,		//Указатель на файл, из которого читаются значения
					int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
					unsigned char& bit) const//Ссылка на переменную для бита
{
	//Если тип преобразования задан неверно
	if (var_type != Bit)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}

	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(file, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	bit = (byte_array[byte_array.size() - 1] & 1);

	return true;
};

//Извлечение значения бинарных данных из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetBinaryValue(const QVector<quint8>& ba,						//Указатель на файл, из которого читаются значения
						int index,								//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						QVector<quint8>& binary_array) const//Ссылка на переменную с указателем на массив с результатом преобразования
{
	//Если тип преобразования задан неверно
	if (var_type != Binary)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}

	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	binary_array = byte_array;
	return true;
};

//Извлечение значения бинарных данных из файла (записанных в виде слов младшим байтом вперед), в случае успеха возвращает истину
bool ElementPositionSet::GetBinaryWordValue(const QVector<quint8>& ba,						//Указатель на файл, из которого читаются значения
							int index,								//Индекс для массивов положения байта, бита, строки, предшествующей занчению
							QVector<quint8>& binary_array) const//Ссылка на переменную с указателем на массив с результатом преобразования
{
	//Если тип преобразования задан неверно
	if (var_type != BinaryWord)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}
	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;
	//Меняем местами четный (начиная с нулевого) и следующий за ним нечетный байты
	for (int i = 1; i < byte_array.size(); i = i + 2)
	{
		unsigned char temp = byte_array[i - 1];
		byte_array[i - 1] = byte_array[i];
		byte_array[i] = temp;
	}
	binary_array = byte_array;
	return true;
};

//Извлечение значения байта из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetByteValue(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
					int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
					unsigned char& byte) const//Ссылка на переменную для байта
{
	//Если тип преобразования задан неверно
	if (var_type != Byte)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}

	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	byte = byte_array[byte_array.size() - 1];
	return true;
};

//Извлечение значения 16 разрядного беззнакового целого из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetUInt16Value(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						unsigned short& uint16) const//Ссылка на переменную для результата
{
	//Если тип преобразования задан неверно
	if (var_type != UInt16)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}
	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	if (byte_array.size() == 1)
		uint16 = byte_array[byte_array.size() - 1];
	else
	{
		//Если фложок инверсии сброшен, то младший байт первый
		if (inverse == false)
			uint16 = quint16(byte_array[byte_array.size() - 1] * 256) + byte_array[byte_array.size() - 2];
		//Иначе старший байт первый
		else
			uint16 = quint16(byte_array[byte_array.size() - 2] * 256) + byte_array[byte_array.size() - 1];
	}
	return true;
};

//Извлечение значения 16 разрядного знакового целого из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetInt16Value(const QVector<quint8>& ba,
					int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
					short& int16) const//Ссылка на переменную для результата
{
	//Если тип преобразования задан неверно
	if (var_type != Int16)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}
	//Временные переменные
	unsigned short uint16 = 0;
	short* p_int16 = (short*)&uint16;
	//Получаем массив для преобразования

	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	if (byte_array.size() == 1)
		uint16 = byte_array[byte_array.size() - 1];
	else
	{
		//Если фложок инверсии сброшен, то младший байт первый
		if (inverse == false)
			uint16 = byte_array[byte_array.size() - 1] * 256 + byte_array[byte_array.size() - 2];
		//Иначе старший байт первый
		else
			uint16 = byte_array[byte_array.size() - 2] * 256 + byte_array[byte_array.size() - 1];
	}
	int16 = *p_int16;
	return true;
};

//Извлечение значения 32 разрядного беззнакового целого из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetUInt32Value(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						unsigned int& uint32) const//Ссылка на переменную для результата
{
	//Если тип преобразования задан неверно
	if (var_type != UInt32)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}
	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	uint32 = getValFromArray<unsigned int>(byte_array);
	return true;
	
};

//Извлечение значения 16 разрядного знакового целого из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetInt32Value(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
					int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
					int& int32) const//Ссылка на переменную для результата
{
	//Если тип преобразования задан неверно
	if (var_type != Int32)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}

	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;
	if (byte_array.size() <= 0)
		return false;
	
	int32 = getValFromArray<unsigned int>(byte_array);
	return true;
};

//Извлечение значения числа с плавающе точкой из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetFloatValue(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
					int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
					float& float_var) const//Ссылка на переменную для результата
{
	//Если тип преобразования задан неверно
	if (var_type != Float)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}
	
	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	float_var = getValFromArray<float>(byte_array);

	return true;
};


//Извлечение значения числа с плавающе точкой из файла, в случае успеха возвращает истину
bool ElementPositionSet::GetDoubleValue(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						double& double_var) const//Ссылка на переменную для результата
{
	//Если тип преобразования задан неверно
	if (var_type != Double)
	{
		QMessageBox::critical(0, "", "Тип преобразования задан неверно");
		return false;
	}

	//Получаем массив для преобразования
	QVector<quint8> byte_array;
	if (GetByteArray(ba, index, byte_array) == false)
		return false;

	if (byte_array.size() <= 0)
		return false;

	double_var = getValFromArray<double>(byte_array);
	return true;
};

// Получение количества считываемых из файла значений (возвращает -1 в случае ошибки)
int ElementPositionSet::GetLength() const
{
	if (byte_position.size() < bit_position.size())
		return byte_position.size();
	else
		return bit_position.size();

}

QString ElementPositionSet::GetElementTegName()
{
	return ELEMENT_TEG;
}

QVariant ElementPositionSet::GetValue(const QVector<quint8>& text_stream, int k) const
{
	unsigned char byte;
	unsigned short uint16;
	short int16;
	unsigned int uint32;
	int int32;
	float float_var;
	double double_var;

	switch (var_type)
	{
		//Бит
	case ElementPositionSet::Bit:
		GetBitValue(text_stream, k, byte);
		return byte;
		//Байт
	case ElementPositionSet::Byte:
		GetByteValue(text_stream, k, byte);
		return byte;
		//Беззнаковое 16 битовое целое
	case ElementPositionSet::UInt16:
		GetUInt16Value(text_stream, k, uint16);
		return uint16;
		//16 битовое целое со знаком
	case ElementPositionSet::Int16:
		GetInt16Value(text_stream, k, int16);
		return int16;
		//Беззнаковое 32 битовое целое
	case ElementPositionSet::UInt32:
		GetUInt32Value(text_stream, k, uint32);
		return uint32;
		break;
		//32 битовое целое со знаком
	case ElementPositionSet::Int32:
		GetInt32Value(text_stream, k, int32);
		return int32;
		//С плавающей точкой
	case ElementPositionSet::Float:
		GetFloatValue(text_stream, k, float_var);
		return float_var;
		//С плавающей точкой (двойной точности)
	case ElementPositionSet::Double:
		GetDoubleValue(text_stream, k, double_var);
		return double_var;
		//Тип переменной неизвестен
	default:
		return QVariant();
	}

}

