#ifndef VISUALIZEPLUGININTERFACE_H
#define VISUALIZEPLUGININTERFACE_H

#include <qsize.h>
#include <qrect.h>
#include <QtPlugin>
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

#endif // VISUALIZEPLUGININTERFACE_H
