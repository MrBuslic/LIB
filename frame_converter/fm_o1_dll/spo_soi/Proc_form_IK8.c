
#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#if defined _PKOOI_O1 || defined _FORM_IK8
//******************************************************************************
void F_IK8(sd_o1_t *SD1, par_IK8_t *Par_IK8, M_VIX_t *M_VIX,
             unsigned char *kadr_IK8)
{
	int i;

	unsigned char *M_VIX_IK8 = (unsigned char*)M_VIX;

	memset(kadr_IK8, 0, Par_IK8->L_str * Par_IK8->n_strok);

	for (i = 1; i < Par_IK8->n_strok - 1; i++)        //zapis' strok M_VIX v IK8
       memcpy(kadr_IK8 + Par_IK8->L_str * i + Par_IK8->Bnach, 
                   M_VIX_IK8 + (i - 1) * Par_IK8->Bsi, Par_IK8->Bsi);

	//Запись времени кадра в начало кадра
	memcpy(kadr_IK8, &SD1->Tk, sizeof(double));
}

#endif
