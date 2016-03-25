#ifndef RPC_LOGER_H
#define RPC_LOGER_H

#include <QObject>
#include <QString>
#include <QWidget>
#include <QThread>
#include <QTextEdit>
#include <memory>
#include <loki/Singleton.h>

#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::NoDestroy> S##x;


class RPCSignalClass : public QObject
{
	Q_OBJECT
public:
	RPCSignalClass() : QObject() {}
	void toLog(QString _str) 
	{
		//emit rpc_toLog(_str);
	}
signals:
	void rpc_toLog(QString _str);
};

SINGLETON_DEF(RPCSignalClass);

class LogWidget : public QWidget
{
	Q_OBJECT
public:
	LogWidget() : QWidget() 
	{
		edit = new QTextEdit(this);
		edit->setFixedSize(490, 490);
		connect(&SRPCSignalClass::Instance(), SIGNAL(rpc_toLog(QString)), edit, SLOT(append(QString)));
		setFixedSize(500, 500);
	}
	QTextEdit* edit;
};

#endif