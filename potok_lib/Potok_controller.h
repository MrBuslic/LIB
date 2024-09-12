#pragma once 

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
class Potok_CTRL_Error : public std::runtime_error
{
public:
	/**
	*	\brief Конструктор класса OMNI_CTRL_Error
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	explicit Potok_CTRL_Error(const std::string& msg, int err_code) : std::runtime_error(msg), code(err_code) {}
	explicit Potok_CTRL_Error(const char* msg, int err_code) : std::runtime_error(msg), code(err_code) {}
public:
	///Код ошибки
	int code;
};

/**
*	\class OMNI_OS_Error
*	\brief Класс, обрабатывающий ошибки ответного слова
*/
class Potok_OS_Error : public std::runtime_error
{
public:
	/**
	*	\brief Конструктор класса OMNI_OS_Error
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
   explicit Potok_OS_Error(const std::string& msg, int err_code) : std::runtime_error(msg), code(err_code){}
   explicit Potok_OS_Error(const char* msg, int err_code) : std::runtime_error(msg), code(err_code){}
public:
	///Код ошибки
	int code;
};

class POTOK_INTERFACE;

/**
*	\class OMNI_Controller
*	\brief Класс, описывабщий контроллер МКО
*/
class Potok_Controller : public boost::noncopyable
{
	friend class POTOK_INTERFACE;
	/**
	*	\brief Конструктор класса OMNI_Controller
	*	\param omni_interface - ссылка на низкоуровневый объект взаимодействия с устройством OmniBusBox, обеспечивающим работу по МКО
	*	\param channel - канал, на котором создается контроллер
	*/
	Potok_Controller(POTOK_INTERFACE* omni_interface, CHANNELS channel);
public:
	///Деструктор класса OMNI_Controller
	~Potok_Controller();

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

	void apply_configuration();

	enum BUS_ERROR_ACTION
	{
		NO_RETRANSMIT = 0,
		RETRANSMIT_SAME_BUS = 1,
		RETRANSMIT_RESERVE_BUS = 2,
		RETRANSMIT_RESERVE_SAME_BUS = 3
	};

	enum PRIMARY_BUS
	{
		BUS_A = 0,
		BUS_B = 1
	};

	enum TX_TIMEOUT
	{
		TIMEOUT_14MS = 0,
		TIMEOUT_18MS = 1,
		TIMEOUT_26MS = 2,
		TIMEOUT_42MS = 3
	};

	void configure_norelpy_action(BUS_ERROR_ACTION action);
	void configure_primary_bus(PRIMARY_BUS bus);
	void configure_timeout(TX_TIMEOUT timeout);
	void configure_message_delay(unsigned short delay_us); // добавляется к базовой в 8 мкс
	void configure_frame_delay(unsigned short delay_64us); // пауза при переходе между списками сообщений. Мл. разряд = 64 мс
	void configure_error_stop(bool do_stop);
	void configure_startstop_flags(unsigned short flags); // комбинация флагов STARTSTOP_


private:
	// ожидает выполнения команды. не берёт владение указателем, не освобождает его. switch_frame - выполнить в новой очереди команд
	void run_message(PotokMessageBase* pMsg, bool switch_frame = true);

	// переключает очереди команд
	void do_frame_switch();
	/**
	*	\brief Обобщающая функция отправки сообщений
	*	\param address - адрес устройства
	*	\param subaddress - подадрес
	*	\param with_answer - признак приема/передачи
	*	\param Msg - возвращаемая по указателю струтктура с результатами обмена
	*/
    bool send(int address, int subaddress, int word_count, bool with_answer, PotokMessageBase* Msg);

	///Указатель на низкоуровневый объект взаимодействия с устройством OmniBusBox
	POTOK_INTERFACE *card_interface;

	BC_CONFIG current_cfg;

	std::string device_name;

	unsigned int chan_handle;

	///Список имен ошибок
	std::map<std::string, unsigned long> error_names;
	///Текущий канал
	CHANNELS cur_channel;
	// текущий список сообщений. 0 или 1
	char cur_frame = 0;
	///Текущее ядро 
	//HCORE cur_core;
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
