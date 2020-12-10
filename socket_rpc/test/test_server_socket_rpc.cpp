	#include "test_server_socket_rpc.h"

int test_server_Socket_RPC_SLOT_Object::obj_num = 0;
int test_server_Socket_RPC_SIGNAL_Object::obj_num = 0;
int test_server_Socket_RPC_SIGNAL_Object::call_number = 0;
int test_server_Socket_RPC_SLOT_Thread::obj_num = 0;

	test_server_Socket_RPC_SIGNAL_Thread::test_server_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("test_server_Socket_RPC_SIGNAL_Thread");
	}

	void test_server_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new test_server_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("test_server signal thread started");
		exec();
	}

	test_server_Socket_RPC_SIGNAL_Server::test_server_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void test_server_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("test_server signal client connected");
		std::shared_ptr<test_server_Socket_RPC_SIGNAL_Object> tmp_obj(new test_server_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	test_server_Socket_RPC_SLOT_Server_Thread::test_server_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	test_server_Socket_RPC_SLOT_Server::test_server_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, TestServer* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void test_server_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new test_server_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("test_server slot thread started");
		exec();
	}

	void test_server_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<test_server_Socket_RPC_SLOT_Object>(new test_server_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	test_server_Socket_RPC_SLOT_Thread::test_server_Socket_RPC_SLOT_Thread(TestServer* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("test_server_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void test_server_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("test_server slot client connected");
		std::shared_ptr<test_server_Socket_RPC_SLOT_Thread> tmp_obj(new test_server_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	test_server_Socket_RPC_SLOT_Object::test_server_Socket_RPC_SLOT_Object(TestServer* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("test_server_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &test_server_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["int_no_return(int)"] = &test_server_Socket_RPC_SLOT_Object::int_no_return;
		operators_map["string_no_return(QString)"] = &test_server_Socket_RPC_SLOT_Object::string_no_return;
		operators_map["int_return()"] = &test_server_Socket_RPC_SLOT_Object::int_return;
		operators_map["double_sum_return(double, double, double&)"] = &test_server_Socket_RPC_SLOT_Object::double_sum_return;
		operators_map["string_return()"] = &test_server_Socket_RPC_SLOT_Object::string_return;
		operators_map["int_return_reference(int&)"] = &test_server_Socket_RPC_SLOT_Object::int_return_reference;
		operators_map["string_return_refernce(QString&)"] = &test_server_Socket_RPC_SLOT_Object::string_return_refernce;
		operators_map["int_sum(int, int)"] = &test_server_Socket_RPC_SLOT_Object::int_sum;
		operators_map["SLOZHENIE_CELOE(int, int)"] = &test_server_Socket_RPC_SLOT_Object::SLOZHENIE_CELOE;
		operators_map["SLOZHENIE_VESSHESTVENNOE(double, double, double&)"] = &test_server_Socket_RPC_SLOT_Object::SLOZHENIE_VESSHESTVENNOE;
		operators_map["MASSIV_CELYX(QVariantList, double&)"] = &test_server_Socket_RPC_SLOT_Object::MASSIV_CELYX;
		operators_map["OZHIDANIE(int)"] = &test_server_Socket_RPC_SLOT_Object::OZHIDANIE;
		operators_map["get_tm_data(int, QVariant&)"] = &test_server_Socket_RPC_SLOT_Object::get_tm_data;
		operators_map["ZAPISAT_TM(int, int)"] = &test_server_Socket_RPC_SLOT_Object::ZAPISAT_TM;
		operators_map["getXML()"] = &test_server_Socket_RPC_SLOT_Object::getXML;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	test_server_Socket_RPC_SIGNAL_Object::test_server_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("test_server_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void test_server_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void test_server_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void test_server_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void test_server_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(string_msg(QString)), this, SLOT(string_msg(QString)));
		disconnect(app, SIGNAL(int_msg(int)), this, SLOT(int_msg(int)));
		disconnect(app, SIGNAL(int_return_signal(int&)), this, SLOT(int_return_signal(int&)));
		disconnect(app, SIGNAL(toLog(QString)), this, SLOT(toLog(QString)));
		disconnect(app, SIGNAL(toProtocol(QString)), this, SLOT(toProtocol(QString)));
	}
	void test_server_Socket_RPC_SIGNAL_Object::set_app(TestServer* _app)
	{
		app = _app;
		connect(app, SIGNAL(string_msg(QString)), this, SLOT(string_msg(QString)), Qt::DirectConnection);
		data_map.insert("string_msg(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(int_msg(int)), this, SLOT(int_msg(int)), Qt::DirectConnection);
		data_map.insert("int_msg(int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(int_return_signal(int&)), this, SLOT(int_return_signal(int&)), Qt::DirectConnection);
		data_map.insert("int_return_signal(int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLog(QString)), this, SLOT(toLog(QString)), Qt::DirectConnection);
		data_map.insert("toLog(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toProtocol(QString)), this, SLOT(toProtocol(QString)), Qt::DirectConnection);
		data_map.insert("toProtocol(QString)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void test_server_Socket_RPC_SLOT_Object::read_data()
	{
		//LARGE_INTEGER _freq;
		//LARGE_INTEGER tmp1;
		//LARGE_INTEGER tmp2;
		int tmp_size;
		int tmp_bytes = rpc_socket->bytesAvailable();
		if (tmp_bytes < 4)
			return;
		QByteArray tmp_size_arr = rpc_socket->read(4);
		QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
		tmp_size_stream >> tmp_size;
		while (1)
		{
			tmp_bytes = rpc_socket->bytesAvailable();
			if (tmp_bytes >= tmp_size)
			break;
			rpc_socket->waitForReadyRead(500);
		}
		SRPCSignalClass::Instance().toLog(QString(" %1 new data %2 bytes").arg(objectName()).arg(tmp_size));
		QByteArray tmp_arr = rpc_socket->read(tmp_size);
		QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
		int call_n;
		tmp_stream >> call_n;
		QString op_name;
		tmp_stream >> op_name;
		SRPCSignalClass::Instance().toLog(QString("%1 op_name %2 call_n %3").arg(objectName()).arg(op_name).arg(call_n));
		OPERATORS_MAP::iterator op_itr = operators_map.find(op_name);
		QVariant res = 1;
		with_return = false;
		QVariantList var_list;
		tmp_stream >> var_list;
		if (op_itr != operators_map.end())
			res = (this->*op_itr.value())(var_list);
		//QueryPerformanceCounter(&tmp2);
		//double tmp_time = (tmp2.QuadPart-tmp1.QuadPart)*1e6/_freq.QuadPart;
		//qDebug() << tmp_time;
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		if (!with_return)
		{
			tmp_stream2 << QString("response");
			tmp_stream2 << res;
		}
		else
		{
			tmp_stream2 << QString("response_return");
			tmp_stream2 << res;
			tmp_stream2 << var_list;
		}
		QByteArray tmp_arr3;
		QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
		tmp_stream3 << tmp_arr2.size();
		rpc_socket->write(tmp_arr3+tmp_arr2);
		for (int i = 0; i<3; ++i)
		{
			if (rpc_socket->waitForBytesWritten(3000))
				break; 
			else
				SRPCSignalClass::Instance().toLog(QString(" == == == == == == == == == == == == == = %1 response wait failed %2").arg(objectName()).arg(rpc_socket->errorString()));
		}
		SRPCSignalClass::Instance().toLog(QString(" %1 %2 call_n %3 response sent %4 %5 %6").arg(objectName()).arg(op_name).arg(call_n).arg(tmp_arr2.size()).arg(tmp_arr3.size()).arg(tmp_arr3.data())); 
	}

	void test_server_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void test_server_Socket_RPC_SIGNAL_Object::read_data()
	{
		int tmp_size;
		while (rpc_socket->bytesAvailable())
		{
			int tmp_bytes = rpc_socket->bytesAvailable();
			while (tmp_bytes < 4)
			{
				rpc_socket->waitForReadyRead(100);
				tmp_bytes = rpc_socket->bytesAvailable();
			}
			QByteArray tmp_size_arr = rpc_socket->read(4);
			QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
			tmp_size_stream >> tmp_size;
			while (1)
			{
				tmp_bytes = rpc_socket->bytesAvailable();
				if (tmp_bytes >= tmp_size)
					break;
				rpc_socket->waitForReadyRead(100);
			}
			QByteArray tmp_arr = rpc_socket->read(tmp_size);
			QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
			QVariantList signal_data;
			QString signal_name;
			tmp_stream >> signal_name;
			if (signal_name == "connect")
			{
				tmp_stream >> signal_name;
				if (!data_map.contains(signal_name))
					return;
				SRPCSignalClass::Instance().toLog(QString("%1 connect signal %2").arg(objectName()).arg(signal_name));
				data_map[signal_name]->signal_needed = true;
			}
			else
			if (signal_name == "disconnect")
			{
				tmp_stream >> signal_name;
				if (!data_map.contains(signal_name))
					return;
				SRPCSignalClass::Instance().toLog(QString("%1 disconnect signal %2").arg(objectName()).arg(signal_name));
				data_map[signal_name]->signal_needed = false;
			}
			else
			{
				if (!data_map.contains(signal_name))
					return;
				auto& descriptor = *data_map[signal_name].get();
				SRPCSignalClass::Instance().toLog(QString("%1 signal %2 received data").arg(objectName()).arg(signal_name));
				if (signal_name.toLocal8Bit().size() != tmp_size)
					tmp_stream >> signal_data;
				descriptor.signal_data = signal_data;
//				data_map[signal_name]->cond.wakeAll();
				descriptor.mutex.unlock();
			}
		}
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	void test_server_Socket_RPC_SIGNAL_Object::string_msg(QString _msg)
	{
		auto& descriptor = *data_map["string_msg(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("string_msg(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal string_msg  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << _msg;
		SRPCSignalClass::Instance().toLog(QString("string_msg  call_number %2 _msg =  %1").arg(RPCSignalClass::QVariantToString(_msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal string_msg sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal string_msg finished").arg(objectName()));
	}
	void test_server_Socket_RPC_SIGNAL_Object::int_msg(int _msg)
	{
		auto& descriptor = *data_map["int_msg(int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("int_msg(int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal int_msg  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << _msg;
		SRPCSignalClass::Instance().toLog(QString("int_msg  call_number %2 _msg =  %1").arg(RPCSignalClass::QVariantToString(_msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal int_msg sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal int_msg finished").arg(objectName()));
	}
	void test_server_Socket_RPC_SIGNAL_Object::int_return_signal(int& ret_int)
	{
		auto& descriptor = *data_map["int_return_signal(int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("int_return_signal(int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal int_return_signal  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << ret_int;
		SRPCSignalClass::Instance().toLog(QString("int_return_signal  call_number %2 ret_int =  %1").arg(RPCSignalClass::QVariantToString(ret_int)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal int_return_signal sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		ret_int = data_map["int_return_signal(int&)"]->signal_data.at(0).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal int_return_signal finished").arg(objectName()));
	}
	void test_server_Socket_RPC_SIGNAL_Object::toLog(QString message)
	{
		auto& descriptor = *data_map["toLog(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toLog(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toLog  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("toLog  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLog sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLog finished").arg(objectName()));
	}
	void test_server_Socket_RPC_SIGNAL_Object::toProtocol(QString message)
	{
		auto& descriptor = *data_map["toProtocol(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toProtocol(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toProtocol  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("toProtocol  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocol sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocol finished").arg(objectName()));
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant test_server_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant test_server_Socket_RPC_SLOT_Object::int_no_return(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _a = _values.at(0).value<int>();
			app->int_no_return(_a);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::string_no_return(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString _str = _values.at(0).value<QString>();
			app->string_no_return(_str);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::int_return(QVariantList& _values)
	{
		try
		{
			int res = app->int_return();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::double_sum_return(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double _a = _values.at(0).value<double>();
			double _b = _values.at(1).value<double>();
			double _c = _values.at(2).value<double>();
			app->double_sum_return(_a, _b, _c);
			_values[2] = _c;
			SRPCSignalClass::Instance().toLog(QString("%1 _c = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::string_return(QVariantList& _values)
	{
		try
		{
			QString res = app->string_return();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return QString();
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return QString();
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::int_return_reference(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _a = _values.at(0).value<int>();
			app->int_return_reference(_a);
			_values[0] = _a;
			SRPCSignalClass::Instance().toLog(QString("%1 _a = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::string_return_refernce(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString _str = _values.at(0).value<QString>();
			app->string_return_refernce(_str);
			_values[0] = _str;
			SRPCSignalClass::Instance().toLog(QString("%1 _str = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::int_sum(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _a = _values.at(0).value<int>();
			int _b = _values.at(1).value<int>();
			app->int_sum(_a, _b);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::SLOZHENIE_CELOE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int B = _values.at(1).value<int>();
			int res = app->SLOZHENIE_CELOE(A, B);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::SLOZHENIE_VESSHESTVENNOE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double A = _values.at(0).value<double>();
			double B = _values.at(1).value<double>();
			double C = _values.at(2).value<double>();
			int res = app->SLOZHENIE_VESSHESTVENNOE(A, B, C);
			_values[2] = C;
			SRPCSignalClass::Instance().toLog(QString("%1 C = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::MASSIV_CELYX(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList arr = _values.at(0).value<QVariantList>();
			double result = _values.at(1).value<double>();
			int res = app->MASSIV_CELYX(arr, result);
			_values[1] = result;
			SRPCSignalClass::Instance().toLog(QString("%1 result = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::OZHIDANIE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MS = _values.at(0).value<int>();
			int res = app->OZHIDANIE(MS);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::get_tm_data(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int tm_code = _values.at(0).value<int>();
			QVariant tm_data = _values.at(1).value<QVariant>();
			int res = app->get_tm_data(tm_code, tm_data);
			_values[1] = tm_data;
			SRPCSignalClass::Instance().toLog(QString("%1 tm_data = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::ZAPISAT_TM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int tm_code = _values.at(0).value<int>();
			int value = _values.at(1).value<int>();
			int res = app->ZAPISAT_TM(tm_code, value);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant test_server_Socket_RPC_SLOT_Object::getXML(QVariantList& _values)
	{
		try
		{
			QString res = app->getXML();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocol_send(err.what());
			return QString();
		}
		catch(...)
		{
			app->toProtocol_send("Неизвестное исключение");
			return QString();
		}
	}
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////

