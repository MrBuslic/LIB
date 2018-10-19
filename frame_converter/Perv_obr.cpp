#include "Perv_obr.h"

bool Perv_obr::CadrToQ10(QString& processString)
{
	int i;
	int N_Cadr;
	int size;
	QByteArray array3;
	QByteArray byte_array;
	QByteArray picture_array;
	Par_com = new par_com_t;

	if (rezhim == "SPK"){
		Par_com->ny = 2038;
		Par_com->nx = 4608;
	}
	else if (rezhim == "UPK"){
		Par_com->ny = 1528;
		Par_com->nx = 4608;
	}

	size = Par_com->nx * Par_com->ny * sizeof (unsigned short);
	processString += "Начало преобразования формата Cadr в Q10.\r\n";

	// подсчитываем количество кадров
	if (filename != ""){
		//Считываем файл для преобразования
		QFile file(filename);
		if (!file.open(QIODevice::ReadOnly))
		{
			//richTextBox_output->Text = "Ошибка открытия файла: " + filename + "\r\n";
			processString += "Ошибка открытия файла: " + filename + "\r\n";
			return false;
		}
		N_Cadr = (int)file.size() / size;
		//Закрываем файл
		file.close();

	}
	processString += "Всего " + QString::number(N_Cadr) + " кадров \r\n";
	QFile file(filename);
	if (!file.open(QIODevice::ReadOnly))
	{
		processString += "Ошибка открытия файла: " + filename + "\r\n";
		return false;
	}
	QDataStream stream(&file);
	// цикл по кадрам
	for (i = 0; i < N_Cadr; i++){
		if (filename != "")
		{
			//Создаем массив для чтения из файла
			int size = Par_com->nx*Par_com->ny * 2;
			if (i*size > file.size())
			{
				processString += "Неожиданный конец файла " + filename + "\r\n";
				return false;
			}
			file.seek(i*size);
			byte_array = file.read(size);
			
			array3.resize(48);

			if (rezhim == "SPK"){
				// формирование "заголовка" (скопированы из настоящего q10)
				array3[0] = 0x05; //0
				array3[1] = 0xf6; // строки
				array3[2] = 0x07; // столбцы 
				array3[3] = 0x00;
				array3[4] = 0x00;
				array3[5] = 0x00;
				array3[6] = 0x12;
				array3[7] = 0x00;
				array3[8] = 0x00;
				array3[9] = 0x00;
				array3[10] = 0x00;
				array3[11] = 0x00;
				array3[12] = 0x00;
				array3[13] = 0x00;
				array3[14] = 0x00;
				array3[15] = 0x00;
				array3[16] = 0x00;
				array3[17] = 0x00;
				array3[18] = 0x00;
				array3[19] = 0x00;
				array3[20] = 0x00;
				array3[21] = 0x00;
				array3[22] = 0x00;
				array3[23] = 0x00;
				array3[24] = 0x00;
				array3[25] = 0x00;
				array3[26] = 0x00;
				array3[27] = 0x00;
				array3[28] = 0x00;
				array3[29] = 0x00;
				array3[30] = 0xda;
				array3[31] = 0x07;
				array3[32] = 0x0c;
				array3[33] = 0x00;
				array3[34] = 0x16;
				array3[35] = 0x00;
				array3[36] = 0x06;
				array3[37] = 0x00;
				array3[38] = 0x1e;
				array3[39] = 0x00;
				array3[40] = 0xd1;
				array3[41] = 0x22;
				array3[42] = 0xdb;
				array3[43] = 0xf9;
				array3[44] = 0x7e;
				array3[45] = 0x6a;
				array3[46] = 0x30;
				array3[47] = 0x40;
			}
			else if (rezhim == "UPK"){
				array3[0] = 0x04;
				array3[1] = 0xf8;
				array3[2] = 0x05;
				array3[3] = 0x00;
				array3[4] = 0x00;
				array3[5] = 0x00;
				array3[6] = 0x12;
				array3[7] = 0x00;
				array3[8] = 0x00;
				array3[9] = 0x00;
				array3[10] = 0x00;
				array3[11] = 0x00;
				array3[12] = 0x00;
				array3[13] = 0x00;
				array3[14] = 0x00;
				array3[15] = 0x00;
				array3[16] = 0x00;
				array3[17] = 0x00;
				array3[18] = 0x00;
				array3[19] = 0x00;
				array3[20] = 0x00;
				array3[21] = 0x00;
				array3[22] = 0x0c;
				array3[23] = 0xbe;
				array3[24] = 0x40;
				array3[25] = 0x7b;
				array3[26] = 0xbb;
				array3[27] = 0x46;
				array3[28] = 0xbf;
				array3[29] = 0xbf;
				array3[30] = 0xdb;
				array3[31] = 0x07;
				array3[32] = 0x06;
				array3[33] = 0x00;
				array3[34] = 0x16;
				array3[35] = 0x00;
				array3[36] = 0x01;
				array3[37] = 0x00;
				array3[38] = 0x18;
				array3[39] = 0x00;
				array3[40] = 0xd3;
				array3[41] = 0x4d;
				array3[42] = 0x62;
				array3[43] = 0x10;
				array3[44] = 0x58;
				array3[45] = 0x19;
				array3[46] = 0x4a;
				array3[47] = 0x40;
			}

			
			QString FileNameToSave1 = QString("%1/frame%2_%3.q10").arg(FileNameToSave).arg(QString::number(i + 1)).arg(rezhim);
			
			QFile fileW(FileNameToSave1);
			fileW.open(QIODevice::WriteOnly);
			QDataStream streamW(&fileW);
			streamW.setByteOrder(QDataStream::LittleEndian);
			streamW.setFloatingPointPrecision(QDataStream::SinglePrecision);
			streamW.writeRawData(array3.data(), array3.size());
			streamW.writeRawData(byte_array.data(), byte_array.size());
			fileW.close();
			processString += QString::number(i) + " кадр записан." + "\r\n";
		}
	}
	return true;
}