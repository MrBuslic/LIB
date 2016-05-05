#ifndef OMNI_CTR_H
#define OMNI_CTR_H

#include "defines.h"
#include <memory>
#pragma warning (push, 0)
#include <map>
#include <boost/noncopyable.hpp>
#pragma warning (pop)
#include <stdexcept>

/**
*	\class OMNI_CTRL_Error
*	\brief Класс, обрабатывающий ошибки контроллера МКО
*/
class OMNI_CTRL_Error : public std::runtime_error
{
public:
	/**
	*	\brief Конструктор класса OMNI_CTRL_Error
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	explicit OMNI_CTRL_Error(const std::string& msg, int err_code) : std::runtime_error(msg), code(err_code){}
public:
	///Код ошибки
	int code;
};

/**
*	\class OMNI_OS_Error
*	\brief Класс, обрабатывающий ошибки ответного слова
*/
class OMNI_OS_Error : public std::runtime_error
{
public:
	/**
	*	\brief Конструктор класса OMNI_OS_Error
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	OMNI_OS_Error(const char* msg, int err_code) : std::runtime_error(msg), code(err_code){}
public:
	///Код ошибки
	int code;
};

class OMNIBUS_INTERFACE;

/**
*	\class OMNI_Controller
*	\brief Класс, описывабщий контроллер МКО
*/
class OMNI_Controller : public boost::noncopyable
{
	friend class OMNIBUS_INTERFACE;
	/**
	*	\brief Конструктор класса OMNI_Controller
	*	\param omni_interface - ссылка на низкоуровневый объект взаимодействия с устройством OmniBusBox, обеспечивающим работу по МКО
	*	\param channel - канал, на котором создается контроллер
	*/
	OMNI_Controller(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel);
public:
	///Деструктор класса OMNI_Controller
	~OMNI_Controller();

	/*!
	 * \brief Отправка сообщения в формате Ф1.
	 * \param address - адрес(номер) терминала
	 * \param subaddress - подадрес
	 * \param word_count - количество слов данных
	 * \param WORDS - слова данных
	 */
	bool send_data(int address, int subaddress, int word_count, unsigned short* WORDS);
	/*!
	 * \brief Чиклическая отправка сообщений в формате Ф1.
	 * \param address - адрес(номер) терминала
	 * \param subaddress - подадрес
	 * \param word_count - количество слов данных
	 * \param WORDS - слова данных
	 * \param msecs_timeout - задержка между сообщениями в мкс
	 */
	bool send_data_cycle(int address, int subaddress, int word_count, unsigned short* WORDS, int mcsecs_timeout);
	/*!
	 * \brief Установка задержки ожидания ответного слова
	 * \param value - задержка в сотнях наносекунд
	 */
	void set_timeout(int _value);
	/*!
	 * \brief Отправка сообщения по уже сформированному командному слову
	 * \param ks - заранее сформированное командное слово
	 * \param word_count - количество слов данных
	 * \param WORDS - слова данных
	 */
	bool send_nep(int ks, int word_count, unsigned short* WORDS);
	/*!
	 * \brief Отправка сообщения в формате Ф4.
	 * \param address - адрес(номер) терминала
	 * \param code - код команды
	 * \param data - буфер для слов данных
	 */
	bool send_command(int address, F4_COMMAND code, unsigned short* data);
	/*!
	 * \brief Запрос данных в формате Ф2
	 * \param address - адрес(номер) терминала
	 * \param subaddress - подадрес
	 * \param max_word_count - количество слов данных
	 * \param words - буфер для слов данных
	 */
	bool query_data(int address, int subaddress, int max_word_count, unsigned short* words);
	/**
	*	\brief Запрос командного слова последнего сообщения, отправленного контроллером
	*	\return Командное слово последнего сообщения, отправленного контроллером
	*/
	int get_last_cwd();
	/**
	*	\brief Запрос ответного слова последнего сообщения, отправленного контроллером
	*	\return Ответное слово последнего сообщения, отправленного контроллером
	*/
	int get_last_swd();
	/**
	*	\brief Установка линии основная/резервная
	*	\param reserve - если true - основная, иначе - резервная
	*/
	void set_bus(bool reserve);
	/**
	*	\brief Получение текущей амплитуды
	*	\return Текущая амплитуда
	*/
	unsigned short getAmplitude();
	/**
	*	\brief Установка признака генерации ошибок
	*	\param on - если true, ошибки генерируются, иначе - нет
	*/
	void set_error(bool on);
	/**
	*	\brief Установка параметров ошибок
	*	\param _name - название типа ошибки
	*	\param value - значение
	*	\param count - количество
	*	\param wordpos - идентификатор типа слова для искажения
	*	\param bitpos - номер бита
	*/
	void set_error_type(std::string _name, int value, int count, int wordpos, int bitpos);

private:
	/**
	*	\brief Обобщающая функция отправки сообщений
	*	\param address - адрес устройства
	*	\param subaddress - подадрес
	*	\param with_answer - признак приема/передачи
	*	\param Msg - возвращаемая по указателю струтктура с результатами обмена
	*/
	bool send(int address, int subaddress, int word_count, bool with_answer, XMITFIELDS1553* Msg);
private:
	///Указатель на низкоуровневый объект взаимодействия с устройством OmniBusBox
	OMNIBUS_INTERFACE *card_interface;
	///Список имен ошибок
	std::map<std::string, unsigned long> error_names;
	///Текущий канал
	CHANNELS cur_channel;
	///Текущее ядро 
	HCORE cur_core;
	///Размер окна для отправки сообщений
	static const int FRAME_WIDTH_MKSEC = 50;
	///Тип для списка команд формата Ф4
	typedef std::map<F4_COMMAND, std::pair<bool/*прием/передача*/, bool/*со словом данных*/> > COMMANDS;
	///Список команд формата Ф4
	COMMANDS commands;
	///Линия основная/резервная
	mutable int BUS;
	///Командное слово последнего сообщения
	int last_cwd;
	///Ответное слово последнего сообщения
	int last_swd;
#ifdef TEST_ENV
public:
	static int last_cwd_res;
#endif

};

#endif
