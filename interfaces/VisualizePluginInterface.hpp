#ifndef VISUALIZEPLUGININTERFACE_H
#define VISUALIZEPLUGININTERFACE_H

#include <qsize.h>
#include <qrect.h>
#include <QtPlugin>
#include <qpluginloader.h>
#include <qvector.h>
#include <qstringlist.h>
#include <qmutex.h>

class VisualizePluginInterface
{
public:
	virtual ~VisualizePluginInterface(){}
	virtual QStringList getPanels() = 0;
	virtual QString getName() = 0;
	virtual QWidget* getWidget(const QString& panel_name, QWidget *parent = 0) = 0;
	virtual void clearWidgets() = 0;
};

Q_DECLARE_INTERFACE(VisualizePluginInterface, "VisualizeInterface_iid")

class Plugin
{
public:
	Plugin(const QString path = "");
	~Plugin();
	void unload();
	bool load();
	VisualizePluginInterface* getInterface() const;
	const QString getLastError() const;
private:
	QString path;
	VisualizePluginInterface* instance;
	QPluginLoader* loader;
	QString last_err;
};

#endif // VISUALIZEPLUGININTERFACE_H
