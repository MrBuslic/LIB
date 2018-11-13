#pragma once

#include <QString> 
#include "CadrInfo.h"

namespace CadrUnpacker
{
	bool unpack(const QString& fname, const PictStruct* const pMode, const QString& dest, QString& msgs);	
};
