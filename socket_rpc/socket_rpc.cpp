#include "socket_rpc.h"

int RPC_SLOT_Object::call_number = 0;


void RPC_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("%1 slot connecting %2 %3").arg(objectName()).arg(addr).arg(port));
	if (_sock == std::shared_ptr<QTcpSocket>())
		_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
	_sock->connectToHost(addr, port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog(QString("%1 slot connected").arg(objectName()));
		connect(_sock.get(), SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("%1 slot connection failed %2 %3").arg(objectName()).arg(_sock->error()).arg(_sock->errorString()));
	}
	
}

void RPC_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("%1 signal connecting %2 %3").arg(objectName()).arg(addr).arg(port));

	if (_sock == std::shared_ptr<QTcpSocket>())
		_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
	_sock->connectToHost(addr, port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(_sock.get(), SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
		SRPCSignalClass::Instance().toLog(QString("%1 signal connected").arg(objectName()));
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("%1 signal connection failed %2 %3").arg(objectName()).arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_SLOT_Object::read_data()
{
	
	int tmp_bytes = _sock->bytesAvailable();
	static const int read_size = 4;
	QByteArray size_arr;
	while(connected)
	{
		QByteArray tmp_arr = _sock->read(read_size-size_arr.size());
		if (tmp_arr.size() == 0)
		{
			SRPCSignalClass::Instance().toLog(QString("================%1 READ 0 BYTES ERR %2").arg(this->objectName()).arg(_sock->error()));
			//char* tmp_char_buf = new char[read_size];
			//int tmp_ret = _sock->read(tmp_char_buf, read_size);
			//SRPCSignalClass::Instance().toLog(QString("================%1 READ  %2 %3 %3").arg(this->objectName()).arg(QString(QByteArray(tmp_char_buf).toHex().toUpper())).arg(tmp_ret).arg(_sock->error()));
			QThread::currentThread()->msleep(1000);
			return;
		}
		else
		{
			size_arr += tmp_arr;
			SRPCSignalClass::Instance().toLog(QString("%1 read %2 bytes all %3").arg(this->objectName()).arg(tmp_arr.size()).arg(size_arr.size()));
			if (size_arr.size() == read_size)
				break;
		}
		QThread::currentThread()->msleep(200);

	}
	QDataStream tmp_stream(&size_arr, QIODevice::ReadOnly);
	int tmp_size;
	tmp_stream >> tmp_size;
	SRPCSignalClass::Instance().toLog(QString("%1 slot new data %2 %3").arg(this->objectName()).arg(tmp_bytes).arg(tmp_size));
	while(connected)
	{
		tmp_bytes = _sock->bytesAvailable();
		if (tmp_bytes == tmp_size)
			break;
		_sock->waitForReadyRead(500);
	}
	QByteArray tmp_arr3 = _sock->read(_sock->bytesAvailable());
	QDataStream tmp_stream3(&tmp_arr3, QIODevice::ReadOnly);

	QString op_name;
	tmp_stream3 >> op_name;
	if (op_name == "response")
	{
		tmp_stream3 >> res;
		got_res = true;
	}
	if (op_name == "response_return")
	{
		tmp_stream3 >> res;
		tmp_stream3 >> resp_data;
		got_res = true;
		got_data = true;
	}
}

void RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
{
	if (_err != QAbstractSocket::SocketError::SocketTimeoutError)
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::RemoteHostClosedError)
			reconnect_timer.start(200);
	}
}

void RPC_SLOT_Object::reconnect_timer_slot()
{
	SRPCSignalClass::Instance().toLog("reconnect_timer_slot " + QThread::currentThread()->objectName());
	reconnect_timer.stop();
	reconnect_count++;
	connect_to_server();
	if (!connected)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 Reconnect. Attempt %2 failed").arg(this->objectName()).arg(reconnect_count));
		reconnect_timer.start(200);
	}
	else
	{
		SRPCSignalClass::Instance().toLog(QString("%1 Reconnect. Attempt %2 succeded").arg(this->objectName()).arg(reconnect_count));
	}
}

void RPC_SLOT_Object::stop_thread()
{
	thread_stopped = true;
	connected = false;
}

QString RPC_SLOT_Object::get_slots()
{
	QVariantList tmp;
	QString tmp_slots = dynamic_call("QuerySlots()", tmp).toString();
	return tmp_slots;
}

QVariant RPC_SLOT_Object::dynamic_call(QString name, QVariantList& params)
{
	slot_mutex.lock();
	SRPCSignalClass::Instance().toLog("call thr " +QThread::currentThread()->objectName());
	if (!connected)
	{
		SRPCSignalClass::Instance().toLog(QThread::currentThread()->objectName()+" connection lost");
		return QVariant();
	}
	resp_data = params;
	emit dynamic_call_signal(name);
	if (got_res&&got_data)
		params = resp_data;
	QVariant tmp_res = res;
	slot_mutex.unlock();
	return tmp_res;
}

void RPC_SLOT_Object::dynamic_call_slot(QString name)
{
	call_number++;
	SRPCSignalClass::Instance().toLog("slot thr " + QThread::currentThread()->objectName());
	QByteArray tmp_arr;
	QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
	tmp_stream << call_number;
	tmp_stream << name;
	tmp_stream << resp_data;
	SRPCSignalClass::Instance().toLog(QString("%1 slot dynamic_call %2 call_n %3 bytes %4").arg(this->objectName()).arg(name).arg(call_number).arg(tmp_arr.size()));
	QByteArray tmp_arr3;
	QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
	tmp_stream3 << tmp_arr.size();
	_sock->write(tmp_arr3 + tmp_arr);
	if (!_sock->waitForBytesWritten(3000))
	{
		SRPCSignalClass::Instance().toLog(QString("%1 call_n %2 slot dynamic_call write error %3").arg(this->objectName()).arg(call_number).arg(_sock->errorString()));
		res = 1;
		return;
	}
	res = 1;
	got_res = false;
	got_data = false;
	while(!got_res)
	{
		if (_sock->waitForReadyRead(500)||_sock->bytesAvailable())
		{
			read_data();
		}
		QApplication::processEvents();
		if (thread_stopped || (!connected))
		{
			break;
		}
	}

	SRPCSignalClass::Instance().toLog(QString("%1 slot dynamic_call %2 call_n %3 finished").arg(this->objectName()).arg(name).arg(call_number));
}

bool RPC_SLOT_Thread::wait_connected(int _timeout)
{
	for (int i = 0; i< _timeout*10; ++i)
	{
		if ((get_obj()!= SLOT_OBJ_PTR())&&(get_obj()->is_connected()))
		{
			SRPCSignalClass::Instance().toLog(this->objectName() + " wait_connected true");
			return true;
		}
		QThread::currentThread()->msleep(100);
		QApplication::processEvents();
	}
	SRPCSignalClass::Instance().toLog(this->objectName() + " wait_connected false");
	return false;
}

void RPC_SIGNAL_Object::stop_thread()
{
	thread_stopped = true;
	connected = false;
}


void RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
{
	if (_err != QAbstractSocket::SocketError::SocketTimeoutError)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::RemoteHostClosedError)
			reconnect_timer.start(200);

	}
}

void RPC_SIGNAL_Object::connect_signal(QString signal_name, bool _connect)
{
	SRPCSignalClass::Instance().toLog(QString("%1 %2").arg(signal_name).arg(_connect ? "connected" : "disconnected"));
	if (_connect)
	{
		connected_signals << signal_name;
		emit connect_signal_s(signal_name, _connect);
	}
	else
	{
		connected_signals.removeOne(signal_name);
		if (connected_signals.count(signal_name) == 0)
			emit connect_signal_s(signal_name, _connect);
	}
}

void RPC_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
{
	QByteArray tmp_arr2;
	QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
	if (_connect) tmp_stream2 << QString("connect"); else tmp_stream2 << QString("disconnect");
	tmp_stream2 << signal_name;
	QByteArray tmp_arr3;
	QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
	tmp_stream3 << tmp_arr2.size();
	_sock->write(tmp_arr3 + tmp_arr2);
	_sock->waitForBytesWritten(3000);
}

bool RPC_SIGNAL_Thread::wait_connected(int _timeout)
{
	for (int i = 0; i< _timeout*10; ++i)
	{
		if ((get_obj()!= SIGNAL_OBJ_PTR())&&(get_obj()->is_connected()))
		{
			SRPCSignalClass::Instance().toLog(this->objectName() + " wait_connected true");
			return true;
		}
		QThread::currentThread()->msleep(100);
		QApplication::processEvents();
	}
	SRPCSignalClass::Instance().toLog(this->objectName() + " wait_connected false");
	return false;
}
 
void RPC_SIGNAL_Object::reconnect_timer_slot()
{
	reconnect_timer.stop();
	reconnect_count++;
	connect_to_server();
	if (!connected)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 Reconnect. Attempt %2 failed").arg(this->objectName()).arg(reconnect_count));
		reconnect_timer.start(200);
	}
	else
	{
		SRPCSignalClass::Instance().toLog(QString("%1 Reconnect. Attempt %2 succeded").arg(this->objectName()).arg(reconnect_count));

		foreach(const auto& sig, connected_signals)
		{
			send_connect(sig, true);
		}

	}
}

bool SrvData::connect_to_srv()
{
	
	if (!slot_thr->isRunning())
		slot_thr->start();
	if (!slot_thr->wait_connected(3))
			return false;
	if (!signal_thr->isRunning())
		signal_thr->start();
	if (!signal_thr->wait_connected(3))
		return false;

	return true;
}

bool SrvData::connect_to_srv(const QString& ip, int slot_port, int signal_port)
{
	if (!slot_thr->isRunning())
	{
		slot_thr->set_connection_params(ip, slot_port);
		slot_thr->start();
	}
	if (!slot_thr->wait_connected(3))
		return false;

	if (!signal_thr->isRunning())
	{
		signal_thr->set_connection_params(ip, signal_port);
		signal_thr->start();
	}

	if (!signal_thr->wait_connected(3))
		return false;

	return true;
}

ServerInterface::ServerInterface(std::shared_ptr<RPC_SLOT_Thread> _slot_thr_dialog,
	std::shared_ptr<RPC_SLOT_Thread> _slot_thr_auto,
	std::shared_ptr<RPC_SIGNAL_Thread> _signal_thr)
	: slot_thr_dialog(_slot_thr_dialog), slot_thr_auto(_slot_thr_auto), signal_thr(_signal_thr), connected(false)
{
	doc = "";
	slot_doc = "";
}

bool ServerInterface::containsDirective(const QString& dir, bool is_property)
{
	std::shared_ptr<RPC_SLOT_Object> slot_obj = slot_thr_dialog->get_obj();
	if ((!slot_obj) || (!slot_obj->is_connected()))
		return false;
	if (slot_doc == "")
		generateDocs();

	//return doc.contains(is_property ? QString("object->property(\"%1\")").arg(dir) : dir);
	return slot_doc.contains(dir);
}

QString ServerInterface::generateDocs()
{
	std::shared_ptr<RPC_SLOT_Object> slot_obj = slot_thr_dialog->get_obj();
	if ((!slot_obj) || (!slot_obj->is_connected()))
		return "";
	slot_doc = slot_obj->get_slots();
	return slot_doc;
}

QString ServerInterface::getXml()
{
	std::shared_ptr<RPC_SLOT_Object> slot_obj = slot_thr_dialog->get_obj();
	if ((!slot_obj) || (!slot_obj->is_connected()))
		return "";
	if (doc == "")
	{
		QVariantList tmp_empty_list;
		doc = slot_obj->dynamic_call("getXML()", tmp_empty_list).toString();
	}
	return doc;
}

bool ServerInterface::connect_to_srv(const QString& ip, int slot_port, int signal_port)
{
	if (!slot_thr_dialog->isRunning())
	{
		slot_thr_dialog->set_connection_params(ip, slot_port);
		slot_thr_dialog->start();
	}
	if (!slot_thr_dialog->wait_connected(3))
		return false;

	if (!slot_thr_auto->isRunning())
	{
		slot_thr_auto->set_connection_params(ip, slot_port);
		slot_thr_auto->start();
	}
	if (!slot_thr_auto->wait_connected(3))
		return false;


	if (!signal_thr->isRunning())
	{
		signal_thr->set_connection_params(ip, signal_port);
		signal_thr->start();
	}

	if (!signal_thr->wait_connected(3))
		return false;

	//connect(signal_thr->get_obj().get(), SIGNAL(toLog(QString)),
	//	this, SIGNAL(toLog(QString)), Qt::BlockingQueuedConnection);
	//connect(signal_thr->get_obj().get(), SIGNAL(toProtocol(QString)),
	//	this, SIGNAL(toProtocol(QString)), Qt::BlockingQueuedConnection);
	connected = true;
	return true;
}

RPC_SIGNAL_Thread::SIGNAL_OBJ_PTR ServerInterface::get_signal_obj()
{
	return signal_thr->get_obj();
}

void ServerInterface::disconnect_from_srv()
{
	if (signal_thr->isRunning())
	{
		signal_thr->get_obj().get()->stop_thread();
		signal_thr->quit();
		if (!signal_thr->wait(3000))
		{
			SRPCSignalClass::Instance().toLog(this->objectName() +
				"stop server_signal_thr failure");
		}
	}
	if (slot_thr_dialog->isRunning())
	{
		slot_thr_dialog->get_obj().get()->stop_thread();
		slot_thr_dialog->quit();
		if (!slot_thr_dialog->wait(3000))
		{
			SRPCSignalClass::Instance().toLog(this->objectName() +
				"stop server_slot_thr_dialog failure");
		}
	}
	if (slot_thr_auto->isRunning())
	{
		slot_thr_auto->get_obj().get()->stop_thread();
		slot_thr_auto->quit();
		if (!slot_thr_auto->wait(3000))
		{
			SRPCSignalClass::Instance().toLog(this->objectName() +
				"stop server_slot_thr_auto failure");
		}
	}
}

QVariant ServerInterface::dynamicCallDialog(QString name, QVariantList& params)
{
	return slot_thr_dialog->get_obj()->dynamic_call(name, params);
}

QVariant ServerInterface::dynamicCallAuto(QString name, QVariantList& params)
{
	if (!name.contains(")"))
		name += "()";
	return slot_thr_auto->get_obj()->dynamic_call(name, params);
}