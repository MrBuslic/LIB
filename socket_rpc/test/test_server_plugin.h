#ifndef TEST_SERVER_PLUGIN_H
#define TEST_SERVER_PLUGIN_H

#include <qobject.h>
#include "ServerPluginInterface.hpp"

class TestServerPlugin : public QObject, public ServerPluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "TestServerPlugin");
	Q_INTERFACES(ServerPluginInterface)

public:
	virtual ~TestServerPlugin() { if (_interface) delete _interface; }
	virtual void connect(const QString& ip);
	virtual QString get_name() { return "test_server"; }
};

#endif // TEST_SERVER_PLUGIN_H


