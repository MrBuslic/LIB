#ifndef BU_DATAFORMAT_H
#define BU_DATAFORMAT_H

#include <QDateTime>

namespace BU_Data
{

// Используется для преобразования слов данных в float и обратно
union BUFloat
{
	BUFloat()
	{
		SetRaw(0, 0);
	}

	BUFloat(const unsigned short word0, unsigned short word1)
	{
		SetRaw(word0, word1);
	}

	explicit BUFloat(const float val)
		: _value(val)
	{	}
	
	float value() 
	{
		return _value;
	}

	// Задаёт значение по данным двух составляющих его слов
	void SetRaw(const unsigned short word0, const unsigned short word1)
	{
		RAW.hi = word0;
		RAW.lo = word1;
	}

	unsigned short word0()
	{
		return RAW.hi;
	}

	unsigned short word1()
	{
		return RAW.lo;
	}

private:
	struct 
	{
		unsigned short hi;
		unsigned short lo;
	} RAW;

	float _value;
};
static_assert(sizeof(BUFloat) == sizeof(float), "Compiler failed on BUFloat!");


// Используется для преобразования слов данных в double и обратно
union BUDouble
{
	BUDouble()
	{
		SetRaw(0, 0, 0, 0);
	}

	BUDouble(const unsigned short word0, unsigned short word1, unsigned short word2,\
		unsigned short word3)
	{
		SetRaw(word0, word1, word2, word3);
	}

	explicit BUDouble(const double val)
		: _value(val)
	{	}

	double value() 
	{
		return _value;
	}

	// Задаёт значение по данным двух составляющих его слов
	void SetRaw(const unsigned short w0, const unsigned short w1, 
		const unsigned short w2, const unsigned short w3)
	{
		RAW.data[0] = w0;
		RAW.data[1] = w1;
		RAW.data[2] = w2;
		RAW.data[3] = w3;
	}

	unsigned short getWord(int wordNum)
	{
		if ((wordNum > 3) || (wordNum < 0))
			throw std::invalid_argument("Invalid wordNum value!");

		return RAW.data[wordNum];
	}

private:
	struct 
	{
		unsigned short data[4];
	} RAW;

	double _value;
};
static_assert(sizeof(BUDouble) == sizeof(double), "Compiler failed on BUDouble!");



/*
 F E D C B A 9 8 7 6 5 4 3 2 1 0
| hour  |   minute  |   second  |
|    year   | month |   day   |H|
*/

// Используется для преобразования метки времени QDateTime
// в слова данных и обратно
union BUDate
{
	BUDate()
	{
		SetRaw(0, 0);
	};

	explicit BUDate(const QDateTime& src)
	{
		SetDateTime(src.date(), src.time());
	}

	BUDate(const QDate& srcDate, const QTime& srcTime)
	{
		SetDateTime(srcDate, srcTime);
	}
	
	BUDate(const unsigned short word0, const unsigned short word1)
	{
		SetRaw(word0, word1);
	}

	void SetRaw(const unsigned short word0, const unsigned short word1)
	{
		RAW.hi = word0;
		RAW.lo = word1;
	}
	
	void SetDateTime(const QDate& srcDate, const QTime& srcTime)
	{
		if ((srcDate.year() < 2000) || (srcDate.year() > 2063))
			throw std::invalid_argument(QString("Год должен быть в интервале [2000, 2063]" \
			" - полученное значение %1").arg(srcDate.year()).toStdString().c_str());

		day   = srcDate.day();
		month = srcDate.month();
		year  = srcDate.year() - 2000;

		hour   = srcTime.hour();
		minute = srcTime.minute();
		second = srcTime.second();
	}
	/**
	*	\brief перевод даты и времени
	*
	*	
	*/
	QDateTime toQDateTime()
	{
		return QDateTime(QDate(2000 + year, month, day), QTime(hour, minute, second));
	};

	unsigned short word0()
	{
		return RAW.hi;
	}

	unsigned short word1()
	{
		return RAW.lo;
	}

private:
	typedef unsigned long BU_BITFIELD;
	struct 
	{
		BU_BITFIELD second : 6;
		BU_BITFIELD minute : 6;
		BU_BITFIELD hour   : 5;
		BU_BITFIELD day    : 5;
		BU_BITFIELD month  : 4;
		BU_BITFIELD year   : 6;
	};

	struct
	{
		unsigned short lo;
		unsigned short hi;
	} RAW;

};

}

#endif // BU_DATAFORMAT_H