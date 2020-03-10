#pragma warning (push, 0)
#include <boost/format.hpp>
#include <cassert>
#include <string>
#pragma warning (pop)

#include "potok.h"

#include "instruments.h"

POTOK_INTERFACE::POTOK_INTERFACE(CARD_NUM card, CORE_NUM core) : base_bus(true)
{

	//if(core < 0 || core >= CORE_MAX)
	//	throw std::invalid_argument("Неверно задан номер ядра");

	//try
	//{
	//	int errval = BTICard_CardOpen(&hCard, card);

	//	if (errval)
	//		throw Potok_CORE_Error((boost::format("Не удается найти карту номер %i, или ошибка при открытии %i (%s).") 
	//																		% card % errval % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);

	//	errval = BTICard_CoreOpen(&cur_core, core, hCard);
	//	if(errval)
	//		throw Potok_CORE_Error((boost::format("Ошибка открытия ядра %i (%s).") 
	//														% core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);
	//	
	//	BTICard_CardReset(cur_core);
	//	errval = BTICard_EventLogConfig(LOGCFG_ENABLE, LOG_SIZE, cur_core);
	//	if(errval)
	//		throw Potok_CORE_Error((boost::format("Ошибка инициализации евент лога на ядре %i (%s).") 
	//														% core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);

	//}
	//catch(...)
	//{
	//	BTICard_CardClose(hCard);
	//	throw;
	//}
	//static const int CONTROL_DEVICE_IDX = 0;
	//static const int MONITOR_DEVICE_IDX = 1;

	int count = Config_GetDeviceName(card, nullptr);
	qDebug() << "POTOK: found N cards #" << count;

	if (count < 1)
		throw Potok_CORE_Error("Интерфейсы POTOK не обнаружены!", 0);

	if (card >= count)
		throw Potok_CORE_Error("Не найден управляющий интерфейс POTOK!", 0);

	char tmp_device_name[100] = {};

	// Инициализация первой карты как контроллера и абонента
	Config_GetDeviceName(card, tmp_device_name);
	control_n_chans = Config_GetChannelQuantity(tmp_device_name);

	device_name = std::string(tmp_device_name);
	qDebug() << "Control device '" << device_name.c_str() << "' has chans #=" << int(control_n_chans);
	if (control_n_chans < 2)
		throw Potok_CORE_Error("Недостаточное количество каналов на ведущей карте!", 0);


    mon_db_ctrl = std::make_unique<MongoMonitorDBController_v3>();

    QString conn = instr::GetIpFromSettings("MKO_db");

    mon_db_ctrl->tryConnect("", conn, false);

	//// Инициализация второй карты (при наличии) как монитора
	//if (count < 2)
	//{
	//	qDebug() << "POTOK: Monitor card not found!";
	//	return;
	//}

	//memset(device_name, sizeof(device_name), 0);
	//Config_GetDeviceName(MONITOR_DEVICE_IDX, device_name);
	//mon_n_chans = Config_GetChannelQuantity(device_name);

	//mon_device_name = std::string(device_name);
	//qDebug() << "Monitor device '" << mon_device_name.c_str() << "' has chans #=" << int(mon_n_chans);
	//if (mon_n_chans < 2)
	//	throw Potok_CORE_Error("Недостаточное количество каналов на карте монитора!", 0);

}
std::string POTOK_INTERFACE::getErrMsg(int errval) const
{
	//return BTICard_ErrDescStr(errval,hCard);
	return "";
}
POTOK_INTERFACE::~POTOK_INTERFACE()
{
	//BTICard_CardStop(cur_core);
	//BTICard_CardClose(hCard);
}

Potok_Abonent* POTOK_INTERFACE::addAbonent(CHANNELS channel, int address, bool refresh_state)
{
	return add<Potok_Abonent, AB_PARAMS>(AB_PARAMS(channel, address), refresh_state);
}

Potok_Abonent* POTOK_INTERFACE::getAbonent(CHANNELS channel, int address) const
{
	return get<Potok_Abonent, AB_PARAMS>(AB_PARAMS(channel, address));
}

void POTOK_INTERFACE::removeAbonent(CHANNELS channel, int address, bool refresh_state)
{
	//boost::shared_ptr<CardReseter> refresh;
	//if(refresh_state)
	//	refresh = boost::shared_ptr<CardReseter>(new CardReseter(this));

	//ABONENTS::iterator itr = abonents.find(channel);
	//if(itr != abonents.end())
	//{
	//	ADDR_MAP::iterator a_itr = itr->second.find(address);
	//	if(a_itr != itr->second.end())
	//		itr->second.erase(a_itr);
	//}
}

Potok_Controller* POTOK_INTERFACE::addController(CHANNELS channel, bool refresh_state)
{
	return add<Potok_Controller, CHANNELS>(channel, refresh_state);
}

Potok_Controller* POTOK_INTERFACE::getController(CHANNELS channel) const
{
	return get<Potok_Controller, CHANNELS>(channel);
}

void POTOK_INTERFACE::removeController(CHANNELS channel, bool refresh_state)
{
	//boost::shared_ptr<CardReseter> refresh;
	//if(refresh_state)
	//	refresh = boost::shared_ptr<CardReseter>(new CardReseter(this));

	//CONTROLLERS::iterator itr = controllers.find(channel);
	//if(itr != controllers.end())
	//	controllers.erase(itr);
}


Potok_Monitor* POTOK_INTERFACE::addMonitor(bool refresh_state)
{
	//boost::shared_ptr<CardReseter> refresh;
	//if(refresh_state)
	//	refresh = boost::shared_ptr<CardReseter>(new CardReseter(this));

	//monitor = MONITOR(new Potok_Monitor(this));
	//return getMonitor();
	return nullptr;
}

Potok_Monitor* POTOK_INTERFACE::getMonitor() const
{
	return monitor.get();
}

void POTOK_INTERFACE::removeMonitor(bool refresh_state)
{
	monitor.reset();
}


void POTOK_INTERFACE::startCore()
{
	//int errval = BTICard_CardStart(cur_core);
	//if (errval)
	//	throw Potok_CORE_Error(boost::str(boost::format("Не удается запустить контроллер МКО %i. Ошибка %i (%s)") 
																		//% cur_core % errval % BTICard_ErrDescStr(errval,hCard)).c_str(), errval); //.str().c_str()
}

void POTOK_INTERFACE::stopCore()
{
	//BTICard_CardStop(cur_core);
}

bool POTOK_INTERFACE::selfTest()
{
	//int errval = BTICard_CardTest(TEST_LEVEL_2, cur_core);
	//if (errval)
	//	throw Potok_CORE_Error((boost::format("PotokBox: ошибка тестирования. Текущее ядро %i") % cur_core).str().c_str(), errval);
	//BTICard_CardReset(cur_core);
	//errval = BTICard_EventLogConfig(LOGCFG_ENABLE, LOG_SIZE, cur_core);
	//if(errval)
	//	throw Potok_CORE_Error((boost::format("Ошибка инициализации евент лога на ядре %i (%s).") 
	//														% cur_core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);
	//BTICard_CardReset(cur_core);
	//BTICard_EventLogConfig(LOGCFG_ENABLE, LOG_SIZE, cur_core);

	return true;
}

void POTOK_INTERFACE::setAmplitude(unsigned short ampl, CHANNELS chan)
{
	//BTI1553_ChStop(chan, cur_core);
	//int errval = BTI1553_ParamAmplitudeConfig(PARAMCFG1553_DEFAULT, ampl, chan, cur_core);
	//if(errval)
	//	throw Potok_CORE_Error((boost::format("Ошибка изменения напряжения %i (%s).") 
	//														% cur_core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);
	//BTI1553_ChStart(chan, cur_core);
	
}

unsigned short POTOK_INTERFACE::getAmplitude(CHANNELS chan)
{
	unsigned short tmp = 0;
	//BTI1553_ParamAmplitudeGet(&tmp, chan, cur_core);
	return tmp;
}

template <>
std::shared_ptr<Potok_Abonent>& POTOK_INTERFACE::insert_objects(const AB_PARAMS& params)
{
	//return abonents[params.channel][params.address] =  std::shared_ptr<Potok_Abonent>(new Potok_Abonent(this, params.channel, params.address));
	//if (abonents[params.channel])
	//if (get(params))
	return abonents[params.channel] = std::shared_ptr<Potok_Abonent>(new Potok_Abonent(this, params.channel, params.address));
//	if (abonent.get())
//		throw Potok_CORE_Error("Абонент уже сконфигурирован, добавление новых невозможно", 0);
}

template <>
std::shared_ptr<Potok_Controller>& POTOK_INTERFACE::insert_objects(const CHANNELS& params)
{
	return controllers[params] =  std::shared_ptr<Potok_Controller>(new Potok_Controller(this, params));
}

template <>
Potok_Abonent* POTOK_INTERFACE::get<Potok_Abonent, AB_PARAMS, bool>(const AB_PARAMS& params) const
{
	//ABONENTS::const_iterator itr = abonents.find(params.channel);
	//if(itr != abonents.end())
	//{
	//	ADDR_MAP::const_iterator a_itr = itr->second.find(params.address);
	//	if(a_itr != itr->second.end())
	//		return a_itr->second.get();
	//}
	auto itr = abonents.find(params.channel);
	if (itr != abonents.end())
	{
		auto abonent = itr->second;
		if (abonent->get_address() == params.address)
			return abonent.get();

		// Если абонент на линии уже есть, нельзя добавить новый
		return nullptr;
	}
	return nullptr;
}

template <>
Potok_Controller* POTOK_INTERFACE::get<Potok_Controller, CHANNELS, bool>(const CHANNELS& params) const
{
	CONTROLLERS::const_iterator itr = controllers.find(params);
	if(itr != controllers.end())
		return itr->second.get();

	return NULL;
}
