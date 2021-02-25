#include "instruments.h"
#include <qfile.h>
#include <qcryptographichash.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qdatetime.h>
#include <qcoreapplication.h>
#include <qsettings.h>
#include <qendian.h>
#include <qdebug.h>

static QSettings *inSettings, *ipSettings;
static QString inSettingsFile, ipSettingsFile;


QString instr::displayString(const QString& str, bool hexformat)
{	
	try
	{
		if(str.isEmpty())
			return str;

		if(QRegExp("^[0][x][0-9a-fA-F]+$").exactMatch(str) 
			  || QRegExp("^\\d+\\.\\d+$").exactMatch(str) 
			  || QRegExp("^\\d+\\.\\d+e-?\\d+$").exactMatch(str)  
			  || QRegExp("^\\[.*\\]$").exactMatch(str) 
			  || QRegExp("^\".*\"$").exactMatch(str) 
			  || QRegExp("^\'.*\'$").exactMatch(str)
		  )
			return str;
		bool isValid = false;
		long long int_val = str.toLongLong(&isValid);
		
		if(isValid)
		{
			unsigned short len = (int_val > 0xFFFF) ? 8 : ((int_val > 0xFF) ? 4 : 0);
			if (hexformat && (int_val > 0))
				return QString("0x")+QString("%1").arg(int_val, len, 16, QChar('0')).toUpper();
			else
				return str;
		}
		else
			return ("\""+str+"\"");
	}
	catch (std::exception& e)
	{
	}
	catch (...)
	{

	}
	return "";
}

QString instr::variantToString(const QVariant& val, bool hexformat)
{
	try
	{
		QVariantList list = val.toList();
		if(val.isNull())
			return "0";

		if(val.canConvert<QVariantList>())
			return variantListToString(list, hexformat);
		else
		{
			if(val.canConvert<QVariantMap>())
			{
				QVariantMap v_map = val.toMap();
			
				QString ret_str = "[";
				for (auto itr = v_map.begin(), end = v_map.end(); itr != end; ++itr)
				{
					ret_str += QString("%1 : %2, ").arg(itr.key())
						.arg(variantToString(itr.value(), hexformat));
				}
				ret_str.chop(2);
				ret_str += "]";

				return ret_str;
			}
			else
				return displayString(val.toString(), hexformat);
		}
	}
	catch (std::exception& e)
	{
	}
	catch (...)
	{

	}
	return "";
};

QString instr::variantListToString(const QVariantList& list, bool hexformat)
{
	try
	{
		QString ret_str;
		ret_str = "[";
		for (QVariantList::const_iterator itr(list.begin()), end(list.end()); itr < end; ++itr)
		{
			ret_str += QString("%1,").arg(variantToString(*itr, hexformat)
										.replace("\n", "\\n").replace("\f", "\\f"));
		}
		if(list.count() > 0)
			ret_str.chop(1);

		return (ret_str + "]");
	}
	catch (std::exception& e)
	{
	}
	catch (...)
	{

	}
	return "";
};


QVariant instr::convertToVariant(const QString& str, 
								 const QVariant::Type type,
								 QScriptEngine* eng)
{
	if (str.isEmpty())
		return QVariant();

	int base = (str.contains("0x")) ? 16 : 10;
	switch (type)
	{
		case QVariant::Int: return str.toLongLong(0, base);
		case QVariant::UInt: return str.toULongLong(0, base);
		case QVariant::Double: return str.toDouble();
		case QVariant::String: return str;
		case QVariant::Bool: return str.toInt();
		case QVariant::UserType:
		case QVariant::List: 
		default: 
			if (eng == 0)
			{
				QScriptEngine tmp_eng;
				QScriptValue val = tmp_eng.evaluate(str);
				return val.toVariant();
			}
			else
				return eng->evaluate(str).toVariant();
	}
}
QString instr::CalcHash(const QString& path)
{
	QFile fin(path);
	fin.open(QIODevice::ReadOnly);
	QByteArray fcont = fin.readAll();
	fin.close();

	QByteArray ret = QCryptographicHash::hash(fcont, QCryptographicHash::Md5);

	QString crc;
	for (int i = 0; i < ret.count(); ++i)
		crc += QString("%1").arg((unsigned char)(ret.at(i)), 2, 16, QChar('0'));

	return crc;
}

QString instr::CalcFolderHash(const QString& path)
{
	QStringList tmp_paths;
	QDirIterator it(path, QDir::Files, QDirIterator::Subdirectories);
	while (it.hasNext()) {
		tmp_paths << it.next();
	}
	tmp_paths.sort();
	QByteArray tmp_files;
	for (int i = 0; i < tmp_paths.size(); i++){
		QFile fin(tmp_paths[i]);
		fin.open(QIODevice::ReadOnly);
		tmp_files.append(fin.readAll());
		fin.close();
	}
	QString hash_sum = QCryptographicHash::hash(tmp_files, QCryptographicHash::Md5).toHex();
	return hash_sum;
}

QString instr::readVersion()
{
	QString str = "";
	QFile f(":/version.txt");
	if (f.open(QFile::ReadOnly | QFile::Text))
	{
		str = f.readAll();
		f.close();
	}

	return str;
}

QFont instr::mainFont()
{
	//Trace T("instruments::mainFont");
	//QVariant val = LOGSMODEL::Instance().optionFromDB(ClientOptions::LN_MAIN_FONT_SIZE);

	QFont font;
	//font.setPointSize(val.isNull() ? 11 : val.toInt());
	font.setPointSize(11);
	font.setBold(true);
	font.setFamily(QString::fromUtf8("Calibri"));
	return font;
}

QString instr::get_table_style()
{
	return QString("alternate-background-color: rgb(206, 227, 255);background-color: rgb(239, 239, 239);");
}

QScriptValue instr::QVariantToScriptValue(QVariant val, QScriptEngine* eng)
{
	try
	{
		//Trace T("instruments::QVariantToScriptValue");
		QScriptValue result;

		if (val.canConvert<QVariantList>())
		{
			QVariantList tmp_list = val.toList();
			result = eng->newArray(tmp_list.count());
			for (int i = 0, end = tmp_list.count(); i < end; ++i)
				result.setProperty(i, QVariantToScriptValue(tmp_list[i], eng));

			return result;
		}

		if (val.canConvert<QVariantMap>())
		{
			result = eng->newObject();
			QVariantMap v_map = val.toMap();
			for (QVariantMap::const_iterator itr = v_map.begin(), end = v_map.end(); itr != end; ++itr)
				result.setProperty(itr.key(), instr::QVariantToScriptValue(itr.value(), eng));

			return result;
		}
		if (val.type() == QVariant::DateTime)
			return eng->newDate(val.toDateTime());

		bool isValid = false;

		QString str_val = val.toString();
		if (QRegExp("^[0][x][0-9a-fA-F]+$").exactMatch(str_val) || QRegExp("^\\d+\\.\\d+$").exactMatch(str_val)
			|| QRegExp("^\\d+\\.\\d+e-?\\d+$").exactMatch(str_val) || QRegExp("^\\d+$").exactMatch(str_val))

		{
			result = str_val.toDouble(&isValid);
			if (!isValid)
			{
				result = str_val.toInt();
				if (!isValid)
					return (val.type() == QVariant::String) ? str_val : eng->newVariant(val);
			}
		}
		else
			return (val.type() == QVariant::String) ? str_val : eng->newVariant(val);

		return result;
	}
	//CATCH_EXCEPTION("instruments::QVariantToScriptValue()");
	catch (...)
	{

	}
	return QScriptValue();
}

QVariant instr::QScriptValueToVariant(QScriptValue val, QScriptEngine* /*eng*/)
{
	//Trace T("instruments::QScriptValueToVariant");
	if (val.isString())
		return val.toString();

	if (val.isNumber())
		return val.toNumber();

	if (val.isUndefined() || val.isNull() || !val.isValid())
		return "";

	return val.toVariant();
}

bool instr::showSimpleMsg(const QString& title, const QString& text)
{
	//Trace T(QString("instruments::setFilterItemIcon title %1 text %2").arg(title).arg(text).toStdString());
	QMessageBox msg(QMessageBox::Information, title, text);
	msg.setFont(instr::mainFont());
	msg.addButton(new QPushButton("Да"), QMessageBox::AcceptRole);
	msg.addButton(new QPushButton("Нет"), QMessageBox::RejectRole);
	return !msg.exec();
}

int instr::showSimpleMsgButtons(const QString& title, const QString& text, const QStringList& btns)
{
	QMessageBox msg;
	msg.setIcon(QMessageBox::Information);
	msg.setWindowTitle(title);
	msg.setText(text);
	msg.setFont(instr::mainFont());
	QList<QPushButton> btn_list;
	foreach(QString btn_text, btns)
		msg.addButton(new QPushButton(btn_text), QMessageBox::NoRole);

	msg.exec();

	return btns.indexOf(msg.clickedButton()->text());
}



QString instr::get_aik_colour(int _ind)
{
	QString _colour;
	switch (_ind)
	{
	case 0:
		_colour = "DarkBlue";
		break;
	case 1:
		_colour = "LimeGreen";
		break;
	case 2:
		_colour = "Orange";
		break;
	case 3:
		_colour = "DarkGoldenRod";
		break;
	case 4:
		_colour = "OliveDrab";
		break;
	case 5:
		_colour = "DarkSlateGray";
		break;
	case 6:
		_colour = "LightSeaGreen";
		break;
	case 7:
		_colour = "Indigo";
		break;
	case 8:
		_colour = "Purple";
		break;
	case 9:
		_colour = "SlateGray";
		break;
	case 10:
		_colour = "Gold";
		break;
	case 11:
		_colour = "Sienna";
		break;
	case 12:
		_colour = "SeaGreen";
		break;
	case 13:
		_colour = "RosyBrown";
		break;
	case 14:
		_colour = "Tomato";
		break;
	case 15:
		_colour = "Gray";
		break;
	case 16:
		_colour = "Goldenrod";
		break;
	case 17:
		_colour = "DarkKhaki";
		break;
	case 18:
		_colour = "DarkCyan";
		break;
	case 19:
		_colour = "MediumOrchid";
		break;
	case 20:
		_colour = "DarkSlateBlue";
		break;
	case 21:
		_colour = "Salmon";
		break;
	case 22:
		_colour = "MediumVioletRed";
		break;
	case 23:
		_colour = "SlateGray";
		break;
	case 24:
		_colour = "PaleVioletRed";
		break;
	case 25:
		_colour = "MediumSeaGreen";
		break;
	case 26:
		_colour = "Maroon";
		break;
	case 27:
		_colour = "Chocolate";
		break;
	case 28:
		_colour = "MediumPurple";
		break;
	case 29:
		_colour = "IndianRed";
		break;
	case 30:
		_colour = "DarkGreen";
		break;

	default: 
		_colour = "black";
	};
	return _colour;
}


QList<TMDBs> instr::getTMDBs()
{
	QList<TMDBs> db_names;
	QString settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "db_names.ini";
	QSettings db_names_settings(settings_dir_path, QSettings::IniFormat);
	db_names_settings.setIniCodec("UTF-8");
	int size = db_names_settings.beginReadArray("db_names");
	for (int i = 0; i < size; ++i)
	{
		TMDBs tmdbs;
		db_names_settings.setArrayIndex(i);
		tmdbs.DBType = db_names_settings.value("DBType").toString();
		tmdbs.rusName = db_names_settings.value("rusName").toString();
		tmdbs.engName = db_names_settings.value("engName").toString();
		db_names.push_back(tmdbs);
	}
	db_names_settings.endArray();
	return db_names;
}


QString instr::GetPathFromSettings(QString applname)
{
	QString tmp_frame_path;
	//if (frame_settings_dir_path.isEmpty())
	QString inSettingsFile = QString(QCoreApplication::applicationDirPath() + "/" + "%1.ini").arg(applname);
	QSettings inSettings(inSettingsFile, QSettings::IniFormat, NULL);
	inSettings.beginGroup("PATH");
	tmp_frame_path = inSettings.value("FRAME_PATH", "").toString();
	inSettings.endGroup();
	return tmp_frame_path;


}

QString instr::GetIpFromSettings(QString srver)
{
	QString tmp_srvr_ip;
	QSettings ipSettings("Cometa", "СПО АИК");
	tmp_srvr_ip = ipSettings.value(QString("%1").arg(srver), "localhost").toString();
	return tmp_srvr_ip;


}

bool instr::checkTemplate(QByteArray data, QString templ)
{
	bool res = true;
	if (templ.isEmpty())
		return res;
	QStringList sd_list = templ.split(" ");
	for (int i = 0; i < sd_list.size(); ++i)
	{
		QString tmp_sd = sd_list.at(i);
		int index = i;
		bool eq = true;
		if (tmp_sd.contains(":"))
		{
			QStringList num_list = tmp_sd.split(":");
			index = num_list.at(0).toInt()-1;
			tmp_sd = num_list.at(1);
		}
		if (index >= data.size())
			return false;
		quint8 value = data.at(index);
		quint8 mask = 0xFF;

		if (tmp_sd.contains("!"))
		{
			eq = false;
			tmp_sd.remove(0, 1);
		}

		if (tmp_sd.contains("m"))
		{
            QStringList num_list = tmp_sd.split("m");
            mask = num_list.at(1).toInt(0, 16);
            tmp_sd = num_list.at(0);
		}

		value &= mask;
		if (tmp_sd.contains("-"))
		{
			QStringList range_list = tmp_sd.split("-");
			int first_et = range_list.at(0).toInt(0, 16) & mask;
			int second_et = range_list.at(1).toInt(0, 16) & mask;
			res &= (eq == ((value >= first_et) && (value <= second_et)));
		}
		else
		{
			if (tmp_sd == "xx")
				continue;
			quint8 et = tmp_sd.toInt(0, 16) & mask;
			res &= (eq == (value == et));
		}
	
	}
	return res;
}


QVariantList instr::arrToList(const QByteArray& _arr)
{
	QVariantList _list;
	foreach (auto _b, _arr)
	{
		_list << (quint8)_b;
	}
	return _list;
}

std::vector<bool> instr::byteToBits(const QByteArray ba)
{
	// 0x7A7 -> 11110100111
	std::vector<bool> res;

	for (auto const &byte : ba)
	{
		for (int posBit = 7; posBit >= 0; --posBit)		// старший бит первый
			(byte >> posBit) & true ? res.push_back(true) : res.push_back(false); // Выделил соответствующий бит
	}

	/*while (true && !res.empty())
	if (!res[0])
	res.erase(res.begin());
	else
	break;*/

	return res;
}

QByteArray instr::bitsToByte(std::vector<bool> bits)
{
	// 011110100111 -> 0x7A7
	QByteArray res;
	int count = 7;
	quint8 byte = 0;
	while (bits.size() % 8 != 0)
		bits.insert(bits.begin(), false);

	for (auto bit : bits)
	{
		if (bit)
			byte = byte | (bit << count);

		if (count == 0)
		{
			res.push_back(byte);
			byte = 0;
			count = 7;
		}
		else
			--count;
	}
	return res;
}

QVariantList instr::arrToShortList(const QByteArray& _arr)
{
	QString short_str = "short str ";
	QVariantList _list;
	QByteArray local_arr = _arr;
	while (!local_arr.isEmpty())
	{
		QByteArray tmp_arr = local_arr.left(2);
		local_arr.remove(0, 2);
		_list << tmp_arr.toHex().toUShort(0, 16);
		short_str += QString("%1 ").arg((unsigned short)_list.back().toInt(), 4, 16);
	}
	qDebug() << short_str;
	return _list;
}


QByteArray instr::listToArr(const QVariantList& _list)
{
	QByteArray _arr;
	foreach(auto _b, _list)
	{
		_arr.push_back((unsigned char)_b.toInt());
	}
	return _arr;
}

QByteArray instr::shortListToArr(const QVariantList& _list)
{
	QByteArray _arr;
	foreach(auto _b, _list)
	{
		_arr.push_back((unsigned char)((_b.toInt()>>8)&0xFF));
		_arr.push_back((unsigned char)(_b.toInt()&0xFF));
	}
	return _arr;
}


quint16 instr::KSM_msg(QByteArray new_msg)
{
	if (new_msg.size() % 2 != 0) // проверка на нечет
	{
		QByteArray new_bit;
		new_bit = QByteArray::fromHex("55");
		new_msg.append(new_bit);
	}

	// расчет КСМ
	quint32 words = 0;
	for (int i = 0; !new_msg.isEmpty(); i++)
	{
		quint16 q;
		q = 0;
		q = qFromBigEndian<quint16>((const uchar*)new_msg.left(2).constData());
		new_msg.remove(0, 2);
		words += q;

		if (words > 0xFFFF)
		{
			words &= 0xFFFF;
			words++;
		}
	}
	return words;
}

bool instr::controlUnParity(const quint16 spo)
{
	quint16 tmp_spo = spo;

	tmp_spo >>= 1;	// выкинуть сам бит нечётности
	tmp_spo <<= 1;

	for (int pos = 15; pos > 0; --pos)
	{
		bool r = (tmp_spo >> pos) & true; // старший бит spo
		tmp_spo <<= 16 - pos; // выкидываем старший из основного числа
		tmp_spo >>= 16 - pos;
		if (r)
			tmp_spo ^= (1 << pos - 1);
	}

	return (bool)!tmp_spo;		// Если нечётное, то 1, а нужно наоборот
}