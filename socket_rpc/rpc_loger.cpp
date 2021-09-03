#include "rpc_loger.h"
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QSettings>

LogWidget::LogWidget(QWidget *parent, QString _name) : QWidget(parent), auto_scroll(true)
{
	work_timer.start();
	start_time = QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss");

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

	time_chbox = new QCheckBox(this);
	time_chbox->setText("Сохранять время работы");
	time_chbox->setChecked(true);
	time_chbox->setChecked(false);
	connect(time_chbox, &QCheckBox::stateChanged, this, &LogWidget::time_chbox_clicked);
	v_lay->addWidget(time_chbox);

	QSettings sett("Cometa", "СПО АИК");
#ifdef _WIN32
	QString log_path = sett.value("log_path", "d:/logs").toString();
#else
	QString log_path = sett.value("log_path", "/tmp/logs/").toString();
#endif
	QString timer_path = QCoreApplication::applicationDirPath();


	if (_name == "")
	{
		log_filename = QString("%1/rpc_%2_%3.log").arg(log_path).arg(QCoreApplication::applicationName()).arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss"));
		connect(&SRPCSignalClass::Instance(), &RPCSignalClass::rpc_toLog, this, &LogWidget::log_append, Qt::DirectConnection);
	}
	else
	{
		log_filename = QString("%1/%2_%3.log").arg(log_path).arg(_name).arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss"));
	}

	if (_name == "")
	{
		time_filename = QString("%1/%2_time_log.log").arg(timer_path).arg(QCoreApplication::applicationName());
	}
	else
	{
		time_filename = QString("%1/%2_time_log.log").arg(timer_path).arg(_name);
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

void LogWidget::time_chbox_clicked(bool _state)
{
	time_save_state = (_state != 0);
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

void LogWidget::closeEvent(QCloseEvent *event)
{
	if (time_save_state)
	{
		QFile time_file(time_filename);
		QTextStream time_stream(&time_file);
		time_file.open(QIODevice::Append);

		int day = work_timer.elapsed() / day_time;
		int hour = work_timer.elapsed() % day_time / hour_time;
		int min = work_timer.elapsed() % day_time % hour_time / min_time;
		int sec = work_timer.elapsed() % day_time % hour_time % min_time / sec_time;
		int mlsec = work_timer.elapsed() % day_time % hour_time % min_time % sec_time;

		QString all_time = QString("Дней:%1 Часов:%2 Минут:%3 Секунд:%4 Миллисекунд:%5").arg(QString::number(day)).arg(QString::number(hour)).arg(QString::number(min)).arg(QString::number(sec)).arg(QString::number(mlsec));

		QString tmp_str = QString("Сеанс с %1 до %2 длился %3 \n").arg(start_time).arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss")).arg(all_time);
		time_stream << tmp_str;
		time_file.close();

		int all_time_work = 0;
		time_file.open(QIODevice::ReadOnly);
		while (!time_file.atEnd())
		{
			///!!!!
			QString text_line = time_file.readLine();
			///!!!!
		}
		time_file.close();
		time_file.open(QIODevice::Append);
		//time_stream << общее время
		time_file.close();

	}
}