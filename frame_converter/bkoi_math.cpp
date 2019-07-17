#ifndef BKOI_MATH_HPP
#define BKOI_MATH_HPP
#include <numeric>
#include <qbytearray.h>
#include <qstring.h>
#include <qlist.h>
#include <math.h>
#include "bkoi_math.h"
#include <qfile.h>
#include <qcoreapplication.h>
#include <qdir.h>
#include "easy_frame_io.h"
#include <boost/range/combine.hpp>

//------------------------------------------Общие функции-------------------------------------------//

void BKOIMath::calcMask(const QByteArray& ba, QByteArray& Mask)
{
	if(Mask.isEmpty())
		Mask = ba;
	else
	{
		if(Mask.size() < ba.size())
			Mask.resize(ba.size());
		
		auto mask_itr(Mask.begin());
		for(auto itr(ba.begin()), end(ba.end()); itr != end; ++itr, ++mask_itr)
		{
			if(*itr)
				*mask_itr = 1;
		}
	}
}

bool BKOIMath::fileQ10ToVideoInf(const QString& fname, QByteArray& header_data, VideoCadrInfo& inf)
{
	// TODO: fill header_data!
	int q10_header_size = getQ10HeaderSize();

	inf.array_video.clear();
	inf.sub_frames.clear();
	QString f_name = fname;
	if(f_name.trimmed().isEmpty())
		return false;

	if(!f_name.contains(QRegExp("^\\w\\:.*")))
		f_name = QCoreApplication::applicationDirPath() + "/" + f_name;

	Q10File in_file{ f_name };
	if (!in_file.open())
		return false;

	inf.string_number = in_file.get_string_count();
	inf.count_number = in_file.get_string_length();
	inf.kadr_number = in_file.get_n_subframes();

	// TODO: определять и заполнять снаружи! из XML
	if ((inf.string_number == 1528) && (inf.count_number == 4608) && (inf.kadr_number == 1))
		inf.type = "UPK";
	else if ((inf.string_number == 2038) && (inf.count_number == 4608) && (inf.kadr_number == 1))
		inf.type = "SPK";
	else if ((inf.string_number == 489) && (inf.count_number == 1328) && (inf.kadr_number == 8))
		inf.type = "FKPCH";
	else
		return false;

	const qint64 sub_frame_pix = inf.string_number * inf.count_number;
	const qint64 n_pixels = sub_frame_pix * inf.kadr_number;

	inf.array_video.reserve(n_pixels);
	inf.sub_frames.resize(inf.kadr_number);
	for (auto& frame : inf.sub_frames)
		frame.reserve(sub_frame_pix);

	auto video = in_file.get();
	std::copy(video.begin(), video.end(), std::back_inserter(inf.array_video));
	for (int frame_idx = 0; frame_idx < in_file.get_n_subframes(); ++frame_idx)
	{
		auto& target_frame = inf.sub_frames[frame_idx];
		const auto& source_frame = in_file.get_subframe(frame_idx);
		std::copy(source_frame.begin(), source_frame.end(), std::back_inserter(target_frame));
	}


	//Q10File::DataElement* data_ptr = in_file.get_data_ptr();

	//for (int i = 0; i < n_pixels; ++i)
	//{
	//	inf.array_video.push_back(data_ptr[i]);
	//	inf.sub_frames[i / sub_frame_pix].push_back(data_ptr[i]);
	//}

	return true;
}

//------------------------------------------Для новой методики-------------------------------------------//
//-------------------------------------------------------------------------------------------------------//
//-------------------------------------------------------------------------------------------------------//
//-------------------------------------------------------------------------------------------------------//

QString BKOIMath::implDeterminateValsFiles(const QStringList& S_list, 
				const QByteArray& Mask, double& M_d, double& sigma_d, int& count_work,
				QVector<double>& D) const
{
	QString ret_str = "";
	D.clear();
	D.resize(frame_size);
	std::fill(D.begin(), D.end(), 0.0);
	if(S_list.isEmpty())
		return QString("Ошибка отсутствуют файлы");

	foreach(const QString& fname, S_list)
	{
		int n = S_list.count();
		QByteArray h_ba;
		VideoCadrInfo tmp_inf;
		if(fileQ10ToVideoInf(fname, h_ba, tmp_inf))
		{
			int tmp_n = n*tmp_inf.kadr_number;
			for (int i = 0; i < tmp_inf.kadr_number; i++)
				std::transform(D.begin(), D.end(), tmp_inf.sub_frames[i].begin(), D.begin(),
					[tmp_n](double& val1, const quint16& val2){return val1 + double(val2) / (tmp_n); }
				);
		}
		else
			ret_str += QString("Ошибка чтения файла %1\n").arg(fname);
	}
	ret_str.chop(1);
	double M1_d = 0.0, sigma1_d = 0.0;
	sigmaMCalc(&D, Mask, count_work, M_d, sigma_d);
	
	return ret_str;
}

//Мат. ожидание среднее + СКО среднее
bool BKOIMath::expectedValueSKONew(const QStringList& S_list, 
								const QStringList& S2_list, 
								const double& delta_M2, const double& delta_sigma2,
								const QByteArray& def_mask, QString& msg) const
{
	bool res = true;
	//формирование единой маски
	QByteArray Mask;
	if(!def_mask.isEmpty())
		Mask = def_mask;
	else
	{
		Mask.resize(frame_size / 2);
		std::fill(Mask.begin(), Mask.end(), 0);
	}

	if(S_list.isEmpty())
	{
		msg = "Ошибка: отсуствуют кадры темнового тока";
		return false;
	}
	/*if(S_list.count() != S2_list.count())
	{
		msg = QString("Ошибка: количество кадров %1 не совпадает с количеством эталонов %2")
						.arg(S_list.count()).arg(S2_list.count());
		return false;
	}*/

	//формирование единой маски перепада
	int count_work = std::count(Mask.begin(), Mask.end(), 0);//т.к. (1- MaskK), то считаем нули
	if(Mask.isEmpty())
	{
		count_work = frame_size;
		Mask.resize(frame_size);
		std::fill(Mask.begin(), Mask.end(), 0);
	}
	if(count_work <= 1)
	{
		msg = "Количество рабочих отсчетов меньше или равно 1";
		return false;
	}

	//Вычисление СКО и МО детерминированной составляющей суммарной помехи
	double M1_d = 0.0, sigma1_d = 0.0, M2_d = 0.0, sigma2_d = 0.0;
	QVector<double> D;
	QString tmp_str = implDeterminateValsFiles(S_list, Mask, M1_d, sigma1_d, count_work, D);
	if(!tmp_str.isEmpty())
		msg += tmp_str;

	tmp_str = implDeterminateValsFiles(S2_list, Mask, M2_d, sigma2_d, count_work, D);
	if(!tmp_str.isEmpty())
		msg += tmp_str;

	//res &= ((M2_d - delta_M2) <= M1_d) && (M1_d <= (M2_d + delta_M2));
	//res &= ((sigma2_d - delta_sigma2) <= sigma1_d) && (sigma1_d <= (sigma2_d + delta_sigma2));
	res &= (std::abs(M1_d - M2_d) <= delta_M2);
	res &= (std::abs(sigma1_d - sigma2_d) <= delta_sigma2);
	msg += "\nОбщие данные";
	msg +=  QString("\nКол-во рабочих отсчетов(РО): %1").arg(count_work);
	msg +=  QString("\nМО и СКО детерминированные для серии кадров: \nМО = %1;\tСКО = %2")
			.arg(M1_d, 20, 'f', 13).arg(sigma1_d, 20, 'f', 13);

	msg +=  QString("\nМО и СКО детерминированные для серии эталонов: \nМО = %1;\tСКО = %2")
			.arg(M2_d, 20, 'f', 13).arg(sigma2_d, 20, 'f', 13);

	return res;
}

//Дефекты
int BKOIMath::calcDefectNew(const QVector<BKOI_D_val>& D, const QString& path, 
		const QString& type, QStringList& msg_list, const QByteArray& g_ba)
{
	int NO = 0;
	
	if(D.isEmpty())
	{
		msg_list.push_back("Ошибка: не заданы контролируемые дефекты");
		return 1;
	}
	QStringList err_list;
	QByteArray mask = g_ba;
	bool res = calcGeneralMask(path, type, mask, err_list);

	int count_work = std::count(mask.begin(), mask.end(), 0);//т.к. (1- MaskK), то считаем нули
	if(mask.isEmpty())
	{
		count_work = frame_size;
		mask.resize(frame_size);
		std::fill(mask.begin(), mask.end(), 0);
	}

	if(count_work > 1)
	{
		msg_list.push_back(QString("Количество рабочих отсчетов %1").arg(count_work));
		QDir dir(path);
		QStringList frames_list = dir.entryList(QStringList() << QString("*frame*_%1.q10").arg(type), 
																QDir::NoDotAndDotDot | QDir::Files);
		for(int i = 0; i < frames_list.count(); ++i)
			frames_list[i] = path + "/" + frames_list[i];

		double m = 0.0, sigma = 0.0;//sigma не нужна но новую функцию из-за ее наличия в расчетах писать не буду!
		QVector<double> D_arr;
		QString tmp_str = implDeterminateValsFiles(frames_list, mask, m, sigma, count_work, D_arr);
		if(!tmp_str.isEmpty())
			msg_list.push_back(tmp_str);
		const int h = frame_size / word_in_str;
		int n = frames_list.count();
		if(!n)
		{
			msg_list.push_back("Ошибка: отсуствуют кадры");
			return D.count();
		}
		

			QVector<BKOI_D_val> Df, fake_D, external_D;
			int num = 0, not_found = 0;


			for(auto itr(D.begin()), end(D.end()); itr != end; ++itr)
			{
				double AA_alfa = m, nn_alfa = 1, mm_alfa = 1;//сбрасываем значения
				int end_i_ind = std::floor(double(delta_n / 2));
				int end_j_ind = std::floor(double(delta_m / 2));

				for(int i = itr->x - end_i_ind; (i <= itr->x + end_i_ind); ++i)
				{
					for(int j = itr->y - end_j_ind; (j <= itr->y  + end_j_ind); ++j)
					{
						if((i >= 0) && (i < h) && (j >= 0) && (j < word_in_str))
						{
							quint32 ind = i * word_in_str + j;
							quint32 val = D_arr.at(ind);
							if(m > itr->A)
							{
								if((m - val) >= (m - AA_alfa))
								{
									AA_alfa = val;
									nn_alfa = i;
									mm_alfa = j;
								}
								else if(val > 1024)
								{
									AA_alfa = val;
									nn_alfa = i;
									mm_alfa = j;
								}
							}
							else if((m - val) < (m - AA_alfa))
								{
									AA_alfa = val;
									nn_alfa = i;
									mm_alfa = j;
								}
						}
					}
				}
				QString find_res = "";
				if( (sgn(m - itr->A) == sgn(m - AA_alfa) ) && ( std::abs(m - AA_alfa) > (delta_A * std::abs(m - itr->A) / 100) ))
						find_res = " дефект найден";
				else
				{
					if(AA_alfa > 1024)
						find_res = " в маскируемом отсчете" ;
					else 
					{
						find_res = (nn_alfa == 1) && (mm_alfa == 1) ? "дефект не найден" : " неожидаемый дефект";
						++not_found;
					}
				}
				msg_list.push_back(QString("№%1(%3, %4) A(%2) - %5").arg(++num)
						.arg(AA_alfa).arg(nn_alfa).arg(mm_alfa).arg(find_res));
			}
			msg_list.push_back(QString("Количество ненайденных дефектов %1")
								.arg(not_found));

			NO += not_found;
	}
	else
	{
		msg_list.push_back("Количество рабочих отсчетов меньше или равно 1");
		NO =  D.count();
	}

	if(NO)
		msg_list.push_back("НЕ НОРМА: ШПУ/УПК БАО и тракт информации функционирует неисправно");
	else
		msg_list.push_back("НОРМА: ШПУ/УПК БАО и тракт информации функционирует исправно");

	return NO;
}

QByteArray readFile(const QString& dir_path, const QString& fname, 
								QString& msg, bool& ok)
{
	ok = true;
	QString full_name = QString("%1/%2").arg(dir_path).arg(fname);
	if(full_name.trimmed().isEmpty()) 
		return QByteArray();

	if(!full_name.contains(QRegExp("^\\w\\:.*")))
		full_name = QCoreApplication::applicationDirPath() + "/" + full_name;

	QFile file(full_name);
	if(!file.open(QIODevice::ReadOnly))
	{
		ok = false;
		msg += QString("\nОшибка чтения файла %1").arg(full_name);
	}
	QByteArray ba = file.readAll();
	file.close();
	return ba;
}

bool BKOIMath::calcGeneralMask(const QString& path, const QString& type, 
						QByteArray& mask, QStringList& err_list, int max_count)
{
	bool res = true;
	QDir dir(path);
	///Формирование общей маски
	QStringList mask_list = dir.entryList(QStringList() << QString("*frame*%1_mask.bin").arg(type),
																QDir::NoDotAndDotDot | QDir::Files);
	int end = (mask_list.count() <= 10) || (max_count = -1) ? mask_list.count() : 10;
	
	if (mask_list.isEmpty())
	{
		err_list.push_back(QString("Файлы маски в папке %1 не обнаружены!").arg(path));
		return true;
	}
	
	for(int i = 0; i < end; ++i)
	{
		bool ok = true;
		QString msg = "";
		QByteArray ba = readFile(dir.absolutePath(), mask_list.at(i), msg, ok);
		
		if(!msg.isEmpty())
			err_list.push_back(msg);

		res &= ok;

		BKOIMath::calcMask(ba, mask);
	}
	return res;
}

//рассчет матрицы гасящей
QByteArray BKOIMath::calcG(const QVector<quint16>& S) const
{
	const int h = frame_size / word_in_str, tmp_w = std::floor(float(word_in_str / 2));
	QByteArray G;
	G.resize(frame_size);
	std::fill(G.begin(), G.end(), 0);
	bool stop = false;
	for(int i = 0; i < h; ++i)
	{
		for(int j = 0; j < tmp_w; ++j)
		{
			int ind = word_in_str * i + j;
			quint16 val = S[ind];
			if(!val)
			{
				if((j-1) > 0)
					G[ind] = (quint16(G[ind - 1]) == 1) ? 1 : 0;
				else
					G[ind] = (S[ind] == 0) ? 1 : 0;
			}
			else
				G[ind] = 0;
		}
		for(int j = word_in_str-1; j > tmp_w; --j)
		{
			int ind = word_in_str * i + j;
			quint16 val = S[ind];
			if(!val)
			{
				if((j+1) < word_in_str)
					G[ind] = (quint16(G[ind + 1]) == 1) ? 1 : 0;
				else
					G[ind] = (S[ind] == 0) ? 1 : 0;
			}
			else
				G[ind] = 0;
		}
	}
	return G;
}


bool BKOIMath::applySDToMask(const QVector<double>& in_sd, QByteArray& mask, quint64* nDead)
{
	if (mask.isEmpty())
	{
		mask.resize(in_sd.size());
		mask.fill(0);
	}
	else if (in_sd.length() != mask.length())
		return false;

	for (auto tup : boost::combine(in_sd, mask))
	{
		if (tup.get<0>() == 0.0)
		{
			tup.get<1>() = 1;
			if (nDead)
				(*nDead)++;
		}
	}

	return true;
}


bool BKOIMath::mergeMaskFromQ10Frame(QByteArray& mask, Q10File& added_file)
{
	if (!added_file.is_open())
		return false;

	if (mask.isEmpty())
	{
		mask.resize(added_file.get_mode()->n_pix);
		mask.fill(0);
	}
	else if (mask.length() != added_file.get_mode()->n_pix)
		return false;

	for (auto tup : boost::combine(mask, added_file.get_subframe(0)))
	{
		if (tup.get<1>() != 0)
			tup.get<0>() = 1;
	}
	return true;
}


//расчет "по гасящему"
bool BKOIMath::extinguishCalcNew(const QString& in_path, const QString& out_path, 
				const QStringList& et_files, QStringList& msg_list) const
{
	bool res = true;
	QDir dir(in_path);
	QStringList frames_list = dir.entryList(QStringList() << QString("*frame*_SPK.q10"),
													QDir::NoDotAndDotDot | QDir::Files);

	QStringList mask_list = dir.entryList(QStringList() << QString("*frame*_SPK_mask.bin"),
														QDir::NoDotAndDotDot | QDir::Files);
	if(et_files.isEmpty())
	{
		msg_list.push_back("Ошибка: отсутствуют эталонные кадры");
		return false;
	}

	if(frames_list.isEmpty())
	{
		msg_list.push_back("Ошибка: отсутствуют кадры ШПК");
		return false;
	}
	int n = frames_list.count();

	if(n != mask_list.count())
	{
		msg_list.push_back(QString("Ошибка: количество кадров темнового тока не совпадает " \
				"с количеством маскирующих кадров").arg(n).arg(mask_list.count()));
		return false;
	}

	VideoCadrInfo et_inf;
	QByteArray tmp_ba;
	if(!fileQ10ToVideoInf(et_files[0], tmp_ba, et_inf))
	{
		msg_list.push_back(QString("Ошибка чтения файла %1\n").arg(et_files[0]));
		return false;
	}

	QByteArray g_ba = calcG(et_inf.array_video);

	int q10_header_size = getQ10HeaderSize();

	//Запись гасящей в q10
	QFile g_file(out_path + "/G.q10");
	if(!g_file.open(QIODevice::WriteOnly))
	{
		msg_list.push_back(QString("Невозможно записать файл %1\n%2").arg(g_file.fileName())
																 .arg(g_file.errorString()));
		res = false;
	}
	else
	{
		QByteArray tmp_g_ba;
		int m = g_ba.count();
		tmp_g_ba.resize(m * 2 + q10_header_size);
		std::fill(tmp_g_ba.begin(), tmp_g_ba.end(), 0);
		for(int i = 0; i < m; ++i)
			tmp_g_ba[i*2 + q10_header_size] = g_ba[i];

		g_file.write(tmp_g_ba);
		g_file.close();
	}	
	QByteArray R;
	R.resize(g_ba.count() * 2 + q10_header_size);
	std::fill(R.begin(), R.end(), 0);

	int all_r_count = 0;
	for(int i = 0; i < n; ++i)
	{
		int r_count = 0;
		const QString& mask_fname = mask_list.at(i);
		
		bool ok = true;
		QString msg = "";
		QByteArray mask_ba = readFile(dir.absolutePath(), mask_fname, msg, ok);
		if(!msg.isEmpty())
			msg_list.push_back(msg);

		res &= ok;
		QString fname = in_path + "/" + frames_list[i];
		VideoCadrInfo s_inf;
		QByteArray tmp_ba;
		if (!fileQ10ToVideoInf(fname, tmp_ba, s_inf))
		{
			msg_list.push_back(QString("Ошибка чтения файла %1\n").arg(fname));
			return false;
		}
		int mark_count = std::count(mask_ba.begin(), mask_ba.end(), 1);
		msg = QString("Определение cохранности по \"гасящему\" для кадра %2\n").arg(fname);
		msg += QString("Количество маркируемых элементов %1\n")
						.arg(mark_count);

		for(int j = 0; j < s_inf.array_video.count(); ++j)
		{	
			if (!mask_ba[j] && (g_ba[j] != char(0x0)) && (s_inf.array_video[j] > 0))
			{
				//R[j*2 + q10_header_size] = 1;
				++r_count;
			}
		}
		/*QFile r_file(QString("%1/r_frame%2.q10").arg(out_path).arg(i+1, 5, 10, QChar('0')));
		if(!r_file.open(QIODevice::WriteOnly))
		{
			msg_list.push_back(QString("Невозможно записать файл %1\n%2").arg(r_file.fileName())
																		.arg(r_file.errorString()));
			
			res = false;
		}
		*/
		msg += QString("Сохранность по \"гасящему\" %1выполнена").arg(r_count ? "не " : "");
		msg_list.push_back(msg);
		/*
		r_file.write(R);
		r_file.close();*/
		all_r_count += r_count;
	}
	return all_r_count > 0 ? false : true;
}

#endif

