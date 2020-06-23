#ifndef IKSAPLUGIN_H
#define IKSAPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"

//enum COLS
//{
//	NUMBER = 0,
//	MSK = 1,
//	BV = 2,
//	UTC = 3,
//	FORMAT = 4,
//	LINE_MKO = 5,
//	ADR = 6,
//	PADR = 7,
//	COUNT_CD = 8,
//	CD = 9,
//	KS = 10,
//	OS = 11
//};


class IKSAWidget : public MyDockWidget
{
	Q_OBJECT
public:
	IKSAWidget(const QString& title, QString ip, QWidget* parent = 0);
private:
	/// -- Фильтр;
	QGroupBox *filter_gb;
	QList<QCheckBox*> filter_cb;
	QAction * synch_mon;

	QMenu * menu;
	QDialog *info_dlg_ok;
	
	//QString checkOkState(OK ok, QString SD, QList<OK> okList, int &color, bool MDCBK, bool ifState = false);
	//void OK_dlg_mon(QString adr, QString padr, QString SD, QString countSD, QString whoIs = "");
public:
	virtual void updateData();
public slots:
	//void cb_changed(int state);
	void slot_menu_mon(QPoint pos);
	//void info_dlg();
	//void OK_dlg_mon(QString adr, QString padr, QString SD, QString countSD, QString whoIs = "");
};

class IKSAFilter : public MyFilterWidget
{
	Q_OBJECT
public:
	IKSAFilter(QWidget *parent = 0);
	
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
	/// -- Поле названия;
	QLineEdit *NameEdit;
	/// -- Поле Сообщения;
	QTextEdit *MsgEdit;

	/// -- Метка МСК;
	QLabel *MSKLabel;
	/// -- Метка адрес;
	QLabel *ADRLabel;
	/// -- Метка подадрес;
	QLabel *PADRLabel;
	
	/// -- Метка названия;
	QLabel *NameLabel;
	/// -- Метка Сообщения;
	QLabel *MsgLabel;




	/// -- Групбок МКО;
	QGroupBox *MMKOGroupBox;
	/// -- Групбок МКО;
	QGroupBox *LMKOGroupBox;


	/// -- Чекбокс ;
	QCheckBox *MMKOCheckBox1;
	/// -- Чекбокс ;
	QCheckBox *MMKOCheckBox2;
	/// -- Чекбокс ;
	QCheckBox *LMKOCheckBox1;
	/// -- Чекбокс ;
	QCheckBox *LMKOCheckBox2;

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
	QGridLayout *BD_MKOmini1GridLayout;
	/// -- Компановка;
	QGridLayout *BD_MKOmini2GridLayout;
	/// -- Компановка;
	QGridLayout *BD_MKOmini3GridLayout;
	/// -- Компановка;
	QGridLayout *BD_MKOmini4GridLayout;
	/// -- Компановка; 
	QGridLayout *BD_MKOmini5GridLayout;
	/// -- Компановка; 
	QGridLayout *BD_MKOmini6GridLayout;
	/// -- Компановка; 
	QGridLayout *BD_MKOmini7GridLayout;

	/// -- Компановка; 
	QHBoxLayout *h_filterMKOLayout;
	/// -- Компановка; 
	QVBoxLayout *V_filterLayout;

	/// -- Компановка; 
	QHBoxLayout *h_filterMSGLayout;

	/**
	*	\brief -- Перенос текста из листа значений формочек на ТекстЭдит формочек;
	*/
	virtual QString textFromList();
	/// -- virtual QStringList menuFromList();
	/// -- Контейнер значений;
	QList<QMap<QString, QVariant> > formValueList;
	/// -- Контейнер указателей на мультиформ;
	QList<MyDockWidget*> *FilterFormList;
	int indexForm;

	QList<QMap<QString, QVariant> > list;
	QString settings_dir_path;
	QPushButton * cleanFilter_btn;
	QPushButton * saveFilter_btn;
	QPushButton * loadFilter_btn;
public slots:
	

	/**
	*	\brief -- Проверка МСК
	*/
	void MSKTextCheck(QString str);
	/**
	*	\brief -- Проверка текста;
	*/
	void MsgTextChange();
	void setDefaultFilters();
	void setAllFilters();
	void CleanFilters();
	void LoadFilters();
	void SaveFilters();
};


class IKSAPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "IKSAPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~IKSAPlugin() { clearFilterWidget(); clearDockWidget(""); }
	virtual QString getName() { return "Журнал М2"; };
	virtual QString getDBName() { return "iksa_db"; };
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget(const QString& title);
private:
	IKSAWidget* dock_widg;
	MyFilterWidget* filter_widg;
};
#endif // MONITORPLUGIN_H
