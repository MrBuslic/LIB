#include "Translit.h"
#include <QTextCodec>

QMap <QString, QString> Translit::trans;

Translit::Translit()
{
	trans.insert("А", "A");
	trans.insert("Б", "B");
	trans.insert("В", "V");
	trans.insert("Г", "G");
	trans.insert("Д", "D");
	trans.insert("Е", "E");
	trans.insert("Ё", "YO");
	trans.insert("Ж", "ZH");
	trans.insert("З", "Z");
	trans.insert("И", "I");
	trans.insert("Й", "J");
	trans.insert("К", "K");
	trans.insert("Л", "L");
	trans.insert("М", "M");
	trans.insert("Н", "N");
	trans.insert("О", "O");
	trans.insert("П", "P");
	trans.insert("Р", "R");
	trans.insert("С", "S");
	trans.insert("Т", "T");
	trans.insert("У", "U");
	trans.insert("Ф", "F");
	trans.insert("Х", "KH");
	trans.insert("Ц", "TS");
	trans.insert("Ч", "CH");
	trans.insert("Ш", "SH");
	trans.insert("Щ", "SSH");
	trans.insert("Ъ", "");
	trans.insert("Ы", "Y");
	trans.insert("Ь", "");
	trans.insert("Э", "EH");
	trans.insert("Ю", "YU");
	trans.insert("Я", "YA");
	trans.insert("а", "a");
	trans.insert("б", "b");
	trans.insert("в", "v");
	trans.insert("г", "g");
	trans.insert("д", "d");
	trans.insert("е", "e");
	trans.insert("ё", "yo");
	trans.insert("ж", "zh");
	trans.insert("з", "z");
	trans.insert("и", "i");
	trans.insert("й", "j");
	trans.insert("к", "k");
	trans.insert("л", "l");
	trans.insert("м", "m");
	trans.insert("н", "n");
	trans.insert("о", "o");
	trans.insert("п", "p");
	trans.insert("р", "r");
	trans.insert("с", "s");
	trans.insert("т", "t");
	trans.insert("у", "u");
	trans.insert("ф", "f");
	trans.insert("х", "kh");
	trans.insert("ц", "ts");
	trans.insert("ч", "ch");
	trans.insert("ш", "sh");
	trans.insert("щ", "ssh");
	trans.insert("ъ", "");
	trans.insert("ы", "y");
	trans.insert("ь", "");
	trans.insert("э", "eh");
	trans.insert("ю", "yu");
	trans.insert("я", "ya");
	trans.insert(" ", "_");

}

QString Translit::cyr2lat(QString s)
{
	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));



	for (QMap<QString, QString>::iterator trans_itr = trans.begin(); trans_itr != trans.end(); trans_itr++)
	{
		s.replace(trans_itr.key(), trans_itr.value());
	}

	return s;
}

Translit::~Translit()
{
}
