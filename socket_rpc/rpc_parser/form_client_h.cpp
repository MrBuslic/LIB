#include "rpc_header.h"

void RPC_PARSER::form_client_h()
{
	QFile out_file(target_path + server_name + "_rpc.h");
	
	if (!out_file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	
	QTextStream out(&out_file);
	out << QString("#ifndef %1_RPC_H\n").arg(server_name.toUpper());
	out << QString("#define %1_RPC_H\n").arg(server_name.toUpper());
	out << "#include \"socket_rpc.h\"\n";
	out << "\n";
	out << "\n";
	out << QString("class RPC_%1_SLOT_Object : public RPC_SLOT_Object\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	RPC_%1_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName(\"%1_slot_obj\");}\n").arg(server_name);
	out << "	virtual void connect_to_server();\n";
	out << "	////////////////////////////////////\n";
	out << "public slots:\n";
	for (int i = 0; i < slot_list.length(); ++i)
	{
		
		QStringList param_str_list;
		for (int j = 0; j < slot_list.at(i)._params.length(); ++j)
		{
			QString tmp_param_str;
			if (slot_list.at(i)._params.at(j).param_prefix != "")
				tmp_param_str += slot_list.at(i)._params.at(j).param_prefix + " ";
			tmp_param_str += slot_list.at(i)._params.at(j).param_type + " ";
			tmp_param_str += slot_list.at(i)._params.at(j).param_name;
			param_str_list << tmp_param_str;
		}
		out << QString("	%1 %2(%3);\n").arg(slot_list.at(i).slot_type).arg(slot_list.at(i).slot_name).arg(param_str_list.join(", "));
	}
	out << "	////////////////////////////////////\n";
	for (int i = 0; i < prop_list.length(); ++i)
	{
		out << QString("	%1 %2();\n").arg(prop_list.at(i).prop_type).arg(prop_list.at(i).prop_name);
	}
	//out << "	void getLastError(QString& errstr);\n";
	out << "};\n";
	out << "\n";
	out << QString("class RPC_%1_SLOT_Thread : public RPC_SLOT_Thread\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	RPC_%1_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName(\"%1_slot_thr\");}\n").arg(server_name);
	out << "	void run();\n";
	out << QString("	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_%1_SLOT_Object>(rpc_obj);}\n").arg(server_name);
	out << QString("	std::shared_ptr<RPC_%1_SLOT_Object> get_%1_obj() {return rpc_obj;}\n").arg(server_name);
	out << "private:\n";
	out << QString("	std::shared_ptr<RPC_%1_SLOT_Object> rpc_obj;\n").arg(server_name);
	out << "\n";
	out << "};\n";
	out << "\n";
	out << QString("class RPC_%1_SIGNAL_Object : public RPC_SIGNAL_Object\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	RPC_%1_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)\n").arg(server_name);
	out << "	{\n";
	out << QString("		this->QObject::setObjectName(\"%1_signal_obj\");\n").arg(server_name);
	out << "		connect(this, SIGNAL(connect_signal(QString, bool)), this, SLOT(send_connect(QString, bool)), Qt::BlockingQueuedConnection); \n";
	out << "	}\n";
	out << "	virtual void connect_to_server();\n";
	out << "public slots:\n";
	out << "	void read_data();\n";
	out << "	void send_connect(QString signal_name, bool _connect);\n";
	out << "protected:\n";
	out << "	void connectNotify(const QMetaMethod & signal);\n";
	out << "	void disconnectNotify(const QMetaMethod & signal);\n";
	out << "signals:\n";
	out << "	void connect_signal(QString signal_name, bool _connect);\n";
	for (int i = 0; i < signal_list.length(); ++i)
	{
		QStringList param_str_list;
		for (int j = 0; j < signal_list.at(i)._params.length(); ++j)
		{
			QString tmp_param_str;
			//if (signal_list.at(i)._params.at(j).param_prefix != "")
			//	tmp_param_str += signal_list.at(i)._params.at(j).param_prefix + " ";
			tmp_param_str += signal_list.at(i)._params.at(j).param_type + " ";
			tmp_param_str += signal_list.at(i)._params.at(j).param_name;
			param_str_list << tmp_param_str;
		}
		out << QString("	%1 %2(%3);\n").arg(signal_list.at(i).slot_type).arg(signal_list.at(i).slot_name).arg(param_str_list.join(", "));
	}

	//out << "	void toLogList(QVariantList message_list);\n";
	//out << "	void toProtocolList(QVariantList message_list);\n";
	out << "};\n";
	out << "\n";
	out << QString("class RPC_%1_SIGNAL_Thread : public RPC_SIGNAL_Thread\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	RPC_%1_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName(\"%1_signal_thr\");}\n").arg(server_name);
	out << "	void run();\n";
	out << QString("	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_%1_SIGNAL_Object>(rpc_obj);}\n").arg(server_name);
	out << "private:\n";
	out << QString("	std::shared_ptr<RPC_%1_SIGNAL_Object> rpc_obj;\n").arg(server_name);
	out << "};\n";
	out << "\n";
	out << "#endif\n";

}