#pragma once

#include <QString> 

namespace CadrUnpacker
{
	bool unpack(const QString& f_in, const QString& mode, const QString& dest, QString& msgs);
};
