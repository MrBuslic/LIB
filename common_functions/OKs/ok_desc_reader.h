#ifndef OK_DESC_READER_H
#define OK_DESC_READER_H

#include <qmap.h>
#include <qxmlstream.h>
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>

namespace vismko
{
	/**
	*
	*	\brief структура данных XML файла
	*/
	struct XmlBlockData
	{
		QMap<QString, int> cmd_map;
		QMap<QString, int> ok_map;
	};
	/**
	*	\class OKXmlReader
	*	\brief класс чтения xml файла
	*/
	class OKXmlReader
	{
	public:
		/**
		*
		*	\brief конструктор
		*/
		OKXmlReader();
		/**
		*
		*	\brief получение данных ОКов
		*/
		bool getBlockOKs(const QString& block_name, QMap<QString, int>& data_map) const;
		/**
		*
		*	\brief получение данных Командных слов
		*/
		bool getBlockCmds(const QString& block_name, QMap<QString, int>& data_map) const;
		/**
		*
		*	\brief парсинг xml файла
		*/
		void parseXml(boost::property_tree::wptree& tree);
	private:
		QMap<QString, XmlBlockData> block_map;
	};
}
#endif // OK_DESC_READER_H