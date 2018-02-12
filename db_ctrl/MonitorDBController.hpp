#ifndef MONITORDBCONTROLLER_H
#define MONITORDBCONTROLLER_H

#include <OMNI_monitor.h>
#include "CommonDBController.hpp"


//структура командного слова сообщения МКО
//
typedef union _COM_WORD{
	unsigned short cw;				 // командное слово целиком
	struct{
		unsigned short count : 5,    // число сл.данных / команда
	subAdr : 5,   // подадрес
		 tr : 1,       // направление передачи(1-чт.ОУ)
		  adr : 5;
	};  // адрес
} CW_MKO;

struct MsgFromMonitorDB
{
	MsgFromMonitorDB(qint64 _dt = 0, int _addr = 0, int _saddr = 0, int _chan = 0,
	int _nWords = 0, int _cwd = 0, bool _receive = true,
	int _swd = 0, bool _reserveBus = false,
	const std::vector<unsigned short>& _data = std::vector<unsigned short>(), QString _words = "", unsigned short _bv = 0, qint64 _utc = 0)
		: dt(_dt), addr(_addr), saddr(_saddr), chan(_chan),
		nWords(_nWords), cwd(_cwd), receive(_receive),
		swd(_swd), reserveBus(_reserveBus), data(_data), words(_words), bv(_bv), utc(_utc)
	{}
	qint64 dt = 0;
	int addr = 0;
	int saddr = 0;
	int chan = 0;
	int nWords = 0;
	int cwd = 0;
	bool receive = true;
	int swd = 0;
	bool reserveBus = false;
	std::vector<unsigned short> data;
	QString words = "";
	unsigned short bv = 0;
	qint64 utc = 0;
};

Q_DECLARE_METATYPE(MsgFromMonitorDB);


/**
*!\class MonitorDBCtrl
*	\brief Управление БД монитора
*
*/
class MonitorDBController : public CommonDBController<MsgFromMonitorDB>
{
public:
	MonitorDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief Добавление сообщений в БД
	*	\param msg_list - сообщения
	*	\return Флаг успешности добавления
	*/
	virtual bool insertMKOData(const SEQ_Handler::MSGLIST& msg_list) = 0;
};

#include "mongo/MongoMonitorDBController.h"
#endif // MONITORDBCONTROLLER_H