#ifndef MYDOCKWIDGET_H
#define MYDOCKWIDGET_H

//#include <QDialog>
//#include <QLineEdit>
//#include <QPushButton>
//#include "SearchBox.h"
//#include "instruments.h"
//#include "UsersDBController.hpp"

#include <qheaderview.h>
#include "DBThread.h"
#include <QMainWindow>
#include <QPushButton>
#include <QListWidget>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QString>
#include <QLabel>
#include <QComboBox>
#include <QTableView>
#include <QStandardItemModel>
#include <QScrollBar>
#include <QWheelEvent>
#include <QCoreApplication>
#include <QToolTip>
#include <QMenu>
#include <QMenuBar>
#include <QStringListModel>
#include <QDialog>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QGroupBox>
#include <QCheckBox>
#include <QSettings>
#include <QFileDialog>
#include <QList>
#include <QStackedWidget>
#include <QDateTime>
#include <QTimer>
#include <QProgressBar>
#include <QDockWidget>
#include "WordItemDelegate.h"
#include <QDesktopServices>
#include <qradiobutton.h>

#include "MyFilterWidget.h"

class FilterDialog : public QDialog
{
	Q_OBJECT
public:
	FilterDialog(MyFilterWidget* _filter_widget);
	QList<QMap<QString, QVariant> > getQueryStruct() { return filter_widget->getQueryStruct(); }
	QString textFromList() { return filter_widget->textFromList(); }
	//QStringList menuFromList() { return filter_widget->menuFromList(); }
	
private:
	MyFilterWidget* filter_widget;
	QPushButton* okButton;
	QPushButton* cancelButton;
	
};


class FindDialog : public QDialog
{
	Q_OBJECT
public:
	FindDialog(MyFilterWidget* _filter_widget);
	QList<QMap<QString, QVariant> > getQueryStruct() { return filter_widget->getQueryStruct(); }
	QString textFromList() { return filter_widget->textFromList(); }
	bool getFromBegin();
	bool getDirection();
private:
	MyFilterWidget* filter_widget;
	QPushButton* okButton;
	QPushButton* cancelButton;
	QCheckBox* fromBegin;
	QRadioButton* forwardBtn;
	QRadioButton* backBtn;
};

class MyDockWidget : public QDockWidget
{
	Q_OBJECT

public:
	MyDockWidget(const QString& title, QString ip, QString _db_name, const QStringList& _headers_list, QWidget* parent = 0);

	/*void closeEvent(QCloseEvent* ev)
	{
		emit closed();
		QWidget::closeEvent(ev);
	}*/
	~MyDockWidget();
	/// -- Список коллекций с размером;
	QStringList qlistCollsWithNums;
	/// -- Флаг автопрокрутки;
	bool autofl;
	void set_filter_widget(MyFilterWidget* _filter_widget);
	void set_find_widget(MyFilterWidget* _filter_widget);
	
protected:
	bool flag = false;
	/// -- Таймер;
	QTimer timer_dw;
	QWidget* widg;
	/// -- Нумерация в таблице;
	int auto_num_table;
	/// -- Нумерация в таблице без автпрокрутки;
	int noauto_num_table;
	/// -- Имя потока;
	QString db_name;
	/// -- Таблица журналов и протоколов;
	QTableView *mainTable;
	/// -- Модель в таблице;
	QStandardItemModel *table_model;
	/// -- Модель в таблице;
	QStandardItemModel *new_model;
	QWidget* custom_widget;
	QPushButton* clear_btn;
	QPushButton* filter_btn;
	QPushButton* find_btn;
	/// -- Поток;
	DBReaderThread* cur_thr;
	/// -- Большая полоса прокрутки;
	QScrollBar *vbar;
	/// -- Заголовок таблицы;
	QStringList headers_list;
	/// -- Количество записей;
	int getCount();
	/// -- Добавление заголовка таблиц;
	void createTableHeaders();
	/// -- Нижняя граница;
	int numRecordsDown;
	/// -- Вверхняя граница;
	int numRecordsUp;
	/// -- numRecordsUp - delta = строка в таблице, с которой срабатывает запрос новых строк при скроллинге вниз;
	int delta;
	/// -- Верхняя строчка таблицы при прокртутке вниз;
	int blockDown;
	/// -- Верхняя строчка при прокрутке вверх;
	int blockUp;
	/// -- Количество записей для отображения;
	int countStrings;
	/// -- Флаг для курсора;
	bool cursorDown;

	/// -- Список коллекций;
	std::list<std::string> coll_list;
	int auto_num_table_1;
	//	QString IndProtocol;
	//	QString IndMonitor;
	bool model_var;
	bool ignor;
	bool firstInterval;
	bool interval;
	bool inWork;
	bool ignor_autosl;
	// -- Флаг проверки нумерации;
	bool prov_num;
	/// -- ПРОВЕРКА
	QStringListModel *model_protocol;
	/// -- Модель коллекций
	QStringListModel *model;
	/// -- Имя коллекции;
	QString collName;
	/// -- Диалоговое окно выбора коллекции;
	QDialog *dlg;
	QDialog *info_dlg;
	/// -- Путь к DB_settings.ini;
	//	QString settings_dir_path; // не надо
	/// -- Таймер;
	QTime testTime;
	/// -- Адрес;
	QString DB_ip = "localhost";
	/// -- Шкала прогресса загрузки;
	QProgressBar *progressBar;
	/// -- Сообщения прогресса загрузки;
	QLabel *progressLabel;
	/// -- Данные;
	QList<QMap<QString, QVariant> > standartFindList;
	/// -- Запрос для синхронизации;
	QList<QMap<QString, QVariant> > synchronizeFindList;
	/// -- Текущие данные.
	std::vector<QVariant> dataVect;
	int msgs_to_pop;
	int num_msg;
	QMap<QString, QString> ip_map_1;
	QMap<QString, DBReaderThread*> thr_map;
	QString get_ip();

	long long prev_dt;
	int new_slider_value;

	FindDialog* find_dialog;
	FilterDialog* filter_dialog;
	/// -- Поле поиска;
	QLabel *filter_lbl;

	QList<QAction*> recent_act_list;
	
	QAction* find_action;

	void closeEvent(QCloseEvent *event);
	
signals:
	void toLog(QString msg);
	/**
	*	\brief -- Закрыть.
	*/
	void closed();
	/**
	*	\brief -- Синхронизация по dt.
	*/
	void synchron_dt(qint64 dt);

	void updateTable();
	void need_ip(QString db_name, QString& ip);
	

public slots:

	void filter_btn_clicked();

	void find_act_activated();

	void find_btn_clicked();

	void clear_btn_clicked();
	//void ipForMon();
	/**
	*	\brief -- Сообщение об ошибке.
	*/
	void error(QString msg);
	/**
	*	\brief -- Заполнение данными журналов и протоколов.
	*/
	virtual void showData();
	/**
	*	\brief -- Обработка данных журналов и протоколов.
	*/
	virtual void updateData() = 0;
	/**
	*	\brief -- Переключение режима в/из "Автопрокрутка".
	*/
	void Clickbox(int state);
	/**
	*	\brief -- Запуск заполнения данными таблицу.
	*/
	void showTable();
	/**
	*	\brief -- Состояние заполнения таблицы.
	*/
	void endTable();
	/**
	*	\brief -- Заполнение таблиц без режима "Автопрокрутка".
	*/
	void startSearch();
	/**
	*	\brief -- Заполнение таблиц в режиме "Автопрокрутка".
	*/
	void startIntervalSearch();
	/**
	*	\brief -- Синхронизация просмотра таблиц.
	*/
	void synchronization();
	/**
	*	\brief -- Запуск окна выбора коллекции.
	*/
	void collection(bool show = true);
	/**
	*	\brief -- Прокрутка видимой области таблицы.
	*/
	void slideBarIsMoved(int n);
	/**
	*	\brief -- Прокрутка по всей таблице.
	*/
	void slideVBarIsMoved(int n);
	/**
	*	\brief -- Курсор.
	*/
	void cursorUpdate()
	{
		ignor = false;
		inWork = false;
	}
	/**
	*	\brief -- Обработка ложных срабатываний.
	*/
	void ignorTimer()
	{
		ignor = false;
		inWork = false;
	}
	/**
	*	\brief -- Обработка нажатия ползунка по всей таблице.
	*/
	void slideVBarPressed()
	{
		ignor = true;
	}
	/**
	*	\brief -- Обработка отжатия ползунка по всей таблице.
	*/
	void slideVBarReleased()
	{
		ignor = false;
		slideVBarIsMoved(vbar->value());
	}
	//void settingSUBD();
	/**
	*	\brief -- Загрузка последний коллекции.
	*/
	void LastCollection()
	{
		////QModelIndex index = model->index(model->rowCount() - 1);
		////collName = model->data(index, Qt::DisplayRole).toString();
		////cur_thr->connectWithCollection(collName, DB_ip);
		//QModelIndex index = model->index(model->rowCount() - 1); //системная
		//collName = model->data(index, Qt::DisplayRole).toString();
		////if (collName == "system.js")
		////{
		////	index = model->index(model->rowCount() - 2); //системная
		////	collName = model->data(index, Qt::DisplayRole).toString();
		////}
		////cur_thr->connectWithCollection(collName, mon_ip);
		//for (QMap<QString, DBReaderThread*>::iterator itr = thr_map.begin(); itr != thr_map.end(); itr++)
		//{
		//	QString ip = ip_map_1.value(itr.key());
		//	QString db = itr.key();
		//	(*itr)->connectWithCollection(collName, ip);
		//	if (db != "Frame")
		//	{

		//		//currentDB = DB;
		//		//cur_thr = thr_map[db];

		//		cur_thr->connectWithCollection(collName, ip);
		//	}
		//}

		//startSearch();
		QModelIndex index = model->index(model->rowCount() - 1);
		collName = model->data(index, Qt::DisplayRole).toString();
		cur_thr->connectWithCollection(collName, DB_ip);
		startSearch();
	}
	/**
	*	\brief -- Выбор и загрузка коллекции.
	*/
	void coll_actived(QString _name)
	{
		cur_thr->connectWithCollection(_name, DB_ip);
		autofl = false;
		startSearch();
	}
	/**
	*	\brief -- Прогресс загрузки;
	*	\param value -- Свойства шкалы;
	*	\param msg -- Текст сообщения.
	*/
	void changeProgressLabel(int value, QString msg);
	/**
	*	\brief -- Синхронизация из потока.
	*/
	void synchron_finished(int _count);
	/**
	*	\brief -- Формирование запроса.
	*/
	void synchron_query(qint64 dt);

	void setDb_ip();
	void print_doc();
	//	void interval_dw();
	//	void runInterval(int ms = 4000);


};


#endif//MYDOCKWIDGET_H
