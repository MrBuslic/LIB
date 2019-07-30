#include "ukp_data.h"

#include <iostream>
#include <iomanip>
#include <numeric>
#include <exception>
#include <cassert>


ukp_data::TMCI_Frame_Named::TMCI_Frame_Named(FrameHeader _header, QVariantList::const_iterator& dataItr)
{
	header = _header;
	if ((header.Dl > DATA_LEN_MAX) || (header.Dl < DATA_LEN_MIN))
		throw std::out_of_range("Dl field is out of range!");

	int dataSize = header.Dl - FRAME_HEADER_WORDS; // минус заголовок
	QVariantList::const_iterator tmp_itr = dataItr + dataSize;
	ConvertBuffer(dataItr, tmp_itr, std::back_inserter(data));
	std::advance(dataItr, dataSize);
}

ukp_data::TMCI_Frame_Addr::TMCI_Frame_Addr(FrameHeader _header, QVariantList::const_iterator& dataItr)
{
	header = _header;
	if ((header.Dl > DATA_LEN_MAX) || (header.Dl < DATA_LEN_MIN))
		throw std::out_of_range("Dl field is out of range!");

	Address addrBuf;
	QVariantList::const_iterator tmp_itr = dataItr + ADDR_WORDS;
	ConvertBuffer(dataItr, tmp_itr, &(addrBuf.raw_data[0]));
	std::advance(dataItr, ADDR_WORDS);
	address = addrBuf.address;

	addr_info.raw_data = dataItr->toUInt();
	++dataItr;

	int dataSize = header.Dl - ADDR_INFO_WORDS - ADDR_WORDS - FRAME_HEADER_WORDS; // минус заголовок, адрес и флаги
	tmp_itr = dataItr + dataSize;
	ConvertBuffer(dataItr, tmp_itr, std::back_inserter(data));
	std::advance(dataItr, dataSize);
}

ukp_data::TMCI_Array::ArrayHeader::ArrayHeader(QVariantList::const_iterator& it)
{
	if (!Peek(it))
		throw std::logic_error("Invalid header!");

	QVariantList::const_iterator tmp_itr = it + HEADER_SIZE;
	ConvertBuffer(it, tmp_itr, &raw_data[0]);

#ifdef TMCI_DEBUG
	std::cout << "internals: " << std::hex << std::endl;
	std::cout << "this-> signature : " << int(this->signature) << std::endl;
	std::cout << "this-> NAB       : " << int(this->NAB) << std::endl;
	std::cout << "this-> NKA       : " << int(this->NKA) << std::endl;
	std::cout << "this-> NTMCI     : " << int(this->NTMCI) << std::endl;
	std::cout << "this-> SizePack  : " << int(this->SizePack) << std::endl;
	std::cout << "this-> TIME      : " << int(this->TIME) << std::endl;			
#endif // TMCI_DEBUG

	std::advance(it, HEADER_SIZE);
}

ukp_data::TMCI_Array::ArrayHeader::ArrayHeader()
{
	memset(&raw_data[0], 0, sizeof(uint16_t) * HEADER_SIZE);
}

bool ukp_data::TMCI_Array::ArrayHeader::Peek(QVariantList::const_iterator& itr)
{
	return (itr->toUInt() == HEADER_MAGIC);
}

const ukp_data::TMCI_Array::FRAME_LIST& ukp_data::TMCI_Array::GetFrames() const
{
	return frames;
}

bool ukp_data::TMCI_Array::Peek(const QVariantList& src)
{
	if (src.length() < HEADER_SIZE)
		return false;

	QVariantList::const_iterator currentIt = src.begin();
	if (!ArrayHeader::Peek(currentIt))	 // проверяем сигнатуру 
		return false;
	//throw std::logic_error("Broken packet sequence!");

	ArrayHeader header = ArrayHeader(currentIt); // вычитываем сигнатуру и заголовок полностью
	if (src.length() < header.SizePack + 1) 
		return false;

	return true;
}

ukp_data::TMCI_Array::~TMCI_Array()
{
	for (auto it = frames.begin(); it != frames.end(); ++it)
	{
		delete *it;
	}
}

ukp_data::TMCI_Array::TMCI_Array(const QVariantList& src, int& currentPosition) : latestOffset(0), targetChecksum(0)
{
	if (currentPosition > src.length())
		throw std::out_of_range("Out of array!");

	QVariantList::const_iterator startIt, currentIt; // начало блока данных и его конец 
	startIt = currentIt = src.begin();
	std::advance(currentIt, currentPosition);		// начинаем работать с указанного смещения
	std::advance(startIt, currentPosition + 1);

	if (!ArrayHeader::Peek(currentIt))	 // проверяем сигнатуру 
		throw std::logic_error("Broken packet sequence!");

	header = ArrayHeader(currentIt); // вычитываем сигнатуру и заголовок полностью
	latestOffset += HEADER_SIZE;

	while (latestOffset < header.SizePack) 
	{
		ReadNextFrame(currentIt);
	};
	// после чтения кадров должны оказаться ровно в конце блока
	//assert(latestOffset == header.SizePack);
	if (latestOffset != header.SizePack)
		throw std::out_of_range("Ошибка в длине кадра!");

	targetChecksum = currentIt->toUInt();
	uint16_t myChecksum = std::accumulate(startIt, currentIt, 0, 
		[](const uint16_t init, const QVariant& var) -> uint16_t
	{
		return init + static_cast<uint16_t>(var.toUInt());
	}
	);

	if (myChecksum != targetChecksum)
		throw std::logic_error("Checksum verification failed!");

#ifdef TMCI_DEBUG
	std::cout << "CRC OK: " << myChecksum << std::endl;
#endif // TMCI_DEBUG

	++latestOffset;
	++currentIt;

	currentPosition += latestOffset;
}

void ukp_data::TMCI_Array::ReadNextFrame(QVariantList::const_iterator& srcItr)
{
#ifdef TMCI_DEBUG
	std::cout << "reading a frame!" << std::endl;
#endif // TMCI_DEBUG

	FrameHeader fheader;
	fheader.raw_data = srcItr->toUInt();
	++srcItr;

#ifdef TMCI_DEBUG
	std::cout << "header RAW      : " << int(fheader.raw_data) << std::endl;
	std::cout << "header flag     : " << int(fheader.flag) << std::endl;
	std::cout << "header Dl       : " << int(fheader.Dl) << std::endl;
	std::cout << "header NM       : " << int(fheader.NM) << std::endl;
#endif // TMCI_DEBUG

	if (fheader.flag)
		frames.append(new TMCI_Frame_Named(fheader, srcItr));
	else 
		frames.append(new TMCI_Frame_Addr(fheader, srcItr));

	latestOffset += fheader.Dl;
	//assert(latestOffset <= header.SizePack);
	if (latestOffset > header.SizePack)
		throw std::out_of_range("Выход за пределы кадра!");
}
