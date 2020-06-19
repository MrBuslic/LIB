#include "rpc_header.h"
#include <QFileInfo>
void RPC_PARSER::form_srv_h()
{
	QFile out_file(target_path + server_name + "_socket_rpc.h");

	if (!out_file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;

	QTextStream out(&out_file);
	out << QString("#ifndef %1_SOCKET_RPC_H\n").arg(server_name.toUpper());
	out << QString("#define %1_SOCKET_RPC_H\n").arg(server_name.toUpper());
	out << "\n";
	out << "#include <QObject>\n";
	out << "#include <QString>\n";
	out << "#include <QTcpServer>\n";
	out << "#include <QTcpSocket>\n";
	out << QString("#include \"%1\"\n").arg(QFileInfo(source_file).fileName());
	out << "\n";
	out << "#include <QWidget>\n";
	out << "#include <QTextEdit>\n";
	out << "#include <QWaitCondition>\n";
	out << "\n";
	out << "#include \"rpc_loger.h\"\n";
	out << "#include \"socket_rpc.h\"\n";
	//out << "#include <loki/Singleton.h>\n";
	//out << "\n";
	//out << "#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> S##x;\n";
	//out << "\n";
	//out << "\n";
	//out << "class RPCSignalClass : public QObject, public boost::noncopyable\n";
	//out << "{\n";
	//out << "	Q_OBJECT\n";
	//out << "public:\n";
	//out << "	RPCSignalClass() : QObject() {}\n";
	//out << "	void toLog(QString _str) {emit _toLog(_str);}\n";
	//out << "signals:\n";
	//out << "	void _toLog(QString _str);\n";
	//out << "};\n";
	//out << "\n";
	//out << "SINGLETON_DEF(RPCSignalClass);\n";
	//out << "\n";
	////////////////////
	//out << "class LogWidget : public QWidget\n";
	//out << "{\n";
	//out << "	Q_OBJECT\n";
	//out << "public:\n";
	//out << "	LogWidget() : QWidget() \n";
	//out << "	{\n";
	//out << "		edit = new QTextEdit(this);\n";
	//out << "		edit->setFixedSize(490, 490);\n";
	//out << "		connect(&SRPCSignalClass::Instance(), SIGNAL(rpc_toLog(QString)), edit, SLOT(append(QString)));\n";
	//out << "		setFixedSize(500, 500);\n";
	//out << "	}\n";
	//out << "	QTextEdit* edit;\n";
	//out << "};\n";


	//out << "struct SignalData\n";
	//out << "{\n";
	//out << "	SignalData() : signal_needed(false) {}\n";
	//out << "	SignalData(const SignalData&) {}\n";
	//out << "	QWaitCondition cond;\n";
	//out << "	QMutex mutex;\n";
	//out << "	QVariantList signal_data;\n";
	//out << "	bool signal_needed;\n";
	//out << "};\n";
	out << QString("class %1_Socket_RPC_SIGNAL_Object : public QObject\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	%1_Socket_RPC_SIGNAL_Object();\n").arg(server_name);
	out << QString("	~%1_Socket_RPC_SIGNAL_Object()\n").arg(server_name);
	out << "	{\n";
	out << "	}\n";
	out << QString("	void set_app(%1* _app);\n").arg(class_name);
	out << "\n";
	out << "	void set_socket(QTcpSocket* _rpc_socket);\n";
	out << "signals:\n";
	out << "	void send_signal(QByteArray* _arr);\n";
	out << "public slots:\n";
	for (int i = 0; i < signal_list.length(); ++i)
	{
		QStringList param_list;
		for (int j=0; j < signal_list.at(i)._params.length(); ++j)
			param_list << signal_list.at(i)._params.at(j).param_type+" "+signal_list.at(i)._params.at(j).param_name;
		out << QString("	%1 %2(%3);\n").arg(signal_list.at(i).slot_type).arg(signal_list.at(i).slot_name).arg(param_list.join(", "));
	}
	out << "\n";
	out << "	void send_signal_slot(QByteArray* _arr);\n";
	out << "	void read_data();\n";
	out << "	void sock_error(QAbstractSocket::SocketError _err);\n";
	out << "private:\n";
	out << "	void send_signal_func(QByteArray* _arr);\n";
	out << "	QTcpSocket* rpc_socket;\n";
	out << "	QMutex signal_mutex;\n";
	out << QString("	%1* app;\n").arg(class_name);
	out << "	static int obj_num;\n";
	/// -- Номер вызова слота;
	out << "	static int call_number;\n";
	out << "	QMap<QString, std::shared_ptr<SignalData> > data_map;\n";
	out << "};\n";
	out << "\n";
	out << "\n";
	out << QString("class %1_Socket_RPC_SIGNAL_Server : public QObject\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	%1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);\n").arg(server_name);
	out << QString("	void set_app(%1* _app)\n").arg(class_name);
	out << "	{\n";
	out << "		app = _app;\n";
	out << "	}\n";
	out << "public slots:\n";
	out << "	void tcp_slot();\n";
	out << "private:\n";
	out << "	QTcpServer* rpc_server;\n";
	out << QString("	%1* app;\n").arg(class_name);
	out << QString("	QList<std::shared_ptr<%1_Socket_RPC_SIGNAL_Object> > rpc_objects;\n").arg(server_name);
	out << "};\n";
	out << "\n";
	out << QString("class %1_Socket_RPC_SIGNAL_Thread : public QThread\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	%1_Socket_RPC_SIGNAL_Thread();\n").arg(server_name);
	out << QString("	void set_app(%1* _app)\n").arg(class_name);
	out << "	{\n";
	out << "		app = _app;\n";
	out << "	}\n";
	out << "	void set_params(QString _conn_ip, int _conn_port)\n";
	out << "	{\n";
	out << "		conn_ip = _conn_ip;\n";
	out << "		conn_port = _conn_port;\n";
	out << "	}\n";
	out << "	void run();\n";
	out << "private:\n";
	out << QString("	%1_Socket_RPC_SIGNAL_Server* rpc_srv;\n").arg(server_name);
	out << QString("	%1* app;\n").arg(class_name);
	out << "	QString conn_ip;\n";
	out << "	int conn_port;\n";
	out << "};\n";
	out << "\n";
	out << QString("class %1_Socket_RPC_SLOT_Object : public QObject\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	%1_Socket_RPC_SLOT_Object(%2* _app, int socketDescriptor);\n").arg(server_name).arg(class_name);
	out << QString("	~%1_Socket_RPC_SLOT_Object()\n").arg(server_name);
	out << "	{\n";
	out << "	}\n";
	out << QString("	typedef QVariant (%1_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);\n").arg(server_name);
	out << "	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;\n";
	out << "public:\n";
	out << "	QVariant QuerySlots(QVariantList& _values);\n";
	for (int i = 0; i < slot_list.length(); ++i)
	{
		out << QString("	QVariant %1(QVariantList& _values);\n").arg(slot_list.at(i).slot_name);
	}
	for (int i = 0; i < prop_list.length(); ++i)
	{
		out << QString("	QVariant %1(QVariantList& _values);\n").arg(prop_list.at(i).prop_name);
	}
	out << "public slots:\n";
	out << "	void read_data();\n";
	out << "	void sock_error(QAbstractSocket::SocketError _err);\n";
	out << "private:\n";
	out << "	OPERATORS_MAP operators_map;\n";
	out << "	QTcpSocket* rpc_socket;\n";
	out << QString("	%1* app;\n").arg(class_name);
	out << "	bool with_return;\n";
	out << "	static int obj_num;\n";
	out << "};\n";
	out << "\n";
	out << QString("class %1_Socket_RPC_SLOT_Thread : public QThread\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	%1_Socket_RPC_SLOT_Thread(%2* _app, int _socketDescriptor);\n").arg(server_name).arg(class_name);
	out << "	void run();\n";
	out << QString("	std::shared_ptr<%1_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }\n").arg(server_name);
	out << "private:\n";
	out << QString("	std::shared_ptr<%1_Socket_RPC_SLOT_Object> rpc_obj;\n").arg(server_name);
	out << QString("	%1* app;\n").arg(class_name);
	out << "	int socketDescriptor;\n";
	out << "	static int obj_num;\n";
	out << "};\n";
	out << "\n";
	out << QString("class %1_Socket_RPC_SLOT_Server : public QTcpServer\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	%1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, %2* _app);\n").arg(server_name).arg(class_name);
	out << "protected:\n";
	out << "	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;\n";
	out << "private:\n";
	out << QString("	%1* app;\n").arg(class_name);
	out << QString("	QList<std::shared_ptr<%1_Socket_RPC_SLOT_Thread> > rpc_objects;\n").arg(server_name);
	out << "};\n";
	out << "\n";
	out << QString("class %1_Socket_RPC_SLOT_Server_Thread : public QThread\n").arg(server_name);
	out << "{\n";
	out << "	Q_OBJECT\n";
	out << "public:\n";
	out << QString("	%1_Socket_RPC_SLOT_Server_Thread();\n").arg(server_name);
	out << QString("	void set_app(%1* _app)\n").arg(class_name);
	out << "	{\n";
	out << "		app = _app;\n";
	out << "	}\n";
	out << "	void set_params(QString _conn_ip, int _conn_port)\n";
	out << "	{\n";
	out << "		conn_ip = _conn_ip;\n";
	out << "		conn_port = _conn_port;\n";
	out << "	}\n";
	out << "	void run();\n";
	out << "private:\n";
	out << QString("	%1_Socket_RPC_SLOT_Server* rpc_srv;\n").arg(server_name);
	out << QString("	%1* app;\n").arg(class_name);
	out << "	QString conn_ip;\n";
	out << "	int conn_port;\n";
	out << "\n";
	out << "};\n";
	out << "#endif\n";


	out_file.close();
	
	
		return;

}