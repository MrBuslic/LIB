#pragma once

#include <QString>
#include <QMap>

struct FrameMode
{
	enum FRAME_MODES {INVALID = 0, SHPK = 1, SPK = 1, UPK, FKPCH};
	const QString cyr_name;
	const QString name;
	const int string_count, col_count;
	const int n_subframes;
	const int n_pix;
	const FRAME_MODES mode;
};

extern const FrameMode* const frame_modes[];

const FrameMode& GetFrameModeParams(const QString& name);
bool GetFrameModeParams(const QString& name, FrameMode const** dest);
