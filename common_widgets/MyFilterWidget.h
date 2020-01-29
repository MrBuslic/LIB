#ifndef MYFILTERWIDGET_H
#define MYFILTERWIDGET_H
#include <QtWidgets/QMainWindow>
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
//#include "DBThread.h"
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
#include <QDialog>
#ifdef WIN32
#include <Windows.h>
#endif
#include <QDateTime>

/**
*	\class multyFindWidget
*	\brief -- класс multyFindWidget;
*/
class MyFilterWidget : public QWidget
{
	Q_OBJECT

public:
	
	/**
	*	\brief -- Конструктор;
	*	\param parent -- Родитель.
	*/
	MyFilterWidget(QWidget *parent = 0);
	
	/**
	*	\brief -- Деструктор;
	*/
	~MyFilterWidget();


public:
	virtual QList<QMap<QString, QVariant> > getQueryStruct() = 0;
	virtual void setDefaultFilters() = 0;
	virtual void setAllFilters() = 0;
	virtual QString textFromList() = 0;
	//virtual QString menuFromList() = 0;
	//virtual QStringList menuFromList() = 0;
	

signals:
	

public slots:


};

#endif // MYFILTERWIDGET_H
