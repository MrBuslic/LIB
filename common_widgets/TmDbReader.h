#ifndef MCATMDBREADER_H
#define MCATMDBREADER_H

//#include <QThread>
#include "TMDBController.hpp"

//Чтение сообщений в БД ТМ МЦА 
class MCA_TM_Db_Reader : public QObject
{
	Q_OBJECT
public:
	MCA_TM_Db_Reader(QObject *parent = 0);
	~MCA_TM_Db_Reader();
	
	/**
	*	\brief -- Чтение ТМ сигнала из БД МЦА.
	*	\param tm_code -- код сигнала;
	*	\param DATA_NACHALA -- дата начала;
	*	\param DATA_OKONCHANIYA -- дата окончания;
	*	\param field -- Имя запрашиваемого поля;
	*	\param orderBy -- Имя поля, по которому происходит сортировка;
	*	\param sort -- Сортировка. ASC - по возрастанию, DESC - по убыванию;
	*	\return -- значение ТМ.
	*/
	QVariant GetValueByTMCode(int tm_code, QString DATA_NACHALA, QString DATA_OKONCHANIYA, QString field, QString orderBy, int sort);

	/**
	*	\brief -- Чтение строки из БД МЦА.
	*	\param tm_code -- код сигнала;
	*	\param DATA_NACHALA -- дата начала;
	*	\param DATA_OKONCHANIYA -- дата окончания;
	*	\param field -- Имя запрашиваемого поля;
	*	\param orderBy -- Имя поля, по которому происходит сортировка;
	*	\param sort -- Сортировка. ASC - по возрастанию, DESC - по убыванию;
	*	\return -- строка из БД МЦА.
	*/
	QVariantMap GetMapByTMCode(int tm_code, QString DATA_NACHALA, QString DATA_OKONCHANIYA, QString field, QString orderBy, int sort);

	bool isErr();
	QString getErrText();
private:
	std::unique_ptr<TMDBController> mca_ctrl;
	bool err;
	QString errText;
	QString getQueryStr(int tm_code, QString DATA_NACHALA, QString DATA_OKONCHANIYA);
signals:
	/**
	*	\brief -- Сигнал об ошибке обмена с СУБД;
	*	\param msg -- сообщение об ошибке.
	*/
	void error(QString msg);

public slots:
	/**
	*	\brief -- Слот об ошибке обмена с СУБД;
	*	\param msg -- сообщение об ошибке.
	*/
	void errorIn(QString msg);

};

#endif