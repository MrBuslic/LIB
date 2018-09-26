#pragma once

#include <qstringlist.h>
#include <vector>
#include <qxmlstream.h>
#include <qmessagebox.h>
#include <qfile.h>
#include <qtextstream.h>
//Файл содержит структуры для задания переменных с информацией в сообщениях

//Класс задания набора положений
class ElementPositionSet
{
public:
	QString GetTypestring();
	//Перечисление типа переменной
	enum VarType	
	{
		None = 0, Bit, Byte, Binary, BinaryWord, Int16, UInt16, Int32, UInt32, Float, Double, InnerTime
	};
	//Имя элемента
	QString element_name;
	//Файловый набор
	unsigned int file_set_id;
	//Тип параметра
	VarType var_type;
	//Массив строк с именем параметра (для текстовых файлов)
	QStringList string_name;
	//Массив номеров байт
	QVector<unsigned int> byte_position;
	//Массив номеров бит в массиве
	QVector<unsigned int> bit_position;
	//Количество бит занимаемых переменной
	unsigned int bit_count;
	//Значение элемента
	QString value;
	//Флажок инверсии порядка байт (старшим вперед) (имеет смысл только для бинарных файлов)
	bool inverse;
	//Флажок инверсии порядка бит (младшим вперед) (имеет смысл только для бинарных файлов)
	bool inverse_bit;
	//Флажок явного задания значения элемента
	bool value_is;

	//Конструктор
	ElementPositionSet()
	{
		element_name = "";
		var_type = None;
		file_set_id = 0;
		bit_count = 0;
		value_is = false;
		inverse = false;
		inverse_bit = false;
		value = "";
	};

	//Возвращает имя корневого тега
	static QString GetElementTegName();

	//Получение данных из xml структуры
	//Возвращает истину, если набор данных достаточен
	bool SetElement(QXmlStreamReader& xml_reader);
	//Получение массива байт из бинарного файла, возвращает истину в случае успеха
	bool GetByteArray(const	QVector<quint8>& ba,						//Указатель на файл, из которого читаются значения
						int index,							//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						QVector<quint8>& byte_array) const;	//Ссылка на указатель с формируемым массивом байт из файла
	//Извлечение значения бита из файла, в случае успеха возвращает истину
	bool GetBitValue(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						unsigned char& bit) const;		//Ссылка на переменную для бита
	//Извлечение значения бинарных данных из файла, в случае успеха возвращает истину
	bool GetBinaryValue(const QVector<quint8>& ba,						//Указатель на файл, из которого читаются значения
							int index,								//Индекс для массивов положения байта, бита, строки, предшествующей занчению
							QVector<quint8>& binary_array) const;	//Ссылка на переменную с указателем на массив с результатом преобразования
	//Извлечение значения бинарных данных из файла (записанных в виде слов младшим байтом вперед), в случае успеха возвращает истину
	bool GetBinaryWordValue(const QVector<quint8>& ba,						//Указатель на файл, из которого читаются значения
								int index,								//Индекс для массивов положения байта, бита, строки, предшествующей занчению
								QVector<quint8>& binary_array) const;	//Ссылка на переменную с указателем на массив с результатом преобразования
	//Извлечение значения байта из файла, в случае успеха возвращает истину
	bool GetByteValue(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						unsigned char& byte) const;	//Ссылка на переменную для байта
	//Извлечение значения 16 разрядного беззнакового целого из файла, в случае успеха возвращает истину
	bool GetUInt16Value(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
							int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
							unsigned short& uint16) const;	//Ссылка на переменную для результата
	//Извлечение значения 16 разрядного знакового целого из файла, в случае успеха возвращает истину
	bool GetInt16Value(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						short& int16) const;			//Ссылка на переменную для результата
	//Извлечение значения 32 разрядного беззнакового целого из файла, в случае успеха возвращает истину
	bool GetUInt32Value(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
							int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
							unsigned int& uint32) const;	//Ссылка на переменную для результата
	//Извлечение значения 16 разрядного знакового целого из файла, в случае успеха возвращает истину
	bool GetInt32Value(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						int& int32) const;			//Ссылка на переменную для результата
	//Извлечение значения числа с плавающе точкой из файла, в случае успеха возвращает истину
	bool GetFloatValue(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
						int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
						float& float_var) const;		//Ссылка на переменную для результата
				//Извлечение значения числа с плавающе точкой из файла, в случае успеха возвращает истину
	bool GetDoubleValue(const QVector<quint8>& ba,		//Указатель на файл, из которого читаются значения
							int index,				//Индекс для массивов положения байта, бита, строки, предшествующей занчению
							double& double_var) const;		//Ссылка на переменную для результата

	QVariant GetValue(const QVector<quint8>& ba, int index = 0) const;
public:
	// Получение количества считываемых из файла значений (возвращает -1 в случае ошибки)
	int GetLength() const;
private:
	template<typename T>
	T getValFromArray(const QVector<quint8>& byte_array) const
	{
		//Массив для преобразования
		unsigned char convert_array[sizeof(T)];

		int j = sizeof(T) - 1;
		if (inverse == false)
			for (int i = byte_array.size() - 1; ((i >= 0) && (j >= 0)); i--)
				convert_array[j--] = byte_array[i];

		//Иначе старший байт первый
		else
			for (int i = 0 ; ((i <= byte_array.size() - 1) && (j >= 0)); i++)
				convert_array[j--] = byte_array[i];

		T* p_result = (T*)convert_array;

		return *p_result;
	}
};





