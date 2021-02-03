#ifndef __POTOK_FN_LIB__
#define __POTOK_FN_LIB__

#include "potok_types.h"
#include "potok_types2.h"
/*
		Функции и объявления для настройки адаптера
*/

#ifdef __cplusplus
extern "C" {
#endif

unsigned int Config_GetDeviceName   (unsigned int Number, char* Name);
unsigned char Config_GetChannelQuantity(char* Name);
unsigned int Config_SetTermResistor (char* Name, unsigned char Channel, unsigned char Bus, unsigned char State);
unsigned char Config_GetTermResistor (char* Name, unsigned char Channel, unsigned char Bus);
unsigned int _Config_AddDevice(char* Name, int port);
unsigned int Config_GetDriverVersion (char* Name, char* Version);

unsigned int WaitSomething ( unsigned int id, unsigned int TimeOut_sec, unsigned int TimeOut_usec );

//		Функции и объявления для работы с контроллером шины

unsigned int BC_OpenChannel(const char* Name, char Channel, unsigned int* lpId);
unsigned int BC_CloseChannel(unsigned int Id);
//unsigned int BC_AddMessage(unsigned int Id, char Frame, PMessageCommon pMessage);
//unsigned int BC_GetMessage(unsigned int Id, char Frame, PMessageCommon pMessage, unsigned short Number);
unsigned int BC_AddMessage(unsigned int Id, char Frame, PotokMessageBase* pMessage);
unsigned int BC_GetMessage(unsigned int Id, char Frame, PotokMessageBase* pMessage, unsigned short Number);

unsigned int BC_Start(unsigned int Id, char Frame);
unsigned int BC_Configure(unsigned int Id, PBC_CONFIG pConfig);


/*
				Функции и объявления для работы с оконечным устройством
*/

unsigned int RT_OpenChannel(const char* Name, char Channel, unsigned int* lpId);
unsigned int RT_CloseChannel(unsigned int Id);
unsigned int RT_SetMessage (unsigned int Id, char SubAddr, unsigned short DataSize, unsigned short* Data);
unsigned int RT_GetEvent (unsigned int Id, PEvCommon pEvCommon);
unsigned int RT_Start(unsigned int Id, unsigned char Address);
unsigned int RT_Stop(unsigned int Id);
unsigned int RT_SetRequest(unsigned int Id, unsigned short Vector, unsigned char NoSRQ);
unsigned int RT_SetESCW(unsigned int Id, unsigned short ESCW);
unsigned int RT_SetConfig(unsigned int Id, PRT_CONFIG pConfig);
unsigned int RT_GetConfig(unsigned int Id, PRT_CONFIG pConfig);
unsigned int RT_IOBonding(unsigned int Id, unsigned int SubAddress);

/*
		Функции и объявления для работы с монитором канала
*/

unsigned int MT_Open(const char* Name, char ChannelNumber, unsigned int* lpId);
unsigned int MT_Close(unsigned int Id);
unsigned int MT_Start(unsigned int Id);
//pInBuffer - количество считанных байт
unsigned int MT_Get(unsigned int Id, unsigned int* Buffer, unsigned short BufferSize, unsigned short* pInBuffer, unsigned int* StateFlags);
unsigned int MT_Stop(unsigned int Id);

unsigned int MT_AllStart(unsigned int Id1, unsigned int Id2, unsigned int Id3);
unsigned int MT_AllStop(unsigned int Id1, unsigned int Id2, unsigned int Id3);

#ifdef __cplusplus
}
#endif

#endif
