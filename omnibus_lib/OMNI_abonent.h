#ifndef OMNI_AB_H
#define OMNI_AB_H

#pragma warning (push, 0)
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include <boost/noncopyable.hpp>

#include <vector>
#include <map>
#include <algorithm>

#include <QList>
#include <QVariant>
#pragma warning (pop)

#include "defines.h"

class OMNIBUS_INTERFACE;

template<class RESULT_SAVER>
/** 
 * \class Base_Listener
 * \brief Базовый класс обработчиков сообщений от контроллера МКО
 */
class Base_Listener
{
public:
	///Тип объекта записи результата обработки сообщений
	typedef RESULT_SAVER SAVER;

	/**
	 * \brief Инициализация объекта обработчика сообщений контроллера
	 * \param time_out - время ожидания сообщений
	 */
	explicit Base_Listener(int time_out) : isBlocker_flag(false), timeout(time_out){}

	///Удаление объекта обработчика сообщений контроллера
	virtual ~Base_Listener(){}

	/**
	* \brief Проверка корректности пришедших от контроллера данных
	* \param timed_out - признак истечения времени ожидания валидных сообщений от ТТПО
	* \param sav - объект сохранения принятых данных в целевом прострастве
	* \return Если данные соответствуют ожидаемым - возвращается true.
	* \remark Если истечет время ожидания сообщений или вернется код ошибки от контроллера будет сформирована исключительная ситуация.
	*/
	virtual bool Commit(bool timed_out, SAVER* sav) = 0;

	/**
	 * \brief Функция обработки поступивших данных от контроллера
	 * \param itface - указатель на объект управления устройством OMNIBus Box
	 * \param chan - номер канала МКО, по которому осуществляется передача
	 * \param addr - адрес, на который поступили данные
	 * \param subaddr - подадрес, на который поступили данные
	 * \param word_count - количество слов поступивших данных
	 * \param words - поступившие слова данных
	 * 
	 * Полученные данные предварительно обрабатываются и записываются во временный буфер.
	 */
	virtual void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words) throw() = 0;

	/**
	 * \brief Функция сброса текущего состояния обработчика.
	 * 
	 * Если обработчик получил и обработал данные от контроллера, то эти данные удаляются и состояние обработчика приводится к исходному.
	 * return Блокируещее состояние обработчика. Если обработчик блокирует выполнение до получения соответствующего сообщения от контроллера - true
	 */
	virtual bool clearAll() = 0;
	
	///Получение статуса блокировки объекта
	bool isBlocker()
	{
		return isBlocker_flag;
	}

	///Установка статуса блокировки объекта
	void setBlocker()
	{
		isBlocker_flag = true;
	}

	///Сброс статуса блокировки объекта
	void resetBlocker()
	{
		isBlocker_flag = false;
	}

	///Получение времени ожидания сообщений
	int getTimeout()
	{
		return timeout;
	}

	/**
	 * \brief Установка времени ожидания сообщений
	 * \param time_out - время ожидания сообщений
	 */
	void setTimeOut(int time_out)
	{
		timeout = time_out;
	}

private:
	///Признак блокирования выполнения до получения сообщения от контроллера
	bool isBlocker_flag;
	//Текущее время ожидания сообщений
	int timeout;
};

class BaseSaver;
///Тип базового обработчика сообщений от контроллера
typedef Base_Listener<BaseSaver> Listener;

/**
 * \class OMNI_AB_Error
 * \brief Класс объектов ошибок абонентов МКО
 */
class OMNI_AB_Error : public std::exception
{
public:
	/**
	 * \brief Инициализация объекта ошибки
	 * \param msg - сообщение об ошибке
	 * \param err_code - код ошибки
	 */
	OMNI_AB_Error(const char* msg, int err_code) : std::exception(msg), code(err_code){}
public:
	///Код ошибки
	int code;
};

/**
 * \brief Класс абонентов МКО
 */
class OMNI_Abonent : public boost::noncopyable
{
protected:
	///Тип списка адресов для чтения данных
	typedef std::vector<int> ADDRESS_LIST;
	///Тип списка обработчиков сообщений
	typedef std::vector<boost::shared_ptr<Listener> > LISTENERS_LIST;
	///Тип таблицы привязки абонентов к адресам
	typedef std::map<int/*подадрес*/, std::pair<LISTENERS_LIST, LISTADDR> > LISTENERS_BIND;
	
	friend class OMNIBUS_INTERFACE;
	
	/**
	 * \brief Инициализация абонента на указанных канале и адресе
	 * \param omni_interface - указатель на объект управления утсройством OMNIBusBox
	 * \param channel - канал МКО, на котором создается абонент
	 * \param addr - адрес МКО, на котором создается абонент
	 */
	OMNI_Abonent(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel, int addr);

public:
	///Удаление абонента МКО
	~OMNI_Abonent();

	/**
	 * \brief Получение очередного времени ожидания сообщений
	 * 
	 * Берется из значения времени ожидания текущего блокирующего обработчика событий
	 * \return Текущее время ожидания сообщений
	 */
	int get_next_wait_time();

	/**
	 * \brief Передать данные контроллеру на указанном подадресе
	 * \param subaddr - подадрес, с которого контроллер заберет данные
	 * \param word_count - количество выставляемых слов данных
	 * \param WORDS - слова данных, выставляемые на указанном подадресе
	 * \return true - если данные были выставленны на указанном подадресе
	 */
	bool send_data_async(int sub_addr, int word_count, unsigned short* words);

	/**
	 * \brief Передать данные контроллеру на указанном подадресе в пакетном режиме
	 * \param subaddr - подадрес, с которого контроллер заберет данные
	 * \param word_count - количество выставляемых слов данных
	 * \param WORDS - слова данных, выставляемые на указанном подадресе
	 * \return true - если данные были выставленны на указанном подадресе
	 */
	bool send_data_packet_async(int sub_addr, int word_count, unsigned short* words);

	/**
	 * \brief Передать блок данных контроллеру, начиная с указанного подадреса
	 * \param subaddr - подадрес, с которого контроллер заберет данные
	 * \param word_count - количество выставляемых слов данных, кратно 32
	 * \param WORDS - слова данных, выставляемые на указанном подадресе
	 * \return true - если данные были выставленны на указанном подадресе
	 */
	bool send_datablock_async(int sub_addr, int word_count, unsigned short* words);

	/**
	 * \brief Очистить буфер обмена на указанном подадресе
	 * \param sub_addr - подадрес, буфер обмена которого будет очищен
	 */
	void clear_msg_list(int sub_addr);

	/**
	 * \brief Инициирование проверки поступивших данных зарегестрированными обработчиками
	 * \param timed_out - признак превышения времени ожидания сообщений
	 * \param sav - объект сохранения полученных данных в целевую область
	 */
	void FormListenersData(bool timed_out, Listener::SAVER* sav);

	/**
	 * \brief Чтение данных из указанного подадреса
	 * \param sub_addr - подадрес, из которого будет производиться чтение
	 * \return true - если чтение успешно завершилось
	 */
	bool read_data(int sub_addr);

	/**
	 * \brief Чтение данных из указанного списка подадресов
	 * \param sub_addr - подадреса, из которых будет производиться чтение
	 * \return true - если чтение успешно завершилось
	 */
	bool read_data(const ADDRESS_LIST& sub_addr);

	/**
	 * \brief Чтение данных изо всех подадресов на которых зарегестрированы обработчики сообщений
	 * \return true - если чтение успешно завершилось
	 */
	bool read_data();

	///Опрос наличия блокирующих обработчиков
	bool hasBlockingListeners();

	/**
	 * \brief Добавление обработчика сообщений на указанный подадрес
	 * \param sub_addr - подадрес на который добавляется обработчик сообщений
	 * \param listener - обработчик сообщений
	 */
	void add_listener(int sub_addr, boost::shared_ptr<Listener> listener);

	/**
	 * \brief Установить блокирующий обработчик сообщений.
	 *
	 * Блокирующий обработчик препятствует выходу из цикла ожидания сообщений до тех пор, пока не будут выполнены соответствующие этому обработчику условия
	 * \param sub_addr - подадрес на который добавляется обработчик сообщений
	 * \param active_listener - блокирующий обработчик сообщений.
	 * \param timeout - время ожидания сообщения
	 * \remark Если active_listener уже добавлен в качестве обработчика сообщений, ему меняется статус на блокирующий. Если это новый обработчик, то он добавляется в список обработчиков.
	 */
	void setBlockingListener(int sub_adr, const boost::shared_ptr<Listener>& active_listener, int timeout = 3000);

	/**
	 * \brief Очистка списка зарегестрированных обработчиков сообщений
	 * \param sub_addr - подадрес, на котором зарегестрированы обработчики
	 */
	void clear_listeners(int sub_addr);

	/**
	 * Очистить список блокирующих обработчиков сообщений
	 */
	void clearBlockingListeners();

	///Сбросить все обработчики сообщений в исходное состояние.
	void reset_listeners();

	/**
	 * \brief Удалить последний добавленный на подадрес обработчик сообщений
	 * \param sub_adr - подадрес, с которого удаляется последний обработчик сообщений
	 */
	void removeLastActiveListener(int sub_adr);

	///Получение текущего канала передачи МКО
	CHANNELS get_channel() const
	{
		return cur_channel;
	}

	///Текущий адрес абонента
	int get_address() const
	{
		return address;
	}

	/**
	 * \brief Форсированно ожидать чтения подадреса контроллером.
	 * \param sub_addr - подадрес, с которого контроллер должен забрать данные
	 */
	void wait_for_sending(int sub_addr);

	/**
	 * \brief Проверка на существовании обработчиков сообщений на указанном подадресе.
	 * \param sub_addr - подадрес, на котором проверяется наличие обработчиков
	 */
	bool has_listeners(int sub_addr)
	{
		return listeners.find(sub_addr) != listeners.end();
	}
protected:
	/**
	 * \brief Функция асинхронного запроса на чтение данных
	 * \param sub_addr - подадрес, с которого производится чтение
	 * \param max_word_count - размер буфера приема
	 * \param words - буфер приема
	 * \param RTMsg - описатель принятого сообщения
	 * \return 0 - в случае отсутствия ошибок.
	 * \remark При возникновении ошибок формируется соответствующая исключительная ситуация.
	 */
	int read_data_async(int sub_addr, int max_word_count, unsigned short* words, MSGADDR* RTMsg);

	/**
	 * \brief Функция асинхронного запроса на запись данных
	 * \param sub_addr - подадрес, в который производится запись
	 * \param max_word_count - размер буфера передачи
	 * \param words - буфер передачи
	 * \param RTMsg - описатель переданного сообщения
	 * \return true - в случае отсутствия ошибок.
	 * \remark При возникновении ошибок формируется соответствующая исключительная ситуация.
	 */
	bool send_data_async(int sub_addr, int word_count, unsigned short* WORDS, MSGADDR* f2msg);

	MSGADDR get_msg_addr(int sub_addr);
	LISTADDR get_list_addr(int sub_addr, int msg_count);
private:
	std::map<int, MSGADDR> addrCache;	// subaddr -> MSGADDR
	std::map<int, LISTADDR> addrCacheList;
	///Указатель на объект управления OMNIBusBox
	OMNIBUS_INTERFACE *card_interface;
	///Текущий канал МКО
	CHANNELS cur_channel;
	///Адрес абонента
	int address;
	///Текущее ядро OMNIBusBox
	HCORE cur_core;
	///Список обработчиков сообщений
	LISTENERS_BIND listeners;
	///Список блокирующих обработчиков соообщений
	LISTENERS_LIST blocking_listeners;
	///Текущая шина МКО
	mutable int BUS;

	///Количество слов на одном подадресе
	static const int max_send_words = 32;
	///Количество сообщений в буфере
	//static const int LIST_SIZE = 511;
	static const int LIST_SIZE = 100;
};

#endif