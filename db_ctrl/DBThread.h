#ifndef DBTHREAD_H
#define DBTHREAD_H

#include <qthread.h>
#include <qmutex.h>
#include <QEventLoop>

#include "MonitorDBController.hpp"
#include "AIKDBController.hpp"
#include "MCADBController.hpp"
#include "BVDBController.hpp"
#include "ProtocolDBController.hpp"
#include "FrameDBController.hpp"

class DBReaderThread : public QThread
{
	Q_OBJECT
public:
	DBReaderThread(QString _BD, QObject* parent = 0);
	std::vector<QVariant> getDataBlock() const;
	int getCount();
	QString getQueryString(QList<QMap<QString, QVariant> > *list);
	std::list<std::string> getCollList();
	bool connectWithCollection(QString collectionName, QString mon_ip = "");

	int i = 0;
	//void runInterval();
	//void offInterval();
	void setQueryString(QString query_string);
	void setQueryList(QList<QMap<QString, QVariant> > list);
	QTimer* timer;
	void setBD(QString BD);
	void addCallBackFunction(DBCallback& func);
	void startRead();
	void waitForConnection();
protected:
	void run();
	//QTimer* timer;
//private:
	std::shared_ptr<CommonDBController> DB_controller;
	QString query_str;
	QList<QMap<QString, QVariant> > queryList;
	QString currentBD;
	QList<DBCallback> cb_list;
	bool connected;
	QMutex conn_mutex;
signals:
	void error(QString msg);
	void finishedRead();
	///Сигнал окончания синхронизации
	void synchronizeFinished(int count);
	//void needCount(QString query_str = "");
	
	void needSynchronizeSignal(QList<QMap<QString, QVariant> > *queryList);
	void needCollectionNames();

	void needIntervalDataBlock(QList<QMap<QString, QVariant> > *queryList);

	void startIntervalSignal(int ms);
	void stopIntervalSignal();
	void changeProgressMsg(int value, QString msg);

	void needDataBlockSignal(int start_pos, int n, QList<QMap<QString, QVariant> > *queryList, int rezh, bool BV);
public slots:
	void interval();
	void runInterval(int ms = 4000);
	void offInterval();
	void tryConnectWithMonIp(QString ip);
	void needDataBlock(int start_pos, int n, QList<QMap<QString, QVariant> > *queryList, bool needCount, int rezh = 0);
	void needCount(QList<QMap<QString, QVariant> > *queryList);
	void synchronize(QList<QMap<QString, QVariant> > *queryList);
};


#endif //DBTHREAD_H