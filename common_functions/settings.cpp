#include "settings.h"
#include <QtCore\qcoreapplication.h>
#include <qlayout.h>
#include <qlabel.h>
#include <qicon.h>
#include <qgroupbox.h>
#include <qmessagebox.h>
#include "functions.h"


CommonSettings::CommonSettings(QString settings_path)
: settings(settings_path, QSettings::IniFormat)
{
}

void CommonSettings::makeParam(int param, const QString& set_name,
													const QVariant& def_val)
{
	names_map.insert(param, set_name);
	if (!settings.contains(set_name))
		settings.setValue(set_name, def_val);
}

QVariant CommonSettings::get(int ind) const
{
	return settings.value(getSetName(ind));
}

void CommonSettings::set(int ind, QVariant val)
{
	settings.setValue(getSetName(ind), val);
	settings.sync();
}

QString CommonSettings::getSetName(int ind) const
{
	return names_map.value(ind);
}

void CommonSettings::beginGroup(const QString& gr)
{
	settings.beginGroup(gr);
}

void CommonSettings::endGroup()
{
	settings.endGroup();
}

QStringList CommonSettings::getChildGroups()
{
	return settings.childGroups();
}
