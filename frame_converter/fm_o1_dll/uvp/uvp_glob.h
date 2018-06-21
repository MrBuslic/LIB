/*
 *
 * Определения структуры глобалов управления режимами обработки
 *
 * $Revision: 1.0 $
 *
 */


#ifndef _UVP_GLOB_H_
#define _UVP_GLOB_H_

#define _UVP_KEY_LEN 8

typedef struct _uvp_glob {
//    int                 frame_num;
//    char	            inpfname[256];
//    int                 frame_mode;
    int8_t              key_name[_UVP_KEY_LEN];   /* ключевое имя приложения для диагностики */
    /* СТРУКТУРЫ УПРАВЛЕНЧЕСКИЕ */
    uint16_t            N_ILS;      /* число элементов ИЛС */
    uint16_t            N_FPM;      /* число ФПМ */
    spec_iel_t          *ils;       /* информационно-логическая схема */
    extspec_iel_t       *extils;    /* ext ИЛС */
    piel_t              *ukils;     /* массив указателей на ИЭ */
    spec_fpm_t          *ifpm;      /* массив спецификаций ФПМ */
    spec_iel_t          *ilstst;    /* информационно-логическая схема tst */
    spec_fpm_t          *ifpmtst;   /* массив спецификаций ФПМ tst */
    uint32_t            ctrls;      /* управляющие флаги */
    /* ГЛОБАЛЫ */
    uint32_t            pnk1;       /* первый кадр обработан */
    uint32_t            nk;         /* номер кадра */
    RT_STAMP_t          tnk;        /* время начала кадра */
    double              tn;         /* время начала кадра */
    double              ts;         /* метка времени опережающего чтения СЛИ */
    int                 stop;       /* признак конца фильма */
    int                 sostSZK;    /* Признак открытых СЗК, 1 - открыты */
    int                 sost_obr;   /* Состояние обработки с учетом циклограммы */

    /* parameters for WRITE_KINO  */
    uint32_t            nkmin;      /* минимальный номер кадра в фильме */
    uint32_t            minkadrf;   /* первый номер кадра в фильме */
    uint32_t            maxkadrf;   /* последний номер кадра в фильме */
    uint32_t            begkadr;    /* первый номер кадра */
    uint32_t            endkadr;    /* последний номер кадра */
    uint32_t            numciclf;   /* номер cicl фильмa*/
    uint32_t            input1_mode;/* input from tst1 | фильм */

    /* Данные для УВП */
    R1_t *R1s;                      /* каталог отметок камеры ШПК */
    R1_t *R1u;                      /* каталог отметок камеры УПК */
    M_32_t *M32;                    /* выходной каталог объектов 1-го типа */
    M_33_t *M33;                    /* выходной каталог объектов 2-го типа */
    buf_m32_t           *buf_m32;
#ifdef _PKOOI_O3
    M32u_t *M32u;                    /* объединенный каталог объектов 1-го типа */
    M33u_t *M33u;                    /* объединенный каталог объектов 2-го типа */
    All_zna4_sob_t *All_zna4_sob;
#endif
    int                 numk_m33;
    char	            kadr_msg[256];

    sd_ob_t *SD_ob;
#ifdef _MultiCore
    M_VIX_t *M_VIX;                 /* Массив выходной информации ПРА ФВИ */
    pasport_k_t *Pasp_k_so;
    par_po_t *Par_po;
    par_com_t *Par_com;
    par_target_t *Par_target;
#endif
#if defined _MultiCore || defined _PO_ENABLED
    Desc_BM_PO_t *BM_data;
#endif
#ifdef _FK_BAO
    unsigned short *KadrShortPtr;
    unsigned char  *SbFrPtr;
    FK_BAO_ParOtUVP_StruType *UVP_StruPtr;
    FK_BAO_ParOtUVP_StruType UVP_Stru;   /* Копия результата ФК-БАО */
    uint32_t        FK_BAOvyp;   /* Было сообщение о выполнении ФК-БАО */
#endif
} uvp_glob_t;

/* Управляющие флаги */
#define WRITE_FILM      0x0001
#define CHECK_RUN       0x0002

/* Состояния обработки */
#define NOsobr         0
#define INIsobr        1
#define shutSZKsobr    2
#define openSZKsobr    3

int32_t init_film(uvp_glob_t *Globals);

#endif /* _UVP_GLOB_H_ */
