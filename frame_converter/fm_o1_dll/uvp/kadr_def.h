/*
 *
 * kadr_def.h - общие характеристики индикационного кадра
 *
 *
 */


#ifndef _KADR_DEF_H_
#define _KADR_DEF_H_

/*
 * Тип кадра
 */
#define KADR_S          1 /* ШПК-кадр */
#define KADR_U          2 /* УПК-кадр */
#define KADR_F          3 /* ФКПЧ-кадр */

#define MaxSizeKadr_B   20000000    /* Максимальное число байт в файле кадра */

#define MaxOtschet      4608        /* Максимальное число отсчетов (ШПК, УПК) */

#define MaxStrok_S      2038        /* Максимальное число строк в ШПК-кадре */
#define SizeStrKadr_S   (MaxOtschet * 2)    /* Байт в строке ШПК-кадра */
#define MaxSizeKadr_S   (SizeStrKadr_S * MaxStrok_S)
#define MaxPixKadr_S    (MaxOtschet * MaxStrok_S)

#define GPolStrok_S      120        /* Число строк в гор. полосе ШПК-кадра */
#define VPolOtsch_S      256        /* Число отсчетов в вер. полосе ШПК-кадра */
#define NumZone_S        306        /* Число зон ШПК-кадра */
#define MaxOtmZone_S     63         /* Максимальное число отметок зоны ШПК-кадра */

#define MaxStrok_U      1528        /* Максимальное число строк в УПК-кадре */
#define SizeStrKadr_U   (MaxOtschet * 2)    /* Байт в строке УПК-кадра */
#define MaxSizeKadr_U   (SizeStrKadr_U * MaxStrok_U)
#define MaxPixKadr_U    (MaxOtschet * MaxStrok_U)

#define GPolStrok_U      96         /* Число строк в гор. полосе УПК-кадра */
#define VPolOtsch_U      256        /* Число отсчетов в вер. полосе УПК-кадра */

#define MaxOtschet_F    1328        /* Максимальное число отсчетов (ШПК, УПК) */
#define MaxFragm_F      8           /* Число фрагментов в ФКПЧ-кадре */
#define MaxStrokFragm_F 428         /* Строк в фрагменте ФКПЧ-кадра */
#define MaxStrok_F      (MaxStrokFragm_F * MaxFragm_F)  /* Строк в ФКПЧ-кадре */
#define SizeStrKadr_F   (MaxOtschet_F * 2)  /* Байт в строке ФКПЧ-кадра */
#define MaxSizeKadr_F   (SizeStrKadr_F * MaxStrok_F)
#define MaxPixFragm_F   (MaxOtschet_F * MaxStrokFragm_F)
#define MaxPixKadr_F    (MaxPixFragm_F * MaxFragm_F)

typedef struct __PasKadr_t  {
    unsigned char TNKsec[4];  /* Время от Днов с 1 января 2000г. 00h-00m-00s СЕВ */
    unsigned char TNKusec[4]; /* Секунды и Микросекунды */
    unsigned char Tday[4];    /* Сутки */    
    unsigned char Thour;      /* Часы     */
    unsigned char Tmin;          /* Минуты */
    unsigned char Tsec;          /* Секунды */
    unsigned char Tmls[2];      /* Миллисекунды */
    unsigned char NK[4];      /* Номер кадра */
    unsigned char GoodKadr;      /* Качество кадра: 0 - хорошее, >0 - плохое,
                                 конкретная причина*/
    unsigned char Mfk;          /* Эталонный кадр: 1 - эталон */
    unsigned char Badstr[2];  /* Число искаженных строк */
} PasKadr_t;


#endif /* _KADR_DEF_H_ */

