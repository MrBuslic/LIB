#ifndef OMNI_AB_H
#define OMNI_AB_H

#pragma warning (push, 0)
#include <boost/noncopyable.hpp>
#include <memory>
#include <vector>
#include <map>
#include <algorithm>

#include <QList>
#include <QVariant>
#pragma warning (pop)

#include "defines.h"
#include <stdexcept>

class POTOK_INTERFACE;

struct MKO_AB_MSG
{
    int saddr;
    QVariantList sd;
};

/**
 * \class OMNI_AB_Error
 * \brief Класс объектов ошибок абонентов МКО
 */
class Potok_AB_Error : public std::runtime_error
{
public:
	/**
	 * \brief Инициализация объекта ошибки
	 * \param msg - сообщение об ошибке
	 * \param err_code - код ошибки
	 */
	Potok_AB_Error(const char* msg, int err_code) : std::runtime_error(msg), code(err_code){}
public:
	///Код ошибки
	int code;
};

/**
 * \brief Класс абонентов МКО
 */
class Potok_Abonent : public boost::noncopyable
{
protected:

	friend class POTOK_INTERFACE;
	
	/**
	 * \brief Инициализация абонента на указанных канале и адресе
	 * \param omni_interface - указатель на объект управления утсройством OMNIBusBox
	 * \param channel - канал МКО, на котором создается абонент
	 * \param addr - адрес МКО, на котором создается абонент
	 */
	Potok_Abonent(POTOK_INTERFACE* omni_interface, CHANNELS channel, int addr);

public:
	///Удаление абонента МКО
	~Potok_Abonent();

	bool send_data_f5(int cmd_code, unsigned short _word);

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

	///Получение текущего канала передачи МКО
	CHANNELS get_channel() const
	{
		return cur_channel;
	}

    QList<MKO_AB_MSG> read_buf();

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
	* \brief Сброс списка сообщений для начала нового цикла выдачи
	* \param sub_addr - подадрес, на котором нужно сбросить список
	*/
	void reset_list(int sub_addr);

	void set_rwd(unsigned short OS);

	int get_default_rwd();

	void set_state(bool on);

	bool get_state();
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
	int read_data_async(int sub_addr, int max_word_count, unsigned short* words, void* RTMsg);

	/**
	 * \brief Функция асинхронного запроса на запись данных
	 * \param sub_addr - подадрес, в который производится запись
	 * \param max_word_count - размер буфера передачи
	 * \param words - буфер передачи
	 * \param RTMsg - описатель переданного сообщения
	 * \return true - в случае отсутствия ошибок.
	 * \remark При возникновении ошибок формируется соответствующая исключительная ситуация.
	 */
	bool send_data_async(int sub_addr, int word_count, unsigned short* WORDS, void* f2msg);

	//MSGADDR get_msg_addr(int sub_addr, bool f5 = false);
	//LISTADDR get_list_addr(int sub_addr, int msg_count);
private:
	//std::map<int, MSGADDR> addrCache;	// subaddr -> MSGADDR
	//std::map<int, LISTADDR> addrCacheList;
	///Указатель на объект управления OMNIBusBox
	POTOK_INTERFACE *card_interface;
	///Текущий канал МКО
	std::string device_name;

	CHANNELS cur_channel;
	///Адрес абонента
	int address;
	unsigned int chan_handle;
	///Текущее ядро OMNIBusBox
	//HCORE cur_core;
	///Текущая шина МКО
	mutable int BUS;

	///Количество слов на одном подадресе
	static const int max_send_words;
	///Количество сообщений в буфере
	//static const int LIST_SIZE = 511;
	static const int LIST_SIZE = 100;
	bool state;

    bool need_os = true;

    unsigned short last_vs;
	unsigned short last_os;
	QVariantList last_data;

};

#endif

