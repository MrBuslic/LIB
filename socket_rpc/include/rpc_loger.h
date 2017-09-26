#ifndef RPC_LOGER_H
#define RPC_LOGER_H
#ifdef WIN32
#include "winsock2.h"
#endif
#include <QObject>
#include <QString>
#include <QWidget>
#include <QThread>
#include <QTextEdit>
#include <QScrollBar>
#include <QCheckBox>
#include <QTimer>
#include <QMutex>
#include <memory>
#include <qlayout.h>
#include <loki/Singleton.h>

#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::NoDestroy> S##x;

///Макрос обработки исключений
#define CATCH_EXCEPTION(funcname) 	catch(std::exception exp) \
		{ \
		SRPCSignalClass::Instance().toLog(QString("%1 %2").arg(funcname).arg(exp.what())); \
		}\
		catch (...)\
		{\
		SRPCSignalClass::Instance().toLog(QString("НЕИЗВЕСТНАЯ ОШИБКА! в функции %1").arg(funcname)); \
		}

class RPCSignalClass : public QObject
{
	Q_OBJECT
public:
	RPCSignalClass() : QObject() {}
	void toLog(QString _str) 
	{
		emit rpc_toLog(_str);
	}
signals:
	void rpc_toLog(QString _str);
};

SINGLETON_DEF(RPCSignalClass);

class LogWidget : public QWidget
{
	Q_OBJECT
public:
	LogWidget();
public slots:
	void log_append(QString _msg);
	void auto_scroll_clicked(int _state);
	void log_timer_ontimer();
private:
	QTextEdit* edit;
	QScrollBar* _scroll_bar;
	QTextDocument* _doc;
	QTextCursor* _cursor;
	QCheckBox* auto_scroll_box;
	bool auto_scroll;
	QString log_filename;
	QTimer log_timer;
	QStringList log_buffer;
	QMutex log_mutex;
};

#endif