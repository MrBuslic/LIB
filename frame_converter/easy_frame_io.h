#pragma once

#include <QString> 
#include <QFile>
#include <boost/range/as_array.hpp>
#include "CadrInfo.h"


class FrameFile
{
public:
	virtual ~FrameFile()
	{
		close();
	}

	FrameFile(const FrameFile&) = delete;

	virtual bool is_open()
	{
		return file.isOpen() && p_header_data && p_image_data;
	}

	virtual void close()
	{
		if (file.isOpen())
		{
			p_image_data = p_header_data = nullptr;
			file.close();
		}
	}

	virtual bool open(bool canCreate = false)
	{
		return prepare_file(canCreate);
	}

	const PictStruct* const get_mode() const
	{
		return pic_mode;
	}

	virtual qint32 get_n_elements() const
	{
		return get_single_frame_npix() * get_n_subframes();
		//return pic_mode->n_pix * pic_mode->kadr_count;
	}

	virtual qint32 get_string_length() const = 0;
	virtual qint32 get_string_count() const = 0;
	virtual qint32 get_n_subframes() const
	{
		if (n_fragments)
			return n_fragments;
		
		if (pic_mode)
			return pic_mode->kadr_count;
		
		return 0; // shouldn't happen
	}

protected:
	FrameFile(const QString& fname, const PictStruct* const pMode = nullptr)
		: pic_mode{ pMode }, p_header_data{ nullptr }, p_image_data{ nullptr }, was_created{ false }, file_data_size{ 0 }, n_fragments{ 0 }
	{
		file.setFileName(fname);
	}

	virtual bool prepare_file(bool canCreate);

	virtual qint64 get_header_size() const = 0;
	virtual qint32 get_element_size() const = 0;
	virtual qint64 get_single_frame_npix() const
	{
		return get_string_length() * get_string_count();
	}

	virtual qint64 get_data_size() const
	{
		return get_n_elements() * get_element_size();
	}

	virtual void init_header() = 0;
	virtual bool check_header() const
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

class Q10File : public FrameFile
{
public:
	Q10File(const QString& fname, const PictStruct* const pMode = nullptr)
		: FrameFile(fname, pMode) {};

	typedef quint16 DataElement;
	typedef boost::iterator_range<DataElement*> DataRange;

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
	};
#pragma pack(pop)
	static_assert(sizeof(Q10File::Q10Header) == 48, "Wrong size of q10 file header struct!");

	virtual qint32 get_string_length() const override;
	virtual qint32 get_string_count() const override;

protected:
	qint64 get_header_size() const override
	{
		return sizeof(Q10Header);
	}
	qint32 get_element_size() const override
	{
		return sizeof(DataElement);
	}
	//qint64 get_data_size() const override;

	void init_header() override;
};

class MapFile : public FrameFile
{
public:
	MapFile(const QString& fname, const PictStruct* const pMode = nullptr)
		: FrameFile(fname, pMode) {};

	typedef float DataElement;
	typedef boost::iterator_range<DataElement*> DataRange;

	DataRange get() const
	{
		return DataRange(get_data_ptr(), get_data_ptr() + get_n_elements());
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

#pragma pack(push, 1)
	struct MapHeader
	{
		quint32 string_len;
		quint32 string_count;
	};
#pragma pack(pop)
	static_assert(sizeof(MapFile::MapHeader) == 8, "Wrong size of map file header struct!");

	virtual qint32 get_string_length() const override;
	virtual qint32 get_string_count() const override;

protected:
	qint64 get_header_size() const override
	{
		return sizeof(MapHeader);
	}

	qint32 get_element_size() const override
	{
		return sizeof(DataElement);
	}

	//qint64 get_data_size() const override;

	void init_header() override;

	qint32 get_n_subframes() const override
	{
		return 1;
	}
};
