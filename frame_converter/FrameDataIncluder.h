#pragma once

#ifdef _WIN32
#include <winsock2.h>
#else
typedef unsigned char BYTE;
#endif
#include <qbytearray.h>
#include <QThread>
#include <QMutex>

#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
typedef QList<int> CHAN_LIST;

class FRAME_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса FRAME_Err
	*  \param msg - сообщение о ошибке
	*  \param err_code
	*/
	// ASTRAPORT: FIXME
	FRAME_Err(const char* msg, int err_code) : std::exception(/*msg*/), code(err_code) {}
	int code;
};

typedef boost::shared_array<BYTE> BYTE_ARRAY;

enum OLS4_CHANNELS
{
	FRAME_TRIG_1 = 36,
	FRAME_TRIG_2 = 37,

	FRAME_D_1 = 49,
	FRAME_D_2 = 50,
	FRAME_D_3 = 51,
	FRAME_D_4 = 52

};


class FrameDataIncluder
{
public:
	FrameDataIncluder()
	{
	}
	enum KVIT {DA_SCHZK=0, NET_SCHZK, DA_KPI, NET_KPI};
	void setMode(QString _mode)
	{
		mode = _mode;
	}
	void setModeParams(QList<int> _params)
	{
		params = _params;
	}
	//pi15_str_indent - для режима ПИ15 количество строк до начала информации. По умолчанию 1;
	//В ПИ15 информация СЧБК лежит столбцом из 32 байт окруженных нулями
	void includeSCHBK(BYTE* frame_data, BYTE* SCHBK, int len, int pi15_str_indent = 1) const;
	void clearSCHBK(BYTE* frame_data, int pi15_str_indent = 1) const; 
	void includeSCHBI(BYTE* frame_data, BYTE* SCHBI, int len) const;
	void includeKVIT(BYTE* frame_data, int kvit_num, int line_num) const;
	void clearKVIT(BYTE* frame_data, int line_num) const;
	void includeCBK(BYTE* frame_data, BYTE* CBK, int cbk_count);
	void includeSP(BYTE* frame_data, BYTE* SP, int len) const;
	
private:
	QString mode;
	QList<int> params;
};


