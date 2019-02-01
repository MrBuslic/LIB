#ifndef SERVERPLUGININTERFACE_H
#define SERVERPLUGININTERFACE_H

#include <qsize.h>
#include <qrect.h>
#include <QtPlugin>
#include <qvector.h>
#include <qstringlist.h>
#include <qmutex.h>
#include "socket_rpc.h"

class ServerPluginInterface
{
public:
	virtual ~ServerPluginInterface(){}
	virtual ServerInterface* getInterface()
	{
		return _interface;
	}
	virtual void connect(const QString& ip) = 0;
	virtual QString get_name() = 0;
protected:
	ServerInterface* _interface = NULL;
};

Q_DECLARE_INTERFACE(ServerPluginInterface, "ServerInterface_iid")

#endif // SERVERPLUGININTERFACE_H
