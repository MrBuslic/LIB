#include "OKReader.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/foreach.hpp>

#include <iostream>
#include <string>
#include <sstream>
#include <locale>
#include <codecvt>
#include <qdir.h>
#include <qsettings.h>

#include <qcoreapplication.h>
#include <qfile.h>

using boost::property_tree::wptree;
static const wptree& empty_ptree()
{
	static wptree t;
	return t;
}

OK_DEVS OKController::ok_devs = OK_DEVS();
DEV_NAMES OKController::dev_names = DEV_NAMES();
OKS OKController::oks = OKS();
OKS OKController::dynamic_oks = OKS();
OK_NAME_MAPPING OKController::ok2name = OK_NAME_MAPPING();
ADDR_WORDS_MAPPING OKController::addr_words = ADDR_WORDS_MAPPING();
M4_WORD_MAPPING OKController::m4_words = M4_WORD_MAPPING();

class OkDataInitializer : public OKController
{
public:
	OkDataInitializer()
	{
		Init();
	}

protected:
	bool Init();

	void ProcessOkTree(boost::property_tree::wptree &T);
	void ExtractOKData(const wptree::value_type &messageNode, const int devIdx);
	void ExtractOkDescription(const wptree::value_type &stateNode, 
		std::vector<OK_CONSTANT> &fields);

	void UpdateMaxWordCount(const int okAddr, const int okSAddr, const int okWord);
	void UpdateM4Format(const int okAddr, const int okSAddr, const int okWord, 
		const int okCbkMsg, const int okCbkWord);
};

void OkDataInitializer::ExtractOKData(const wptree::value_type &messageNode, 
	const int devIdx)
{
	if (messageNode.first.compare(L"ok"))
		return;

	int okId = messageNode.second.get_child(L"<xmlattr>.id").get_value<int>();
	std::wstring okName = messageNode.second.get_child(L"<xmlattr>.name").data();
	std::wstring okDesc = messageNode.second.get_child(L"<xmlattr>.descr").data();

	int okAddr = messageNode.second.get_child(L"<xmlattr>.mkoAddr").get_value<int>();
	int okSAddr = messageNode.second.get_child(L"<xmlattr>.mkoSAddr")\
		.get_value<int>();
	int okWord = messageNode.second.get_child(L"<xmlattr>.mkoWord")\
		.get_value<int>();

	int okBitStart = messageNode.second.get_child(L"<xmlattr>.mkoBitStart")\
		.get_value<int>();
	int okBitCount = messageNode.second.get_child(L"<xmlattr>.mkoBitCount")\
		.get_value<int>();

	int okCbkMsg = messageNode.second.get_child(L"<xmlattr>.cbkMsg")\
		.get_value<int>();
	int okCbkWord = messageNode.second.get_child(L"<xmlattr>.cbkWordNum")\
		.get_value<int>();

	// проверка а/па на разумность
	if ((okAddr <= 0) || (okAddr > 31) || (okSAddr <= 0) || (okSAddr >= 31)\
		|| (okWord <= 0) || (okBitStart < 0) || (okBitStart > 15) \
		// ОК не длиннее одного слова, но и не пустой
		|| (okBitCount < 1) || (okBitCount > 16) \
		// подразумеваем, что в М4 меньше 32 сообщений (их 7)	
		|| (okCbkMsg < 0) || (okCbkMsg > 32) \
		|| (okCbkWord < 0) || (okCbkWord > 32))
			throw std::invalid_argument("Некорректные данные в таблице сигналов ОК!");

	std::vector<OK_CONSTANT> fields;
	BOOST_FOREACH(const wptree::value_type &stateNode, messageNode.second)
	{
		ExtractOkDescription(stateNode, fields);
	}

	OKDATA okData = OKDATA(okBitStart, okBitStart + okBitCount - 1,
		QString().fromStdWString(okDesc), fields);

	oks[okId] = OKDesc(okAddr, okSAddr, okWord,
		okData, okCbkMsg, okCbkWord);

	ok_devs[okId] = devIdx;

	ok2name.insert(
		OK_NAME_MAPPING::value_type(okId, 
		okName.empty() ? QString("__%1").arg(okId) : QString().fromStdWString(okName))
		);

	UpdateMaxWordCount(okAddr, okSAddr, okWord);
	UpdateM4Format(okAddr, okSAddr, okWord, okCbkMsg, okCbkWord);
}

void OkDataInitializer::UpdateM4Format(const int okAddr, const int okSAddr, 
	const int okWord, const int okCbkMsg, const int okCbkWord)
{
	if ((okCbkWord == 0) || (okCbkMsg == 0)) // этот ОК не входит в М4
		return;

	int addrHash = encodeAddrData(static_cast<unsigned char>(okAddr), 
		static_cast<unsigned char>(okSAddr), okWord);
	int cbkHash = encodeCbkMsgHash(okCbkMsg, okCbkWord);

	auto it = m4_words.find(cbkHash);
	if (it == m4_words.end())
		m4_words[cbkHash] = addrHash;
	else if (it->second != addrHash)
	{
		/*OutputDebugStringA(
			QString("CONFLICT: %1/%2/%3: cbk %4/%5\n")\
			.arg(okAddr).arg(okSAddr).arg(okWord).arg(okCbkMsg).arg(okCbkWord)\
			.toStdString().c_str()
			);*/

		///ТАК И НЕ ПРИВЕЛИ В НОРМУ :(
		// FIXME: hedger: после приведения таблицы в норму вернуть эксепшен, ибо нех
		//throw std::logic_error("Конфликт сигналов ОК в СД ЦБК!");
	}
}

void OkDataInitializer::UpdateMaxWordCount(const int okAddr, 
	const int okSAddr, const int okWord)
{
	int addrHash = encodeAddrData(static_cast<unsigned char>(okAddr), 
		static_cast<unsigned char>(okSAddr), 0);

	auto it = addr_words.find(addrHash);
	if (it == addr_words.end())
		addr_words[addrHash] = okWord;
	else if (it->second < (okWord))
		it->second = okWord;
}

#include <qtextstream.h>
bool OkDataInitializer::Init()
{
	//Q_INIT_RESOURCE(vismko);

	const wchar_t* pDataRes;
	QString data_str = "";

	QSettings ok_xml_path("Cometa", "СПО АИК");
	QString okdata_path = ok_xml_path.value("okdataXML_path", "C:\\").toString();

	QFile file(QString("%1/okdata.xml").arg(okdata_path));
	QFileInfo file_info(file);
	QString file_path = file_info.absoluteFilePath();

	if (!file.exists())
	{
		file.setFileName(":/okdata.xml");
		if (!file.open(QFile::ReadOnly | QFile::Text))
			return false;
	}
	if (!file.open(QFile::ReadOnly | QFile::Text))
		throw std::logic_error("Ошибка открытия файла сигналов ОК");
	QTextStream ts(&file);
	ts.setCodec("UTF-16");
	data_str = ts.readAll();
	file.close();

	std::wstringstream dataStream;
	dataStream.write(data_str.toStdWString().c_str(), data_str.size());

	boost::property_tree::wptree T;
	try
	{
		read_xml(dataStream, T);
		ProcessOkTree(T);

	//	//MessageBox(0, QString("Entries: %1/%2/%3/%4/%5")\
	//	//	.arg(OKController::ok_devs.size())
	//	//	.arg(OKController::dev_names.size())
	//	//	.arg(OKController::m4_words.size())
	//	//	.arg(OKController::oks.size())
	//	//	.arg(OKController::ok2name.size()).toStdWString().c_str()
	//	//	, L"", 32);
		return true;
	}
	catch (const std::exception& e)
	{

	}
	return false;
}

void OkDataInitializer::ExtractOkDescription(const wptree::value_type &stateNode, 
	std::vector<OK_CONSTANT> &fields)
{
	if (stateNode.first.compare(L"state"))
		return;

	std::wstring stateName = stateNode.second.get_child(L"<xmlattr>.descr").data();
	unsigned int stateValue = stateNode.second.get_child(L"<xmlattr>.value")\
		.get_value<unsigned int>();
	fields.push_back(OK_CONSTANT(stateValue, QString::fromStdWString(stateName)));
}

void OkDataInitializer::ProcessOkTree(boost::property_tree::wptree &T)
{
	auto okdata = T.get_child(L"OKData"); // 1st node
	int devIdx = 0;

	BOOST_FOREACH(const boost::property_tree::wptree::value_type & devNode, okdata)
	{
		if (devNode.first.compare(L"device"))
			continue;

		std::wstring devName = devNode.second.get_child(L"<xmlattr>.name").data();
		dev_names[QString::fromStdWString(devName)] = devIdx;

		BOOST_FOREACH(const wptree::value_type &messageNode, devNode.second)
		{
			ExtractOKData(messageNode, devIdx);
		}

		devIdx++;
	}
}

static OkDataInitializer okInit;
