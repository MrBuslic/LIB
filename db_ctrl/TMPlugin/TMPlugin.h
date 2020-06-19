#ifndef TMPLUGIN_H
#define TMPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"

class TMWidget : public MyDockWidget
{
	Q_OBJECT
public:
	TMWidget(const QString& title, const QString& _db_name, QString ip, QWidget* parent = 0)
		: MyDockWidget(title, ip, _db_name, QStringList() << "№" << "MSK" << "Код сигнала" << "Значение", parent)
	{
		//WordItemDelegate* word_delegate = new WordItemDelegate;
		//mainTable->setItemDelegateForColumn(3, word_delegate);
		connect(cur_thr, &DBReaderThread::finishedRead, this, &TMWidget::updateData, Qt::DirectConnection);
		mainTable->setContextMenuPolicy(Qt::CustomContextMenu);
		connect(mainTable, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(slot_menu_prot(QPoint)));
	}
public:
	virtual void updateData() override;
private:
	QAction * synch_prot;
	QMenu * menu;
public slots:
	virtual void slot_menu_prot(QPoint pos);
};


class TMFilter : public MyFilterWidget
{
	Q_OBJECT
public:
	TMFilter(QWidget* parent = 0);
	

public:
	virtual QList<QMap<QString, QVariant> > getQueryStruct();
	virtual QString textFromList();
	QList<QMap<QString, QVariant> > list;
	/// -- Поле МСК;
	QLineEdit *MSK1Edit;
	/// -- Поле МСК;
	QLineEdit *MSK2Edit;
	/// -- Поле БВ;
	QLineEdit *BT1Edit;
	/// -- Поле БВ;
	QLineEdit *BT2Edit;
	/// -- Метка МСК;
	QLabel *MSKLabel;
	/// -- Метка БВ;
	QLabel *BTLabel;
	/// -- Компановка;
	QGridLayout *BD_ProtocolGridLayout;
	QGridLayout *text_gridLayout;
	QGridLayout * All_GridLayout;
	QGroupBox *filterProtocolGroupBox;
	QGroupBox *filter_textProtocolGroupBox;
	QHBoxLayout *h_filterProtocolLayout;
	QHBoxLayout *h2_filterProtocolLayout;
	QLabel *code_Label;
	QLineEdit *code_Edit;
	QLineEdit *code_Edit_2;
	QString settings_dir_path;
	QPushButton * cleanFilter_btn;
	QPushButton * saveFilter_btn;
	QPushButton * loadFilter_btn;
public slots:
	void MSKTextCheck(QString str);
	void setDefaultFilters();
	void setAllFilters();
	void CleanFilters();
	void LoadFilters();
	void SaveFilters();
};


class TMPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "TMPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~TMPlugin();
	virtual QString getName() { return "ТМ"; };
	virtual QString getDBName() { return ""; };
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget(const QString& title);
private:
	QMap<QString, TMWidget*> dock_widgets;
	MyFilterWidget* filter_widg;
};
#endif // TMPLUGIN_H
