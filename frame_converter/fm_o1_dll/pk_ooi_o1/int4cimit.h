/*
 * ПКООИ-О1. Заголовочный файл int4cimit.h
 * Декларация интерфейсов для ПК ЦИМИТ.
 *
 */

#ifndef int4cimitH
#define int4cimitH

 /* Режимы использования интерфейса */
typedef enum {
    reIK15_modeI4C,
    rtlO1_modeI4C,
    rtlCimit_modeI4C,
    rtlSPO_BO_modeI4C,
    rtlIK15_modeI4C
} modeI4C_t;

/* Состав интерфейса покадрового взаимодействия с ПК ЦИМИТ */
typedef struct
{
    modeI4C_t mode_int4cimit;/* режим использования интерфейса: 0 - CIMIT ik15,
                        1 - O1, 2 - CIMIT rtl, 3 - SPO-BO or 4 - FIK-15 */
    void *pasp_kadr_spk;/* pasport_k_t ШПК */
    void *pasp_kadr_upk;/* pasport_k_t УПК */
    void *kadr_Q10_spk; /* short[STR_SPK * PIX_SPK] */
    void *kadr_Q10_upk; /* short[STR_UPK * PIX_UPK] */
    void *par_vos_spk;  /* Par_vos_t par_vos[Npol_max] */
    void *par_vos_upk;  /* Par_vos_t par_vos[Npol_max] */
	int  flag_SPK;      /* 1 - есть данные по ШПК, иначе не определено */
	int  flag_UPK;      /* 1 - есть данные по УПК, иначе  не определено */
	int  flag_FKP4;     /* 1 - УПК в режиме ФКП4, иначе полный растр */
    void *b2sli;        /* b2sli_t */
    void *bBAO_V;       /* sis_bao_v_t */
    void *kadr_IK15;    /* short[IK15_S * IK15_B] 3136 * 2460 */
	int  flag_IK15;     /* 1 - обработка фильма IK15, 0 - Q10 */
    void *buf_o1_cim;   /* buf_o1_cim_t */
    int  sz_buf_o1_cim; /* sizeof (buf_o1_cim_t) */
}
int4cimit_t;

#ifdef __cplusplus
extern "C"
{
#endif

    /*
     * Инициализация интерфейса и модуля библиотеки для ПК ЦИМИТ:
     * - задание режима использования интерфейса;
     * - задание каталога исходного фильма ИК15 или Q10 (при работе
     *   с 2-мя камерами, если нужно, также и каталога фильма Q10 УПК);
     * - получение указателей буферов видеосигналов в формате Q10,
     *   СЛИ, СИС-БАО-В и паспорта кадра;
     * - задание каталога для выходного фильма ИК15 с модифицированными
     *   ПК ЦИМИТ видеосигналами.
     */
    int initBO_IK15orQ10(modeI4C_t mode_int4cimit,
        char *dirIK15orQ10, int4cimit_t *int4cimit,
        char *save_dirIK15, char *dirQ10_2);

    /* Распаковка очередного кадра исходного фильма ИК15 (или Q10) */
    int nextKadrVosst(void);

    /*
     * Обработка кадра фильма ФЦО аналогичными СПО-БО ПРА.
     */
    int nextKadrBO(void);

    /*
     * Обработка ФЦО, модифицированной ПК ЦИМИТ, аналогичными СПО-БО ПРА
     * и формирование очердного кадра выходного фильма ИК15 с подыгрышем ЦИМИТ
     * или сохранение данных очередного кадра фильма с подыгрышем ЦИМИТ для Q10.
     */
    int nextKadrBOreFormIK15(void);

    /*
     * Формирование очередного кадра ИК15 (имитация выхода УФК)
     * с возможным сохранением в файле.
     */
    int nextKadrFormIK15(void);

    /*
     * Формирование интерфейса с ЦИМИТ по содержимому буфера О1
     */
    int buf_o1_cim2int4cim(int4cimit_t *int4cimit, char* data);

    /*
     * Упаковка кадров с подыгрышем ЦИМИТ в буфер О1
     */
    int int4cim2buf_o1_cim(int4cimit_t *int4cimit);

    /* Возврат ресурсов, выделенных при инициализации */
    void finiBO_IK15orQ10(void);

    /* Увеличение счетчика кадров без вызова nextKadrBOreFormIK15() */
    void incKadrCnt(void);

    void decKadrCnt(void);

    void nthKadrCnt(int);

#ifdef _PKOOI_O1
/* Режим формирования IK15 при работе по фильму Q10 */
void int4cimitIK15onQ10(void);
int my_printf(const char*, ...);
//#define printf my_printf//Отключаем вывод сообщений
int my_printf(const char* s, ...){return 0;}

#endif

    /* Подготовка сохранения данных фильма с подыгрышем ЦИМИТ для Q10 */
    void iniSaveQ10(int4cimit_t *int4cimit);
//Обмен данными ПК-Д -> ЦИМИТ(1-4,reader)-> ПКС-И
//0 кадр фильма = MRZ + конфиг
//mrz.bin
#define MRZ_size 260L;
typedef struct
{
    /*sp_ui32_t*/ unsigned char ip[4];			// ip adres ks-i
    /*sp_ui32_t*/ unsigned int	port;			// port ks-i
				  unsigned int  film;
    /*sp_ui32_t*/ unsigned int	rez[10];

}cimit_ip_send_t;

//каждый кадр ПК_Д = сетевой заголовок + заголовок кадра + кадр.i15
typedef struct
{
    /*sp_ui32_t*/ unsigned int nRius;				// номер РИУС
    /*sp_f64_t*/ unsigned int tForm[2];				// время приема инф. !!!ФФ не менять, иначе ошибка в подсчете длины структуры
    /*sp_ui32_t*/ unsigned int	nF;				// номер принетого кадра
    /*sp_ui32_t*/ unsigned int	nKA;				// номер изделия, с которого принета информация
    /*sp_ui32_t*/ unsigned int	reg;				// признак режима СС ИК-8-1,ИК-15-2,ВТФ-3
    /*sp_ui32_t*/ unsigned int 	pImit;      			// при имитации ==1 else 0
    /*sp_ui32_t*/ unsigned int	pSb;				// признак сбойного кадра 1-норма 2 -сбой
    /*sp_ui32_t*/ unsigned int	kSb;				// код сбоя кадра 
    /*sp_ui32_t*/ unsigned int	errSev;				// кол-во сбоев СЕВ в строках кадра
    /*sp_ui32_t*/ unsigned int	errStr;				// кол-во сбойных строк 
    /*sp_ui32_t*/ unsigned int	strSize;			// размер строки	
    /*sp_ui32_t*/ unsigned int	numStr;				// кол-во строк
    /*sp_ui32_t*/ unsigned int	nKdr;				// кол-во кадров

    /*sp_ui32_t*/ unsigned int	kdrCRC32;			// контрольная сумма кадров
    /*sp_ui32_t*/ unsigned int	crc32;				// контрольная сумма

} ksi_kdr_t;

typedef struct {
	/*sp_ui8_t*/ unsigned char		PVC[4];
	/*sp_ui32_t*/ unsigned int		ToAddr;
	/*sp_ui32_t*/ unsigned int		FromAddr;
	/*sp_ui32_t*/ unsigned int		MsgTypeC;
	/*sp_ui32_t*/ unsigned int		MsgRegN;
	/*sp_ui32_t*/ unsigned int		SendTime[2];
	/*sp_ui32_t*/ unsigned int		KRP_TimeOut;
	/*sp_ui32_t*/ unsigned int		KRO_TimeOut;
	/*sp_ui32_t*/ unsigned int		ILV_WaitTime;
	/*sp_ui32_t*/ unsigned int		ErrStat[2];
	/*sp_ui32_t*/ unsigned int		LinkID;
	/*sp_ui8_t*/ unsigned char		LinkStat[4];
	/*sp_ui32_t*/ unsigned int		DataSize;
	/*sp_ui32_t*/ unsigned int		Reserve[8];
	/*sp_ui32_t*/ unsigned int		HdrCRC32;
} sp_MsgHEADER;

#ifdef __cplusplus
}
#endif

#endif /* int4cimitH */
