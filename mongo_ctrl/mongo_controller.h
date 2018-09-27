#ifndef MONGO_CONTROLLER_H
#define MONGO_CONTROLLER_H
#ifdef WIN32
#include <winsock2.h>
#endif
#pragma warning(push)
#pragma warning(disable:4351)
#include <mongo/client/dbclient.h>
#include <mongo/bson/bson.h>
#pragma warning(pop)
#include <qstring.h>
#include <qobject.h>
#include <qmutex.h>
#include <qsettings.h>

class MongoSingleton
{
public:
	static MongoSingleton* Instance();
	//QMutex mtx;
	//static QMutex mutex;
private:
	static QMutex* mutex;
	MongoSingleton();
	~MongoSingleton();
	mongo::client::GlobalInstance glob_inst;
	static MongoSingleton* _instance;
};

/**
*!\class MongoController
*	\brief Управление БД
*
*/
class MongoController : public QObject
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MongoController
	*	\param parent - родительский объект
	*/
	MongoController(QString _settings_path, QObject* parent = 0);
	/// Деструктор класса MongoController
	~MongoController();

	/**
	*	\brief Подключение к БД
	*	\param _db - имя БД
	*	\return Результат подключения
	*/
	bool connectToDB(const QString& database_name, const QString& socket = QString());
	/**
	*	\brief Вставляет данные в БД
	*	\param data - данные
	*/
	bool insertData(const mongo::BSONObj & data);
	/**
	*	\brief Вставляет данные в БД
	*	\param data - данные
	*/
	bool insertData(const std::vector<mongo::BSONObj>& data);
	/**
	*	\brief Вставляет данные в БД
	*	\param data - данные
	*/
	bool insertData(const QString& data);
	bool removeData(QString query_str, int flags = 0, const mongo::WriteConcern* wc = NULL);
	bool updateData(mongo::BSONObj obj, QString query_str, int flags = 0,const mongo::WriteConcern* wc = NULL);
	/**
	*	\brief Удаление коллекции(таблицы) БД
	*	\param col_name - имя коллекции(таблицы)
	*  \return Флаг успешности создания коллекции(таблицы)
	*/
	bool createCollection(QString col_name);
	/**
	*	\brief Создание коллекции(таблицы) БД
	*	\param col_name - имя коллекции(таблицы)
	*  \return Флаг успешности удаления файла
	*/
	bool removeCollection(QString col_name);
	/**
	*	\brief Проверка на наличие коллекции(таблицы)
	*	\param col_name - имя коллекции
	*  \return Флаг успешности наличия коллекции(таблицы)
	*/
	bool hasCollection(const QString& col_name);
	/**
	*	\brief Установка текущую коллекцию(таблицу)
	*	\param col_name - имя коллекции(таблицы)
	*  \return Флаг успешности установки текущей коллекции(таблицы)
	*/
	bool setCurrentCollection(const QString& col_name);
	/**
	*	\brief Получение новых записей текущей коллекции(таблицы) с последнего вызова этой функции
	*	\param ret_vect - новые записи
	*	\param query_str - запрос
	*	\param chop - признак обрезки пачки сообщений
	*  \return Флаг успешности получения новых записей 
	*/
	bool getNewRecords(std::vector<mongo::BSONObj>& ret_vect, QString query_str = "{}", bool chop = false);
	/**
	*	\brief Выдача запроса БД
	*	\param query - запрос
	*	\param ret_vect - записи по запросу
	*  \return Флаг успешности выполнения запроса
	*/
	bool query(mongo::Query query, std::vector<mongo::BSONObj>& ret_vect);
	/**
	*	\brief Запрос флага состояния подключения к БД
	*  \return Флаг состояния подключения к БД
	*/
	bool isConnected() const;
	/// Запрос состояния соединения с БД
	bool isStillConnected() const;
	/**
	*	\brief Запрос списка коллекций(таблиц) текущей БД
	*	\param col_list - список коллекций(таблиц)
	*/
	void getCurCollectionsNames(std::list<std::string>& col_list) const;
	/**
	*	\brief Генератор имени коллекции(таблицы)
	*  \return Сгенерированное имя коллекции(таблицы)
	*/
	QString genColNameForCurDB();
	/**
	*	\brief Экспорт БД
	*	\param db_name - имя БД
	*	\param from_host - сокет сервера БД
	*	\param to - новое имя БД
	*  \return Сгенерированное имя коллекции(таблицы)
	*/
	bool copyDB(const QString& db_name, const QString& from_host, const QString& new_db_name);
	/**
	*	\brief Экспорт коллекции(таблицы)
	*	\param col_name - имя коллекции(таблицы)
	*	\param db_name - имя БД
	*	\param from_host - сокет сервера БД
	*  \return Сгенерированное имя коллекции(таблицы)
	*/
	bool copyCollection(const QString& col_name, const QString& db_name,  const QString& from_host);
	/**
	*	\brief Остановка сервера БД
	*/
	void shutdownServer();
	/**
	*	\brief Получение имён коллекций заданной БД
	*	\param db_name - имя БД
	*  \return Лист с именами коллекций заданной БД
	*/
	std::list<std::string> getCollectionList(const QString& name);
	/**
	*	\brief Получение имён БД
	*  \return Лист с именами БД
	*/
	std::list<std::string> getDatabasesList() const;
	/**
	*	\brief Возвращает путь к БД
	*  \return Путь к БД
	*/
	QString getDBPath();
	/**
	*	\brief Возвращает последний _id
	*  \return последний _id
	*/
	QString getLastId();

protected:
	/**
	*	\brief Возвращает индентификатор последней считанной записи из БД
	*  \return Индентификатор последней считанной записи из БД
	*/
	QString lastReadID();
	/**
	*	\brief Устанавливает индентификатор последней считанной записи из БД
	*/
	void setLastID(const QString& last_id);
	/**
	*	\brief Возвращает указатель на объект-контроллер БД
	*  \return Указатель на объект-контроллер БД
	*/
	mongo::DBClientConnection* getConnectPtr() const;
	bool getAggregateRecords(std::vector<mongo::BSONObj>& ret_vect, QStringList querys);

	/**
	*	\brief Получение последних добавленных n записей текущей коллекции(таблицы)
	*	\param ret_vect - последние добавленные записи
	*	\param n - количество записей
	*  \return Флаг успешности получения последних добавленных n записей
	*/
	bool getNLastRecords(std::vector<mongo::BSONObj>& ret_vect, const int n, QString query_str = "");
	/**
	*	\brief Получение n записей текущей коллекции(таблицы)
	*	\param res - результативный объект
	*	\param start_pos - начальная позиция
	*	\param n - количество записей
	*	\param dt - дата
	*	\param sort - сортировка. 1 - обычная, -1 - обратная
	*  \return Флаг успешности получения n записей
	*/
	bool getNRecordsSort(mongo::BSONObj &res,
		const int start_pos, const int n, QString query_str = "{}", int sort = 1);
	/**
	*	\brief Получение n записей текущей коллекции(таблицы)
	*	\param ret_vect - последние добавленные записи
	*	\param start_pos - начальная позиция
	*	\param n - количество записей
	*	\param QString query_str - строка запроса
	*  \return Флаг успешности получения n записей
	*/
	bool getNRecords(std::vector<mongo::BSONObj>& ret_vect,
		const int start_pos, const int n, QString query_str = "{}", int rezh = 0);
	/**
	*	\brief Получение новых записей текущей коллекции(таблицы) с последнего вызова этой функции
	*	\param ret_vect - новые записи
	*  \return Флаг успешности получения новых записей
	*/
	int getCountRecords(QString query_str = "{}");
private:
	///Количество новых записей в текущей коллекции(таблице)
	int new_records_count;
	///Количество прочитанных из текущей коллекции(таблицы)
	quint64 cur_rec_readed;
	///Адрес(сокет) сервера БД
	std::string cur_server;
	///Индентификатор последней прочитанной записи из текущей коллекции(таблицы)
	std::string last_id;
	///Имя БД + имя текущей коллекции(таблицы)
	std::string ns;
	///Текущая коллекция(таблица)
	QString cur_col;
	///Путь к директории с БД
	QString db_path;
	///Имя БД
	QString db_name;
	///Объект подключения к БД с репликацией данных
	mongo::DBClientConnection* db_connect;
	///Мьютекс
	QMutex mtx;
private:
	/**
	*	\brief Формирователь полного имени коллекции(таблицы)
	*	\param col_name - имя коллекции(таблицы)
	*  \return Полное имя коллекции(таблицы)
	*/
	std::string fullColName(const QString& col_name);
	///Отключение от БД
	void disconnectFromDB();
protected:
	std::vector<mongo::BSONObj> last_block;
	int count;
	QString QueryString;
	///Название записи в настройках для индентификатора последнего прочитанного сообщения
	static const QString last_id_key;
	///Название записи в настройках для имени коллекции на которой завершилась работа
	static const QString col_name_key;
public:
	///Вспомогательные данные (настройки)
	QSettings settings;
	///Время задержки опроса БД на наличие новых записей
	static const int read_delay;

signals:
	/**
	*	\brief Функция сигнализации об ошибках БД
	*	\param err_str - информация об ошибке
	*/
	void error(QString err_str);
};

#endif // MONGO_CONTROLLER_H
