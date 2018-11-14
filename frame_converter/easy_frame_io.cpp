#include "easy_frame_io.h"
#include <cassert>


bool FrameFile::prepare_file(bool canCreate)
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

qint32 Q10File::get_string_length() const
{
	if (!p_header_data)
	{
		if (!pic_mode)
			return 0;
		else
			return pic_mode->string_length;
	}

	Q10Header* pHeader = reinterpret_cast<Q10Header*>(p_header_data);
	return pHeader->Coor_frag.string_len;
}

qint32 Q10File::get_string_count() const
{
	if (!p_header_data)
	{
		if (!pic_mode)
			return 0;
		else
			return pic_mode->string_count;
	}

	Q10Header* pHeader = reinterpret_cast<Q10Header*>(p_header_data);
	return pHeader->Coor_frag.string_count;
}

void Q10File::init_header()
{
	assert(p_header_data);
	Q10Header* pHeader = reinterpret_cast<Q10Header*>(p_header_data);
	memset(pHeader, 0, sizeof(Q10Header));
	pHeader->Coor_frag.string_count = pic_mode->string_count;
	pHeader->Coor_frag.string_len = pic_mode->string_length;
}

bool Q10File::check_data() const
{
	throw std::logic_error("The method or operation is not implemented.");
}

qint32 MapFile::get_string_length() const
{
	if (!p_header_data)
	{
		if (!pic_mode)
			return 0;
		else
			return pic_mode->string_length;
	}

	MapHeader* pHeader = reinterpret_cast<MapHeader*>(p_header_data);
	return pHeader->string_len;
}

qint32 MapFile::get_string_count() const
{
	if (!p_header_data)
	{
		if (!pic_mode)
			return 0;
		else
			return pic_mode->string_count;
	}

	MapHeader* pHeader = reinterpret_cast<MapHeader*>(p_header_data);
	return pHeader->string_count;
}

void MapFile::init_header()
{
	assert(p_header_data);
	MapHeader* pHeader = reinterpret_cast<MapHeader*>(p_header_data);
	memset(pHeader, 0, sizeof(MapHeader));
	pHeader->string_count = pic_mode->string_count;
	pHeader->string_len = pic_mode->string_length;
}

bool MapFile::check_data() const
{
	throw std::logic_error("The method or operation is not implemented.");
}
