#ifndef RPC_LOGER_H
#define RPC_LOGER_H
#ifdef _WIN32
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
#include <qdebug.h>
#include <qdatetime.h>
#include <qelapsedtimer.h>
/// -- Макрос обработки исключений.
#ifndef CATCH_EXCEPTION
#define CATCH_EXCEPTION(funcname) 	catch(std::exception exp) \
		{ \
		SRPCSignalClass::Instance().toLog(QString("%1 %2").arg(funcname).arg(exp.what())); \
		}\
		catch (...)\
		{\
		SRPCSignalClass::Instance().toLog(QString("НЕИЗВЕСТНАЯ ОШИБКА! в функции %1").arg(funcname)); \
		}
#endif

enum TIME_
{
	day_time = 86400000,
	hour_time = 3600000,
	min_time = 60000,
	sec_time = 1000

};


/**
* \class -- Класс-заглушка обработчик сигналов.
*/
class RPCSignalClass : public QObject
{
	Q_OBJECT
public:
	/**
	* \brief -- Вызов сигнала журналирования.
	* \param _str -- сообщение для записи в журнал.
	*/
	void toLog(QString _str) 
	{
		//qDebug() << QTime::currentTime().toString("hh:mm:ss.zzz ") + _str;
		emit rpc_toLog(_str);
	}
	static QString QVariantToString(const QVariant& _var)
	{
		if (_var.canConvert(QMetaType::QVariantList))
		{
			QString res = "[";
			const QVariantList& _list = _var.toList();
			int i = 0;
			for (QVariantList::const_iterator itr = _list.begin(); itr != _list.end(); itr++, i++)
			{
				if (i == 10)
				{
					res += "..., ";
					break;
				}
				res += QString("%1, ").arg(QVariantToString(*itr));
			}
			if (i > 0)
				res.chop(2);

			res += "]";
			return res;
		}
		else
			return _var.toString();
	}

	static RPCSignalClass& Instance()
	{
		static RPCSignalClass inst;
		return inst;
	}
	RPCSignalClass(RPCSignalClass const&) = delete;
	RPCSignalClass& operator= (RPCSignalClass const&) = delete;
private:
	/// -- Конструктор;
	RPCSignalClass() : QObject() {}

signals:
	/**
	* \brief -- Сигнал журналирования.
	* \param _str -- сообщение для записи в журнал.
	*/
	void rpc_toLog(QString _str);
};

typedef RPCSignalClass SRPCSignalClass;

/**
* \class -- Графический вывод журналируемых сообщений.
*/
class LogWidget : public QWidget
{
	Q_OBJECT
public:
	/// -- Конструктор.
	LogWidget(QWidget *parent = 0, QString _name = "");
	/// -- Время начала работы программы
	QString start_time;
public slots:
	/**
	* \brief -- Добавление сообщения в очередь вывода;
	* \param _str -- сообщение для добавления в очередь.
	*/
	void log_append(QString _msg);
	/**
	* \brief -- Обработчик флажка автопрокрутки;
	* \param _state -- новое состояние флажка автопрокрутки.
	*/
	void auto_scroll_clicked(int _state);
	/**
	* \brief -- Обработчик таймера обработки очереди.
	*/
	void log_timer_ontimer();
	/**
	* \brief -- Обработчик флажка времени работы программы;
	* \param _state -- новое состояние флажка времени работы программы.
	*/
	void time_chbox_clicked(bool _state);
private:
	/// -- Область для вывода сообщений;
	QTextEdit* edit;
	/// -- Полоса прокрутки;
	QScrollBar* _scroll_bar;
	/// -- Документ, связанный с областью edit;
	QTextDocument* _doc;
	/// -- Курсор, связанный с документом _doc;
	QTextCursor* _cursor;
	/// -- Флажок автопрокрутки;
	QCheckBox* auto_scroll_box;
	/// -- Состояние автопрокрутки;
	bool auto_scroll;
	/// -- Имя файла журнала;
	QString log_filename;
	/// -- Таймер обработки очереди сообщений;
	QTimer log_timer;
	/// -- Очередь сообщений для вывода;
	QStringList log_buffer;
	/// -- Мьютекс для синхронизации очереди сообщений.
	QMutex log_mutex;
	/// -- Флажок сохранения времени работы программы
	QCheckBox* time_chbox;
	/// -- Признак сохранения в файл
	bool time_save_state = false;
	/// -- Имя файла работы окна;
	QString time_filename;
	/// -- Таймер работы окна.
	QElapsedTimer work_timer;
	/// -- Оброботчик закрытия окна.
	void closeEvent(QCloseEvent *event);
};

#endif