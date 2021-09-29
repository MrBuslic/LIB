#ifndef NARABOTKADBCONTROLLER_H
#define NARABOTKADBCONTROLLER_H

#include <QString>
#include <QMutexLocker>
#include <QObject>
#include <qvariant.h>
#include <exception>
#include <list>
#include <string>
#include <functional>
#include "CommonDBController.h"


/**
*	@struct MsgFromNarabotkaIksaDB
*	\brief -- Структура сообщений БД СЧ ИКСА.
*/
struct MsgFromNarabotkaDB
{

	/// -- Конструктор;
	MsgFromNarabotkaDB(QString _Name_pr = "", QString _Nomer_pr = "", bool _used = false, QString _narabotka = "")
	:Name_pr(_Name_pr), Nomer_pr(_Nomer_pr), used(_used), narabotka(_narabotka)
	{}
	
	/// -- Наименование устройства
	QString Name_pr = "";
	/// -- Заводской номер прибора;
	QString Nomer_pr = "";
	/// -- Исппользуется
	bool used = "";
	/// -- Наработка, мин
	QString narabotka = "";

};
Q_DECLARE_METATYPE(MsgFromNarabotkaDB);


/**
*!\class Narabotka_IksaDBController
*	\brief -- Управление БД СЧ ИКСА.
*
*/
class NarabotkaDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор класса Narabotka_IksaDBController;
	*	\param _read_delay -- задержка чтения.
	*/
	NarabotkaDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление новых данных в БД СЧ ИКСА.
	*	\param _msg -- данные для добавления в виде структуры типа MsgFromNarabotkaIksaDB;
	*	\param dt -- метка времени;
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool insertNarabotkaData(MsgFromNarabotkaDB _msg) = 0;
	/**
	*	\brief -- Обновление  данных о приборе - наработка в БД ;
	*	\param imya_pt -- имя прибора;
	*	\param  time_new-- наработка;
	*   \param - used - используется ли прибор
	*	\return -- флаг успешности добавления новых данных.
	*/
	virtual bool updatePriborData(QString pribor_num, QString time)=0;
};


#include "mongo_v3/MongoNarabotkaIksaDBController_v3.h"

#endif // MTDBCONTROLLER_H