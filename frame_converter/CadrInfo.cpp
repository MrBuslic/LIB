
//Файл с информацией о структуре кадрового файла
#define ROOT_KADR_TEG "Kadr" //Корневой тег структуры исходного кадра

//Тег с расширением
#define EXTENSION_TEG "Extension" //Расширение

//Теги с общей информацией об исходном кадре
#define STRING_LENGTH_KADR_TEG "StringLength" //Длина строки исходного кадра
#define STRING_COUNT_KADR_TEG "StringCount" //Число строк исходного кадра

//Теги с информацией о ПСП
#define PSP_REMOVE "PSPRemove" //Состояние флажка удаления ПСП
#define PSP_STRING "PSPString" //Номер строки с чистым ПСП

//Теги текстовой информации исходного кадра
#define TEXT_INFO_KADR_TEG "TextInfo" //Тег текстовой информации
#define BEGIN_STRING_TEXT_TEG "BeginString" //Тег номера начальной строки текстовой информации
#define END_STRING_TEXT_TEG "EndString" //Тег номера конечной строки текстовой информации
#define BEGIN_CHARACTER_TEXT_TEG "BeginCharacter" //Тег номера начальноого символа текстовой информации
#define END_CHARACTER_TEXT_TEG "EndCharacter" //Тег номера начальноого символа текстовой информации
#define TI_DIRECT_BYTE_ORDER "DirectByteOrder" //Порядок байт в текстовой информации
#define TEXT_TEG "Text" //Тег с текстовой строкой

//Теги массива сообщений
#define BM_TEG "BM" //Тег массива сообщений
#define BEGIN_BYTE_TEG "BeginByte" //Начальный байт массива
#define BEGIN_BIT_TEG "BeginBit" //Начальный бит массива
#define BM_BIT_LENGTH_TEG "BitLength" //Длина поля в битах
#define MESSAGE_TEG "Message" //Тег описания сообщения
#define MESSAGE_NAME_TEG "Name" //Тег имени сообщения
#define BIT_LENGTH_TEG "BitLength" //Длина сообщения в битах
#define KEY_ELEMENT_NAME_TEG "KeyElementName" //Имя ключевого элемента сообщения (идентификационного сообщения)
#define KEY_ELEMTNT_VALUE_TEG "KeyElementValue" //Значение ключевого элемента сообщения

//Теги контрольной суммы в текстовой информации
#define KS_TEG "KS" //Тег описания структуры контрольной суммы
#define KS_BEGIN_BYTE_TEG "BeginByte" //Начальный байт массива
#define KS_BEGIN_BIT_TEG "BeginBit" //Начальный бит массива
#define KS_BIT_LENGTH_TEG "BitLength" //Длина поля в битах
#define KS_TYPE_TEG "Type" //Тип алгоритма
#define KS_CRC_POLYNOME_HEX "CRCPolynomeHex" //Полином контрольной суммы в шестнадцатиричном виде
#define KS_INITIAL_VALUE "InitialValue" //Начальное значение регистра контрольной суммы
#define KS_CRC_BEGIN_BYTE_TEG "CRCBeginByte" //Начальный байт сверяемой контрольной суммы
#define KS_CRC_BEGIN_BIT_TEG "CRCBeginBit" //Начальный бит начального байта сверяемой контрольной суммы

//Теги сравнения с нулем в текстовой информации
#define ISNULL_TEG "IsNull" //Тег описания структуры сравниваемого массива
#define ISNULL_BEGIN_BYTE_TEG "BeginByte" //Начальный байт массива
#define ISNULL_BEGIN_BIT_TEG "BeginBit" //Начальный бит массива
#define ISNULL_BIT_LENGTH_TEG "BitLength" //Длина массива в битах

//Тип алгоритма расчета КС
#define KS_DIRECT_TYPE "Direct" //Прямой алгоритм расчета КС
#define KS_REVERSE_TYPE "Reverse" //Зеркальный алгоритм расчета КС

//Теги видеоинформации исходного кадра
#define VIDEO_INFO_KADR_TEG "VideoInfo" //Тег видео информации
#define PARAM_STRING_NUMBER_TEG "ParamStringNumber" //Тег с номером строки с параметрами видеоинформации
#define BEGIN_PARAM_CHAR_NUMBER_TEG "ParamBeginCharNumber" //Тег с номером первого символа строки с параметрами видеоинформации
#define CRC_POLYNOME_HEX "CRCPolynomeHex" //Полином контрольной суммы в шестнадцатиричном виде

//Имена элементов с информацией об упаковке видеоинформации
#define SPK_COMPRESSION "SpkCompression" //Элемент с информацией о сжатии ШПК
#define SPK_SAMPLE "SpkSample" //Элемент с информацией о семплировании ШПК
#define SPK_MODE "SpkMode" //Элемент с информацией о режиме упаковки
#define SPK_BORDER "SpkBorder" //Элемент с информацией о левых границах ШПК
#define UPK_FKPCH "UpkFkpch" //Элемент с информацией о режиме ФКПЧ УПК
#define UPK_COMPRESSION "UpkCompression" //Элемент с информацией о сжатии УПК
#define UPK_SAMPLE "UpkSample" //Элемент с информацией о семплировании УПК
#define UPK_MODE "UpkMode" //Элемент с информацией о режиме упаковки
#define UPK_BORDER "UpkBorder" //Элемент с информацией о левых границах УПК

//Теги с информацией о параметрах сжатия видеоинформации в кадре
#define MODE_PARAMS "ParametersVideoCompression" //Элемент с параметрами режима упаковки видеоинформации
#define MODE_VALUE "Value" //Значение переменной режима соответствующее набору параметров
#define MODE_TYPE "Mode" //Тип упаковки видеоинформации
#define MODE_PICTURE_TYPE "PictureType" //Тип картинки (ШПК, УПК, ФКПЧ)

//Строковые константы для задания типа упаковки видеоинформаццц
#define MODE_TYPE_A1 "A1" //Режим А1
#define MODE_TYPE_A2 "A2" //Режим А2
#define MODE_TYPE_A4 "A4" //Режим А4

//Строковые константы для задания типа картинки
#define PICT_TYPE_SPK "SPK" //ШПК
#define PICT_TYPE_UPK "UPK" //УПК
#define PICT_TYPE_FKPCH "FKPCH" //ФКПЧ

//Теги с информацией о параметрах сжатия видеоинформации, зависящих от флажка ФКПЧ
#define FKPCH_DEPEND "FKPCHDepend" //Корневой элемент для задания параметров зависящих от состояния флажка ФКПЧ
#define FKPCH_VALUE "Value" //Значение флажка соответствующее набору параметров
#define FKPCH_STRING_LENGTH "LengthCompressionString" //Длина упакованной строки в исходном кадре
#define FKPCH_BEGIN_STRING_VIDEO_TEG "BeginString" //Тег номера начальной строки видео информации
#define FKPCH_END_STRING_VIDEO_TEG "EndString" //Тег номера конечной строки видео информации
#define FKPCH_BEGIN_CHARACTER_VIDEO_TEG "BeginCharacter" //Тег номера начальноого символа видео информации
#define FKPCH_END_CHARACTER_VIDEO_TEG "EndCharacter" //Тег номера начальноого символа видео информации

//Теги с информацией о параметрах картинок упаковынных в кадр
#define SPK_TEG "SPK" //Корневой тег для ифнормации о кадре ШПК
#define UPK_TEG "UPK" //Корневой тег для ифнормации о кадре УПК
#define FKPCH_TEG "FKPCH" //Корневой тег для ифнормации о кадре ФКПЧ
#define STRING_LENGTH "StringLength" //Длина строки картинки
#define STRING_COUNT "StringCount" //Количество строк картинки
#define KADR_COUNT "KadrCount" //Количество картинок упаковываемых в исходный кадр
#define MAX_ZONE_NUMBER "MaxZoneNumber" //Максимальное количество зон в полосе
#define ZONE_COUNT_NUMBER "ZoneCountNumber" //Количество отсчетов в зоне
#define STRING_STRIP_NUMBER "StripStringNumber" //Количество строк в полосе
#define KOEF_STRING_NUMBER "KoefStringNumber" //Количество строк картинки упаковываемых совместно
#define KOEF_H_TO_V_PIXEL "KoefVtoH" //Отношение вертикали к горизонтали пикселя
#define PICT_NAME "Name" //Транслит название режима
#define PICT_CYR_NAME "CyrName" // Название режима

#include "CadrInfo.h"
#include "socket_rpc.h"
#include <qbytearray.h>

//Процедура чтения информации о структуре сообщения (возвращает истину при отсутствии ошибок)
bool Message::ReadMessageInfo(QXmlStreamReader& xml_reader) 
{ //Структура xml с параметрами текстовой информации
	//Получаем имя тега элемента
	QString element_teg_name = ElementPositionSet::GetElementTegName();
	//Создаем массив с ифнормацией о текстовых элементах и счетчик элементов
	element_array.resize(10);
	int element_count = 0;
	//Читаем в цикле содержимое
	while (!((xml_reader.name() == MESSAGE_TEG) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег имени сообщения
			if (xml_reader.name() == MESSAGE_NAME_TEG)
			{
				//Читаем текст в элементе
				QString string = "";
				name = xml_reader.readElementText();
						
				//Запоминаем текств в элементе
				key_element_name = string;
			}						//Если считали тег длины сообщения в битах
			else if (xml_reader.name() == BIT_LENGTH_TEG)
			{
				int integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					BitLength = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + BIT_LENGTH_TEG + 
						" должен содержать целое положительное число");
					continue;
				}
				else
					BitLength = (unsigned int)integer;
			}
			//Если считали тег имени ключевого элемента
			else if (xml_reader.name() == KEY_ELEMENT_NAME_TEG)
			{
				//Запоминаем текств в элементе
				key_element_name = xml_reader.readElementText();
			}
			//Если считали тег значения ключевого элемента
			else if (xml_reader.name() == KEY_ELEMTNT_VALUE_TEG)
			{
				//Запоминаем текств в элементе
				key_element_value = xml_reader.readElementText();
			}
			//Если считали тег элемента
			else if (xml_reader.name() == element_teg_name)
			{
				ElementPositionSet element_position_set;
				//Читаем дерево элементов
				bool result = element_position_set.SetElement(xml_reader);
				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
				{
					element_count++;
					element_array.push_back(element_position_set);
				}
			}
		}
	}
	//Завершаем чтение структуры
	return true;
};



//Процедура чтения информации о структуре массива сообщения (возвращает истину при отсутствии ошибок)
bool BM::ReadBMInfo(QXmlStreamReader& xml_reader) 
{ //Структура xml с параметрами текстовой информации
	//Получаем имя тега элемента
	QString element_teg_name = ElementPositionSet::GetElementTegName();
	int element_count = 0;
	int bm_count = 0;
	//Читаем в цикле содержимое
	while (!((xml_reader.name() == BM_TEG) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег начального байта массива сообщений
			if (xml_reader.name() == BEGIN_BYTE_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					BeginByte = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + BEGIN_BYTE_TEG + 
						" должен содержать целое положительное число");
					continue;
				}
				else
					BeginByte = (unsigned int)integer;
			}
			//Если считали тег начального бита в начльном байте массива сообщений
			else if (xml_reader.name() == BEGIN_BIT_TEG)
			{

				int integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					BeginBit = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + BEGIN_BIT_TEG + 
						" должен содержать целое положительное число");
					continue;
				}
				else
					BeginBit = (unsigned char)integer;
			}
			//Если считали тег длины массива в битах
			else if (xml_reader.name() == BM_BIT_LENGTH_TEG)
			{

				int	integer = (unsigned int)xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					BitLength = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + BM_BIT_LENGTH_TEG + 
						" должен содержать целое положительное число");
					continue;
				}
				else
					BitLength = (unsigned int)integer;
			}
			//Если считали тег структуры сообщения
			else if (xml_reader.name() == MESSAGE_TEG)
			{
				Message message;
				//Читаем дерево элементов
				bool result = message.ReadMessageInfo(xml_reader);
				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
				{
					bm_count++;
					bm_array.push_back(message);
				}
			}
			//Если считали тег элемента с максимальным числом собщений
			else if (xml_reader.name() == element_teg_name)
			{
				ElementPositionSet element;
				//Читаем дерево элементов
				bool result = element.SetElement(xml_reader);
				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
				{
					element_count++;
					element_array.push_back(element);
				}
			}
		}
	}
	return true;
};

//Чтение структуры для расчета контрольной суммы (возвращает истину при отсутствии ошибок)
bool KS::ReadKSInfo(QXmlStreamReader& xml_reader, const QString& cur_text) 
{ //Структура xml с параметрами текстовой информации
	//Читаем в цикле содержимое
	name = cur_text;
	while (!((xml_reader.name() == KS_TEG) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег начального байта для расчета контрольной суммы
			if (xml_reader.name() == KS_BEGIN_BYTE_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					BeginByte = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + KS_BEGIN_BYTE_TEG + 
						" должен содержать целое положительное число");
					continue;
				}
				else
					BeginByte = (unsigned int)integer;
			}
			//Если считали тег начального бита в начльном байте
			else if (xml_reader.name() == KS_BEGIN_BIT_TEG)
			{
				int	integer = (unsigned char)xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					BeginBit = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + KS_BEGIN_BIT_TEG + 
						" должен содержать целое положительное число");
					continue;
				}
				else
					BeginBit = (unsigned char)integer;
			}
			//Если считали тег длины массива в битах
			else if (xml_reader.name() == KS_BIT_LENGTH_TEG)
			{
				int	integer = (unsigned int)xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					BitLength = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + KS_BIT_LENGTH_TEG + 
						" должен содержать целое положительное число");
					continue;
				}
				else
					BitLength = (unsigned int)integer;
			}
			//Если считали тег типа алгоритма расчета контрольной суммы
			else if (xml_reader.name() == KS_TYPE_TEG)
			{
				//Читаем содержимое элемента
				QString string = xml_reader.readElementText().trimmed();
				if (string == KS_DIRECT_TYPE)
					Type = Direct;
				else if (string == KS_REVERSE_TYPE)
					Type = Reverse;
				else
				{
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + KS_TYPE_TEG +
						" должен содержать либо " + KS_DIRECT_TYPE + " либо "+ KS_REVERSE_TYPE);
					continue;
				}
			}
			//Если считали тег полинома контрольной суммы
			else if (xml_reader.name() == KS_CRC_POLYNOME_HEX)
			{
				//Читаем содержимое элемента
				QString string = xml_reader.readElementText().trimmed();
				//Преобразуем содержимое элемента
				bool ok = false;
				unsigned int integer = string.toUInt(&ok, 16);
				CRC_polynome = integer;
			}
			//Если считали тег начального значения регистра контрольной суммы
			else if (xml_reader.name() == KS_INITIAL_VALUE)
			{
				//Читаем содержимое элемента
				QString string = xml_reader.readElementText().trimmed();
				//Преобразуем содержимое элемента
				bool ok = false;
				unsigned int integer = string.toUInt(&ok, 16);
				Initial_value = integer;
			}
			//Если считали тег начального байта сверяемой контрольной суммы
			if (xml_reader.name() == KS_CRC_BEGIN_BYTE_TEG)
			{
	
				int integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					CRCBeginByte = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
									KS_CRC_BEGIN_BYTE_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					CRCBeginByte = (unsigned int)integer;
			}
			//Если считали тег начального бита в начльном байте сверяемой контрольной суммы
			else if (xml_reader.name() == KS_CRC_BEGIN_BIT_TEG)
			{
				int	integer = (unsigned char)xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					CRCBeginBit = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						KS_CRC_BEGIN_BIT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					CRCBeginBit = (unsigned char)integer;
			}
		}
	}
	//Завершаем чтение структуры
	return true;
};




//Процедура чтения информации о структуре массива сообщения (возвращает истину при отсутствии ошибок)
bool IsNull::ReadIsNullInfo(QXmlStreamReader& xml_reader, const QString& cur_text) 
{ //Структура xml с параметрами текстовой информации
	//Читаем в цикле содержимое
	name = cur_text;
	while (!((xml_reader.name() == ISNULL_TEG) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
				//Если считали тег начального байта массива сообщений
				if (xml_reader.name() == ISNULL_BEGIN_BYTE_TEG)
				{
					int	integer = xml_reader.readElementText().toInt();
					if (integer < 0)
					{
						BeginByte = 0;
						SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
							ISNULL_BEGIN_BYTE_TEG + " должен содержать целое положительное число");
						continue;
					}
					else
						BeginByte = (unsigned int)integer;
				}
				//Если считали тег начального бита в начльном байте массива сообщений
				else if (xml_reader.name() == ISNULL_BEGIN_BIT_TEG)
				{
					short integer = xml_reader.readElementText().toInt();
					if (integer < 0)
					{
						BeginBit = 0;
						SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
							ISNULL_BEGIN_BIT_TEG + " должен содержать целое положительное число");
						continue;
					}
					else
						BeginBit = (unsigned char)integer;
				}
				//Если считали тег длины массива в битах
				else if (xml_reader.name() == ISNULL_BIT_LENGTH_TEG)
				{
	
					int	integer = (unsigned int)xml_reader.readElementText().toInt();
					if (integer < 0)
					{
						BitLength = 0;
						SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
							ISNULL_BIT_LENGTH_TEG + " должен содержать целое положительное число");
						continue;
					}
					else
						BitLength = (unsigned int)integer;
				}
		}
	}
	//Завершаем чтение структуры
	return true;
}

//Производим сравнение с нулем
//Процедура сравнения массива с нулем, возвращает истину, если массив содержит только нули
bool IsNull::ArrayIsNull(const QVector<quint8>& stream) const
{				//Поток из которого извлекается анализируемая информация
	//Создаем элемет для извлечения массива
	ElementPositionSet element;
	element.var_type = ElementPositionSet::Binary;
	element.byte_position.clear();
	element.byte_position.push_back(BeginByte);
	element.bit_position.clear();
	element.bit_position.push_back(BeginBit);
	element.bit_count = BitLength;
	QVector<quint8> binary_array;
	element.GetBinaryValue(stream, 0, binary_array);
	//Осуществляем побайтовое сравнение
	for (int i = 0; i < binary_array.size(); i++)
	{
		if (binary_array.at(i) != 0)
			return false;
	}
	//Если все байты нулевые
	return true;
}	


//Процедура чтения параметров, возвращает ложь в случае ошибки
bool ParamDependFromFKPCH::ReadFKPCHDependParamInfo(QXmlStreamReader& xml_reader) 
{ //Структура xml с параметрами текстовой информации
	//Читаем в цикле содержимое
	while (!((xml_reader.name() == FKPCH_DEPEND) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег значения флага ФКПЧ соответствующий набору параметров
			if (xml_reader.name() == FKPCH_VALUE)
			{
				//Читаем текст в элементе
				QString	string = xml_reader.readElementText();
				//Анализируем содержимое элемента
				if (string == "true")
					FKPCH_flag = true;
				else if (string == "false")
					FKPCH_flag = false;
				else
					return false;
			}
			//Если считали тег длины упакованной строки
			else if (xml_reader.name() == FKPCH_STRING_LENGTH)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
					return false;
				else
					length_compression_string = integer;
			}
			//Если считали тег номера начальной строки видео информации
			else if (xml_reader.name() == FKPCH_BEGIN_STRING_VIDEO_TEG)
			{
				int integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					begin_string_video = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						FKPCH_BEGIN_STRING_VIDEO_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					begin_string_video = (unsigned short)integer;
			}
			//Если считали тег номера конечной строки видео информации
			else if (xml_reader.name() == FKPCH_END_STRING_VIDEO_TEG)
			{
				int integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					end_string_video = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						FKPCH_END_STRING_VIDEO_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					end_string_video = (unsigned short)integer;
			}
			//Если считали тег номера начального символа видео информации
			else if (xml_reader.name() == FKPCH_BEGIN_CHARACTER_VIDEO_TEG)
			{
				int integer = xml_reader.readElementText().toInt();
						
				if (integer < 0)
				{
					begin_video_character = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						FKPCH_BEGIN_CHARACTER_VIDEO_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					begin_video_character = (unsigned short)integer;
			}
			//Если считали тег номера конечного символа видео информации
			else if (xml_reader.name() == FKPCH_END_CHARACTER_VIDEO_TEG)
			{

				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					end_video_character = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						FKPCH_END_CHARACTER_VIDEO_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					end_video_character = (unsigned short)integer;
			}
		}
	}
	//Завершаем чтение структуры
	return true;
};


//Чтение параметров из файла настроек, возвращает ложь в случае ошибки
bool VideoParams::ReadVideoParamsInfo(QXmlStreamReader& xml_reader) 
{ //Структура xml с параметрами текстовой информации
		
	while (!((xml_reader.name() == MODE_PARAMS) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег значения режима соответствующий указанному набору
			if (xml_reader.name() == MODE_VALUE)
				mode_value = (unsigned char)xml_reader.readElementText().toInt();

			//Если считали тег элемента с параметрами, зависящами от флажка ФКПЧ
			else if (xml_reader.name() == FKPCH_DEPEND)
			{
				ParamDependFromFKPCH temp_param_depend_from_FKPCH;
				//Читаем дерево элементов
				bool result = temp_param_depend_from_FKPCH.ReadFKPCHDependParamInfo(xml_reader);
				
				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
				{
					if (temp_param_depend_from_FKPCH.FKPCH_flag == false)
						param_depend_from_FKPCH[0] = temp_param_depend_from_FKPCH;
					else
						param_depend_from_FKPCH[1] = temp_param_depend_from_FKPCH;
				}
				else
					return false;
			}
			//Если считали тег типа картинки
			else if (xml_reader.name() == MODE_PICTURE_TYPE)
			{
				QString string = xml_reader.readElementText();

				//Анализируем содержимое элемента
				if (string == PICT_TYPE_SPK)
					picture_type = SPK;
				else if (string == PICT_TYPE_UPK)
					picture_type = UPK;
				else if (string == PICT_TYPE_FKPCH)
					picture_type = FKPCH;
				else
					return false;
			}
			//Если считали тег типа упаковки видеоинформации в исходном кадре
			else if (xml_reader.name() == MODE_TYPE)
			{
				QString	string = xml_reader.readElementText();
				//Анализируем содержимое элемента
				if (string == MODE_TYPE_A1)
					mode = ConversionData::A1;
				else if (string == MODE_TYPE_A2)
					mode = ConversionData::A2;
				else if (string == MODE_TYPE_A4)
					mode = ConversionData::A4;
				else
					return false;
			}

		}
	}
	//Завершаем чтение структуры
	return true;
};


TextInfo::TextInfo(QXmlStreamReader& xml_reader) //Структура с параметрами
{
	//Инициализируем переменные значениями по умолчанию
	begin_string_text = 0;
	end_string_text = 0;
	begin_text_character = 0;
	end_text_character = 0;

	QString element_teg_name = ElementPositionSet::GetElementTegName();
	//Читаем в цикле содержимое
	while (!((xml_reader.name() == TEXT_INFO_KADR_TEG) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег номера начальной строки текстовой информации
			if (xml_reader.name() == BEGIN_STRING_TEXT_TEG)
			{

				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					begin_string_text = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						BEGIN_STRING_TEXT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					begin_string_text = (unsigned short)integer;
			}
			//Если считали тег номера конечной строки текстовой информации
			else if (xml_reader.name() == END_STRING_TEXT_TEG)
			{
				int integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					end_string_text = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						END_STRING_TEXT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					end_string_text = (unsigned short)integer;
			}
			//Если считали тег номера начального символа текстовой информации
			else if (xml_reader.name() == BEGIN_CHARACTER_TEXT_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					begin_text_character = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						BEGIN_CHARACTER_TEXT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					begin_text_character = (unsigned short)integer;
			}
			//Если считали тег номера конечного символа текстовой информации
			else if (xml_reader.name() == END_CHARACTER_TEXT_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					end_text_character = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						END_CHARACTER_TEXT_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					end_text_character = (unsigned short)integer;
			}
			//Если считали тег порядка байт в текстовой информации
			else if (xml_reader.name() == TI_DIRECT_BYTE_ORDER)
			{
				direct_byte_order = (xml_reader.readElementText().toUpper() == "TRUE");
			}
			//Если считали тег текстовой строки элемента
			else if (xml_reader.name() == TEXT_TEG)
			{
				cur_text = xml_reader.readElementText();
			}
			//Если считали тег элемента
			else if (xml_reader.name() == element_teg_name)
			{
				ElementPositionSet element_position_set; 
				bool result = element_position_set.SetElement(xml_reader);
					
				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
					element_array_list.insert(element_position_set.element_name, element_position_set);
			}
			//Если считали тег массива сообщений
			else if (xml_reader.name() == BM_TEG)
			{
				BM bm;
				//Читаем дерево элементов
				bool result = bm.ReadBMInfo(xml_reader);

				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
					bm_list.push_back(bm);//При необходимости увеличиваем массив
			}
			//Если считали тег контрольной суммы
			else if (xml_reader.name() == KS_TEG)
			{
				KS ks;
				bool result = ks.ReadKSInfo(xml_reader, cur_text);
				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
					//При необходимости увеличиваем массив
					ks_list.insert(ks.name, ks);
			}
			//Если считали тег сравнения массива с нулем
			else if (xml_reader.name() == ISNULL_TEG)
			{
				IsNull is_null;
				//Читаем дерево элементов
				bool result = is_null.ReadIsNullInfo(xml_reader, cur_text);
					
				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
					isnull_list.push_back(is_null);//При необходимости увеличиваем массив
			}
		}
	}
}


bool TextInfo::ArrayIsNull(const QVector<quint8>& stream,					//Поток из которого извлекается анализируемая информация
					unsigned short begin_byte,		//Начальный байт анализируемой информации
					unsigned char begin_bit,		//Начальный бит в байте анализируемой информации
					unsigned int bit_length)  const
{	//Длина в битах анализируемой информации
	//Создаем элемет для извлечения массива
	ElementPositionSet element;
	element.var_type = ElementPositionSet::Binary;
	element.byte_position.clear();
	element.byte_position.push_back(begin_byte);
	element.bit_position.clear();
	element.bit_position.push_back(begin_bit);
	element.bit_count = bit_length;
	QVector<quint8> binary_array;
	element.GetBinaryValue(stream, 0, binary_array);
	//Осуществляем побайтовое сравнение
	for (int i = 0; i < binary_array.size(); i++)
	{
		if (binary_array.at(i) != 0)
			return false;
	}
	//Если все байты нулевые
	return true;
}

QString TextInfo::GetBM(const QVector<quint8>& text_stream,	//Поток из которого извлекается информация
				BM bm) const
{				//Структура информации БС
	//Строка для результата
	QString result;
	//Создаем строки для отображения сообщений каждого типа в табличном виду
	QStringList string_array;
	while(string_array.size() < bm.bm_array.size())
		string_array.push_back("");

	//Инициализируем массив именами типов сообщений
	for (int i = 0; i < string_array.size(); i++)
	{
		string_array[i] += bm.bm_array[i].name + "\r\n";
		for (int j = 0; j < bm.bm_array[i].element_array.size(); j++)
		{
			string_array[i] += bm.bm_array[i].element_array[j].element_name;
			if (j < bm.bm_array[i].element_array.size() - 1)
				string_array[i] += "\t";
			else
				string_array[i] += "\r\n";
		}
	}
	//Создаем массив с максимальным количеством сообщений каждого типа
	QVector<unsigned short> max_count_array;
	max_count_array.resize(bm.bm_array.size());
	//Создаем массив со счетчиками сообщений каждого типа
	QVector<unsigned short> count_array;
	count_array.resize(bm.bm_array.size());
	std::fill(count_array.begin(), count_array.end(), 0);

	//Проверяем, что массив задающий максимальное количество сообщений каждого типа имеет достаточную длину
	if (bm.element_array.size() < bm.bm_array.size())
		return "Задано слишком мало элементов с максимальным количестом элементов каждого типа.\r\n";
	//Заполняем созданный массив
	for (int i = 0; i < max_count_array.size(); i++)
	{
		//Создаем флажок нахождения соответствующего элемента
		bool element_is = false;
		//Инициализируем максимальным значением
		max_count_array[i] = 65535;
		//Получаем имя элемента с максимальным количеством сообщений
		QString name = bm.bm_array[i].name;
		//Среди заданных элементов ищем элемент с таким именем
		for (int j = 0; j < bm.element_array.size(); j++)
		{
			{
				if (bm.element_array[j].element_name == name)
				{
					//Рассматриваем только целые типы переменных
					unsigned char byte;
					unsigned short uint16;
					short int16;
					unsigned int uint32;
					int int32;
					//В зависимости от типа элемента
					switch (bm.element_array[j].var_type)
					{
					//Байт
					case ElementPositionSet::Byte:
						bm.element_array[j].GetByteValue(text_stream, 0, byte);
						max_count_array[i] = byte;
						break;
					//Беззнаковое 16 разрядное целое
					case ElementPositionSet::UInt16:
						bm.element_array[j].GetUInt16Value(text_stream, 0, uint16);
						max_count_array[i] = uint16;
						break;
					//16 разрядное целое со знаком
					case ElementPositionSet::Int16:
						bm.element_array[j].GetInt16Value(text_stream, 0, int16);
						max_count_array[i] = (unsigned short)int16;
						break;
					//Беззнаковое 32 разрядное целое
					case ElementPositionSet::UInt32:
						bm.element_array[j].GetUInt32Value(text_stream, 0, uint32);
						max_count_array[i] = (unsigned short)uint32;
						break;
					//32 разрядное целое со знаком
					case ElementPositionSet::Int32:
						bm.element_array[j].GetInt32Value(text_stream, 0, int32);
						max_count_array[i] = (unsigned short)int32;
						break;
					//Если тип элемента не подходит
					default:
						string_array[i] += "Не найден элемент целого типа задающий максимальное количество сообщений. \r\n";
						break;
					}
					//Устанавливаем флажок наличия элемента и завершаем цикл
					element_is = true;
					break;
				}
			}
		}
		//Если флажок не установлен, то сообщаем об ошибке
		if (element_is == false)
			string_array[i] += "Не найден элемент (по имени) задающий максимальное количество сообщений. \r\n";
	}

	//Создаем массив с номерами ключевых элементов
	QVector<unsigned int> key_element_number;
	key_element_number.resize(bm.bm_array.size());
	for (int i = 0; i < key_element_number.size(); i++)
	{
		//Флажок наличия ключевого элемента
		bool key_element_is = false;
		for(int j = 0; j < bm.bm_array.size(); j++)
		{
			if (bm.bm_array[i].element_array[j].element_name == bm.bm_array[i].key_element_name)
			{
				key_element_number[i] = j;
				key_element_is = true;
			}
		}
		//Если ключевой элемент не задан, то выходим
		if (key_element_is == false)
		{
			result += QString("Не найден ключевой элемент для структуры Message № %1.").arg(i);
			return result;
		}
	}

	//Извлекаем данные для сообщений
	//Задаем бит смещения (от начала всего массива)
	unsigned int shift_bit = bm.BeginByte * 8 + bm.BeginBit;
	//Флажок чтения очередного сообщения (признак завершения цикла)
	bool message_read = false;
	//Извлечение производим в цикле
	do
	{
		//Сбрасываем флажок чтения очередного сообщения
		message_read = false;
		//Флажок выдачи сообщения об ошибке
		bool error_is = false;
		//Извлекаем ключевой элемент (если осталось достаточное количество байт и бит)
		for (int i = 0; i < bm.bm_array.size(); i++)
		{
			ElementPositionSet temp_key_element(bm.bm_array[i].element_array[key_element_number[i]]);
			unsigned int temp_bit = shift_bit + temp_key_element.byte_position[0] * 8 + temp_key_element.bit_position[0];
			//Если ключевой элемент укладывается в границы массива сообщений, то извлекаем его
			if (temp_bit + temp_key_element.bit_count < bm.BitLength)
			{
				//Вычисляем байт в массиве
				temp_key_element.byte_position[0] = temp_bit/8;
				//Вычисляем бит в массиву
				temp_key_element.bit_position[0] = temp_bit%8;
				//Флажок соответствия ключевого элемента
				bool key_element_equal = false;
				//Строка для значения ключевого элемента
				QString string = bm.bm_array[i].key_element_value;
				//Флажок для ошибок преобразования
				bool convert_error_is = false;
				//Извлекаем ключевой элемент
				bool extract_result = false;
				unsigned char byte;
				unsigned short uint16;
				short int16;
				unsigned int uint32;
				int int32;
				float float_var;
				double double_var;
				QVector<quint8> binary_array, binary_array_from_string;
				switch (temp_key_element.var_type)
				{
					//Тип бит и байт
					case ElementPositionSet::Bit:
					case ElementPositionSet::Byte:
					extract_result = temp_key_element.GetBitValue(text_stream, 0, byte);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						if ((unsigned char)string.toUInt() == byte)
							key_element_equal = true;
					}
					break;
					//Тип бинарные данные
				case ElementPositionSet::Binary:
					extract_result = temp_key_element.GetBinaryValue(text_stream, 0, binary_array);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						//Дополняем слева необходимым количеством нулей
						QString temp_string = string;
						int length = binary_array.size()*8;
						for (int j = 0; j < length*2 - string.size(); j++)
						{
							temp_string += "0";
						}
						string = temp_string + string;
						//Выполняем преобразование
						for (int j = 0; j < length; j++)
						{
							bool ok = false;
							binary_array_from_string[length - j - 1] = (unsigned char)string.mid(string.size() - j*2 - 2, 2).toUInt(&ok, 16);
				
							if (!ok)
							{
								result += "Ошибка преобразования в Binary";
								error_is = true;
							}
						}
						//Выполняем сравнение
						if (convert_error_is == false)
						{
							bool temp_result = true;
							for (int j = 0; j < binary_array.size(); j++)
							{
								if (binary_array[j] != binary_array_from_string[j])
									temp_result = false;
							}
							key_element_equal = temp_result;
						}
					}
					break;
					//Тип бинарные данные (в виде слова)
				case ElementPositionSet::BinaryWord:
					extract_result = temp_key_element.GetBinaryWordValue(text_stream, 0, binary_array);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						//Дополняем слева необходимым количеством нулей
						QString temp_string = string;
						int length = binary_array.size()*8;
						for (int j = 0; j < length*2 - string.size(); j++)
						{
							temp_string += "0";
						}
						string = temp_string + string;
						//Выполняем преобразование
						for (int j = 0; j < length; j++)
						{
							bool ok = false;
							binary_array_from_string[length - j - 1] = (unsigned char)string.mid(string.size() - j*2 - 2, 2).toUInt(&ok, 16);
							if (!ok)
							{
								result += "Ошибка преобразования в BinaryWord";
								error_is = true;
							}
						}
						//Выполняем сравнение
						if (convert_error_is == false)
						{
							bool temp_result = true;
							for (int j = 0; j < binary_array.size(); j++)
							{
								if (binary_array[j] != binary_array_from_string[j])
									temp_result = false;
							}
							key_element_equal = temp_result;
						}
					}
					break;
					//Тип 16 битовое беззнаковое целое
				case ElementPositionSet::UInt16:
					extract_result = temp_key_element.GetUInt16Value(text_stream, 0, uint16);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						bool ok = false;
						if (string.toUInt() == static_cast<uint>(uint16))
							key_element_equal = true;
						if (!ok)
						{
							result += "Ошибка преобразования в uint16";
							error_is = true;
						}
					}
					break;
					//Тип 16 битовое знаковое целое
				case ElementPositionSet::Int16:
					extract_result = temp_key_element.GetInt16Value(text_stream, 0, int16);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						bool ok = false;
						if (string.toInt() == static_cast<int>(int16))
							key_element_equal = true;
						if (!ok)
						{
							result += "Ошибка преобразования в Int16";
							error_is = true;
						}
					}
					break;
					//Тип 32 битовое беззнаковое целое
				case ElementPositionSet::UInt32:
					extract_result = temp_key_element.GetUInt32Value(text_stream, 0, uint32);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						bool ok = false;
						if (string.toUInt() == uint32)
							key_element_equal = true;
						if (!ok)
						{
							result += "Ошибка преобразования в uint32";
							error_is = true;
						}
					}
					break;
					//Тип 32 битовое знаковое целое
				case ElementPositionSet::Int32:
					extract_result = temp_key_element.GetInt32Value(text_stream, 0, int32);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						bool ok = false;
						if (string.toInt() == int32)
							key_element_equal = true;
						if (!ok)
						{
							result += "Ошибка преобразования в int32";
							error_is = true;
						}
					}
					break;
					//Тип с плавающей точкой
				case ElementPositionSet::Float:
					extract_result = temp_key_element.GetFloatValue(text_stream, 0, float_var);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						bool ok = false;
						if (string.toFloat(&ok) == float_var)
							key_element_equal = true;
						if (!ok)
						{
							result += "Ошибка преобразования в float";
							error_is = true;
						}
					}
					break;
					//Тип с плавающей точкой (двойной точности)
				case ElementPositionSet::Double:
					extract_result = temp_key_element.GetDoubleValue(text_stream, 0, double_var);
					//Если извлечение удалось, то производим сравнение
					if (extract_result == true)
					{
						bool ok = false;
						if (string.toFloat(&ok) == double_var)
							key_element_equal = true;
						if (!ok)
						{
							result += "Ошибка преобразования в double";
							error_is = true;
						}
					}
					break;
					//Тип неизвестен - переходим к сообщению следующего типа
				default:
					if (error_is == false)
					{
						result += QString("Неизвестный тип ключевого элемента № %1.").arg(i);
						error_is = true;
					}
					continue;
				}
				//Если ключевой элемент соответствует сообщению и счетчик сообщений данного типа не превышает максимальное количество сообщений данного типа
				if ((key_element_equal == true) && (count_array[i] < max_count_array[i]))
				{
					//Если осталось достаточно бит для чтения соответстующего сообщения, то читаем его
					if (shift_bit + bm.bm_array[i].BitLength < bm.BitLength)
					{
						for (int j = 0; j < bm.bm_array[i].element_array.size(); j++)
						{
							//Копируем элемент
							ElementPositionSet temp_element(bm.bm_array[i].element_array[j]);
							//Вычисляем положение элемента в массиве
							temp_bit = shift_bit + temp_element.byte_position[0] * 8 + temp_element.bit_position[0];
							//Вычисляем байт в массиве
							temp_element.byte_position[0] = temp_bit/8;
							//Вычисляем бит в массиву
							temp_element.bit_position[0] = temp_bit%8;
							//Читаем элемент и преобразуем его в строку
							switch (temp_element.var_type)
							{
								//Бит
							case ElementPositionSet::Bit:
								extract_result = temp_element.GetBitValue(text_stream, 0, byte);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(byte);
								break;
								//Байт
							case ElementPositionSet::Byte:
								extract_result = temp_element.GetByteValue(text_stream, 0, byte);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(byte);
								break;
								//Бинарные данные
							case ElementPositionSet::Binary:
								extract_result = temp_element.GetBinaryValue(text_stream, 0, binary_array);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									for (int k = 0; k < binary_array.size(); k++)
										string_array[i] += binary_array[k];
								break;
								//Бинарные данные (в виде слов)
							case ElementPositionSet::BinaryWord:
								extract_result = temp_element.GetBinaryWordValue(text_stream, 0, binary_array);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									for (int k = 0; k < binary_array.size(); k++)
										string_array[i] += QString::number(binary_array[k]);
								break;
								//16 битное беззнаковое целое
							case ElementPositionSet::UInt16:
								extract_result = temp_element.GetUInt16Value(text_stream, 0, uint16);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(uint16);
								break;
								//16 битное знаковое целое
							case ElementPositionSet::Int16:
								extract_result = temp_element.GetInt16Value(text_stream, 0, int16);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(int16);
								break;
								//32 битное беззнаковое целое
							case ElementPositionSet::UInt32:
								extract_result = temp_element.GetUInt32Value(text_stream, 0, uint32);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(uint32);
								break;
								//32 битное знаковое целое
							case ElementPositionSet::Int32:
								extract_result = temp_element.GetInt32Value(text_stream, 0, int32);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(int32);
								break;
								//С плавающей точкой
							case ElementPositionSet::Float:
								extract_result = temp_key_element.GetFloatValue(text_stream, 0, float_var);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(float_var);
								break;
								//С плавающей точкой (двойной точности)
							case ElementPositionSet::Double:
								extract_result = temp_element.GetDoubleValue(text_stream, 0, double_var);
								//Если извлечение удалось, то преобразуем результат в строку
								if (extract_result == true)
									string_array[i] += QString::number(double_var);
								break;
								//Неизвестный тип элемента
							default:
								if (error_is == false)
								{
									result += QString("Неизвестный тип ключевого элемента № %1.").arg(i);
									error_is = true;
								}
								break;
							}
							//Разделяем столбцы табыляцией
							if (j < bm.bm_array[i].element_array.size() - 1)
								string_array[i] += "\t";
							//Если столбец последний, то переходим на новую строку
							else
								string_array[i] += "\r\n"; 
						}
						//Увеличиваем смещение
						shift_bit += bm.bm_array[i].BitLength;
						//Увеличиваем счетчик сообщений данного типа
						count_array[i]++;
						//Устанавливаем флажок чтения сообщения
						message_read = true;
					}
					//Выходим из цикла
					break;
				}
			}
		}
	}
	while (message_read);

	//Сводим все массивы строк воедино
	for (int i = 0; i < string_array.size(); ++i)
		result += string_array[i];

	//Возвращаем сформированную строку
	return result;
}

QVariant TextInfo::GetElementVal(QVector<quint8>& text_stream,		//Текстовый массив для анализа
	QString el_name) const
{
	//Проверяем наличие в исходном кадре текстовой информации
	if (ArrayIsNull(text_stream, 0, 0, (unsigned int)text_stream.size() * 8) == true)
	{
		return QVariant();
	}


	QVector<quint8> temp;
	//Если порядок байт инверсный, то меняем их местами
	if (direct_byte_order == false)
	{
		//Создаем новый поток для записи
		//В цикле меняем байты местами
		for (int i = 0; i < text_stream.size(); i = i + 2)
		{
			if (i + 1 >= text_stream.size())
				break;

			//Читаем байты, если их меньше, чем нужно, то выходим
			temp.push_back(text_stream[i + 1]);
			temp.push_back(text_stream[i]);
		}

		int left_over = (int)(text_stream.size() - temp.size());
		if (left_over > 0)
		{
			int pos = temp.size() - 1;
			std::copy_n(text_stream.begin() + pos, left_over, std::back_inserter(temp));
		}
		text_stream = temp;
	}

	return element_array_list[el_name].GetValue(text_stream);

}

QVector<quint8> TextInfo::GetKSStream(const QVector<quint8>& stream, QString ks_name) const
{
	auto ks = ks_list.find(ks_name);
	if (ks == ks_list.end())
		return QVector<quint8>();
	//Определяем длину массива для контрольной суммы
	int length = (ks->BitLength + 7) / 8;
	if (length < 0)
	{
		return QVector<quint8>();
	}
	//Создаем массив для вычисления контрольной суммы
	QVector<quint8> temp_array;
	temp_array.resize(length);
	std::fill(temp_array.begin(), temp_array.end(), 0);
	//Копируем в массив нужное число байт
	int end = ks->BeginByte + length;
	std::copy(stream.begin() + ks->BeginByte, stream.begin() + end, temp_array.begin());
	//Применяем маску для первого байта
	unsigned short mask = 255;
	mask = mask >> ks->BeginBit;
	temp_array[0] = (unsigned char)(temp_array[0]) & mask;

	//Сдвигаем элементы вправо
	//Определяем сдвиг (в битах)
	unsigned char shift = (unsigned char)(length * 8 - (ks->BeginBit + ks->BitLength));
	if (shift > 0)
	{
		//Структура для преобразования
		unsigned short var_short;
		//Цикл преобразования
		for (int j = length - 1; j >= 0; j--)
		{
			var_short = temp_array[j];
			if (j - 1 >= 0)
				var_short += (unsigned char)(temp_array[j - 1]) << 8;
			var_short = var_short >> shift;
			temp_array[j] = var_short & 255;
		}
	}
	return temp_array;
}

//Процедура получения результата анализа, возвращает строку с результатом анализа
bool TextInfo::GetAnalysisResult (QVector<quint8>& text_stream,		//Текстовый массив для анализа
							QString &string_result, QString& err_str, INF_TYPES inf_types) const
{	//Строка с результатом анализа текстового массива
	//Переменная для хранения результата
	err_str = "";
	string_result = "";
	//Переменная для получения общей информации об ошибках
	bool no_error = true;

	//Проверяем наличие в исходном кадре текстовой информации
	if (ArrayIsNull(text_stream, 0, 0, (unsigned int)text_stream.size()*8) == true)
	{
		err_str += QString("Кадр не содержит информации в строках с %1 по %2 в символах с %3 по %4.\r\n")
			.arg(begin_string_text).arg(end_string_text).arg(begin_text_character).arg(end_text_character);
	}
	else
	{
		QVector<quint8> temp;
		//Если порядок байт инверсный, то меняем их местами
		if (direct_byte_order == false)
		{
			//Создаем новый поток для записи
			//В цикле меняем байты местами
			for (int i = 0; i < text_stream.size(); i = i + 2)
			{
				if(i + 1 >= text_stream.size())
					break;

				//Читаем байты, если их меньше, чем нужно, то выходим
				temp.push_back(text_stream[i + 1]);
				temp.push_back(text_stream[i]);
			}

			int left_over = (int)(text_stream.size() - temp.size());
			if (left_over > 0)
			{
				int pos = temp.size() - 1;
				std::copy_n(text_stream.begin() + pos, left_over, std::back_inserter(temp));
			}
			text_stream = temp;
		}
		
		/*foreach(const QString& str, element_text_array_list)
			string_result += str + "\r\n";*/
		if(inf_types & EL_INF)
		{
			foreach(const ElementPositionSet& el, element_array_list)
			{
				//Читаем имя элемента
					string_result += el.element_name + ":\t\t";
					//Временные переменные для получения результата
					unsigned char byte;
					QVector<quint8> binary_array;
					unsigned short uint16;
					short int16;
					unsigned int uint32;
					int int32;
					float float_var;
					double double_var;
					//В цикле читаем массив данных
					for (int k = 0; k < el.byte_position.size(); k++)
					{
						//Разделяем значения пробелами
						string_result += " ";
						//Получеам значение в зависимости от типа элемента
						switch (el.var_type)
						{
							//Бит
						case ElementPositionSet::Bit:
							el.GetBitValue(text_stream, k, byte);
							string_result += QString::number(byte);
							break;
							//Бинарные данные
						case ElementPositionSet::Binary:
							el.GetBinaryValue(text_stream, k, binary_array);
							for(int j = 0; j < binary_array.size(); ++j)
								string_result += QString(" 0x%1").arg(binary_array[j], 0, 16, QChar('0'));
							break;
							//Бинарные данные (младший байт в слове первый)
						case ElementPositionSet::BinaryWord:
							el.GetBinaryWordValue(text_stream, k, binary_array);
							for(int j = 0; j < binary_array.size(); ++j)
								string_result += QString(" 0x%1").arg(binary_array[j], 0, 16, QChar('0'));
							break;
							//Байт
						case ElementPositionSet::Byte:
							el.GetByteValue(text_stream, k, byte);
							string_result += QString::number(byte);
							break;
							//Беззнаковое 16 битовое целое
						case ElementPositionSet::UInt16:
							el.GetUInt16Value(text_stream, k, uint16);
							string_result += QString::number(uint16);
							break;
							//16 битовое целое со знаком
						case ElementPositionSet::Int16:
							el.GetInt16Value(text_stream, k, int16);
							string_result += QString::number(int16);
							break;
							//Беззнаковое 32 битовое целое
						case ElementPositionSet::UInt32:
							el.GetUInt32Value(text_stream, k, uint32);
							string_result += QString::number(uint32);
							break;
							//32 битовое целое со знаком
						case ElementPositionSet::Int32:
							el.GetInt32Value(text_stream, k, int32);
							string_result += QString::number(int32);
							break;
							//С плавающей точкой
						case ElementPositionSet::Float:
							el.GetFloatValue(text_stream, k, float_var);
							string_result += QString::number(float_var);
							break;
							//С плавающей точкой (двойной точности)
						case ElementPositionSet::Double:
							el.GetDoubleValue(text_stream, k, double_var);
							string_result += QString::number(double_var);
							break;
							//Тип переменной неизвестен
						default:
							err_str += "Неизвестный тип переменной.\n";
							break;
						}
					}
					//Переводим на слудующую строку
					string_result += "\r\n";
			}
		}

		if( (inf_types & KS_ALL_INF) || (inf_types & R1_INF) )
		{
			foreach(const KS& ks, ks_list)
			{
				//Если проверяем только R1
				if(!(inf_types & KS_ALL_INF) && (inf_types & R1_INF) && !ks.name.contains("R1"))
					continue;

				//Определяем длину массива для контрольной суммы
				int length = (ks.BitLength + 7)/8;
				if (length < 0)
				{
					err_str += ks.name + " - ошибка чтения массива для подсчета контрольной суммы.\r\n";
					continue;
				}
				//Создаем массив для вычисления контрольной суммы
				QVector<quint8> temp_array;
				temp_array.resize(length);
				std::fill(temp_array.begin(), temp_array.end(), 0);
				//Копируем в массив нужное число байт
				int end = ks.BeginByte + length;
				std::copy(text_stream.begin() + ks.BeginByte, text_stream.begin() + end, temp_array.begin());
				//Применяем маску для первого байта
				unsigned short mask = 255;
				mask = mask >> ks.BeginBit;
				temp_array[0] = (unsigned char)(temp_array[0]) & mask;

				//Сдвигаем элементы вправо
				//Определяем сдвиг (в битах)
				unsigned char shift = (unsigned char)(length*8 - (ks.BeginBit + ks.BitLength));
				if (shift > 0)
				{
					//Структура для преобразования
					unsigned short var_short;
					//Цикл преобразования
					for (int j = length - 1; j >= 0; j--)
					{
						var_short = temp_array[j];
						if (j - 1 >= 0)
							var_short += (unsigned char)(temp_array[j - 1]) << 8;
						var_short = var_short >> shift;
						temp_array[j] = var_short & 255;
					}
				}
				//Подсчитываем контрольную сумму
				unsigned int crc_1 = Proc_vosst_adapter::_CRC32(ks.Initial_value, ks.CRC_polynome, temp_array);
				//Читаем контрольную сумму из файла (создаем элемент)
				ElementPositionSet element;
				element.var_type = ElementPositionSet::UInt32;
				element.byte_position.clear();
				element.byte_position.push_back(ks.CRCBeginByte);
				element.bit_position.clear();
				element.bit_position.push_back(ks.CRCBeginBit);
				element.bit_count = 32;
				unsigned int crc_2 = 0;
				element.GetUInt32Value(text_stream, 0, crc_2);
				//Сравниваем полиномы и формируем сообщение
				if (crc_1 == crc_2)
					string_result += ks.name + "- контрольная сумма верна.\r\n";
				else
				{
					no_error = false;
					err_str += QString("%1 - ошибка контрольной суммы. Вычисленная 0x%2, из кадра 0x%3\r\n")
								.arg(ks.name).arg(crc_1, 4, 16, QChar('0')).arg(crc_2, 4, 16, QChar('0'));
				}

			}
		}

		if(inf_types & BM_INF)
		{
			foreach(const BM& bm, bm_list)
				string_result += GetBM(text_stream, bm);
		}

		if(inf_types & IS_NULL_INF)
		{
			foreach(const IsNull& isnull, isnull_list)
			{
				if (isnull.ArrayIsNull(text_stream))
					string_result += isnull.name + " - все биты равны нулю.\r\n";
				else
					err_str += isnull.name + " - есть ненулевые биты.\r\n";
			}
		}
	}
	//Возвращаем результат преобразования
	return no_error;
}

//Задание параметров, считанных из файла xml
void PictStruct::Set(const PictureType mode, QXmlStreamReader& xml_reader) 
{ //Структура xml с параметрами картинки
	//Переменная для хранения имени корневого тега
	e_type = mode;
	QString root_teg = xml_reader.name().toString();
	//Читаем в цикле содержимое
	while( !((root_teg == xml_reader.name())  && xml_reader.isEndElement()) )
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег длины строки картинки
			if (xml_reader.name() == STRING_LENGTH)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					string_length = 0;

					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						STRING_LENGTH + " должен содержать целое положительное число");
					continue;
				}
				else
					string_length = (unsigned short)integer;
			}
			//Если считали тег количества строк картинки
			else if (xml_reader.name() == STRING_COUNT)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					string_count = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						STRING_LENGTH + " должен содержать целое положительное число");
					continue;
				}
				else
					string_count = (unsigned short)integer;
			}
			//Если считали тег количества картинок в кадре
			else if (xml_reader.name() == KADR_COUNT)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					kadr_count = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						KADR_COUNT + " должен содержать целое положительное число");
					continue;
				}
				else
					kadr_count = (unsigned short)integer;
			}
			//Если считали тег количества зон в полосе
			else if (xml_reader.name() == ZONE_COUNT_NUMBER)
			{

				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					zone_count_number = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						ZONE_COUNT_NUMBER + " должен содержать целое положительное число");
					continue;
				}
				else
					zone_count_number = (unsigned short)integer;
			}
			//Максимальное количестов зон в полосе
			else if (xml_reader.name() == MAX_ZONE_NUMBER)
			{

				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					max_zone_number = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						MAX_ZONE_NUMBER + " должен содержать целое положительное число");
					continue;
				}
				else
					max_zone_number = (unsigned short)integer;
			}
			//Если считали тег количества строк в полосе
			else if (xml_reader.name() == STRING_STRIP_NUMBER)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					string_strip_number = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						STRING_STRIP_NUMBER + " должен содержать целое положительное число");
					continue;
				}
				else
					string_strip_number = (unsigned short)integer;
			}
			//Если считали тег количества строк картинки упаковываемых вместе
			else if (xml_reader.name() == KOEF_STRING_NUMBER)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					koef_string_number = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						KOEF_STRING_NUMBER + " должен содержать целое положительное число");
					continue;
				}
				else
					koef_string_number = (unsigned short)integer;
			}
			//Если считали тег отношения вертикали к горизонтали пикселя
			else if (xml_reader.name() == KOEF_H_TO_V_PIXEL)
			{
				float float_var = xml_reader.readElementText().toFloat();
				if (float_var < 0)
				{
					koef_v_to_h_pixel = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString("Тег") +
						KOEF_H_TO_V_PIXEL + " должен содержать целое положительное число");
					continue;
				}
				else
					koef_v_to_h_pixel = float_var;
			}
			//Если считали тег названия режима
			else if (xml_reader.name() == PICT_NAME)
			{
				QString string_val  = xml_reader.readElementText();
				if (string_val.isEmpty())
				{
					name = "";
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString("Тег") +
						PICT_NAME + " должен содержать строку");
					continue;
				}
				else
					name = string_val;
			}
			//Если считали тег с кириллическим названием режима
			else if (xml_reader.name() == PICT_CYR_NAME)
			{
				QString string_val = xml_reader.readElementText();
				if (string_val.isEmpty())
				{
					cyr_name = "";
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString("Тег") +
						PICT_CYR_NAME + " должен содержать строку");
					continue;
				}
				else
					cyr_name = string_val;
			}

		}
	}

	n_pix = string_count * string_length;
}


//Конструктор класса из файла xml
KadrStruct::KadrStruct(const QString& file_data) : flag_remove_PSP(false), //Имя файла с данными
	UPK{ new PictStruct }, SPK{ new PictStruct }, FKPCH{ new PictStruct }
{
	//Инициализируем переменные значениями по умолчанию
	string_length = 0;
	string_count = 0;
	string_param_video = 0;
	begin_param_video_character = 0;
	CRC_polynome = 0x4C11DB7;
	if(file_data.isEmpty())
		return;
	//Открываем файл с параметрами расположения информации в исходном кадре
	//Анализируем структуру файла
	QXmlStreamReader xml_reader;
	xml_reader.addData(file_data);
	//Читаем в цикле( содержимое
	while (!((xml_reader.name() == ROOT_KADR_TEG) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег расширения
			/*if (xml_reader.name() == EXTENSION_TEG)
			{
				extension = xml_reader.readElementText();
			}*/
			//Если считали тег длины строки исходного кадра
			if (xml_reader.name() == STRING_LENGTH_KADR_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					string_length = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + STRING_LENGTH_KADR_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					string_length = (unsigned short)integer;
			}
			//Если считали тег количества строк исходного кадра
			else if (xml_reader.name() == STRING_COUNT_KADR_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					string_count = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" +  QString( "Тег") + STRING_COUNT_KADR_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					string_count = (unsigned short)integer;
			}
			//Если считали тег флажка снятия ПСП
			else if (xml_reader.name() == PSP_REMOVE)
				flag_remove_PSP = (xml_reader.readElementText().toUpper() == "TRUE");
			
			//Если считали тег номера строки с ПСП
			else if (xml_reader.name() == PSP_STRING)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					PSP_string = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" +  QString( "Тег") + PSP_STRING + " должен содержать целое положительное число");
					continue;
				}
				else
					PSP_string = (unsigned short)integer;
			}
			//Если считали тег текстовой информации
			else if (xml_reader.name() == TEXT_INFO_KADR_TEG)
			{
				//Создаем набор параметров для нового текстового массива
				TextInfo temp_text_info(xml_reader);
				//Добавляем набор параметров в массив
				text_array_list.push_back(temp_text_info);
			}
			//Если считали тег видео информации
			else if (xml_reader.name() == VIDEO_INFO_KADR_TEG)
			{
				ReadVideoInfo(xml_reader);
			}
			//Если считали тег с параметрами картинки ШПК
			else if (xml_reader.name() == SPK_TEG)
			{
				SPK->Set(PictureType::SPK, xml_reader);
				name2mode[SPK->name] = SPK.get();
				cyrname2mode[SPK->cyr_name] = SPK.get();
				enum2mode[SPK->e_type] = SPK.get();
			}
			//Если считали тег с параметрами картинки УПК
			else if (xml_reader.name() == UPK_TEG)
			{
				UPK->Set(PictureType::UPK, xml_reader);
				name2mode[UPK->name] = UPK.get();
				cyrname2mode[UPK->cyr_name] = UPK.get();
				enum2mode[UPK->e_type] = UPK.get();
			}
			//Если считали тег с параметрами картинки ФКПЧ
			else if (xml_reader.name() == FKPCH_TEG)
			{
				FKPCH->Set(PictureType::FKPCH, xml_reader);
				name2mode[FKPCH->name] = FKPCH.get();
				cyrname2mode[FKPCH->cyr_name] = FKPCH.get();
				enum2mode[FKPCH->e_type] = FKPCH.get();
			}
		}
	}
}


//Процедура чтения видео информации (возвращает истину при отсутствии ошибок)
bool KadrStruct::ReadVideoInfo(QXmlStreamReader& xml_reader) 
{ //Структура xml с параметрами видео информации
	//Получаем имя тега элемента
	QString element_teg_name = ElementPositionSet::GetElementTegName();
	//Флажок чтения правильного корневого тега
	bool root_good = false;
	//Читаем в цикле содержимое
	while (!((xml_reader.name() == VIDEO_INFO_KADR_TEG) && xml_reader.isEndElement()) && !xml_reader.atEnd())
	{
		xml_reader.readNext();
		//Если считали открывающий тег
		if (xml_reader.isStartElement())
		{
			//Если считали тег номера строки с параметрами видеоинформации
			if (xml_reader.name() == PARAM_STRING_NUMBER_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					string_param_video = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						PARAM_STRING_NUMBER_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					string_param_video = (unsigned short)integer;
			}
			//Если считали тег номера номера первого символа строки с параметрами видеоинформации
			else if (xml_reader.name() == BEGIN_PARAM_CHAR_NUMBER_TEG)
			{
				int	integer = xml_reader.readElementText().toInt();
				if (integer < 0)
				{
					begin_param_video_character = 0;
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег") + 
						BEGIN_PARAM_CHAR_NUMBER_TEG + " должен содержать целое положительное число");
					continue;
				}
				else
					begin_param_video_character = (unsigned short)integer;
			}
			//Если считали тег элемента
			else if (xml_reader.name() == element_teg_name)
			{
				ElementPositionSet element_position_set;
				//Читаем дерево элементов
				bool result = element_position_set.SetElement(xml_reader);
				//Если элемент считан успешно, то запоминаем его
				if (result == true)
				{
					if (element_position_set.element_name == SPK_COMPRESSION)
						spk_compression = element_position_set;
					else if (element_position_set.element_name == SPK_SAMPLE)
						spk_sample = element_position_set;
					else if (element_position_set.element_name == SPK_MODE)
						spk_mode = element_position_set;
					else if (element_position_set.element_name == SPK_BORDER)
						spk_border = element_position_set;
					else if (element_position_set.element_name == UPK_FKPCH)
						upk_fkpch = element_position_set;
					else if (element_position_set.element_name == UPK_COMPRESSION)
						upk_compression = element_position_set;
					else if (element_position_set.element_name == UPK_SAMPLE)
						upk_sample = element_position_set;
					else if (element_position_set.element_name == UPK_MODE)
						upk_mode = element_position_set;
					else if (element_position_set.element_name == UPK_BORDER)
						upk_border = element_position_set;
					//Если имя ни с чем не совпадает, то сообщае об ошибке
					else
					{
						SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString( "Тег %1 имеет неправильное имя. %2")
							.arg(element_teg_name).arg(element_position_set.element_name));
					}
				}
			}
			//Если считали тег элемента с параметрами упаковки видеоинформации
			else if (xml_reader.name() == MODE_PARAMS)
			{
				VideoParams temp_video_params;
				//Читаем дерево элементов
				bool result = temp_video_params.ReadVideoParamsInfo(xml_reader);

				//Если элемент считан успешно, то заносим его в массив
				if (result == true)
					video_params_array.push_back(temp_video_params);
				else
				{
					//Вывод сообщения об ошибке
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString("Ошибка в содержании тега ") + MODE_PARAMS + ".");
					continue;
				}
			}
			//Если считали тег полинома контрольной суммы
			else if (xml_reader.name() == CRC_POLYNOME_HEX)
			{
				//Читаем содержимое элемента
				QString string = xml_reader.readElementText().trimmed();
				//Преобразуем содержимое элемента
				bool ok = false;
				unsigned int integer = string.toUInt(&ok, 16);
				if(!ok)
				{
					//Вывод сообщения об ошибке
					SRPCSignalClass::Instance().toLog("Ошибка в содержании файла xml.\n" + QString("Ошибка в содержании тега ") + 
						CRC_POLYNOME_HEX + " должен содержать целое положительное шестнадцатиричное число. ");
					continue;
				}
				CRC_polynome = integer;
			}
		}
		//Если считали закрывающий тег
		else
		{
			//Анализируем имя тега
			if (xml_reader.name() == VIDEO_INFO_KADR_TEG)
				root_good = false;
		}
	}
	return true;
}

//Процедура чтения из файла потока и снятия с него ПСП, возвращает истину, если операция выполнена успешно
bool KadrStruct::GetStreamWithoutPSP (	QString filename,
							QVector<quint8>& output_stream)	
{		//Поток с результатом чтения
	QFile file(filename);
	if(!file.open(QIODevice::ReadOnly))
	{
		//Выходим из процедуры
		return false;
	}

	//Временная переменная для получения результата
	bool result = true;
	//Создаем поток байт для текстовой информации
	//Определяем максимальное количество байт ПСП, которое можем считать из файла
	int max_byte_psp = string_length;
	if ((PSP_string + 1) * string_length > file.size())
	{
		max_byte_psp = ((int)file.size() - PSP_string * string_length);
		if (max_byte_psp < 0)
			max_byte_psp = 0;
		result = false;
	}
	//Создаем массив со строкой ПСП
	file.seek(PSP_string * string_length);
	QByteArray psp = file.read(string_length);


	//Читаем строки из файла и снимаем ПСП
	file.seek(0);
	while (!file.atEnd())
	{
		QByteArray bytes_array = file.read(string_length);

		//Снимаем ПСП только если установлен флажок
		if (flag_remove_PSP == true)
			for(int i = 0; i < bytes_array.size(); ++i)
			{
				quint8 val = bytes_array[i] ^ psp[i];
				output_stream.push_back(val);
			}
	}
		
	//Возвращаем результат преобразования
	return result;
}

//Процедура чтения массива из потока, возвращает истину, если массив успешно считан из потока
bool KadrStruct::GetStreamFromStream (const QVector<quint8>& input_stream,			//Поток из которого производится чтение
							unsigned short string_length,	//Длина строки
							unsigned short begin_string,	//Номер начальной строки
							unsigned short end_string,		//Номер конечной строки
							unsigned short begin_character,	//Начальный символ в строке
							unsigned short end_character,	//Конечный символ в строке
							QVector<quint8> &output_stream)	
{		//Поток с результатом чтения
	//Буффер для промежуточного чтения
	int buffer_length = end_character - begin_character + 1;
	//Читаем строки из файла
	for(int i = begin_string; i <= end_string; i++)
	{
		//Устанавливаем на нужную позицию в файле
		unsigned int start = i * string_length + begin_character;
		//Записываем строку в файл
		std::copy(input_stream.begin() + start, input_stream.begin() + start + buffer_length, 
					std::back_inserter(output_stream));
	}
	//Возвращаем положительный результат
	return true;
}


//Вспомогательная функция для получения 8 битового беззнакового целого, возвращает истину в случае успеха
bool KadrStruct::GetVideoParam(	ElementPositionSet element,	//Преобразуемый элемент
					int index,					//Индекс преобразуемого элемента
					const QVector<quint8>& stream,				//Массив байт, из которого читается элемент
					unsigned char &result) 
{	//Результат преобразования
	//Временные переменные для получения результата
	unsigned char byte;
	unsigned short uint16;
	short int16;
	unsigned int uint32;
	int int32;
	//Получеам значение в зависимости от типа элемента
	switch (element.var_type)
	{
		//Бит
	case ElementPositionSet::Bit:
		element.GetBitValue(stream, index, byte);
		result = byte;
		break;
		//Байт
	case ElementPositionSet::Byte:
		element.GetByteValue(stream, index, byte);
		result = byte;
		break;
		//Беззнаковое 16 битовое целое
	case ElementPositionSet::UInt16:
		element.GetUInt16Value(stream, index, uint16);
		result = (unsigned char) uint16;
		break;
		//16 битовое целое со знаком
	case ElementPositionSet::Int16:
		element.GetInt16Value(stream, index, int16);
		result = (unsigned char) int16;
		break;
		//Беззнаковое 32 битовое целое
	case ElementPositionSet::UInt32:
		element.GetUInt32Value(stream, index, uint32);
		result = (unsigned char) uint32;
		break;
		//32 битовое целое со знаком
	case ElementPositionSet::Int32:
		element.GetInt32Value(stream, index, int32);
		result = (unsigned char) int32;
		break;
		//Тип переменной неизвестен
	default:
		return false;
	}
	return true;
}

//Переопределение вспомогательной функции для получения массива 8 битовых беззнаковых целых, возвращает истину в случае успеха
bool KadrStruct::GetVideoParam(	ElementPositionSet element,	//Преобразуемый элемент
					const QVector<quint8>& stream,				//Массив байт, из которого читается элемент
					QVector<quint8> &result) //Результат преобразования
{	
	result.resize(element.byte_position.size());
	for (int i = 0; i < element.byte_position.size(); i++)
	{
		unsigned char byte = 0;
		if (GetVideoParam(element, i, stream, byte) == false)
			return false;
		result[i] = byte;
	}
	return true;
}

//Процедура анализа видеоинформации
bool KadrStruct::GetVideoAnalysis (const QVector<quint8>& cadr_stream,								//Поток байт из кадрового файла (без ПСП)
						QString &result,									//Строка с результатом анализа
						QString &error_message, QLinkedList<VideoCadrInfo*>& vci_vect) 
{							//Сообщение об ошибке
	//Сбрасываем сообщение об ошибке
	error_message = "";
	//Обнуляем строку с результатом анализа
	result = "Анализ видеоинформации в кадре.\r\n";
	//Создаем структуры с параметрами для восстановления
	ConversionData conversation_data_spk, conversation_data_upk;
	//Читаем параметры упаковки видеоинформации (93 строку)
	QVector<quint8>  param_stream;
 	if (GetStreamFromStream(cadr_stream, string_length, string_param_video, string_param_video, begin_param_video_character, string_length - 1, param_stream) == false) //Для упрощения читаем строку до конца
	{
		error_message = "Ошибка чтания из файла массива с параметрами видеоинформации";
		return false;
	}
	//Временная переменная для преобразования
	unsigned char byte;
	//Получаем параметры информации об упаковке ШПК
	//Переменные для преобразования
	unsigned char val_spk_mode = 0; //Режим ШПК
	bool val_spk_compression = false; //Флажок сжатия ШПК
	unsigned char val_spk_sample = 0; //Признак семплирования ШПК
	QVector<quint8> val_spk_border; //Массив левых границ
	//Получаем режим упаковки видеоинформации
	if (GetVideoParam(spk_mode, param_stream, val_spk_mode) == false)
	{
		error_message = "Ошибка чтения режима упаковки видеоинформации ШПК";
		return false;
	}
	result += QString("Режим (по ШПК) = %1.\r\n").arg(val_spk_mode);
	//Получаем признак сжатия
	if (GetVideoParam(spk_compression, param_stream, byte) == false)
	{
		error_message = "Ошибка чтения признака сжатия информации ШПК";
		return false;
	}
	result += QString("Признак сжатия ШПК = %1.\r\n").arg(byte);
	if (byte == 0)
		val_spk_compression = false;
	else
		val_spk_compression = true;
	//Получаем признак семплирования
	if (GetVideoParam(spk_sample, param_stream, val_spk_sample) == false)
	{
		error_message = "Ошибка чтения признака семплирования ШПК";
		return false;
	}
	result += QString("Признак семплирования ШПК = %1.\r\n").arg(val_spk_sample);
	//Получаем массив левых границ
	if (GetVideoParam(spk_border, param_stream, val_spk_border) == false)
	{
		error_message = "Ошибка чтения массива левых границ ШПК";
		return false;
	}
	result += "Массив левых границ ШПК: ";
	for (int i = 0; i < val_spk_border.size(); ++i)
		result += QString("%1 ").arg(val_spk_border[i]);
	result += "\r\n";
	//Получаем параметры информации об упаковке УПК
	//Переменные для преобразования
	unsigned char val_upk_mode = 0; //Режим УПК
	bool val_upk_compression = false; //Флажок сжатия УПК
	bool val_upk_fkpch = false; //Флажок режима ФКПЧ
	bool val_flag_fkpch_new = false;
	unsigned char val_upk_sample = 0; //Признак семплирования УПК
	QVector<quint8> val_upk_border; //Массив левых границ
	//Получаем режим упаковки видеоинформации
	if (GetVideoParam(upk_mode, param_stream, val_upk_mode) == false)
	{
		error_message = "Ошибка чтения режима упаковки видеоинформации УПК";
		return false;
	}
	result += QString("Режим (по УПК) = %1.\r\n").arg(val_upk_mode);
	//Получаем признак ФКПЧ
	if (GetVideoParam(upk_fkpch, param_stream, byte) == false)
	{
		error_message = "Ошибка чтения признака ФКПЧ";		
		return false;
	}
	result += QString("Признак ФКПЧ = %1.\r\n").arg(byte);
	if (byte == 0)
		val_flag_fkpch_new = false;
	else
		val_flag_fkpch_new = true;
	//Получаем признак сжатия
	if (GetVideoParam(upk_compression, param_stream, byte) == false)
	{
		error_message = "Ошибка чтения признака сжатия информации УПК";
		return false;
	}
	result += QString("Признак сжатия УПК = %1.\r\n").arg(byte);
	if (byte == 0)
		val_upk_compression = false;
	else
		val_upk_compression = true;
	//Получаем признак семплирования
	if (GetVideoParam(upk_sample, param_stream, val_upk_sample) == false)
	{
		error_message = "Ошибка чтения признака семплирования УПК";
		return false;
	}
	result += QString("Признак семплирования УПК = %1.\r\n").arg(val_upk_sample);
	//Получаем массив левых границ
	if (GetVideoParam(upk_border, param_stream, val_upk_border) == false)
	{
		error_message = "Ошибка чтения массива левых границ УПК";
		return false;
	}
	result += "Массив левых границ УПК: ";
	for (int i = 0; i < val_upk_border.size(); ++i)
		result += QString("%1 ").arg(val_upk_border[i]);
	result += "\r\n";
	//Закрываем поток с параметрами видеоинформации

	//По значению режима все соответствующие наборы параметров параметры
	QVector<VideoParams> tepm_video_params_array;
	for (int i = 0; i < video_params_array.size(); i++)
	{
		if (video_params_array[i].mode_value == val_spk_mode)
		{
			tepm_video_params_array.push_back(VideoParams());
			tepm_video_params_array[tepm_video_params_array.size() - 1] = video_params_array[i];
			tepm_video_params_array[tepm_video_params_array.size() - 1].picture_type = video_params_array[i].picture_type;
		}
	}
	//Если нет наборов параметров соответствующих значению режима, то сообщаем об ошибке
	if (tepm_video_params_array.size() == 0)
	{
		error_message = QString("Нет наборов параметров, соответствующих заданному режиму (%1)").arg(byte);
		return false;
	}

	//Флаг наличия ошибко контрольной суммы
	bool CRC_general_error = false;

	static const int empty_str = 31; //строк в заполнителе
	static const int upk_string_length = UPK->string_length; //длина полной строки УПК
	static const int fkpch_groups = 163; //число групп строк фкпч, укладываемых в УПК
	int first_string_cut;
	int second_string_cut;
	int third_string_cut;
	if (tepm_video_params_array[0].mode == ConversionData::A2)
	{
		first_string_cut = 1239;
		second_string_cut = 1239;
		third_string_cut = 1238;
	}
	else
	{
		first_string_cut = 930;
		second_string_cut = 930;
		third_string_cut = 928;
	}


	//В цикле производим анализ видеоинформации со всеми подходящими наборами параметров
	for (int i = 0; i < tepm_video_params_array.size(); i++)
	{
		//Формируем и заполняем структуры с данными для преобразования
		VideoCadrInfo* output = new VideoCadrInfo;
		//Если тип картинки ШПК
		if (tepm_video_params_array[i].picture_type == PictureType::SPK)
		{
			//Выводим заголовок о начале анализа картинки
			result += "Анализ ШПК.\r\n";
			//Число строк в кадре
			output->string_number = SPK->string_count;
			//Число отсчетов в строке кадра
			output->count_number = SPK->string_length;
			//Число строк в полосе
			output->string_strip_number = SPK->string_strip_number;
			//Число зон в полосе
			int zone_strip_number = SPK->string_length / SPK->zone_count_number + 1;
			if (zone_strip_number > SPK->max_zone_number)
				zone_strip_number = SPK->max_zone_number;
			output->zone_strip_number = zone_strip_number;
			//Число кадров (1 для ШПК или УПК 8 для ФКПЧ)
			output->kadr_number = SPK->kadr_count;
			//Число строк кадра обрабатываемых совместно
			output->koef_string_number = SPK->koef_string_number;
			//Массив левых границ
			output->array_left_border.resize(17);
			std::fill(output->array_left_border.begin(), output->array_left_border.end(), 0);
			for (int i = 0; ((i < 17) && (i < val_spk_border.size())); ++i)
				output->array_left_border[i] = val_spk_border[i];

			//Фоновый цвет
			output->background = 0xffff;
		}
		//Если тип картинки УПК или ФКПЧ
		else
		{
			//Определяем состояние флажка ФКПЧ
			if (val_upk_fkpch == false)
			{
				//Выводим заголовок о начале анализа картинки
				result += "Анализ УПК.\r\n";
				//Число строк в кадре
				output->string_number = UPK->string_count;
				//Число отсчетов в строке кадра
				output->count_number = UPK->string_length;
				//Число строк в полосе
				output->string_strip_number = UPK->string_strip_number;
				//Число зон в полосе
				int zone_strip_number = UPK->string_length / UPK->zone_count_number + 1;
				if (zone_strip_number > UPK->max_zone_number)
					zone_strip_number = UPK->max_zone_number;
				output->zone_strip_number = zone_strip_number;
				//Число кадров (1 для ШПК или УПК 8 для ФКПЧ)
				output->kadr_number = UPK->kadr_count;
				//Число строк кадра обрабатываемых совместно
				output->koef_string_number = UPK->koef_string_number;
				//Массив левых границ
				output->array_left_border.resize(17);
				std::fill(output->array_left_border.begin(), output->array_left_border.end(), 0);
				for (int i = 0; ((i < 17) && (i < val_upk_border.size())); ++i)
					output->array_left_border[i] = val_upk_border[i];
				//Фоновый цвет
				output->background = 0xffff;
			}
			else
			{
				//Выводим заголовок о начале анализа картинки
				result += "Анализ ФКПЧ.\r\n";
				//Число строк в кадре
				output->string_number = FKPCH->string_count;
				//Число отсчетов в строке кадра
				output->count_number = FKPCH->string_length;
				//Число строк в полосе
				output->string_strip_number = FKPCH->string_strip_number;
				//Число зон в полосе
				int zone_strip_number = FKPCH->string_length / FKPCH->zone_count_number + 1;
				if (zone_strip_number > FKPCH->max_zone_number)
					zone_strip_number = FKPCH->max_zone_number;
				output->zone_strip_number = zone_strip_number;
				//Число кадров (1 для ШПК или УПК 8 для ФКПЧ)
				output->kadr_number = FKPCH->kadr_count;
				//Число строк кадра обрабатываемых совместно
				output->koef_string_number = FKPCH->koef_string_number;
				//Массив левых границ
				output->array_left_border.resize(17);
				std::fill(output->array_left_border.begin(), output->array_left_border.end(), 0);
				for (int i = 0; ((i < 17) && (i < val_upk_border.size())); ++i)
					output->array_left_border[i] = val_upk_border[i];
				//Фоновый цвет
				output->background = 0xffff;
			}
		}
		//Задаем параметры исходного кадра
		ConversionData input_data_IK15;
		//Задаем режим упаковки
		input_data_IK15.mode = tepm_video_params_array[i].mode;
		//Количество байт в строке исходного кадра
		input_data_IK15.string_length = this->string_length;
		//Полином контрольной суммы
		input_data_IK15.CRC_polynome = this->CRC_polynome;
		//Массив с необработанной информацией
		//input_data_IK15.input_cadr.resize(this->string_count*this->string_length);

		//Если тип картинки ШПК
		if (tepm_video_params_array[i].picture_type == PictureType::SPK)
		{
			//Задаем признак ФКПЧ
			input_data_IK15.flag_FKPCH = false; //Для ШПК этот признак должен быть ложь
			//Задаем признак сжатия
			input_data_IK15.compression = val_spk_compression;
			//Задаем признак семплирования
			input_data_IK15.sample = val_spk_sample;
			//Количество байт занимаемых строкой (3 для ФКПЧ) в исходном кадре
			input_data_IK15.byte_for_output_string = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).length_compression_string;
			//Начальная строка в исходном кадре
			input_data_IK15.begin_string = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).begin_string_video;
			//Конечная строка в исходном кадре
			input_data_IK15.end_string = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).end_string_video;
			//Начальный байт в исходном кадре
			input_data_IK15.begin_count = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).begin_video_character;
			//Конечный байт в исходном кадре
			input_data_IK15.end_count = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).end_video_character;
		}
		//Если тип картинки УПК или ФКПЧ
		else
		{
			//Задаем признак ФКПЧ
			input_data_IK15.flag_FKPCH = false; // фкпч распаковываем как УПК обычный а потом распиливаем
			//Задаем признак сжатия
			input_data_IK15.compression = val_upk_compression;
			//Задаем признак семплирования
			input_data_IK15.sample = val_upk_sample;
			//Определяем состояние флажка ФКПЧ
			if (input_data_IK15.flag_FKPCH == false)
			{
				//Количество байт занимаемых строкой (3 для ФКПЧ) в исходном кадре
				input_data_IK15.byte_for_output_string = tepm_video_params_array.at(i).param_depend_from_FKPCH[0].length_compression_string;
				//Начальная строка в исходном кадре
				input_data_IK15.begin_string = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).begin_string_video;
				//Конечная строка в исходном кадре
				input_data_IK15.end_string = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).end_string_video;
				//Начальный байт в исходном кадре
				input_data_IK15.begin_count = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).begin_video_character;
				//Конечный байт в исходном кадре
				input_data_IK15.end_count = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(0).end_video_character;
			}
			else
			{
				//Количество байт занимаемых строкой (3 для ФКПЧ) в исходном кадре
				input_data_IK15.byte_for_output_string = tepm_video_params_array.at(i).param_depend_from_FKPCH[1].length_compression_string;
				//Начальная строка в исходном кадре
				input_data_IK15.begin_string = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(1).begin_string_video;
				//Конечная строка в исходном кадре
				input_data_IK15.end_string = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(1).end_string_video;
				//Начальный байт в исходном кадре
				input_data_IK15.begin_count = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(1).begin_video_character;
				//Конечный байт в исходном кадре
				input_data_IK15.end_count = tepm_video_params_array.at(i).param_depend_from_FKPCH.at(1).end_video_character;
			}
		}
		//В цикле читаем строки из потока

		for (unsigned short j = 0; j < this->string_count; j++)
		{
			unsigned int start = j * this->string_length;

			if (cadr_stream.size() < int(start + this->string_length))
			{
				error_message = "Ошибка чтения из кадрового файла";
				return false;
			}
			std::copy(cadr_stream.begin() + start, cadr_stream.begin() + start + this->string_length, std::back_inserter(input_data_IK15.input_cadr));
		}

		if (input_data_IK15.mode == ConversionData::A1)
			output->conversion_mode = "А1";

		if (input_data_IK15.mode == ConversionData::A2)
			output->conversion_mode = "А2";

		if (input_data_IK15.mode == ConversionData::A4)
			output->conversion_mode = "А4";

		output->compression = input_data_IK15.compression;


		//Преобразуем видеоинформацию
		Proc_vosst_adapter::Proc_vosst_procedure(input_data_IK15, output);
		//Анализируем массив ошибок контрольной суммы, выводим информацию
		bool CRC_error = false;
		QString CRC_string_number_error = "";
		for (int j = 0; j < output->array_CRC_error.size(); j++)
		{
			if (output->array_CRC_error[j])
			{
				CRC_error = true;
				for (int k = 0; k < output->koef_string_number; k++)
				{
					CRC_string_number_error += " " + QString::number(output->koef_string_number*j + k);
				}
			}
		}

		output->sub_frames.clear();
		output->sub_frames.resize(8);
		QString type;
		if (tepm_video_params_array[i].picture_type == PictureType::SPK)
		{
			type = PICT_TYPE_SPK;
			output->sub_frames[0].resize(output->array_video.size());
			std::copy(output->array_video.begin(), output->array_video.end(), output->sub_frames[0].begin());
		}
		else
		{

			if (!val_flag_fkpch_new)
			{
				int aa_shift = fkpch_groups*upk_string_length;
				int aa_count_et = 500;//first_string_cut + 2 * second_third_srting_cut;
				int aa_count = std::count(output->array_video.begin() + aa_shift, output->array_video.begin() + aa_shift + aa_count_et, 0xAA);
				if (aa_count == aa_count_et)
					val_upk_fkpch = true;
			}
			else
				val_upk_fkpch = true;
			if (val_upk_fkpch)
			{
				type = PICT_TYPE_FKPCH;

				//Выводим заголовок о начале анализа картинки
				result += "Анализ ФКПЧ.\r\n";
				//Число строк в кадре
				output->string_number = FKPCH->string_count;
				//Число отсчетов в строке кадра
				output->count_number = FKPCH->string_length;
				//Число строк в полосе
				output->string_strip_number = FKPCH->string_strip_number;
				//Число зон в полосе
				int zone_strip_number = FKPCH->string_length / FKPCH->zone_count_number + 1;
				if (zone_strip_number > FKPCH->max_zone_number)
					zone_strip_number = FKPCH->max_zone_number;
				output->zone_strip_number = zone_strip_number;
				//Число кадров (1 для ШПК или УПК 8 для ФКПЧ)
				output->kadr_number = FKPCH->kadr_count;
				//Число строк кадра обрабатываемых совместно
				output->koef_string_number = FKPCH->koef_string_number;

				QVector<unsigned short> tmp_frame;
				tmp_frame.resize(output->count_number * output->string_number*8);
				for (int i = 0; i < output->kadr_number; i++)
				{
					output->sub_frames[i].resize(output->count_number * output->string_number);
					for (int j = 0; j < fkpch_groups; j++)
					{
						int shift = i * (fkpch_groups + empty_str) * upk_string_length + j * upk_string_length;
						std::copy(output->array_video.begin() + shift, output->array_video.begin() + shift + first_string_cut, output->sub_frames[i].begin() + j * 3 * output->count_number);
						shift += first_string_cut;
						std::copy(output->array_video.begin() + shift, output->array_video.begin() + shift + second_string_cut, output->sub_frames[i].begin() + (j * 3 + 1)* output->count_number);
						shift += second_string_cut;
						std::copy(output->array_video.begin() + shift, output->array_video.begin() + shift + third_string_cut, output->sub_frames[i].begin() + (j * 3 + 2)* output->count_number);
					}

					std::copy(output->sub_frames[i].begin(), output->sub_frames[i].end(), tmp_frame.begin() + i * output->count_number * output->string_number);
				}
				output->array_video.swap(tmp_frame);
			}
			else
			{
				type = PICT_TYPE_UPK;
				output->sub_frames[0].resize(output->array_video.size());
				std::copy(output->array_video.begin(), output->array_video.end(), output->sub_frames[0].begin());
			}
		}

		//Create mask
		output->mask.resize(output->string_number * output->count_number);
		std::fill(output->mask.begin(), output->mask.end(), 1);

		if (val_upk_fkpch && (tepm_video_params_array[i].picture_type == PictureType::UPK))
		{

			for (int j = 0; j < fkpch_groups; j++)
			{
				int shift = (j * 3 ) * output->count_number;
				std::fill_n(output->mask.begin() + shift, first_string_cut, 0);
				shift += output->count_number;
				std::fill_n(output->mask.begin() + shift, second_string_cut, 0);
				shift += output->count_number;
				std::fill_n(output->mask.begin() + shift, third_string_cut, 0);
			}

		}
		else
		{
			int cur_str = 0;
			for (int l = 0; l < output->border_array.size(); ++l)
			{
				Border border = output->border_array[l];
				for (unsigned int j = 0; j < output->string_strip_number; ++j, ++cur_str)
				{
					int start = cur_str * output->count_number;
					if (start >= output->mask.size())
						break;

					int  m_str_count = border.right_border - border.left_border;

					quint32 tmp_val = start + border.left_border + m_str_count;
					if (tmp_val > output->mask.size())
						m_str_count = output->
						mask.size() - start - border.left_border;

					std::fill_n(output->mask.begin() + start + border.left_border, m_str_count, 0);
				}
			}
			//Окончание кадра соотвествует 0xFF 0xFF
			/*for(int i = 0; i < output->array_video.size(); ++i)
			{
			if(output->array_video[i] != 0xffff)
			output->mask[i] = 1;
			}*/
			quint32 frame_stop_byte = output->array_video.size();
			frame_stop_byte = output->array_video.count() - 1;
			for (; frame_stop_byte > 0; --frame_stop_byte)
			{
				if (output->array_video[frame_stop_byte] != 0xffff)
				{
					quint16 tmp = output->array_video[i];
					break;
				}
			}

			if (frame_stop_byte > output->count_number)
			{
				int need_words_close = frame_stop_byte % output->count_number;//маскируем последнюю строку после получения символа окончания кадра
				frame_stop_byte -= need_words_close;
			}
			std::fill(output->mask.begin() + frame_stop_byte, output->mask.end(), 1);//маскируем байты после окончания кадра
		}
		output->type = type;
		vci_vect.push_back(output);

		//Если есть ошибки
		if (CRC_error == true)
		{
			error_message += "Обнаружены ошибки контрольной суммы в строках:" + CRC_string_number_error + ".\r\n";
			CRC_general_error = true;
		}
		else
			error_message += "Ошибок упаковки кадра не обнаружено.\r\n";
	}
	//Завершаем анализ и возвращаем результат анализа контрольных сумм и сравнения картинок (при других ошибках уже должен был произойти выход с отрицательным результатом)
	if (CRC_general_error == true)
	{
		//error_message = "Есть ошибки подсчета контрольных сумм видеоинформации";
		return false;
	}
	else
		return true;
}

//Процедура получения результата анализа, возвращает код ошибки (0 при отсутствии ошибок)
bool KadrStruct::GetAnalysisResult(const QByteArray& ba,								//Имя кадрового файла
	QString &result,									//Строка с результатом анализа
	QString &error_message,
	int inf_types,
	int ti_types)
{
	try
	{
		//Сообщение об ошибке
		//Очищаем строки с результатом анализа и сообщением об ошибке
		result = "";
		error_message = "";
		//Переменная для получения общей информации об ошибках
		bool res = true;
		//Получаем поток со снятым ПСП
		QVector<quint8> stream_without_psp;
		if (ba.size() < string_length * string_count)
		{
			result = QString("Ошибка обработки текстовой информации размер кадра(%1 байт) меньше допустимого(%2 байт)").arg(ba.size()).arg(string_length * string_count);
			error_message = result + ".\r\n";
			return false;
		}
		if (GetStreamWithoutPSP(ba, stream_without_psp) == false)
		{
			result = "Ошибка чтения из файла (снятия ПСП)\r\n";
			error_message = "Ошибка чтения из файла (снятия ПСП) ";
			return false;
		}

		if (inf_types & TEXT_INF)
		{
			//В цикле производим анализ массивов текстовой информации
			for (int i = 0; i < text_array_list.size(); i++)
			{
				//Создаем поток байт для текстовой информации
				QVector<quint8> text_stream;
				const TextInfo& ti = text_array_list.at(i);
				if (GetStreamFromStream(stream_without_psp, string_length,
					ti.begin_string_text, ti.end_string_text,
					ti.begin_text_character, ti.end_text_character, text_stream) == false)
				{
					result = QString("Ошибка чтения из файла массива текстовой инфомации № %1.\r\n").arg(i);
					error_message = QString("Ошибка чтения из файла массива текстовой инфомации № %1").arg(i);
					return false;
				}
				//Производим анализ массива текстовой информации
				QString text_result = "", err_str = "";
				if (ti.GetAnalysisResult(text_stream, text_result, err_str, static_cast<TextInfo::INF_TYPES>(ti_types)) == false)
				{
					res = false;
					error_message += err_str;
				}
				result += text_result;
			}
		}
		if (inf_types & VIDEO_INF)
		{
			//Анализируем видеоинформацию
			if (video_params_array.size() > 0)
			{
				QString string;
				QString temp_error_message;
				bool video_res = GetVideoAnalysis(stream_without_psp, string, temp_error_message, vci_vect);
				result += string;
				if (video_res)
					result += "Нет ошибок в видеоинформации.\r\n";
				else
				{
					error_message += temp_error_message;
					result += "Есть ошибки в видеоинформации.\r\n";
					video_res = false;
				}
				res &= video_res;
			}
		}
		/*if (res)
			result += "Кадр верен.\r\n";
			else
			result += "Кадр содержит ошибки.\r\n";*/

		//Возвращаем результат преобразования
		return res;
	}
	catch (const std::exception& e)
	{
		result += "Отладочная информация : исключение в KadrStruct::GetAnalysisResult" + QString(e.what());
	}
	catch (...)
	{
		result += "Отладочная информация: неизвестное исключение в KadrStruct::GetAnalysisResult";
	}
	return false;
}


QDataStream &operator >>(QDataStream &st, ZagR1sStruct &a)
{
	st.readRawData(reinterpret_cast<char*>(&a), sizeof(ZagR1sStruct));
	return st;
}

//Процедура анализа массива байтов Р1
QVector<BitStruct> KadrStruct::AnalizBytesR1(QVector<quint8> KCR1s, quint16 Notm,
	QVector<QPair<quint16, quint16>>& XYPairVector)
{
	QBitArray R1Bits(KCR1s.count() * 8);	// вектор R1 в виде битов
	for (int i = 0; i < KCR1s.count(); ++i)
		for (int b = 0; b < 8; b++)
			R1Bits.setBit(i * 8 + b, KCR1s.at(i) & (1 << (7 - b)));

	QVector<BitStruct> R1PointVector;
	//QVector<QPair<int, int>> XYPairVector;
	bool test = false;
	QVector<BitStruct> NKValue;
	BitStruct R1Struct_temp;
	QByteArray R1Bytes;
	R1Bytes.resize((1 + (Notm / 2)) * 13);
	R1Bytes.fill(0);

	for (int i = 0; i < ((Notm / 2) + 1); ++i)
	{
		QByteArray bytes;
		bytes.resize(4);
		bytes.fill(0);
		for (int b = 0; b < 32; ++b)
		{
			bytes[b / 8] = (bytes.at(b / 8) | ((R1Bits[i * 32 + b] ? 1 : 0) << (7 - (b % 8))));
		}
		R1Bytes[i * 4] = bytes[3];
		R1Bytes[1 + i * 4] = bytes[2];
		R1Bytes[2 + i * 4] = bytes[1];
		R1Bytes[3 + i * 4] = bytes[0];
	}

	for (int i = 0; i < Notm; ++i) // цикл по точкам
	{
		BitStruct R1Struct;
		QByteArray bytes;
		bytes.resize(13);
		bytes.fill(0);
		
		if (i % 2 == 0)
		{
			for (int b = 0; b < 7; ++b)
			{
				bytes[b] = R1Bytes[i / 2 * 13 + b];
			}
			/*for (int b = 0; b < 56; ++b)
			{
				bytes[b / 8] = (bytes.at(b / 8) | ((R1Bits[i * 52 + b] ? 1 : 0) << (7 - (b % 8))));
			}*/
			//1 версия
			/*R1Struct.Yn = static_cast<unsigned char>(bytes[0]) << 3 | static_cast<unsigned char>(bytes[1]) >> 5;
			R1Struct.Xn = static_cast<unsigned char>(bytes[1]) << 8 | static_cast<unsigned char>(bytes[2]);
			R1Struct.An = static_cast<unsigned char>(bytes[3]) << 2 | static_cast<unsigned char>(bytes[4]) >> 6;
			R1Struct.Afn = static_cast<unsigned char>(bytes[4]) << 8 | static_cast<unsigned char>(bytes[5]);
			R1Struct.s_2 = static_cast<unsigned char>(bytes[6]) >> 7;
			R1Struct.n_2 = static_cast<unsigned char>(bytes[6]) >> 4;
			R1Struct_temp.s_2 = static_cast<unsigned char>(bytes[6]) >> 3;
			R1Struct_temp.n_2 = static_cast<unsigned char>(bytes[6]); */



			//2 версия
			R1Struct.Yn = static_cast<unsigned char>(bytes[1]) << 8 | static_cast<unsigned char>(bytes[0]);
			R1Struct.Xn = static_cast<unsigned char>(bytes[2]) << 5 | static_cast<unsigned char>(bytes[1]) >> 3;
			R1Struct.An = static_cast<unsigned char>(bytes[4]) << 8 | static_cast<unsigned char>(bytes[3]);
			R1Struct.Afn = static_cast<unsigned char>(bytes[5]) << 6 | static_cast<unsigned char>(bytes[4] >> 2);
			R1Struct.s_2 = static_cast<unsigned char>(bytes[6]);
			R1Struct.n_2 = static_cast<unsigned char>(bytes[6]) >> 1;
			R1Struct_temp.s_2 = static_cast<unsigned char>(bytes[6]) >> 4;
			R1Struct_temp.n_2 = static_cast<unsigned char>(bytes[6]) >> 5;

			//3 версия
			/*R1Struct.Yn = static_cast<unsigned char>(bytes[3]) << 3 | static_cast<unsigned char>(bytes[2]) >> 5;
			R1Struct.Xn = static_cast<unsigned char>(bytes[1]) << 8 | static_cast<unsigned char>(bytes[1]);
			R1Struct.An = static_cast<unsigned char>(bytes[0]) << 2 | static_cast<unsigned char>(bytes[6]) >> 6;
			R1Struct.Afn = static_cast<unsigned char>(bytes[6]) << 8 | static_cast<unsigned char>(bytes[5]);
			R1Struct.s_2 = static_cast<unsigned char>(bytes[4]) >> 7;
			R1Struct.n_2 = static_cast<unsigned char>(bytes[4]) >> 4;
			R1Struct_temp.s_2 = static_cast<unsigned char>(bytes[4]) >> 3;
			R1Struct_temp.n_2 = static_cast<unsigned char>(bytes[4]);*/
		
		}
		else
		{
			for (int b = 0; b < 6; ++b)
			{
				bytes[b] = R1Bytes[(i + 1) / 2 * 13 - 6 + b];
			}
			/*for (int b = 0; b < 48; ++b)
			{
				bytes[b / 8] = (bytes.at(b / 8) | ((R1Bits[i * 52 + 4 + b] ? 1 : 0) << (7 - (b % 8))));
			}*/
			/*R1Struct.s_2 = static_cast<unsigned char>(bytes[0]) >> 7;
			R1Struct.n_2 = static_cast<unsigned char>(bytes[0]) >> 4;
			R1Struct.Yn = static_cast<unsigned char>(bytes[0]) << 7 | static_cast<unsigned char>(bytes[1]) >> 1;
			R1Struct.Xn = static_cast<unsigned char>(bytes[1]) << 12 | static_cast<unsigned char>(bytes[2]) << 4 | static_cast<unsigned char>(bytes[3]) >> 4;
			R1Struct.An = static_cast<unsigned char>(bytes[3]) << 6 | static_cast<unsigned char>(bytes[4]) >> 2;
			R1Struct.Afn = static_cast<unsigned char>(bytes[4]) << 12 | static_cast<unsigned char>(bytes[5]) << 4 | static_cast<unsigned char>(bytes[6]) >> 4;*/


			// 1 версия
			/*R1Struct.s_2 = R1Struct_temp.s_2;
			R1Struct.n_2 = R1Struct_temp.n_2;
			R1Struct.Yn = static_cast<unsigned char>(bytes[0]) << 3 | static_cast<unsigned char>(bytes[1] >> 5);
			R1Struct.Xn = static_cast<unsigned char>(bytes[1]) << 8 | static_cast<unsigned char>(bytes[2]);
			R1Struct.An = static_cast<unsigned char>(bytes[3]) << 2 | static_cast<unsigned char>(bytes[4]) >> 6;
			R1Struct.Afn = static_cast<unsigned char>(bytes[4]) << 8 | static_cast<unsigned char>(bytes[5]);*/

			//2 версия
			R1Struct.s_2 = R1Struct_temp.s_2;
			R1Struct.n_2 = R1Struct_temp.n_2;
			R1Struct.Yn = static_cast<unsigned char>(bytes[1]) << 8 | static_cast<unsigned char>(bytes[0]);
			R1Struct.Xn = static_cast<unsigned char>(bytes[2]) << 5 | static_cast<unsigned char>(bytes[1]) >> 3;
			R1Struct.An = static_cast<unsigned char>(bytes[4]) << 8 | static_cast<unsigned char>(bytes[3]);
			R1Struct.Afn = static_cast<unsigned char>(bytes[5]) << 6 | static_cast<unsigned char>(bytes[4]) >> 2;

			//3 версия
			/*R1Struct.s_2 = R1Struct_temp.s_2;
			R1Struct.n_2 = R1Struct_temp.n_2;
			R1Struct.Yn = static_cast<unsigned char>(bytes[0]) << 3 | static_cast<unsigned char>(bytes[1] >> 5);
			R1Struct.Xn = static_cast<unsigned char>(bytes[1]) << 8 | static_cast<unsigned char>(bytes[2]);
			R1Struct.An = static_cast<unsigned char>(bytes[3]) << 2 | static_cast<unsigned char>(bytes[4]) >> 6;
			R1Struct.Afn = static_cast<unsigned char>(bytes[4]) << 8 | static_cast<unsigned char>(bytes[5]);*/

		}

		R1PointVector.push_back(R1Struct);
		XYPairVector.push_back(qMakePair(R1Struct.Xn, R1Struct.Yn));
		if (R1Struct.n_2)
			NKValue.push_back(R1Struct);


		/*R1Struct.kn = static_cast<unsigned char>(bytes[5]) >> 5;
		R1Struct.an = static_cast<unsigned char>(bytes[3]) << 8 | static_cast<unsigned char>(bytes[4]);
		R1Struct.yn = static_cast<unsigned char>(bytes[1]) << 8 | static_cast<unsigned char>(bytes[2]);
		R1Struct.xn = static_cast<unsigned char>(bytes[0]) << 5 | static_cast<unsigned char>(bytes[1]) >> 3;
		R1PointVector.push_back(R1Struct);
		XYPairVector.push_back(qMakePair(R1Struct.xn, R1Struct.yn));
		if (R1Struct.kn)
			NKValue.push_back(R1Struct);*/
	}
	return R1PointVector;
}

//Процедура получения результата анализа, возвращает код ошибки (0 при отсутствии ошибок)
bool KadrStruct::GetAnalysisResultR1(const QByteArray& ba,								//Имя кадрового файла
	QString &result,									//Строка с результатом анализа
	QString &error_message,
	int inf_types,
	int ti_types, QString REZHIM,
	QVector<BitStruct>& R1PointVector,
	QVector<QPair<quint16, quint16>>& XYPairVector)
{
	try
	{
		//Сообщение об ошибке
		//Очищаем строки с результатом анализа и сообщением об ошибке
		result = "";
		error_message = "";
		//Переменная для получения общей информации об ошибках
		bool res = true;
		//Получаем поток со снятым ПСП
		QVector<quint8> stream_without_psp;
		if (ba.size() < string_length * string_count)
		{
			result = QString("Ошибка обработки текстовой информации размер кадра(%1 байт) меньше допустимого(%2 байт)").arg(ba.size()).arg(string_length * string_count);
			error_message = result + ".\r\n";
			return false;
		}
		if (GetStreamWithoutPSP(ba, stream_without_psp) == false)
		{
			result = "Ошибка чтения из файла (снятия ПСП)\r\n";
			error_message = "Ошибка чтения из файла (снятия ПСП) ";
			return false;
		}

		if (inf_types & TEXT_INF)
		{
			//В цикле производим анализ массивов текстовой информации
			for (int i = 0; i < 1; i++)	// Нужен только нулевой
			{
				//Создаем поток байт для текстовой информации
				QVector<quint8> text_stream;
				const TextInfo& ti = text_array_list.at(i);
				if (GetStreamFromStream(stream_without_psp, string_length,
					ti.begin_string_text, ti.end_string_text,
					ti.begin_text_character, ti.end_text_character, text_stream) == false)
				{
					result = QString("Ошибка чтения из файла массива текстовой инфомации № %1.\r\n").arg(i);
					error_message = QString("Ошибка чтения из файла массива текстовой инфомации № %1").arg(i);
					return false;
				}
				/*QString text_result = "", err_str = "";
				if (ti.GetAnalysisResult(text_stream, text_result, err_str, static_cast<TextInfo::INF_TYPES>(ti_types)) == false)
				{
				res = false;
				error_message += err_str;
				}
				result += text_result;*/


				//Производим анализ массива текстовой информации
				//QVariant ZagR1s = ti.GetElementVal(text_stream, "ZagR1s"); //2-раза 0x01006645, 1 раз-0x00014566
				
				QVector<quint8> KCR1s;
				if (REZHIM == "SPK")
				{
					KCR1s = ti.GetKSStream(text_stream, "КС R1s");
					if (KCR1s.count() == 0)
					{
						result = QString("Ошибка чтения поля КС R1s.\r\n").arg(i);
						error_message = QString("Ошибка чтения поля КС R1s.").arg(i);
						return false;
					}
				}
				if (REZHIM == "UPK" || REZHIM == "FKPCH")
				{
					KCR1s = ti.GetKSStream(text_stream, "КС R1u");
					if (KCR1s.count() == 0)
					{
						result = QString("Ошибка чтения поля КС R1u.\r\n").arg(i);
						error_message = QString("Ошибка чтения поля КС R1u.").arg(i);
						return false;
					}
				}
				for (int j = 0; j < KCR1s.count(); j += 4) // развернул инты
				{
					std::swap(KCR1s[j], KCR1s[j + 2]);
					std::swap(KCR1s[j + 1], KCR1s[j + 3]);
				}
				quint16 pr_s = 0;
				quint16 Notm = 0;
				quint8 pr_u = 0;
				quint8 pr_f = 0;
				if (REZHIM == "SPK")
				{
					QBitArray ZagR1s_bits(4 * 8);	// 4 байта шапки ZagR1s в виде бит
					for (int j = 64, k = 0; j < 68; ++j, ++k)	// тут живёт шапка ZagR1s. Первый 64 байта не интересуют
					for (int b = 0; b < 8; b++)
						ZagR1s_bits.setBit(k * 8 + b, KCR1s.at(j) & (1 << (7 - b)));

					QByteArray bytes;
					bytes.resize(4);
					bytes.fill(0);
					for (int b = 0; b < 32; ++b)	//  4 байта шапки ZagR1s обратно в байты. Для проверки такого подхода
						bytes[b / 8] = (bytes.at(b / 8) | ((ZagR1s_bits[b] ? 1 : 0) << (7 - (b % 8))));

					pr_s = static_cast<unsigned char>(bytes[0]) << 8 | static_cast<unsigned char>(bytes[1]);
					Notm = static_cast<unsigned char>(bytes[2]) << 8 | static_cast<unsigned char>(bytes[3]);

					for (int j = 0; j < 68; ++j)	//выкинул шапку ZagR1s из вектора
						KCR1s.pop_front();
				}
				if (REZHIM == "UPK" || REZHIM == "FKPCH")
				{
					pr_u = static_cast<unsigned char>(KCR1s[0]);
					pr_f = static_cast<unsigned char>(KCR1s[1]);
					Notm = static_cast<unsigned char>(KCR1s[10]) << 8 | static_cast<unsigned char>(KCR1s[11]);
					for (int j = 0; j < 12; ++j)	//выкинул шапку ZagR1s из вектора
						KCR1s.pop_front();
				}

				if (REZHIM == "SPK" && pr_s != 1)
				{
					result = QString("Признак работы не ШПК.\r\n").arg(i);
					error_message = QString("Признак работы не ШПК.").arg(i);
					return false;
				}

				if (REZHIM == "UPK" && pr_u != 4 && pr_f != 0)
				{
					result = QString("Признак работы не УПК.\r\n");
					error_message = QString("Признак работы не УПК");
					return false;
				}

				if (REZHIM == "FKPCH" && pr_u != 5 && pr_f != 1)
				{
					result = QString("Признак работы не ФКПЧ.\r\n");
					error_message = QString("Признак работы не ФКПЧ.");
					return false;
				}

				if (REZHIM == "SPK" || REZHIM == "UPK")
					R1PointVector = AnalizBytesR1(KCR1s, Notm, XYPairVector);
				
				if (REZHIM == "FKPCH")
				{
					int countBytesFKPCH = 12192; // Количество байт в каждой пачке ФКПЧ. 2268 точек(по 43 бита) + 12 лишних бит
					R1PointVector = AnalizBytesR1(KCR1s, Notm, XYPairVector);
					for (int j = 0; j < countBytesFKPCH /*Notm*/; ++j)	//выкинул 1-ую пачку ФКПЧ из вектора
					{
						if (KCR1s.size() == 0)
						{
							result = QString("Кадр неожиданно закончился в 1-ой части.\r\n");
							error_message = QString("Кадр неожиданно закончился в 1-ой части.");
							return false;
						}
						KCR1s.pop_front();
					}
					for (int k = 0; k < 7; ++k)	//Оставшиеся 7 пачек
					{
						auto pr_u_tmp = static_cast<unsigned char>(KCR1s[0]);
						auto pr_f_tmp = static_cast<unsigned char>(KCR1s[1]);
						if (REZHIM == "FKPCH" && pr_u_tmp != 5 && pr_f_tmp != 1)
						{
							result = QString("В %1-ой части кадра признак работы не ФКПЧ.\r\n").arg(k + 2);
							error_message = QString("В %1-ой части кадра признак работы не ФКПЧ.").arg(k + 2);
							return false;
						}
						Notm = static_cast<unsigned char>(KCR1s[10]) << 8 | static_cast<unsigned char>(KCR1s[11]);
						for (int j = 0; j < 12; ++j)	//выкинул шапку ZagR1s из пачки
						{
							if (KCR1s.size() == 0)
							{
								result = QString("Кадр неожиданно закончился в %1-ой части.\r\n").arg(k + 2);
								error_message = QString("Кадр неожиданно закончился в %1-ой части.").arg(k + 2);
								return false;
							}
							KCR1s.pop_front();
						}
						R1PointVector += AnalizBytesR1(KCR1s, Notm, XYPairVector);
						
						for (int j = 0; j < countBytesFKPCH /*Notm*/; ++j)	//выкинул n-ую пачку ФКПЧ из вектора
						{
							if (KCR1s.size() == 0)
							{
								result = QString("Кадр неожиданно закончился в %1-ой части.\r\n").arg(k + 2);
								error_message = QString("Кадр неожиданно закончился в %1-ой части.").arg(k + 2);
								return false;
							}
							KCR1s.pop_front();
						}
					}		
				}
			}
		}
		return res;
	}
	catch (const std::exception& e)
	{
		result += "Отладочная информация : исключение в KadrStruct::GetAnalysisResultR1" + QString(e.what());
	}
	catch (...)
	{
		result += "Отладочная информация: неизвестное исключение в KadrStruct::GetAnalysisResultR1";
	}
	return false;
}


//Процедура чтения из файла потока и снятия с него ПСП, возвращает истину, если операция выполнена успешно
bool KadrStruct::GetStreamWithoutPSP (const QByteArray& ba,
	QVector<quint8>& output_stream)	
{		//Поток с результатом чтения
	//Временная переменная для получения результата
	bool result = true;
	//Создаем поток байт для текстовой информации
	//Определяем максимальное количество байт ПСП, которое можем считать из файла
	int max_byte_psp = string_length;
	if ((PSP_string + 1) * string_length > ba.size())
	{
		max_byte_psp = ((int)ba.size() - PSP_string * string_length);
		if (max_byte_psp < 0)
			max_byte_psp = 0;
		result = false;
	}
	//Создаем массив со строкой ПСП
	QVector<quint8> psp;
	psp.resize(string_length);
	std::copy_n(ba.begin() + PSP_string * string_length, string_length, psp.begin());

	//Снимаем ПСП только если установлен флажок
	if (flag_remove_PSP == true)
	{
		//Читаем строки из файла и снимаем ПСП
		quint64 ind = 0;
		while (ind < ba.size())
		{
		
			for(int i = 0; i < string_length; ++i, ++ind)
			{
				unsigned char val = ba.at(ind) ^ psp[i];
				output_stream.push_back(val);
			}
		}
	}
	else
	{
		output_stream.resize(ba.count());
		std::copy(ba.begin(), ba.end(), output_stream.begin());
	}

	//Возвращаем результат преобразования
	return result;
}

void KadrStruct::clear()
{
	foreach(auto val, vci_vect)
		delete val;
	
	vci_vect.clear();
}

const PictStruct* const KadrStruct::getPictParams(const QString& type) const
{
	if (name2mode.constFind(type) != name2mode.cend())
		return name2mode[type];

	if (cyrname2mode.constFind(type) != cyrname2mode.cend())
		return cyrname2mode[type];

	return nullptr;
}

const PictStruct* const KadrStruct::getPictParams(PictureType type) const
{
	if (enum2mode.constFind(type) != enum2mode.cend())
		return enum2mode[type];

	return nullptr;
}
