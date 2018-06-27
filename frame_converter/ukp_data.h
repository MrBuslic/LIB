/**
*\file ukp_data.h
* Файл структуры данных УКП
*/

#pragma once

#include <cstdint>
#include <functional>
#include <algorithm>
#include <iterator>
#include <QVariantList>


namespace ukp_data
{
	typedef QList<uint16_t> UKP_WORDS;

	template<typename T>
	static void ConvertBuffer(QVariantList::const_iterator& _begin, 
		QVariantList::const_iterator& _end, T dest)
	{
		std::transform(_begin, _end, dest, 
			std::bind(&QVariant::toUInt, std::placeholders::_1, nullptr));		
	};

	static const int FRAME_HEADER_WORDS = 1;
	union FrameHeader
	{
		struct  
		{
			uint16_t Dl   : 6; // длина  ТМ-кадра  в 16-разрядных  словах,  включая управляющее слово
			uint16_t NM   : 9; // номер ТМ-кадра
			uint16_t flag : 1; // 1 - "Именованный массив", 0 - "Адресный  массив"
		};
		uint16_t raw_data;
	};
	static_assert(sizeof(FrameHeader) == sizeof(uint16_t) * FRAME_HEADER_WORDS, "Failed on FrameHeader!");


	/**
	* \class TMCI_Frame_base
	* Кадр ТМЦИ.
	*
	*/
	class TMCI_Frame_base
	{
	protected:
		FrameHeader header;
		UKP_WORDS data;

	public:
		/**
		* \property ~TMCI_Frame_base()
		* деструктор
		*/
		virtual ~TMCI_Frame_base() {};
		/**
		* \property const FrameHeader& GetDescr()
		* Дескриптор
		*/
		const FrameHeader& GetDescr() const
		{
			return header;
		}
		/**
		* \property const UKP_WORDS& GetData()
		* Получить данные
		*/
		const UKP_WORDS& GetData() const 
		{	
			return data; 
		};
	};

	/**
	* \class TMCI_Frame_Named
	* Имя кадра ТМЦИ.
	*
	*/
	class TMCI_Frame_Named : public TMCI_Frame_base
	{
		static const int DATA_LEN_MIN = 2;
		static const int DATA_LEN_MAX = 63;

	public:

		TMCI_Frame_Named(FrameHeader _header, QVariantList::const_iterator& dataItr);;
	};

	/**
	* \class TMCI_Frame_Addr
	* Адрес кадра ТМЦИ.
	*
	*/
	class TMCI_Frame_Addr : public TMCI_Frame_base
	{
		static const int ADDR_INFO_WORDS = 1;
		static const int DATA_LEN_MIN = 5;
		static const int DATA_LEN_MAX = 63;

		union AddrInfo
		{
			struct 
			{
				uint16_t P  : 1; // очередность  адресного  массива,  если =  "1" последняя порция адресного массива, 0 не последняя.
				uint16_t CM : 15; // смещение  адреса  А  от  начального  адреса
			};
			uint16_t raw_data;
		};
		static_assert(sizeof(AddrInfo) == sizeof(uint16_t) * ADDR_INFO_WORDS, "Failed on AddrInfo!");

		static const int ADDR_WORDS = 2;
		union Address
		{
			uint32_t address;
			uint16_t raw_data[ADDR_WORDS];
		};
		static_assert(sizeof(Address) == sizeof(uint16_t) * ADDR_WORDS, "Failed on Address!");

	public:
		TMCI_Frame_Addr(FrameHeader _header, QVariantList::const_iterator& dataItr);;

		uint32_t address;
		AddrInfo addr_info;
	};

	/**
	* \class TMCI_Array
	* Массив ТМЦИ.
	*
	*/
	class TMCI_Array
	{
	public:
		typedef QList<TMCI_Frame_base*> FRAME_LIST;
	private:
		static const uint16_t HEADER_MAGIC = 0x9C3E;
		static const int HEADER_SIZE = 5; // in words

#pragma pack(push, 1)
		union ArrayHeader 
		{
			struct 
			{
				uint16_t signature;
				uint8_t NKA;          //номер КА
				uint8_t NAB;          //номер абонента БКУ (номер ВМ) сформировавшего ТМЦИ
				uint8_t SizePack;     //длина пакета в 16-разрядных словах, без учета стартовой последовательности, максимальная длина 127 слов
				uint8_t NTMCI;        //циклический порядковый номер пакета
				uint32_t TIME;
			};
			uint16_t raw_data[HEADER_SIZE];

			static bool Peek(QVariantList::const_iterator& itr);
			ArrayHeader();
			ArrayHeader(QVariantList::const_iterator& it);
		};
#pragma pack(pop)
		static_assert(sizeof(ArrayHeader) == HEADER_SIZE * sizeof(uint16_t), "Wrong size of ArrayHeader!");

		ArrayHeader header;
		FRAME_LIST frames;
		int latestOffset;
		uint16_t targetChecksum;
		/**
		* \property ReadNextFrame(QVariantList::const_iterator& srcItr);
		* Читать следующий кадр
		*/
		void ReadNextFrame(QVariantList::const_iterator& srcItr);

	public:
		/**
		* Конструктор массива ТМЦИ.
		*	\param[in] src -- Массив данных
		*	\param[in] currentPosition -- Текущуя позицию;
		*/
		TMCI_Array(const QVariantList& src, int& currentPosition);
		/**
		* Деструктор массива ТМЦИ.
		*/
		~TMCI_Array();
		static bool Peek(const QVariantList& src);
		const FRAME_LIST& GetFrames() const;
	};

};
