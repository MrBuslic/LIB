#include "rpc_header.h"
void RPC_PARSER::form_srv_cpp()
{
	QFile out_file(target_path + server_name + "_socket_rpc.cpp");
	
	if (!out_file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	
	QTextStream out(&out_file);
	
	
	out << QString("	#include \"%1_socket_rpc.h\"\n").arg(server_name);
	out << "\n";
	out << QString("int %1_Socket_RPC_SLOT_Object::obj_num = 0;\n").arg(server_name);
	out << QString("int %1_Socket_RPC_SIGNAL_Object::obj_num = 0;\n").arg(server_name);
	out << QString("int %1_Socket_RPC_SIGNAL_Object::call_number = 0;\n").arg(server_name);
	out << QString("int %1_Socket_RPC_SLOT_Thread::obj_num = 0;\n").arg(server_name);


	out << "\n";
	out << QString("	%1_Socket_RPC_SIGNAL_Thread::%1_Socket_RPC_SIGNAL_Thread() : QThread()\n").arg(server_name);
	out << "	{\n";
	out << QString("		setObjectName(\"%1_Socket_RPC_SIGNAL_Thread\");\n").arg(server_name);
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SIGNAL_Thread::run()\n").arg(server_name);
	out << "	{\n";
	out << QString("		rpc_srv = new %1_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);\n").arg(server_name);
	out << "		rpc_srv->set_app(app);\n";
	out << QString("		SRPCSignalClass::Instance().toLog(\"%1 signal thread started\");\n").arg(server_name);
	out << "		exec();\n";
	out << "	}\n";
	out << "\n";
	out << QString("	%1_Socket_RPC_SIGNAL_Server::%1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)\n").arg(server_name);
	out << "	{\n";
	out << "		rpc_server = new QTcpServer;\n";
	out << "		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));\n";
	out << "		rpc_server->listen(((_conn_ip == \"\") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);\n";
	out << "		SRPCSignalClass::Instance().toLog(QString(\"signal server started listen ip %1 port %2\").arg(_conn_ip).arg(_conn_port));\n";
	out << "\n";
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SIGNAL_Server::tcp_slot()\n").arg(server_name);
	out << "	{\n";
	out << QString("		SRPCSignalClass::Instance().toLog(\"%1 signal client connected\");\n").arg(server_name);
	out << QString("		std::shared_ptr<%1_Socket_RPC_SIGNAL_Object> tmp_obj(new %1_Socket_RPC_SIGNAL_Object);\n").arg(server_name);
	out << "		tmp_obj->set_app(app);\n";
	out << "		tmp_obj->set_socket(rpc_server->nextPendingConnection());\n";
	out << "		rpc_objects << tmp_obj;\n";
	out << "	}\n";
	out << "\n";
	out << QString("	%1_Socket_RPC_SLOT_Server_Thread::%1_Socket_RPC_SLOT_Server_Thread() : QThread()\n").arg(server_name);
	out << "	{\n";
	out << "		setObjectName(\"Socket_RPC_SLOT_Server_Thread\");\n";
	out << "	}\n";
	out << "\n";
	out << QString("	%1_Socket_RPC_SLOT_Server::%1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, %2* _app) : QTcpServer(), app(_app)\n").arg(server_name).arg(class_name);
	out << "	{\n";
	out << "		listen(((_conn_ip == \"\") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);\n";
	out << "		SRPCSignalClass::Instance().toLog(QString(\"slot server started listen ip %1 port %2\").arg(_conn_ip).arg(_conn_port));\n";
	out << "	}\n";
	out << "\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SLOT_Server_Thread::run()\n").arg(server_name);
	out << "	{\n";
	out << QString("		rpc_srv = new %1_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);\n").arg(server_name);
	out << QString("		SRPCSignalClass::Instance().toLog(\"%1 slot thread started\");\n").arg(server_name);
	out << "		exec();\n";
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SLOT_Thread::run()\n").arg(server_name);
	out << "	{\n";
	out << QString("		rpc_obj = std::shared_ptr<%1_Socket_RPC_SLOT_Object>(new %1_Socket_RPC_SLOT_Object(app, socketDescriptor));\n").arg(server_name);
	out << "		exec();\n";
	out << "	}\n";
	out << "\n";
	out << QString("	%1_Socket_RPC_SLOT_Thread::%1_Socket_RPC_SLOT_Thread(%2* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)\n").arg(server_name).arg(class_name);
	out << "	{\n";
	out << QString("	setObjectName(QString(\"%1_Socket_RPC_SLOT_Thread_%2\").arg(obj_num++));\n").arg(server_name).arg("%1");

	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)\n").arg(server_name);
	out << "	{\n";
	out << QString("		SRPCSignalClass::Instance().toLog(\"%1 slot client connected\");\n").arg(server_name);
	out << QString("		std::shared_ptr<%1_Socket_RPC_SLOT_Thread> tmp_obj(new %1_Socket_RPC_SLOT_Thread(app, socketDescriptor));\n").arg(server_name);
	out << "		tmp_obj->start();\n";
	out << "		rpc_objects << tmp_obj;\n";
	out << "	}\n";
	out << "\n";
	out << QString("	%1_Socket_RPC_SLOT_Object::%1_Socket_RPC_SLOT_Object(%2* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)\n").arg(server_name).arg(class_name);
	out << "	{\n";
	out << QString("	setObjectName(QString(\"%1_SLOT_Object_%2\").arg(obj_num++));\n").arg(server_name).arg("%1");
	out << QString("		operators_map[\"QuerySlots()\"] = &%1_Socket_RPC_SLOT_Object::QuerySlots;\n").arg(server_name);
	out << "		///////////////////////////////////////////////////////////////////////\n";
	for (int i = 0; i < slot_list.length(); ++i)
	{
		QStringList param_list;
		for (int j=0; j < slot_list.at(i)._params.length(); ++j)
			param_list << slot_list.at(i)._params.at(j).param_type;
		out << QString("		operators_map[\"%1(%2)\"] = &%3_Socket_RPC_SLOT_Object::%1;\n").arg(slot_list.at(i).slot_name).arg(param_list.join(", ")).arg(server_name);
	}
	out << "		///////////////////////////////////////////////////////////////////////\n";
	out << "		///////////////////////////////////////////////////////////////////////\n";
	for (int i = 0; i < prop_list.length(); ++i)
	{
		out << QString("		operators_map[\"%1()\"] = &%2_Socket_RPC_SLOT_Object::%3;\n").arg(prop_list.at(i).prop_name).arg(server_name).arg(prop_list.at(i).prop_name);
	}

	out << "		rpc_socket = new QTcpSocket();\n";
	out << "		rpc_socket->setSocketDescriptor(socketDescriptor);\n";
	out << "		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));\n";
	out << "		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));\n";

	out << "	}\n";
	out << "\n";
	out << QString("	%1_Socket_RPC_SIGNAL_Object::%1_Socket_RPC_SIGNAL_Object() : QObject()\n").arg(server_name);
	out << "	{\n";
	out << QString("		setObjectName(QString(\"%1_SIGNAL_Object_%2\").arg(obj_num++));\n").arg(server_name).arg("%1");
	out << "		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);\n";

	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)\n").arg(server_name);
	out << "	{\n";
	out << "		QMutexLocker locker(&signal_mutex);\n";
	out << "		emit send_signal(_arr);\n";
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)\n").arg(server_name);
	out << "	{\n";
	out << "		SRPCSignalClass::Instance().toLog(QString(\"%1 SLOT SOCK ERROR!!! %2\").arg(this->objectName()).arg(_err));\n";
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)\n").arg(server_name);
	out << "	{\n";
	out << "		rpc_socket = _rpc_socket;\n";
	out << "		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));\n";
	out << "		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));\n";
	out << "	}\n";
	out << "\n";

	out << QString("	void %1_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)\n").arg(server_name);
	out << "	{\n";
	out << "		SRPCSignalClass::Instance().toLog(QString(\"%1 SIGNAL SOCK ERROR!!! %2\").arg(this->objectName()).arg(_err));\n";
	out << "		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)\n";
	out << "			return;\n";
	for (int i = 0; i < signal_list.length(); ++i)
	{
		QStringList param_list;
		for (int j = 0; j < signal_list.at(i)._params.length(); ++j)
			param_list << signal_list.at(i)._params.at(j).param_type;
		out << QString("		disconnect(app, SIGNAL(%1(%2)), this, SLOT(%1(%2)));\n").arg(signal_list.at(i).slot_name).arg(param_list.join(", "));
	}
	out << "	}\n";

	out << QString("	void %1_Socket_RPC_SIGNAL_Object::set_app(%2* _app)\n").arg(server_name).arg(class_name);
	out << "	{\n";
	out << "		app = _app;\n";
	for (int i = 0; i < signal_list.length(); ++i)
	{
		QStringList param_list;
		for (int j=0; j < signal_list.at(i)._params.length(); ++j)
			param_list << signal_list.at(i)._params.at(j).param_type;
		out << QString("		connect(app, SIGNAL(%1(%2)), this, SLOT(%1(%2)), Qt::DirectConnection);\n").arg(signal_list.at(i).slot_name).arg(param_list.join(", "));
		out << QString("		data_map.insert(\"%1(%2)\", std::shared_ptr<SignalData>(new SignalData()));\n").arg(signal_list.at(i).slot_name).arg(param_list.join(", "));
	}
	out << "\n";
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SLOT_Object::read_data()\n").arg(server_name);
	out << "	{\n";
	out << "		//LARGE_INTEGER _freq;\n";
	out << "		//LARGE_INTEGER tmp1;\n";
	out << "		//LARGE_INTEGER tmp2;\n";

	out << "		int tmp_size;\n";
	out << "		int tmp_bytes = rpc_socket->bytesAvailable();\n";
	out << "		if (tmp_bytes < 4)\n";
	out << "			return;\n";
	out << "		QByteArray tmp_size_arr = rpc_socket->read(4);\n";
	out << "		QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);\n";
	out << "		tmp_size_stream >> tmp_size;\n";
	out << "		while (1)\n";
	out << "		{\n";
	out << "			tmp_bytes = rpc_socket->bytesAvailable();\n";
	out << "			if (tmp_bytes >= tmp_size)\n";
	out << "			break;\n";
	out << "			rpc_socket->waitForReadyRead(500);\n";
	out << "		}\n";

	out << "		SRPCSignalClass::Instance().toLog(QString(\" %1 new data %2 bytes\").arg(objectName()).arg(tmp_size));\n";
	out << "		QByteArray tmp_arr = rpc_socket->read(tmp_size);\n";
	//out << QString("		SRPCSignalClass::Instance().toLog(QString(\"\%1 new data\").arg(objectName()));\n");
	//out << "		//QueryPerformanceFrequency(&_freq);\n";
	//out << "		//QueryPerformanceCounter(&tmp1);\n";
	//out << "		QByteArray tmp_arr = rpc_socket->read(rpc_socket->bytesAvailable());\n";
	out << "		QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);\n";
	out << "		int call_n;\n";
	out << "		tmp_stream >> call_n;\n";
	out << "		QString op_name;\n";
	out << "		tmp_stream >> op_name;\n";
	out << QString("		SRPCSignalClass::Instance().toLog(QString(\"%1 op_name %2 call_n %3\").arg(objectName()).arg(op_name).arg(call_n));\n");
	out << "		OPERATORS_MAP::iterator op_itr = operators_map.find(op_name);\n";
	out << "		QVariant res = 1;\n";
	out << "		with_return = false;\n";
	out << "		QVariantList var_list;\n";
	out << "		tmp_stream >> var_list;\n";
	out << "		if (op_itr != operators_map.end())\n";
	out << "			res = (this->*op_itr.value())(var_list);\n";
	out << "		//QueryPerformanceCounter(&tmp2);\n";
	out << "		//double tmp_time = (tmp2.QuadPart-tmp1.QuadPart)*1e6/_freq.QuadPart;\n";
	out << "		//qDebug() << tmp_time;\n";
	out << "		QByteArray tmp_arr2;\n";
	out << "		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);\n";
	out << "		if (!with_return)\n";
	out << "		{\n";
	out << "			tmp_stream2 << QString(\"response\");\n";
	out << "			tmp_stream2 << res;\n";
	out << "		}\n";
	out << "		else\n";
	out << "		{\n";
	out << "			tmp_stream2 << QString(\"response_return\");\n";
	out << "			tmp_stream2 << res;\n";
	out << "			tmp_stream2 << var_list;\n";
	out << "		}\n";
	out << "		QByteArray tmp_arr3;\n";
	out << "		QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);\n";
	out << "		tmp_stream3 << tmp_arr2.size();\n";
	out << "		rpc_socket->write(tmp_arr3+tmp_arr2);\n";
	out << "		for (int i = 0; i<3; ++i)\n";
	out << "		{\n";
	out << "			if (rpc_socket->waitForBytesWritten(3000))\n";
	out << "				break; \n";
	out << "			else\n";
	out << "				SRPCSignalClass::Instance().toLog(QString(\" == == == == == == == == == == == == == = %1 response wait failed %2\").arg(objectName()).arg(rpc_socket->errorString()));\n";
	out << "		}\n";
	out << "		SRPCSignalClass::Instance().toLog(QString(\" %1 %2 call_n %3 response sent %4 %5 %6\").arg(objectName()).arg(op_name).arg(call_n).arg(tmp_arr2.size()).arg(tmp_arr3.size()).arg(tmp_arr3.data())); \n";
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)\n").arg(server_name);
	out << "	{\n";
	out << "		rpc_socket->write(*_arr);\n";
	out << "		rpc_socket->waitForBytesWritten(3000);\n";
	out << "	}\n";
	out << "\n";
	out << QString("	void %1_Socket_RPC_SIGNAL_Object::read_data()\n").arg(server_name);
	out << "	{\n";
	out << "		int tmp_size;\n";
	out << "		while (rpc_socket->bytesAvailable())\n";
	out << "		{\n";
	out << "			int tmp_bytes = rpc_socket->bytesAvailable();\n";
	out << "			while (tmp_bytes < 4)\n";
	out << "			{\n";
	out << "				rpc_socket->waitForReadyRead(100);\n";
	out << "				tmp_bytes = rpc_socket->bytesAvailable();\n";
	out << "			}\n";
	out << "			QByteArray tmp_size_arr = rpc_socket->read(4);\n";
	out << "			QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);\n";
	out << "			tmp_size_stream >> tmp_size;\n";
	out << "			while (1)\n";
	out << "			{\n";
	out << "				tmp_bytes = rpc_socket->bytesAvailable();\n";
	out << "				if (tmp_bytes >= tmp_size)\n";
	out << "					break;\n";
	out << "				rpc_socket->waitForReadyRead(100);\n";
	out << "			}\n";
	out << "			QByteArray tmp_arr = rpc_socket->read(tmp_size);\n";
	out << "			QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);\n";
	out << "			QVariantList signal_data;\n";
	out << "			QString signal_name;\n";
	out << "			tmp_stream >> signal_name;\n";
	out << "			if (!data_map.contains(signal_name))\n";
	out << "				return;\n";
	out << "			if (signal_name == \"connect\")\n";
	out << "			{\n";
	out << "				tmp_stream >> signal_name;\n";
	out << "				if (!data_map.contains(signal_name))\n";
	out << "					return;\n";
	out << "				SRPCSignalClass::Instance().toLog(QString(\"%1 connect signal %2\").arg(objectName()).arg(signal_name));\n";
	out << "				data_map[signal_name]->signal_needed = true;\n";
	out << "			}\n";
	out << "			else\n";
	out << "			if (signal_name == \"disconnect\")\n";
	out << "			{\n";
	out << "				tmp_stream >> signal_name;\n";
	out << "				if (!data_map.contains(signal_name))\n";
	out << "					return;\n";
	out << "				SRPCSignalClass::Instance().toLog(QString(\"%1 disconnect signal %2\").arg(objectName()).arg(signal_name));\n";
	out << "				data_map[signal_name]->signal_needed = false;\n";
	out << "			}\n";
	out << "			else\n";
	out << "			{\n";
	out << "				if (!data_map.contains(signal_name))\n";
	out << "					return;\n";
	out << "				auto& descriptor = *data_map[signal_name].get();\n";
	out << "				SRPCSignalClass::Instance().toLog(QString(\"%1 signal %2 received data\").arg(objectName()).arg(signal_name));\n";
	out << "				if (signal_name.toLocal8Bit().size() != tmp_size)\n";
	out << "					tmp_stream >> signal_data;\n";
	out << "				descriptor.signal_data = signal_data;\n";
	out << "//				data_map[signal_name]->cond.wakeAll();\n";
	out << "				descriptor.mutex.unlock();\n";
	out << "			}\n";
	out << "		}\n";

	out << "	}\n";
	out << "	/////////////////////////////////////////////////////////////////////////////////////////////////////////\n";
	out << "	/////////////////////////////////////////////////////////////////////////////////////////////////////////\n";
	out << "	/////////////////////////////////////////////////////////////////////////////////////////////////////////\n";
	out << "	/////////////////////////////////////////////////////////////////////////////////////////////////////////\n";
	out << "\n";
	for (int i = 0; i < signal_list.length(); ++i)
	{
		QStringList param_list;
		QStringList param_list_type_only;
		bool need_return = false;
		for (int j=0; j < signal_list.at(i)._params.length(); ++j)
		{
			param_list << signal_list.at(i)._params.at(j).param_type+" "+signal_list.at(i)._params.at(j).param_name;
			param_list_type_only << signal_list.at(i)._params.at(j).param_type;
			if (signal_list.at(i)._params.at(j).param_type.contains("&"))
				need_return = true;
		}
		QString signal_params = QString("%1(%2)").arg(signal_list.at(i).slot_name).arg(param_list_type_only.join(", "));
		QString signal_params_name = QString("%1(%2)").arg(signal_list.at(i).slot_name).arg(param_list.join(", "));
		out << QString("	void %1_Socket_RPC_SIGNAL_Object::%2\n").arg(server_name).arg(signal_params_name);
		out << "	{\n";
		out << QString("		auto& descriptor = *data_map[\"%1\"].get();\n").arg(signal_params);
		out << "		if (!descriptor.signal_needed)\n";
		out << "			return;\n";
		out << "		QByteArray tmp_arr;\n";
		out << "		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);\n";
		out << QString("		tmp_stream << QString(\"%1\");\n").arg(signal_params);

		out << "		tmp_stream << (++call_number);\n";
		out << QString("		SRPCSignalClass::Instance().toLog(QString(\"%1 from thread %2") + QString(" send_signal %1 ").arg(signal_list.at(i).slot_name) + QString(" call_number %3\").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));\n");
		for (int k = 0; k < signal_list.at(i)._params.length(); ++k)
		{
			out << QString("		tmp_stream << %1;\n").arg(signal_list.at(i)._params.at(k).param_name);
			out << QString("		SRPCSignalClass::Instance().toLog(QString(\"%1 ").arg(signal_list.at(i).slot_name) +QString(" call_number %2 ")  + QString("%1 = ").arg(signal_list.at(i)._params.at(k).param_name) +  QString(" %1") + QString("\").arg(RPCSignalClass::QVariantToString(%1)).arg(call_number));\n").arg(signal_list.at(i)._params.at(k).param_name);
		}
		out << "		QByteArray tmp_arr2;\n";
		out << "		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);\n";
		out << "		tmp_stream2 << tmp_arr.size();\n";
		out << "		tmp_arr2 += tmp_arr;\n";
		out << "		descriptor.mutex.lock();\n";
		out << "		send_signal_func(&tmp_arr2);\n";
		out << QString("		SRPCSignalClass::Instance().toLog(QString(\"%1") + QString(" send_signal %1 sended\").arg(objectName()));\n").arg(signal_list.at(i).slot_name);
		out << "		descriptor.mutex.lock();\n";
		out << "		descriptor.mutex.unlock();\n";

		if (need_return)
		{
			for (int k = 0; k < signal_list.at(i)._params.length(); ++k)
			{
				QString tmp_type_str = signal_list.at(i)._params.at(k).param_type;
				if (tmp_type_str.contains("&"))
				{
					tmp_type_str.chop(1);
					out << QString("		%1 = data_map[\"%2\"]->signal_data.at(%3)%4;\n").arg(signal_list.at(i)._params.at(k).param_name).arg(signal_params).arg(k).arg(type_convert_map[tmp_type_str]);
				}
			}
		}
		out << QString("		SRPCSignalClass::Instance().toLog(QString(\"%1") + QString(" send_signal %1 finished\").arg(objectName()));\n").arg(signal_list.at(i).slot_name);
		out << "	}\n";

	}

	out << "	/////////////////////////////////////////////////////////////////////////////////////////////////////////\n";
	out << "	/////////////////////////////////////////////////////////////////////////////////////////////////////////\n";
	out << QString("	QVariant %1_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)\n").arg(server_name);
	out << "	{\n";
	out << "		QString tmp_string;\n";
	out << "		int _count = operators_map.keys().count();\n";
	out << "		for (int i = 0; i < _count; ++i)\n";
	out << "			tmp_string += operators_map.keys().at(i);\n";
	out << "		return tmp_string;\n";
	out << "	}\n";
	out << "	/////////////////////////////////////////////////////////////////////////////////////////////////////////\n";
	out << "\n";


	for (int i = 0; i < slot_list.length(); ++i)
	{
		out << QString("	QVariant %1_Socket_RPC_SLOT_Object::%2(QVariantList& _values)\n").arg(server_name).arg(slot_list.at(i).slot_name);
		out << "	{\n";
		out << "		try\n";
		out << "		{\n";
		QStringList param_str_list;
		if (!slot_list.at(i)._params.isEmpty())
			out << QString("			SRPCSignalClass::Instance().toLog(QString(\"%1 _values = %2\").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));\n");
		for (int j = 0; j < slot_list.at(i)._params.length(); ++j)
		{
			param_str_list << slot_list.at(i)._params.at(j).param_name;
			QString tmp_type = slot_list.at(i)._params.at(j).param_type;
			if (tmp_type.contains("&"))
				tmp_type.chop(1);
//			out << QString("			%1 %2 = _values.at(%3)%4;\n").arg(tmp_type).arg(slot_list.at(i)._params.at(j).param_name).arg(j).arg(type_convert_map[tmp_type]);
			out << QString("			%1 %2 = _values.at(%3).value<%1>();\n").arg(tmp_type).arg(slot_list.at(i)._params.at(j).param_name).arg(j);
		}
		if (slot_list.at(i).slot_type == "void")
		{
			out << QString("			app->%1(%2);\n").arg(slot_list.at(i).slot_name).arg(param_str_list.join(", "));
		}
		else
			out << QString("			%1 res = app->%2(%3);\n").arg(slot_list.at(i).slot_type).arg(slot_list.at(i).slot_name).arg(param_str_list.join(", "));

		bool with_return = false;

		for (int j = 0; j < slot_list.at(i)._params.length(); ++j)
		{
			if (slot_list.at(i)._params.at(j).param_type.contains("&"))
			{
				out << QString("			_values[%1] = %2;\n").arg(j).arg(slot_list.at(i)._params.at(j).param_name);
				out << QString("			SRPCSignalClass::Instance().toLog(QString(\"%3 %1 = %4\").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[%2])));\n").arg(slot_list.at(i)._params.at(j).param_name).arg(j).arg("%1", "%2");
				with_return = true;
			}
		}

		if (with_return)
			out << "			with_return = true;\n";
		if (slot_list.at(i).slot_type == "void")
		{
			out << "			return 0;\n";
		}
		else
		{
			out << QString("			SRPCSignalClass::Instance().toLog(QString(\"%1 return = %2\").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));\n");
			out << "			return res;\n";

		}

		out << "		}\n";
		if (exception_signal.isEmpty())
			out << "		catch(const std::exception &)\n";
		else
			out << "		catch(const std::exception &err)\n";
		out << "		{\n";
		if (!exception_signal.isEmpty())
			out << QString("			app->%1_send(err.what());\n").arg(exception_signal);
		out << QString("			return %1;\n").arg(type_default_map[slot_list.at(i).slot_type]);
		out << "		}\n";
		out << "		catch(...)\n";
		out << "		{\n";
		if (!exception_signal.isEmpty())
			out << QString("			app->%1_send(\"Неизвестное исключение\");\n").arg(exception_signal);
		out << QString("			return %1;\n").arg(type_default_map[slot_list.at(i).slot_type]);
		out << "		}\n";




		out << "	}\n";
	}
	out << "		///////////////////////////////////////////////////////////////////////\n";
	out << "		///////////////////////////////////////////////////////////////////////\n";
	for (int i = 0; i < prop_list.length(); ++i)
	{
		out << QString("	QVariant %1_Socket_RPC_SLOT_Object::%2(QVariantList& _values)\n").arg(server_name).arg(prop_list.at(i).prop_name);
		out << "	{\n";
		out << QString("		return app->%1();\n").arg(prop_list.at(i).slot_name);
		out << "	}\n";
	}
	
	//out << "	QVariant Socket_RPC_SLOT_Object::connect_to_monitor(QVariantList& _values)\n";
	//out << "	{\n";
	//out << "		return app->connect_to_monitor();\n";
	//out << "	}\n";
	//out << "	QVariant Socket_RPC_SLOT_Object::ZAPIS_AB_TPO(QVariantList& _values)\n";
	//out << "	{\n";
	//out << "		int A = _values.at(0).toInt();\n";
	//out << "		int P_A = _values.at(1).toInt();\n";
	//out << "		QVariantList SD1 = _values.at(2).toList();\n";
	//out << "		return app->ZAPIS_AB_TPO(A,P_A,SD1);\n";
	//out << "	}\n";
	//out << "\n";
	out << "\n";
}
