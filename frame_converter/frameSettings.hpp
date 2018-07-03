#ifndef FRAME_SETTINGS_HPP
#define FRAME_SETTINGS_HPP
#include <QSettings>
#include <QStringList>
#include <QMap>
#include <qcoreapplication.h>
#include <qfile.h>

class FrameParams
{
public: 
	typedef QMap<QString, QList<int> > frameParmsMap;
	typedef QPair<QString, QString> StrsPair;
	QString getFname()
	{
		return QCoreApplication::applicationDirPath() + "/mkprm_params.txt";
		tmp_modes_list = QList<StrsPair>() << StrsPair("PI15", "ПИ15") << StrsPair("PI8", "ПИ8") << StrsPair("PI8_BRTK", "ПИ8_БРТК") << StrsPair("VTF", "ВТФ");
	}
	QList<StrsPair> getSettingsModeNamesList()
	{
		return tmp_modes_list;
	}
	QMap <QString, QString> getSettingsModeNamesMap()
	{
		QMap<QString, QString> name_map;
		name_map.insert("ПИ15", "PI15");
		name_map.insert("ПИ8", "PI8");
		name_map.insert("ПИ8_БРТК", "PI8_BRTK");
		name_map.insert("ВТФ", "VTF");
		return name_map;
	}

	FrameParams()
	{
		frame_hat_size = "MKI_FRAME_HAT";
		tmp_modes_list = QList<StrsPair>() << StrsPair("PI15", "ПИ15") << StrsPair("PI8", "ПИ8") << StrsPair("PI8_BRTK", "ПИ8_БРТК") << StrsPair("VTF", "ВТФ");
		QString settings_f_name = getFname();
		if(updateDefaultParamsSettings(settings_f_name))
		{
			QSettings settings(settings_f_name, QSettings::IniFormat);
			foreach(StrsPair tmp_mode_val, tmp_modes_list)
			{
				QList<int> tmp_list;
				settings.beginGroup(QString("PARAM_REZ_DATA/%1").arg(tmp_mode_val.first));
				QStringList keys = settings.childKeys();
				if(keys.count())
				{
					foreach(QString key, keys)
						tmp_list.insert(key.toInt(), settings.value(key).toInt());

					params_mode_map.insert(tmp_mode_val.second, tmp_list);
				}
				settings.endGroup();
			}
		}
	}
	int getFrameMKIHat()
	{
		QSettings settings(getFname(), QSettings::IniFormat);
		return settings.value(frame_hat_size).toInt();
	}
	frameParmsMap getParams()
	{
		return params_mode_map;
	}
private:
	QString frame_hat_size;
	QList<StrsPair> tmp_modes_list; 
	frameParmsMap params_mode_map;
	bool updateDefaultParamsSettings(const QString& fileName)
	{
		frameParmsMap default_params_map;
		default_params_map.insert("ПИ15", QList<int>()
			<< 3136 << 2396 << 2	<< 3134 << 69	<< 2324	<< 2	<< 3135	<< 5  << 64
			<< 1	<< 3135	<< 3	<< 2393	<< 1	<< 3135	<< 2394	<< 1	<< 71 << 128
			<< 1	<< 3135	<< 4	<< 1	<< 0x40	<< 0x10 << 64 << 196);//последний параметр добавил сам, там длина ПСП вначале строки. был :(
		default_params_map.insert("ВТФ", QList<int>()
			<< 16	<< 592	<< 2	<< 4	<< 68	<< 565	<< 2	<< 14	<< 5  << 584 
			<< 1	<< 15	<< 3	<< 589  << 1	<< 15	<< 590	<< 1	<< 71 << 128
			<< 1	<< 1	<< 263	<< 32	<< 0x97 << 0xEA << 48 << 1);//последний параметр добавил сам, там длина ПСП вначале строки. был :(
		default_params_map.insert("ПИ8", QList<int>()
			<< 6	<< 636  << 2	<< 4	<< 68	<< 565  << 2	<< 4	<< 4  << 64 
			<< 1	<< 5	<< 3	<< 633	<< 1	<< 5	<< 634	<< 1	<< 71 << 128 
			<< 1	<< 1	<< 263	<< 32	<< 0x1A << 0xAD << 48 << 1);//последний параметр добавил сам, там длина ПСП вначале строки. был:(
		default_params_map.insert("ПИ8_БРТК", default_params_map["ПИ8"]);
		bool settings_file_exists = QFile::exists(fileName);
		QSettings settings(fileName, QSettings::IniFormat);
		if(!settings_file_exists)
			params_mode_map = default_params_map;

		QMap<QString, QString> name_map = getSettingsModeNamesMap();

		for(QMap<QString, QList<int> >::const_iterator itr(default_params_map.begin()), end(default_params_map.end()); itr != end; ++itr)
		{
			settings.beginGroup(QString("PARAM_REZ_DATA/%1").arg(name_map.value(itr.key())));
			QList<int> tmp_list = itr.value();
			if(settings.childKeys().count() < tmp_list.size())
			{
				for (int i = 0; i < tmp_list.size(); ++i) 
					if(!settings.contains(QString::number(i)))
						settings.setValue(QString::number(i), tmp_list[i]);
			}
			settings.endGroup();
		}
		if(!settings.contains(frame_hat_size))
			settings.setValue(frame_hat_size, 68);

		settings.sync();
		return settings_file_exists;
	}
};


#endif