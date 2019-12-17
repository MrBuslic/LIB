#pragma once

#include "defines.h"

#pragma warning (push, 0)
#include <boost/noncopyable.hpp>
#include <boost/format.hpp>

#include <exception>
#include <list>
#include <string>
#include <QVariant>
#include <QList>
#include <QDate>
#include <cstdint>
#include <memory>
#pragma warning (pop)

class POTOK_INTERFACE;


/**
*	\struct OMNI_msg
*	\brief Структура сообщений МКО
*/
class Potok_msg
{
public:
	static const int INVALID_CWD = 0xFFFF;
	//OMNI_msg(LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore);
	Potok_msg();
	typedef unsigned long BITFIELD;

	/// Номер канала
	int chan;
	/// Ответное слово
	int swd, swd2;
	/// Командное слово
	unsigned short cwd, cwd2;
	// Признак передачи по резервному каналу
	bool reserveBus;
	/// Признак приема/передачи
	bool receive;
	/// Признак того, что обмен формата Ф4
	bool isF4;
	
	/// Признак отсутствия ответа 
	BITFIELD noReply:1;

	/// ошибка в сообщении
	BITFIELD abMsgError:1;
	/// запрос на обслуживание
	BITFIELD abServiceRequest:1;
	/// признак широковещания
	BITFIELD abBroadcast:1;
	/// абонент занят
	BITFIELD abBusy:1;
	/// неисправность абонента
	BITFIELD abFailure:1;
	/// принято управление интерфейсом
	BITFIELD abBusControl:1;
	/// неисправность ОУ
	BITFIELD abOuFailure:1;

	BITFIELD haveError:1;
	/// ошибка протокола
	BITFIELD errProtocol:1;
	/// ошибка синхронизации
	BITFIELD errSync:1;
	/// ошибка в числе слов
	BITFIELD errDatacount:1;
	/// ошибка манчестера
	BITFIELD errManchester:1;
	/// ошибка контроля четности
	BITFIELD errParity:1;
	/// ошибка в словах
	BITFIELD errWord:1;
	/// все попытки провалились
	BITFIELD errRetry:1;
	/// системная ошибка
	BITFIELD errSystem:1;

	/// Код команды в формате Ф4 (он же число СД)
	union
	{
		int F4code;
		int nWords;
	};

	/// Адрес
	int addr;
	/// Подадрес
	int saddr;
	///Метка времени для сортировки сообщений
	uint64_t raw_time_stamp;
	///Слова данных
	QVariantList words;
private:
	static QDate cur_year;
	//void Parse1553(LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore);
};

/**
*	\class OMNI_MON_Error
*	\brief Класс, обрабатывающий ошибки монитора МКО
*/
class Potok_MON_Error : public std::runtime_error
{
public:
	enum MonFailureReason
	{
		Mon_Other = 0,
		Mon_BufferFull,
		Mon_BufferHalted,
		Mon_OtherHardFailure,
		MON_MAX
	};
	/**
	*	\brief Конструктор класса OMNI_MON_Error
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	explicit Potok_MON_Error(const char* msg, MonFailureReason _reason)
		: std::runtime_error(msg), reason(_reason)
	{ }
public:
	///Код ошибки
	MonFailureReason reason;
};

///**
//*	\class SEQ_Handler
//*	\brief Обработчик буферов
//*/
//class SEQ_Handler : public boost::noncopyable
//{
//	/**
//	*	\brief Конструктор класса SEQ_Handler
//	*	\param omni_interface - ссылка на низкоуровневый объект взаимодействия с устройством OmniBusBox, обеспечивающим работу по МКО
//	*/
//public:
//	SEQ_Handler(POTOK_INTERFACE* omni_interface);
//	///Тип данных для списка сообщений для одного канала
//	typedef std::list<Potok_msg> MSGLIST;
//	///Тип данных для списка сообщений по обоим каналам
//	typedef std::map<CHANNELS, MSGLIST> MSGMAP;
//
//	/**
//	*	\brief Получение экземпляра класса SEQ_Handler. Обеспечивает наличие единственного экземпляра ланного класса
//	*	\param omni_interface - ссылка на низкоуровневый объект взаимодействия с устройством OmniBusBox, обеспечивающим работу по МКО
//	*/
//	static SEQ_Handler* Factory(POTOK_INTERFACE* omni_interface);
//	/**
//	*	\brief Получение списка сообщений с определенного канала
//	*	\param chan - номер канала
//	*	\param msg_list - передаваемый по ссылке список сообщений для записи
//	*/
//	void read_list(CHANNELS chan, MSGLIST& msg_list);
//	void fetch_all(MSGLIST& msg_list);
//	/**
//	*	\brief Чтение буферов устройства
//	*/
//	void read_seq();
//	/**
//	*	\brief Запрос метки времени
//	*	\return Строка, содержащая метку времени
//	*/
//	std::string timeStamp();
//	/**
//	*	\brief Вычитывает сообщения во внутренний буфер 
//	*	\return Число прочитанных слов данных
//	*/
//	unsigned long read_avaliable_data();
//private:
//	///Список сообщений монитора
//	//MSGMAP               msg_map;
//	MSGLIST msgs;
//	///Указатель на низкоуровневый объект взаимодействия с устройством OmniBusBox
//	POTOK_INTERFACE  *card_interface;
//	///Текущее ядро
//	//HCORE				 cur_core;
//	///Переменная для хранения формата времени
//	bool				 timetagIsBCD;
//	///Размер буфера сообщений
//	static const unsigned long BUF_SIZE = \
//		80 * 1024; //2048;
//	/// Буфер чтения
//	unsigned short seqbuf[BUF_SIZE];
//
//	boost::format timeformat;
//};

/**
*	\class OMNI_Monitor
*	\brief Класс, описывабщий монитор МКО
*/
class Potok_Monitor : public boost::noncopyable
{
	friend class POTOK_INTERFACE;
	/**
	*	\brief Конструктор класса OMNI_Monitor
	*	\param omni_interface - ссылка на низкоуровневый объект взаимодействия с устройством OmniBusBox, обеспечивающим работу по МКО
	*	\param channel - канал, на котором создается монитор
	*/
	Potok_Monitor(POTOK_INTERFACE* omni_interface);

	static const int MONITOR_BUFFER_SIZE = 64 * 1024;

public:	
	typedef std::list<Potok_msg> MSGLIST;
	~Potok_Monitor();

	/**
	*	\brief Получение списка сообщений монитора
	*	\param msg_list - передаваемый по ссылке список сообщений для записи
	*/
	void fetch_all_chans(MSGLIST& msg_list);
	/**
	*	\brief Установка числа слов данных в строке при формировании текстового сообщения
	*	\param _msgs - число слов
	*/
	std::string timeStamp();
private:
	void StartChannel(CHANNELS chan);
	void StopChannel(CHANNELS chan, bool donthrow = false);

	void FetchChannel(CHANNELS chan);

	std::string device_name;
	unsigned int mon_handles[CH_COL] = {};
	
	///Указатель на низкоуровневый объект взаимодействия с устройством OmniBusBox
	POTOK_INTERFACE  *card_interface;
	///Текущее ядро
	//HCORE				cur_core;
	///Указатель на объект чтения буферов OmniBusBox
	//std::unique_ptr<SEQ_Handler> seq_handler;
	///Линия основная/резервная
	mutable int BUS;
};
