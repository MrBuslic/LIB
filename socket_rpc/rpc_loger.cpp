#include "rpc_loger.h"
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QSettings>

LogWidget::LogWidget(QWidget *parent, QString _name) : QWidget(parent), auto_scroll(true)
{
	QVBoxLayout* v_lay = new QVBoxLayout(this);
	edit = new QTextEdit(this);
	_scroll_bar = edit->verticalScrollBar();
	_doc = new QTextDocument();
	_cursor = new QTextCursor(_doc);
	edit->setDocument(_doc);
	edit->setReadOnly(true);
	_doc->setMaximumBlockCount(1000);
	
	setMinimumSize(300, 300);
	auto_scroll_box = new QCheckBox(this);
	auto_scroll_box->setText("Автопрокрутка");
	auto_scroll_box->setChecked(true);
	connect(auto_scroll_box, &QCheckBox::stateChanged, this, &LogWidget::auto_scroll_clicked);
	v_lay->addWidget(edit);
	v_lay->addWidget(auto_scroll_box);

	QSettings sett("Cometa", "СПО АИК");
#ifdef _WIN32
	QString log_path = sett.value("log_path", "d:/logs").toString();
#else
	QString log_path = sett.value("log_path", "/tmp/logs/").toString();
#endif

	if (_name == "")
	{
		log_filename = QString("%1/rpc_%2_%3.log").arg(log_path).arg(QCoreApplication::applicationName()).arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss"));
		connect(&SRPCSignalClass::Instance(), &RPCSignalClass::rpc_toLog, this, &LogWidget::log_append, Qt::DirectConnection);
	}
	else
	{
		log_filename = QString("%1/%2_%3.log").arg(log_path).arg(_name).arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss"));
	}

	QDir dir(log_path);
	if (!dir.exists())
		QDir().mkdir(log_path);
	connect(&log_timer, &QTimer::timeout, this, &LogWidget::log_timer_ontimer);
	log_timer.start(200);
}

void LogWidget::log_append(QString _msg)
{
	_msg = QTime::currentTime().toString("hh:mm:ss.zzz ") + _msg;
	QMutexLocker lock(&log_mutex);
	log_buffer << _msg;

	//QFile log_file(log_filename);
	//QTextStream log_stream(&log_file);
	//log_file.open(QIODevice::Append);
	//log_stream << _msg << "\n";

	//log_file.close();
}

void LogWidget::auto_scroll_clicked(int _state)
{
	auto_scroll = (_state != 0);
}


void LogWidget::log_timer_ontimer()
{
	QStringList tmp_buffer;
	{
		QMutexLocker lock(&log_mutex);
		tmp_buffer = log_buffer;
		log_buffer.clear();
	}
	if (tmp_buffer.isEmpty())
		return;


	QFile log_file(log_filename);
	QTextStream log_stream(&log_file);
	log_file.open(QIODevice::Append);
	for (QStringList::iterator itr = tmp_buffer.begin(); itr != tmp_buffer.end(); itr++)
	{
		_cursor->insertText(*itr + "\n");
		log_stream << *itr << "\n";
	}

	log_file.close();


	if (auto_scroll)
		_scroll_bar->setValue(_scroll_bar->maximum());
}