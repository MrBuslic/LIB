#pragma once
#include <cstdint>

namespace potokmon
{
	static const int CW_SUBADDRESS          = 0x03E0;              // Подадрес
	static const int CW_TR                  = 0x0400;              // Прием\отсылка
	static const int CW_RT_ADDRESS			= 0xF800;         // Адрес ОУ
	static const int CW_SYNC                =  0x4000;         // Синхроимпульс
	static const int CW_BUS                 =  0x8000;         // Шина
	static const int CW_CMD_CODE            =  0x0010;         // Код комманды формата 0001ХХХХ
	static const int CW_DATA_WORD_COUNT     =  0x001F;         // Кол-во СД
	static const int CW_PARITET             =  0x2000;         // Паритет

	static const int RT_BUSY                = 0x8;

	/*static const int MSGS_NO_K              = 5;
	static const int MSGS_FRMT_K            = 2;
	static const int MSGS_TIME_K            = 3;
	static const int MSGS_DATA_K            = 2;
	static const int MSGS_DELTA_COUNT = (MSGS_NO_K + MSGS_FRMT_K + MSGS_TIME_K + MSGS_DATA_K);

	static const int MSGCONTENT_NO_K         = 5;
	static const int MSGCONTENT_TIME_K       = 3;
	static const int MSGCONTENT_TYPE_K       = 3;
	static const int MSGCONTENT_VALUE_K      = 5;
	static const int MSGCONTENT_DELTA_COUNT = (MSGCONTENT_NO_K + MSGCONTENT_TIME_K + MSGCONTENT_TYPE_K + MSGCONTENT_VALUE_K);

	static const int WORDS_NO_K              = 5;
	static const int WORDS_TYPE_K            = 2;
	static const int WORDS_VALUE_K           = 3;
	static const int WORDS_DELTA_COUNT = (WORDS_NO_K + WORDS_TYPE_K + WORDS_VALUE_K);*/
//-----------------------------------------------------------------
uint8_t GetFormat(uint16_t CW1, uint16_t CW2)
{
	int k1, k2;

	if (((CW1&CW_SUBADDRESS) == CW_SUBADDRESS) || ((CW1&CW_SUBADDRESS) == 0x0000)) {
		// 10 or 9
		if ((CW1&CW_RT_ADDRESS) == CW_RT_ADDRESS) {
			if (CW1&CW_CMD_CODE)
				return 10;
			else
				return 9;
		}
		else {
			// 4, 5 or 6
			if (CW1 & 0x0010) {
				if (CW1&CW_TR)
					return 5;
				else
					return 6;
			}
			else
				return 4;
		}
	}
	else {
		// 8 or 3
		if (((CW1&CW_RT_ADDRESS) == CW_RT_ADDRESS) && ((CW2 >> 16)&CW_SYNC)) {
			return 8;
		}
		else {
			if ((CW2 >> 16)&CW_SYNC) {
				k1 = (CW1 >> 10) & 0x01;    //receive
				k2 = (CW2 >> 10) & 0x01;    //send
				if ((((CW1 >> 11) & 0x1F) != ((CW2 >> 11) & 0x1F)) && (!k1) && (k2) && ((CW1 & 0x1FF) == (CW2 & 0x1FF)))
					return 3;
			}
		}
		// 7
		if ((CW1&CW_RT_ADDRESS) == CW_RT_ADDRESS) {
			return 7;
		}
		else {
			// 1 or 2
			if (CW1&CW_TR)
				return 2;
			else
				return 1;
		}
	}
}


uint32_t GetWantedSize(uint16_t CW1, uint16_t CW2, ushort format, uint current)
{
	uint want_size = (CW1 & 0xffff) & CW_DATA_WORD_COUNT;
	if (want_size == 0)
		want_size = 0x20;
	switch (format) {
	case 1:
	case 2:
	case 11:
	case 21: want_size += 2;
		break;
	case 3:
	case 31: want_size = (CW2 & 0xffff) & CW_DATA_WORD_COUNT;
		if (want_size == 0)
			want_size = 0x20;
		want_size += 4;
		break;
	case 4:
	case 41:
	case 10:
	case 101: want_size = 2;
		break;
	case 5:
	case 6:
	case 51:
	case 61: want_size = 3;
		break;
	case 7:
	case 71: want_size += 1;
		break;
	case 8:
	case 81: want_size = (CW2 & 0xffff) & CW_DATA_WORD_COUNT;
		if (want_size == 0)
			want_size = 0x20;
		want_size += 3;
		break;
	case 9:
	case 91: want_size = 1;
		break;
	default: want_size = current;
		break;
	}
	return want_size;
}

}


