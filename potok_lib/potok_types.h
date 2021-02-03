#ifndef __POTOK_TYPES__
#define __POTOK_TYPES__

/*
		Функции и объявления для настройки адаптера
*/

#define COMMAND_WORD( RT_Address, SubAddress, DataWordCount ) ( \
        ((0x1F & (RT_Address)) << 11) | ((0x1F & (SubAddress)) << 5) | (0x1F & (DataWordCount)) \
)
#define COMMAND_WORD_RULE( RT_Address, ModeCode ) ( \
        ((0x1F & (RT_Address)) << 11) | (0x1F & (ModeCode)) \
)


enum STARTSTOP {
	SQR    = 0x20,
	BUSY   = 0x08,
	SSF    = 0x04,
	MSGERR = 0x02
};

enum CONTROL {
	EOM		= 0x8000,
	RETRY   = 0x4000,
	STATSET = 0x2000,
        CONTR_ERROR   = 0x1000,
	NORESP  = 0x0800
};

enum RESPONSE {
	TERMINAL_FLAG                  = 0x001,
	BUS_CONTROL_ACCEPTANCE         = 0x002,
	SUBSYSTEM_FLAG                 = 0x004,
	TERM_BUSY                      = 0x008,
	BROADCAST_COMMAND_RESEIVED     = 0x010,
	TERM_SERVICE_REQUEST           = 0x100,
	INSTRUMENTATION                = 0x200,
	MESSAGE_ERROR                  = 0x400
};

typedef struct _BC_CONFIG{
				unsigned char   Reply;          //2 bits
				unsigned char   MainBus;        //1 bit
				unsigned char   AnswerTimeout;  //2 bit
				unsigned char   Reserve;
				unsigned short  MessageDelay;   //12 bit
				unsigned short  FrameDelay;     //16 bit
				unsigned char   ErrorStop;      //1 bit
				unsigned char   StatStop;       //4 bit
}BC_CONFIG, *PBC_CONFIG;

//Тип сообщения, обладающее общими для всех сообщений полями
typedef struct _MessageCommon {              //
				unsigned short      Format;         //Формат сообщения
				unsigned short      ControlWord;
				unsigned short      CommandWord;
				unsigned short      MessageData[8+32];  //Тело сообщения - массив слов произвольной длины
} MessageCommon, *PMessageCommon;

typedef struct _Message1 {
		unsigned short      Format;         //Формат сообщения
		unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      StatusResponse; //
} Message1, *PMessage1;

typedef struct _Message2 {
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
		unsigned short      CommandWord;    //
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      StatusResponse; //
} Message2, *PMessage2;

typedef struct _Message3 {             //Самое большое сообщение
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      SecondCommand;
		unsigned short      TStatusResponse;
        unsigned short      RStatusResponse; //
} Message3, *PMessage3;

typedef struct _Message4 {
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
        unsigned short      StatusResponse; //
} Message4, *PMessage4;

typedef struct _Message5 {
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
        unsigned short      StatusResponse; //
        unsigned short      Data;
} Message5, *PMessage5;

typedef struct _Message6 {
        unsigned short      Format;         //Формат сообщения
		unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
        unsigned short      Data;
        unsigned short      StatusResponse; //
} Message6, *PMessage6;

typedef struct _Message7 {
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];
} Message7, *PMessage7;

typedef struct _Message8 {
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
		unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      SecondCommand;
		unsigned short      TStatusResponse;
} Message8, *PMessage8;

typedef struct _Message9 {
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
} Message9, *PMessage9;

typedef struct _Message10 {
        unsigned short      Format;         //Формат сообщения
        unsigned short      ControlWord;    //
        unsigned short      CommandWord;    //
        unsigned short      Data;
} Message10, *PMessage10;

/*
				Функции и объявления для работы с оконечным устройством
*/
//Объявления, определяющие тип событий
//#define EV_RECEIVE      0x01
//#define EV_SEND         0x02
//#define EV_ERRROR       0x03
//#define EV_OVERFLOW     0x04

enum EV_FLAG {
	EV_SUCCESS		= 0x01,
	EV_BUS			= 0x02,
	EV_OVERWRITE	= 0x08
};

//Структура общая для всех событий, имеет максимальный размер.
typedef struct _EvCommon{
		char    Format;	//1..10
		char	Flags;	//OverWrite | Invalid | Bus | Success
		char    Subaddr;
		char    Size_Command;           //Число слов в массива Data
		unsigned short  Data[32];       //Массив принятых слов
} EvCommon, *PEvCommon;

typedef struct _RT_CONFIG{
	unsigned int    RuleCommandEnable;
	unsigned char    Fault;
	unsigned char    ReceiveParameters;
	unsigned short   AnswerBits;
} RT_CONFIG, *PRT_CONFIG;

enum CONFIG_FAULT_RT {
	RT_UPDATE						= 0x01,
	RT_OVERWRITE					= 0x02
};

enum CONFIG_RECEIVEPARAMETERS {
	IGNOREBROADCAST	= 0x01,
	FORBIDBUSA		= 0x02,
        FORBIDBUSB		= 0x04,
        FORBIDSRQRST            = 0x08
};

enum CONFIG_ANSWERBITS {
	ERROR_IN_MESSAGE		= 0x0400,
	TRANSMIT_ANSWER_WORD	= 0x0200,
	SERVICE_REQUEST			= 0x0100,
	BROADCAST_RECEIVED		= 0x0010,
	BUSY_BUS_AGENT			= 0x0008,
	FAULT_BUS_AGENT			= 0x0004,
	INTERFACE_RECEIVED		= 0x0002,
	FAULT_RT				= 0x0001
};

/*
		Функции и объявления для работы с монитором канала
*/

enum STATUS_MT {
	FIFO_FULL     = 0x01,
	CNT_OVF       = 0x02
};

#endif
