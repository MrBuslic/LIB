#include "cadr_converter.h"

#include <QFile>
#include <QDir>
#include <QDataStream>
#include <cassert>
#include "easy_frame_io.h"

namespace CadrUnpacker
{
	bool unpack(const QString& f_in, const PictStruct* const pMode, const QString& dest, QString& msgs)
	{
		QDir dir(dest);
		dir.mkpath(dest);
		//if (!dir.exists());
		//{
		//	msgs += "Не могу создать выходную директорию. \r\n";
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

		const int single_frame_bytes = pMode->n_pix * 2;
		const int n_src_frames{ static_cast<int>(file.size() / single_frame_bytes) },
			n_tail_bytes{ static_cast<int>(file.size() % single_frame_bytes) };

		if (n_tail_bytes != 0)
			msgs += QString("В исходном файле %1 имеются лишние байты (%2)! Проверьте корректность выбора режима кадра!\r\n").arg(f_in).arg(n_tail_bytes);

		QByteArray mask;
		mask.fill(0, pMode->string_length*pMode->string_count);
		std::fill(mask.begin(), mask.begin() + pMode->string_length, 1);

		for (int i_frame = 0; i_frame < n_src_frames; )
		{
			const int out_idx = i_frame / pMode->kadr_count + 1;
			QString FileNameToSave = QString("%1/frame%2_%3.q10").arg(dest).arg(out_idx, 5, 10, QLatin1Char('0')).arg(pMode->name);
			Q10File out_file{ FileNameToSave, pMode };
			if (!out_file.open(true))
			{
				msgs += QString("Файл %1 не записан \r\n").arg(FileNameToSave);
				return false;
			}

			// копируем данные кадра из исходного файла. Для ФКПЧ - 8 блоков.
			for (int i_subframe = 0; i_subframe < pMode->kadr_count; ++i_subframe)
			{
				auto frame_raw_data = file.read(single_frame_bytes);
				memcpy(reinterpret_cast<char*>(out_file.get_subframe_data_ptr(i_subframe)), 
					frame_raw_data.data(), frame_raw_data.size());

				// TODO: fixme
				if (++i_frame >= n_src_frames)
					break;
			}

			out_file.close();
			QString mask_name = QString("%1/frame%2_%3_mask.bin").arg(dest).arg(out_idx, 5, 10, QLatin1Char('0')).arg(pMode->name);
			QFile M_file(mask_name);
			M_file.open(QIODevice::WriteOnly);
			M_file.write(mask);
			M_file.close();
			msgs += QString::number(i_frame) + " кадр записан." + "\r\n";
		}

		file.close();
		return true;
	}
}