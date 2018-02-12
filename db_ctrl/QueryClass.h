#ifndef QUERYCLASS_H
#define QUERYCLASS_H

#include <QString>
#include <vector>

struct queryStruct
{
	queryStruct(QString _MSK1 = "", QString _MSK2 = "", QString _BT1 = "", QString _BT2 = "", QString _UTC1 = "",
	QString _UTC2 = "", QString _diffBT1 = "", QString _diffBT2 = "", QString _addr = "",
	QString _paddr = "", QString _countSD = "", QString _OK = "", QString _SD = "", QString _CW = "",
	QString _AW = "", QString _KU_SPOBU = "", QString _KS_KPI2 = "", bool _MMKO1 = true, bool _MMKO2 = true,
	bool _LMKO1 = true, bool _LMKO2 = true, bool _format1 = true, bool _format2 = true, bool _format3 = false,
	bool _mode1 = false, bool _mode2 = false, bool _mode3 = false,
	QString _signalTM1 = "", QString _signalTM2 = "", QString _nameTM = "",	QString _signalValue1 = "",	QString _signalValue2 = "",
	QString _numberTM1 = "", QString _numberTM2 = "", QString _measuredValue1 = "",	QString _measuredValue2 = "",
	QString _calculatedValue1 = "", QString _calculatedValue2 = "",	QString _metka = "", QString _nStartFrame = "",
	QString _nEndFrame = "", QString _nStartString = "", QString _nEndString = "", QString _information = "")
	: MSK1(_MSK1), MSK2(_MSK2), BT1(_BT1), BT2(_BT2), UTC1(_UTC1), UTC2(_UTC2), diffBT1(_diffBT1), diffBT2(_diffBT2),
	addr(_addr), paddr(_paddr), countSD(_countSD), OK(_OK), SD(_SD), CW(_CW), AW(_AW), KU_SPOBU(_KU_SPOBU), KS_KPI2(_KS_KPI2),
	MMKO1(_MMKO1), MMKO2(_MMKO2), LMKO1(_LMKO1), LMKO2(_LMKO2), format1(_format1), format2(_format2), format3(_format3),
	mode1(_mode1), mode2(_mode2), mode3(_mode3), signalTM1(_signalTM1), signalTM2(_signalTM1), nameTM(_nameTM), signalValue1(_signalValue1),
	signalValue2(_signalValue2), numberTM1(_numberTM1), numberTM2(_numberTM2), measuredValue1(_measuredValue1), measuredValue2(_measuredValue2),
	calculatedValue1(_calculatedValue1), calculatedValue2(_calculatedValue2), metka(_metka), nStartFrame(_nStartFrame), nEndFrame(_nEndFrame),
	nStartString(_nStartString), nEndString(_nEndString), information(_information)
	{}
	QString MSK1 = "";
	QString MSK2 = "";
	QString BT1 = "";
	QString BT2 = "";
	QString UTC1 = "";
	QString UTC2 = "";
	QString diffBT1 = "";
	QString diffBT2 = "";
	QString addr = "";
	QString paddr = "";
	QString countSD = "";
	QString OK = "";
	QString SD = "";
	QString CW = "";
	QString AW = "";
	QString KU_SPOBU = "";
	QString KS_KPI2 = "";
	bool MMKO1 = true;
	bool MMKO2 = true;
	bool LMKO1 = true;
	bool LMKO2 = true;
	bool format1 = true;
	bool format2 = true;
	bool format3 = false;

	bool mode1 = false;
	bool mode2 = false;
	bool mode3 = false;

	QString signalTM1 = "";
	QString signalTM2 = "";
	QString nameTM = "";
	QString signalValue1 = "";
	QString signalValue2 = "";

	QString numberTM1 = "";
	QString numberTM2 = "";
	QString measuredValue1 = "";
	QString measuredValue2 = "";
	QString calculatedValue1 = "";
	QString calculatedValue2 = "";
	QString metka = "";
	QString nStartFrame = "";
	QString nEndFrame = "";
	QString nStartString = "";
	QString nEndString = "";
	QString information = "";
};

class QueryClass
{
public:
	QueryClass();
	~QueryClass();

//public slots:
//private:
};

#endif // QUERYCLASS_H