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

bool OMNI_Abonent::send_data_async(int sub_addr, int word_count, unsigned short* words)
{
	if(word_count > max_send_words)
		throw OMNI_AB_Error((boost::format("Попытка передать данные превышаюшающие максимальный размер %i слова в режиме абонента") % max_send_words).str().c_str(), -1);

	BTI1553_MsgDataWr(words, word_count, get_msg_addr(sub_addr), cur_core);

	return true;
}

bool OMNI_Abonent::send_data_f5(int cmd_code, unsigned short _word)
{
	BTI1553_MsgDataWr(&_word, 1, get_msg_addr(cmd_code, true), cur_core);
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

MSGADDR OMNI_Abonent::get_msg_addr(int sub_addr, bool f5)
{
	int key = sub_addr;
	if (f5)
		key += 100;
	auto itr = addrCache.find(key);
	if (itr != addrCache.end())
		return itr->second;

	MSGADDR newEntry = BTI1553_RTCreateMsg(MSGCRT1553_LOG, f5 ? MODECODE : SUBADDRESS, address, XMT, sub_addr, cur_channel, cur_core);
	addrCache[key] = newEntry;

	return newEntry;
}


QList<MKO_AB_MSG> OMNI_Abonent::read_buf()
{
	MSGFIELDS1553 tmp_data[LIST_SIZE];
	QList<MKO_AB_MSG> tmp_list;
	for (int sa = 0; sa <= 31; sa++)
	{
		LISTADDR list_addr = get_list_addr_read(sa, LIST_SIZE);
		int len = LIST_SIZE;
		if (BTI1553_ListMultiBlockRd(reinterpret_cast<USHORT*>(tmp_data), &len, list_addr, cur_core)!= 0)

			for (int i = 0; i < len; ++i)
			{
				MKO_AB_MSG tmp_msg;
				tmp_msg.saddr = sa;
				int words_count = tmp_data[i].datacount;
				for (int j = 0; j < words_count; j++)
					tmp_msg.sd << tmp_data[i].data[j];

				tmp_list << tmp_msg;
			}

	}
	return tmp_list;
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

	//std::shared_ptr<unsigned short> tmp_words(new unsigned short[max_send_words], [](unsigned short *p) { delete[] p; });
	//std::fill(tmp_words.get(), tmp_words.get() + max_send_words-1, 0x5555);

	//for (int i =0; i< msg_count; i++)
	//{
	//	tmp_words.get()[0] = i;
	//	int tmp_count = BTI1553_ListDataWr(tmp_words.get(), max_send_words, newEntry, cur_core);
	//	if (tmp_count == 0)
	//		throw OMNI_AB_Error((boost::format("Не удалось осуществить запись при создании списка. Подадрес %i") % sub_addr).str().c_str(), -1);
	//}

	return newEntry;
}

LISTADDR OMNI_Abonent::get_list_addr_read(int sub_addr, int msg_count)
{
	auto itr = readCacheList.find(sub_addr);
	if (itr != readCacheList.end())
		return itr->second;


	LISTADDR newEntry = BTI1553_RTCreateList(LISTCRT1553_FIFO,
		LIST_SIZE,
		MSGCRT1553_DEFAULT,
		SUBADDRESS,
		address,
		RCV,
		sub_addr,
		cur_channel,
		cur_core);

	if (newEntry == 0)
		throw OMNI_AB_Error("Не удалось создать список для чтения", -1);
	readCacheList[sub_addr] = newEntry;

	return newEntry;
}

void OMNI_Abonent::reset_list(int sub_addr)
{
	auto itr = addrCacheList.find(sub_addr);
	if (itr != addrCacheList.end())
		addrCacheList.erase(sub_addr);
}


void OMNI_Abonent::set_rwd(unsigned short OS)
{
	if (OS == 0)
		OS = get_default_rwd();
	BTI1553_RTSWDWr(OS, address, cur_channel, cur_core);
}

int OMNI_Abonent::get_default_rwd()
{
	return address << 11;
}

void OMNI_Abonent::set_state(bool on)
{
	BTI1553_RTSetMode(on ? RTCFG1553_SIMULATE : RTCFG1553_DISABLE, address, cur_channel, cur_core);
	state = on;
}

bool OMNI_Abonent::get_state()
{
	return state;
}