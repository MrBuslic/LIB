#pragma warning (push, 0)
#include <boost/format.hpp>
#include <cassert>
#include <string>
#pragma warning (pop)

#include "omnibus.h"

OMNIBUS_INTERFACE::OMNIBUS_INTERFACE(CARD_NUM card, CORE_NUM core) : base_bus(true)
{
	if(core < 0 || core >= CORE_MAX)
		throw std::invalid_argument("Неверно задан номер ядра");

	try
	{
		int errval = BTICard_CardOpen(&hCard, card);

		if (errval)
			throw OMNI_CORE_Error((boost::format("Не удается найти карту номер %i, или ошибка при открытии %i (%s).") 
																			% card % errval % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);

		errval = BTICard_CoreOpen(&cur_core, core, hCard);
		if(errval)
			throw OMNI_CORE_Error((boost::format("Ошибка открытия ядра %i (%s).") 
															% core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);
		
		BTICard_CardReset(cur_core);
		errval = BTICard_EventLogConfig(LOGCFG_ENABLE, LOG_SIZE, cur_core);
		if(errval)
			throw OMNI_CORE_Error((boost::format("Ошибка инициализации евент лога на ядре %i (%s).") 
															% core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);

	}
	catch(...)
	{
		BTICard_CardClose(hCard);
		throw;
	}
}
std::string OMNIBUS_INTERFACE::getErrMsg(int errval) const
{
	return BTICard_ErrDescStr(errval,hCard);
}
OMNIBUS_INTERFACE::~OMNIBUS_INTERFACE()
{
	BTICard_CardStop(cur_core);
	BTICard_CardClose(hCard);
}

OMNI_Abonent* OMNIBUS_INTERFACE::addAbonent(CHANNELS channel, int address, bool refresh_state)
{
	return add<OMNI_Abonent, AB_PARAMS>(AB_PARAMS(channel, address), refresh_state);
}

OMNI_Abonent* OMNIBUS_INTERFACE::getAbonent(CHANNELS channel, int address) const
{
	return get<OMNI_Abonent,AB_PARAMS>(AB_PARAMS(channel, address));
}

void OMNIBUS_INTERFACE::removeAbonent(CHANNELS channel, int address, bool refresh_state)
{
	boost::shared_ptr<CardReseter> refresh;
	if(refresh_state)
		refresh = boost::shared_ptr<CardReseter>(new CardReseter(this));

	ABONENTS::iterator itr = abonents.find(channel);
	if(itr != abonents.end())
	{
		ADDR_MAP::iterator a_itr = itr->second.find(address);
		if(a_itr != itr->second.end())
			itr->second.erase(a_itr);
	}
}

OMNI_Controller* OMNIBUS_INTERFACE::addController(CHANNELS channel, bool refresh_state)
{
	return add<OMNI_Controller, CHANNELS>(channel, refresh_state);
}

OMNI_Controller* OMNIBUS_INTERFACE::getController(CHANNELS channel) const
{
	return get<OMNI_Controller, CHANNELS>(channel);
}

void OMNIBUS_INTERFACE::removeController(CHANNELS channel, bool refresh_state)
{
	boost::shared_ptr<CardReseter> refresh;
	if(refresh_state)
		refresh = boost::shared_ptr<CardReseter>(new CardReseter(this));

	CONTROLLERS::iterator itr = controllers.find(channel);
	if(itr != controllers.end())
		controllers.erase(itr);
}


OMNI_Monitor* OMNIBUS_INTERFACE::addMonitor(bool refresh_state)
{
	boost::shared_ptr<CardReseter> refresh;
	if(refresh_state)
		refresh = boost::shared_ptr<CardReseter>(new CardReseter(this));

	monitor = MONITOR(new OMNI_Monitor(this));
	return getMonitor();
}

OMNI_Monitor* OMNIBUS_INTERFACE::getMonitor() const
{
	return monitor.get();
}

void OMNIBUS_INTERFACE::removeMonitor(bool refresh_state)
{
	monitor.reset();
}


void OMNIBUS_INTERFACE::startCore()
{
	int errval = BTICard_CardStart(cur_core);
	if (errval)
		throw OMNI_CORE_Error(boost::str(boost::format("Не удается запустить контроллер МКО %i. Ошибка %i (%s)") 
																		% cur_core % errval % BTICard_ErrDescStr(errval,hCard)).c_str(), errval); //.str().c_str()
}

void OMNIBUS_INTERFACE::stopCore()
{
	BTICard_CardStop(cur_core);
}

bool OMNIBUS_INTERFACE::self_test()
{
	int errval = BTICard_CardTest(TEST_LEVEL_2, cur_core);
	if (errval)
		throw OMNI_CORE_Error((boost::format("OmniBusBox: ошибка тестирования. Текущее ядро %i") % cur_core).str().c_str(), errval);
	BTICard_CardReset(cur_core);
	errval = BTICard_EventLogConfig(LOGCFG_ENABLE, LOG_SIZE, cur_core);
	if(errval)
		throw OMNI_CORE_Error((boost::format("Ошибка инициализации евент лога на ядре %i (%s).") 
															% cur_core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);
	BTICard_CardReset(cur_core);
	BTICard_EventLogConfig(LOGCFG_ENABLE, LOG_SIZE, cur_core);

	return true;
}

void OMNIBUS_INTERFACE::setAmplitude(unsigned short ampl, CHANNELS chan)
{
	BTI1553_ChStop(chan, cur_core);
	int errval = BTI1553_ParamAmplitudeConfig(PARAMCFG1553_DEFAULT, ampl, chan, cur_core);
	if(errval)
		throw OMNI_CORE_Error((boost::format("Ошибка изменения напряжения %i (%s).") 
															% cur_core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);
	BTI1553_ChStart(chan, cur_core);
	
}

unsigned short OMNIBUS_INTERFACE::getAmplitude(CHANNELS chan)
{
	unsigned short tmp;
	BTI1553_ParamAmplitudeGet(&tmp, chan, cur_core);
	return tmp;
}

template <>
boost::shared_ptr<OMNI_Abonent>& OMNIBUS_INTERFACE::insert_objects(const AB_PARAMS& params)
{
	return abonents[params.channel][params.address] =  boost::shared_ptr<OMNI_Abonent>(new OMNI_Abonent(this, params.channel, params.address));
}

template <>
boost::shared_ptr<OMNI_Controller>& OMNIBUS_INTERFACE::insert_objects(const CHANNELS& params)
{
	return controllers[params] =  boost::shared_ptr<OMNI_Controller>(new OMNI_Controller(this, params));
}

template <>
OMNI_Abonent* OMNIBUS_INTERFACE::get<OMNI_Abonent, AB_PARAMS, bool>(const AB_PARAMS& params) const
{
	ABONENTS::const_iterator itr = abonents.find(params.channel);
	if(itr != abonents.end())
	{
		ADDR_MAP::const_iterator a_itr = itr->second.find(params.address);
		if(a_itr != itr->second.end())
			return a_itr->second.get();
	}

	return NULL;
}
template <>
OMNI_Controller* OMNIBUS_INTERFACE::get<OMNI_Controller, CHANNELS, bool>(const CHANNELS& params) const
{
	CONTROLLERS::const_iterator itr = controllers.find(params);
	if(itr != controllers.end())
		return itr->second.get();

	return NULL;
}
