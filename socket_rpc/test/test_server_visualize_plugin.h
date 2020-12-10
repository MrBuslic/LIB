#ifndef TEST_SERVER_VISUALIZE_PLUGIN_H
#define TEST_SERVER_VISUALIZE_PLUGIN_H

#include <qobject.h>
#include <QWidget>
#include <QLabel>
#include "VisualizePluginInterface.hpp"


class TestServerPluginViz : public QWidget
{
	Q_OBJECT

public:
	static QString GreySt;
	static QString GreenSt;

	TestServerPluginViz(QWidget* parent = 0);

private:

	QLabel *label1;
	QLabel *label2;

};


class TestServerPlugin : public QObject, public VisualizePluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "TestServerPlugin");
	Q_INTERFACES(VisualizePluginInterface)

public:
	virtual QWidget* getWidget(const QString& panel_name, QWidget* parent = 0);
	virtual QStringList getPanels() { return QStringList() << "test_server_panel_1"; }
	virtual QString getName() { return "test_server"; }
	virtual void clearWidgets();
private:
	TestServerPluginViz* widg;
};

#endif // TEST_SERVER_VISUALIZE_PLUGIN_H


