#include "bkoi_inf_descriptor.h"
//#include "../frameReceiver.h"
#include <string>
#include <qtextcodec.h>
#include <qlinkedlist.h>

BKOIInfDescriptor::BKOIInfDescriptor()
{

}

bool BKOIInfDescriptor::setMode(QString mode)
{
	return frame_converter.setMode(mode);
}

bool BKOIInfDescriptor::checkVideoInfAndConvert(const QByteArray& ba, 
												QString& str, 
												QLinkedList<VideoCadrInfo*>& video_inf)
{
	frame_converter.setPSPRemoveFlag(false);
	bool res = frame_converter.CadrAnalysis(ba, str, KadrStruct::VIDEO_INF);
	foreach(auto val, video_inf)
		delete val;

	video_inf.clear();

	video_inf = frame_converter.getVideoInfVect();
	return res;
}

bool BKOIInfDescriptor::checkTextInf(const QByteArray& ba, QString& str, int flags)
{
	frame_converter.setPSPRemoveFlag(false);
	if(flags == 0)
		flags = TextInfo::KS_ALL_INF | TextInfo::IS_NULL_INF;

	return frame_converter.CadrAnalysis(ba, str, KadrStruct::TEXT_INF, flags);
}

bool BKOIInfDescriptor::checkR1(const QByteArray& ba, QString& str, int flags, QString REZHIM, QVector<BitStruct>& R1PointVector,
	QVector<QPair<quint16, quint16>>& XYPairVector)
{
	frame_converter.setPSPRemoveFlag(false);
	if (flags == 0)
		flags = TextInfo::KS_ALL_INF | TextInfo::IS_NULL_INF;

	return frame_converter.CadrAnalysisR1(ba, str, KadrStruct::TEXT_INF, flags, REZHIM, R1PointVector, XYPairVector);
}


bool BKOIInfDescriptor::checkAllAndConvert(const QByteArray& ba, 
											QString& str, 
											QLinkedList<VideoCadrInfo*>& video_inf)
{
	frame_converter.setPSPRemoveFlag(false);
	bool res = frame_converter.CadrAnalysis(ba, str, 
		KadrStruct::TEXT_INF | KadrStruct::VIDEO_INF, TextInfo::ALL_INF);

	foreach(auto val, video_inf)
		delete val;

	video_inf.clear();

	video_inf = frame_converter.getVideoInfVect();
	return res;
}

void BKOIInfDescriptor::switchFrameParams(const QString& type)
{
	const PictStruct* mode = frame_converter.getPictParams(type);
	if (!mode)
		return; // throw?

	bkoi_math.setFrameSize(mode->n_pix);
	bkoi_math.setWordsInStr(mode->string_length);
}

int BKOIInfDescriptor::calcDefect(const QVector<BKOI_D_val>& D, int d1, int d2, int d3, VideoCadrInfo* vci, QVector<BKOI_D_val>& Df)
{
	std::vector<quint16> tmp_vect;
	std::copy(vci->array_video.begin(), vci->array_video.end(), std::back_inserter(tmp_vect));
	int max_val = vci->array_video.count();
	for(auto itr(D.begin()), end(D.end()); itr != end; ++itr)
	{
		BKOI_D_val val;
		int imin = itr->x - d1, jmin = itr->y - d2;
		quint16 h= itr->A + d3;
		for(int i = itr->x - d1; i <=  itr->x + d1; ++i)
		{
			for(int j = itr->y - d2; j <= itr->y + d2; ++j)
			{
				int cur_ind = vci->count_number * i + j;
				int min_ind = vci->count_number * imin + jmin;
				if((cur_ind < 0) || (min_ind < 0) || (cur_ind >= max_val) || (min_ind >= max_val) )
					continue;
				quint16 cur_val = vci->array_video[cur_ind];
				quint16 min_val = vci->array_video[min_ind];
				if(cur_val < min_val)
				{
					imin = i;
					jmin = j;
					if(cur_val <= h)
						val = BKOI_D_val(imin, jmin, cur_val);
				}
			}
		}
		if(val.x >= 0)
			Df.push_back(val);
	} 
	
	return Df.count();
}

///Для новой методики
bool BKOIInfDescriptor::calcMath(const QString& path, const QString& et_path, const QString& type, 
								double m_delta, double sigma_delta,	const QByteArray& g_ba, 
								QStringList& err_list)
{
	bool res = false;
	try
	{
		QByteArray mask = g_ba;
		res = BKOIMath::calcGeneralMask(path, type, mask, err_list);
		bkoi_math.setFrameSize(mask.count());
		QDir dir(path);
		QStringList frames_list = dir.entryList(QStringList() << QString("*frame*_%1.q10").arg(type), 
																QDir::NoDotAndDotDot | QDir::Files);


		std::transform(frames_list.begin(), frames_list.end(), frames_list.begin(), 
								[path](const QString& str) 
								{return path + "/" + str;}
					  );
	
		QDir et_dir(et_path);
		QStringList et_list = et_dir.entryList(QStringList() << QString("*.q10"),
												QDir::NoDotAndDotDot | QDir::Files);

		std::transform(et_list.begin(), et_list.end(), et_list.begin(), 
								[et_path](const QString& str) 
								{return et_path + "/" + str;}
						  );


		res &= BKOIMath::calcGeneralMask(et_path, "", mask, err_list);

		QString msg = "";
		res &= bkoi_math.expectedValueSKONew(frames_list, et_list, m_delta, sigma_delta, mask, msg);
		err_list.push_back(msg);
	}
	catch(const std::exception& e)
	{
		err_list.push_back("\nОтладочная информация: исключение в BKOIInfDescriptor::calcMath" + QString(e.what()));
	}
	catch(...)
	{
		err_list.push_back("\nОтладочная информация: неизвестное исключение в BKOIInfDescriptor::calcMath");
	}
	return res;
}

int BKOIInfDescriptor::calcDefectNew(const QVector<BKOI_D_val>& D, const QString& path, 
					const QString& type, QStringList& msg_list, const QByteArray& g_ba)
{
	return bkoi_math.calcDefectNew(D, path, type, msg_list, g_ba);
}


bool BKOIInfDescriptor::extinguishCalcNew(const QString& in_path, const QString& out_path, 
				const QString& et_path, QStringList& msg_list) const
{
	QDir et_dir(et_path);
	QStringList et_list = et_dir.entryList(QStringList() << QString("*q10"),
															QDir::NoDotAndDotDot | QDir::Files);

	for(int i = 0; i < et_list.count(); ++i)
		et_list[i] = et_path + "/" + et_list[i];

	return bkoi_math.extinguishCalcNew(in_path, out_path, et_list, msg_list);
}