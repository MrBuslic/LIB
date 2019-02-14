#pragma once

#include <QString> 
#include <QFile>
#include <boost/range/as_array.hpp>
#include "CadrInfo.h"

template<typename HeaderStructT, typename DataElementT>
class FrameFile
{
public:
	typedef HeaderStructT HeaderStruct;
	typedef DataElementT DataElement;
	typedef boost::iterator_range<DataElement*> DataRange;

	~FrameFile()
	{
		close();
	}

	FrameFile(const FrameFile&) = delete;

	bool is_open()
	{
		return file.isOpen() && p_header_data && p_image_data;
	}

	void close()
	{
		if (file.isOpen())
		{
			p_image_data = p_header_data = nullptr;
			file.close();
		}
	}

	bool open(bool canCreate = false)
	{
		return prepare_file(canCreate);
	}

	const PictStruct* const get_mode() const
	{
		return pic_mode;
	}

	qint64 get_header_size() const
	{
		return sizeof(HeaderStruct);
	}

	void init_header()
	{
		assert(p_header_data);
		HeaderStruct* pHeader = reinterpret_cast<HeaderStruct*>(p_header_data);
		pHeader->init(pic_mode->string_count, pic_mode->string_length);
	}

	qint32 get_n_elements() const
	{
		return get_single_frame_npix() * get_n_subframes();
		//return pic_mode->n_pix * pic_mode->kadr_count;
	}

	qint32 get_string_length() const
	{
		if (p_header_data)
			return reinterpret_cast<HeaderStruct*>(p_header_data)->get_string_length();

		if (pic_mode)
			return pic_mode->string_length;

		return 0;
	}

	qint32 get_string_count() const
	{
		if (p_header_data)
			return reinterpret_cast<HeaderStruct*>(p_header_data)->get_string_count();

		if (pic_mode)
			return pic_mode->string_count;

		return 0;
	}

	qint32 get_n_subframes() const
	{
		if (n_fragments)
			return n_fragments;
		
		if (pic_mode)
			return pic_mode->kadr_count;
		
		return 0; // shouldn't happen
	}

	qint32 get_element_size() const
	{
		return sizeof(DataElement);
	}

	DataRange get() const
	{
		return boost::make_iterator_range(get_data_ptr(), get_data_ptr() + get_n_elements());
		//return DataRange(get_data_ptr(), get_data_ptr() + get_n_elements());
	}

	DataRange get_subframe(const quint32 iFrame) const
	{
		if (iFrame > n_fragments)
			throw std::out_of_range("Invalid subframe idx!");

		DataElement* frames_start = get_data_ptr();
		const qint64 subframe_pix = get_single_frame_npix();
		return DataRange(frames_start + subframe_pix * iFrame, frames_start + subframe_pix * (iFrame + 1));
	}

	DataElement* get_data_ptr() const
	{
		return reinterpret_cast<DataElement*>(p_image_data);
	}

	DataElement* get_subframe_data_ptr(const quint32 iFrame) const
	{
		return get_subframe(iFrame).begin();
	}

	FrameFile(const QString& fname, const PictStruct* const pMode = nullptr)
		: pic_mode{ pMode }, p_header_data{ nullptr }, p_image_data{ nullptr }, was_created{ false }, file_data_size{ 0 }, n_fragments{ 0 }
	{
		file.setFileName(fname);
	}

protected:
	bool prepare_file(bool canCreate)
	{
		qint64 valid_size = pic_mode ? get_header_size() + get_data_size() : 0;

		if (file.exists())
		{
			if (valid_size && (file.size() != valid_size))
				return false;

			if (!file.open(QIODevice::ReadWrite))
				return false;

			was_created = false;
		}
		else
		{
			if (!canCreate || !pic_mode)
				return false;

			if (!file.open(QIODevice::ReadWrite))
				return false;

			assert(valid_size != 0);
			file.resize(valid_size);
			was_created = true;
		}

		p_header_data = file.map(0, get_header_size());
		if (was_created)
			init_header();

		if (!check_header())
			return false;

		qint64 file_pix_data_len = file.size() - get_header_size();
		qint64 single_frame_data_len = get_single_frame_npix() * get_element_size();
		if (file_pix_data_len % single_frame_data_len)
			return false; // у кадра есть "хвост" 

		n_fragments = file_pix_data_len / single_frame_data_len;
		if ((n_fragments != 1) && (n_fragments != 8))
			return false;

		p_image_data = file.map(get_header_size(), file_pix_data_len);
		return true;
	}

	qint64 get_single_frame_npix() const
	{
		return get_string_length() * get_string_count();
	}

	qint64 get_data_size() const
	{
		return get_n_elements() * get_element_size();
	}

	bool check_header() const
	{
		if (!pic_mode)
			return (get_string_count() && get_string_length());

		return ((get_string_count() == pic_mode->string_count) && (get_string_length() == pic_mode->string_length));
	}

	QString filename;
	const PictStruct* const pic_mode;
	QFile file;

	qint64 file_data_size;
	qint32 n_fragments;

	uchar* p_header_data;
	uchar* p_image_data;
	bool was_created;
};

#pragma pack(push, 1)
struct Q10Header
{
	struct Coor_frag_t
	{
		quint32 string_count; // количество строк фрагмента
		quint32 string_len; // количество столбцов фрагмента
		quint32 Nstr_VL_fr; // номер строки для верхнего левого угла фрагмента
		quint32 Ncol_VL_fr; // номер столбца для верхнего левого угла фрагмента
		quint8 flag_u; // признак перенацеливания УПК
		quint16 Nstr_c; // номер строки в кадре ШПК для центрального элемента кадра УПК
		quint16 Ncol_с; // номер столбца в кадре ШПК для центрального элемента кадра УПК
		qreal Ug_pov; // угол поворота кадра УПК относительно кадра ШПК
	};

	struct T_sev_t
	{
		quint16 Y, M, D, h, m;
		qreal s;
	};

	quint8 P_SZK;
	Coor_frag_t Coor_frag;
	T_sev_t T_sev;


	void init(qint32 string_count_, qint32 string_len_)
	{
		memset(this, 0, sizeof(*this));
		Coor_frag.string_count = string_count_;
		Coor_frag.string_len = string_len_;
	}

	qint32 get_string_length() const
	{
		return Coor_frag.string_len;
	}

	qint32 get_string_count() const
	{
		return Coor_frag.string_count;
	}
};
#pragma pack(pop)
static_assert(sizeof(Q10Header) == 48, "Wrong size of q10 file header struct!");


#pragma pack(push, 1)
struct MapHeader
{
	quint32 string_len;
	quint32 string_count;


	void init(qint32 string_count_, qint32 string_len_)
	{
		memset(this, 0, sizeof(*this));
		string_count = string_count_;
		string_len = string_len_;
	}

	qint32 get_string_length() const
	{
		return string_len;
	}

	qint32 get_string_count() const
	{
		return string_count;
	}
};
#pragma pack(pop)
static_assert(sizeof(MapHeader) == 8, "Wrong size of map file header struct!");


typedef FrameFile<Q10Header, quint16> Q10File;

class MapFile : public FrameFile<MapHeader, float>
{
public:
	MapFile(const QString& fname, const PictStruct* const pMode = nullptr) : FrameFile(fname, pMode) { };
protected:
	qint32 get_n_subframes() const
	{
		return 1;
	}
};
