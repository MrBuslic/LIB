#pragma once
#include <QString>
#include <QMap>
#include <loki/Singleton.h>
#ifndef SINGLETON_DEF
#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::NoDestroy> S##x;
#endif 

class Translit
{
public:

	static QString cyr2lat(QString s);
	~Translit();
private:
	static QMap <QString, QString> trans;
	friend struct Loki::CreateUsingNew<Translit>;
	Translit();
};

SINGLETON_DEF(Translit);