#ifndef PROTOCOLPLUGIN_H
#define PROTOCOLPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"

class ProtocolWidget : public MyDockWidget
{
	Q_OBJECT
public:
	ProtocolWidget(const QString& title, QString ip, QWidget* parent = 0)
		: MyDockWidget(title, ip, "Protocol", QStringList() << "№" << "MSK" << "БВ" << "Сообщение", parent)
	{
		WordItemDelegate* word_delegate = new WordItemDelegate;
		mainTable->setItemDelegateForColumn(3, word_delegate);
		connect(cur_thr, &DBReaderThread::finishedRead, this, &ProtocolWidget::updateData, Qt::DirectConnection);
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


class ProtocolFilter : public MyFilterWidget
{
	Q_OBJECT
public:
	ProtocolFilter(QWidget* parent = 0);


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
	QGridLayout *DB_ProtocolGridLayout;
	QGridLayout *text_gridLayout;
	QGridLayout * All_GridLayout;
	QGroupBox *filterProtocolGroupBox;
	QGroupBox *filter_textProtocolGroupBox;
	QHBoxLayout *h_filterProtocolLayout;
	QHBoxLayout *h2_filterProtocolLayout;
	QLabel *MSGLabel;
	QTextEdit *MSGEdit;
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


class ProtocolPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "ProtocolPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~ProtocolPlugin() { clearFilterWidget(); clearDockWidget(""); }
	virtual QString getName() { return "Протокол"; };
	virtual QString getDBName() { return "Protocol_db"; };
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget(const QString& title);
private:
	ProtocolWidget* dock_widg;
	MyFilterWidget* filter_widg;
};
#endif // PROTOCOLPLUGIN_H
