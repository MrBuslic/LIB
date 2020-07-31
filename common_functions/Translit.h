#pragma once
#include <QString>
#include <QMap>

class Translit
{
public:
	static Translit& Instance()
	{
		static Translit inst;
		return inst;
	}
	Translit(Translit const&) = delete;
	Translit& operator= (Translit const&) = delete;
	static QString cyr2lat(QString s);
	~Translit();
private:
	static QMap <QString, QString> trans;
	Translit();
};

typedef Translit STranslit;