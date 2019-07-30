#include "ukp_receiver.h"

#include <exception>

void ukp_data::Ukp_Dispatcher::AddDataBlock(const QVariantList& block)
{
	if (block.size() != ARRAY_SIZE)
		throw std::logic_error("Invalid block size!");

	ProcessBlock(block);
}

void ukp_data::Ukp_Dispatcher::ProcessBlock(QVariantList block)
{
	if (!TMCI_Array::Peek(block))
	{
		throw std::logic_error("Peek failed, invalid data block!");
	}

	for (int i = 0; i < ARRAY_FRAMES; ++i)
	{
		if (!TMCI_Array::Peek(block)) 
			throw std::logic_error("Frame header is missing!");

		int endPos = 0;
		TMCI_Array arr(block, endPos);

		for (auto it = receivers.begin(); it != receivers.end(); ++it)
		{
			(*it)->Process(&arr);

			const auto& frames = arr.GetFrames();
			for (auto msg = frames.constBegin(); msg != frames.constEnd(); ++msg)
			{
				(*it)->ProcessFrame(*msg);
			}
		}

		block.erase(block.begin(), block.begin() + endPos);
	}

#ifdef TMCI_DEBUG
	std::cout << "GARBAGE SIZE: " << block.length() << std::endl;
#endif // TMCI_DEBUG
}
