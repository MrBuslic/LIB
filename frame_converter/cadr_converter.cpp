#include "cadr_converter.h"

#include <QFile>
#include <QDir>
#include <QDataStream>
#include <cassert>

namespace CadrUnpacker
{
	static void init_q10_header(QDataStream& ostream, const PictStruct* const frame_mode)
	{
		static const int Q10_HEADER_SZ = 48; // полный размер заголовка ку10
		static const int Q10_PRIMARY_HEADER_SZ = 9; // жизненно важные параметры - размер кадра

		QByteArray padding;
		padding.resize(Q10_HEADER_SZ - Q10_PRIMARY_HEADER_SZ);
		padding.fill(0);

		ostream.setByteOrder(QDataStream::LittleEndian);

		quint8 unk_mode = 0;
		switch (frame_mode->e_type) {
		case PictureType::SPK:
			unk_mode = 5;
			break;
		case PictureType::UPK:
			unk_mode = 4;
			break;
		case PictureType::FKPCH:
		default:
			unk_mode = 0;
		}
		ostream << unk_mode; // записываем непонятные флаги первым байтом

		ostream << static_cast<qint32>(frame_mode->string_length); // длина строки
		ostream << static_cast<qint32>(frame_mode->string_count); // число строк

		ostream.writeRawData(padding.data(), padding.size()); // пишем остатки заголовка, заполняем пустыми байтами. 48 - 9 = 39 байт
	}

	bool unpack(const QString& f_in, const PictStruct* const pMode, const QString& dest, QString& msgs)
	{
		QDir dir(dest);
		dir.mkpath(dest);
		//if (!dir.exists());
		//{
		//	msgs += "Не могу создать выходную жиректорию. \r\n";
		//	return false;
		//}

		QFile file(f_in);
		if (!file.exists())
		{
			msgs += "Отсутствует входной файл!\r\n";
			return false;
		}

		if (!file.open(QIODevice::ReadOnly))
		{
			msgs += "Ошибка открытия файла: " + f_in + "\r\n";
			return false;
		}

		msgs += "Начало преобразования формата Cadr в Q10.\r\n";

		int single_frame_bytes = pMode->n_pix * 2;
		int n_frames{ static_cast<int>(file.size() / single_frame_bytes) },
			n_tail_bytes{ static_cast<int>(file.size() % single_frame_bytes) };

		if (n_tail_bytes != 0)
			msgs += QString("В исходном файле %1 имеются лишние байты (%2)! Проверьте корректность выбора режима кадра!\r\n").arg(f_in).arg(n_tail_bytes);


		for (int i_frame = 0; i_frame < n_frames; ++i_frame)
		{
			QString FileNameToSave = QString("%1/frame%2_%3.q10").arg(dest).arg((i_frame + 1), 5, 10, QLatin1Char('0')).arg(pMode->name);

			QFile fileW(FileNameToSave);
			if (!fileW.open(QIODevice::WriteOnly))
			{
				msgs += QString("Файл %1 не записан \r\n").arg(FileNameToSave);
				return false;
			}
			QDataStream streamW(&fileW);
			init_q10_header(streamW, pMode);

			// копируем данные кадра из исходного файла. Для ФКПЧ - 8 блоков.
			for (int i_subframe = 0; i_subframe < pMode->kadr_count; ++i_subframe)
			{
				auto frame_raw_data = file.read(single_frame_bytes);
				streamW.writeRawData(frame_raw_data.data(), frame_raw_data.size());
			}

			fileW.close();
			msgs += QString::number(i_frame) + " кадр записан." + "\r\n";
		}

		file.close();
		return true;
	}

	//bool writeQ10(const QString& fname, const PictStruct* const pMode, const QVector<quint16>& data)
	//{
	//	if (fname.isEmpty() || (pMode == nullptr))
	//		return false;

	//	const int total_px = pMode->n_pix; // * pMode->n_subframes;
	//	if (data.size() < total_px)
	//		return false;

	//	QFile fileW(fname);
	//	if (!fileW.open(QIODevice::WriteOnly))
	//		return false;

	//	QDataStream streamW(&fileW);
	//	init_q10_header(streamW, pMode);

	//	for (int n_pix = 0; n_pix < total_px; ++n_pix)
	//		streamW << data[n_pix];

	//	fileW.close();
	//	return true;
	//}
}