#ifndef MONITORPLUGIN_H
#define MONITORPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"

class MonitorWidget : public MyDockWidget
{
	Q_OBJECT
public:
	MonitorWidget(const QString& title, QString ip, QWidget* parent = 0);
private:
	/// -- Фильтр;
	QGroupBox *filter_gb;
	QList<QCheckBox*> filter_cb;
public:
	virtual void updateData();
public slots:
	void cb_changed(int state);

};


class MonitorPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "MonitorPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~MonitorPlugin() { clearFilterWidget(); clearDockWidget(); }
	virtual QString getName() { return "MKO"; };
	virtual QWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget();
	virtual QList<QMap<QString, QVariant> > getQuery();
private:
	MonitorWidget* dock_widg;
	QWidget* filter_widg;
};
#endif // MONITORPLUGIN_H
