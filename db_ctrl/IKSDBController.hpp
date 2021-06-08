#ifndef IKSDBCONTROLLER_H
#define IKSDBCONTROLLER_H

#include "CommonDBController.h"

//enum IKS_MSG_TYPE
//{
//	NO_TYPE = 0,
//	FULL_ADR = 1,
//	NO_ADR = 2,
//	WAVE = 3
//};

/// -- Структура сообщений для БД.
struct MsgFromIKSDB
{
	/**
	*	\brief -- Конструктор;
	*	\param _dt -- метка времени;
	*	\param _ip_recipient_P -- IP/порт получателя;
	*	\param _ip_sender_O -- IP/порт отправителя;
	*	\param _data -- слова данных в двоичном виде;
	*	\param _words -- слова данных в текстовом виде;
	*/
	MsgFromIKSDB(qint64 _dt = 0, QString _ip_recipient_P = "", QString _ip_sender_O = "", QString _data ="")
		: dt(_dt), ip_recipient_P(_ip_recipient_P), ip_sender_O(_ip_sender_O), data(_data)
	{}
	/// -- Метка времени;
	qint64 dt = 0;
	/// -- IP/порт получателя;
	QString ip_recipient_P;
	/// -- IP/порт отправителя;
	QString ip_sender_O;
	/*/// -- Слова данных в двоичном виде;
	QByteArray data;*/
	/// -- Слова данных в текстовом виде;
	QString data = "";
	/// -- Бортовое время;
	unsigned short bv = 0;
	/// -- Время UTC;
	/// -- qint64 utc = 0;
};

Q_DECLARE_METATYPE(MsgFromIKSDB);


/**
*!\class IKSDBCtrl
*	\brief -- Управление БД монитора.
*
*/
class IKSDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	IKSDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление сообщений в БД.
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
	virtual bool insertIKSData(MsgFromIKSDB _msg, qint64 dt = 0) = 0;
};


#include "mongo_v3/MongoIKSDBController_v3.h"
#endif // IKSDBCONTROLLER_H
