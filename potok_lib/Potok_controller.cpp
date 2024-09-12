#include "Potok_controller.h"
#include "potok.h"
#include "potok_types2.h"

#pragma warning (push, 0)
#include <boost/format.hpp>
#include <stdexcept> 
#pragma warning (pop)

F4_COMMAND operator ++ (F4_COMMAND& V, int)
{
	return V = F4_COMMAND(int(V)+1);
}

F4_COMMAND operator ++ (F4_COMMAND& V)
{
	return V = F4_COMMAND(int(V)+1);
}

Potok_Controller::Potok_Controller(POTOK_INTERFACE* potok_interface, CHANNELS channel) : chan_handle(0)
{
	card_interface = potok_interface;
	cur_channel = channel;

	device_name = potok_interface->getDeviceName();
	if (device_name.empty())
		throw Potok_CTRL_Error("Пустое имя устройства контроллера!", 0);

	//Trace T("OMNI_Abonent::OMNI_Abonent");

	//cur_core = card_interface->getCurCore();

	////T << QString("address %1 cur_channel %2 cur_core %3").arg(address).arg(cur_channel).arg(cur_core).toStdString() << std::endl;


	//int errval = BTI1553_RTConfig(RTCFG1553_DEFAULT/*|RTCFG1553_TERMONAB*/, address, cur_channel, cur_core);
	unsigned int errval = BC_OpenChannel(device_name.c_str(), cur_channel, &chan_handle);
	if (errval)
		throw Potok_CTRL_Error("Ошибка инициализации КШ", errval);

	configure_norelpy_action(NO_RETRANSMIT);
	configure_primary_bus(BUS_A);
	configure_timeout(TIMEOUT_26MS);
	configure_message_delay(100);
	configure_error_stop(false);
	configure_startstop_flags(0);
	apply_configuration();

	//Trace T("OMNI_Controller::OMNI_Controller");
	
	//card_interface = omni_interface;
	//cur_channel = channel;
	//cur_core = card_interface->getCurCore();

	////T << "cur_core " << QString::number(cur_core).toStdString() << "cur_channel" << QString::number(channel).toStdString() << std::endl;

	//int errval = BTI1553_BCConfig(BCCFG1553_DEFAULT/*|BCCFG1553_TERMONAB*/, cur_channel, cur_core);	/*Configure the core*/

	//if (errval < 0)
	//	throw OMNI_CTRL_Error((boost::format("Ошибка конфигурирования канала %i в режиме контроллера (код ошибки 0x%X)") % cur_channel % errval).str().c_str(),errval);

	//BTI1553_BCSchedFrame(FRAME_WIDTH_MKSEC, cur_channel, cur_core);

	for(F4_COMMAND a = F4_COMMAND(BEGIN + 1); a != RESERVE; ++a)
		commands[a] = std::make_pair(true/*прием/передача*/, false/*со словом данных*/);
	for(F4_COMMAND a = F4_COMMAND(RESERVE + 1); a != END; ++a)
		commands[a] = std::make_pair(true/*прием/передача*/, true/*со словом данных*/);

    commands[SYNC_WITH_DW].first			= false;
    commands[BLOCK_Nth_TRANSMITTER].first	= false;
    commands[DEBLOCK_Nth_TRANSMITTER].first = false;

	//error_names["ЧЕТНОСТЬ"] = ERRDEF1553_PAR;
	//error_names["ЧИСЛО_СЛОВ_АБС"] = ERRDEF1553_CNTWRDABS;
	//error_names["ЧИСЛО_СЛОВ_ОТН"] = ERRDEF1553_CNTWRDREL;
	//error_names["ЧИСЛО_БИТ"] = ERRDEF1553_CNTBIT;
	//error_names["МАНЧЕСТЕР_1"] = ERRDEF1553_MAN1;
	//error_names["МАНЧЕСТЕР_2"] = ERRDEF1553_MAN2;
	//error_names["ИНВ_СИНХР"] = ERRDEF1553_SYNC;
	//error_names["ПАУЗА"] = ERRDEF1553_GAP;
	//error_names["ПЕРЕСЕЧЕНИЕ_1"] = ERRDEF1553_ZEROX1;
	//error_names["ПЕРЕСЕЧЕНИЕ_2"] = ERRDEF1553_ZEROX2;
}
Potok_Controller::~Potok_Controller()
{
	if (chan_handle == 0)
		return;

	unsigned int errval = BC_CloseChannel(chan_handle);
	//Trace T("OMNI_Controller::~OMNI_Controller");
	//T << QString("cur_core %1 cur_channel %2").arg(cur_core).arg(cur_channel).toStdString() << std::endl;

	//BTI1553_BCConfig(BCCFG1553_DEFAULT | BCCFG1553_DISABLE, cur_channel, cur_core);
}

bool Potok_Controller::send(int address, int subaddress, int word_count, bool with_answer, PotokMessageBase* Msg)
{
    //qDebug() << QThread::currentThread() << "send" << "address: " << address<< "subaddress: " << subaddress<< "word_count: " << word_count;
	if (!Msg)
		throw std::invalid_argument("Сообщение не задано");
    std::vector<MsgFromMonitorDB> db_vect;
    MsgFromMonitorDB db_msg;


    MKOWord tmp_cwd;
    tmp_cwd.adr = static_cast<quint16>(address);
    tmp_cwd.subadr = static_cast<quint16>(subaddress);
    tmp_cwd.count_word = static_cast<quint16>(word_count);
    tmp_cwd.trans_dir = with_answer ? 1 : 0;

    //Msg->CommandWord = COMMAND_WORD(address, subaddress, word_count); //  POTOK_INTERFACE::formCmdWord ?

    Msg->CommandWord = tmp_cwd.com_word;

    try
    {
        run_message(Msg);
    }
    catch (Potok_CTRL_Error e)
    {
        qDebug() << QThread::currentThread() << "Potok_CTRL_Error.what(): " << e.what();
        return false;
    }
    catch (std::exception e)
    {
        qDebug() << QThread::currentThread() << "e.what(): " << e.what();
        return false;
    }
    catch (...)
    {
        qDebug() << QThread::currentThread() << "Не изветсное исключение в run_message";
        return false;
    }

    if (Msg->ControlWord & CONTROL::CONTR_ERROR)
    {
        qDebug() << QThread::currentThread() << "CONTR_ERROR";
		throw Potok_OS_Error("Ошибка на линии", 0);
    }

    db_msg.dt = QDateTime::currentMSecsSinceEpoch()*1000;
    db_msg.addr = address;
    db_msg.saddr = subaddress;
    db_msg.receive = with_answer ? 1 : 0;
    db_msg.nWords = word_count;
    db_msg.cwd = tmp_cwd.com_word;
    db_msg.reserveBus = false;
    db_msg.chan = 0;

    //qDebug() << QThread::currentThread() << "Msg->Format" << Msg->Format;

    if (Msg->Format < 3)
    {
        PPotokMessage1 msg1 = static_cast<PPotokMessage1>(Msg);
        db_msg.swd = msg1->StatusResponse;
        for (int i =0; i < word_count; i++)
            db_msg.data.push_back(msg1->Data[i]);
    }
    if (Msg->Format == 4)
    {
        PPotokMessage4 msg4 = static_cast<PPotokMessage4>(Msg);
        db_msg.swd = msg4->StatusResponse;
    }
    if (Msg->Format == 5)
    {
        PPotokMessage5 msg5 = static_cast<PPotokMessage5>(Msg);
        db_msg.swd = msg5->StatusResponse;
        db_msg.data.push_back(msg5->Data);
    }
    if (Msg->Format == 6)
    {
        PPotokMessage6 msg6 = static_cast<PPotokMessage6>(Msg);
        db_msg.swd = msg6->StatusResponse;
        db_msg.data.push_back(msg6->Data);
    }


    if (Msg->ControlWord & CONTROL::NORESP)
    {
        db_msg.swd = 0xFF;
    }
    db_vect.push_back(db_msg);

    if(!card_interface->mon_db_ctrl->insertMKOData(db_vect))
        qDebug() << QThread::currentThread() << "no insert to MKO db";

    if (Msg->ControlWord & CONTROL::NORESP)
    {
            qDebug() << QThread::currentThread() << "NORESP";
        throw Potok_OS_Error("Нет ответа", 0);
    }

    last_cwd = Msg->CommandWord;
    //qDebug() << QThread::currentThread() << "CommandWord" << Msg->CommandWord ;
	//Trace T("OMNI_Controller::send");
	//T <<  QString("adress %1 subaddress %2 word_count %3 with_answer % 4").arg(address).arg(subaddress).arg(word_count).arg(with_answer).toStdString() << std::endl;

	//Msg->ctrlflags = MSGCRT1553_BCRT | BUS;
	//Msg->cwd1      = POTOK_INTERFACE::formCmdWord(address, subaddress, word_count, with_answer);//term subadr word_count t/r
	//last_cwd = Msg->cwd1;
	//last_swd = POTOK_INTERFACE::NO_SWD;
	//int errval = BTI1553_BCTransmitMsg(Msg, cur_channel, cur_core);
	//if (errval < 0)
	//	throw OMNI_CTRL_Error((boost::format("Ошибка передачи данных в режиме контроллера (код ошибки 0x%X)") % errval).str().c_str(),errval);


	//if (Msg->errflags & (MSGERR1553_NORESP) )
	//	throw OMNI_OS_Error("Нет ответа", 0);

	//if (Msg->errflags & (MSGERR1553_ANYERR) )
	//	throw OMNI_OS_Error((boost::format("Ошибка на линии 0x%X") % Msg->errflags).str().c_str(), 1);
	//last_swd = Msg->swd1;

	return true;
}

bool Potok_Controller::send_data_cycle(int address, int subaddress, int word_count, unsigned short* WORDS, int mcsecs_timeout)
{
	//XMITFIELDS1553 Msg;
	//std::copy(WORDS, WORDS + word_count, Msg.data);
	//Msg.ctrlflags = MSGCRT1553_BCRT | MSGCRT1553_BUSA;
	//Msg.cwd1      = POTOK_INTERFACE::formCmdWord(address, subaddress, word_count, false);//term subadr word_count t/r
	//BTICard_CardStop(cur_core);
	//BTI1553_BCSchedFrame(mcsecs_timeout, cur_channel, cur_core);

	//BTI1553_BCSchedMsg(BTI1553_BCCreateMsg(MSGCRT1553_BCRT | BUS, POTOK_INTERFACE::formCmdWord(address, subaddress, word_count, false), 0, WORDS, cur_core), cur_channel, cur_core);

	//BTICard_CardStart(cur_core);
	throw std::runtime_error("Not implemented!");

	return true;
}

bool Potok_Controller::send_data(int address, int subaddress, int word_count, unsigned short* words)
{
	//Trace T("OMNI_Controller::send_data");
	//T <<  QString("adress %1 subaddress %2 word_count %3").arg(address).arg(subaddress).arg(word_count).toStdString() << std::endl;
    //qDebug() << QThread::currentThread() << "send_data" << "address: " << address << "subaddress: " << subaddress << "word_count: " << word_count << "words: " << words;
    if(words == nullptr)
		throw std::invalid_argument("Не указан буфер для приема/передачи данных");

	
	PotokMessage1 txmsg = {};
	txmsg.Format = 1;
    txmsg.Size = static_cast<quint16>(word_count);
	std::copy(words, words + word_count, txmsg.Data);
    try
    {
        return send(address, subaddress, word_count, false, &txmsg);
    }
    catch (Potok_CTRL_Error e)
    {
        //qDebug() << QThread::currentThread() << "Potok_CTRL_Error.what(): " << e.what();
        return false;
    }
    catch (...)
    {
        //qDebug() << QThread::currentThread() << "Не изветсное исключение в send";
        return false;
    }


		//if (Msg->errflags & (MSGERR1553_NORESP) )
		//	

        //if (Msg->errflags & (MSGERR1553_ANYERR) )
		//	throw OMNI_OS_Error((boost::format("Ошибка на линии 0x%X") % Msg->errflags).str().c_str(), 1);
      //  last_swd = txmsg.StatusResponse;

	//XMITFIELDS1553 Msg;
	//std::copy(words, words + word_count, Msg.data);
	//res = send(address, subaddress, word_count, false, &Msg);
}

bool Potok_Controller::send_nep(int ks, int word_count, unsigned short* words)
{
	//Trace T("OMNI_Controller::send_nep");
	//T <<  QString("ks %1 word_count %2").arg(ks).arg(word_count).toStdString() << std::endl;

	if(words == NULL)
		throw std::invalid_argument("Не указан буфер для приема/передачи данных");

	int address;
	int subaddress;
	int wcval;
	//int rt;
	bool rt;

	POTOK_INTERFACE::unpackCmdWord(ks, address, subaddress, wcval, rt);

	//BTI1553_ValUnpackCWD(ks, &address, &rt, &subaddress, &wcval);

	////T <<  QString("adress %1 subaddress %2 rt %3 wcval %4").arg(address).arg(subaddress).arg(rt).arg(wcval).toStdString() << std::endl;

	if ((!rt)&&(wcval != word_count))
		throw std::invalid_argument("Число слов данных в командном слове не совпадает с размером буфера для приема/передачи");

	bool res = false;

	//XMITFIELDS1553 Msg;
	//if(!rt)
	//	std::copy(words, words + word_count, Msg.data);
	//res = send(address, subaddress, wcval, rt==1, &Msg);

	return res;

}

bool Potok_Controller::send_command(int address, F4_COMMAND code, unsigned short* data)
{
	//Trace T("OMNI_Controller::send_command");
	//T <<  QString("adress %1 code %2").arg(address).arg(code).toStdString() << std::endl;
    //qDebug() << QThread::currentThread() << "send_command" << "address: " << address << "code: " << code << "data: " << data;
	bool res = false;
	//XMITFIELDS1553 Msg;

	COMMANDS::const_iterator itr = commands.find(code);
	if(itr == commands.end())
		throw Potok_CTRL_Error((boost::format("Команда контроллера (0x%X) отсутствует в ГОСТ Р52070-2003") % code).str().c_str(), -1);

	//if((itr->second.first == false) && (itr->second.second == true) /*Есть передача данных*/)
	//	Msg.data[0] = *data;

    PPotokMessageBase msg;
    if (itr->second.second == true)
    {
        if (itr->second.first == false)
        {
            PPotokMessage6 msg_6 = new PotokMessage6;
            msg_6->Format = 6;
            msg_6->Data = *data;
            msg = msg_6;
        }
        else
        {
            PPotokMessage5 msg_5 = new PotokMessage5;
            msg_5->Format = 5;
            msg = msg_5;
        }
    }
    else
    {
        PPotokMessage4 msg_4 = new PotokMessage4;
        msg_4->Format = 4;
        msg = msg_4;
    }

    last_swd = 0xff;
    try
    {
         send(address, 31, code, itr->second.first, msg);
    }
    catch (Potok_OS_Error e)
    {
        //qDebug()<< QThread::currentThread() << "Potok_Controller::send_command Potok_CTRL_Error.what(): " << e.what();
    }
    catch (Potok_CTRL_Error e)
    {
        //qDebug() << QThread::currentThread()<< "Potok_Controller::send_command Potok_CTRL_Error.what(): " << e.what();
    }

    if((itr->second.first == true) &&  (itr->second.second == true)/*Есть прием данных*/)
    {
        *data = static_cast<PPotokMessage5>(msg)->Data;
        last_swd = static_cast<PPotokMessage5>(msg)->StatusResponse;
    }
	//try
	//{
	//	res = send(address, 31/*subaddress*/, code, itr->second.first/*Прием/передача*/, &Msg);
	//}
	//catch(unsigned short err)
	//{
	//	throw OMNI_CTRL_Error((boost::format("Ошибка передачи данных в режиме контроллера, формат Ф4. Адрес %i канал %i. Ошибка передачи команды 0x%X")%
	//																						address % cur_channel % code).str().c_str(), err);
	//}
	//if((itr->second.first == true) &&  (itr->second.second == true)/*Есть прием данных*/)
	//	*data = Msg.data[0];

	//T <<  QString("adress %1 code %2 data %3").arg(address).arg(code).arg(*data).toStdString() << std::endl;
    delete msg;
	return res;
}

bool Potok_Controller::query_data(int address, int subaddress, int word_count, unsigned short* words)
{
	//Trace T("OMNI_Controller::query_data");
	//T <<  QString("adress %1 subaddress %2 word_count %3").arg(address).arg(subaddress).arg(word_count).toStdString() << std::endl;
	
	if(words == nullptr)
		throw std::invalid_argument("Не указан буфер для приема данных");

	PotokMessage2 msg;
	msg.Format = 2;
	msg.Size = word_count;

	send(address, subaddress, word_count, true, &msg);
	bool res = std::copy(msg.Data, msg.Data + word_count, words);

	//bool res = false;
	//XMITFIELDS1553 Msg;
	//res = send(address, subaddress, word_count, true, &Msg);
	//std::copy(Msg.data, Msg.data + word_count, words);

	return res;//false если NORESP
}

int Potok_Controller::get_last_cwd()
{
	return last_cwd;
}

int Potok_Controller::get_last_swd()
{
	return last_swd;
}

void Potok_Controller::set_bus(bool reserve)
{
	//Trace T("OMNI_Controller::set_bus");
	//T <<  QString("receive %1").arg(reserve ? "true" : "false").toStdString() << std::endl;
	//BUS = reserve ? MSGCRT1553_BUSB : MSGCRT1553_BUSA;
}

unsigned short Potok_Controller::getAmplitude()
{
	//Trace T("OMNI_Controller::getAmplitude");
	unsigned short tmp = 0;
	//BTI1553_ParamAmplitudeGet(&tmp, cur_channel, cur_core);
	
	//T <<  QString("amp %1 cur_channel %2 cur_core %3").arg(tmp).arg(cur_channel).arg(cur_core).toStdString() << std::endl;
	return tmp;
}

void Potok_Controller::set_error(bool on)
{
	//Trace T("OMNI_Controller::set_error");
	//T <<  QString("on  %1").arg(on ? "true" : "false").toStdString() << std::endl;
	//BTI1553_ErrorCtrl(on ? (ERRCTRL1553_ON | ERRCTRL1553_ANYMSG) : ERRCTRL1553_OFF, cur_channel, cur_core);
}

void Potok_Controller::set_error_type(std::string _name, int value, int count, int wordpos, int bitpos)
{
	//if (error_names.find(_name) == error_names.end())
	//	throw std::runtime_error(_name + ": неизвестное имя ошибки");
	//BTI1553_ErrorDefine(error_names[_name], value, count, wordpos, bitpos, cur_channel, cur_core);
}

void Potok_Controller::apply_configuration()
{
	unsigned int errval = BC_Configure(chan_handle, &current_cfg);
	if (errval)
		throw Potok_CTRL_Error("Ошибка задания параметров работы КШ", errval);

}

void Potok_Controller::set_timeout(int _value)
{
	TX_TIMEOUT timeout;
	if (_value < 0)
		throw Potok_CTRL_Error("Неверное значение параметра таймаута!", 0);
	else if (_value < 15)
		timeout = TIMEOUT_14MS;
	else if (_value < 19)
		timeout = TIMEOUT_18MS;
	else if (_value < 27)
		timeout = TIMEOUT_26MS;
	else if (_value < 43)
		timeout = TIMEOUT_42MS;
	else
		throw Potok_CTRL_Error("Недопустимое значение параметра таймаута!", 0);

	configure_timeout(timeout);

	//BTICard_CardStop(cur_core);
	//int res = BTI1553_BCSetTimeout(_value, cur_channel, cur_core);
	//BTICard_CardStart(cur_core);
}

void Potok_Controller::configure_norelpy_action(BUS_ERROR_ACTION action)
{
	current_cfg.Reply = static_cast<unsigned char>(action);
}

void Potok_Controller::configure_primary_bus(PRIMARY_BUS bus)
{
	current_cfg.MainBus = static_cast<unsigned char>(bus);
}

void Potok_Controller::configure_timeout(TX_TIMEOUT timeout)
{
	current_cfg.AnswerTimeout = static_cast<unsigned char>(timeout);
}

void Potok_Controller::configure_message_delay(unsigned short delay_us)
{
	current_cfg.MessageDelay = delay_us;
}

void Potok_Controller::configure_frame_delay(unsigned short delay_64us)
{
	current_cfg.FrameDelay = delay_64us;
}

void Potok_Controller::configure_error_stop(bool do_stop)
{
	current_cfg.ErrorStop = static_cast<unsigned char>(do_stop);
}

void Potok_Controller::configure_startstop_flags(unsigned short flags)
{
	current_cfg.StatStop = flags;
}

void Potok_Controller::run_message(PotokMessageBase* pMsg, bool switch_frame)
{
    //qDebug() << QThread::currentThread() << "run_message" << "pMsg: " << pMsg << "switch_frame: " << switch_frame;
	if (chan_handle == 0)
		throw Potok_CTRL_Error("КШ не проинициализирован", 0);

	if ((pMsg->Format >= INVALID_POTOK_MSGTYPE) || (pMsg->Format == 0))
		throw Potok_CTRL_Error("Неверный формат сообщения!", 0);

	if (switch_frame)
		do_frame_switch();

    //qDebug() << QThread::currentThread() << " msg ks: " << pMsg->CommandWord
    //<< " msg Format: " << pMsg->Format << " msg ControlWord: " << pMsg->ControlWord << " chan_handle: " << chan_handle << " cur_frame: " << static_cast<int>(cur_frame);


    int result = static_cast<int>(BC_AddMessage(chan_handle, cur_frame, pMsg));
	if (result < 0)
		throw Potok_CTRL_Error("Ошибка размещения команды в очереди!", result);
	int cmd_id = result;

    result = static_cast<int>(BC_Start(chan_handle, cur_frame));

	// if (result ) // TODO
    //qDebug()  << QThread::currentThread() <<  " BC_Start res "  << result;
    result = static_cast<int>(WaitSomething(chan_handle, 1, 0));
    //qDebug()  << QThread::currentThread() << " WaitSomething " << result;

	if (result == 0)
		throw Potok_CTRL_Error("Таймаут операции!", 0);
	else if (result < 0)
        throw Potok_CTRL_Error("Ошибка операции КШ", result);
    result = static_cast<int>(BC_GetMessage(chan_handle, cur_frame, pMsg, static_cast<quint16>(cmd_id)));
    //qDebug() << QThread::currentThread() << " BC_GetMessage " << result;
    if (result != 0)
        throw Potok_CTRL_Error("Ошибка получения результата операции КШ", result);
    auto data = static_cast<PPotokMessage5>(pMsg)->Data;
    //if(data == 0)
        //throw Potok_CTRL_Error("Ошибка получения даты сообщения КШ", result);

    //qDebug() << QThread::currentThread() << " pMsg->Data: " << data << " result GetMessage: " << result << " ControlWord: "<< pMsg->ControlWord;

}

void Potok_Controller::do_frame_switch()
{
	cur_frame = (cur_frame == 0) ? 1 : 0;
}
