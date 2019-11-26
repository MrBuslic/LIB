#include <QFile>
#include <QString>
#include <QStringList>
#include <QTextStream>
#include <QTextCodec>
#include <QTime>

/// -- Структура, описывающая параметр функции.
struct param_struct
{
	/// -- Имя параметра;
	QString param_name;
	/// -- Тип параметра;
	QString param_type;
	/// -- Модификаторы параметра.
	QString param_prefix;
};

/// -- Структура, описывающая функцию.
struct slot_struct
{
	/// -- Тип возвращаемого значения;
	QString slot_type;
	/// -- Имя функции;
	QString slot_name;
	/// -- Список параметров функции.
	QList<param_struct> _params;
};

/// -- Структура, описывающая свойство.
struct prop_struct
{
	/// -- Тип свойства;
	QString prop_type;
	/// -- Имя свойства;
	QString prop_name;
	/// -- Имя слота для опроса.
	QString slot_name;
};

/// -- Класс для обработки заголовочного файла и генерации служебных файлов.
class RPC_PARSER
{
public:
	/**
	* \brief -- Конструктор;
	* \param _source_file -- имя исходного заголовочного файла;
	* \param _target_path -- имя целевой папки для генерируемых файлов;
	* \param _server_name -- имя сервера.
	*/
	RPC_PARSER(QString _source_file, QString _target_path, QString _server_name) : source_file(_source_file), target_path(_target_path), server_name(_server_name)
	{
		type_convert_map.insert("int", ".toInt()");
		type_convert_map.insert("uint", ".toUInt()");
		type_convert_map.insert("QDateTime", ".toDateTime()");
		type_convert_map.insert("QString", ".toString()");
		type_convert_map.insert("QStringList", ".toStringList()");
		type_convert_map.insert("QVariantList", ".toList()");
		type_convert_map.insert("double", ".toDouble()");
		type_convert_map.insert("QVariant", "");
		type_convert_map.insert("bool", ".toBool()");

		type_default_map.insert("void", "0");
		type_default_map.insert("int", "1");
		type_default_map.insert("uint", "0");
		type_default_map.insert("QDateTime", "QDateTime()");
		type_default_map.insert("QString", "QString()");
		type_default_map.insert("QStringList", "QStringList()");
		type_default_map.insert("QVariantList", "QVariantList()");
		type_default_map.insert("double", "0.0");
		type_default_map.insert("QVariant", "QVariant()");
		type_default_map.insert("bool", "false");
	}
	/// -- Запуск разбора исходного файла по структуре;
	void parse();
	/// -- Генерация cpp файла для клиентской стороны;
	void form_client_cpp();
	/// -- Генерация h файла для клиентской стороны;
	void form_client_h();
	/// -- Генерация cpp файла для серверной стороны;
	void form_srv_cpp();
	/// -- Генерация h файла для серверной стороны.
	void form_srv_h();
private:
	/// -- Исходный заголовочный файл;
	QString source_file;
	/// -- Целевая папка для генерируемых файлов;
	QString target_path;
	/// -- Имя сервера;
	QString server_name;
	/// -- Имя обрабатываемого класса;
	QString class_name;
	/// -- Список слотов;
	QList<slot_struct> slot_list;
	/// -- Список сигналов;
	QList<slot_struct> signal_list;
	/// -- Список свойств;
	QList<prop_struct> prop_list;
	/// -- Список соответствия имени типа его обработчику;
	QMap<QString, QString> type_convert_map;
	/// -- Список соответствия имени типа его значению по-умолчанию;
	QMap<QString, QString> type_default_map;
	/// -- Имя сигнала для обработки исключений;
	QString exception_signal;
	/// -- Функция для вывода QVariantList-а в виде строки.
	QString QVariantListToString(const QVariantList& list);
};

