/*
 * СПО-БО, Сегмент параметров мишени камеры УПК
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

par_target_t Par_target_upk_obj ATTR_ALIGNED(8) =
#if defined _BAO_KA1
#include "../fpo/par_target_upk_ka1.h"
#elif defined _BAO_KA2
#include "../fpo/par_target_upk_ka2.h"
#else
#include "../fpo/par_target_upk.h"
#endif
;

void
par_target_upk_init(par_target_t **target_upk_obj)
{
	*target_upk_obj = &Par_target_upk_obj;
}

