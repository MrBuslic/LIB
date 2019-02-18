#include "rpc_header.h"

void RPC_PARSER::form_client_cpp()
{
	QFile out_file(target_path + server_name + "_rpc.cpp");
	
	if (!out_file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	
	QTextStream out(&out_file);
	
	out << QString("#include \"%1_rpc.h\"\n").arg(server_name);
	out << "\n";
	out << QString("void RPC_%1_SLOT_Object::connect_to_server()\n").arg(server_name);
	out << "{\n";
	out << QString("	SRPCSignalClass::Instance().toLog(QString(\"%1 slot connecting").arg(server_name)+ " %1 %2\").arg(addr).arg(port));\n";
	out << "	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);\n";
	out << "	_sock->connectToHost(addr,port);\n";
	out << "	if (_sock->waitForConnected(3000))\n";
	out << "	{\n";
	out << "		connected = true;\n";
	out << QString("		SRPCSignalClass::Instance().toLog(\"%1 slot connected\");\n").arg(server_name);
	out << "	}\n";
	out << "	else\n";
	out << "	{\n";
	out << "		connected = false;\n";
	out << QString("		SRPCSignalClass::Instance().toLog(QString(\"%1 slot connection failed ").arg(server_name) + "%1 %2\").arg(_sock->error()).arg(_sock->errorString()));\n";
	out << "	}\n";
	out << "}\n";
	out << "\n";
	out << QString("void RPC_%1_SIGNAL_Object::connect_to_server()\n").arg(server_name);
	out << "{\n";
	out << QString("	SRPCSignalClass::Instance().toLog(QString(\"%1 signal connecting ").arg(server_name) + "%1 %2\").arg(addr).arg(port));\n";
	out << "	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);\n";
	out << "	_sock->connectToHost(addr,port);\n";
	out << "	if (_sock->waitForConnected(3000))\n";
	out << "	{\n";
	out << "		connected = true;\n";
	out << "		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));\n";
	out << QString("		SRPCSignalClass::Instance().toLog(\"%1 signal connected\");\n").arg(server_name);
	out << "	}\n";
	out << "	else\n";
	out << "	{\n";
	out << "		connected = false;\n";
	out << QString("		SRPCSignalClass::Instance().toLog(QString(\"%1 signal connection failed").arg(server_name) + " %1 %2\").arg(_sock->error()).arg(_sock->errorString()));\n";
	out << "	}\n";
	out << "}\n";
	out << "\n";
	out << QString("void RPC_%1_SLOT_Thread::run()\n").arg(server_name);
	out << "{\n";
	out << QString("	rpc_obj = std::shared_ptr<RPC_%1_SLOT_Object>(new RPC_%1_SLOT_Object(addr, port));\n").arg(server_name);
	out << "	rpc_obj->connect_to_server();\n";
	out << "	exec();\n";
	out << "}\n";
	out << "\n";
	out << QString("void RPC_%1_SIGNAL_Thread::run()\n").arg(server_name);
	out << "{\n";
	out << QString("	rpc_obj = std::shared_ptr<RPC_%1_SIGNAL_Object>(new RPC_%1_SIGNAL_Object(addr, port));\n").arg(server_name);
	out << "	rpc_obj->connect_to_server();\n";
	out << "	exec();\n";
	out << "}\n";
	out << "\n";
	out << QString("void RPC_%1_SIGNAL_Object::send_connect(QString signal_name, bool _connect)\n").arg(server_name);
	out << "{\n";
	out << "	QByteArray tmp_arr2;\n";
	out << "	QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);\n";
	out << "	if (_connect) tmp_stream2 << QString(\"connect\"); else tmp_stream2 << QString(\"disconnect\");\n";
	out << "	tmp_stream2 << signal_name;\n";
	out << "	QByteArray tmp_arr3;\n";
	out << "	QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);\n";
	out << "	tmp_stream3 << tmp_arr2.size();\n";
	out << "	_sock->write(tmp_arr3 + tmp_arr2);\n";
	out << "	_sock->waitForBytesWritten(3000);\n";
	out << "}\n";
	out << "\n";
	out << QString("void RPC_%1_SIGNAL_Object::connectNotify(const QMetaMethod & signal)\n").arg(server_name);
	out << "{\n";
	for (int i = 0; i < signal_list.length(); ++i)
	{
		if (i != 0)
			out << "	else\n";
		QStringList param_list;
		for (int j = 0; j < signal_list.at(i)._params.length(); ++j)
			param_list << signal_list.at(i)._params.at(j).param_type;
		QString signal_params = QString("%1(%2)").arg(signal_list.at(i).slot_name).arg(param_list.join(", "));
		out << QString("	if (signal == QMetaMethod::fromSignal(&RPC_%1_SIGNAL_Object::%2)) {\n").arg(server_name).arg(signal_list.at(i).slot_name);
		out << QString("		SRPCSignalClass::Instance().toLog(\"%1 connected\");\n").arg(signal_list.at(i).slot_name);
			out << QString("		emit connect_signal(\"%1\", true);\n").arg(signal_params);
			out << "	}\n";

	}
	out << "}\n";
	out << "\n";
	out << QString("void RPC_%1_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)\n").arg(server_name);
	out << "{\n";
	for (int i = 0; i < signal_list.length(); ++i)
	{
		if (i != 0)
			out << "	else\n";
		QStringList param_list;
		for (int j = 0; j < signal_list.at(i)._params.length(); ++j)
			param_list << signal_list.at(i)._params.at(j).param_type;
		QString signal_params = QString("%1(%2)").arg(signal_list.at(i).slot_name).arg(param_list.join(", "));
		out << QString("	if (signal == QMetaMethod::fromSignal(&RPC_%1_SIGNAL_Object::%2)) {\n").arg(server_name).arg(signal_list.at(i).slot_name);
		out << QString("		SRPCSignalClass::Instance().toLog(\"%1 disconnected\");\n").arg(signal_list.at(i).slot_name);
		out << QString("		//emit connect_signal(\"%1\", false);\n").arg(signal_params);
		out << "	}\n";

	}
	out << "}\n";
	out << "\n";
	out << QString("void RPC_%1_SIGNAL_Object::read_data()\n").arg(server_name);
	out << "{\n";
	//out << QString("	SRPCSignalClass::Instance().toLog(\"%1 signal new data\");\n").arg(server_name);
	//out << "	QByteArray tmp_arr = _sock->read(_sock->bytesAvailable());\n";

	out << "	int tmp_size;\n";
	out << "	while (_sock->bytesAvailable())\n";
	out << "	{\n";
	out << "		int tmp_bytes = _sock->bytesAvailable();\n";
	out << "		while (tmp_bytes < 4)\n";
	out << "		{\n";
	out << "			_sock->waitForReadyRead(100);\n";
	out << "			tmp_bytes = _sock->bytesAvailable();\n";
	out << "		}\n";
	out << "		QByteArray tmp_size_arr = _sock->read(4);\n";
	out << "		QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);\n";
	out << "		tmp_size_stream >> tmp_size;\n";
	out << "		while (1)\n";
	out << "		{\n";
	out << "			tmp_bytes = _sock->bytesAvailable();\n";
	out << "			if (tmp_bytes >= tmp_size)\n";
	out << "				break;\n";
	out << "			_sock->waitForReadyRead(500);\n";
	out << "		}\n";
	out << "		SRPCSignalClass::Instance().toLog(QString(\"\%1 signal new data \%2 bytes\").arg(objectName()).arg(tmp_size));\n";
	out << "		QByteArray tmp_arr = _sock->read(tmp_size);\n";

	out << "		QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);\n";
	out << "		while(!tmp_stream.atEnd())\n";
	out << "		{\n";
	out << "			QString op_name;\n";
	out << "			tmp_stream >> op_name;\n";
	out << "			int call_number;\n";
	out << "			tmp_stream >> call_number;\n";


	out << "\n";
	out << QString("			SRPCSignalClass::Instance().toLog(\"%1 new signal \" + op_name);\n").arg(server_name);
	out << "\n";

	for (int i = 0; i < signal_list.length(); ++i)
	{
		
		QStringList param_str_list;
		QStringList param_str_list2;
		for (int j = 0; j < signal_list.at(i)._params.length(); ++j)
		{
			QString tmp_param_str;
			//if (signal_list.at(i)._params.at(j).param_prefix != "")
			//	tmp_param_str += signal_list.at(i)._params.at(j).param_prefix + " ";
			tmp_param_str += signal_list.at(i)._params.at(j).param_type;
			param_str_list << tmp_param_str;
			param_str_list2 << signal_list.at(i)._params.at(j).param_name;
		}
		out << QString("			if (op_name == \"%1(%2)\")\n").arg(signal_list.at(i).slot_name).arg(param_str_list.join(", "));
		out << "			{\n";
		bool need_return = false;
		for (int j = 0; j < signal_list.at(i)._params.length(); ++j)
		{
			QString tmp_type = signal_list.at(i)._params.at(j).param_type;
			if (tmp_type.contains("&"))
			{
				tmp_type.chop(1);
				need_return = true;
			}
			out << QString("				%1 %2;\n").arg(tmp_type).arg(signal_list.at(i)._params.at(j).param_name);
			out << QString("				tmp_stream >> %1;\n").arg(signal_list.at(i)._params.at(j).param_name);
			out << QString("				SRPCSignalClass::Instance().toLog(\"%1 \" + op_name +\" call_number \"+ QString::number(call_number) + \" %2 = \"+RPCSignalClass::QVariantToString(%2));\n").arg(server_name).arg(signal_list.at(i)._params.at(j).param_name);

		}
		out << QString("				emit %1(%2);\n").arg(signal_list.at(i).slot_name).arg(param_str_list2.join(", "));
		out << "				QByteArray tmp_arr2;\n";
		out << "				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);\n";
		out << "				tmp_stream2 << op_name;\n";
		if (need_return)
		{
			out << "				QVariantList return_list;\n";
			for (int j = 0; j < signal_list.at(i)._params.length(); ++j)
				out << QString("				return_list << QVariant(%1);\n").arg(signal_list.at(i)._params.at(j).param_name);
			out << "				tmp_stream2 << return_list;\n";
		}
		out << "				QByteArray tmp_arr3;\n";
		out << "				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);\n";
		out << "				tmp_stream3 << tmp_arr2.size();\n";
		out << "				_sock->write(tmp_arr3 + tmp_arr2);\n";
		out << "				_sock->waitForBytesWritten(3000);\n";
		out << QString("				SRPCSignalClass::Instance().toLog(\"%1 signal finished \" + op_name +\" call_number \"+ QString::number(call_number));\n").arg(server_name);
		out << "			}\n";
	}


	//out << "		if (op_name == "toLogList(QVariantList)")\n";
	//out << "		{\n";
	//out << "			QVariantList message_list;\n";
	//out << "			tmp_stream >> message_list;\n";
	//out << "			emit toLogList(message_list);\n";
	//out << "		}\n";
	out << "		}\n";
	out << "	}\n";
	out << "}\n";
	out << "\n";
	out << "/////////////////////////////////////////////////////////////////////////////////////\n";
	out << "/////////////////////////////////////////////////////////////////////////////////////\n";
	out << "/////////////////////////////////////////////////////////////////////////////////////\n";
	out << "\n";

	for (int i = 0; i < slot_list.length(); ++i)
	{
		bool with_ret = false;
		QStringList param_str_list;
		QStringList param_str_list2;
		for (int j = 0; j < slot_list.at(i)._params.length(); ++j)
		{
			QString tmp_param_str;
			const param_struct& tmp_param = slot_list.at(i)._params.at(j);
			if (tmp_param.param_prefix != "")
				tmp_param_str += tmp_param.param_prefix + " ";
			tmp_param_str += tmp_param.param_type + " ";
			tmp_param_str += tmp_param.param_name;
			param_str_list << tmp_param_str;
			param_str_list2 << tmp_param.param_type;
			if (tmp_param.param_type.contains("&") && (tmp_param.param_prefix != "const"))
				with_ret = true;
		}
		out << QString("%1 RPC_%2_SLOT_Object::%3(%4)\n").arg(slot_list.at(i).slot_type).arg(server_name).arg(slot_list.at(i).slot_name).arg(param_str_list.join(", "));
		out << "{\n";
		if (slot_list.at(i).slot_type == "int")
			out << "	if(!connected) return 1;\n";
		out << "	QVariantList tmp_list;\n";
		if (with_ret || (slot_list.at(i).slot_type != "void"))
			out << "	QString tmp_ret_params;\n";
		for (int j = 0; j < slot_list.at(i)._params.length(); ++j)
		{
			out << QString("	tmp_list << QVariant(%1);\n").arg(slot_list.at(i)._params.at(j).param_name);
		}
		out << QString("	SRPCSignalClass::Instance().toLog(QString(\"%1 dynamic_call %2 %3\").arg(RPCSignalClass::QVariantToString(tmp_list)));\n").arg(server_name).arg(slot_list.at(i).slot_name).arg("%1");
		out << QString("	dynamic_call(\"%1(%2)\", tmp_list);\n").arg(slot_list.at(i).slot_name).arg(param_str_list2.join(", "));
		//out << QString("	SRPCSignalClass::Instance().toLog(\"%1 dynamic_call finished call %2\");\n").arg(server_name).arg(slot_list.at(i).slot_name);
		for (int j = 0; j < slot_list.at(i)._params.length(); ++j)
		{
			QString tmp_type = slot_list.at(i)._params.at(j).param_type;
			if (tmp_type.contains("&") && (slot_list.at(i)._params.at(j).param_prefix != "const"))
			{
				tmp_type.chop(1);
				out << QString("	%1 = tmp_list.at(%2)%3;\n").arg(slot_list.at(i)._params.at(j).param_name).arg(j).arg(type_convert_map[tmp_type]);
				out << QString("	tmp_ret_params += \" %1=\"+RPCSignalClass::QVariantToString(tmp_list.at(%2));\n").arg(slot_list.at(i)._params.at(j).param_name).arg(j);
			}
		}
		if (slot_list.at(i).slot_type != "void")
			out << QString("	tmp_ret_params += \" return=\"+RPCSignalClass::QVariantToString(res);\n");
		if (with_ret || (slot_list.at(i).slot_type != "void"))
			out << QString("	SRPCSignalClass::Instance().toLog(QString(\"%1 dynamic_call finished %2 %3\").arg(tmp_ret_params));\n").arg(server_name).arg(slot_list.at(i).slot_name).arg("%1");
		else
			out << QString("	SRPCSignalClass::Instance().toLog(\"%1 dynamic_call finished %2\");\n").arg(server_name).arg(slot_list.at(i).slot_name);
		if (slot_list.at(i).slot_type != "void")
			out << QString("	return res%1;\n").arg(type_convert_map[slot_list.at(i).slot_type]);
		out << "}\n";

	}
	out << "\n";
	out << "/////////////////////////////////////////////////////////////////////////////////////\n";
	out << "/////////////////////////////////////////////////////////////////////////////////////\n";
	out << "/////////////////////////////////////////////////////////////////////////////////////\n";
	out << "\n";

	for (int i = 0; i < prop_list.length(); ++i)
	{

		out << QString("%1 RPC_%2_SLOT_Object::%3()\n").arg(prop_list.at(i).prop_type).arg(server_name).arg(prop_list.at(i).prop_name);
		out << "{\n";
		out << "	QVariantList tmp_list;\n";
		out << QString("	SRPCSignalClass::Instance().toLog(\"%1 dynamic_call %2\");\n").arg(server_name).arg(prop_list.at(i).prop_name);
		out << QString("	dynamic_call(\"%1()\", tmp_list);\n").arg(prop_list.at(i).prop_name);
		out << QString("	SRPCSignalClass::Instance().toLog(\"%1 dynamic_call finished %2\");\n").arg(server_name).arg(prop_list.at(i).prop_name);
		if (prop_list.at(i).prop_type != "void")
			out << QString("	return res%1;\n").arg(type_convert_map[prop_list.at(i).prop_type]);
		out << "}\n";

	}


	//out << "void RPC_monitor_SLOT_Object::timeStamp(QString& tim_str)\n";
	//out << "{\n";
	//out << "	QVariantList tmp_list;\n";
	//out << "	tmp_list << tim_str;\n";
	//out << "	dynamic_call("timeStamp(QString&)", tmp_list);\n";
	//out << "	tim_str = tmp_list.at(0).toString();\n";
	//out << "}\n";

}