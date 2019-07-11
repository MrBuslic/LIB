#include "Translit.h"


Translit::Translit()
{
}

QString Translit::cyr2lat(QChar ch){
	if (ch==L'А') return "A";
	else if (ch==L'Б') return "B";
	else if (ch == L'В') return "V";
	else if (ch == L'Г') return "G";
	else if (ch==L'Д') return "D";
	else if (ch==L'Е') return "E";
	else if (ch==L'Ё') return "YO";
	else if (ch==L'Ж') return "ZH";
	else if (ch==L'З') return "Z";
	else if (ch==L'И') return "I";
	else if (ch==L'Й') return "J";
	else if (ch==L'К') return "K";
	else if (ch==L'Л') return "L";
	else if (ch==L'М') return "M";
	else if (ch==L'Н') return "N";
	else if (ch==L'О') return "O";
	else if (ch==L'П') return "P";
	else if (ch==L'Р') return "R";
	else if (ch==L'С') return "S";
	else if (ch==L'Т') return "T";
	else if (ch==L'У') return "U";
	else if (ch==L'Ф') return "F";
	else if (ch==L'Х') return "X";
	else if (ch==L'Ц') return "C";
	else if (ch==L'Ч') return "CH";
	else if (ch==L'Ш') return "SH";
	else if (ch==L'Щ') return "SSH";
	else if (ch==L'Ъ') return "'";
	else if (ch==L'Ы') return "Y";
	else if (ch==L'Ь') return "";
	else if (ch==L'Э') return "E";
	else if (ch==L'Ю') return "YU";
	else if (ch==L'Я') return "YA";
	else if (ch == L'а') return "a";
	else if (ch == L'б') return "b";
	else if (ch == L'в') return "v";
	else if (ch == L'г') return "g";
	else if (ch == L'д') return "d";
	else if (ch == L'е') return "e";
	else if (ch == L'ё') return "yo";
	else if (ch == L'ж') return "zh";
	else if (ch == L'з') return "z";
	else if (ch == L'и') return "i";
	else if (ch == L'й') return "j";
	else if (ch == L'к') return "k";
	else if (ch == L'л') return "l";
	else if (ch == L'м') return "m";
	else if (ch == L'н') return "n";
	else if (ch == L'о') return "o";
	else if (ch == L'п') return "p";
	else if (ch == L'р') return "r";
	else if (ch == L'с') return "s";
	else if (ch == L'т') return "t";
	else if (ch == L'у') return "u";
	else if (ch == L'ф') return "f";
	else if (ch == L'х') return "hx";
	else if (ch == L'ц') return "c";
	else if (ch == L'ч') return "ch";
	else if (ch == L'ш') return "sh";
	else if (ch == L'щ') return "ssh";
	else if (ch == L'ъ') return "";
	else if (ch == L'ы') return "y";
	else if (ch == L'ь') return "";
	else if (ch == L'э') return "e";
	else if (ch == L'ю') return "yu";
	else if (ch == L'я') return "ya";
	else if (ch == L' ') return "_";
	else return ch;
}


QString Translit::cyr2lat(QString s)
{
	QString res;
	foreach(QChar ch, s)
	{
		res += cyr2lat(ch);
	}
	return res;
}

Translit::~Translit()
{
}
