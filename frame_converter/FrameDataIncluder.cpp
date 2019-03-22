#pragma warning (push, 0)
#include "FrameDataIncluder.h"
#include <bitset>
#include <QCoreApplication>
#include <QTime>
#include <QFileInfo>
#include <QDir>
#pragma warning (pop)



//pi15_str_indent - для режима ПИ15 количество строк до начала информации. По умолчанию 1;
//В ПИ15 информация СЧБК лежит столбцом из 32 байт окруженных нулями
void FrameDataIncluder::includeSCHBK(BYTE* frame_data, BYTE* SCHBK, int len, int pi15_str_indent) const 
{
	int bytes_in_str = params[1] + params[26];
	
	if(mode == "ПИ15")
	{
		int j = 0;

		for(int i = params[20] - 1, end = params[21]; i < end; ++i)//заполняем нулями всю полочу СЧБК
			frame_data[i * bytes_in_str + params[22] - 1] = 0;
			
		int start_str = params[20] - 1 + pi15_str_indent; //делаем отступ нулевой информацией
		int stop_str = ((start_str + len) > params[21]) ? params[21] : start_str + len;
		int ind_in_str = params[22] - 1;
		for(int i = start_str; i < stop_str; ++i)
		{
			if(len <= j)
				j = 0;

			frame_data[i * bytes_in_str + ind_in_str] = SCHBK[j++];
		}
	}
	else
	{
		int j = 0;
		int cur_ind = (params[20] - 1) * bytes_in_str + (params[22]+params[26]) - 1;
		for(int i = 0; i < params[23]; ++i)
		{
			if(len <= j)
				j = 0;

			frame_data[cur_ind++] = SCHBK[j++];
		}
	}
}

void FrameDataIncluder::clearSCHBK(BYTE* frame_data, int pi15_str_indent) const 
{
	int bytes_in_str = params[1] + params[26];

	if(mode == "ПИ15")
	{
		int j = 0;

		for(int i = params[20] - 1, end = params[21]; i < end; ++i)//заполняем нулями всю полочу СЧБК
			frame_data[i * bytes_in_str + params[22] - 1] = 0;

	}
	else
	{
		int j = 0;
		int cur_ind = (params[20] - 1) * bytes_in_str + (params[22]+params[26]) - 1;
		for(int i = 0; i < params[23]; ++i)
		{
			frame_data[cur_ind++] = 0;
		}
	}
}

void FrameDataIncluder::includeSCHBI(BYTE* frame_data, BYTE* SCHBI, int len) const
{
	int bytes_in_str = params[1] + params[26], j = 0;
	int cur_ind = (params[17] - 1) * bytes_in_str + (params[18]+params[26]) - 1; 
	for(int i = 0; i < params[19]; ++i)
	{
		if(len <= j)
			j = 0;

		frame_data[cur_ind++] = SCHBI[j++];
	}
}

void FrameDataIncluder::includeKVIT(BYTE* frame_data, int kvit_num, int line_num) const
{

	int bytes_in_str = params[1] + params[26];
	int par_num = ((kvit_num == DA_KPI) || (kvit_num == NET_KPI)) ? 13 : 12;
	BYTE kvit = ((kvit_num == NET_SCHZK) || (kvit_num == NET_KPI)) ? 0x0f : 0xf0;
		
	frame_data[(line_num - 1)* bytes_in_str + (params[par_num]-1+params[26])] = kvit;
}

void FrameDataIncluder::clearKVIT(BYTE* frame_data, int line_num) const
{

	int bytes_in_str = params[1] + params[26];
	frame_data[(line_num - 1)* bytes_in_str + (params[12]-1+params[26])] = 0;
	frame_data[(line_num - 1)* bytes_in_str + (params[13]-1+params[26])] = 0;
}

void FrameDataIncluder::includeCBK(BYTE* frame_data, BYTE* CBK, int cbk_count)
{
	int bytes_in_str = params[1] + params[26];
	int i = 0;
	if((mode == "ПИ8") || (mode == "ПИ8_БРТК"))
	{
		unsigned int CHBNT = 0, cbk_msg_count = 0, cur_buf_mbk04 = 0, mbk04_msg_count = 0;
		bool stop_cycles = false, is_null = false;
				
		for(int j = params[6] - 1, end_j = params[6] + params[7] - 1; (j < end_j); ++j)
		{
			int start = params[8] - 1 + params[26];
			int ind = (j * (bytes_in_str)) + start;

			for(int k = ind, end_k = ind + 64; k < end_k; ++k)
			{
				frame_data[k] = CBK[i];
				if(++i >= cbk_count)
					i = 0;
			}
		}
	}
}
void FrameDataIncluder::includeSP(BYTE* frame_data, BYTE* SP, int len) const
{
	int bytes_in_str = params[1] + params[26] , k = 0;
	int must_miss = (mode == "ПИ15") ? 800 : 1;//для ПИ15 минус 800 строк
	for(int i = params[2] - 1; i < params[2] + params[3] - must_miss; ++i)
		for(int j = (params[4]+params[26]) - 1; j < (params[4]+params[26]) + params[5] - 1; ++j)
		{
			if(len <= k)
				k = 0;
		
			frame_data[i * bytes_in_str + j] = SP[k++];
		}
}
