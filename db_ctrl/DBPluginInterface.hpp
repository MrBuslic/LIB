#ifndef DBPLUGININTERFACE_H
#define DBPLUGININTERFACE_H


#include <QtPlugin>
#include <qwidget.h>
#include <qstringlist.h>
#include <MyDockWidget.h>
#include <MyFilterWidget.h>

class DBPluginInterface
{
public:
	virtual ~DBPluginInterface(){}
	virtual QString getName() = 0;
	virtual QString getDBName() = 0;
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0) = 0;
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0) = 0;
	virtual void clearFilterWidget() = 0;
	virtual void clearDockWidget(const QString& title) = 0;

};

Q_DECLARE_INTERFACE(DBPluginInterface, "DBInterface_iid")

#endif // DBPLUGININTERFACE_H
