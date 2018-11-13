#include "cadr_converter.h"
#include "frame_modes.h"

#include <QFile>
#include <QDir>
#include <QDataStream>

namespace CadrUnpacker
{
	bool unpack(const QString& f_in, const QString& mode, const QString& dest, QString& msgs)
	{
		FrameMode const* frame_mode{ nullptr };
		if (!GetFrameModeParams(mode, &frame_mode))
		{
			msgs += "Неверный тип режима кадра!\r\n";
			return false;
		}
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

		int single_frame_bytes = frame_mode->n_pix * 2;
		int n_frames{ static_cast<int>(file.size() / single_frame_bytes) }, 
			n_tail_bytes{ static_cast<int>(file.size() % single_frame_bytes) };

		if (n_tail_bytes != 0)
			msgs += QString("В исходном файле %1 имеются лишние байты (%2)! Проверьте корректность выбора режима кадра!\r\n").arg(f_in).arg(n_tail_bytes);

		QByteArray padding;
		padding.resize(39);
		padding.fill(0);

		for (int i_frame = 0; i_frame < n_frames; ++i_frame)
		{
			QString FileNameToSave = QString("%1/frame%2_%3.q10").arg(dest).arg((i_frame + 1), 5, 10, QLatin1Char('0')).arg(frame_mode->name);

			QFile fileW(FileNameToSave);
			if (!fileW.open(QIODevice::WriteOnly))
			{
				msgs += QString("Файл %1 не записан \r\n").arg(FileNameToSave);
				return false;
			}
			QDataStream streamW(&fileW);
			streamW.setByteOrder(QDataStream::LittleEndian);

			quint8 unk_mode = 0;
			switch (frame_mode->mode) {
			case FrameMode::SPK:
				unk_mode = 5;
				break;
			case FrameMode::UPK:
				unk_mode = 4;
				break;
			case FrameMode::FKPCH:
			default:
				unk_mode = 0;
			}
			streamW << unk_mode; // записываем непонятные флаги первым байтом

			streamW << static_cast<qint32>(frame_mode->col_count); // длина строки
			streamW << static_cast<qint32>(frame_mode->string_count); // число строк
			streamW.writeRawData(padding.data(), padding.size()); // пишем остатки заголовка, заполняем пустыми байтами. 48 - 9 = 39 байт

			// копируем данные кадра из исходного файла. Для ФКПЧ - 8 блоков.
			for (int i_subframe = 0; i_subframe < frame_mode->n_subframes; ++i_subframe)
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
}