/*
 * СПО-БО, Сегмент параметров функциональных ПРА
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

par_JV_z_t Par_jv_z_obj =
#include "../fpo/par_jv_z.h"
;

void
par_jv_init(par_JV_z_t **jv_z_obj)
{
	*jv_z_obj = &Par_jv_z_obj;
}

