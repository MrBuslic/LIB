#ifndef OKSDBCONTROLLER_H
#define OKSDBCONTROLLER_H

#include "CommonDBController.h"


///// -- Структура командного слова сообщения МКО;
//typedef union _COM_WORD{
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
//} CW_MKO;



/// -- Структура значения ОКов;
struct okState
{
	okState(QString _value = "", QString _descr = "") : value(_value), descr(_descr)
	{}
	/// -- Значение;
	QString value;
	/// -- Описание.
	QString descr;
};

///  -- Структура формулы в ОКах;
struct okFormula
{
	okFormula(bool _available = false, QString _form = "", QString _ci = "", QString _cc = "", QString _ogran_poluch_min = "", QString _ogran_poluch_max = "",
		QString _ogran_res_min = "", QString _ogran_res_max = "", QList<okState> _const_poluch_list = QList<okState>(), QList<okState> _const_res_list = QList<okState>()) :
		available(_available), form(_form), ci(_ci), cc(_cc), ogran_poluch_min(_ogran_poluch_min), ogran_poluch_max(_ogran_poluch_max),
		ogran_res_min(_ogran_res_min), ogran_res_max(_ogran_res_max), const_poluch_list(_const_poluch_list), const_res_list(_const_res_list)
	{}
	/// -- Наличие формулы;
	bool available = false;
	/// -- Формула;
	QString form = "";
	/// -- Система единиц (°С);
	QString ci = "";
	/// -- Система счисления (десятичная);
	QString cc = "";
	/// -- Ограничение полученного значения снизу;
	QString ogran_poluch_min = "";
	/// -- Ограничение полученного значения сверху;
	QString ogran_poluch_max = "";
	/// -- Ограничение результата снизу;
	QString ogran_res_min = "";
	/// -- Ограничение результата сверху;
	QString ogran_res_max = "";
	/// -- Константа полученного значения;
	QList<okState> const_poluch_list = QList<okState>();
	/// -- Константа полученного результата.
	QList<okState> const_res_list = QList<okState>();
};

/// -- Структура сообщений для БД МКО;
struct MsgFromOKSDB
{
	///**
	//*	\brief -- Конструктор;
	//*	\param _dt -- метка времени;
	//*	\param _addr -- адрес абонента;
	//*	\param _saddr -- подадрес абонента;
	//*	\param _mkoWord -- номер слова на МКО;
	//*	\param _bitStart -- номер первого бита;
	//*	\param _bitCount -- число бит;
	//*	\param _cbkMsg -- номер сообщения ЦБК;
	//*	\param _swd -- ответное слово;
	//*	\param _reserveBus -- основная/резервная линия;
	//*	\param _data -- слова данных в двоичном виде;
	//*	\param _words -- слова данных в текстовом виде;
	//*	\param _bv -- бортовое время.
	//*	\param _utc -- вреям UTC;
	//*/
	//MsgFromOKSDB(qint64 _dt = 0, int _addr = 0, int _saddr = 0, int _chan = 0,
	//int _nWords = 0, int _cwd = 0, bool _receive = true,
	//int _swd = 0, bool _reserveBus = false,
	//const std::vector<unsigned short>& _data = std::vector<unsigned short>(), QString _words = "", unsigned short _bv = 0, qint64 _utc = 0, int _bv_dev = 0)
	//	: dt(_dt), addr(_addr), saddr(_saddr), chan(_chan),
	//	nWords(_nWords), cwd(_cwd), receive(_receive),
	//	swd(_swd), reserveBus(_reserveBus), data(_data), words(_words), bv(_bv), utc(_utc), bv_dev(_bv_dev)
	//{}
	/// -- ИД;
	int id = 0;
	/// -- Имя;
	QString name = "";
	/// -- Описание;
	QString descr = "";
	/// -- Устройство;
	QString device = "";
	/// -- Адрес абонента;
	int addr = 0;
	/// -- Подадрес абонента;
	int saddr = 0;
	/// -- Номер слова на МКО
	int mkoWord = 0;
	/// -- Номер первого бита;
	int bitStart = 0;
	/// -- Число бит;
	int bitCount = 0;
	/// -- Номер сообщения МД ЦБК;
	int cbkMsg = 0;
	/// -- Номер слова в МД ЦБК;
	int cbkWord = 0;
	/// -- Формула;
	okFormula formula;

};


Q_DECLARE_METATYPE(MsgFromOKSDB);


/**
*!\class MonitorDBCtrl
*	\brief -- Управление БД монитора.
*
*/
class OKSDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	OKSDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление сообщений в БД.
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
	virtual bool insertOKList(const std::vector<MsgFromOKSDB>& msg_list) = 0;
	virtual bool insertOK(const MsgFromOKSDB& msg) = 0;
	virtual std::vector<MsgFromOKSDB> getOKSforSaddr(int addr, int saddr, int sd_num) = 0;
};


#include "mongo_v3/MongoOKSDBController_v3.h"
#endif // OKSDBCONTROLLER_H