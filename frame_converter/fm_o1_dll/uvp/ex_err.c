/*
 ============================================================================
 Name        : 3.c
 Author      : ydv
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include	"kspo_osDef.h"

#include	"kspo_stdDef.h"
#include	"kspo_logDef.h"
#include	"kspo_errDef.h"

#include	"uvp_errDef.h"

int	f12()
{
	int	ret=-1;

	sp_testErr1st(ret, SP_UVP_GenERR, sp_mks("Example of sp_testErr1st; f12: parameter ret=%d", ret));

	return(sp_OK);
}


int	f1()
{
	int	ret=-1;

	ret=f12();
	sp_testErr(ret, SP_UVP_GenERR, sp_mks("Example of sp_testErr; f1: parameter ret=%d", ret));

	return(sp_OK);
}

int main (int argn , char** argv)
{
	int	ret=-1;
	int i;
	sp_TMS_t tms;

	sp_addErrV (&sp_ErrLst, &sp_ErrUVPLst);

	sp_getCTM(&tms);

	for (i = 0; i <= sp_LOGPRIORMAX; i++)
	{
		sp_outLogT(i, NULL, "Example of sp_outLogT without tms; log level=%d argn=%d", i, argn);
		sp_outLogT(i, &tms, "Example of sp_outLogT with tms; log level=%d argn=%d", i, argn);
		sp_outLog(i, "Example of sp_outLog; log level=%d argn=%d", i, argn);
		sp_testWarn1st(ret, i+SP_UVP_GenERR, sp_mks("Example of sp_testWarn1st; main: parameter i=%d", i));
	}

	ret=f1();
	sp_testErr(ret, SP_UVP_GenERR, sp_mks("Example of sp_testErr; main: parameters ret=%d i=%d", ret, i));

	return (sp_OK);
}
