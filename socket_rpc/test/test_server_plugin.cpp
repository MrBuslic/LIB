#include "test_server_plugin.h"
#include <qdatetime.h>
#include <qfileinfo.h>
#include <qdatastream.h>
#include "test_server_rpc.h"

typedef RPC_test_server_SLOT_Thread RMS_SLOT;
typedef RPC_test_server_SIGNAL_Thread RMS_SIGNAL;

void TestServerPlugin::connect(const QString& ip)
{
	_interface = new ServerInterface(std::shared_ptr<RMS_SLOT>(new RMS_SLOT),
		std::shared_ptr<RMS_SLOT>(new RMS_SLOT),
		std::shared_ptr<RMS_SIGNAL>(new RMS_SIGNAL));
	_interface->connect_to_srv(ip, 20080, 20081);
}