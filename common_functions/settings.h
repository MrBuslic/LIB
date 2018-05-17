#ifndef SETTINGS_H
#define SETTINGS_H
#include <qsettings.h>

/**
 *!\class CommonSettings
 *	\brief Настройки
 *	
 */
class CommonSettings
{
public:
	/**
	*	\brief Конструктор класса EditorSettings(объект управления настройками)
	*/
	CommonSettings(QString settings_path);
	/**
	*	\brief Выдача значения параметра
	*	\param ind - индекс параметра из именного списка
	*	\return Значение параметра
	*/
	QVariant get(int ind) const;
	/**
	*	\brief Изменение значения параметра
	*	\param ind - индекс параметра из именного списка 
	*	\param val - новое значение параметра
	*/
	void set(int ind, QVariant val);
	/**
	*	\brief Выдача имени параметра в файле настроек
	*	\param ind - индекс параметра из именного списка
	*	\return Имя параметра в файле настроек
	*/
	QString getSetName(int ind) const;
	void beginGroup(const QString& gr);
	void endGroup();
	QStringList getChildGroups();
	static QString default_pal_name;
protected:
	///Настройки
	QSettings settings;
	/**
	*	\brief Создание параметра 
	*
	*	Если параметр уже существует в файле настроек то, изменяет его значение только 
	*	при наличие флага принудительного сброса к настройкам по уполчанию, 
	*	иначе ничиго не делает.
	*
	*	\param param - индекс параметра из именного списка 
	*	\param name - имя параметра в файле настроек
	*	\param def_val - значение параметра по умолчанию
	*/
	void makeParam(int param, const QString& name, 
						const QVariant& def_val = QVariant());
	///Таблица соотношения индексов параметра из именного списка с реальным именем
	QMap<int, QString> names_map;
};

#endif//SETTINGS_H