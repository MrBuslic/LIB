#include "omnibus.h"
#include "OMNI_monitor.h"

//#include "Counters.hpp"
#include <sstream>
#include <iomanip>
#pragma warning (push, 0)
#include <boost/format.hpp>
#pragma warning (pop)

using std::string;

QDate OMNI_msg::cur_year = QDate(QDate::currentDate().year(), 1, 1);

OMNI_Monitor::OMNI_Monitor(OMNIBUS_INTERFACE* omni_interface)
{
	//Trace T("OMNI_Monitor::OMNI_Monitor");

	HCARD hCard = omni_interface->getCardDescriptor();
	card_interface = omni_interface;
	cur_core = card_interface->getCurCore();

	//T << QString("cur_core %1 cur_channel %2").arg(cur_core).arg(channel).toStdString() << std::endl;

	StartChannel(CHANNEL_1);
	StartChannel(CHANNEL_2);

	try
	{
		seq_handler = std::unique_ptr<SEQ_Handler>(new SEQ_Handler(omni_interface));
	}
	catch(...)
	{
		StopChannel(CHANNEL_1);
		StopChannel(CHANNEL_2);
		throw;
	}
}

OMNI_Monitor::~OMNI_Monitor()
{
	//Trace T("OMNI_Monitor::~OMNI_Monitor");
	//T << QString("cur_core %1 cur_channel %2").arg(cur_core).arg(cur_channel).toStdString() << std::endl;

	StopChannel(CHANNEL_1);
	StopChannel(CHANNEL_2);
}

void OMNI_Monitor::fetch_all_chans(SEQ_Handler::MSGLIST& msg_list)
{
	seq_handler->read_seq();
	seq_handler->fetch_all(msg_list);
}

SEQ_Handler::SEQ_Handler(OMNIBUS_INTERFACE *omni_interface)
{
	//Trace T("SEQ_Handler::SEQ_Handler");
	timeformat = boost::format("%02i:%02i:%02i.%03i.%03i ");
	HCARD hCard = omni_interface->getCardDescriptor();
	card_interface = omni_interface;
	cur_core = card_interface->getCurCore();
	int errval = BTICard_SeqConfig(SEQCFG_DEFAULT 
#ifdef SEQREAD_DMA
		| SEQCFG_DMA 
#endif
		| SEQCFG_128K, cur_core); //Что если воткнуть SEQCFG_ALLAVAIL?

	if (errval < 0)
		throw OMNI_MON_Error(
			(boost::format("Ошибка настройки последовательных записей %i на ядре %i (%s).")\
			% errval % cur_core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), 
			OMNI_MON_Error::Mon_OtherHardFailure);

/**
*
*  Configure the IRIG timer. (DEFAULT -> bit rate = IRIGB, internal, slave/receiver)
*  Sequential monitor will store IRIG time in sequential records
*
**/

	errval = BTICard_IRIGConfig(IRIGCFG_DEFAULT, cur_core);

	if (errval < 0)
		throw OMNI_MON_Error(
		(boost::format("Ошибка настройки таймера для режима монитора %i на ядре %i (%s).")\
		% errval % cur_core % BTICard_ErrDescStr(errval,cur_core)).str().c_str(), 
		OMNI_MON_Error::Mon_OtherHardFailure);

	timetagIsBCD = (TIMETAG_FORMAT_BCD == BTICard_TimerStatus(cur_core));
	//T << QString("timetagIsBCD %1").arg(timetagIsBCD ? "true" : "false").toStdString() << std::endl;

/**
*
*  Synchronize the on core IRIG timer with the computer local time
*
**/
	struct tm    *curtime;
	BTIIRIGTIME  irigtime;
	time_t       long_time;

	time( &long_time );								/* Get time as long integer.			*/
	curtime = localtime( &long_time );				/* Convert to local time.				*/

	irigtime.days  = (unsigned short)curtime->tm_yday;		/* Day of year (0 - 365; January 1 = 0) */
	irigtime.hours = (unsigned short)curtime->tm_hour;		/* Hours after midnight (0 - 23)		*/
	irigtime.min   = (unsigned short)curtime->tm_min;		/* Minutes after hour (0 - 59)			*/
	irigtime.sec   = (unsigned short)curtime->tm_sec;		/* Seconds after minute (0 - 59)		*/
	irigtime.msec  = 0;					/* The tm structure does not include milliseconds.	*/
	irigtime.usec  = 0;					/* The tm structure does not include microseconds.	*/

	errval = BTICard_IRIGWr(&irigtime, cur_core);
	if (errval < 0)
		throw OMNI_MON_Error(
		(boost::format("Ошибка синхронизации таймера %i на ядре %i (%s)")\
		% errval % cur_core % BTICard_ErrDescStr(errval, cur_core)).str().c_str(), 
		OMNI_MON_Error::Mon_OtherHardFailure);
}

unsigned long SEQ_Handler::read_avaliable_data()
{
	std::fill(&seqbuf[0], &seqbuf[0] + BUF_SIZE, 0);
	//ZeroMemory(&seqbuf[0], BUF_SIZE * sizeof(unsigned short));
#ifdef SEQREAD_DMA
	return BTICard_SeqDMARd(seqbuf, BUF_SIZE, cur_core);
#elif defined(SEQREAD_COMM)
	return BTICard_SeqCommRd(seqbuf, BUF_SIZE, cur_core);
#else
	unsigned long blkcnt;
	return BTICard_SeqBlkRd(seqbuf, BUF_SIZE, &blkcnt, cur_core)
#endif
}

void SEQ_Handler::read_seq()
{
	//Trace T("SEQ_Handler::read_seq");

	LPSEQRECORD1553 pRec1553 = NULL;
	LPSEQRECORDMORE1553 pRecMore = NULL;

	SEQFINDINFO sfinfo;

	/* Empty entire contents of sequential monitor into a buffer. */
	bool check_queue = true;
	//static Counter seq_counter;
	while (unsigned long seqcount = read_avaliable_data())
	{
		//seq_counter.clear();
		//seq_counter.start("мс");
		check_queue = false;
		int errval = BTICard_SeqFindInit(seqbuf, seqcount, &sfinfo);

		if (errval < 0)
			throw OMNI_MON_Error(
				(boost::format("Ошибка инициализации BTICard_SeqFindInit! (%s).")\
				% BTICard_ErrDescStr(errval, cur_core)).str().c_str(), 
				OMNI_MON_Error::Mon_OtherHardFailure);
		//T << QString("seqcount %1").arg(`).toStdString() << std::endl;

		//int i = 0;
		while(BTICard_SeqFindNext1553(&pRec1553,&sfinfo) == 0)
		{
			/* Get extended data for this record. */

			errval = BTICard_SeqFindMore1553(&pRecMore,pRec1553);

			if (errval < 0)
				throw OMNI_MON_Error(
					(boost::format("Ошибка BTICard_SeqFindMore1553! (%s).")\
					% BTICard_ErrDescStr(errval, cur_core)).str().c_str(), 
					OMNI_MON_Error::Mon_OtherHardFailure);

			if (!timetagIsBCD)
			{
				//Convert binary timetag to BCD
				BTICard_IRIGTimeBinToBCD(&(pRecMore->timestamph),
											&(pRec1553->timestamp),
											pRecMore->timestamph,
											pRec1553->timestamp);
			}

			//OMNI_msg tmp_msg(pRec1553, pRecMore);
			//msg_map[static_cast<CHANNELS>(tmp_msg.chan)].push_back(tmp_msg);
			msgs.push_back(OMNI_msg(pRec1553, pRecMore));
			//i++;
		}
		//double seq_el = seq_counter.elapsed();
		//qDebug() << seqcount << " " << i << " " << seq_el << " " << seq_el/i;
	}
//	seq_counter.stop();
	if (check_queue)
	{
		BOOL status = BTICard_SeqStatus(cur_core);
		switch (status)
		{
		case STAT_EMPTY: // всё ок
			break;
		case STAT_PARTIAL: // всё ок
			break;
		case STAT_FULL: // надо перезапустить 
			throw OMNI_MON_Error("У монитора переполнился буфер сообщений!", 
				OMNI_MON_Error::Mon_BufferFull);
			break;
		case STAT_OFF: // не должно быть такого
			throw OMNI_MON_Error("У монитора выключен буфер сообщений!",
				OMNI_MON_Error::Mon_BufferHalted);
			break;
		default:
			throw OMNI_MON_Error("Недопустимое состояние буфера монитора!",
				OMNI_MON_Error::Mon_BufferHalted);
		}
	}
}

void SEQ_Handler::read_list(CHANNELS chan, SEQ_Handler::MSGLIST& msg_list)
{
	//Trace T("SEQ_Handler::read_list");
	//T << QString("chan %1").arg(chan).toStdString() << std::endl;

	//auto& chanMsgs = msg_map[chan];
	//std::copy(chanMsgs.cbegin(), chanMsgs.cend(), std::back_inserter(msg_list));
	//chanMsgs.clear();
	throw std::runtime_error("not supported!");
}


void SEQ_Handler::fetch_all(MSGLIST& msg_list)
{
	std::copy(msgs.cbegin(), msgs.cend(), std::back_inserter(msg_list));
	msgs.clear();
}


std::string OMNI_Monitor::timeStamp()
{
	return seq_handler->timeStamp();
}

void OMNI_Monitor::StopChannel(CHANNELS chan)
{
	BTI1553_MonConfig(MONCFG1553_DEFAULT | BCCFG1553_DISABLE, chan, cur_core);
}

void OMNI_Monitor::StartChannel(CHANNELS chan)
{
	int errval = BTI1553_MonConfig(MONCFG1553_DEFAULT, chan, cur_core);

	if (errval < 0)
		throw OMNI_MON_Error((boost::format("Ошибка конфигурирования канала %i ядра %i в режиме монитора (код ошибки %i)") 
		% chan % cur_core % errval).str().c_str(), OMNI_MON_Error::Mon_OtherHardFailure);
}


std::string SEQ_Handler::timeStamp()
{
	//Trace T("SEQ_Handler::timeStamp");
	//T << QString("cur_core %1").arg(cur_core).toStdString() << std::endl;
	BTIIRIGTIME tmp_time;
	BTICard_IRIGRd(&tmp_time, cur_core);
	timeformat.clear();
	return (timeformat	%  tmp_time.hours
														%  tmp_time.min
														%  tmp_time.sec
														%  tmp_time.msec
														%  tmp_time.usec).str();
}

//////////////////////////////////////////////////////////////////////////

//#include "Counters.hpp"
OMNI_msg::OMNI_msg()
: chan(-1), swd(OMNIBUS_INTERFACE::NO_SWD), swd2(OMNIBUS_INTERFACE::NO_SWD),
cwd(INVALID_CWD), cwd2(INVALID_CWD),
receive(false), isF4(false), reserveBus(false),
F4code(-1), addr(-1), saddr(-1),
noReply(0), abMsgError(0), abServiceRequest(0), abBroadcast(0), abBusy(0),
abFailure(0), abBusControl(0), abOuFailure(0),
haveError(0), errProtocol(0), errSync(0), errDatacount(0), errManchester(0),
errParity(0), errWord(0), errRetry(0), errSystem(0)
{}

OMNI_msg::OMNI_msg(LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore)
	: chan(-1), swd(OMNIBUS_INTERFACE::NO_SWD), swd2(OMNIBUS_INTERFACE::NO_SWD), 
	cwd(INVALID_CWD), cwd2(INVALID_CWD), 
	receive(false), isF4(false), reserveBus(false),
	F4code(-1), addr(-1), saddr(-1),
	noReply(0), abMsgError(0), abServiceRequest(0), abBroadcast(0), abBusy(0),
	abFailure(0), abBusControl(0), abOuFailure(0), 
	haveError(0), errProtocol(0), errSync(0), errDatacount(0), errManchester(0),
	errParity(0), errWord(0), errRetry(0), errSystem(0)
{
	Parse1553(pRec1553, pRecMore);
	//BuildDescription();
}

inline static std::string formatMsgPart(const std::string& descr, const int value)
{
	static boost::format fmt(" %s 0x%04X");
	fmt.clear();
	return boost::str(fmt % descr % value);
}

#include <QDateTime>

void OMNI_msg::Parse1553( LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore )
{
	//static boost::format timeformat("%02i:%02i:%02i.%03i.%03i");
	//timeformat.clear();

	int days = BTICard_IRIGFieldGetDays	(pRecMore->timestamph, pRec1553->timestamp);
	int hours = BTICard_IRIGFieldGetHours	(pRecMore->timestamph, pRec1553->timestamp);
	int minutes = BTICard_IRIGFieldGetMin		(pRecMore->timestamph, pRec1553->timestamp);
	int seconds = BTICard_IRIGFieldGetSec		(pRecMore->timestamph, pRec1553->timestamp);
	int millisec = BTICard_IRIGFieldGetMillisec	(pRecMore->timestamph, pRec1553->timestamp);
	int microsec = BTICard_IRIGFieldGetMicrosec	(pRecMore->timestamph, pRec1553->timestamp);
	//this->time_stamp = (timeformat % hours %  minutes % seconds % millisec % microsec).str();

	//QDate tmp_date(QDate::currentDate().year(), 1, 1);
	//QString tmp_string1 = tmp_date.toString("dd.MM.yyyy");
	QDate tmp_date = cur_year.addDays(days);
	//QString tmp_string2 = tmp_date.toString("dd.MM.yyyy");
	QTime tmp_time(hours, minutes, seconds, millisec);
	QDateTime tmp_date_time(tmp_date, tmp_time);

	this->raw_time_stamp = tmp_date_time.toMSecsSinceEpoch()*1000 + microsec;
	//QString tmp_time_str = QDateTime::fromMSecsSinceEpoch(raw_time_stamp / 1000).toString("dd.MM.yyyy hh:mm:ss.zzz");
	//tmp_time_str += QString(".%1").arg(raw_time_stamp % 1000);

		//static_cast<uint64_t>(days) * 24 * 60 * 60 * 1e6 + 
		//static_cast<uint64_t>(hours) * 60 * 60 * 1e6 +
		//static_cast<uint64_t>(minutes) * 60 * 1e6 +
		//static_cast<uint64_t>(seconds) * 1e6 + 
		//static_cast<uint64_t>(millisec) * 1e3 +
		//static_cast<uint64_t>(microsec);

	this->chan			= (pRec1553->activity & MSGACT1553_CHMASK) >> MSGACT1553_CHSHIFT;
	if (this->chan >= CH_COL)
		throw OMNI_MON_Error("Получено сообщение с некорректным номером МКО!", 
			OMNI_MON_Error::Mon_OtherHardFailure);

	this->haveError		= (pRec1553->error & MSGERR1553_ANYERR)		? 1 : 0;

	this->errProtocol   = (pRec1553->error & MSGERR1553_PROTOCOL)	? 1 : 0;
	this->errSync		= (pRec1553->error & MSGERR1553_SYNC)		? 1 : 0; 
	this->errDatacount  = (pRec1553->error & MSGERR1553_DATACOUNT)	? 1 : 0;
	this->errManchester = (pRec1553->error & MSGERR1553_MANCH)		? 1 : 0;
	this->errParity		= (pRec1553->error & MSGERR1553_PARITY)		? 1 : 0;
	this->errWord		= (pRec1553->error & MSGERR1553_WORD)		? 1 : 0;
	this->errRetry		= (pRec1553->error & MSGERR1553_RETRY)		? 1 : 0;
	this->errSystem		= (pRec1553->error & MSGERR1553_SYSTEM)		? 1 : 0;
	
	this->noReply		= (pRec1553->error & MSGERR1553_NORESP)		? 1 : 0;

	if (pRec1553->activity & MSGACT1553_RCVCWD1) 
	{
		this->cwd = pRec1553->cwd1;

		int msg_rt = 0;
		BTI1553_ValUnpackCWD(this->cwd, &this->addr, &msg_rt, &this->saddr, &this->F4code);
		this->receive = (msg_rt != 0);

		this->isF4 = (this->saddr == 0) || (this->saddr == 31);
		this->reserveBus = (pRec1553->activity & MSGACT1553_BUS);

		// не 0 сд, а 32
		if (!this->isF4 && (this->F4code == 0))
			this->F4code = 32;
	}

	if (pRec1553->activity & MSGACT1553_RCVCWD2)
	{
		this->cwd2 = pRec1553->cwd2;
	}
	
	if (pRec1553->activity & MSGACT1553_RCVSWD1)
	{
		this->swd = pRec1553->swd1;

		this->abMsgError		= (this->swd & SWD1553_ME)    ? 1 : 0;
		this->abServiceRequest	= (this->swd & SWD1553_SRQ)   ? 1 : 0;
		this->abBroadcast		= (this->swd & SWD1553_BCAST) ? 1 : 0;
		this->abBusy			= (this->swd & SWD1553_BUSY)  ? 1 : 0;
		this->abFailure			= (this->swd & SWD1553_SSF)   ? 1 : 0;
		this->abBusControl		= (this->swd & SWD1553_DBC)   ? 1 : 0;
		this->abOuFailure		= (this->swd & SWD1553_TF)    ? 1 : 0; //???
	}
	
	if (pRec1553->activity & MSGACT1553_RCVSWD2) 
	{
		this->swd2 = pRec1553->swd2;
	}

	this->words.reserve(pRec1553->datacount);
	if ( (!this->receive) || (this->receive && (pRec1553->activity & MSGACT1553_RCVSWD1)) )
	{
		std::copy(pRec1553->data, pRec1553->data + pRec1553->datacount, 
			std::back_inserter(this->words));
	}
}

void OMNI_msg::BuildDescription()
{
	std::stringstream msgDescr;
	msgDescr << this->time_stamp;
	msgDescr << " МКО " << this->chan;
	msgDescr << (this->reserveBus ? ".Р" : ".О");

	if (this->cwd != INVALID_CWD)
	{
		msgDescr << " КС 0x" <<  std::hex << std::setfill('0')
			<< std::setw(4) << this->cwd << std::setfill(' ') << std::dec;

		if (this->isF4)
		{
			msgDescr << " адрес " << this->addr << "/" << this->saddr <<
				" команда Ф4 = " << this->F4code;
		}
		else
		{
			msgDescr << (this->receive ? " прием с адреса " : " передача на адрес ");
			msgDescr << this->addr << "/" << this->saddr << " " << this->F4code << " сл.";
		}
	}

	if (this->cwd2 != INVALID_CWD)
	{
		msgDescr << formatMsgPart("КС2", this->cwd2);
	}

	if (this->swd != OMNIBUS_INTERFACE::NO_SWD)
	{
		msgDescr << formatMsgPart("ОС", this->swd);
		msgDescr << " (" << ((this->swd & SWD1553_TAMASK) >> 11) << " адр.";

		if (this->abMsgError)
			msgDescr << " 'ошибка в сообщении'";
		if (this->abServiceRequest)
			msgDescr << " 'запрос на обслуживание'";
		if (this->abBroadcast)
			msgDescr << " 'признак широковещания'";
		if (this->abBusy)
			msgDescr << " 'абонент занят'";
		if (this->abFailure)
			msgDescr << " 'неисправность абонента'";
		if (this->abBusControl)
			msgDescr << " 'принято управление интерфейсом'";
		if (this->abOuFailure)
			msgDescr << " 'неисправность ОУ'";
		msgDescr << ")";
	}

	if (this->swd2 != OMNIBUS_INTERFACE::NO_SWD)
	{
		msgDescr << formatMsgPart("ОС2", this->swd2);
	}

	if (this->noReply)
	{
		msgDescr << " нет ответа";
	}

	if (this->haveError)
	{
		msgDescr << " ошибка: ";

		if (this->errProtocol)
			msgDescr << " 'ошибка протокола'";
		if (this->errSync)
			msgDescr << " 'ошибка синхронизации'";
		if (this->errDatacount)
			msgDescr << " 'ошибка в числе слов'";
		if (this->errManchester)
			msgDescr << " 'ошибка манчестера'";
		if (this->errParity)
			msgDescr << " 'ошибка контроля четности'";
		if (this->errWord)
			msgDescr << " 'ошибка в словах'";
		if (this->errRetry)
			msgDescr << " 'все попытки провалились'";
		if (this->errSystem)
			msgDescr << " 'системная ошибка'";
	}

	this->msg = msgDescr.str();
}
