#ifndef MONITORPLUGIN_H
#define MONITORPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"
#include "XMLReader.h"

enum COLS
{
	NUMBER = 0,
	MSK = 1,
	BV = 2,
	UTC = 3,
	FORMAT = 4,
	LINE_MKO = 5,
	ADR = 6,
	PADR = 7,
	COUNT_CD = 8,
	CD = 9,
	KS = 10,
	OS = 11
};


class MonitorWidget : public MyDockWidget
{
	Q_OBJECT
public:
	MonitorWidget(const QString& title, QString ip, QWidget* parent = 0);
private:
	/// -- Фильтр;
	QGroupBox *filter_gb;
	QList<QCheckBox*> filter_cb;
	QAction * synch_mon;
	QAction * open_ok_mon;
	QMenu * menu;
	QDialog *info_dlg_ok;
	QString checkOkState(OK ok, QString SD, QList<OK> okList, int &color, bool MDCBK, bool ifState = false);
	//void OK_dlg_mon(QString adr, QString padr, QString SD, QString countSD, QString whoIs = "");
public:
	virtual void updateData();
public slots:
	void cb_changed(int state);
	void slot_menu_mon(QPoint pos);
	void info_dlg();
	void OK_dlg_mon(QString adr, QString padr, QString SD, QString countSD, QString whoIs = "");
};

class MonitorFilter : public MyFilterWidget
{
	Q_OBJECT
public:
	MonitorFilter(QWidget *parent = 0);
	
public:
	virtual QList<QMap<QString, QVariant> > getQueryStruct();
	/// -- Поле МСК;
	QLineEdit *MSK1Edit;
	/// -- Поле МСК;
	QLineEdit *MSK2Edit;
	/// -- Поле Адрес;
	QLineEdit *ADREdit;
	/// -- Поле подадрес;
	QLineEdit *PADREdit;
	/// -- Поле Количесвто СД;
	QLineEdit *CountSDEdit;
	/// -- Поле СД;
	QTextEdit *SDEdit;
	/// -- Поле БВ;
	QLineEdit *BT1Edit;
	/// -- Поле БВ;
	QLineEdit *BT2Edit;
	/// -- Поле ОК;
	QLineEdit *OKEdit;
	/// -- Поле КВ;
	QLineEdit *CWEdit;
	/// -- Поле ОС;
	QLineEdit *AWEdit;
	/// -- Поле КУ СПОБУ;
	QLineEdit *KU_SPOBUEdit;
	/// -- Поле КПИ2;
	QLineEdit *KS_KPI2Edit;
	/// -- Поле ЮТС;
	QLineEdit *UTCEdit;
	/// -- Поле ЮТС;
	QLineEdit *UTCEdit2;
	/// -- Поле расхождение БВ;
	QLineEdit *diffBTEdit;
	/// -- Поле  расхождение БВ;
	QLineEdit *diffBTEdit2;
	/// -- Поле МД ЦБК;
	QLineEdit *MD_CBKEdit;
	/// -- Поле метка;
	QLineEdit *metkaEdit;

	/// -- Метка МСК;
	QLabel *MSKLabel;
	/// -- Метка адрес;
	QLabel *ADRLabel;
	/// -- Метка подадрес;
	QLabel *PADRLabel;
	/// -- Метка количесвто СД;
	QLabel *CountSDLabel;
	/// -- Метка СД;
	QLabel *SDLabel;
	/// -- Метка БВ;
	QLabel *BTLabel;
	/// -- Метка ОК;
	QLabel *OKLabel;
	/// -- Метка КВ;
	QLabel *CWLabel;
	/// -- Метка ОС;
	QLabel *AWLabel;
	/// -- Метка КУ СПО БУ;
	QLabel *KU_SPOBULabel;
	/// -- Метка КПИ2;
	QLabel *KS_KPI2Label;
	/// -- Метка ЮТС;
	QLabel *UTCLabel;
	/// -- Метка расхождение БВ;
	QLabel *diffBTLabel;
	/// -- Метка МЮ ЦБК;
	QLabel *MD_CBKLabel;
	/// -- Метка метка;
	QLabel *metkaLabel;
	//difference

	/// -- Групбок МКО;
	QGroupBox *MMKOGroupBox;
	/// -- Групбок МКО;
	QGroupBox *LMKOGroupBox;
	/// -- Групбок формат;
	QGroupBox *FormatGroupBox;

	/// -- Чекбокс ;
	QCheckBox *MMKOCheckBox1;
	/// -- Чекбокс ;
	QCheckBox *MMKOCheckBox2;
	/// -- Чекбокс ;
	QCheckBox *LMKOCheckBox1;
	/// -- Чекбокс ;
	QCheckBox *LMKOCheckBox2;
	/// -- Чекбокс ;
	QCheckBox *FormatCheckBox1;
	/// -- Чекбокс ;
	QCheckBox *FormatCheckBox2;
	/// -- Чекбокс ;
	QCheckBox *FormatCheckBox3;

	/// -- Кнопка ОК;
	QPushButton *okButton;
	/// -- Кнопка отмена;
	QPushButton *cancelButton;

	/// -- Групбок ;
	QGroupBox *filter1MKOGroupBox;
	/// -- Групбок ;
	QGroupBox *filter2MKOGroupBox;
	/// -- Групбок ;
	QGroupBox *filter3MKOGroupBox;
	/// -- Групбок ;
	QGroupBox *filter4MKOGroupBox;
	/// -- Групбок ;
	QGroupBox *filter5MKOGroupBox;
	/// -- Групбок; 
	QGroupBox *filter6MKOGroupBox;
	/// -- Групбок ;
	QGroupBox *filter7MKOGroupBox;

	/// -- Компановка;
	QGridLayout *DB_MKOmini1GridLayout;
	/// -- Компановка;
	QGridLayout *DB_MKOmini2GridLayout;
	/// -- Компановка;
	QGridLayout *DB_MKOmini3GridLayout;
	/// -- Компановка;
	QGridLayout *DB_MKOmini4GridLayout;
	/// -- Компановка; 
	QGridLayout *DB_MKOmini5GridLayout;
	/// -- Компановка; 
	QGridLayout *DB_MKOmini6GridLayout;
	/// -- Компановка; 
	QGridLayout *DB_MKOmini7GridLayout;

	/// -- Компановка; 
	QHBoxLayout *h_filterMKOLayout;
	/// -- Флаг отображения ВСЕХ фильтров(когда false - фильтры из раздела "все" игнорируются при запросе);
	bool allFilters;
	QPushButton * allFilters_btn;
	QPushButton * defaultFilter_btn;
	QPushButton * cleanFilter_btn;
	QPushButton * saveFilter_btn;
	QPushButton * loadFilter_btn;
	bool filter_bool;
	/**
	*	\brief -- Перенос текста из листа значений формочек на ТекстЭдит формочек;
	*/
	virtual QString textFromList();
	virtual QStringList menuFromList();
	/// -- Контейнер значений;
	QList<QMap<QString, QVariant> > formValueList;
	/// -- Контейнер указателей на мультиформ;
	QList<MyDockWidget*> *FilterFormList;
	int indexForm;

	QList<QMap<QString, QVariant> > list;
	QString settings_dir_path;
public slots:
	//void pushOkButton();
	//void del();
	/**
	*	\brief -- Проверка СД;
	*/
	void SDTextChange();

	/**
	*	\brief -- Проверка МСК
	*/
	void MSKTextCheck(QString str);
	void setDefaultFilters();
	void setAllFilters();
	void CleanFilters();
	void LoadFilters();
	void SaveFilters();
};


class MonitorPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "MonitorPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~MonitorPlugin() { clearFilterWidget(); clearDockWidget(""); }
	virtual QString getName() { return "MKO"; };
	virtual QString getDBName() { return "MKO_db"; };
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget(const QString& title);
private:
	MonitorWidget* dock_widg;
	MyFilterWidget* filter_widg;
};
#endif // MONITORPLUGIN_H
