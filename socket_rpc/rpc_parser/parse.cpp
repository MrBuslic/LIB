
#include "rpc_header.h"
void RPC_PARSER::parse()
{
	QFile in_file(source_file);

	if (!in_file.open(QIODevice::ReadOnly | QIODevice::Text))
		return;
	
	QTextStream in(&in_file);

	bool file_started = false;
	bool slots_started = false;
	bool signals_started = false;
	bool next_signal_save = false;

	exception_signal = "";

	bool implementation_opened = false;
	QString tmp_line;
	QString old_line;
	while(true)
	{
		old_line = tmp_line;
		tmp_line = in.readLine();
		if (tmp_line.startsWith("class "))
		{
			file_started = true;
			tmp_line.remove(0, tmp_line.indexOf(" ")+1);
			class_name = tmp_line.left(tmp_line.indexOf(" "));
			continue;
		}
		if (!file_started)
			continue;
		if (tmp_line.contains("Q_PROPERTY"))
		{
			tmp_line.chop(1);
			tmp_line.remove(0, tmp_line.indexOf("(")+1);
			QStringList tmp_prop_list = tmp_line.split(" ", QString::SkipEmptyParts);
			prop_struct tmp_prop_struct;
			tmp_prop_struct.prop_type = tmp_prop_list.at(0);
			tmp_prop_struct.prop_name = tmp_prop_list.at(1);
			tmp_prop_struct.slot_name = tmp_prop_list.at(3);
			prop_list << tmp_prop_struct;
		}
		if (tmp_line.startsWith("public slots:"))
		{
			slots_started = true;
			if (signals_started)
				signals_started = false;
			continue;
		}

		if (tmp_line.startsWith("signals:"))
		{
			signals_started = true;
			if (slots_started)
				slots_started = false;
			continue;
		}

		if (signals_started)
		{
			if ( (tmp_line.startsWith("public:")) || (tmp_line.startsWith("private:")) || (tmp_line.startsWith("protected:")) || (tmp_line.startsWith("public slots:")) || (tmp_line.startsWith("};")) )
			{
				signals_started = false;
				if (tmp_line.startsWith("};"))
					break;
				continue;
			}

			if (tmp_line == "")
				continue;
			tmp_line.remove(0, 1);
			if ( tmp_line.startsWith("{") )
				implementation_opened = true;
			if (implementation_opened)
			{
				if (tmp_line.startsWith("}"))
					implementation_opened = false;
				continue;
			}
			if (tmp_line.contains("//exception"))
				next_signal_save = true;
			if ((tmp_line == "") || (tmp_line.contains("//")) || (tmp_line.contains("*")) )
				continue;
			slot_struct tmp_struct;
			tmp_struct.slot_type = tmp_line.left(tmp_line.indexOf(" "));
			tmp_line.remove(0, tmp_line.indexOf(" ")+1);
			tmp_struct.slot_name = tmp_line.left(tmp_line.indexOf("("));
			if (next_signal_save)
			{
				next_signal_save = false;
				exception_signal = tmp_struct.slot_name;
			}
			tmp_line.remove(0, tmp_line.indexOf("(")+1);
			QString params_string = tmp_line.left(tmp_line.indexOf(")"));
			QStringList params_string_list = params_string.split(", ", QString::SkipEmptyParts);
			QList<param_struct> params_list;
			for (int i = 0; i < params_string_list.length(); ++i)
			{
				QString tmp_param_string = params_string_list.at(i);
				param_struct tmp_param_struct;
				QStringList tmp_param_list = tmp_param_string.split(" ", QString::SkipEmptyParts);
				if (tmp_param_list.count() == 3)
				{
					tmp_param_struct.param_prefix = tmp_param_list[0];
					tmp_param_struct.param_type = tmp_param_list[1];
					tmp_param_struct.param_name = tmp_param_list[2];
				}
				else
				{
					tmp_param_struct.param_prefix = "";
					tmp_param_struct.param_type = tmp_param_list[0];
					tmp_param_struct.param_name = tmp_param_list[1];
				}

				params_list << tmp_param_struct;
			}
			tmp_struct._params = params_list;
			signal_list << tmp_struct;
			//out << tmp_truct.slot_type << "\n";

		} 



		if (slots_started)
		{
			if ( (tmp_line.startsWith("public:")) || (tmp_line.startsWith("private:")) || (tmp_line.startsWith("protected:")) || (tmp_line.startsWith("signals:")) || (tmp_line.startsWith("};")) )
			{
				slots_started = false;
				if (tmp_line.startsWith("};"))
					break;
				continue;
			}

			if (tmp_line == "")
				continue;
			tmp_line.remove(0, 1);
			if ( tmp_line.startsWith("{") )
				implementation_opened = true;
			if (implementation_opened)
			{
				if (tmp_line.startsWith("}"))
					implementation_opened = false;
				continue;
			}
			if ((tmp_line == "") || (tmp_line.contains("//")) || (tmp_line.contains("*")) )
				continue;
			slot_struct tmp_struct;
			tmp_struct.slot_type = tmp_line.left(tmp_line.indexOf(" "));
			tmp_line.remove(0, tmp_line.indexOf(" ")+1);
			tmp_struct.slot_name = tmp_line.left(tmp_line.indexOf("("));
			tmp_line.remove(0, tmp_line.indexOf("(")+1);
			QString params_string = tmp_line.left(tmp_line.indexOf(")"));
			QStringList params_string_list = params_string.split(", ", QString::SkipEmptyParts);
			QList<param_struct> params_list;
			for (int i = 0; i < params_string_list.length(); ++i)
			{
				QString tmp_param_string = params_string_list.at(i);
				param_struct tmp_param_struct;
				QStringList tmp_param_list = tmp_param_string.split(" ", QString::SkipEmptyParts);
				if (tmp_param_list.count() == 3)
				{
					tmp_param_struct.param_prefix = tmp_param_list[0];
					tmp_param_struct.param_type = tmp_param_list[1];
					tmp_param_struct.param_name = tmp_param_list[2];
				}
				else
				{
					tmp_param_struct.param_prefix = "";
					tmp_param_struct.param_type = tmp_param_list[0];
					tmp_param_struct.param_name = tmp_param_list[1];
				}

				params_list << tmp_param_struct;
			}
			tmp_struct._params = params_list;
			slot_list << tmp_struct;
			//out << tmp_truct.slot_type << "\n";

		} 
		if (tmp_line.startsWith("};"))
			break;
		//if (itr.contains("Шаг БВ"))
		//{
		//	QString tmp_tmp_str = itr.right(itr.length() - itr.indexOf("№")-1);
		//	cur_bv = tmp_tmp_str.left(tmp_tmp_str.indexOf(",")).toInt();
		//	time_add = 0;
		//	//out << cur_bv << "\n";
		//}
	}

	in_file.close();


	//QFile in_file_t("e:/_monitor_rpc.cpp");

	//if (!in_file_t.open(QIODevice::ReadOnly | QIODevice::Text))
	//	return;
	//
	//QTextStream in_t(&in_file_t);

	//QFile out_file_t("e:/form_client_cpp.cpp");

	//if (!out_file_t.open(QIODevice::WriteOnly | QIODevice::Text))
	//	return;

	//QTextStream out_t(&out_file_t);

	//QString tmp_str_t;
	//while(true)
	//{
	//	tmp_str_t = in_t.readLine();
	//	if (tmp_str_t.isNull())
	//		break;
	//	out_t << "\tout << \"" + tmp_str_t + "\\n\";\n";
	//}
	//out_file_t.close();
	//in_file_t.close();
}

QString RPC_PARSER::QVariantListToString(const QVariantList& list)
{
	QString res;
	int i = 0;
	res += "[";
	for (QVariantList::const_iterator itr = list.begin(); itr != list.end(); itr++, i++)
	{
		if (i == 10)
		{
			res += "..., ";
		}
		QString tmp_str;
		switch (itr->type())
		{
			case QVariant::Int:
				res += QString("%1, ").arg(itr->toInt());
				break;

			case QVariant::UInt:
				res += QString("%1, ").arg(itr->toUInt());
				break;

			case QVariant::LongLong:
			case QVariant::ULongLong:
				res += QString("%1, ").arg(itr->toLongLong());
				break;

			case QVariant::String:
				tmp_str = itr->toString();
				if (tmp_str.length() > 250)
				{
					tmp_str = tmp_str.left(250);
					tmp_str += "...";
				}
				res += QString("%1, ").arg(tmp_str);
				break;

			case QVariant::Double:
				res += QString("%1, ").arg(itr->toDouble());
				break;

			case QVariant::List:
				res += QString("%1, ").arg(QVariantListToString(itr->toList()));

			default:
				res += QString("type=%1, ").arg(itr->typeName());
				break;
		}
	}

	if (i > 0)
		res.chop(2);

	res += "]";
	return res;
}