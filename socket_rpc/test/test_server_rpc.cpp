#include "test_server_rpc.h"

void RPC_test_server_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("test_server slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("test_server slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("test_server slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_test_server_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("test_server signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("test_server signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("test_server signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_test_server_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_test_server_SLOT_Object>(new RPC_test_server_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_test_server_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_test_server_SIGNAL_Object>(new RPC_test_server_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_test_server_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_test_server_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::string_msg)) {
		SRPCSignalClass::Instance().toLog("string_msg connected");
		emit connect_signal("string_msg(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::int_msg)) {
		SRPCSignalClass::Instance().toLog("int_msg connected");
		emit connect_signal("int_msg(int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::int_return_signal)) {
		SRPCSignalClass::Instance().toLog("int_return_signal connected");
		emit connect_signal("int_return_signal(int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::toLog)) {
		SRPCSignalClass::Instance().toLog("toLog connected");
		emit connect_signal("toLog(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::toProtocol)) {
		SRPCSignalClass::Instance().toLog("toProtocol connected");
		emit connect_signal("toProtocol(QString)", true);
	}
}

void RPC_test_server_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::string_msg)) {
		SRPCSignalClass::Instance().toLog("string_msg disconnected");
		//emit connect_signal("string_msg(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::int_msg)) {
		SRPCSignalClass::Instance().toLog("int_msg disconnected");
		//emit connect_signal("int_msg(int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::int_return_signal)) {
		SRPCSignalClass::Instance().toLog("int_return_signal disconnected");
		//emit connect_signal("int_return_signal(int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::toLog)) {
		SRPCSignalClass::Instance().toLog("toLog disconnected");
		//emit connect_signal("toLog(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test_server_SIGNAL_Object::toProtocol)) {
		SRPCSignalClass::Instance().toLog("toProtocol disconnected");
		//emit connect_signal("toProtocol(QString)", false);
	}
}

void RPC_test_server_SIGNAL_Object::read_data()
{
	int tmp_size;
	while (_sock->bytesAvailable())
	{
		int tmp_bytes = _sock->bytesAvailable();
		while (tmp_bytes < 4)
		{
			_sock->waitForReadyRead(100);
			tmp_bytes = _sock->bytesAvailable();
		}
		QByteArray tmp_size_arr = _sock->read(4);
		QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
		tmp_size_stream >> tmp_size;
		while (1)
		{
			tmp_bytes = _sock->bytesAvailable();
			if (tmp_bytes >= tmp_size)
				break;
			_sock->waitForReadyRead(500);
		}
		SRPCSignalClass::Instance().toLog(QString("%1 signal new data %2 bytes").arg(objectName()).arg(tmp_size));
		QByteArray tmp_arr = _sock->read(tmp_size);
		QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
		while(!tmp_stream.atEnd())
		{
			QString op_name;
			tmp_stream >> op_name;
			int call_number;
			tmp_stream >> call_number;

			SRPCSignalClass::Instance().toLog("test_server new signal " + op_name);

			if (op_name == "string_msg(QString)")
			{
				QString _msg;
				tmp_stream >> _msg;
				SRPCSignalClass::Instance().toLog("test_server " + op_name +" call_number "+ QString::number(call_number) + " _msg = "+RPCSignalClass::QVariantToString(_msg));
				emit string_msg(_msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "int_msg(int)")
			{
				int _msg;
				tmp_stream >> _msg;
				SRPCSignalClass::Instance().toLog("test_server " + op_name +" call_number "+ QString::number(call_number) + " _msg = "+RPCSignalClass::QVariantToString(_msg));
				emit int_msg(_msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "int_return_signal(int&)")
			{
				int ret_int;
				tmp_stream >> ret_int;
				SRPCSignalClass::Instance().toLog("test_server " + op_name +" call_number "+ QString::number(call_number) + " ret_int = "+RPCSignalClass::QVariantToString(ret_int));
				emit int_return_signal(ret_int);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QVariantList return_list;
				return_list << QVariant(ret_int);
				tmp_stream2 << return_list;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLog(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("test_server " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toLog(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocol(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("test_server " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocol(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_test_server_SLOT_Object::int_no_return(int _a)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_a);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call int_no_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_no_return(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("test_server dynamic_call finished int_no_return");
}
void RPC_test_server_SLOT_Object::string_no_return(QString _str)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_str);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call string_no_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("string_no_return(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("test_server dynamic_call finished string_no_return");
}
int RPC_test_server_SLOT_Object::int_return()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call int_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_return()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished int_return %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_test_server_SLOT_Object::double_sum_return(double _a, double _b, double& _c)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_a);
	tmp_list << QVariant(_b);
	tmp_list << QVariant(_c);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call double_sum_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("double_sum_return(double, double, double&)", tmp_list);
	_c = tmp_list.at(2).toDouble();
	tmp_ret_params += " _c="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished double_sum_return %1").arg(tmp_ret_params));
}
QString RPC_test_server_SLOT_Object::string_return()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call string_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("string_return()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished string_return %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_test_server_SLOT_Object::int_return_reference(int& _a)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_a);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call int_return_reference %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_return_reference(int&)", tmp_list);
	_a = tmp_list.at(0).toInt();
	tmp_ret_params += " _a="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished int_return_reference %1").arg(tmp_ret_params));
}
void RPC_test_server_SLOT_Object::string_return_refernce(QString& _str)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_str);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call string_return_refernce %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("string_return_refernce(QString&)", tmp_list);
	_str = tmp_list.at(0).toString();
	tmp_ret_params += " _str="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished string_return_refernce %1").arg(tmp_ret_params));
}
void RPC_test_server_SLOT_Object::int_sum(int _a, int _b)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_a);
	tmp_list << QVariant(_b);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call int_sum %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_sum(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("test_server dynamic_call finished int_sum");
}
int RPC_test_server_SLOT_Object::SLOZHENIE_CELOE(int A, int B)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(B);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call SLOZHENIE_CELOE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SLOZHENIE_CELOE(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished SLOZHENIE_CELOE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test_server_SLOT_Object::SLOZHENIE_VESSHESTVENNOE(double A, double B, double& C)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(B);
	tmp_list << QVariant(C);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call SLOZHENIE_VESSHESTVENNOE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SLOZHENIE_VESSHESTVENNOE(double, double, double&)", tmp_list);
	C = tmp_list.at(2).toDouble();
	tmp_ret_params += " C="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished SLOZHENIE_VESSHESTVENNOE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test_server_SLOT_Object::MASSIV_CELYX(QVariantList arr, double& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(arr);
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call MASSIV_CELYX %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MASSIV_CELYX(QVariantList, double&)", tmp_list);
	result = tmp_list.at(1).toDouble();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished MASSIV_CELYX %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test_server_SLOT_Object::OZHIDANIE(int MS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MS);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call OZHIDANIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OZHIDANIE(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished OZHIDANIE %1").arg(tmp_ret_params));
	return res.toInt();
}
QString RPC_test_server_SLOT_Object::getXML()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call getXML %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getXML()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test_server dynamic_call finished getXML %1").arg(tmp_ret_params));
	return res.toString();
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

