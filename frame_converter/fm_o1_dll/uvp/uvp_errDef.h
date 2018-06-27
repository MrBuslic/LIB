/*
 * uvp_errDef.h
 *
 */

#ifndef _KOOI_ERR_DEF_H_
#define _KOOI_ERR_DEF_H_

#include "kspo_errDef.h"
#include "kspo_osDef.h"
#include "kspo_stdDef.h"
#include "kspo_logDef.h"


/*
**	Error codes
**
*/
#define		SP_KOOI_VCODE	3
#define		SP_KOOI_EMAXNUM	4
#define		SP_KOOI_ERRBASE	(SP_KOOI_VCODE * sp_ErrVMaxSIZE)
#define		SP_KOOI_NoERR	(0+SP_KOOI_ERRBASE)
#define		SP_KOOI_UnkERR	(1+SP_KOOI_ERRBASE)
#define		SP_KOOI_GenERR	(2+SP_KOOI_ERRBASE)

/*
**	Error volumes
**
*/

#ifdef _GLOB_DEF
sp_ErrV_t 	SPO_KOOI_EV 		=	{ SP_KOOI_VCODE, SP_KOOI_EMAXNUM, "OOI_KOOI:" };
sp_ErrC_t	SPO_KOOI_EC []	=	{
											{SP_KOOI_NoERR, "OK"},
											{SP_KOOI_UnkERR, "Unknown error"},
											{SP_KOOI_GenERR, "General error"},
											{sp_NONE_EC, NULL}
};

sp_ErrDSC_t	SPO_KOOI_ErrV []	=	{{&SPO_KOOI_EV, SPO_KOOI_EC}};
sp_list_t	sp_ErrKOOILst		=	{ SPO_KOOI_ErrV, NULL };
#else
extern sp_ErrV_t 	SPO_KOOI_EV;
extern sp_ErrC_t	SPO_KOOI_EC [];
extern sp_ErrDSC_t	SPO_KOOI_ErrV [];
extern sp_list_t	sp_ErrKOOILst;
#endif

#ifndef _SPO_KOY
int	sp_Debug=5;
int	sp_TypeLog=1;
#else
extern int	sp_Debug;
extern int	sp_TypeLog;
#endif

#endif /* _KOOI_ERR_DEF_H_ */
