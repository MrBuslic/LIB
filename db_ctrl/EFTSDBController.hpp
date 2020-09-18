#ifndef EFTSDBCONTROLLER_H
#define EFTSDBCONTROLLER_H

#include "CommonDBController.h"

enum EFTS_MSG_TYPE
{
	NO_TYPE = 0,
	FULL_ADR = 1,
	NO_ADR = 2,
	WAVE = 3
};

/// -- Структура сообщений для БД.
struct MsgFromEFTSDB
{
	/**
	*	\brief -- Конструктор;
	*	\param _dt -- метка времени;
	*	\param _chan -- тракт;
	*	\param _sender_O -- Отправитель;
	*	\param _recipient_P -- Получатель;
	*	\param _rns - РНС;
	*	\param _kvit_rns - квитанция на РНС;
	*	\param _virtual_chnl - виртуальный канал;
	*	\param _arr_msg- сообщение;
	*	\param _words -- слова данных в текстовом виде/текст;
	*	\param _bv -- бортовое время.
	*/
	MsgFromEFTSDB(qint64 _dt = 0, bool _chan = 0, QByteArray _sender_O = "", QByteArray _recipient_P = "", int _rns = 0, int _kvit_rns = 0, int _virtual_chnl = 0, QString _arr_msg = "", const QByteArray& _data = QByteArray(), QString _words = "")
		: dt(_dt), num_Tract(_chan), sender_O(_sender_O), recipient_P(_recipient_P), RNS(_rns), kvit_rns(_kvit_rns), virtual_chnl (_virtual_chnl), arr_msg (_arr_msg), data(_data), words(_words)
	{}
	/// -- Метка времени;
	qint64 dt = 0;
	/// -- Флаг тракта;
	bool num_Tract = 0;

	QByteArray header_1;
	QByteArray header_2;
	QByteArray checksum;

	int msg_type = NO_TYPE;
	/// -- Имя отправителя;
	QByteArray sender_O;
	/// -- Имя получателя;
	QByteArray recipient_P;
	/// -- РНС
    int RNS = 0;
	/// -- Квитанция на РНС
	int kvit_rns = 0;
	/// -- Виртуальный канал 
	int virtual_chnl = 0;
	/// -- Сообщение (масиив)
	QString arr_msg= "";
	/// -- Слова данных в двоичном виде;
	QByteArray data;
	/// -- Слова данных в текстовом виде/текст;
	QString words = "";
	/// -- Бортовое время;
	unsigned short bv = 0;
	/// -- Время UTC;
	/// -- qint64 utc = 0;
	bool long_pack = false;

	static QString adr_name(QByteArray &a)
	{
		QString adr_n;
		if (a.size() == 2)
		{
			if (a.left(1) == QByteArray::fromHex("F5"))
			{
							
				adr_n = "ПАС МТ " + a.right(1).toHex().toUpper();
				//adr_n.push_back(QString("%1").arg((a.right(1)).toHex()));
			}
			if (a.left(1) == QByteArray::fromHex("F7"))
				adr_n = "КА " + a.right(1).toHex().toUpper();
				
			if (a == QByteArray::fromHex("1F30"))
				adr_n = "Всем ПАС МТ";
					
			if (a == QByteArray::fromHex("1F40"))
				adr_n = "Всем ПАС МТ с КСПС";
					
		}
		
		else if (a.isEmpty())
		{
			adr_n = "—";
		}
		else
		{
			adr_n = a.toHex().toUpper();
		}
		return adr_n;
		
	}
	QByteArray kss_arr()
	{
		return recipient_P + sender_O + header_2 + data;
	}
	QByteArray ksp_arr()
	{
		return header_1 + kss_arr();
	}
	QByteArray full_arr()
	{
		return ksp_arr() + checksum;
	}
};

Q_DECLARE_METATYPE(MsgFromEFTSDB);


/**
*!\class EFTSDBCtrl
*	\brief -- Управление БД монитора.
*
*/
class EFTSDBController : public CommonDBController
{
public:
	/**
	*	\brief -- Конструктор;
	*	\param _read_delay -- период опроса.
	*/
	EFTSDBController(int _read_delay) : CommonDBController(_read_delay) {}
	/**
	*	\brief -- Добавление сообщений в БД.
	*	\param msg_list -- сообщения;
	*	\return -- флаг успешности добавления.
	*/
	virtual bool insertEFTSData(const std::vector<MsgFromEFTSDB>& msg_list) = 0;
};


#include "mongo_v3/MongoEFTSDBController_v3.h"
#endif // EFTSDBCONTROLLER_H
