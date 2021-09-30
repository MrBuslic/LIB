#include "ok_desc_reader.h"
#include <qcoreapplication.h>
#include <qfile.h>
#include <qtextstream.h>
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <Qfileinfo.h>
#include <qsettings.h>
#include <qdebug.h>
#include <instruments.h>
using namespace vismko;



OKXmlReader::OKXmlReader()
{
    //Q_INIT_RESOURCE(vismko);

//	const wchar_t* pDataRes;
	QString data_str = "";


	QSettings vismko_xml_path("Cometa", "СПО АИК");
	QString visdata_path = instr::GetIpFromSettings("vismkoXML_path");

	QFile file(QString("%1/vismko.xml").arg(visdata_path));
	QFileInfo file_info(file);
	QString file_path = file_info.absoluteFilePath();

	if (!file.exists() || !file.open(QFile::ReadOnly | QFile::Text))
	{
		file.setFileName(":/vismko.xml");
		if (!file.open(QFile::ReadOnly | QFile::Text))
			return;
	}
	QTextStream ts(&file);
	ts.setCodec("UTF-8");
	data_str = ts.readAll();
	file.close();
	if (!file.open(QFile::ReadOnly | QFile::Text))
		throw std::logic_error("Ошибка открытия файла vismko");
	std::wstringstream dataStream;
	dataStream.write(data_str.toStdWString().c_str(), data_str.size());

	boost::property_tree::wptree tree;
	try
	{
		read_xml(dataStream, tree);
		parseXml(tree);
	}
	catch (const std::exception& e)
	{

	}
}

void OKXmlReader::parseXml(boost::property_tree::wptree& tree)
{
	QString block_name = "";
	foreach(const auto& block, tree.get_child(L"document"))
	{
		if (block.first.compare(L"device"))
			continue;

		block_name = QString::fromStdWString(block.second.get<std::wstring>(L"<xmlattr>.name"));
		if (block_name.isEmpty())
			continue;

		block_map.insert(block_name, XmlBlockData());
		foreach(const auto& par, block.second)
		{
			if (par.first.compare(L"param"))
				continue;

			QString par_name = QString::fromStdWString(
						par.second.get<std::wstring>(L"<xmlattr>.name"));

			QString ok = QString::fromStdWString(
				par.second.get<std::wstring>(L"<xmlattr>.ok", L""));

			if (!ok.isEmpty())
				block_map[block_name].ok_map.insert(par_name, ok.toInt());

			QString cmd = QString::fromStdWString(
				par.second.get<std::wstring>(L"<xmlattr>.cmd", L""));

			if (!cmd.isEmpty())
				block_map[block_name].cmd_map.insert(par_name, cmd.toInt(0, 16));
		}
	}
}

bool OKXmlReader::getBlockOKs(const QString& block_name, QMap<QString, int>& data_map) const
{
	if (!block_map.contains(block_name))
		return false;
	
	data_map = block_map[block_name].ok_map;
	return true;
}

bool OKXmlReader::getBlockCmds(const QString& block_name, QMap<QString, int>& data_map) const
{
	if (!block_map.contains(block_name))
		return false;

	data_map = block_map[block_name].cmd_map;
	return true;
}
