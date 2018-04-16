#include "Translit.h"


Translit::Translit()
{
}

QString Translit::cyr2lat(QChar ch){
	if (ch==L'À') return "A";
	else if (ch==L'Á') return "B";
	else if (ch == L'Â') return "V";
	else if (ch == L'Ã') return "G";
	else if (ch==L'Ä') return "D";
	else if (ch==L'Å') return "E";
	else if (ch==L'¨') return "YO";
	else if (ch==L'Æ') return "ZH";
	else if (ch==L'Ç') return "Z";
	else if (ch==L'È') return "I";
	else if (ch==L'É') return "J";
	else if (ch==L'Ê') return "K";
	else if (ch==L'Ë') return "L";
	else if (ch==L'Ì') return "M";
	else if (ch==L'Í') return "N";
	else if (ch==L'Î') return "O";
	else if (ch==L'Ï') return "P";
	else if (ch==L'Ð') return "R";
	else if (ch==L'Ñ') return "S";
	else if (ch==L'Ò') return "T";
	else if (ch==L'Ó') return "U";
	else if (ch==L'Ô') return "F";
	else if (ch==L'Õ') return "X";
	else if (ch==L'Ö') return "C";
	else if (ch==L'×') return "CH";
	else if (ch==L'Ø') return "SH";
	else if (ch==L'Ù') return "SSH";
	else if (ch==L'Ú') return "'";
	else if (ch==L'Û') return "Y";
	else if (ch==L'Ü') return "";
	else if (ch==L'Ý') return "E";
	else if (ch==L'Þ') return "YU";
	else if (ch==L'ß') return "YA";
	else if (ch == L'à') return "a";
	else if (ch == L'á') return "b";
	else if (ch == L'â') return "v";
	else if (ch == L'ã') return "g";
	else if (ch == L'ä') return "d";
	else if (ch == L'å') return "e";
	else if (ch == L'¸') return "yo";
	else if (ch == L'æ') return "zh";
	else if (ch == L'ç') return "z";
	else if (ch == L'è') return "i";
	else if (ch == L'é') return "j";
	else if (ch == L'ê') return "k";
	else if (ch == L'ë') return "l";
	else if (ch == L'ì') return "m";
	else if (ch == L'í') return "n";
	else if (ch == L'î') return "o";
	else if (ch == L'ï') return "p";
	else if (ch == L'ð') return "r";
	else if (ch == L'ñ') return "s";
	else if (ch == L'ò') return "t";
	else if (ch == L'ó') return "u";
	else if (ch == L'ô') return "f";
	else if (ch == L'õ') return "hx";
	else if (ch == L'ö') return "c";
	else if (ch == L'÷') return "ch";
	else if (ch == L'ø') return "sh";
	else if (ch == L'ù') return "ssh";
	else if (ch == L'ú') return "";
	else if (ch == L'û') return "y";
	else if (ch == L'ü') return "";
	else if (ch == L'ý') return "e";
	else if (ch == L'þ') return "yu";
	else if (ch == L'ÿ') return "ya";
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
