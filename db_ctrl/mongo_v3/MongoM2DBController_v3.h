#ifndef MONGOIKSADBCONTROLLERV3_H
#define MONGOIKSADBCONTROLLERV3_H


#include "mongo_controller_v3.h"
#include "MongoCommonDBController_v3.h"
#include "../M2DBController.hpp"
#include "../BVDBController.hpp"
#include <qtimer.h>
#include <qsettings.h>
#include <QTime>
#include <QTcpSocket>

/**
*!\class MonitorDBController
*	\brief -- Управление БД монитора под MongoDB.
*
*/
class MongoM2DBInterface_v3 : public MongoViewerDBController_v3
{
	Q_OBJECT
public:
	/**
	*	\brief -- Конструктор класса MonitorDBReader;
	*	\param _settings_path -- путь к файлу с настройками;
	*	\param _db_name -- имя БД;
	*	\param _db_rusname -- русское имя БД;
	*	\param parent -- родительский объект.
	*/
	MongoM2DBInterface_v3(QString _settings_path, QString _db_name, QString _db_rusname, QObject* parent = 0);
	/**
	*	\brief -- Конвертация из объекта базы в структуру;
	*	\param obj -- объект из базы;
	*	\return -- сообщение в виде структуры.
	*/
	QVariant convertMapToMsg(const QVariantMap& obj);
	/**
	*	\brief -- Добавление сообщений в БД;
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
	bool insertM2Data(const std::vector<MsgFromM2DB>& msg_list);
	/**
	*	\brief -- Конвертация сообщения в объект BSON;
	*	\param msg -- сообщение для конвертации;
	*	\return -- объект BSON, полученный после конвертации.
	*/
	bsoncxx::document::view_or_value convertToObj(const MsgFromM2DB& msg) const;
	/**
	*	\brief -- Преобразование запроса из структуры в строку.
	*	\param queryList -- запрос в виде структуры;
	*	\return -- запрос в виде строки.
	*/
	QString msgToQuery(QList<QMap<QString, QVariant> > *queryList);
    virtual bool tryConnect(QString col_name, QString db_ip, bool create);

    /**
    *	brief -- Слот запроса и обработки сообщений;
    *	\param _start_pos -- стартовая позиция блока;
    *	\param _block_size -- количество блоков;
    *	\param queryList -- структура с данными для запроса;
    *	\param needCount -- признак необходимости запроса числа записей;
    *	\param rezh -- режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз.
    */
    virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);

private:
	/**
	*	\brief -- Преобразование строки в последовательность чисел;
	*	\param pole_name -- имя поля запроса;
	*	\parm pole_data -- данные для конвертации;
	*	\return -- последовательность чисел в виде строки.
	*/
	QString strToHex(QString pole_name, QString pole_data);
	/**
	*	\brief -- Преобразование строки в число;
	*	\param str -- строка для преобразования;
	*	\return -- полученное число.
	*/
    int strToHexOneWord(QString str);
	/// -- Максимальный размер посылки в БД(кол-во сообщений).
	const int max_gr_insert;
};

/**
*!\class MonitorDBController
*	\brief Управление БД монитора под MongoDB
*
*/
class MongoM2DBController_v3 : public M2DBController
{
	Q_OBJECT
public:
	/// -- Имя БД;
	static const QString mon_db_name;
	/**
	*	\brief -- Конструктор класса MongoMonitorDBController;
	*	\param parent -- родительский объект.
	*/
	MongoM2DBController_v3(QObject* parent = 0);
	/**
	*	\brief -- Деструктор класса MongoMonitorDBController;
	*/
	~MongoM2DBController_v3();

	/**
	*	\brief -- Добавление сообщений в БД.
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
    bool insertM2Data(const std::vector<MsgFromM2DB>& msg_list);
    /**
    *	brief -- Слот запроса и обработки сообщений;
    *	\param _start_pos -- стартовая позиция блока;
    *	\param _block_size -- количество блоков;
    *	\param queryList -- структура с данными для запроса;
    *	\param needCount -- признак необходимости запроса числа записей;
    *	\param rezh -- режим работы с _id для скроллинга. 0 - не работаем, 1 - скроллинг вниз.
    */
    virtual void readBlockData(int _start_pos, int _block_size, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);

private:
	/// -- Интерфейс связи с СУБД.
	std::shared_ptr<MongoM2DBInterface_v3> M2DBInterface;
};

#endif // MONGOIKSADBCONTROLLER_H
