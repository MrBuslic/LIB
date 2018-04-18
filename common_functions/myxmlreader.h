#ifndef MYXMLREADER_H
#define MYXMLREADER_H
#include <qstring.h>
#include <boost\property_tree\ptree.hpp>
#include <qscriptengine.h>
#include "Operator.hpp"

/**
*!\class OperatorsXmlReader
*	\brief Парсер операторов
*
*/
class OperatorsXmlReader
{
public:
	/**
	*	\brief Обработка XML текста с описанием операторов
	*	\param text - текст XML
	*	\return Список операторов
	*/
	void parse(const QString& text, QList<const Operator*>& op_list, QList<const OpGroup*>& group_list);
private:
	/**
	*	\brief Преобразование название типа в тип QVariant
	*	\param name - название типа
	*	\return Тип в QVariant
	*/
	QVariant::Type getTypeFromName(const QString& name);
	/**
	*	\brief Обработка описания параметра
	*	\param param - текст(описание параметра)
	*	\return Параметр
	*/
	Param* parseParam(const boost::property_tree::wptree::value_type& param);
	/**
	*	\brief Обработка описания группы операторов
	*	\param param - текст(описание группы)
	*	\return Список операторов
	*/
	OpGroup* parseGroup(const boost::property_tree::wptree::value_type& group, OpGroup* parent);
private:
	///Исполнитель скриптов
	QScriptEngine eng;
	///Обработчик XML
	boost::property_tree::wptree pt;
};


#endif // MYXMLREADER_H
