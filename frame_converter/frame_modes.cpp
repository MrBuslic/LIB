#include "frame_modes.h"

const FrameMode
	dummy{	"",		"",			-1,		-1,		0,	0,				FrameMode::INVALID},
	spk{	"ШПК",	"SPK",		2038,	4608,	1,	2038 * 4608,	FrameMode::SPK },
	upk{	"УПК",	"UPK",		1528,	4608,	1,	1528 * 4608,	FrameMode::UPK },
	fkpch{	"ФКПЧ",	"FKPCH",	489,	1328,	8,	489 * 1328,		FrameMode::FKPCH };

const QMap<QString, const FrameMode*> name2mode({
	{ "УПК", &upk },
	{ "ШПК", &spk },
	{ "ФКПЧ", &fkpch },
});

const QMap<QString, const FrameMode*> latname2mode({
	{ "UPK", &upk },
	{ "SPK", &spk },
	{ "SHPK", &spk },
	{ "FKPCH", &fkpch },
});

const QMap<FrameMode::FRAME_MODES, const FrameMode*> enum2mode({
	{ FrameMode::SPK, &spk },
	{ FrameMode::UPK, &upk },
	{ FrameMode::FKPCH, &fkpch },
});

const FrameMode* const frame_modes[]{
	&dummy, &spk, &upk, &fkpch
};

const FrameMode& GetFrameModeParams(const QString& name)
{
	if (name2mode.constFind(name) != name2mode.cend())
		return *name2mode[name];

	if (latname2mode.constFind(name) != latname2mode.cend())
		return *latname2mode[name];

	throw std::invalid_argument("Неверное название режима!");
}


const FrameMode& GetFrameModeParams(const FrameMode::FRAME_MODES mode)
{
	if (enum2mode.constFind(mode) != enum2mode.cend())
		return *enum2mode[mode];

	throw std::invalid_argument("Неверный тип режима!");
}


bool GetFrameModeParams(const QString& name, FrameMode const** dest)
{
	try
	{
		const FrameMode& mode = GetFrameModeParams(name);
		*dest = &mode;
		return true;
	}
	catch (const std::exception&)
	{
		*dest = nullptr;
		return false;
	}
}


bool GetFrameModeParams(const FrameMode::FRAME_MODES emode, FrameMode const** dest)
{
	try
	{
		const FrameMode& mode = GetFrameModeParams(emode);
		*dest = &mode;
		return true;
	}
	catch (const std::exception&)
	{
		*dest = nullptr;
		return false;
	}
}
