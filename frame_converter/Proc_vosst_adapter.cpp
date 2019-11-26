#include "Proc_vosst_adapter.h"
#define _FORM_IK15
#define _PKOOI_O1

#include "fm_o1_dll/fpo/SD.h"

	/*@
		подсчёт контрольной суммы массива
		Примечание. Спецификация алгоритма:
		Name  : "CRC 32"   (имя алгоритма)
		Width : 32         (ширина полинома в битах)
		Poly  : 0x04C11DB7 (полином; обращённый полином = 0xEDB88320)
		Init  : 0xFFFFFFFF (исходное содержимое регистра)
		RefIn : True       (байт обрабатывается начиная с правого бита)
		RefOut: True       (регистр обращается перед передачей на стадию XorOut)
		XorOut: FFFFFFFF   (значение, комбинируемое с конечным содержимым регистра)
		Check : 0xCBF43926 (контрольная сумма для строки "123456789")
	*/

	//Типовые блоки для алгоритма расчета КС
	#define _CRC_	crc = table[(crc^data) & 0xff] ^ (crc >> 8);
		
	#define _CRC1_	\
		data=*(char *)buf;  \
		_CRC_       \
		buf+=1;
		
	#define _CRC4_	                 \
		data=*(unsigned *)buf; _CRC_  \
		data>>=8;              _CRC_  \
		data>>=8;              _CRC_  \
		data>>=8;              _CRC_  \
		buf+=4;                       \

	//Процедура для табличного расчета контрольной суммы
	static unsigned _crc32(	unsigned crc,      /*исходное значение контрольной суммы*/
							unsigned long polynome,	//Полином контрольной суммы
							const void *vbuf,  /*адрес массива*/
							unsigned size );    /*размер массива в байтах*/


		/*Далее идут процедуры восстановления необработанной информации из исходного кадра*/


// FIXME: ASTRAPORT
#undef min
#undef max

#include "socket_rpc.h"



#ifndef max
#define max(a,b)    (((a) > (b))? (a): (b))
#endif

#ifndef min
#define min(a,b)    (((a) < (b))? (a): (b))
#endif


int Bit_to_Str(int size, unsigned char *StrBit, unsigned char *Str)
{
	int i, j;
	QString tmp_str;
	//memset(Str, 0, size / 8);
	std::fill(Str, Str + size / 8, 0);
	for (i = 0; i < size / 8; i++)
	{
		tmp_str = "";
		for (j = 0; j < 8; j++)
		{
			Str[i] = Str[i] | ((StrBit[j + i * 8] & 0x01) << (8 - j - 1));
			if (i < 20)
				tmp_str += QString(" %1").arg(StrBit[8*i+j], 2, 16, QChar('0'));
		}
		if (i < 20)
			tmp_str = QString("    %1  ").arg(Str[i], 2, 16, QChar('0')) + tmp_str;
	}
	return i;
}

int unsigned CRC32(int unsigned magic, unsigned char *STR, int L)
{ 
	int i, j;
	const int short unsigned magicSize = 4;
	int unsigned reg = 0;
	char unsigned data = 0;
	int unsigned msb,msbDat;
	const int unsigned mask8 = (unsigned int)1 << 7, mask32 = (unsigned int) 1 << (magicSize * 8 - 1);

	//Initialize register with 1s
	reg =~ reg;

	//Start CRC32 calculation
	for(i = 0; i < L; ++i)
	{
		data = STR[i]; //Get next data byte
		for(j = 0; j < 8; ++j) //Calculate CRC
		{
			msb = reg&mask32;
			reg <<= 1;
			msbDat = data&mask8;

			if(msbDat != 0) 
				reg |= 1;

			data <<= 1;

			if(msb != 0)
				reg ^= magic;
		}
	}
	//Return CRC32 value
	return(reg);
}


int unsigned CRC32(int unsigned polynome, const QVector<quint8>& byte_array)
{
	//Выделяем память под массив байт
	int length = byte_array.size();
	unsigned char* pt_byte_array = (unsigned char*)malloc(length);
	//Копируем массив байт
	for (int i = 0; i < length; ++i)
		pt_byte_array[i] = (unsigned char)(byte_array[i]);
	//Возвращаем контрольную сумму
	return CRC32(polynome, pt_byte_array, length);
};


void Read_KS(int s_up, unsigned char *Str_up, unsigned int *KS)
{
	int i1, j1;

	*KS = 0;

	for (j1 = 0; j1 < 4; ++j1)
		for (i1 = 0; i1 < 8; ++i1)
			*KS |= Str_up[s_up + j1 * 10 + i1] << (j1 * 8 + 7 - i1);

}

/*Конец блока проедур восстановления необработанной информации из исходного кадра*/



//Процедура для табличного расчета контрольной суммы
unsigned _crc32(	unsigned crc,      /*исходное значение контрольной суммы*/
						unsigned long polynome,	//Полином контрольной суммы
						const void *vbuf,  /*адрес массива*/
						unsigned size )    /*размер массива в байтах*/
{
	//Создаем таблицу для расчета контрольной суммы
	unsigned long crc_table[256];
	unsigned long temp;

	//Зеркалим полином
	unsigned long polynome_temp = 0;
	for (int i = 0; i < 4; ++i)
		for (int j = 0; j < 8; ++j)
		{
			unsigned long mask = 1 << (8 * i + j);
			if ((polynome & mask) != 0)
			{
				polynome_temp |= 1 << (31 - (8 * i + j));
			}
		}
	polynome = polynome_temp;

	for (int i = 0; i < 256; ++i)
	{
		temp = i;
		for (int j = 0; j < 8; ++j)
			temp = temp & 1 ? (temp >> 1) ^ polynome : temp >> 1;

		crc_table[i] = temp;
	};

	register unsigned data;
	unsigned long * table = &crc_table[0];
	char *buf = (char *)vbuf;

	if(buf == 0) return 0;

	crc = crc ^ 0xffffffff;  /*Init*/


	while(size>0) { /*выравниваем указатель на границу слова*/
// FIXME: ASTRABUILD
//		if( (int)(buf)&3) == 0 )
		if( ( reinterpret_cast<unsigned long>(buf)&3 ) == 0 )
			break;
		_CRC1_;
		size -= 1;
	}/*здесь buf кратен 4*/

	while(size >= 8) { /*по 2 слова за цикл*/
		_CRC4_;
		_CRC4_;
		size -= 8;
	}/*здесь size=0...7 и buf кратен 4*/

	while(size>0) {  /*хвост по байтам*/
		_CRC1_;
		size -= 1;
	}

	return crc ^ 0xffffffff; /*XorOut*/
}

//Расчет контрольной суммы для служебной информации из исходного кадра
unsigned int Proc_vosst_adapter::_CRC32(unsigned int  init, unsigned long polynome, const QVector<quint8>& byte_array)
{
	//Выделяем память под массив байт
	int length = byte_array.size();
	unsigned char* pt_byte_array = (unsigned char*)malloc(length);
	//Копируем массив байт
	for (int i = 0; i < length; ++i)
		pt_byte_array[i] = (unsigned char)(byte_array[i]);
	//Освобождаем память и возвращаем контрольную сумму
	unsigned int result = _crc32(init, polynome, pt_byte_array, length);
	free(pt_byte_array);
	return result;
};

void Vosst_str_kadr(sizeB_t *sizeB, short *Buf_s, unsigned char *Str_up,
		int p_samp, int Nots_pol, int *sBuf)
{
	int i, i1, i_str, j, id, k, /*Atek,*/ Pd, Ap, l;
	//Текущая амплитуда
	short Atek;
	int c_end = 0, n_amp;
	//Массив разностей амплитуд
	short d[16];
//			int d[16];

	i_str = sizeB->si / 5;
	i_str *= 5;
	i_str *= 8;
	i_str -= 40;

	k = 0;

	p_samp = (p_samp == 0) ? 10 : 8;

	//memset(Buf_s, 0, sizeB->s/**2*/);
	std::fill(Buf_s, Buf_s + sizeB->s, 0);

	for (i1 = 0, i = 0; i < p_samp; ++i1, ++i)
		Buf_s[k] = Buf_s[k] | (Str_up[i1] << (p_samp - i - 1));

	Atek = Buf_s[k];
	k++;

	do {
		n_amp = ((sizeB->s/2 - k) >= 16) ? 16 : sizeB->s/2 - k;
		if ((i1 + 3) < i_str)
			Pd = ((Str_up[i1] & 0x01) << 2) | ((Str_up[i1 + 1] & 0x01) << 1) |
			(Str_up[i1 + 2] & 0x01);
		else
			break;
		i1 += 3;

		if (Pd < 4) {
			id = Pd + 3;

			c_end = i1 + id * n_amp;
			c_end += (10 - c_end % p_samp);

			if (c_end + n_amp + 1 > i_str)
				break;

			std::fill_n(d, 16, 0);
			//memset(d, 0, sizeof(d));

			for (j = 0; j < n_amp; ++j)
				if ((i1 + id) < i_str) 
				{
					for (l = i1, i = 0; i < id; ++l, ++i)
						d[j] = d[j] | ((Str_up[l] & 0x01) << (id - i - 1));
					d[j] = ((j < 8) && (Str_up[c_end + j])) ? -1 * d[j] : d[j];
					d[j] = ((j >= 8) && (Str_up[c_end + 2 + j])) ? -1 * d[j] : d[j];

					Buf_s[k] = Atek = Atek + d[j];
					if (Atek >= 256)
						Atek = Atek;
					if (Atek < 0)
						Atek = Atek;
					i1 += id;
					if (++k >= Nots_pol)
						break;
				} else
					break;
				i1 = c_end + 2 * 10;
		} else //информация не сжималась
		{
			i1 += 7;
			do {
				for (j = 0; j < n_amp; ++j) {
					if (i1 + p_samp > i_str)
						break;
					Atek = 0;
					for (i = 0; i < p_samp; ++i1, ++i)
						Atek |= ((Str_up[i1] & 0x01) << (p_samp - i - 1));
					Buf_s[k] = Atek;
					if (++k >= Nots_pol)
						break;
				}
				if (k >= Nots_pol || i1 + p_samp > i_str)
					break;
				Ap = 0;
				for (l = i1, i = 0; i < p_samp; ++l, ++i)
					Ap |= (Str_up[l] << (p_samp - i - 1));
				if (Ap == Aok)
					i1 += 10;
			} while (((i1 + 10) <= i_str) && (Ap != Aok) && k < Nots_pol);
			if (k >= Nots_pol || i1 + p_samp > i_str)
				break;
		}
	} while (i1 < i_str && k < Nots_pol);
	*sBuf = k * 2;
}

#include <socket_rpc.h>

		//Процедура восстановления кадра (напрямую не вызывать)
void Vosst_Kadr(/*int*/ short X0_, par_BSI_t *Par_szhat, int Zots, /*par_IK15_t *Par_IK15,*/
		sizeB_t *sizeB, Par_vos_t *Par_vos, int Rezh, double Tk, unsigned char *SI,
		Xkadr_t *Xkadr, Mvos_t *Mvos, Xszhat_t *Xszhat, /*short *PD,*/ short *Kadr/*, unsigned char *Psb_fr, char *Rab*/, unsigned int CRC_polynome)
{
	int i, j, k, l, i_str, n_str, i_pol, n_pol, sBuf = 0, max_sb, off_pol, p_ks, c_up, s_up;
	unsigned char *Str_up, *STR, *Str_out, *Str_up8;
	unsigned int KS, KS_in;
//			unsigned int Rab_len = 0;
	unsigned char s5[8];
	//Выделяем и обнуляем память
	short* Buf_s = new short[sizeB->s];
	std::fill_n(Buf_s, sizeB->s, 0);
	Str_up = new unsigned char[sizeB->si * 8];
	std::fill_n(Str_up, sizeB->si * 8, 0);
	STR = new unsigned char[sizeB->si * 8];
	std::fill_n(STR, sizeB->si * 8, 0);
	Str_out = new unsigned char[sizeB->si];
	std::fill_n(Str_out,sizeB->si, 0);
	Str_up8 = new unsigned char[sizeB->si];
	std::fill_n(Str_up8, sizeB->si, 0);
//			RABALLOC_0(Buf_s, short, sizeB->s);
//			RABALLOC_0(Str_up, unsigned char, sizeB->si * 8);
//			RABALLOC_0(STR, unsigned char, sizeB->si * 8);
//			RABALLOC_0(Str_out, unsigned char, sizeB->si);
//			RABALLOC_0(Str_up8, unsigned char, sizeB->si/* 4648*/);

	/* Подложка кадра - априорная структурная помеха */
	// memcpy(Kadr, PD, (Xkadr->Nstr_k + Xkadr->dNstr_k) * sizeB->s1);
	//memset(Kadr, (short)X0_, (Xkadr->Nstr_k + Xkadr->dNstr_k) * sizeB->s1);
	for(i = 0; i <(Xkadr->Nstr_k + Xkadr->dNstr_k) * Xkadr->Nots/*sizeB->s1 / 2*/; i++)
		Kadr[i] = X0_;

	j = 0;
	p_ks = 0;
	max_sb = 0;

	Mvos->tk = Xszhat->tk = Tk;
	Mvos->Rezh = Rezh;
//	Mvos->f_up = Par_szhat->p_samp;

	n_pol = (Xkadr->Nstr_k + Xkadr->dNstr_k + Xkadr->Nstr - 1) / Xkadr->Nstr;

	for (i_pol = 0; i_pol < n_pol; ++i_pol) 
	{
		off_pol = Par_szhat->Mlev_gr[i_pol] * Zots;
		//(Par_vos + i_pol)->Npol = i_pol; FOR OLD SD
		(Par_vos + i_pol)->n_ots = Xkadr->Nots;
		(Par_vos + i_pol)->nots_min = 10000;
		(Par_vos + i_pol)->nots_max = off_pol;

		n_str = (i_pol + 1) * Xkadr->Nstr;
		if (n_str > Xkadr->Nstr_k + Xkadr->dNstr_k)
			n_str = Xkadr->Nstr_k + Xkadr->dNstr_k;

		for (i_str = i_pol * Xkadr->Nstr; i_str < n_str; ++i_str) 
		{
			if (i_str < Xkadr->Nstr_k) 
			{
				std::copy( SI + i_str*sizeB->si,  SI + (i_str + 1)*sizeB->si, Str_out);
				//memcpy(Str_out, SI + i_str*sizeB->si, sizeB->si);
				//            Str_out = SI + i_str*sizeB->si;
				for (i = 0; i < sizeB->si; i++)
					for (l = 0; l < 8; l++)
						STR[i * 8 + l] = (Str_out[i] >> (8 - l - 1)) & 0x01;

				//5x8 in 4x10
				c_up = 0;
				k = 0;
				j = 0;

				do {
					std::copy(STR + c_up + 32, STR + c_up + 32 + 8, s5);
					//memcpy(s5, STR + c_up + 32, 8);

					for (k = 0; k < 4; ++k) 
					{
						for (l = 0; l < 8; ++l)
							Str_up[j + l] = STR[k * 8 + c_up + l];

						Str_up[j + 8] = s5[6 - k * 2];
						Str_up[j + 9] = s5[6 - k * 2 + 1];
						j += 10;
					}
					c_up += 40;
				} while (c_up <= sizeB->si * 8 - 40);

				if (Par_szhat->p_szhat == 1) { //вычисление контр. суммы

					i = Bit_to_Str(sizeB->si * 8, Str_up, Str_up8);
					s_up = sizeB->si / 5;
					s_up *= 5;
					s_up *= 8;
					s_up -= 40;
					KS = CRC32(/*0x4C11DB7*/CRC_polynome, Str_up8, s_up / 8);
					Read_KS(s_up, Str_up, &KS_in);
					if (i_str < 20)
						SRPCSignalClass::Instance().toLog(QString("КС %1 %2 %3").arg(i_str).arg(KS).arg(KS_in));
					//         KS = KS_in;

					if (KS == KS_in)
						Vosst_str_kadr(sizeB, Buf_s, Str_up, 0/*Par_szhat->p_samp*/,//for OLD SD
						Xkadr->Nots - off_pol, &sBuf);
					else {
						Vosst_str_kadr(sizeB, Buf_s, Str_up, 0/*Par_szhat->p_samp*/,//for OLD SD
						Xkadr->Nots - off_pol, &sBuf);
						Xszhat->s_str++;
						Xszhat->psb_str[i_str] = 1;
						if ((i_str != 0) && (Xszhat->psb_str[i_str - 1] == 1))
							Xszhat->m_str++;
						else {
							max_sb = max(Xszhat->m_str, max_sb);
							Xszhat->m_str = 0;
						}

						//Сбойные фреймы
						//if(Rezh != 5)
						//	Psb_fr[i_str] = 0xff;
						//else 
						//	Psb_fr[(int)(i_str / 4)] |= 0x3 << (6 - 2 * i_str);

//								continue;
					}
				} else {
					//memset(Buf_s, 0, sizeB->s);
					std::fill(Buf_s, Buf_s + sizeB->s, 0);
					sBuf = 0;
					//Определяем максимальное количество отсчетов в несжатой строке (с учетом того, что массив строки должен быть кратен 40 битам)
//							int count = (sizeB->si*8)/10;
					int count = ((sizeB->si * 8) / 40) * 4;
					for (i = 0; (i < sizeB->s/2) && (i < count); ++i)
					{
//							for (i = 0; i < sizeB->s/2; i++)
						for (j = 0; j < 10; ++j)
							Buf_s[i] = Buf_s[i] | ((Str_up[j + i * 10] & 0x01) << (10 - j - 1));
						sBuf += 2;
						//if (Buf_s[i] == Aok)
						//	break;
					}
				}

				(Par_vos + i_pol)->nots_min = min((Par_vos + i_pol)->nots_min, sBuf / 2);
				(Par_vos + i_pol)->nots_max = max((Par_vos + i_pol)->nots_max, sBuf / 2);
				(Par_vos + i_pol)->n_ots = off_pol;
				
				quint32 start_val = i_str * Xkadr->Nots + off_pol;
				//memcpy(Kadr + start_val, Buf_s, sBuf);
				std::copy_n(Buf_s, sBuf/2, Kadr + start_val);
			}
		}
	}

	//Высвобождаем память
	delete[] Buf_s;
	delete[] Str_up;
	delete[] STR;
	delete[] Str_out;
	delete[] Str_up8;
}


		//Процедура-адаптер восстановления видеоинформации, возвращает истину в случае успеха
bool Proc_vosst_adapter::Proc_vosst_procedure (	ConversionData input_data,	//Структура с данными для преобразовани
									VideoCadrInfo* output_data)	//Структура с данными для отображения
{
	//Задаем цвет фона
	short X0_ = output_data->background;
	//Задаем режим преобразования
	int Rezh = 1;
	if (input_data.mode == ConversionData::A1)
		Rezh = 1;
	else if ((input_data.mode == ConversionData::A2) && (input_data.flag_FKPCH == false))
		Rezh = 2;
	else if ((input_data.mode == ConversionData::A2) && (input_data.flag_FKPCH == true))
		Rezh = 5;
	else if (input_data.mode == ConversionData::A4)
		Rezh = 4;

	//Задаем признак семплирования
	par_BSI_t Par_szhat;
//	Par_szhat.p_samp = input_data.sample;
	//Задаем признак сжатия
	if (input_data.compression == true)
		Par_szhat.p_szhat = 1;
	else
		Par_szhat.p_szhat = 0;
	//Задаем массив левых границ
	if (output_data->array_left_border.size() == Npol_max)
		for (int i = 0; (i < Npol_max) && (i < output_data->array_left_border.size()); i++)
			Par_szhat.Mlev_gr[i] = output_data->array_left_border[i];
	else 
	{
		QMessageBox::critical(0, "", "Неверная длина массива левых границ");
		return false;
	}
	//Задаем число отсчетов в полосе
	int Zots = 1 + (output_data->count_number - 1) / output_data->zone_strip_number;
	//Задаем структуру с параметрами восстанавливаемого кадра
	Xkadr_t Xkadr;
	Xkadr.Nots = output_data->count_number * output_data->koef_string_number; //Число отсчетов в строке (для ФКПЧ упаковывается 3 строки)
	Xkadr.Nstr = output_data->string_strip_number; //Число строк в полосе
	//Вычисляем число строк кадра, размещенных в исходном кадре
	unsigned int temp_byte_count = input_data.end_count - input_data.begin_count + 1; //Количество байт, занимаемых преобразуемой информацией в строке кадра
	Xkadr.Nstr_k = (input_data.end_string - input_data.begin_string + 1)*temp_byte_count / input_data.byte_for_output_string;
	output_data->string_number_extract = Xkadr.Nstr_k;
	//Вычислем число строк кадра не вошедших в исходный кадр
	Xkadr.dNstr_k = output_data->kadr_number * output_data->string_number - Xkadr.Nstr_k;
	if (Xkadr.dNstr_k < 0)
		Xkadr.dNstr_k = 0;
	//Выделяем массив для видеоинформации
	short *Kadr = (short*)malloc(output_data->kadr_number * output_data->string_number * output_data->count_number * 2);
	//Создаем массив с информацией из исходного кадра для преобразования
	unsigned char *SI = (unsigned char*)malloc((input_data.end_string - input_data.begin_string + 1)*temp_byte_count);
	for (unsigned int i = 0; i <= input_data.end_string - input_data.begin_string; i++)
	{
		for (unsigned int j = 0; j < temp_byte_count; j++)
		{
			unsigned char ff = input_data.input_cadr[(i + input_data.begin_string/* - 1*/)*input_data.string_length + input_data.begin_count/* - 1*/ + j];
			SI[i*temp_byte_count + j] = ff;
		}
	}
	//Задаем структуру для получения информации об ошибках
	Xszhat_t Xszhat;
	memset(&Xszhat, 0, sizeof(Xszhat_t));
	//Задаем структуру для получения информации о параметрах восстановления
	Mvos_t Mvos;
	//Задаем системное время кадра (нулевым - оно нам ни к чему)
	double Tk = 0;
	//Определяем число полос
	unsigned int n_pol = (Xkadr.Nstr_k + Xkadr.dNstr_k + Xkadr.Nstr - 1) / Xkadr.Nstr;
	//Выделяем память для параметров восстановления кадра
	Par_vos_t *Par_vos = (Par_vos_t*)malloc(sizeof(Par_vos_t)*n_pol);
	//Задаем максимально количество байт в результирующей строке
	sizeB_t sizeB;
	sizeB.s = output_data->count_number*2;
	//Задаем количество байт в строке для расжатия
	sizeB.si = input_data.byte_for_output_string;

	//Вызываем процедуру извлечения видеоинформации
	Vosst_Kadr(	X0_, &Par_szhat, Zots, /*Par_IK15,*/ &sizeB, Par_vos, Rezh, Tk, SI,
				&Xkadr, &Mvos, &Xszhat, /*PD,*/ Kadr/*, Psb_fr, Rab*/, input_data.CRC_polynome);
			
			
	//Переносим информацию в результирующий массив
	quint32 frame_size = output_data->kadr_number * output_data->string_number * output_data->count_number;
	output_data->array_video.resize(frame_size);
	std::copy(Kadr, Kadr + frame_size, output_data->array_video.begin());
	
	//Заполняем массив с левыми и правыми границами
	output_data->border_array.resize(n_pol);
	for (unsigned int i = 0; i < output_data->border_array.size(); i++)
	{
		output_data->border_array[i].left_border = Par_vos[i].n_ots;
		output_data->border_array[i].right_border = Par_vos[i].n_ots + Par_vos[i].nots_min;
	}

	//Копируем массив признаков контрольной суммы
	output_data->array_CRC_error.resize(output_data->kadr_number * output_data->string_number);
	for (unsigned int i = 0; i < output_data->string_number; i++)
	{
		for (unsigned int j = 0; j < output_data->koef_string_number; j++)
		{
			if (Xszhat.psb_str[i] == 1)
				output_data->array_CRC_error[output_data->koef_string_number*i + j] = true;
			else
				output_data->array_CRC_error[output_data->koef_string_number*i + j] = false;
		}
	}

	//Выходим и высвобождаем память
	free(SI);
	free(Kadr);
	return false;
};
