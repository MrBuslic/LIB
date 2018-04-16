/*
 * СОИ КОУ. Пример приложения, использующего
 * интерфейс ПКООИ-О1 с ПК ЦИМИТ.
 *
 * $Revision: 1.0 $
 *
 */

#include "pk_ooi_o1/int4cimit.h"

/* Подготовка сохранения данных фильма с подыгрышем ЦИМИТ для Q10 */
void iniSaveQ10(int4cimit_t *int4cimit);
/* Сохранение данных очередного кадра фильма с подыгрышем ЦИМИТ для Q10 */
int nextKadrSaveQ10(int4cimit_t *int4cimit);

#include "fpo/structs.h"

#define S_IK15 3136
#define B_IK15 2460

#define STR_SPK 2038
#define PIX_SPK 4608

#define SIZE_PASP_K 48

#define DEF_DIR_IK15 "./filmIK15"

/* Пример использования интерфейса ПК ООИ для подыгрыша ЦИМИТ */
buf_o1_cim_t buf_o1_cim_obj, *buf_o1_cim = &buf_o1_cim_obj;

int
main(int argc, char *argv[])
{
    int k;
//    int both_cam = 0;
    char *dirIK15;
    char *save_dirIK15 = "./film_IK15";
    int4cimit_t int4cimit;
    pasport_k_t *Pk, *Pk_u;
    b2sli_t *b2sli;
    T_sev_t T_sev0, T_sev1;

    if (argc < 2)
        return -1;

    dirIK15 = argv[1];

    /*
     * Задание каталога фильма ИК15 (или Q10) и получение указателей буферов
     * видеосигналов в формате Q10, СЛИ, СИС-БАО-В и паспорта кадра.
     */
    if (initBO_IK15orQ10(rtlIK15_modeI4C, dirIK15, &int4cimit, save_dirIK15, NULL))
        return -2;
#if 0
	if (int4cimit.flag_SPK) {
		Pk = (pasport_k_t *)int4cimit.pasp_kadr_spk;
	    if (int4cimit.flag_UPK) {
		    Pk_u = (pasport_k_t *)int4cimit.pasp_kadr_upk;
	    }
	} else
		Pk = (pasport_k_t *)int4cimit.pasp_kadr_upk;
    b2sli = (b2sli_t *)int4cimit.b2sli;

    // Получение данных начального кадра
    if (nextKadrVosst())
        return -3;
    T_sev0 = Pk->T_sev;
    if (int4cimit.flag_SPK && int4cimit.flag_UPK)
        T_sev1 = Pk_u->T_sev;

    // Продвижение счетчика кадра
    incKadrCnt();

    // Получение данных второго кадра
    if (nextKadrVosst())
        return -5;
    T_sev1 = Pk->T_sev;

    finiBO_IK15orQ10();
    if (initBO_IK15orQ10(dirIK15, &int4cimit, save_dirIK15, NULL))
        return -6;
	if (int4cimit.flag_SPK)
		Pk = (pasport_k_t *)int4cimit.pasp_kadr_spk;

#endif
//    int4cimitIK15onQ10();

//    iniSaveQ10(&int4cimit);

    for (k = 1; k > 0; k++) {

        /* Чтение и распаковка кадра ИК-15 из файла */
//        if (nextKadrVosst())
//            break;
//        nextKadrSaveQ10(&int4cimit);
        
        /* Определение элементов интерфейса ЦИМИТ через буфер О1 */
//        buf_o1_cim2int4cim(&int4cimit, buf_o1_cim);

        /*
         *  Здесь действия ЦИМИТ для очередного кадра:
         * - использование данных текущего кадра (Q10 (как фона), СЛИ и паспорта) для подыгрыша,
         * - наложение результата подыгрыша на данные буфера Q10,
         * - расчет данных СИС-БАО-В и размещение их в соответствующем буфере.
         */

        /* Обработка модифицированного кадра Q10 и упаковка данных в кадр ИК-15
         * с записью в файл в предопределенном каталоге filmIK15 рабочего каталога
         * или сохранение данных очередного кадра фильма с подыгрышем ЦИМИТ для Q10.
         */
//        if (nextKadrBOreFormIK15())
//            break;
        if (nextKadrFormIK15())
            break;

        /* Увеличение счетчика кадров */
//        incKadrCnt();
    }

    finiBO_IK15orQ10();

    return 0;
}
