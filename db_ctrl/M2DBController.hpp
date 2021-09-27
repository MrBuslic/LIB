#ifndef M2DBCONTROLLER_H
#define M2DBCONTROLLER_H

#include "CommonDBController.h"
//using bsoncxx::builder::basic::sub_document;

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
struct MsgFromM2DB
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
	MsgFromM2DB(qint64 _dt = 0, int _chan = 0,  int _addr_O = 0, int _addr_P = 0, const QByteArray& _data = QByteArray(), QString _words = "", QString _descr = "")
		: dt(_dt), num_MKO(_chan), addr_O(_addr_O), addr_P(_addr_P), data(_data), words(_words), descr(_descr)
	{}
	/// -- Поле ID
	QString _id;
	//char _id[12] = {};
	/// -- Метка времени;
	qint64 dt = 0;
	/// -- Адрес отправителя;
	int addr_O = 0;
	/// -- Адрес получателя;
	int addr_P = 0;
	/// -- Номер МКО;
	int num_MKO = 0;
	/// -- Слова данных в двоичном виде;
	QByteArray data;
	/// -- Слова данных в текстовом виде;
	QString words = "";
	/// -- Описание сообщения;
	QString descr = "";

	QString inc = "";

	//sub_document value = "";
	/// -- Бортовое время;
	unsigned short bv = 0;
	/// -- Время UTC;
	/// -- qint64 utc = 0;
};

Q_DECLARE_METATYPE(MsgFromM2DB);


/**
*!\class IKSADBCtrl
*	\brief -- Управление БД монитора.
*
*/
class M2DBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	M2DBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление сообщений в БД.
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
    virtual bool insertM2Data(std::vector<MsgFromM2DB>& msg_list) = 0;
};


#include "mongo_v3/MongoM2DBController_v3.h"
#endif // M2DBCONTROLLER_H
