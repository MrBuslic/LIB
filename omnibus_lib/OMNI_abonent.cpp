#include "OMNI_abonent.h"
#include "omnibus.h"

#pragma warning (push, 0)
#include <boost/format.hpp>
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

namespace bl = boost::lambda;

#include <functional>
#include <stdexcept> 
#include <algorithm>
#pragma warning (pop)

const int OMNI_Abonent::max_send_words = 32;

OMNI_Abonent::OMNI_Abonent(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel, int addr)
{
	//Trace T("OMNI_Abonent::OMNI_Abonent");

	card_interface = omni_interface;
	address = addr;
	cur_channel = channel;
	cur_core = card_interface->getCurCore();

	//T << QString("address %1 cur_channel %2 cur_core %3").arg(address).arg(cur_channel).arg(cur_core).toStdString() << std::endl;

	int errval = BTI1553_RTConfig(RTCFG1553_DEFAULT/*|RTCFG1553_TERMONAB*/, address, cur_channel, cur_core);

	if (errval < 0)
		throw OMNI_AB_Error((boost::format("Ошибка конфигурирования канала %i ядра %i в режиме абонента (код ошибки 0x%X)") % cur_channel % cur_core % errval).str().c_str(),errval);
}

OMNI_Abonent::~OMNI_Abonent()
{
	//Trace T("OMNI_Abonent::~OMNI_Abonent");
	//T << QString("address %1 cur_channel %2 cur_core %3").arg(address).arg(cur_channel).arg(cur_core).toStdString() << std::endl;
	BTI1553_RTConfig(RTCFG1553_DEFAULT|RTCFG1553_DISABLE, address, cur_channel, cur_core);
}

int OMNI_Abonent::get_next_wait_time()
{
	auto res = std::find_if(blocking_listeners.begin(), blocking_listeners.end(), [](const LISTENERS_LIST::value_type& val){return val->isBlocker();});
	return res == blocking_listeners.end() ? 0 : (*res)->getTimeout();
};

bool OMNI_Abonent::send_data_async(int sub_addr, int word_count, unsigned short* words)
{
	if(word_count > max_send_words)
		throw OMNI_AB_Error((boost::format("Попытка передать данные превышаюшающие максимальный размер %i слова в режиме абонента") % max_send_words).str().c_str(), -1);

	BTI1553_MsgDataWr(words, word_count, get_msg_addr(sub_addr), cur_core);

	return true;
}

bool OMNI_Abonent::send_data_packet_async(int sub_addr, int word_count, unsigned short* words)
{
	int tail_words = word_count % max_send_words;
	
	int msg_count = word_count / max_send_words;
	std::shared_ptr<unsigned short> tmp_words = std::shared_ptr<unsigned short>(new unsigned short[max_send_words]);
	LISTADDR list_addr = get_list_addr(sub_addr, msg_count+ ( (tail_words != 0) ? 1 : 0 ));

	for (int i = 0; i< msg_count; i++)
	{
		std::copy(words+i*max_send_words, words+(i+1)*max_send_words, tmp_words.get());
	
		MSGADDR msg_addr = BTI1553_ListAddr(i, list_addr, cur_core);
		if (msg_addr == 0)
			throw OMNI_AB_Error((boost::format("Не удалось получить адрес сообщения для записи. Подадрес %i номер сообщения %i") % sub_addr % i).str().c_str(), -1);

		BTI1553_MsgDataWr(tmp_words.get(), max_send_words, msg_addr, cur_core);
		
	}
	if (tail_words != 0)
	{
		std::copy(words+msg_count*max_send_words, words+msg_count*max_send_words+tail_words, tmp_words.get());
		
		MSGADDR msg_addr = BTI1553_ListAddr(msg_count, list_addr, cur_core);
		if (msg_addr == 0)
			throw OMNI_AB_Error((boost::format("Не удалось получить адрес сообщения для записи. Подадрес %i номер сообщения %i") % sub_addr % msg_count).str().c_str(), -1);

		BTI1553_MsgDataWr(tmp_words.get(), tail_words, msg_addr, cur_core);
		
	}

	return true;
}

bool OMNI_Abonent::send_datablock_async(int sub_addr, int word_count, unsigned short* words)
{
	if((word_count % max_send_words) != 0)
		throw OMNI_AB_Error((boost::format("Попытка отправки в блочном режиме %i слов (не кратно 32)") % word_count).str().c_str(), -1);

	int nMessages = word_count / max_send_words;
	std::vector<MSGADDR> addrs(nMessages);
	int startAddr = 2;
	std::generate(addrs.begin(), addrs.end(), [&]()
	{
		return get_msg_addr(startAddr++);
	});

	BTI1553_MsgGroupDataWr(nMessages,  reinterpret_cast<unsigned short(*)[32]>(words), addrs.data(), cur_core);
	return true;
}

int OMNI_Abonent::read_data_async(int sub_addr, int max_word_count, unsigned short* words, MSGADDR* RTMsg)
{
	//Trace T("OMNI_Controller::read_data_async");
	//T <<  QString("sub_addr %1 word_count %2").arg(sub_addr).arg(max_word_count).toStdString() << std::endl;

	if(RTMsg == NULL)
		throw std::invalid_argument("Пустая структура сообщения");
	
	*RTMsg = BTI1553_RTGetMsg(sub_addr, address, RCV, sub_addr, cur_channel, cur_core);

	//T <<  QString("RTMsg %1").arg(*RTMsg).toStdString() << std::endl;

	BTI1553_MsgDataRd(words, max_word_count, *RTMsg, cur_core);

	return 0;
}

void OMNI_Abonent::clear_msg_list(int sub_addr)
{
	//Trace T("OMNI_Controller::clear_msg_list");
	//T <<  QString("sub_addr %1 listeners_size %2").arg(sub_addr).arg(listeners.size()).toStdString() << std::endl;

	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);

	if(itr == listeners.end())
		throw std::invalid_argument("На указанном подадресе нет абонентов");

	MSGFIELDS1553 tmp_data[LIST_SIZE];
	int len = LIST_SIZE;
	BTI1553_ListMultiBlockRd(reinterpret_cast<unsigned short*>(tmp_data), &len, itr->second.second, cur_core);
}

bool OMNI_Abonent::read_data(int sub_addr)
{
	//Trace T("OMNI_Controller::read_data");
	//T <<  QString("sub_addr %1 listeners_size %2").arg(sub_addr).arg(listeners.size()).toStdString() << std::endl;

	MSGFIELDS1553 tmp_data[LIST_SIZE];

	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);

	if(itr == listeners.end())
		throw std::invalid_argument("На указанном подадресе нет абонентов");

	int len = LIST_SIZE;
	if(!BTI1553_ListMultiBlockRd(reinterpret_cast<unsigned short*>(tmp_data), &len, itr->second.second, cur_core))
		return false;

	for(int i = 0; i < len; ++i)
	{
		int words_count = tmp_data[i].datacount;
		for(LISTENERS_LIST::iterator clients = itr->second.first.begin(); clients != itr->second.first.end(); ++clients)
			(*clients)->receive_message(card_interface ,cur_channel, address, sub_addr, words_count, tmp_data[i].data);
	}

	return len > 0;
}
bool OMNI_Abonent::read_data(const ADDRESS_LIST& sub_addr)
{
	//Trace T("OMNI_Controller::read_data");
	//T <<  QString("sub_addr_list_size %1").arg(sub_addr.size()).toStdString() << std::endl;

	std::vector<bool> res;
	res.reserve(sub_addr.size());

	std::transform(sub_addr.begin(), sub_addr.end(), std::back_inserter(res), [this](int addr){return this->read_data(addr);});
	
	return std::find(res.begin(), res.end(), true) != res.end(); 
}

bool OMNI_Abonent::read_data()
{
	//Trace T("OMNI_Controller::read_data");
	//T <<  QString("listeners_size %1").arg(listeners.size()).toStdString() << std::endl;

	std::vector<bool> res;
	res.reserve(listeners.size());

	for(auto listener = listeners.begin(); listener!=listeners.end(); ++listener)
		res.push_back(read_data(listener->first));

	return std::find(res.begin(), res.end(), true) != res.end(); 
}

void OMNI_Abonent::wait_for_sending(int sub_addr)
{
	MSGADDR f2msg = BTI1553_RTGetMsg(SUBADDRESS, address, XMT, sub_addr, cur_channel, cur_core);
	unsigned short typeval;
#ifdef WIN32
	unsigned long infoval;
#else
	unsigned int infoval;
#endif
	///todo Узнать что произошло с сообщением
	while (!(BTICard_EventLogRd(&typeval, &infoval, NULL, cur_core) && (typeval == EVENTTYPE_1553MSG) && (infoval == f2msg)));
}

void OMNI_Abonent::FormListenersData(bool timed_out, Listener::SAVER* sav)
{
	std::for_each(blocking_listeners.begin(), blocking_listeners.end(), 
		[&timed_out, &sav](LISTENERS_LIST::value_type& val)
	{
		return val->Commit(timed_out, sav);
	});

	blocking_listeners.erase(
		std::remove_if(blocking_listeners.begin(), blocking_listeners.end(), [](LISTENERS_LIST::value_type& val)
	{
		return !val->isBlocker();
	}), 
		blocking_listeners.end());
}

void OMNI_Abonent::add_listener(int sub_addr, std::shared_ptr<Listener> listener)
{
	//Trace T("OMNI_Controller::add_listener");
	//T <<  QString("sub_addr %1 listeners_size before %2").arg(sub_addr).arg(listeners.size()).toStdString() << std::endl;

	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);
	if(itr == listeners.end())
	{
		//T <<  "sub_addr not found in listeners" << std::endl;
		LISTADDR tmp_addr = BTI1553_RTCreateList(LISTCRT1553_FIFO,
			LIST_SIZE,
			MSGCRT1553_DEFAULT,
			SUBADDRESS,
			address,
			RCV,
			sub_addr,
			cur_channel,
			cur_core);
		listeners[sub_addr] = std::make_pair(LISTENERS_LIST(), tmp_addr);
	}
	int tmp_a = BTI1553_ListStatus(listeners[sub_addr].second, cur_core);

	//T <<  QString("list status %1").arg(tmp_a).toStdString() << std::endl;

	listeners[sub_addr].first.push_back(listener);
	if(listener->isBlocker())
		blocking_listeners.push_back(listeners[sub_addr].first.back());

	//T <<  QString("sub_addr %1 listeners_size after %2").arg(sub_addr).arg(listeners.size()).toStdString() << std::endl;
}

void OMNI_Abonent::clear_listeners(int sub_addr)
{
	//Trace T("OMNI_Controller::clear_listeners");
	//T <<  QString("sub_addr %1 listeners_size(before) %2").arg(sub_addr).arg(listeners.size()).toStdString() << std::endl;

	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);
	if(itr != listeners.end())
	{
		auto vec = itr->second.first;	
		blocking_listeners.erase(std::remove_if(blocking_listeners.begin(), blocking_listeners.end(), 
												[&vec](const LISTENERS_LIST::value_type& val)
												{
													return std::find_if(vec.begin(), vec.end(), 
																		[&val](const std::shared_ptr<Listener>& vec_val)
																		{
																			return vec_val == val;
																		}) == vec.end();
												}), blocking_listeners.end());
		listeners[sub_addr].first.clear();
	}
	//T <<  QString("listeners_size(after) %1").arg(listeners.size()).toStdString() << std::endl;
}

void OMNI_Abonent::reset_listeners()
{
	//Trace T("OMNI_Controller::reset_listeners");
	//T <<  QString("listeners_size(before) %1").arg(listeners.size()).toStdString() << std::endl;

	MSGFIELDS1553 tmp_data[LIST_SIZE];
	int len = LIST_SIZE;
	HCORE hc = cur_core;

	std::for_each(listeners.begin(), listeners.end(), [&hc, &tmp_data, &len](LISTENERS_BIND::value_type& val)->void
	{
		//Проходим по всем listeners, ищем те которые возвращают true на clearAll - это те которые ждут событий на подадресе
		if(std::count_if(val.second.first.begin(), val.second.first.end(), std::bind(&Listener::isBlocker, std::placeholders::_1)) > 0)
			BTI1553_ListMultiBlockRd(reinterpret_cast<unsigned short*>(tmp_data), &len, val.second.second, hc);//сбрасывает список данных подадреса
	});

	//T <<  QString("listeners_size(after) %1").arg(listeners.size()).toStdString() << std::endl;

	std::for_each(blocking_listeners.begin(), blocking_listeners.end(), std::bind(&Listener::clearAll, std::placeholders::_1));
}

bool OMNI_Abonent::hasBlockingListeners()
{
	return !blocking_listeners.empty();
}

void OMNI_Abonent::setBlockingListener(int sub_adr, const std::shared_ptr<Listener>& active_listener, int timeout)
{
	//Trace T("OMNI_Controller::setBlockingListener");
	//T <<  QString("sub_addr %1 timeout %2 blocking_listeners_size(before) %3").arg(sub_adr).arg(timeout).arg(blocking_listeners.size()).toStdString() << std::endl;

	active_listener->setTimeOut(timeout);
	LISTENERS_BIND::iterator itr = listeners.find(sub_adr);
	if(itr == listeners.end())
		throw std::runtime_error((boost::format("На указанном подадресе - %i нет приемников") % sub_adr).str().c_str());

	active_listener->setBlocker();

	if(std::find_if(itr->second.first.begin(), itr->second.first.end(), //Если такого listener'a вообще нет
					[&active_listener](const std::shared_ptr<Listener>& val)
					{
						return active_listener == val;
					}) == itr->second.first.end())
	{
		add_listener(sub_adr, active_listener);//Добавляем

		//T <<  "no listener in list"<< std::endl;
	}

	if(std::find_if(blocking_listeners.begin(), blocking_listeners.end(), //Если нет в списке активных listener
					[&active_listener](const std::shared_ptr<Listener>& val)
					{
						return active_listener == val;
					}) == blocking_listeners.end())
	{
		blocking_listeners.push_back(active_listener);

		//T <<  "no listener in active list"<< std::endl;
	}

	//T <<  QString("blocking_listeners_size(after) %1").arg(blocking_listeners.size()).toStdString() << std::endl;
}

void OMNI_Abonent::clearBlockingListeners()
{
	blocking_listeners.clear();
}

void OMNI_Abonent::removeLastActiveListener(int sub_adr)
{
	//Trace T("OMNI_Controller::removeLastActiveListener");
	
	//T <<  QString("listeners_size(before) %1").arg(listeners.size()).toStdString() << std::endl;

	LISTENERS_BIND::iterator itr = listeners.find(sub_adr);
	if(itr == listeners.end())
		throw std::runtime_error((boost::format("На указанном подадресе - %i нет приемников") % sub_adr).str().c_str());

	itr->second.first.pop_back();
	
	//T <<  QString("listeners_size(after) %1").arg(listeners.size()).toStdString() << std::endl;
}

MSGADDR OMNI_Abonent::get_msg_addr(int sub_addr)
{
	auto itr = addrCache.find(sub_addr);
	if (itr != addrCache.end())
		return itr->second;

	MSGADDR newEntry = BTI1553_RTCreateMsg(MSGCRT1553_LOG, SUBADDRESS, address, XMT, sub_addr, cur_channel, cur_core);
	addrCache[sub_addr] = newEntry;

	return newEntry;
}

LISTADDR OMNI_Abonent::get_list_addr(int sub_addr, int msg_count)
{
	
	auto itr = addrCacheList.find(sub_addr);
	if (itr != addrCacheList.end())
		return itr->second;
	

	LISTADDR newEntry = BTI1553_RTCreateList(LISTCRT1553_CIRCULAR | LISTCRT1553_WRITE, 
		msg_count, 
		MSGCRT1553_DEFAULT, 
		SUBADDRESS, 
		address, 
		XMT, 
		sub_addr, 
		cur_channel, 
		cur_core);
	
	if (newEntry == 0)
		throw OMNI_AB_Error("Не удалось создать список для записи", -1);
	addrCacheList[sub_addr] = newEntry;

	std::shared_ptr<unsigned short> tmp_words(new unsigned short[max_send_words], [](unsigned short *p) { delete[] p; });
	std::fill(tmp_words.get(), tmp_words.get() + max_send_words-1, 0x5555);

	for (int i =0; i< msg_count; i++)
	{
		tmp_words.get()[0] = i;
		int tmp_count = BTI1553_ListDataWr(tmp_words.get(), max_send_words, newEntry, cur_core);
		if (tmp_count == 0)
			throw OMNI_AB_Error((boost::format("Не удалось осуществить запись при создании списка. Подадрес %i") % sub_addr).str().c_str(), -1);
	}

	return newEntry;
}
