#ifndef __POTOK_TYPES2__
#define __POTOK_TYPES2__

//Тип сообщения, обладающее общими для всех сообщений полями
typedef struct _PotokMessageBase {              //
				unsigned short      Format;         //Формат сообщения
				unsigned short      ControlWord;
				unsigned short      CommandWord;
} PotokMessageBase, *PPotokMessageBase;

typedef struct _PotokMessage1 : _PotokMessageBase {
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      StatusResponse; //
} PotokMessage1, *PPotokMessage1;

typedef struct _PotokMessage2  : _PotokMessageBase {
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      StatusResponse; //
} PotokMessage2, *PPotokMessage2;

typedef struct _PotokMessage3  : _PotokMessageBase {             //Самое большое сообщение
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      SecondCommand;
		unsigned short      TStatusResponse;
        unsigned short      RStatusResponse; //
} PotokMessage3, *PPotokMessage3;

typedef struct _PotokMessage4  : _PotokMessageBase {
        unsigned short      StatusResponse; //
} PotokMessage4, *PPotokMessage4;

typedef struct _PotokMessage5  : _PotokMessageBase {
        unsigned short      StatusResponse; //
        unsigned short      Data;
} PotokMessage5, *PPotokMessage5;

typedef struct _PotokMessage6  : _PotokMessageBase {
        unsigned short      Data;
        unsigned short      StatusResponse; //
} PotokMessage6, *PPotokMessage6;

typedef struct _PotokMessage7  : _PotokMessageBase {
        unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];
} PotokMessage7, *PPotokMessage7;

typedef struct _PotokMessage8  : _PotokMessageBase {
		unsigned short      Size;           //Число слов данных в сообщении
        unsigned short      Data[32];       //до 32х слов данных
        unsigned short      SecondCommand;
		unsigned short      TStatusResponse;
} PotokMessage8, *PPotokMessage8;

typedef struct _PotokMessage9 : _PotokMessageBase {
} PotokMessage9, *PPotokMessage9;

typedef struct _PotokMessage10  : _PotokMessageBase{
        unsigned short      Data;
} PotokMessage10, *PPotokMessage10;

static const int PotokMessageSizes[] = {
	0,
	sizeof(_Message1),
	sizeof(_Message2),
	sizeof(_Message3),
	sizeof(_Message4),
	sizeof(_Message5),
	sizeof(_Message6),
	sizeof(_Message7),
	sizeof(_Message8),
	sizeof(_Message9),
	sizeof(_Message10)
};

static const int INVALID_POTOK_MSGTYPE = 11;

#ifdef __cplusplus
static_assert(sizeof(_PotokMessage1) == sizeof(_Message1), "wrong size of _PotokMessage1!");
static_assert(sizeof(_PotokMessage2) == sizeof(_Message2), "wrong size of _PotokMessage2!");
static_assert(sizeof(_PotokMessage3) == sizeof(_Message3), "wrong size of _PotokMessage3!");
static_assert(sizeof(_PotokMessage4) == sizeof(_Message4), "wrong size of _PotokMessage4!");
static_assert(sizeof(_PotokMessage5) == sizeof(_Message5), "wrong size of _PotokMessage5!");
static_assert(sizeof(_PotokMessage6) == sizeof(_Message6), "wrong size of _PotokMessage6!");
static_assert(sizeof(_PotokMessage7) == sizeof(_Message7), "wrong size of _PotokMessage7!");
static_assert(sizeof(_PotokMessage8) == sizeof(_Message8), "wrong size of _PotokMessage8!");
static_assert(sizeof(_PotokMessage9) == sizeof(_Message9), "wrong size of _PotokMessage9!");
static_assert(sizeof(_PotokMessage10) == sizeof(_Message10), "wrong size of _PotokMessage10!");
#endif

#endif
