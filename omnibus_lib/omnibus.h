#ifndef OMNIBUSH
#define OMNIBUSH

#pragma warning (push, 0)
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>

#include <algorithm>
#include <functional>
#include <QtCore>
#pragma warning (pop)

#include "OMNI_controller.h"
#include "OMNI_abonent.h"
#include "OMNI_monitor.h"

#include "defines.h"

struct AB_PARAMS
{
	CHANNELS channel;
	int address;
	AB_PARAMS(CHANNELS ch, int adr) : channel(ch), address(adr){}
};

/**
 * \class OMNI_CORE_Error
 * \brief Класс ошибок устройства OMNIBusBox
 */
class OMNI_CORE_Error : public std::exception
{
public:
	/**
	 * \brief Инициализация объекта ошибки
	 * \param msg - сообщение об ошибке
	 * \param err_code - код ошибки
	 */
	OMNI_CORE_Error(const char* msg, int err_code) : std::exception(msg), code(err_code){}
public:
	///Код ошибки
	int code;
};

/**
 * \class OMNIBUS_INTERFACE
 * \brief Класс управления устройством OMNIBusBox
 */
class OMNIBUS_INTERFACE
{
private:
	static const int LOG_SIZE = 1024;
private:
	///сеанс связи с утройством
	HCARD hCard;
	///Текущее ядро OMNIBusBox
	HCORE cur_core;

	///Тип записи об абонентах на подадресе
	typedef std::map<int, boost::shared_ptr<OMNI_Abonent> > ADDR_MAP;
	///Тип записи об абонентах на адресе
	typedef std::map<int, ADDR_MAP> ABONENTS;
	///Тип записи о контроллерах на адресе
	typedef std::map<int, boost::shared_ptr<OMNI_Controller> > CONTROLLERS;
	///Тип записи о мониторах на адресе
	typedef std::unique_ptr<OMNI_Monitor> MONITOR;

	///Список абонентов
	ABONENTS abonents;
	///Список контролеров
	CONTROLLERS controllers;
	///Список мониторов
	MONITOR monitor;

	/**
	 * \class CardReseter
	 * \brief Класс автоматического совобождения ресурсов устройства
	 */
	class CardReseter
	{
		public:
			/**
			 * \brief Инициализация объекта освобождения ресурсов устройства OMNIBusBox
			 * \param host - указатель на объект управления устройством OMNIBusBox
		 	 */
			CardReseter(OMNIBUS_INTERFACE* host) : host_(host)
			{
				host_->stopCore();
			}
			///Освобождение ресурсов OMNIBusBox
			~CardReseter()
			{
				host_->startCore();
			}
		private:
			///Указатель на освобождаемый ресурс
			OMNIBUS_INTERFACE* host_;
	};

public:
	static const int NO_SWD = 0xFF;
	/**
	 * \brief Функция формирования командного слова
	 * \param adr - адрес целевого устройства МКО
	 * \param sub_adr - подадрес целевого устройства МКО
	 * \param count_words - число слов передачи
	 * \param read_flag - признак операции чтения
	 * \return Сформированное КС в соответствии с ГОСТ Р 52070-2003
	 */
	static int FormCmdWord(int adr, int sub_adr, int count_words, bool read_flag)
	{
		return BTI1553_ValPackCWD(adr, static_cast<int>(read_flag), sub_adr, count_words);//term t/r subadr word_count
	}
	/**
	 * \brief Инициализация устройства.
	 *
	 * Попытка инициализации устройства с получением номера сеанса #hCard
	 * Инициализация ядра по его номеру
	 *	\example init_device(1, &core);
	 */
	OMNIBUS_INTERFACE(CARD_NUM card, CORE_NUM core);
	///Удаление объекта управления
	~OMNIBUS_INTERFACE();

	/**
	 * \brief Процедура самотестирования устройства OMNIBusBox
	 * \return true в случае успешного завершения тестирования. 
	 * \remark При возникновении ошибок формируются соответствующие исключительные ситуации.
	 */
	bool self_test();

	///Получение идентификатора текущего ядра
	HCORE getCurCore()
	{
		return cur_core;
	}
	///Получение идентификатора текущего устройства
	HCARD getCardDescriptor()
	{
		return hCard;
	}
	/**
	 * \brief Установить линию обмена по МКО
	 * \param base - основная линия обмена
	 */
	void setLine(bool base)
	{
		base_bus = base;
	}

	/**
	 * Очистить спики абонентов, контроллеров и мониторов
	 */
	void clear_objects()
	{
		abonents.clear();
		controllers.clear();
		monitor.reset();
	}
	/**
	 * \brief Получение сообщения об ошибке
	 * \param Код ошибки 
	 * \return Сообщение об ошибке
	 */
	std::string getErrMsg(int errval) const;
	/**
	 * \brief Добавление абонента в список абонентов на адресе
	 * \param channel - канал МКО, на котором размещается абонент
	 * \param addr - адрес МКО, на котором размещается абонент
	 * \param refresh_state - признак автоматического осовбождения ресурса при возникновении ошибки
	 * \return Указатель на созданного абонента
	 */
	OMNI_Abonent* addAbonent(CHANNELS channel, int addr, bool refresh_state = true);
	/**
	 * \brief Удаление абонента из списка абонентов
	 * \param channel - канал МКО, на котором размещается абонент
	 * \param addr - адрес МКО, на котором размещается абонент
	 * \param refresh_state - признак автоматического осовбождения ресурса при возникновении ошибки
	 */
	void removeAbonent(CHANNELS channel, int address, bool refresh_state = true);
	/**
	 * \brief Получение установленного абонента
	 * \param channel - канал МКО, на котором размещается абонент
	 * \param addr - адрес МКО, на котором размещается абонент
	 */
	OMNI_Abonent* getAbonent(CHANNELS channel, int address) const;
	
	/**
	 * \brief Добавление контроллера в список контроллеров на адресе
	 * \param channel - канал МКО, на котором размещается контроллер
	 * \param addr - адрес МКО, на котором размещается контроллер
	 * \param refresh_state - признак автоматического осовбождения ресурса при возникновении ошибки
	 * \return Указатель на созданного контроллера
	 */
	OMNI_Controller* addController(CHANNELS channel, bool refresh_state = true);
	/**
	 * \brief Удаление контроллера из списка контроллеров
	 * \param channel - канал МКО, на котором размещается контроллер
	 * \param addr - адрес МКО, на котором размещается контроллер
	 * \param refresh_state - признак автоматического осовбождения ресурса при возникновении ошибки
	 */
	void removeController(CHANNELS channel, bool refresh_state = true);
	/**
	 * \brief Получение установленного контроллера
	 * \param channel - канал МКО, на котором размещается контроллер
	 * \param addr - адрес МКО, на котором размещается контроллер
	 */
	OMNI_Controller* getController(CHANNELS channel) const;
	/**
	 * \brief Добавление монитора в список мониторов на адресе
	 * \param refresh_state - признак автоматического осовбождения ресурса при возникновении ошибки
	 * \return Указатель на созданного монитора
	 */
	OMNI_Monitor* addMonitor(bool refresh_state = true);
	/**
	 * \brief Удаление монитора из списка мониторов
	 * \param refresh_state - признак автоматического осовбождения ресурса при возникновении ошибки
	 */
	void removeMonitor(bool refresh_state = true);
	/**
	 * \brief Получение установленного монитора
	 * \param addr - адрес МКО, на котором размещается монитор
	 */
	OMNI_Monitor* getMonitor() const;
	/**
	 * \brief Установить амплитуду сигнала
	 * \param ampl - уровень сигнала в Вольтах
	 * \param chan - номер канала МКО, на котором изменяется амплитуда
	 */
	void setAmplitude(unsigned short ampl, CHANNELS chan);
	/**
	 * \brief Получение текущего стандарта амплитуды сигнала на шине МКО
	 * \param chan - номер опрашиваемого канала МКО
	 */
	unsigned short getAmplitude(CHANNELS chan);
protected:	
	/**
	 * \brief Запуск обработки ядра в текущей конфигурации
	 * 
	 * Вызывается после конфигурирования каналов ядр как
	 * контроллеров шины или терминалов перед собственно
	 * обменом данными
	 * \param core_n - номер ядра
	 */
	void startCore();
	 ///Остановка всех операций с текущим ядром OMNIBusBox
	void stopCore();

	template <class T, class P>
	boost::shared_ptr<T>& insert_objects(const P& params);
	
	template <class T, class P>
	T* add(const P& params, bool refresh_state);

	template <class T, class P, class TMP>
	T* get(const P& params) const;

	template <class T, class P>
	T* get(const P& params) const;

private:
	///Текущая линия обмена по МКО
	bool base_bus;
};

template <class T, class P>
T* OMNIBUS_INTERFACE::get(const P& params) const
{
	T* ptr = get<T,P, bool>(params);
	if(ptr)
		ptr->BUS = base_bus ? MSGCRT1553_BUSA : MSGCRT1553_BUSB;
	return ptr;
}


template <class T, class P>
T* OMNIBUS_INTERFACE::add(const P& params, bool refresh_state)
{
	boost::shared_ptr<CardReseter> refresh;
	if(refresh_state)
		refresh = boost::shared_ptr<CardReseter>(new CardReseter(this));

	T *abn = NULL;
	if((abn = get<T, P>(params)) != NULL)
		return abn;

	boost::shared_ptr<T>& ptr = insert_objects<T>(params);
	ptr->BUS = base_bus ? MSGCRT1553_BUSA : MSGCRT1553_BUSB;

	return ptr.get(); 
}


#endif
