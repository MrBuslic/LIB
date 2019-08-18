#ifndef TEST_SERVER_VISUALIZE_PLUGIN_H
#define TEST_SERVER_VISUALIZE_PLUGIN_H

#include <qobject.h>
#include "VisualizePluginInterface.hpp"

class TestServerPlugin : public QObject, public VisualizePluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "TestServerPlugin");
	Q_INTERFACES(VisualizePluginInterface)

public:
	virtual QWidget* getWidget(QWidget* parent = 0);
	virtual QString getName() { return "test_server"; }
};

#endif // TEST_SERVER_VISUALIZE_PLUGIN_H


