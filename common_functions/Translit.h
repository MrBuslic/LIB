#pragma once
#include <QString>

class Translit
{
public:
	Translit();
	static QString cyr2lat(QChar ch);
	static QString cyr2lat(QString s);
	~Translit();
};

