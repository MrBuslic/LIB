/*
 * СПО-БО, Заголовочный файл SD.h
 * $Revision: 1.20 $
 *
 */

#ifndef SDH
#define SDH

#include "structs.h"
/*
 * Определение признаков инициализации выдачи
 */
typedef struct
{
    unsigned int allX: 1;
    unsigned int R1: 1;
    unsigned int U10: 1;
    unsigned int U10_Nevyazki: 1;
    unsigned int allU10: 1;
    unsigned int Catalogi: 1;
    unsigned int Cat_tr: 1;
    unsigned int Cat_tr_short: 1;
    unsigned int Cat_B: 1;
    unsigned int Cat_B_txt: 1;
    unsigned int Cat_B_ob: 1;
    unsigned int Sr_SDV: 1;
    unsigned int Porogi: 1;
    unsigned int NGC: 1;
    unsigned int Q_per: 1;
    unsigned int Mb: 1;
    unsigned int rez_fk: 1;
    unsigned int R_file: 1;
    unsigned int M_VIX_file: 1;
    unsigned int Bdop_contr_fvi: 1;
    unsigned int OUT_PO: 1;
    unsigned int M32: 1;
    unsigned int M33: 1;
    unsigned int CBK_i16: 1;
    unsigned int Sli_p: 1;
    unsigned int Sli_or: 1;
    unsigned int KJV: 1;
    unsigned int BAO_V: 1;
    unsigned int BUF_JV: 1;
    unsigned int BUF_KJV: 1;
	unsigned int Motobr27: 1;
	unsigned int OUT_UVP: 1;
}
fout_ctrl_t;



/*
 * Формат файла с изображением ШПК, УПК на входе СПО-БО (.q10)
 */

/* Позиции полей в массиве байт кадра */
#define KDR_P_SZK_BEG       0
#define KDR_M_BEG           1
#define KDR_N_BEG           5
#define KDR_Nstr_VL_fr_BEG  9
#define KDR_Ncol_VL_fr_BEG  13
#define KDR_flag_u_BEG      17
#define KDR_Nstr_c_BEG      18
#define KDR_Ncol_c_BEG      20
#define KDR_Ug_pov_BEG      22
#define KDR_T_sev_BEG       30
#define KDR_Q_BEG           48

/*
 * Формат записи в файле fact.rcd
 */

#define SLI_FACT_LEN    138

typedef struct
{
    T_sev_t T_sev;  /* Время СЕВ привязки фактической информации */
    double M[9];   /* Матрица фактической ориентации КА:
                направляющие косинусы осей Хвск M(0, *), Yвск M(1, *), Zвск M(2, *)
                относительно осей ИГСК:
                M(*, 0) - относительно оси Х
                M(*, 1) - относительно оси Y
                M(*, 2) - относительно оси Z */
    double Omega_KA[3]; /* Программная угловая скорость - рад/с,
                                    вокруг оси X, Y, Z в ССК */
    double Coor_KA[3]; /* Фактическое положение ЦМ КА - км,
                                    координата X, Y, Z в ИГСК */
}
sli_fact_f_t;

#define BUF_FACT_MAX  50



/*
 * Определение статистики потерь из-за ограничений
 * длины каталогов (Cat_tr, Cat_B, M32)
 */
typedef struct
{
    unsigned int cur_cnt;   /* Число потерь на текущем кадре */
    unsigned int last_nk;   /* Последний раз на кадре ... */
    unsigned int last_cnt;  /* Число потерь в последний раз */
    unsigned int num;       /* Сколько раз были потери */
    unsigned int total_cnt; /* Общее число потерь */
}
stat_lost_t;

#define CHECK_LOST(lost_stat, nk, lost_cnt) \
    lost_stat.cur_cnt = lost_cnt;\
    if (lost_cnt) {\
        lost_stat.num++;\
        lost_stat.last_nk = nk;\
        lost_stat.last_cnt = lost_cnt;\
        lost_stat.total_cnt += lost_cnt;\
    }\

    /* Статистика обнаружения */
typedef struct {
    int num_od, num_gr, sum_gr, num_lgr, sum_lgr, num_c2, num_c2bao;
}
stat_obn_t;

#define max_nom_buf 200
#define max_nom_33 100

#ifndef _MultiCore
/* Данные диагностики по И18 */
typedef struct
{
    int isoBSOs, isoBSOu;
    int resFK1s, resFK1u;
    int resFK2s, resFK2u;
    int flagsMKO0, flagsMKO1;
    int flagsFCs, flagsFCu;
	int pFKB_S, pFKB_U;
}
diagn_i18_t;
#endif

typedef struct
{
    char comp_date[12];
    char comp_time[12];

    /* Область значений double (для обеспечения выравнивания) */

    double Tk, Tk_prev, Tk_prev2, tnkUTC;
    double Rka;

	/* Счетчик "сквозной" номерации траекторий */
    int nom_tr;
	/* Счетчик "сквозной" номерации сообщений М32 */
    int nom_Mtek;
	/* Счетчик "сквозной" номерации сообщений М33 */
    int count_nk_cel2;
	/* Счетчик "сквозной" номерации НГЦ */
    int rm;
#ifndef _MultiCore
    int bukvaFU; /* буква типа фоновых условий: n, d, b, e */
    /* Признаки для сокращения диагностики И18 */
    diagn_i18_t diagn_i18;
#endif

	int Nk, Nka, p_par_KA;

    int p_sdvUPK, p_sdvUPK_prev, p_sdvUPK_prev2;
    int p_izm_rastrUPK;
    int p_fr_rastrUPK;

    int Nom_bsj;

	fout_ctrl_t fout_ctrl;
	fout_ctrl_t fout_init;

	int pbx_stat;

    int p_vkl_po;        /* Признак выполнения первичной обработки */

	/* Для нужд ПРА Обнаружения НГЦ */
    int kb, R[K12_max];
	double Z[K12_max], RAND[K12_max];
	int z_kappa_max;
	double kappa_max;

    /* Статистика обнаружения */
    stat_obn_t stat_obn;
	stat_lost_t lost_M32;

#ifdef _PKOOI_O2
	/*------- наземная обработка ----------*/
	double tk_p, tk_or;
/////pered NOK
//	int ki; //Число граничных точек (для XKO.OH.5.5)
//	double Zhd[5][2]; //Массив координат граничных точек (для XKO.OH.5.5)
/////
	/*-------- признаки каналов ------------*/
	int p_ono, p_zap_ono, p_dno, p_zap_dno, p_kbo, p_zap_kbo, p_contr, p_ng;
	int p_sh, p_upk, p_fkp4;
	int Pbort; /* обобщенный признак достоверности принятой бортовой информации (0 - нет, 1 - есть) */
	int p_IK8, p_IK15;
	int p_zap_id, p_id;
    k_pr_sb_t K_pr_sb;

	par_BSI_t BSI;
	KontrROR_t KontrROR[Nka_max * Nror_max];    /* Массив характеристик показателей контролируемости РОР */
	int KROR[Nror_max];
	MRZ_t MRZ;
	MCPP_t MCPP;
	komand_t komand;
	res_ctrl_kbo_t Res_ctrl_kbo;
	int Nkou, p_MRZ, p_izm_mrz, p_kommand, p_vx_synhr, p_obx_id;
	double t_form_msrr;
	int p_vx_7_4;

	int pbx_comb_IN; /* признак первого входа ( 0 - нет, 1 - есть) */
    int pvx_kontr;   /* признак первого входа ( 0 - нет, 1 - есть) */
    int C_BZ_os; /* число записей в BZ_os */
    int C_BZ_b; /* число записей в BZ_b */
    int Posn; /* признак исправности основного канала (0 - нет, 1 - есть;) */
    int Nk_p; /* текущее значение номера кадра в паузе */
    int Nk_p_fact; /* заданное число кадров в паузе */
    int Nbazk_fact; /* номер базового канала на предыдущем кадре:
                     * -1 - ни один из каналов не был базовым,
                     *  0 - основной канал,
                     *  1 - канал бортовых сообщений.
                     */
    int Nom_Mlast; /* последнее присвоенное значение номера траектории для tr */
    int Nom_Mlast_jv; /* последнее присвоенное значение номера траектории для jv */
    int Ncel1f_b, Ncel2f_b, Ncel1l_b, Ncel2l_b; /*первое и последнее присвоенное значение номера траектории БО*/
	int countWaitingMRZ; /*Признак квитанции о приеме МРЗ*/
    int typeRes;
    int modTypeRes;
    int Rp;
    int  l, ljv;
#endif


#ifdef _PKOOI_O2	//для БД
	int p_vx_O27;
	struct tm _Tm;	//  системное время прогона
#endif

#ifndef _WITHOUT_FVI
    /* Для ФВИ */
    int Nbsp1, Nbsp2, p_vx_fvi;
	double t_form23, t_form19;
	int p_vid_brtk, n_nvid_brtk;
#endif

	unsigned char Pzn_sob[size_Pzn_sob]; /* массив признаков значимых событий */
	int FK_BAO[6];
	Buf_zna4_sob_t Buf_zna4_sob;

	char str_Nk[16];
		/*-----------управление УПК----------*/
	int P_rej, P_zapr, P_NGC, P_CPO;
	int Iz;
	double dT_per, Tet2;
	int	p_ok_per, p_rastr;
	int p_et;

#ifdef _IMIT_SBOI_IK
	pr_sboi_IK8_IK15_t P_sboi_IK8_IK15;
#endif
	buf_cbk_fk_bao_t buf_cbk_fk_bao;
	buf_cbk_fk_bao_t buf_cbk_fk_bao_p;
	buf_upr_UPK_t buf_upr_UPK;
	buf_upr_UPK_t buf_upr_UPK_p;
	buf_upr_UPK_t buf_upr_UPK_p2;
	int p_bx_cbk, p_bx_upk;
	int p_SZK0, n_SZK0, p_SZK1, n_SZK1;
	par_ok_fk_t M_izm_par_ok[6];
	int p_fk_bao;
	int p_ob_FKBAO;

#ifndef _PKOOI_O2
	int p_buf_cbk_i10, p_cbk_i10, p_i10;
	CBK_i10_t buf_cbk_i10  ATTR_ALIGNED(4);
#endif

	CBK_i01_t cbk_i01;
	CBK_i10_t cbk_i10;
    CBK_i16_t cbk_i16;
    CBK_i18_t cbk_i18;
#ifndef _WITHOUT_FVI
    CBK_i19_t cbk_i19;
    CBK_i23_t cbk_i23;
#endif
    b2sli_t b2sli;
    b2i01_t b2i01;
    sis_bao_v_t SIS_BAO_V;
    /* стробы JV */
	to_str_jv_t to_str_jv_s;
	to_str_jv_t to_str_jv_u;
    struct{
	    int N;
	    int nom[20];
    } N_vil_UPK;
    /* Признаки для сокращения диагностики И18 */
	int pFKB_S, pFKB_U;

	//идентификация
	struct {
		int N_b;
		struct {
			int nom_b;
			double T;
		}par_b[N_B_max];
	}buf_vid_it;
}
sd_ob_t;

typedef struct
{
    /* Параметры ШПК для пересчета координат УПК в ШПК */
#ifdef _BAO_PI2
    double d_alfa_sh, d_beta_sh, Nx_cen_sh, Ny_cen_sh;
#else
    double alfa_pr[Nzs_max][Nzo_max], beta_pr[Nzs_max][Nzo_max];
#endif

    double delta_ti[Nzs_max][Nzo_max], delta_tj[Nzs_max][Nzo_max];
    double t_p, t_or;

#ifdef _PKOOI_O2
    int noKadr; /* Признак сбоя получения данных кадра */
#endif

#ifdef _CHECK_FACT_IZMER
    double mougol[3];
    double scougol[3];
#endif

    /* Результаты расчета сдвигов для текущего кадра */
    sdv_data_t sdv;
    sdv_data_t sdv_prev;  /* Сдвиги кадра N-1 */
    sdv_data_t sdv_prev2; /* Сдвиги кадра N-2 */

#if 1
    pasport_k_t Pasp_k, Pasp_k_prev, Pasp_k_prev2;
#endif

    int Tip_inf, pbx_to;
    int Ns;

    int p_per, p_PD;
    int p_PD_from_file; /* есть ранее вычисленная карта стр.помехи */
    int rastrUPKizm; // признак изменения растра УПК

	char str_Nk[16];
    char name_ext[4];

//#ifndef _WITHOUT_FK
    Res_fk_t Rez_fk;
//#endif

#ifndef _MultiCore
    char kadr_name[256];
#endif

    fout_ctrl_t fout_ctrl;
    fout_ctrl_t fout_init;

    stat_lost_t lost_tr;
    stat_lost_t lost_KJV;
    stat_lost_t lost_VJV;
    stat_lost_t lost_B;
    stat_lost_t lost_M32;
    stat_lost_t lost_M32id;
    stat_lost_t lost_M32otst;
    stat_lost_t lost_Bprit_s;
    stat_lost_t lost_Bprit_u;

#ifdef _CHECK_FACT_IZMER
    int num_ugol;
#endif

#ifdef _IMIT_SBOI
	pr_sboi_t P_sboi;
#endif
	pr_sboi_to_t P_sb_to;
	int p_et;

#ifdef _Mask_corners
    unsigned char Map_pix_corners_s[Nx_max * Ny_max / 8];
    unsigned char Map_pix_corners_u[Nx_max * Ny_upk / 8];
	par_corners_t Par_corners_s[Ny_max];
	par_corners_t Par_corners_u[Ny_upk];
#endif

    unsigned char NBU[Nzs_max][Nzo_max];

    int p_prop_k;

#ifdef _RASTR
    koef_reg_t bij[3];
#ifdef _PKOOI_O2
    koef_reg_t bij_po[3];
#endif
    Dx_t D3[MAX_Nd2];
    double P[5];
    int q;
    double C[8];
#endif
}
sd_t;

#ifdef _PKOOI_O2
typedef struct
{
    int Nk;
    double Tk;
    int Rezh, num_cam;

	int p_upk, p_ob_ctrl,p_sis_s, p_sis_u; // p_ob_ctrl - признак обхода контроля РО и TR (0 - запуск, 1 - обход)

	p_obx_obr_t p_obx_obr;

	res_ctrl_kbo_t Res_ctrl_kbo;

	int n1, n2, n3, n1_p, n2_p;
    int P_nak_R1_s, P_nak_R1_u, P_nak_M32, P_nak_M33;
    mns_po_t  Mns_po_s, Mns_po_u;
}
sd_o2_kbo_t;
#endif

#if defined _FORM_IK15 || defined _PKOOI_O1
typedef struct
{
#ifdef _FORM_IK15
    int p_bx_IK15, N_m_vix, T0, Nk;
    double Tk;
    int t0s;
#endif
#ifdef _PKOOI_O1
    int p_buf_ik;
    int tinf, tinf_u;
    pasport_k_t Pasp_k_spk, Pasp_k_upk;
    buf_upr_UPK_t buf_upr_UPK;
    unsigned char p_bx, Sc_m[6];
    int Nsoob, IDsoob, Dsoob, Nm_sp;
    unsigned char P2k;
    double Tk_p;
    int Sc_vid[7];
#ifndef _UP2DATE_IK15
    T_s_t T_s;
#endif
    par_BSI_t par_szhat[2];
	int sb_MRZ;
	double T_sm_mrz;
    xsb_zbk_t Xsb_zbk;
    int p_bx_o_k;
    k_buf_sb_t K_buf_sb;
    par_osh_t osh_spk, osh_upk;
    int p_ak[2];
    unsigned char Msoob[73 * 2 * 64];
#endif
	char *save_dirIK15;
	char *save_dirIK8;
	/* Отключение восстановления ВИ, упакованной БСИ */
	int whithout_vosst_bsi;
	/* Признак работы по фильму ИК-15 */
	int flagIK15, p_cam;
	int p_obx_pkooi_o1;
	int p_no_spo, p_newMRZ;
	MRZ_t MRZ;
	MCPP_t MCPP;
	komand_t komand;
	int P_bsi_fkp4;
	int p_sb_szhat, p_dno, p_ono, p_kbo;
	int count_nk_cel2;
	fout_ctrl_t fout_ctrl;
    fout_ctrl_t fout_init;
#if defined _IMIT_SBOI || defined _IMIT_SBOI_F_IK15
	pr_sboi_t P_sboi;
#endif
#ifdef _RASTR
	koef_reg_t bij_s[3];	
	koef_reg_t bij_u[3];
    Dx_t D3_s[MAX_Nd2];
    Dx_t D3_u[MAX_Nd2];
#endif
    /* Признаки для сокращения диагностики И18 */
    diagn_i18_t diagn_i18;
#ifdef _UP2DATE_IK15
	K_m_prom_t K_m_prom; //промежуточный массив для хранения недописанных массивов ЦБК
#endif
}
sd_o1_t;
#endif

#ifdef _PKOOI_O2
typedef struct
{
	MCPP_t MCPP;
    int pbx_comb_IN; /* признак первого входа ( 0 - нет, 1 - есть) */
    int pvx_kontr;   /* признак первого входа ( 0 - нет, 1 - есть) */
    int Nk;
    double Tk; /* текущее системное время (с) */
    int C_BZ_os; /* число записей в BZ_os */
    int C_BZ_b; /* число записей в BZ_b */
    int Posn; /* признак исправности основного канала (0 - нет, 1 - есть;) */
    int Pbort; /* обобщенный признак достоверности принятой бортовой информации (0 - нет, 1 - есть) */
    int Nk_p; /* текущее значение номера кадра в паузе */
    int Nk_p_fact; /* заданное число кадров в паузе */
    int Nbazk_fact; /* номер базового канала на предыдущем кадре:
                     * -1 - ни один из каналов не был базовым,
                     *  0 - основной канал,
                     *  1 - канал бортовых сообщений.
                     */
    int Nom_Mlast; /* последнее присвоенное значение номера траектории для tr */
    int Nom_Mlast_jv; /* последнее присвоенное значение номера траектории для jv */
    int Rp;
    int  l, ljv;
    stat_control_t stat_control;
}
sd_o2_t;
#endif

#ifdef _PKOOI_O3
typedef struct
{
    int Niter; //то что раньше было Nk
    double Ts; /* текущее системное время (с) */
	int p_vx_O3;
	struct tm _Tm;	//  системное время прогона

    int p_smb; /* признак смены буфера накопления ( 0 - нет, 1 - есть) */
    int k; /* количество сообщений, сформированных tm32 */
    int n; /* количество сообщений сформированных tm33 */
    int Ntmp1; /* сквозной номер объектов 1-го типа */
    int Ntmp2; /* сквозной номер объектов 2-го типа */
    int Mror[Nka_max][Nror_max]; /* признак района j, контролируемого KA i для УПК */
    int sh_tn_s, dl_tn_s; /* широта и долгота точки наведения для ШПК (рад) */
    int sh_tn_u, dl_tn_u; /* широта и долгота точки наведения для УПК (рад) */
	int p_bx_formTC;//признак первого входа для формирования ТС

    MCPP_t MCPP;

	int N_ka[Napr_max], Mnapr[Napr_max];
	BUF_m32_t Bnak_pod, Bnak_png, Bnak_iod, Bnak_ing; 
	BUF_m33_t Bnak_jv_i, Bnak_pjv, Bnak_ijv;
	BUF_m32_t M_vix_pod, M_vix_png, M_vix_iod, M_vix_ing;
	BUF_m33_t M_vix_pjv, M_vix_jv_i, M_vix_ijv;
	Prognoz_jv_t Prognoz_jv;
	M33u_t M33u_p; //выданные предварительные без излучения
	
	int Ntrs;
	int Ntrs_jv;

	struct
	{
		int nom_b; //старый номер у ИУН 1
		int nom_b2; //старый номер у ИУН 2
		int nom_r; //новый присвоенный номер
		int p; //если 1, то такому предварительному уже нашлось итоговое, и его можно удалить
		int p_id; //проидентифицированно или нет
	}nom_buf[max_nom_buf];
	
	int n_buf; //количество сообщений в буфере nom_buf

	struct
	{
		int nom_b; //старый номер итогового сообщения у ИУН 1 
		int nom_b2; // старый номер итогового сообщения у ИУН 2
		int p;
		int p_id; //проидентифицированно или нет 
	}nom_b_itog[max_nom_buf];

	int n_itog; //количество записей в nom_b_itog

	//буфер для хранения старых номеров  предварительных сообщений (изначальных)
	struct
	{
		int nom_b; //старый номер предварительного сообщения у ИУН 1
		int nom_b2; //старый номер предварительного сообщения у ИУН 2
		int p; //признак что эти номера уже использованы
	}nom_old[max_nom_buf];
	
	int n_old; //количество записей в nom_old

	//буфер с номерами итоговых сообщений, которые необходимо удалить из bnak
	struct
	{
		int idx_Napr; //номер направления, с этим сообщением
		int nom_b; //номер удаляемого сообщения
		int p; //признак использования номера
	}nom_del[max_nom_buf];

	int n_del; //количество записей в nom_del

	//буфер для хранения старых номеров предварительных сообщений M33
	struct
	{
		int nom_jv; //старый номер предварительного сообщения у ИУН 1
		int nom_jv2; //старый номер предварительного сообщения у ИУН 2
		int nom_r; //новый присвоенный номер
		int p; //признак что эти номера уже использованы
		int p_id; //проидентифицированно или нет
	}nom_p33[max_nom_33];
	
	int n_p33; //количество записей в nom_old_33

	//буфер для хранения старых номеров итоговых сообщений M33
	struct
	{
		int nom_jv; //старый номер итогового сообщения у ИУН 1 
		int nom_jv2; // старый номер итогового сообщения у ИУН 2
		int p; //признак что эти номера уже использованы
		int p_id; //проидентифицированно или нет 
	}nom_i33[max_nom_33];

	int n_i33; //количество записей в nom_itog_33

	//буфер для хранения старых номеров  предварительных сообщений ЯВ(изначальных)
	struct
	{
		int nom_jv; //старый номер предварительного сообщения у ИУН 1
		int nom_jv2; //старый номер предварительного сообщения у ИУН 2
		int p; //признак что эти номера уже использованы
	}nom_old_33[max_nom_33];
	
	int n_old_33; //количество записей в nom_old

	//буфер с номерами итоговых сообщений, которые необходимо удалить из bnak
	struct
	{
		int idx_Napr; //номер направления, с этим сообщением
		int nom_jv; //номер удаляемого сообщения
		int p; //признак использования номера
	}nom_del33[max_nom_buf];

	int n_del33; //количество записей в nom_del

    /* Статистика обнаружения */
    stat_obn_t stat_obn;
}
sd_o3_t;
#endif

/*
 * Определение структур данных фильма на входе СПО-БО
 */

typedef struct
{
    unsigned int Nka; /* номер КА */
    double SHnav; /* широта точки наведения - град */
    double DLnav; /* долгота точки наведения - град */
    double SHka; /* широта КА - град */
    double DLka; /* долгота КА - град */
    double Rka; /* радиус КА - км */
}
Par_KA_f_t;

typedef struct
{
    double i;     /* наклонение */
    double omega; /* аргумент широты перигея - град */
    double IDVU; /* инерциальная долгота восходящего узла - град */
    double Rp;     /* радиус перигея - км */
    double T;     /* период обращения - сек */
    double IA;     /* истинная аномалия - град */
}
Par_ORB_f_t;

/* Список данных файла passport.txt */
typedef struct
{
    unsigned int V_form; /* Версия формата фильма (2) */
    T_sev_t T_sev; /* Время СЕВ начала фильма */
    double dT_film; /* Фактическая длительность фильма
                                       (время на конец последнего кадра) - сек */
    unsigned int Nk;     /* количество кадров ШПК */
    unsigned int Nk_u;   /* количество кадров УПК */
    Par_KA_f_t Par_KA; /* Параметры КА (на время T_sev) */
    Par_ORB_f_t Par_ORB; /* Параметры орбиты (на время T_sev) */
    double T_prog; /* Интервал формирования информации
                о положении и скорости ЦМ КА, положении внешних объектов,
                а также программные параметры ориентации КА - сек */
    double T_ism;  /* Интервал формирования служебной
                измеренной информации об ориентации КА - сек */
    double T_fact; /* Интервал формирования информации
                о фактическом положении ЦМ КА и фактической ориентации КА - сек */
}
passport_f_t;

/*
 * Формат записи в файле program.rcd
 */

#define SLI_PROG_LEN    131

typedef struct
{
    T_sev_t T_sev;  /* Время СЕВ привязки программной информации */
    float Coor_KA[3]; /* Измеренное/расчетное положение ЦМ КА - км,
                                    координата X, Y, Z в ИГСК */
    float V_KA[3];    /* Измеренная/расчетная скорость КА - км/с,
                                    скорость по X, Y, Z в ИГСК */
    float sko_KA[3];  /* С.к.о. ошибки определения ЦМ КА - км/с,
                                    с.к.о. по X, Y, Z в ИГСК */
    unsigned char P_ASN;  /* Признак использования АСН */
    float M[9];   /* Матрица программной ориентации КА:
                направляющие косинусы осей Хсск M(0, *), Yсск M(1, *), Zсск M(2, *)
                относительно осей ИГСК:
                M(*, 0) - относительно оси Х
                M(*, 1) - относительно оси Y
                M(*, 2) - относительно оси Z */
    float Omega_KA[3]; /* Программная угловая скорость - рад/с,
                                    вокруг оси X, Y, Z в ССК */
    float S0;     /* Звездное время - рад */
    float Coor_S[3];  /* Положение Солнца - км,
                                    координата X, Y, Z в ИГСК */
    float Coor_M[3];  /* Положение Луны - км,
                                    координата X, Y, Z в ИГСК */
}
sli_prog_f_t;

/*
 * Формат записи в файле ismer.rcd
 */

#define SLI_ISMER_LEN   450

typedef struct
{
    float M[9];   /* Матрица измеренной ориентации КА */
    float Omega_KA[3]; /* Измеренная угловая скорость - рад/с */
}
sli_ismer_t;

#define Nsli_ismerKadr  9

typedef struct
{
    T_sev_t T_sev;  /* Время СЕВ привязки измеренной информации */
    sli_ismer_t ismer[Nsli_ismerKadr];   /* 9 массивов информации */
}
sli_ismer_f_t;

#endif


