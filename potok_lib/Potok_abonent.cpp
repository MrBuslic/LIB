#include "Potok_abonent.h"
#include "potok.h"

#pragma warning (push, 0)
#include <boost/format.hpp>
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

namespace bl = boost::lambda;

#include <functional>
#include <stdexcept> 
#include <algorithm>
#pragma warning (pop) 

const int Potok_Abonent::max_send_words = 32;

Potok_Abonent::Potok_Abonent(POTOK_INTERFACE* potok_interface, CHANNELS channel, int addr) : chan_handle(0)
{
	card_interface = potok_interface;
	address = addr;
	cur_channel = channel;

	device_name = potok_interface->getDeviceName();
	if (device_name.empty())
		throw Potok_MON_Error("Пустое имя устройства монитора!", Potok_MON_Error::Mon_OtherHardFailure);

	//Trace T("OMNI_Abonent::OMNI_Abonent");

	//cur_core = card_interface->getCurCore();

	////T << QString("address %1 cur_channel %2 cur_core %3").arg(address).arg(cur_channel).arg(cur_core).toStdString() << std::endl;


	//int errval = BTI1553_RTConfig(RTCFG1553_DEFAULT/*|RTCFG1553_TERMONAB*/, address, cur_channel, cur_core);
	unsigned int errval = RT_OpenChannel(device_name.c_str(), cur_channel, &chan_handle);
    qDebug() << "ab errval " << errval;
	if (errval)
		throw Potok_MON_Error("Ошибка инициализации ОУ", Potok_MON_Error::Mon_OtherHardFailure);

    RT_CONFIG rt_conf;
    rt_conf.Fault = 0;
    rt_conf.RuleCommandEnable = 0xFFFFFFFF;
    rt_conf.ReceiveParameters = FORBIDSRQRST;
    rt_conf.AnswerBits = 0;


    errval = RT_SetConfig(chan_handle, &rt_conf);
   qDebug() << "ab errval 2 " << errval;
   if (errval)
       throw Potok_MON_Error("Ошибка инициализации ОУ 2", Potok_MON_Error::Mon_OtherHardFailure);



      errval = RT_Start(chan_handle, address);
   qDebug() << "ab errval 3 " << errval;
   if (errval)
       throw Potok_MON_Error("Ошибка инициализации ОУ", Potok_MON_Error::Mon_OtherHardFailure);

	//if (errval < 0)
	//	throw OMNI_AB_Error((boost::format("Ошибка конфигурирования канала %i ядра %i в режиме абонента (код ошибки 0x%X)") % cur_channel % cur_core % errval).str().c_str(),errval);
}

Potok_Abonent::~Potok_Abonent()
{
	if (chan_handle == 0)
		return;

	unsigned int errval = RT_Stop(chan_handle);
	errval = RT_CloseChannel(chan_handle);
}

QList<MKO_AB_MSG> Potok_Abonent::read_buf()
{
    std::vector<MsgFromMonitorDB> db_vect;

    QList<MKO_AB_MSG> tmp_list;
    unsigned int errval = WaitSomething(chan_handle, 0, 100000);
    if (errval > 0)
    {
        EvCommon ev_str;

        while (!RT_GetEvent(chan_handle, &ev_str))
        {
            MKO_AB_MSG tmp_msg;
            MsgFromMonitorDB db_msg;
            db_msg.dt = QDateTime::currentMSecsSinceEpoch()*1000;
            db_msg.reserveBus = false;
            db_msg.chan = 1;
            db_msg.addr = address;


            MKOWord tmp_cwd;

            if (ev_str.Format == 4)
            {

                db_msg.saddr = 31;
                tmp_cwd.trans_dir = 1;
                if (ev_str.Size_Command == 8)
                {
                unsigned int errval = RT_Stop(chan_handle);
                errval = RT_CloseChannel(chan_handle);
                errval = RT_OpenChannel(device_name.c_str(), cur_channel, &chan_handle);
                qDebug() << "reconfig errval " << errval;

                RT_CONFIG rt_conf;
                rt_conf.Fault = 0;
                rt_conf.RuleCommandEnable = 0xFFFFFFFF;
                rt_conf.ReceiveParameters = FORBIDSRQRST;
                rt_conf.AnswerBits = 0;


                errval = RT_SetConfig(chan_handle, &rt_conf);
               qDebug() << "reconfig errval 2 " << errval;



                  errval = RT_Start(chan_handle, address);


                  send_data_f5(0, last_vs);
                }
            }

            if ((ev_str.Format == 6) || (ev_str.Format == 5))
            {
                tmp_msg.sd << ev_str.Data[0];
                tmp_msg.saddr = 31;

                db_msg.saddr = 31;
                if (ev_str.Format == 6)
                {
                    //db_msg.data.push_back(ev_str.Data[0]);
					db_msg.data.push_back((quint16)last_data[0].toUInt());
                    tmp_list << tmp_msg;
                    tmp_cwd.trans_dir = 0;
                }
                else
				{
                    db_msg.data.push_back(last_vs);
                    tmp_cwd.trans_dir = 1;
                }
            }
            if ((ev_str.Format == 1) || (ev_str.Format == 2))
            {
                tmp_msg.saddr = ev_str.Subaddr;
                db_msg.saddr = ev_str.Subaddr;

                if (ev_str.Format == 1)
                {
                    tmp_cwd.trans_dir = 0;
					for (int i = 0; i < ev_str.Size_Command; i++)
					{
						tmp_msg.sd << ev_str.Data[i];
						//db_msg.data.push_back(ev_str.Data[i]);
						db_msg.data.push_back((quint16)last_data[i].toUInt());
					}
                    tmp_list << tmp_msg;
                 }
                else
				{
                    tmp_cwd.trans_dir = 1;
					for (int i = 0; i < ev_str.Size_Command; i++)
					{
                        //tmp_msg.sd << last_data[i];
                        //db_msg.data.push_back(last_data[i].toUInt());
                        tmp_msg.sd << ev_str.Data[i];
                        //db_msg.data.push_back(ev_str.Data[i]);
						db_msg.data.push_back((quint16)last_data[i].toUInt());
					}
                }
            }


            tmp_cwd.adr = db_msg.addr;
            tmp_cwd.subadr = db_msg.saddr;
            db_msg.nWords = ev_str.Size_Command;
            tmp_cwd.count_word = db_msg.nWords;

            db_msg.cwd = tmp_cwd.com_word;
            db_msg.swd = need_os ? ((address << 11) | TERM_SERVICE_REQUEST) : (address << 11);

            db_vect.push_back(db_msg);
            qDebug() << QString("new msg format %1 flags %2 Subaddr %3 Size_Command %4").arg(ev_str.Format).arg(ev_str.Flags, 2, 16, QChar('0')).arg(ev_str.Subaddr).arg(ev_str.Size_Command);
        }
        card_interface->mon_db_ctrl->insertMKOData(db_vect);
    }
    return tmp_list;
}

bool Potok_Abonent::send_data_async(int sub_addr, int word_count, unsigned short* words)
{
	if(word_count > max_send_words)
		throw Potok_AB_Error((boost::format("Попытка передать данные превышаюшающие максимальный размер %i слова в режиме абонента") % max_send_words).str().c_str(), -1);

	//BTI1553_MsgDataWr(words, word_count, get_msg_addr(sub_addr), cur_core);
    qDebug() << "set data " << word_count;
	last_data.clear();
    for (int i = 0; i < word_count; i++)
	{
        last_data << words[i];
	}
	unsigned int errval = RT_SetMessage(chan_handle, static_cast<char>(sub_addr), static_cast<unsigned short>(word_count), words);
	if (errval)
		throw Potok_MON_Error("Ошибка задания данных на подадресе ОУ", Potok_MON_Error::Mon_OtherHardFailure);

	return true;
}

bool Potok_Abonent::send_data_f5(int cmd_code, unsigned short _word)
{
    qDebug() << "set f5 " << _word;
    //unsigned int errval = RT_SetMessage(chan_handle, static_cast<char>(31), static_cast<unsigned short>(1), &_word);
    last_vs = _word;
    unsigned int errval = RT_SetRequest(chan_handle, _word, need_os ? 0 : 8);
    if (errval)
        throw Potok_MON_Error("Ошибка задания данных ф5 на подадресе ОУ", Potok_MON_Error::Mon_OtherHardFailure);
/*
    RT_CONFIG rt_conf;
    rt_conf.Fault = 0;
    rt_conf.RuleCommandEnable = 0xFFFFFFFF;
    rt_conf.ReceiveParameters = FORBIDSRQRST;
    rt_conf.AnswerBits = SERVICE_REQUEST;


    errval = RT_SetConfig(chan_handle, &rt_conf);
*/
	return true;
}

bool Potok_Abonent::send_data_packet_async(int sub_addr, int word_count, unsigned short* words)
{
    qDebug() << "send_data_packet_async ";
	//int tail_words = word_count % max_send_words;
	//
	//int msg_count = word_count / max_send_words;
	//std::shared_ptr<unsigned short> tmp_words = std::shared_ptr<unsigned short>(new unsigned short[max_send_words]);
	//LISTADDR list_addr = get_list_addr(sub_addr, msg_count+ ( (tail_words != 0) ? 1 : 0 ));

	//for (int i = 0; i< msg_count; i++)
	//{
	//	std::copy(words+i*max_send_words, words+(i+1)*max_send_words, tmp_words.get());
	//
	//	MSGADDR msg_addr = BTI1553_ListAddr(i, list_addr, cur_core);
	//	if (msg_addr == 0)
	//		throw OMNI_AB_Error((boost::format("Не удалось получить адрес сообщения для записи. Подадрес %i номер сообщения %i") % sub_addr % i).str().c_str(), -1);

	//	BTI1553_MsgDataWr(tmp_words.get(), max_send_words, msg_addr, cur_core);
	//	
	//}
	//if (tail_words != 0)
	//{
	//	std::copy(words+msg_count*max_send_words, words+msg_count*max_send_words+tail_words, tmp_words.get());
	//	
	//	MSGADDR msg_addr = BTI1553_ListAddr(msg_count, list_addr, cur_core);
	//	if (msg_addr == 0)
	//		throw OMNI_AB_Error((boost::format("Не удалось получить адрес сообщения для записи. Подадрес %i номер сообщения %i") % sub_addr % msg_count).str().c_str(), -1);

	//	BTI1553_MsgDataWr(tmp_words.get(), tail_words, msg_addr, cur_core);
	//	
	//}

	return true;
}

bool Potok_Abonent::send_datablock_async(int sub_addr, int word_count, unsigned short* words)
{
	//if((word_count % max_send_words) != 0)
	//	throw OMNI_AB_Error((boost::format("Попытка отправки в блочном режиме %i слов (не кратно 32)") % word_count).str().c_str(), -1);

	//int nMessages = word_count / max_send_words;
	//std::vector<MSGADDR> addrs(nMessages);
	//int startAddr = 2;
	//std::generate(addrs.begin(), addrs.end(), [&]()
	//{
	//	return get_msg_addr(startAddr++);
	//});

	//BTI1553_MsgGroupDataWr(nMessages,  reinterpret_cast<unsigned short(*)[32]>(words), addrs.data(), cur_core);
	return true;
}

int Potok_Abonent::read_data_async(int sub_addr, int max_word_count, unsigned short* words, void* RTMsg)
{
	////Trace T("OMNI_Controller::read_data_async");
	////T <<  QString("sub_addr %1 word_count %2").arg(sub_addr).arg(max_word_count).toStdString() << std::endl;

	//if(RTMsg == NULL)
	//	throw std::invalid_argument("Пустая структура сообщения");
	//
	//*RTMsg = BTI1553_RTGetMsg(sub_addr, address, RCV, sub_addr, cur_channel, cur_core);

	////T <<  QString("RTMsg %1").arg(*RTMsg).toStdString() << std::endl;

	//BTI1553_MsgDataRd(words, max_word_count, *RTMsg, cur_core);

	return 0;
}

void Potok_Abonent::wait_for_sending(int sub_addr)
{
//	MSGADDR f2msg = BTI1553_RTGetMsg(SUBADDRESS, address, XMT, sub_addr, cur_channel, cur_core);
//	unsigned short typeval;
//#ifdef WIN32
//	unsigned long infoval;
//#else
//	unsigned int infoval;
//#endif
//	///todo Узнать что произошло с сообщением
//	while (!(BTICard_EventLogRd(&typeval, &infoval, NULL, cur_core) && (typeval == EVENTTYPE_1553MSG) && (infoval == f2msg)));
}

//MSGADDR Potok_Abonent::get_msg_addr(int sub_addr, bool f5)
//{
//	//int key = sub_addr;
//	//if (f5)
//	//	key += 100;
//	//auto itr = addrCache.find(key);
//	//if (itr != addrCache.end())
//	//	return itr->second;
//
//	//MSGADDR newEntry = BTI1553_RTCreateMsg(MSGCRT1553_LOG, f5 ? MODECODE : SUBADDRESS, address, XMT, sub_addr, cur_channel, cur_core);
//	//addrCache[key] = newEntry;
//
//	//return newEntry;
//}
//
//LISTADDR Potok_Abonent::get_list_addr(int sub_addr, int msg_count)
//{
//	//auto itr = addrCacheList.find(sub_addr);
//	//if (itr != addrCacheList.end())
//	//	return itr->second;
//	//
//
//	//LISTADDR newEntry = BTI1553_RTCreateList(LISTCRT1553_CIRCULAR | LISTCRT1553_WRITE, 
//	//	msg_count, 
//	//	MSGCRT1553_DEFAULT, 
//	//	SUBADDRESS, 
//	//	address, 
//	//	XMT, 
//	//	sub_addr, 
//	//	cur_channel, 
//	//	cur_core);
//	//
//	//if (newEntry == 0)
//	//	throw OMNI_AB_Error("Не удалось создать список для записи", -1);
//	//addrCacheList[sub_addr] = newEntry;
//
//	//std::shared_ptr<unsigned short> tmp_words(new unsigned short[max_send_words], [](unsigned short *p) { delete[] p; });
//	//std::fill(tmp_words.get(), tmp_words.get() + max_send_words-1, 0x5555);
//
//	//for (int i =0; i< msg_count; i++)
//	//{
//	//	tmp_words.get()[0] = i;
//	//	int tmp_count = BTI1553_ListDataWr(tmp_words.get(), max_send_words, newEntry, cur_core);
//	//	if (tmp_count == 0)
//	//		throw OMNI_AB_Error((boost::format("Не удалось осуществить запись при создании списка. Подадрес %i") % sub_addr).str().c_str(), -1);
//	//}
//
//	//return newEntry;
//}
//
//void Potok_Abonent::reset_list(int sub_addr)
//{
//	auto itr = addrCacheList.find(sub_addr);
//	if (itr != addrCacheList.end())
//		addrCacheList.erase(sub_addr);
//}


void Potok_Abonent::set_rwd(unsigned short OS)
{
    if ((OS & 0x100) == 0x100)
        need_os = true;
    else
        need_os = false;
	//if (OS == 0)
	//	OS = get_default_rwd();
	//BTI1553_RTSWDWr(OS, address, cur_channel, cur_core);
}

int Potok_Abonent::get_default_rwd()
{
	return address << 11;
}

void Potok_Abonent::set_state(bool on)
{
	//BTI1553_RTSetMode(on ? RTCFG1553_SIMULATE : RTCFG1553_DISABLE, address, cur_channel, cur_core);
	state = on;
}

bool Potok_Abonent::get_state()
{
	return state;
}
