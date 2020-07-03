#ifndef EFTSPLUGIN_H
#define EFTSPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"


class EFTSWidget : public MyDockWidget
{
	Q_OBJECT
public:
	EFTSWidget(const QString& title, QString ip, QWidget* parent = 0);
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

class EFTSFilter : public MyFilterWidget
{
	Q_OBJECT
public:
	EFTSFilter(QWidget *parent = 0);
	
public:
	virtual QList<QMap<QString, QVariant> > getQueryStruct();
	/// -- Поле МСК;
	QLineEdit *MSK1Edit;
	/// -- Поле МСК;
	QLineEdit *MSK2Edit;
	/// -- Поле отправителя;
	QLineEdit *ADREdit;
	/// -- Поле порлучателя;
	QLineEdit *PADREdit;
	/// -- Поле названия;
	QLineEdit *NameEdit;
	/// -- Поле Сообщения;
	QTextEdit *MsgEdit;

	/// -- Метка названия;
	QLabel *NameLabel;
	/// -- Метка Сообщения;
	QLabel *MsgLabel;
	/// -- Метка МСК;
	QLabel *MSKLabel;
	/// -- Метка отправителя;
	QLabel *ADRLabel;
	/// -- Метка получателя;
	QLabel *PADRLabel;

	/// -- Групбокс Тракт;
	QGroupBox *TractGroupBox;
	/// -- Групбокс;
	QGroupBox *LMKOGroupBox;

	/// -- Метка РНС;
	QLabel* RNSLabel;
	QLineEdit* RNSEdit;
	/// -- Квитанция на РНС;
	QLabel* Kvit_RNSLabel;
	QLineEdit* Kvit_RNSEdit;
	/// -- Групбок РНС;
	QGroupBox *RNSGroupBox;

	/// -- Виртуальный канал;
	QLabel* virt_chnl_Label;
	QLineEdit* virt_chnl_Edit;
	/// -- Чекбокс ;
	QCheckBox *TractCheckBox1;
	/// -- Чекбокс ;
	QCheckBox *TractCheckBox2;
	/// -- Чекбокс ;
	QCheckBox *LMKOCheckBox1;
	/// -- Чекбокс ;
	QCheckBox *LMKOCheckBox2;

	/// -- Кнопка ОК;
	QPushButton *okButton;
	/// -- Кнопка отмена;
	QPushButton *cancelButton;

	/// -- Групбок ;
	QGroupBox *filter1GroupBox;
	/// -- Групбок ;
	QGroupBox *filter2GroupBox;
	/// -- Групбок ;
	QGroupBox *filter3GroupBox;
	/// -- Групбок ;
	QGroupBox *filter4GroupBox;
	/// -- Групбок ;
	QGroupBox *filter5GroupBox;
	/// -- Групбок; 
	QGroupBox *filter6GroupBox;
	/// -- Групбок ;
	QGroupBox *filter7GroupBox;

	/// -- Компановка;
	QGridLayout *BD1GridLayout;
	/// -- Компановка;
	QGridLayout *BD2GridLayout;
	/// -- Компановка;
	QGridLayout *BD3GridLayout;
	/// -- Компановка;
	QGridLayout *BD4GridLayout;
	/// -- Компановка; 
	QGridLayout *BD5GridLayout;
	/// -- Компановка; 
	QGridLayout *BD6GridLayout;
	/// -- Компановка; 
	QGridLayout *BD7GridLayout;
	/// -- Компановка; 
	QGridLayout *BD8GridLayout;
	/// -- Компановка; 
	QHBoxLayout *h_filterMKOLayout;
	/// -- Компоновка, вторая линия;
	QHBoxLayout *h_filtertwoline;

	/// -- Компоновка, 3 линия;
	QHBoxLayout *h_filterthreeline;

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


class EFTSPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "EFTSPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~EFTSPlugin() { clearFilterWidget(); clearDockWidget(""); }
	virtual QString getName() { return "БД ЕФТС"; };
	virtual QString getDBName() { return "efts_db"; };
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget(const QString& title);
private:
	EFTSWidget* dock_widg;
	MyFilterWidget* filter_widg;
};
#endif // EFTSPLUGIN_H
