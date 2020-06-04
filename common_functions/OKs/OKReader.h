#ifndef OKREADER_H
#define OKREADER_H

#include <QVariantList>

#include <string>
#include <map>
#include <vector>

#include <boost/tuple/tuple.hpp>
#include <boost/format.hpp>

#include <boost/bimap.hpp>
/**
*
*	\brief структура констант ОКов
*/
struct OK_CONSTANT
{
	/**
	*
	*	\briefконструктор
	*/
	OK_CONSTANT(unsigned int constant, const QString& const_name);
	unsigned int m_const;//Константа для сверки
	QString name;//Соответствующее свойство
};

/**
*
*	\brief структура данных ОК
*/
struct OKDATA
{
	/**
	*
	*	\brief конструктор
	*/
    OKDATA() {}
	/**
	*
	*	\brief конструктор
	*/
	OKDATA(unsigned short low_bit, unsigned short hi_bit, const QString& comment, 
		const std::vector<OK_CONSTANT>& data);
	std::pair<unsigned short, unsigned short> bits;//левая и правая граница разрядов
	QString full_comment;//Общий комментарий на группу разрядов
	std::vector<OK_CONSTANT> conts;//Возможные значения группы разрядов
};

typedef boost::tuple<
	int/*0 - адрес*/, int/*1 - подадрес*/, int/*2 - слово данных*/, 
	OKDATA /*3*/, 
	int /*4 - сообщение ЦБК*/, int /*5 - СД в сообщении ЦБК*/
> OKDesc;
typedef std::map<int/*номер*/, OKDesc> OKS;
typedef std::map<int/*номер*/, int/*устройство*/> OK_DEVS;
typedef std::map<QString, int> DEV_NAMES;
typedef QVector<const OKDesc *> OKS_TABLE;
typedef boost::bimap<int, QString> OK_NAME_MAPPING;
typedef std::map<int /*А + ПА*/, int /*макс номер слова*/> ADDR_WORDS_MAPPING;
typedef std::map<int /*сообщение + номер СД*/, 
	int /*хэш назначения - чтение/а/па/сд*/> M4_WORD_MAPPING;

/**
*	\class OKController
*	\brief класс контроллер ОК
*/
class OKController
{
	// максимальное число бит, на которое выполняется поиск 
	// существующего сигнала ОК в обратном направлении
	static const int MAX_OK_UNWIND = 16; 
public:
	static const int MAX_SADDR_WORDS = 32; // максимальное число СД в подадресе
	/**
	*
	*	\brief получить дескриптор по номеру
	*/
	const OKDesc* getDescByNom(int num);
	/**
	*
	*	\brief получение дескриптора по номеру структуры
	*/
	const OKDesc* getDescByNomStrict(int num) const;
	/**
	*
	*	\brief запрос дескриптора по номеру
	*/
	const OKDesc* guessDescByNom(int num);
	/**
	*
	*	\brief получение действующих номеров ОК
	*/
	void checkOKNumsValid(const QVariantList& OKS) const;
	/**
	*
	*	\brief получение имен ОК
	*/
	QString getOKName(int okNumber) const;
	/**
	*
	*	\brief номера ОК
	*/
	int getOKNumber(const QString& name) const;
	/**
	*
	*	\brief получение максимального количества слов
	*/
	int getMaxWordNumber(const unsigned char addr, const unsigned char saddr) const;
	/**
	*
	*	\brief получение id устройства
	*/
	int getDeviceID(const QString& devName) const;
	/**
	*
	*	\brief получение ОК устройства
	*/
	int getOkDevice(const int ok_num) const;

	// кодирует данные о положении ОКа в хэш. Номер СД <= 32, тж. принимает номер прохода
	static int encodeAddrPassData(const unsigned char pass, const unsigned char addr, 
		const unsigned char sAddr, const unsigned char wordNum);
	// аналогично, но принимает номер сд, который может быть больше 32, и вычисляет номер прохода
	static int encodeAddrData(const unsigned char addr, 
		const unsigned char sAddr, const unsigned short wordNum);
	static inline int encodeCbkMsgHash(const unsigned char msg, 
		const unsigned char wordNum)
	{
		return (msg << 8) | (wordNum);
	}
	/**
	*
	*	\brief получить хеш для дескриптора
	*/
	int getHashForDescr(const OKDesc* descr);
	/**
	*
	*	\brief получить сообщение
	*/
	int getM4MessagePartInfo(int msgNum, int wordNum);
	/**
	*
	*	\brief проверка ОК
	*/
	bool checkOkNumValid(const int okId) const
	{
		return (oks.find(okId) != oks.end());
	}
	/**
	*
	*	\brief получить ок устройства
	*/
	void getDeviceOKs(int dev_id, std::vector<int>& ok_vect) const;
protected:
	static OK_DEVS ok_devs;
	static DEV_NAMES dev_names;
	static OKS oks;
	static OKS dynamic_oks; // для ОКов, вычисляемых в рантайме в серединах векторов
	static OK_NAME_MAPPING ok2name;
	static ADDR_WORDS_MAPPING addr_words;
	static M4_WORD_MAPPING m4_words;
};

#endif
