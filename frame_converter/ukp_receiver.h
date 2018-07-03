#pragma once

#include "ukp_data.h"

namespace ukp_data
{
	/**
	* \class TMCI_Array_Receiver
	* Приём массива ТМЦИ.
	*
	*/
	class TMCI_Array_Receiver 
	{
	public:
		virtual ~TMCI_Array_Receiver() {};
		virtual void Process(const TMCI_Array*) = 0;
		virtual void ProcessFrame(const TMCI_Frame_base*) = 0;
	};

	/**
	* \class Ukp_Dispatcher
	* Диспетчер УКП.
	*
	*/
	class Ukp_Dispatcher 
	{
	public:
		static const int ARRAY_SIZE = 0x500; // размер блока слов с сообщениями
		static const int ARRAY_FRAMES = 5; // число сообщений в одной пачке
		Ukp_Dispatcher() : array_size(ARRAY_SIZE)
		{}
		/**
		*	\brief Установить размер массива
		*
		*	
		*/
		void setArraySize(int array_size)
		{
			this->array_size = array_size;
		}
		/**
		*  \brief Зарегистрировать приёмник
		*
		*
		*/
		void RegisterReceiver(TMCI_Array_Receiver* pReceiver)
		{
			receivers.append(pReceiver);
		}
		/**
		*  \brief Установка блок данных
		*
		*
		*/
		void AddDataBlock(const QVariantList& block);

	private:
		QList<TMCI_Array_Receiver*> receivers;
		int array_size;
		void ProcessBlock(QVariantList block);
	};
}