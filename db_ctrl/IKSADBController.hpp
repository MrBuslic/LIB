#ifndef IKSADBCONTROLLER_H
#define IKSADBCONTROLLER_H

#include "CommonDBController.h"

//
///// -- Структура тела сообщения МКО.
//typedef union _BODY_MSG{
//	/// -- Командное слово целиком;
//	unsigned short cw;				 
//	struct{
//	/// -- Число сл.данных / команда;
//	unsigned short count : 5,    
//	/// -- Подадрес;
//	subAdr : 5,   
//	/// -- Направление передачи(1-чт.ОУ);
//	tr : 1,       
//	/// -- Адрес.
//	adr : 5;
//	};  
//} BODY_MSG;

/// -- Структура сообщений для БД.
struct MsgFromIKSADB
{
	/**
	*	\brief -- Конструктор;
	*	\param _dt -- метка времени;
	*	\param _chan -- номер МКО;
	*	\param _addr_O -- адрес абонента/отправителя;
	*	\param _addr_P -- адрес абонента/получателя;
	*	\param _words -- слова данных в текстовом виде;
	*	\param _bv -- бортовое время.
	*/
	MsgFromIKSADB(qint64 _dt = 0, int _chan = 0,  int _addr_O = 0, int _addr_P = 0, const std::vector<unsigned short>& _data = std::vector<unsigned short>(), QString _words = "" )
		: dt(_dt), num_MKO(_chan), addr_O(_addr_O), addr_P(_addr_P), data(_data), words(_words)
	{}
	/// -- Метка времени;
	qint64 dt = 0;
	/// -- Адрес отправителя;
	int addr_O = 0;
	/// -- Адрес получателя;
	int addr_P = 0;
	/// -- Номер МКО;
	int num_MKO = 0;
	/// -- Слова данных в двоичном виде;
	std::vector<unsigned short> data;
	/// -- Слова данных в текстовом виде;
	QString words = "";
	/// -- Бортовое время;
	unsigned short bv = 0;
	/// -- Время UTC;
	/// -- qint64 utc = 0;
	
};

Q_DECLARE_METATYPE(MsgFromIKSADB);


/**
*!\class IKSADBCtrl
*	\brief -- Управление БД монитора.
*
*/
class IKSADBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	IKSADBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление сообщений в БД.
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
	virtual bool insertIKSAData(const std::vector<MsgFromIKSADB>& msg_list) = 0;
};


#include "mongo_v3/MongoIKSADBController_v3.h"
#endif // IKSADBCONTROLLER_H