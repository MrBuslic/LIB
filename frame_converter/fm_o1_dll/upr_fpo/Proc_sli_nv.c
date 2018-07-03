/*
 * ФМ СПО-БО, процедуры чтения файлов данных
 * $Revision: 1.26 $
 *
 */

#include <errno.h>
#ifdef WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif

#ifndef _MultiCore
#include <sys/stat.h>
#endif

#ifdef WIN32
#define MK_DIR(p0, p1) mkdir(p0)
#else
#define MK_DIR(p0, p1) mkdir(p0, p1)
#endif

#ifdef _MultiCore
#define GLOB_DEF_FPM
#endif

#define FPO_OUT_TSTAMP_UVP

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"
#ifdef _MultiCore

#ifdef DBG_SPO_BO
#include "../uvp_bo/uvp_break.h"

#define DYN_CMD_LEN 256
char dyn_cmd_buf[DYN_CMD_LEN], *dyn_cmd_beg = dyn_cmd_buf, *dyn_cmd_end;
#endif

#endif


#ifdef _ZLIB_

#ifndef _COMP4_

unsigned int
compress_kadr(
    unsigned char       *kadr_mem,
    unsigned int        kadr_mem_sz,
    unsigned char       *zkadr_mem,
    unsigned int        zkadr_mem_sz,
    int                 level)
{
    int ret;
    unsigned int zlib_mem_sz = ZLIB_MEM_SZ;
	struct z_stream_s stream_loc, *stream = &stream_loc;
	DEF_TSTAMP();

	memset(stream, 0, sizeof (*stream));
#ifndef LINUX
    if (zlib_mem_sz < (unsigned int)zlib_deflate_workspacesize() ||
            (zlib_mem == NULL))
        /* Have to provide needed resources */
        return 0;

#ifndef _MT_ENABLED
    stream->workspace = zlib_mem;
#else
    stream->workspace = (unsigned char *)malloc(zlib_mem_sz);
#endif
	memset(stream->workspace, 0, zlib_mem_sz);
#else
	stream->zalloc = Z_NULL;
	stream->zfree = Z_NULL;
#endif

    ret = zlib_deflateInit(stream, level);
	if (ret != Z_OK) {
        printf("\nError: zlib_deflateInit2() returned %d\n", ret);
        return 0;
	}

	ret = zlib_deflateReset(stream);
	if (ret != Z_OK) {
        printf("\nError: zlib_deflateReset() returned %d\n", ret);
        return 0;
	}

	stream->next_in = kadr_mem;
	stream->avail_in = kadr_mem_sz;
	stream->next_out = zkadr_mem;
	stream->avail_out = zkadr_mem_sz;

	ret = zlib_deflate(stream, Z_FINISH);
	if (ret != Z_STREAM_END) {
        printf("\nError: zlib_deflate() returned %d\n", ret);
        return 0;
    }

   	zlib_deflateEnd(stream);

   	OUT_TSTAMP("De", "flate");
    printf("Deflate %d to %u bytes\n", kadr_mem_sz, (unsigned int)stream->total_out);

#if !defined LINUX && defined _MT_ENABLED
    free(stream->workspace);
#endif

	return stream->total_out;
}

unsigned int
uncompress_kadr(
    unsigned char       *zkadr_mem,
    unsigned int        zkadr_mem_sz,
    unsigned char       *kadr_mem,
    unsigned int        kadr_mem_sz)
{
    int ret;
    unsigned int zlib_mem_sz = ZLIB_MEM_SZ;
	struct z_stream_s stream_loc, *stream = &stream_loc;
	DEF_TSTAMP();

	memset(stream, 0, sizeof (*stream));
#ifndef LINUX
    if (zlib_mem_sz < (unsigned int)zlib_inflate_workspacesize() ||
            (zlib_mem == NULL))
        /* Have to provide needed resources */
        return 0;

#ifndef _MT_ENABLED
    stream->workspace = zlib_mem;
#else
    stream->workspace = (unsigned char *)malloc(zlib_mem_sz);
#endif
#else
	stream->zalloc = Z_NULL;
	stream->zfree = Z_NULL;
#endif

    ret = zlib_inflateInit(stream);
	if (ret != Z_OK) {
        printf("\nError: zlib_inflateInit2() returned %d\n", ret);
        return 0;
	}

	stream->next_in = zkadr_mem;
	stream->avail_in = zkadr_mem_sz;
	stream->next_out = kadr_mem;
	stream->avail_out = kadr_mem_sz;

	ret = zlib_inflate(stream, Z_SYNC_FLUSH);
	/*
	 * Work around a bug in zlib, which sometimes wants to taste an extra
	 * byte when being used in the (undocumented) raw deflate mode.
	 * (From USAGI).
	 */
	if (ret == Z_OK && !stream->avail_in && stream->avail_out) {
		unsigned char zerostuff = 0;
		stream->next_in = &zerostuff;
		stream->avail_in = 1;
		ret = zlib_inflate(stream, Z_FINISH);
	}
	if (ret != Z_STREAM_END && stream->avail_in && stream->avail_out) {
        printf("\nError: zlib_inflate() returned %d\n", ret);
        if (stream->msg)
            printf("zlib msg: %s\n", stream->msg);
        return 0;
	}

	zlib_inflateEnd(stream);

   	OUT_TSTAMP("In", "flate");
    printf("Inflate %d to %u bytes\n", zkadr_mem_sz, (unsigned int)stream->total_out);

#if !defined LINUX && defined _MT_ENABLED
    free(stream->workspace);
#endif

    return stream->total_out;
}

#endif

#endif

#include <windows.h>
EXTERN_C IMAGE_DOS_HEADER __ImageBase;

void* GetResourcePtr( LPCTSTR Resource, LPCTSTR section )
{
	HMODULE	m_hModule = (HMODULE)&__ImageBase;
	HRSRC res = FindResource(m_hModule, Resource, section);
	if (res == NULL)
		return NULL;

	return LockResource(LoadResource(m_hModule, res));
}

int unsigned CRC32(int unsigned magic, unsigned char *STR, int L);

void
SKD2000(int Nsut, double tsut, T_sev_t *D)
{
	int	k[] = {31,28,31,30,31,30,31,31,30,31,30,31};
	int	A1, d, G_n, j;
	double	a_rab;

	G_n = 2000;
	d = Nsut;
M3:
	A1 = DBL2INT(G_n/4)*4;
	if (A1 == G_n)
	{
		if (d >= 366)
		{
			d = d-366;
			G_n = G_n + 1;
			goto M3;
		}
		else
			k[1] = k[1]+1;
	}
	else
	{
		if (d >= 365)
		{
			d = d-365;
			G_n = G_n + 1;
			goto M3;
		}
		else goto M4;
	}
M4:
	j = 0;
M5:
	if (d >= k[j])
	{
		d = d-k[j];
		j = j+1;
		goto M5;
	}
	else
	{
        D->M     = j+1;
		D->D     = d+1;
		a_rab    = tsut/3600;
		D->h     = DBL2INT(a_rab);
		a_rab    = (tsut-D->h*3600)/60;
		D->m   = DBL2INT(a_rab);
		D->s   = tsut-D->h*3600-D->m*60;
		D->Y     = G_n;
	}
}

/* Округляет вещественные секунды времени СЕВ до значения целого */
void
okrSEVsec(T_sev_t *D)
{
    int Nsut;
    double tsut;

    tsut = kds2000(D);
    tsut += 0.5;
    Nsut = DBL2INT(tsut / 86400.0);
    tsut -= (86400.0 * Nsut);

    SKD2000(Nsut, tsut, D);

    D->s = DBL2INT(D->s);
}

void
Tsev2UTCp3(T_sev_t *T_sev, T_UTCp3_t *UTCp3, int s_flag)
{
    UTCp3->godUTC = T_sev->Y - GOD_DHOB;
    UTCp3->mesUTC = T_sev->M;
    UTCp3->dayUTC = T_sev->D;
    UTCp3->ch1UTC = T_sev->h >> 4;
    UTCp3->ch2UTC = T_sev->h;
    UTCp3->minUTC = T_sev->m;
    UTCp3->secUTC = DBL2INT(T_sev->s);
    if (s_flag) {
        UTCp3->mlsUTC = DBL2INT(1000 * (T_sev->s - UTCp3->secUTC) + 0.5);
        UTCp3->reserve = 0;
    }
}

void
UTCp3Tsev(T_UTCp3_t *UTCp3, int s_flag, T_sev_t *T_sev)
{
    T_sev->Y = UTCp3->godUTC + GOD_DHOB;
    T_sev->M = UTCp3->mesUTC;
    T_sev->D = UTCp3->dayUTC;
    T_sev->h = UTCp3->ch2UTC;
    T_sev->h |= UTCp3->ch1UTC << 4;
    T_sev->m = UTCp3->minUTC;
    T_sev->s = UTCp3->secUTC;
    if (s_flag)
        T_sev->s += UTCp3->mlsUTC / 1000.0;
}

/******************************************************************************/
double UTCp3DBL(T_UTCp3_t *UTCp3)
{
    T_sev_t T_sev;

    UTCp3Tsev(UTCp3, 1, &T_sev);

    return kds2000(&T_sev);
}


/******************************************************************************/
void DBL2UTCp3(double Tdbl, T_UTCp3_t *UTCp3, int s_flag)
{
	int Nsut;
	double tsut;
	T_sev_t T_sev;

	Nsut = DBL2INT(Tdbl / 86400.0);
	tsut = Tdbl - Nsut * 86400.0;

    SKD2000(Nsut, tsut, &T_sev);

    Tsev2UTCp3(&T_sev, UTCp3, s_flag);
}

void
addUTCp3mls(T_UTCp3_t *UTCp3, int Tmls)
{
	double Tdbl;

	Tdbl = UTCp3DBL(UTCp3);
	Tdbl += (double)Tmls / 1000.0;
	DBL2UTCp3(Tdbl, UTCp3, 1);
}

char *
UTCp3str(T_UTCp3_t *UTCp3, char *Tstr)
{
    sprintf(Tstr, "%2.2d.%2.2d.%2.2d %2.2d:%2.2d:%2.2d.%3.3d",
        (int)UTCp3->godUTC, (int)UTCp3->mesUTC, (int)UTCp3->dayUTC,
        (int)((UTCp3->ch1UTC << 4) + UTCp3->ch2UTC),
        (int)UTCp3->minUTC, (int)UTCp3->secUTC, (int)UTCp3->mlsUTC);

    return Tstr;

}

#ifdef _FORM_IK15

void get_IK15_rej(char *s1, char *kadr_IK15, short *rezh, short *p_fr, int *p_rej);

void
FormMRZ(int pk_ik15, MRZ_t *MRZ_obj, bufMRZ_t *bufMRZ, pasport_s_t *Pasp_s, FCOupr_t *FCOupr)
{
	int i, p_1k, p_k;
	pasport_k_t *Pasp_k;
	MRZ_t *MRZ = &bufMRZ->MRZ;
	double tn, tk;
	int n, j, k;
	char s1[64] = "";
	int p;
	double dbl;
	char ch = 0;
	FILE *f1;
#define NEXT_SYM(sym) \
    do {\
        n = fscanf(f1, "%c", &ch); if (n <= 0) break;\
    }  while (ch != sym)
#define NEXT_LINE NEXT_SYM('\n')

    // Автоматическое формирование параметров

	memcpy(MRZ, MRZ_obj, sizeof (MRZ_t));

    /* Если в фильме УПК кадры ФКПЧ, то устанавливаем признак К1 в МРЗ */
    MRZ->p_fr = FCOupr->PFR_UPK;

    bufMRZ->n_mrz = 1;

	if ((f1 = fopen("MRZ.h", "r")) != NULL) {
		memset(MRZ, 0, sizeof (MRZ_t));
		NEXT_SYM('{'); NEXT_LINE;
		k = 0;
    while (1) {
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->Nkou = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->Nrius = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->Nka = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->Prr = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->P_zad = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->Frr = p; NEXT_LINE;

		n = fscanf(f1, "%lf", &dbl); if (n == 0) break; k++; MRZ->dtmod = dbl; NEXT_LINE;

		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->Nka_zav = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->tip_orb = p; NEXT_LINE;

        n = fscanf(f1, "%lf", &dbl); if (n == 0) break; k++; MRZ->t_obn = dbl; NEXT_LINE;
        n = fscanf(f1, "%lf", &dbl); if (n == 0) break; k++; MRZ->tn_pi = dbl; NEXT_LINE;
        n = fscanf(f1, "%lf", &dbl); if (n == 0) break; k++; MRZ->tk_pi = dbl; NEXT_LINE;
        n = fscanf(f1, "%lf", &dbl); if (n == 0) break; k++; MRZ->tn_bao_v = dbl; NEXT_LINE;

		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->pk_ik15 = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->pk_ik8 = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->P_nb = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->K2 = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->K3 = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->K4 = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->p_fr = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->Rezh = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->p_szhat = p; NEXT_LINE;

		NEXT_SYM('{'); NEXT_LINE;
		for (j = 0; j < Npol_max; j++) {
			n = fscanf(f1, "%d", &p); if (n == 0) break; MRZ->Mlev_gr[j] = p; NEXT_LINE;
		}
        NEXT_SYM('}'); NEXT_LINE;

		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->rez = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->p_szhat1 = p; NEXT_LINE;
 
		NEXT_SYM('{'); NEXT_LINE;
		for (j = 0; j < Npol_max; j++) {
			n = fscanf(f1, "%d", &p); if (n == 0) break; MRZ->Mlev_gr1[j] = p; NEXT_LINE;
		}
        NEXT_SYM('}'); NEXT_LINE;

		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->p_baz = p; NEXT_LINE;
		n = fscanf(f1, "%d", &p); if (n == 0) break; k++; MRZ->CRC32 = p; NEXT_LINE;
        break;
    }

        fclose(f1);
		if (k < 9) {
        }
    }

//    MRZ->Psmrz = 2;
    MRZ->pk_ik15 = pk_ik15;
    MRZ->pk_ik8 = !pk_ik15;

	if (Pasp_s->Par_ORB.i < 30)
		MRZ->tip_orb = 1;
	else
		MRZ->tip_orb = 2;
	
    /* Учет моделируемого типа фоновых условий */
    MRZ->rez = FCOupr->bukvaFU;

	i = 0;
	p_1k = 0;
	p_k = 0;

    i = FCOupr->nk1;
    while (i < FCOupr->nkadrs) {
		Pasp_k = FCOupr->M_Pasp_k + i;

		if(Pasp_k->P_SZK == 0 && p_1k == 0){
			p_1k = 1;
			MRZ->tn_pi = kds2000(&Pasp_k->T_sev);
		}
		if(Pasp_k->P_SZK == 1 && p_1k == 1){
			p_1k = 2;
			MRZ->tk_pi = kds2000(&Pasp_k->T_sev);
		}

		if(p_k == 0){
			tn = kds2000(&Pasp_k->T_sev);
			p_k = 1;
		}
		if(p_k == 1)
			tk = kds2000(&Pasp_k->T_sev);
		i++;
	}

    MRZ->t_obn = kds2000(&Pasp_s->T_sev);
    MRZ->tn_bao_v = MRZ->t_obn;

    MRZ->tn_pi = tn;
    MRZ->tk_pi = tk;

//	MRZ->P_nb = 0;
}

#endif /* _FORM_IK15 */

#ifdef _PKOOI_O2
extern par_contr_PO_t Par_contr_PO_obj;
extern par_contr_TR_t Par_contr_TR_obj;
extern par_contr_OP_t Par_contr_OP_obj;
extern par_comb_IN_t Par_comb_IN_obj;

void
init_par_KBO(
         par_contr_PO_t *Par_contr_PO,
         par_contr_TR_t *Par_contr_TR,
         par_contr_OP_t *Par_contr_OP,
         par_comb_IN_t *Par_comb_IN)
{
#ifndef PAR_FPO_INTERNAL
    if ((f = fopen("data_contr_PO", "rb")) != NULL) {
        fread(Par_contr_PO, sizeof (par_contr_PO_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }
    if ((f = fopen("data_contr_TR", "rb")) != NULL) {
        fread(Par_contr_TR, sizeof (par_contr_TR_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }
    if ((f = fopen("data_contr_OP", "rb")) != NULL) {
        fread(Par_contr_OP, sizeof (par_contr_OP_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }
    memcpy(Par_comb_IN, FPO_par->comb_IN_obj, sizeof (Par_comb_IN_obj));
#else /* PAR_FPO_INTERNAL */
    memcpy(Par_contr_PO, &Par_contr_PO_obj, sizeof (Par_contr_PO_obj));
    memcpy(Par_contr_TR, &Par_contr_TR_obj, sizeof (Par_contr_TR_obj));
    memcpy(Par_contr_OP, &Par_contr_OP_obj, sizeof (Par_contr_OP_obj));
    memcpy(Par_comb_IN, &Par_comb_IN_obj, sizeof (Par_comb_IN_obj));
#endif
}

#endif

/*
 * Вычисляет 16-разрядную контрольную сумму
 */
unsigned short
checksum(void *mem, int len)
{
    unsigned char       *char_mem = mem;
    unsigned short      rval;
    unsigned int        sum = 0;

    while (len > 1) {
        len -= 2;
        sum += *char_mem++;
        sum += (*char_mem++ << 8);
        if (sum & 0xFFFF0000) {
            sum = (sum >> 16) + (sum & 0xFFFF);
        }
    }

    if ( len == 1 ){
        sum += *char_mem;
        if (sum & 0xFFFF0000) {
            sum = (sum >> 16) + (sum & 0xFFFF);
        }
    }

    sum += (sum >> 16);

    rval = ~sum;

    return rval;
}

void
Form_str_Nk(sd_ob_t *SD_ob)
{
	snprintf(SD_ob->str_Nk, sizeof (SD_ob->str_Nk), "%d", SD_ob->Nk);
}

#if !defined _MultiCore || defined DBG_SPO_BO

void
EXIT_SIT(int err)
{
#ifndef _MultiCore
    exit(err);
#else
    break_monitor(DEBUG_BRK);
#endif
}

void
SET_PATH(char *path, char *path_arg)
{
    size_t path_len;

    if (path && path_arg) {
        path_len = strlen(path_arg);
		if (path_len < PATH_FILM_LEN) {
			strcpy(path, path_arg);
			if (path[path_len - 1] != '\\' || path[path_len - 1] != '/')
				strcat(path, "/");
		} else {
            printf("Error: given Dir-path %s longer then %d\n",
                path_arg, PATH_FILM_LEN);
            EXIT_SIT(-1);
		}
    }
}

#ifndef _MultiCore

#define PROC_KDR_NAME_PATTERN(name)\
    if (strlen(name) > 100) {\
        printf("Error: длина шаблона имени фильма (%s) > 100 символов\n",\
            name);\
        EXIT_SIT(-1);\
    }\
    memset(name + 2, '0', strlen(name) - 6)

#ifdef LINUX

#ifndef ISSLASH
   #define ISSLASH(c) (((c) == '/') || ((c) == '\\'))
#endif

#include <fnmatch.h>

typedef struct extDIR extDIR;

struct extDIR
{
   DIR *ff;
   char dir[260];
   char filter[260];
};

extDIR glob_xd;

extDIR *
ff_opendir(const char* wild)
{
   extDIR *handle = NULL;
   char temp[PATH_MAX];
   char *p = NULL, *dir;
   char *sep[2];
   DIR *ff;
   int len;

   strcpy(temp, wild);
   sep[0] = strrchr(temp, '\\');
   sep[1] = strrchr(temp, '/');
   p    = max(sep[0], sep[1]);
   if (p) *p = 0;
   dir = temp;

   ff = opendir(dir);

   if (ff)
   {
	  handle = &glob_xd;
      len = strlen(dir);
      handle->ff    = ff;
      *handle->filter = 0;
      strcpy(handle->dir, dir);
      if (!ISSLASH(handle->dir[len-1])) strcat(handle->dir, "/"); /* needed later */
      if (p)
    	  strcpy(handle->filter, p+1);
   }
   return handle;
}

const struct dirent *
ff_readdir(extDIR *handle)
{
   const struct dirent *de = NULL;
   int fnm;

   for (;;)
   {
      de = readdir(handle->ff);
      if (de) {
    	  if (*handle->filter) {
    		  fnm = fnmatch(handle->filter, de->d_name, 0);
    		  if (fnm != FNM_NOMATCH) break;
    	  }
      }
      else break;
   }
   return de;
}

long _findfirst( char *filespec, struct _finddata_t *fileinfo )
{
   extDIR *dir;
   const struct dirent* element;

   dir = ff_opendir(filespec);
   if (dir)
   {
       element = ff_readdir(dir);
       if (element) {
           strcpy(fileinfo->name, element->d_name);
           return 0;
      }
   }
   return -1;
}
#endif


/* Выбор режима обработки по содержимому фильма фильмотеки ФЦО */
int
CalcFCOattr(int *both_cam, char *film_path, char *film_path_2,
            struct _finddata_t s1_fileinfo[3],
            int *Tip_inf_2, char **s2, char **s2cam2, short* frame_type)
{
    int t_obr = NONE_TINF;
    long res_findfirst;
    char s1[PATH_FILM_LEN];
#ifdef _PKOOI_O1
    short rezh, p_fr;
    int p_rej;
#endif
	int bin_files = 0;
    *Tip_inf_2 = NONE_TINF;

    strcpy(s1, film_path);
    strcat(s1, "/rs*.q10");
    res_findfirst = _findfirst(s1, &s1_fileinfo[0]);
    if (res_findfirst != -1) {
        PROC_KDR_NAME_PATTERN(s1_fileinfo[0].name);
        t_obr = SPK_TINF;
        *s2 = s1_fileinfo[0].name;
    }

    if (*both_cam)
        strcpy(s1, film_path_2);
    else
        strcpy(s1, film_path);
    strcat(s1, "/ru*.q10");
    res_findfirst = _findfirst(s1, &s1_fileinfo[1]);
    if (res_findfirst != -1) {
        PROC_KDR_NAME_PATTERN(s1_fileinfo[1].name);
        if (t_obr == NONE_TINF) {
            t_obr = UPK_TINF;
            *s2 = s1_fileinfo[1].name;
        } else {
            *Tip_inf_2 = UPK_TINF;
            *s2cam2 = s1_fileinfo[1].name;
			if (!(*both_cam) && film_path_2)
				strcpy(film_path_2, film_path);
        }
    }
	if (t_obr != UPK_TINF && (*Tip_inf_2 == NONE_TINF)) {
		if (*both_cam)
			strcpy(s1, film_path_2);
		else
			strcpy(s1, film_path);
		strcat(s1, "/rf*.q10");
		res_findfirst = _findfirst(s1, &s1_fileinfo[2]);
		if (res_findfirst != -1) {
			PROC_KDR_NAME_PATTERN(s1_fileinfo[2].name);
			if (t_obr == NONE_TINF) {
				t_obr = FKP4_TINF;
				*s2 = s1_fileinfo[2].name;
			} else {
				*Tip_inf_2 = FKP4_TINF;
				*s2cam2 = s1_fileinfo[2].name;
				if (!(*both_cam) && film_path_2)
					strcpy(film_path_2, film_path);
			}
		}
	}
		/*if (t_obr == NONE_TINF) {*/

#ifdef _PKOOI_O1
		strcpy(s1, film_path);
		strcat(s1, "/k_*.i8");
        res_findfirst = _findfirst(s1, &s1_fileinfo[0]);
		
		if(res_findfirst == -1)//ищу пи8 среди своих файлов
		{
			strcpy(s1, film_path);
			strcat(s1, "/*.bin");
			res_findfirst = _findfirst(s1, &s1_fileinfo[0]);

			if (res_findfirst != -1) 
			{	
				const int pi8_size_with_psp = 4104;
				if(s1_fileinfo[0].size != pi8_size_with_psp) 
					res_findfirst = -1;
				else
					bin_files = 1;
			}
		}
        if (res_findfirst == -1) {
		    strcpy(s1, film_path);
            strcat(s1, "/k_*.i15");
            res_findfirst = _findfirst(s1, &s1_fileinfo[0]);
			if(res_findfirst == -1)//ищу пи15 среди своих файлов
			{
				strcpy(s1, film_path);
				strcat(s1, "/*.bin");
				res_findfirst = _findfirst(s1, &s1_fileinfo[0]);

				if (res_findfirst != -1) 
				{	
					const int pi15_size_with_psp = 7714560;
					if(s1_fileinfo[0].size != pi15_size_with_psp) 
						res_findfirst = -1;
					else
						bin_files = 1;
				}
			}
			if (res_findfirst != -1) {
				*frame_type = 15;
			    strcpy(s1, film_path);
                t_obr = SPK_TINF;
                *Tip_inf_2 = NONE_TINF;
                get_IK15_rej(s1, s1_fileinfo[0].name, &rezh, &p_fr, &p_rej);
                /*if (rezh == A2_bsi)
                    t_obr = UPK_TINF;*/
                /*else*/ if (rezh == A2_bsi && p_fr)
                   *Tip_inf_2 = FKP4_TINF; //при режиме А2 для ОНО t_obr должен быть SPK_TINF
                  // t_obr = FKP4_TINF; // при режиме А2 для ДНО t_obr - FKP4_TINF
                else
                    *Tip_inf_2 = UPK_TINF;

				if(bin_files == 0)
				{
					PROC_KDR_NAME_PATTERN(s1_fileinfo[0].name);
				}
                *s2 = s1_fileinfo[0].name;
			}
        } else {
			//****************************************************************************
			*frame_type = 8;
			t_obr = SPK_TINF;
        *s2 = s1_fileinfo[0].name;


			if (res_findfirst == -1)
				printf("Error, CalcFCOattr(): none any .i15/.i8 kadrs\n");

#else
		if (res_findfirst == -1)
			printf("Error, CalcFCOattr(): none any .q10 kadr\n");
#endif
#ifdef _PKOOI_O1
        }
#endif
    /*}*/


	if (t_obr == SPK_TINF && *Tip_inf_2 != NONE_TINF)
		*both_cam = 1;
    else
		*both_cam = 0;

    return t_obr;
}

/* Проверить, нет ли кадров ФКПЧ */
int
CheckFCOfkp4(char *film_path,
            struct _finddata_t *s1_fileinfo2, char **s2cam2,
            int tinf_2,	FCOupr_t *FCOupr)
{
    long res_findfirst;
    int ret = 0;
    char s1[PATH_FILM_LEN];
    FILE *f;
    char fname[256];
	char *slash = "";
    size_t s1_len;

    s1_len = strlen(film_path);
    if (s1_len && !(film_path[s1_len - 1] == '/' || film_path[s1_len - 1] == '\\')) {
        slash = "/";
    }

    strcpy(s1, film_path);
    strcat(s1, "rf*.q10");
    res_findfirst = _findfirst(s1, s1_fileinfo2);
    if (res_findfirst != -1) {
        ret = 1;
        PROC_KDR_NAME_PATTERN(s1_fileinfo2->name);
        *s2cam2 = s1_fileinfo2->name;

        while (FCOupr->nkadrs2 < FCOupr->nkadrs) {
            (void) snprintf(fname, 256, "%s%sr%c%.4d.q10", film_path, slash,
            	(int)LETTER_TINF(tinf_2), FCOupr->nkadrs2);
            if ((f = fopen(fname, "rb")) != NULL) {
                fread(&FCOupr->M_Pasp_k_2[FCOupr->nkadrs2],
                    sizeof (pasport_k_t), 1, f);
                fclose(f);
                FCOupr->nkadrs2++;
            } else {
                break;
            }
        }

    }
    return ret;
}
#endif

void Form_R_file_fr(char *r1_dir, R1_t *R1, char *n_k)
{
    int i, i_fr, n_r, s_n_r = 0;
    char r1[64];
    FILE *f1;

    if (R1->n_r > Ntot) {
        printf("Error: n_r (%d) > Ntot (%d)!", (int)R1->n_r, Ntot);
        EXIT_SIT(-1);
    }

    for (i_fr = 0; i_fr < MAX_FRAGM_FKP4; ++i_fr) {
        (void) snprintf(r1, 64, "%s/r1_%s_%d", r1_dir, n_k, i_fr);

        f1 = fopen(r1, "wb");

        if (f1 == NULL) {
            return;
        }

        n_r = R1->fr_n_r[i_fr];
        fprintf(f1, "%d\n", n_r);

        for (i = s_n_r; i < s_n_r + n_r; ++i) {
		    fprintf(f1, "%d\t%d\t%f\t%d\n",
		        R1->pix[i].x + 1, R1->pix[i].y + 1, R1->pix[i].Af, R1->pix[i].n);
        }

        fclose(f1);

        s_n_r += n_r;
    }
}

void Form_R_file(par_po_t *Par_po, char *r1_dir, R1_t *R1, H_t *H,
            pr_sboi_to_t *P_sb_to, koef_reg_t *bij, char *n_k, int *stop)
{
    int i, j;
    char A[32];
    char fname[256];
    size_t res_io, sz;
    FILE *f1;

    (void) snprintf(fname, 255, "%s/r1_%s", r1_dir, n_k);

    if (stop == NULL)
        /* Запись в файл */
        f1 = fopen(fname, "wb");
    else
        f1 = fopen(fname, "r");

    if (stop == NULL) {
        if (f1 == NULL) {
            return;
        }
        fprintf(f1, "%d %lf\n", R1->n_r, R1->Tk);
        if (R1->n_r > Ntot) {
            printf("Error: n_r (%d) > Ntot (%d)!", (int)R1->n_r, Ntot);
            EXIT_SIT(-1);
        }
        for (i = 0; i < R1->n_r;++i) {
		    fprintf(f1, "%d\t%d\t%f\t%d\n",
		        R1->pix[i].x + 1, R1->pix[i].y + 1, R1->pix[i].Af, R1->pix[i].n);
        }
        for (i = 0; i < MAX_FRAGM_FKP4;++i) {
		    fprintf(f1, "%d\t", R1->fr_n_r[i]);
        }
        fprintf(f1, "\n");
        fclose(f1);
    } else if (f1 != NULL) {
        R1->n_r = 0;
        fscanf(f1, "%d %lf", &R1->n_r, &R1->Tk);
        for (i = 0, j = 0; j < R1->n_r; ++j) {
            fscanf(f1, "%d", &R1->pix[i].x);
            fscanf(f1, "%d", &R1->pix[i].y);
            fscanf(f1, "%s", A);
            R1->pix[i].Af = atof(A);
            fscanf(f1, "%d", &R1->pix[i].n);
            R1->pix[i].Af_i = DBL2INT(R1->pix[i].Af / Par_po->E + Par_po->S_uv.V * (Par_po->Qt) / 2);
#ifdef DBG_CUT_R1
            if (R1->pix[i].x < CUT_R1_X ||
                R1->pix[i].x > CUT_R1_X + CUT_R1_NX ||
                R1->pix[i].y < CUT_R1_Y ||
                R1->pix[i].y > CUT_R1_Y + CUT_R1_NY)
                continue;
#endif
            i++;
        }
        R1->n_r = i;

        for (i = 0; i < R1->n_r;++i) {
            R1->pix[i].x = R1->pix[i].x - 1;
            R1->pix[i].y = R1->pix[i].y - 1;
        }
        for (i = 0; i < MAX_FRAGM_FKP4;++i) {
            R1->fr_n_r[i] = 0;
		    fscanf(f1, "%d", &R1->fr_n_r[i]);
        }
        fclose(f1);
    } else {
        printf("Fail to open file '%s'!\n", fname);
        R1->n_r = 0;
        *stop = 1;
    }

    if (H == NULL || (stop != NULL && *stop == 1)) return;

    (void) snprintf(fname, 255, "%s/H_%s", r1_dir, n_k);

    if (stop == NULL)
        /* Запись в файл порогов */
        f1 = fopen(fname, "wb");
    else
        f1 = fopen(fname, "rb");

    if (stop == NULL) {
        if (f1 != NULL) {
            (void) fwrite(H, sizeof (H_t), 1, f1);
            fclose(f1);
        }
    } else if (f1 != NULL) {
        res_io = fread(H, sizeof (H_t), 1, f1);
        if (res_io != 1) {
            printf("\nError: on fread from file %s count %d not equal to %d\n",
                fname, (int)res_io, 1);
            *stop = 1;
        }
        fclose(f1);
    } else {
        printf("Fail to open file '%s'!\n", fname);
        *stop = 1;
    }

    if (P_sb_to == NULL || (stop != NULL && *stop == 1)) return;

    (void) snprintf(fname, 255, "%s/Sb_%s", r1_dir, n_k);

    if (stop == NULL)
        /* Запись в файл сбоев */
        f1 = fopen(fname, "wb");
    else
        f1 = fopen(fname, "rb");

    if (stop == NULL) {
        if (f1 != NULL) {
            (void) fwrite(P_sb_to, sizeof (pr_sboi_to_t), 1, f1);
            (void) fwrite(bij, sizeof (koef_reg_t), 3, f1);
            fclose(f1);
        }
    } else if (f1 != NULL) {
        fseek(f1, 0, SEEK_END);
        sz = ftell(f1);
        fseek(f1, 0, SEEK_SET);
        if (sz < sizeof (pr_sboi_to_t)) {
            printf("\nError: file %s sz(%d) < sizeof (pr_sboi_to_t)(%d)\n",
                fname, sz, sizeof (pr_sboi_to_t));
//            *stop = 1;
            memset(P_sb_to, 0, sizeof (pr_sboi_to_t));
            res_io = fread(P_sb_to, sz, 1, f1);
            memset(bij, 0, 3 * sizeof (koef_reg_t));
        } else {
            res_io = fread(P_sb_to, sizeof (pr_sboi_to_t), 1, f1);
            if (res_io != 1) {
                printf("\nError: on fread from file %s count %d not equal to %d\n",
                    fname, (int)res_io, 1);
                *stop = 1;
            } else {
                sz -= sizeof (pr_sboi_to_t);
                if (sz < (3 * sizeof (koef_reg_t))) {
                    printf("\nError: file %s sz(%d) < 3 * sizeof (koef_reg_t)(%d)\n",
                        fname, sz, 3 * sizeof (koef_reg_t));
                    *stop = 1;
                } else {
                    res_io = fread(bij, sizeof (koef_reg_t), 3, f1);
                    if (res_io != 3) {
                        printf("\nError: on fread from file %s count %d not equal to %d\n",
                            fname, (int)res_io, 3);
                        *stop = 1;
                    }
                }
            }
        }
        fclose(f1);
    } else {
        printf("Fail to open file '%s'!\n", fname);
//        *stop = 1;
        memset(P_sb_to, 0, sizeof (pr_sboi_to_t));
    }
}

void
WriteKadrQ10_fr(Desc_BM_PO_t *PO_data, pasport_k_t *Pasp_k_so_ext, char *s1, short *X, int i_fr)
{
    FILE *f = NULL;
    int NumBM = PO_data->Num_BM;
    short *wr_buf;
    size_t wr_sz, wr_sz_ret;
	char name[256], *slash = "";
    size_t s1_len = strlen(s1);
    pasport_k_t Pasp_k;
    pasport_k_t *Pasp_k_so = Pasp_k_so_ext;
#if defined WIN32 && defined _MSC_VER
    errno_t err;
#endif
    if (!Pasp_k_so) {
        Pasp_k_so = &Pasp_k;
        memset(Pasp_k_so, 0, sizeof (pasport_k_t));
        if (PO_data->Tip_inf == FKP4_TINF) {
            Pasp_k.Coor_frag.M = Ny_fkp4;
            Pasp_k.Coor_frag.N = Nx_fkp4;
        } else if (PO_data->Tip_inf == UPK_TINF) {
            Pasp_k.Coor_frag.M = Ny_upk;
            Pasp_k.Coor_frag.N = Nx_max;
        } else {
            Pasp_k.Coor_frag.M = Ny_max;
            Pasp_k.Coor_frag.N = Nx_max;
        }
    }

    if (s1_len && !(s1[s1_len - 1] == '/' || s1[s1_len - 1] == '\\')) {
        slash = "/";
    }
	if (PO_data->Tip_inf != FKP4_TINF)
		snprintf(name, 256, "%s%sr%c%.4d.q10", s1, slash,
		    (int)LETTER_TINF(PO_data->Tip_inf), PO_data->buf_to_so.Nk);
	else
		snprintf(name, 256, "%s%sr%c%.4d_%d.q10", s1, slash,
		    (int)LETTER_TINF(PO_data->Tip_inf), PO_data->buf_to_so.Nk, i_fr);

    if (NumBM > 1) {
#if defined WIN32 && defined _MSC_VER
        do {
            err = fopen_s(&f, name, "r+b");
            if (err == ENOENT)
                break;
        } while (err);
#else
        f = fopen(name, "r+b");
#endif
    }
    if (f == NULL) {
#if defined WIN32 && defined _MSC_VER
        do {
            err = fopen_s(&f, name, "wb");
            if (err == ENOENT)
                break;
        } while (err);
#else
        f = fopen(name, "wb");
#endif
    }
    if (f != NULL) {
        if (PO_data->NBM == 0) {
            fseek(f, 0, SEEK_SET);
            fwrite(Pasp_k_so, sizeof (pasport_k_t), 1, f);
        } else {
            fseek(f, sizeof (pasport_k_t) + Pasp_k_so->Coor_frag.N * PO_data->beg_y_range * sizeof (short), SEEK_SET);
        }
        wr_buf = X;
        wr_sz =  Pasp_k_so->Coor_frag.N * PO_data->Ny_range;
        wr_sz_ret = fwrite(wr_buf, sizeof (short), wr_sz, f);
        if (wr_sz_ret != wr_sz)
            printf("Error in WriteKadrQ10(): fwrite(%s) for VM%d returned %d, expected %d\n",
                name, PO_data->NBM, wr_sz_ret, wr_sz);
        fclose(f);
    }
}

void
WriteKadrQ10(Desc_BM_PO_t *PO_data, pasport_k_t *Pasp_k_so, char *s1, short *X)
{
	WriteKadrQ10_fr(PO_data, Pasp_k_so, s1, X, 7);
}

#ifndef _MultiCore
int
ReadPD_Q10(char *s1, int tinf, short *X, int Npixs)
{
    FILE *f;
	char name[256], *slash = "";
    size_t s1_len = strlen(s1), numr;
    int ret = 0;

    if (s1_len && !(s1[s1_len - 1] == '/' || s1[s1_len - 1] == '\\')) {
        slash = "/";
    }
    if (tinf != FKP4_TINF)
        snprintf(name, 256, "%s%sPD/r%c%.4d.q10", s1, slash, (int)LETTER_TINF(tinf), 0);
    else
        snprintf(name, 256, "%s%sPD/r%c%.4d_0.q10", s1, slash, (int)LETTER_TINF(tinf), 0);

    if ((f = fopen(name, "rb")) != NULL) {
        fseek(f, sizeof (pasport_k_t), SEEK_SET);
        numr = fread(X, sizeof (short), Npixs, f);
        fclose(f);
        if (numr != Npixs) {
            printf("Error: can't read PD from '%s' - Npixs %d, numr %d\n", name, Npixs, numr);
            ret = -1;
        }
    } else {
        printf("Error: can't open PD file '%s'\n", name);
        ret = -2;
    }
    return ret;
}

void
SaveKadrQ10(int Tip_inf, int Nk, pasport_k_t *Pasp_k_ext, char *s1, short *X)
{
    FILE *f;
    unsigned int num_pixs;
	char name[256], *slash = "";
    size_t s1_len = strlen(s1);
    pasport_k_t Pasp_k;
    pasport_k_t *Pasp_k_io = Pasp_k_ext;

    if (!Pasp_k_io) {
        Pasp_k_io = &Pasp_k;
        memset(Pasp_k_io, 0, sizeof (pasport_k_t));
        if (Tip_inf == FKP4_TINF) {
            Pasp_k.Coor_frag.M = Ny_fkp4;
            Pasp_k.Coor_frag.N = Nx_fkp4;
        } else if (Tip_inf == UPK_TINF) {
            Pasp_k.Coor_frag.M = Ny_upk;
            Pasp_k.Coor_frag.N = Nx_max;
        } else {
            Pasp_k.Coor_frag.M = Ny_max;
            Pasp_k.Coor_frag.N = Nx_max;
        }
    }

    if (s1_len && !(s1[s1_len - 1] == '/' || s1[s1_len - 1] == '\\')) {
        slash = "/";
    }

	snprintf(name, 256, "%s%sr%c%.4d.q10", s1, slash,
		(int)LETTER_TINF(Tip_inf), Nk);

    if ((f = fopen(name, "wb")) != NULL) {
        num_pixs = Pasp_k_io->Coor_frag.N * Pasp_k_io->Coor_frag.M;
        if (Tip_inf == FKP4_TINF)
            num_pixs *= MAX_FRAGM_FKP4;
        fwrite(Pasp_k_io, sizeof (pasport_k_t), 1, f);
        fwrite(X, sizeof (short), num_pixs, f);
        fclose(f);
    }
}
#endif

#if !defined _PKOOI_O1 || !defined _PKOOI_O2
void
ReadKadrQ10(sd_t *SD, char *s1,  char *s2, char *s2_0, short *X)
{
#ifndef _MultiCore
    FILE *f;
#endif
    char name[256], *nk = SD->str_Nk;

    strcpy(name, s1);
    strcat(name, s2);
    strcat(name, s2_0);
    memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));

#ifndef _MultiCore
    if ((f = fopen(name, "rb")) != NULL) {
        fseek(f, sizeof (pasport_k_t), SEEK_SET);
        fread(X, sizeof (short),
               SD->Pasp_k.Coor_frag.N * SD->Pasp_k.Coor_frag.M, f);
        fclose(f);
    } else {
        printf("Error: can't read from '%s'\n", name);
    }
#else
#ifdef _ZLIB_
//    mc_prepare_zkdr(name, X, SD->Pasp_k.Coor_frag.N * SD->Pasp_k.Coor_frag.M);
#endif
#endif
}

#endif /* !defined _PKOOI_O1 || !defined _PKOOI_O2 */

#endif /* !defined _MultiCore || defined DBG_SPO_BO */

/* Формирование буфера покадрового взаимодействия ВМ ТО - СО */
void
Form_buf_to_so(sd_ob_t *SD_ob, sd_t *SD,
    buf_to_so_t *buf_to_so, int NBM, Mb_t *Mb)
{
    buf_to_so->NBM = NBM;
    buf_to_so->Tip_inf = SD->Tip_inf;
    buf_to_so->Tk = SD_ob->Tk;
    buf_to_so->Nk = SD_ob->Nk;

    memcpy(&buf_to_so->buf_cbk_fk_bao, &SD_ob->buf_cbk_fk_bao, sizeof (buf_cbk_fk_bao_t));
    memcpy(&buf_to_so->buf_upr_UPK, &SD_ob->buf_upr_UPK, sizeof (buf_upr_UPK_t));
#ifndef _PKOOI_O2
    buf_to_so->p_i10 = 0;
    if (SD_ob->p_cbk_i10) {
        buf_to_so->p_i10 = 1;
        memcpy(buf_to_so->buf_i10or_i11, &SD_ob->cbk_i10, sizeof (CBK_i10_t));
    }
#endif
#if defined _PKOOI_O2 || defined _PKOOI_CIM
#ifdef _RASTR
    /* Данные с борта для подмены в КБО */
	buf_to_so->bij = SD->bij[(NBM - 1) % 4];
#endif
#endif
    buf_to_so->p_sdv_cam = SD_ob->p_sdvUPK;
    buf_to_so->Mb = *Mb;
    buf_to_so->sdv = SD->sdv;
    memcpy(&buf_to_so->NBU, &SD->NBU, sizeof (buf_to_so->NBU));

    /* Запись строба ЯВ на вход ПО */
    memcpy(&buf_to_so->to_str_jv, (SD->Tip_inf == SPK_TINF)? &SD_ob->to_str_jv_s: &SD_ob->to_str_jv_u, sizeof(to_str_jv_t));

#ifndef _LOC_joinFon
    buf_to_so->p_no_topFon = 1;
    buf_to_so->p_no_bottomFon = 1;
#endif
}

#ifndef _LOC_joinFon
/* Доформирование буфера ВМ ТО - СО данными фона с соседних ВМ */
void
Fon2buf_to_so(buf_to_so_t *buf_to_so,
#ifndef _ZLIB_
    joinFon_t *topFon, joinFon_t *bottomFon)
#else
    z_joinFon_t *topFon, z_joinFon_t *bottomFon)
#endif
{
    if (topFon) {
        buf_to_so->p_no_topFon = 0;
#ifndef _ZLIB_
        buf_to_so->topFon = *topFon;
#else
        memcpy(buf_to_so->z_topFon, topFon, sizeof (z_joinFon_t));
#endif
    }

    if (bottomFon) {
        buf_to_so->p_no_bottomFon = 0;
#ifndef _ZLIB_
        buf_to_so->bottomFon = *bottomFon;
#else
        memcpy(buf_to_so->z_bottomFon, bottomFon, sizeof (z_joinFon_t));
#endif
    }
}
#endif

/* Конвертирование R1 и H по результатам обработки нескольких ВМ СО к виду, потребляемому ТО */
void
so_to_conv(double Tk, int Num_BM, int N_fr, par_po_t *Par_po, par_com_t *Par_com,
    buf_so_to_t **buf_so_to, R1_t *R1, H_t *H,
#ifdef _PKOOI_O2
	R1_t *R1_l, H_t *H_l,
#endif
#ifdef _RASTR
	koef_reg_t *bij,
	Dx_t *D3, par_target_t *Par_target,
#endif
	pr_sboi_to_t *pr_sboi_to)
{
    int i_fr, cnt_r1_fr[DEF_BM_PO], i, j, m, n, m1, n1, m2;
    int BEG_ZONE_Y, NUM_ZONE_Y;
    poR1_t *poR1;
    poH_t *poH;
#ifdef _PKOOI_O2
    poR1_t *poR1_l;
    poH_t *poH_l;
#endif
    short P_sb_sync_tk[3] = {0};
#ifdef _RASTR
	int Nd_beg, Nd_end, sz;
#endif
    R1->Tk = Tk;
    R1->n_r = 0;
    for (i = 0; i < Num_BM; i++) {
		cnt_r1_fr[i] = 0;
        if (!buf_so_to[i]->P_no_so_to && abs(Tk - buf_so_to[i]->Tk) > 0.1)
            P_sb_sync_tk[i] = 1;
    }
    for (i_fr = 0; i_fr < N_fr; i_fr++) {
		R1->fr_n_r[i_fr] = 0;
        for (i = 0; i < Num_BM; i++) {
        	if (buf_so_to[i]->P_no_so_to/* || P_sb_sync_tk[i]*/)
        		continue;
        	poR1 = &buf_so_to[i]->R1;
            n = R1->n_r;
            for (j = cnt_r1_fr[i]; j < poR1->fr_n_r[i_fr] + cnt_r1_fr[i]; j++) {
                R1->pix[n].y = poR1->pix[j].y;
                R1->pix[n].x = poR1->pix[j].x;
                R1->pix[n].Af_i = poR1->pix[j].Af_i;
                R1->pix[n].n = poR1->pix[j].n;
                R1->pix[n].Af = (R1->pix[n].Af_i -
                    Par_po->S_uv.V * (Par_po->Qt) / 2) * Par_po->E;
                n++;
            }
            R1->n_r = n;
			R1->fr_n_r[i_fr] += poR1->fr_n_r[i_fr];
			cnt_r1_fr[i] += poR1->fr_n_r[i_fr];

        	poH = &buf_so_to[i]->H;
			NUM_ZONE_Y = buf_so_to[i]->NUM_ZONE_Y;
			BEG_ZONE_Y = buf_so_to[i]->BEG_ZONE_Y;
			for (m = 0; m < NUM_ZONE_Y; m++)
			    for (n = 0; n < Par_com->par_kadr.Nzo; n++) {
					m1 = m; n1 = n;
					m2 = m + BEG_ZONE_Y;
					if (N_fr > 1) {
						m1 += NUM_ZONE_Y * ((i_fr + 1) / 3);
						n1 += Par_com->par_kadr.Nzo * ((i_fr + 1) % 3);
						m2 += Par_com->par_kadr.Nzs * ((i_fr + 1) / 3);
					}
					H->z[m2][n1] = poH->z[m1][n1];
				}
        }
	}
#ifdef _PKOOI_O2
  if (R1_l) {
    R1_l->Tk = Tk;
    R1_l->n_r = 0;
    for (i = 0; i < Num_BM; i++)
		cnt_r1_fr[i] = 0;
    for (i_fr = 0; i_fr < N_fr; i_fr++) {
		R1_l->fr_n_r[i_fr] = 0;
        for (i = 0; i < Num_BM; i++) {
        	if (buf_so_to[i]->P_no_so_to || P_sb_sync_tk[i])
        		continue;
        	poR1_l = &buf_so_to[i]->R1_l;
            n = R1_l->n_r;
            for (j = cnt_r1_fr[i]; j < poR1_l->fr_n_r[i_fr] + cnt_r1_fr[i]; j++) {
                R1_l->pix[n].y = poR1_l->pix[j].y;
                R1_l->pix[n].x = poR1_l->pix[j].x;
                R1_l->pix[n].Af_i = poR1_l->pix[j].Af_i;
                R1_l->pix[n].n = poR1_l->pix[j].n;
                R1_l->pix[n].Af = (R1_l->pix[n].Af_i -
                    Par_po->S_uv.V * (Par_po->Qt) / 2) * Par_po->E;
                n++;
            }
            R1_l->n_r = n;
			R1_l->fr_n_r[i_fr] += poR1_l->fr_n_r[i_fr];
			cnt_r1_fr[i] += poR1_l->fr_n_r[i_fr];

        	poH_l = &buf_so_to[i]->H;
			NUM_ZONE_Y = buf_so_to[i]->NUM_ZONE_Y;
			BEG_ZONE_Y = buf_so_to[i]->BEG_ZONE_Y;
			for (m = 0; m < NUM_ZONE_Y; m++)
				for (n = 0; n < Par_com->par_kadr.Nzo; n++) {
					m1 = m; n1 = n;
					m2 = m + BEG_ZONE_Y;
					if (N_fr > 1) {
						m1 += NUM_ZONE_Y * ((i_fr + 1) / 3);
						n1 += Par_com->par_kadr.Nzo * ((i_fr + 1) % 3);
						m2 += Par_com->par_kadr.Nzs * ((i_fr + 1) / 3);
					}
					H_l->z[m2][n1] = poH_l->z[m1][n1];
				}
        }
	}
  }
#endif

    pr_sboi_to->Num_BM = Num_BM;
    memset(pr_sboi_to->P_no_fr, 0, sizeof (pr_sboi_to->P_no_fr));
    pr_sboi_to->P_new_fon_po = 0;
    for (i = 0; i < Num_BM; i++) {
        pr_sboi_to->P_sb_sync_tk[i] = P_sb_sync_tk[i];
        pr_sboi_to->P_no_so_to[i] = buf_so_to[i]->P_no_so_to;
      if (!pr_sboi_to->P_no_so_to[i]) {
        pr_sboi_to->ra[i].BEG_ZONE_Y = buf_so_to[i]->BEG_ZONE_Y;
        pr_sboi_to->ra[i].NUM_ZONE_Y = buf_so_to[i]->NUM_ZONE_Y;
        pr_sboi_to->ra[i].beg_y_range = buf_so_to[i]->beg_y_range;
        pr_sboi_to->ra[i].Ny_range = buf_so_to[i]->Ny_range;
        pr_sboi_to->P_pvx_po[i] = buf_so_to[i]->P_sb_po.P_pvx_po;
        pr_sboi_to->P_new_fon[i] = buf_so_to[i]->P_sb_po.P_new_fon;
        pr_sboi_to->P_new_fon_po |= pr_sboi_to->P_new_fon[i];
        pr_sboi_to->P_po[i] = buf_so_to[i]->P_sb_po.P_po;
        pr_sboi_to->P_no_kadr_li[i] = buf_so_to[i]->P_sb_po.P_no_kadr_li;
        pr_sboi_to->P_no_rez2_li[i] = buf_so_to[i]->P_sb_po.P_no_rez2_li;
        pr_sboi_to->Nr[i] = pr_sboi_to->P_po[i];
        pr_sboi_to->N_no_fr[i] = buf_so_to[i]->P_sb_po.N_no_fr;

        if (buf_so_to[i]->NUM_ZONE_Y > 0) {
            int begP_no_fr, N_P_no_fr, dopP_no_fr;

            begP_no_fr = sizeof (char) * buf_so_to[i]->beg_y_range;
            N_P_no_fr = sizeof (char) * buf_so_to[i]->Ny_range;
            dopP_no_fr = (i > 0) * NUM_STR_dopFON;
            if (N_fr > 1) {
                /* 4 строки на байт */
                begP_no_fr >>= 2;
                N_P_no_fr >>= 2;
                dopP_no_fr >>= 2;
            }
            for (i_fr = 0; i_fr < N_fr; i_fr++)
                memcpy(pr_sboi_to->P_no_fr + i_fr * P_no_fr_frgm + begP_no_fr,
                    buf_so_to[i]->P_sb_po.P_no_fr + i_fr * poP_no_fr_frgm + dopP_no_fr,
                    N_P_no_fr);
        }
#ifdef _RASTR
        bij[i] = buf_so_to[i]->bij;
		Nd_beg = Par_target->Nd2_beg[i];
        Nd_end = Par_target->Nd2_end[i];
	    sz = Nd_end - Nd_beg;
		memcpy(D3 + Nd_beg,  buf_so_to[i]->D3, sizeof(Dx_t) * sz);//???
#endif
      }
    }
}

#ifndef _WITHOUT_FK
/* Слиние данных для ФК от нескольких ВМ СО к виду, потребляемому ПРА ФК */
void
fk_so_to_merge(int Num_BM, sd_ob_t *SD_ob, sd_t *SD, par_fk_t *Par_fk,
	buf_so_to_t **buf_so_to, short *X_f, short *Y_f)
{
    int i;

    if (SD_ob->Nk % 2) {
        for (i = 0; i < Num_BM; i++) {
        	if (buf_so_to[i]->P_no_so_to)
        		continue;
            memcpy(X_f + buf_so_to[i]->beg_y_range, &(buf_so_to[i]->Stlb_fk),
                buf_so_to[i]->Ny_range * sizeof (short));
        }
    } else {
        for (i = 0; i < Num_BM; i++) {
        	if (buf_so_to[i]->P_no_so_to)
        		continue;
            memcpy(Y_f + buf_so_to[i]->beg_y_range, &(buf_so_to[i]->Stlb_fk),
                buf_so_to[i]->Ny_range * sizeof (short));
        }
    }

    for (i = 0; i < Num_BM; i++) {
    	if (buf_so_to[i]->P_no_so_to)
    		continue;
        if (SD->Tip_inf == SPK_TINF) {
            SD->Rez_fk.PFK2_sh[i] = buf_so_to[i]->PFK2;
            SD->Rez_fk.p_PFK2_sh[i] = buf_so_to[i]->p_PFK2;
            SD->Rez_fk.UFK2_sh[i] = buf_so_to[i]->UFK2;
	    }
	    if (SD->Tip_inf == UPK_TINF) {
            SD->Rez_fk.PFK2_u[i] = buf_so_to[i]->PFK2;
            SD->Rez_fk.p_PFK2_u[i] = buf_so_to[i]->p_PFK2;
            SD->Rez_fk.UFK2_u[i] = buf_so_to[i]->UFK2;
	    }
    }

}
#endif

#ifdef _FORM_IK15
void
nach_vosst(pasport_s_t *Pasp_s, char *s1)
{
    FILE *f;
    char name[256];
    char loc_mem[64], *temp = loc_mem;
    int temp_int;
//    char nk[16];

    memset(Pasp_s, 0, sizeof (pasport_s_t));
    strcpy(name, s1);
    strcat(name, "passport.txt");
    if ((f = fopen(name, "rt")) != NULL) {
        fscanf(f, " %s %s %d", temp, temp, &Pasp_s->V_form);
        fscanf(f, " %s %s %d", temp, temp, &temp_int);
        Pasp_s->T_sev.Y = (unsigned short)temp_int;
        fscanf(f, " %s %s %d", temp, temp, &temp_int);
        Pasp_s->T_sev.M = (unsigned short)temp_int;
        fscanf(f, " %s %s %d", temp, temp, &temp_int);
        Pasp_s->T_sev.D = (unsigned short)temp_int;
        fscanf(f, " %s %s %d", temp, temp, &temp_int);
        Pasp_s->T_sev.h = (unsigned short)temp_int;
        fscanf(f, " %s %s %d", temp, temp, &temp_int);
        Pasp_s->T_sev.m = (unsigned short)temp_int;
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->T_sev.s);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->dT_film);
        fscanf(f, " %s %s %d", temp, temp, &Pasp_s->Nk);
        fscanf(f, " %s %s %d", temp, temp, &Pasp_s->Nk_u);
        fscanf(f, " %s %s %d", temp, temp, &Pasp_s->Par_KA.Nka);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_KA.SHnav);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_KA.DLnav);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_KA.SHka);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_KA.SHka);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_KA.Rka);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_ORB.i);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_ORB.omega);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_ORB.IDVU);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_ORB.Rp);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_ORB.T);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->Par_ORB.IA);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->T_prog);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->T_ism);
        fscanf(f, " %s %s %lf", temp, temp, &Pasp_s->T_fact);
        fclose(f);
    } else {
        printf("Fail to open file '%s'!\n", name);
    }

#if 0

    (void) snprintf(nk, 16, "%d", SD->Nk);
    strcpy(name, s1);
    strcat(name, s2_0);
    memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));

    strcpy(SD->kadr_name, name);

    if ((f = fopen(SD->kadr_name, "rb")) != NULL) {
        fread(&SD->Pasp_k, sizeof (SD->Pasp_k), 1, f);
        fclose(f);
    } else {
        printf("Fail to open file '%s'!\n", name);
        EXIT_SIT(1);
    }
    SD->Tk = kds2000(&SD->Pasp_k.T_sev);

  if (SD->Tip_inf != SPK_TINF) {
    strcpy(name, s1);
    strcat(name, "nastr.txt");
    if ((f = fopen(name, "rt")) != NULL) {
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.dtk
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.w
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Nstr
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Ncol
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Ug_otk[0]
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Ug_otk[1]
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Ug_otk[2]
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Nstr_func
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Ncol_func
        fscanf(f, " %s %s %s", &temp, &temp, &temp); // Par_SPK.func
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.sko
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Q0
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_SPK.Eq
        fscanf(f, " "); //
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.dtk
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.w
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.Nstr
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.Ncol
        fscanf(f, " %s %s %lf", &temp, &temp, &SD->alfa_upk); // Par_UPK.Ug_otk[0]
        fscanf(f, " %s %s %lf", &temp, &temp, &SD->beta_upk); // Par_UPK.Ug_otk[1]
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.Ug_otk[2]
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.Nstr_func
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.Ncol_func
        fscanf(f, " %s %s %s", &temp, &temp, &temp); // Par_UPK.func
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.sko
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.Q0
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_UPK.Eq
        fscanf(f, " "); //
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_FKP.Nk_f
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_FKP.dtk_f
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_FKP.Nstr_f
        fscanf(f, " %s %s %f", &temp, &temp, &temp); // Par_FKP.Ncol_f
        SD->alfa_upk *= -M_PI / 180;
        SD->beta_upk *= -M_PI / 180;
    } else {
        printf("Fail to open file '%s'!\n", name);
        EXIT_SIT(1);
    }
  } else {
      SD->alfa_upk = 0.0;
      SD->beta_upk = 0.0;
  }
#endif
}
#endif

void
proc_Tk(sd_ob_t *SD_ob, double Tk)
{
    SD_ob->Tk_prev2 = SD_ob->Tk_prev;
    SD_ob->Tk_prev = SD_ob->Tk;
    SD_ob->Tk = Tk;

    /* Tk для 2-х первых кадров*/
    if (SD_ob->Tk_prev < dT_k)
        SD_ob->Tk_prev = SD_ob->Tk - dT_k;
    if (SD_ob->Tk_prev2 < dT_k)
        SD_ob->Tk_prev2 = SD_ob->Tk_prev - dT_k;
}

#if !defined _MultiCore || defined DBG_SPO_BO

void
write_SLI(char *s1, b2sli_t *b2sli, b2i01_t *b2i01, pasport_k_t *Pasp_k)
{
    FILE *f;
    char fname[256];
    int i, j;
    size_t s_wr;

    (void) snprintf(fname, 256, "%sprogram.rcd", s1);
    f = fopen(fname, "ab");
    if (f != NULL) {
        for (i = 0; i < b2sli->nz_p; i++) {
            s_wr = fwrite(&b2sli->M_SLI_p[i].T_sev, FCO_T_SEV_SZ, 1, f);
            s_wr = fwrite(&b2sli->M_SLI_p[i].Coor_KA, FCO_P_Coor_V_sko_SZ, 1, f);
            s_wr = fwrite(&b2sli->M_SLI_p[i].P_ASN, FCO_P_ASN_SZ, 1, f);
            s_wr = fwrite(&b2sli->M_SLI_p[i].M, FCO_P_M_Omega_S0_SZ, 1, f);
            s_wr = fwrite(&b2sli->M_SLI_sm[i], FCO_SM_1_SZ, 1, f);
        }
        fclose(f);
    }

    (void) snprintf(fname, 256, "%sizmer.rcd", s1);
    f = fopen(fname, "ab");
    if (f != NULL) {
        for (j = 0; j < b2sli->nz_or; j++) {
            s_wr = fwrite(&b2sli->M_SLI_or[j].T_sev, sizeof (T_sev_t), 1, f);
            for (i = 0; i < Npar_or; i++)
                s_wr = fwrite(&b2sli->M_SLI_or[j].par_or[i], PAR_OR_1_SZ, 1, f);
        }
        fclose(f);
    }

    (void) snprintf(fname, 256, "%si1.rcd", s1);
    f = fopen(fname, "ab");
    if (f != NULL) {
        for (j = 0; j < b2i01->nz_i01; j++) {
            s_wr = fwrite(&b2i01->T_sev[j], sizeof (T_sev_t), 1, f);
            s_wr = fwrite(&b2i01->cbk_i01[j], sizeof (CBK_i01_t), 1, f);
        }
        fclose(f);
    }

    (void) snprintf(fname, 256, "%sfpasp.bin", s1);
    f = fopen(fname, "ab");
    if (f != NULL) {
        s_wr = fwrite(Pasp_k, sizeof (pasport_k_t), 1, f);
        fclose(f);
    }
}

/* Чтение служебной информации */
void
read_SLI(double Tk, double dTforward, b_pr_t *B_pr, b2sli_t *b2sli, b2i01_t *b2i01, FCOupr_t *FCOupr)
{
    double t_p, t_or, t_i01 = 0, t_i01_prev = 0;
    /* Интервал времени опережающего считывания СЛИ */
//    double dTforward = 1 * dT_k;
    int Nzp, i;

    B_pr->tk = Tk;

    Nzp = 0;
    while (Nzp < Nb2p_max) {
        if (B_pr->off_p_sm + FCO_P_SM_SZ > FCOupr->buf_p_sm_sz) {
            printf("B_pr->off_p_sm(%d) + %d > FCOupr->buf_p_sm_sz(%d)!\n",
                B_pr->off_p_sm, FCO_P_SM_SZ, FCOupr->buf_p_sm_sz);
            break;
        }
        memset(&b2sli->M_SLI_p[Nzp], 0, sizeof (b2sli->M_SLI_p[Nzp]));
        memcpy(&b2sli->M_SLI_p[Nzp].T_sev, FCOupr->buf_p_sm + B_pr->off_p_sm,
            FCO_T_SEV_SZ);
        memcpy(&b2sli->M_SLI_p[Nzp].Coor_KA, FCOupr->buf_p_sm + B_pr->off_p_sm +
            FCO_T_SEV_SZ, FCO_P_Coor_V_sko_SZ);
        memcpy(&b2sli->M_SLI_p[Nzp].P_ASN, FCOupr->buf_p_sm + B_pr->off_p_sm +
            FCO_T_SEV_SZ + FCO_P_Coor_V_sko_SZ, FCO_P_ASN_SZ);
        memcpy(&b2sli->M_SLI_p[Nzp].M, FCOupr->buf_p_sm + B_pr->off_p_sm +
            FCO_T_SEV_SZ + FCO_P_Coor_V_sko_SZ + FCO_P_ASN_SZ, FCO_P_M_Omega_S0_SZ);

        memset(&b2sli->M_SLI_sm[Nzp], 0, sizeof (b2sli->M_SLI_sm[Nzp]));
        memcpy(&b2sli->M_SLI_sm[Nzp], FCOupr->buf_p_sm + B_pr->off_p_sm +
            FCO_P_1_SZ, FCO_SM_1_SZ);
        memcpy(&b2sli->M_SLI_sm[Nzp].T_sev, FCOupr->buf_p_sm + B_pr->off_p_sm,
            FCO_T_SEV_SZ);

        okrSEVsec(&b2sli->M_SLI_p[Nzp].T_sev);
        t_p = kds2000(&b2sli->M_SLI_p[Nzp].T_sev);
        if (t_p > Tk + dTforward)
            break;
        Nzp++;
        B_pr->off_p_sm += FCO_P_SM_SZ;
    }

    b2sli->nz_p = Nzp;
    b2sli->nz_sm = Nzp;

    Nzp = 0;
    while (Nzp < Nb2or_max) {
        if (B_pr->off_or + (int)FCO_OR_1_SZ > FCOupr->buf_or_sz) {
            printf("B_pr->off_or(%d) + %d > FCOupr->buf_or_sz(%d)!\n",
                B_pr->off_or, FCO_OR_1_SZ, FCOupr->buf_or_sz);
            break;
        }
        memset(&b2sli->M_SLI_or[Nzp], 0, sizeof (b2sli->M_SLI_or[Nzp]));
        memcpy(&b2sli->M_SLI_or[Nzp].T_sev, FCOupr->buf_or + B_pr->off_or,
            sizeof (T_sev_t));
        t_or = kds2000(&b2sli->M_SLI_or[Nzp].T_sev);

        if (t_or + (Npar_or - 1) * delta_or > Tk + dTforward)
            break;
        for (i = 0; i < Npar_or; i++)
            memcpy(&b2sli->M_SLI_or[Nzp].par_or[i], FCOupr->buf_or + B_pr->off_or + sizeof (T_sev_t) + i * PAR_OR_1_SZ,
                PAR_OR_1_SZ);
		b2sli->M_SLI_or[Nzp].n_m = Npar_or;
        Nzp++;
        B_pr->off_or += FCO_OR_1_SZ;
    }

    b2sli->nz_or = Nzp;

    /* Чтение i01 */
    Nzp = 0;
    while (Nzp < Nb2i01_max) {
        if (B_pr->off_i01 + FCO_i01_SZ > FCOupr->buf_i01_sz) {
            printf("B_pr->off_i01(%d) + %d > FCOupr->buf_i01_sz(%d)!\n",
                B_pr->off_i01, FCO_i01_SZ, FCOupr->buf_i01_sz);
            break;
        }
        memset(&b2i01->cbk_i01[Nzp], 0, sizeof (b2i01->cbk_i01[Nzp]));
        memcpy(&b2i01->T_sev[Nzp], FCOupr->buf_i01 + B_pr->off_i01,
            FCO_T_SEV_SZ);
        memcpy(&b2i01->cbk_i01[Nzp], FCOupr->buf_i01 + B_pr->off_i01 +
            FCO_T_SEV_SZ, CBK_i01_SZ);

//        okrSEVsec(&b2i01->T_sev[Nzp]);
        if (Nzp > 0) t_i01_prev = t_i01;
        t_i01 = kds2000(&b2i01->T_sev[Nzp]);
        if (t_i01 > Tk)
            break;
        if (Nzp > 0 && (t_i01 - t_i01_prev) < 3.99)
            break;
        b2i01->tpr[Nzp] = t_i01;
        Nzp++;
        B_pr->off_i01 += FCO_i01_SZ;
    }

    b2i01->nz_i01 = Nzp;
}

#endif /* !defined _MultiCore || defined DBG_SPO_BO */

/* Информация от БАО-В (И2) */
void
convCBK_i02(CBK_i02_t *i02, _par_sis_v *par_sis_v)
{
    int i;

    memset(par_sis_v, 0, sizeof (_par_sis_v));

    /* Контроль i02->csumSIS; */

    par_sis_v->Ns = i02->numSIS;
    par_sis_v->Nom_s = i02->nomSIS;
    UTCp3Tsev((T_UTCp3_t *)&i02->tSIS, 0, &par_sis_v->T_sev);

    for (i = 0; i < par_sis_v->Ns; i++) {
        par_sis_v->par_s[i].cl = i02->SEGM_SIS[i].classSIS;
        par_sis_v->par_s[i].t = i02->SEGM_SIS[i].tst;
        par_sis_v->par_s[i].dt = i02->SEGM_SIS[i].tml;
        par_sis_v->par_s[i].YY = i02->SEGM_SIS[i].YY;
        par_sis_v->par_s[i].XX = i02->SEGM_SIS[i].XX;
    }
}

/* Параметры внешних объектов (И3) */
void
convCBK_i03(CBK_i03_t *i03, m_sli_sm_t *sli_sm)
{

    memset(sli_sm, 0, sizeof (m_sli_sm_t));

    UTCp3Tsev((T_UTCp3_t *)&i03->tUTC, 0, &sli_sm->T_sev);

    sli_sm->Coor_S.X = i03->Xc;
    sli_sm->Coor_S.Y = i03->Yc;
    sli_sm->Coor_S.Z = i03->Zc;

    sli_sm->Coor_M.X = i03->Xl;
    sli_sm->Coor_M.Y = i03->Yl;
    sli_sm->Coor_M.Z = i03->Zl;
}

/* Программная информация об ориентации КА (И4) */
void
convCBK_i04(CBK_i04_t *i04, m_sli_p_t *sli_p)
{
    int i;

    UTCp3Tsev((T_UTCp3_t *)&i04->t_p, 0, &sli_p->T_sev);

    for (i = 0; i < 9; i++)
        sli_p->M[i] = i04->M[i];

    sli_p->Omega_KA.X = i04->Om[0];
    sli_p->Omega_KA.Y = i04->Om[1];
    sli_p->Omega_KA.Z = i04->Om[2];

    sli_p->S0 = i04->t_z;
}

/* Параметры движения ЦМ (И5) */
void
convCBK_i05(CBK_i05_t *i05, m_sli_p_t *sli_p)
{
    UTCp3Tsev((T_UTCp3_t *)&i05->t_p, 0, &sli_p->T_sev_i05);

    sli_p->P_ASN = i05->pASN;

    sli_p->Coor_KA.X = i05->rKA[0];
    sli_p->Coor_KA.Y = i05->rKA[1];
    sli_p->Coor_KA.Z = i05->rKA[2];

    sli_p->V_KA.X = i05->vKA[0];
    sli_p->V_KA.Y = i05->vKA[1];
    sli_p->V_KA.Z = i05->vKA[2];

    sli_p->sko_KA.X = i05->SKO[0];
    sli_p->sko_KA.Y = i05->SKO[1];
    sli_p->sko_KA.Z = i05->SKO[2];
}

/* Измеренная информация об ориентации КА (И6) */
void
convCBK_i06(CBK_i06_t *i06, m_sli_or_t *sli_or)
{
    int i, k;

    memset(sli_or, 0, sizeof (m_sli_or_t));

    UTCp3Tsev(&i06->t_p, 1, &sli_or->T_sev);

    /* Контроль i06->KC = 0; */

    /* Контроль i06->KK = 0; */

    for (k = 0; k < NUM_TAKT_UKP; k++) {
        for (i = 0; i < 9; i++)
            sli_or->par_or[k].M[i] = i06->UKP_DATA[k].G[i];
        sli_or->par_or[k].Omega_KA.X = i06->UKP_DATA[k].Om[0];
        sli_or->par_or[k].Omega_KA.Y = i06->UKP_DATA[k].Om[1];
        sli_or->par_or[k].Omega_KA.Z = i06->UKP_DATA[k].Om[2];
        sli_or->par_or[k].p_ori = i06->UKP_DATA[k].flags.pr_tochn;
    }
}

#ifndef _MultiCore
/* Моделирование входа от ЦБК */

/* Служебная информация БАО и управление режимами (И1) */
void
formCBK_i01(CBK_i01_t *_i01, CBK_i01_t *i01)
{
    memcpy(i01, _i01, sizeof (*i01));

#ifndef OLD_BAO_SLI01
    /* Состояние СЗК: 1/5 16ЗСЗК-ОК, 0/1 – Открыты/Закрыты */
    i01->sostSZK = !i01->sostSZK;
#endif
}

/* Информация от БАО-В (И2) */
void
formCBK_i02(_par_sis_v *par_sis_v, CBK_i02_t *i02)
{
    int i;

    memset(i02, 0, sizeof (*i02));

    i02->numSIS = par_sis_v->Ns;
    i02->nomSIS = par_sis_v->Nom_s;
    Tsev2UTCp3(&par_sis_v->T_sev, (T_UTCp3_t *)&i02->tSIS, 0);

    for (i = 0; i < par_sis_v->Ns; i++) {
        i02->SEGM_SIS[i].classSIS = par_sis_v->par_s[i].cl;
        i02->SEGM_SIS[i].tst = par_sis_v->par_s[i].t;
        i02->SEGM_SIS[i].tml = par_sis_v->par_s[i].dt;
        i02->SEGM_SIS[i].YY = par_sis_v->par_s[i].YY;
        i02->SEGM_SIS[i].XX = par_sis_v->par_s[i].XX;
    }

    i02->csumSIS = 0;
}

/* Параметры внешних объектов (И3) */
void
formCBK_i03(T_sev_t *T_sev, m_sli_sm_t *sli_sm, CBK_i03_t *i03)
{
    memset(i03, 0, sizeof (*i03));

    Tsev2UTCp3(T_sev, (T_UTCp3_t *)&i03->tUTC, 0);

    i03->Xc = sli_sm->Coor_S.X;
    i03->Yc = sli_sm->Coor_S.Y;
    i03->Zc = sli_sm->Coor_S.Z;

    i03->Xl = sli_sm->Coor_M.X;
    i03->Yl = sli_sm->Coor_M.Y;
    i03->Zl = sli_sm->Coor_M.Z;
}

/* Программная информация об ориентации КА (И4) */
void
formCBK_i04(T_sev_t *T_sev, m_sli_p_t *sli_p, CBK_i04_t *i04)
{
    int i;

    memset(i04, 0, sizeof (*i04));

    Tsev2UTCp3(T_sev, (T_UTCp3_t *)&i04->t_p, 0);

    for (i = 0; i < 9; i++)
        i04->M[i] = sli_p->M[i];

    i04->Om[0] = sli_p->Omega_KA.X;
    i04->Om[1] = sli_p->Omega_KA.Y;
    i04->Om[2] = sli_p->Omega_KA.Z;

    i04->t_z = sli_p->S0;
}

/* Параметры движения ЦМ (И5) */
void
formCBK_i05(T_sev_t *T_sev, m_sli_p_t *sli_p, CBK_i05_t *i05)
{
    memset(i05, 0, sizeof (*i05));

    Tsev2UTCp3(T_sev, (T_UTCp3_t *)&i05->t_p, 0);

    i05->pASN = sli_p->P_ASN;

    i05->rKA[0] = sli_p->Coor_KA.X;
    i05->rKA[1] = sli_p->Coor_KA.Y;
    i05->rKA[2] = sli_p->Coor_KA.Z;

    i05->vKA[0] = sli_p->V_KA.X;
    i05->vKA[1] = sli_p->V_KA.Y;
    i05->vKA[2] = sli_p->V_KA.Z;

    i05->SKO[0] = sli_p->sko_KA.X;
    i05->SKO[1] = sli_p->sko_KA.Y;
    i05->SKO[2] = sli_p->sko_KA.Z;
}

/* Измеренная информация об ориентации КА (И6) */
void
formCBK_i06(T_sev_t *T_sev, m_sli_or_t *sli_or, CBK_i06_t *i06)
{
    int i, k;

    memset(i06, 0, sizeof (*i06));

    Tsev2UTCp3(T_sev, &i06->t_p, 1);

    i06->KK = 0;

    for (k = 0; k < NUM_TAKT_UKP; k++) {
        for (i = 0; i < 9; i++)
            i06->UKP_DATA[k].G[i] = sli_or->par_or[k].M[i];
        i06->UKP_DATA[k].Om[0] = sli_or->par_or[k].Omega_KA.X;
        i06->UKP_DATA[k].Om[1] = sli_or->par_or[k].Omega_KA.Y;
        i06->UKP_DATA[k].Om[2] = sli_or->par_or[k].Omega_KA.Z;
        i06->UKP_DATA[k].flags.pr_tochn = sli_or->par_or[k].p_ori;
    }

    i06->KC = 0;
}

/* Время  UTC */
void
formCBK_i12(double t4sec, CBK_i12_t *i12)
{
    T_sev_t T_sev;
    int Nsut;

    memset(i12, 0, sizeof (*i12));

    Nsut = DBL2INT(t4sec / 86400.0);
    t4sec -= (86400.0 * Nsut);

    SKD2000(Nsut, t4sec, &T_sev);
    Tsev2UTCp3(&T_sev, (T_UTCp3_t *)&i12->tCM_ACH, 0);
}

typedef struct
{
    unsigned short ns, no, numa;
    short pixs[Nx_max];
}
izp_t;

int
Next_izp(int Nk, char *s1, char *s2_0, izp_t *izp, long off)
{
    FILE *f = NULL;
    size_t rd_cnt;
    char name[256], nk[16];
    int _Nk;

    (void) snprintf(nk, 16, "%d", Nk);
    sscanf(nk, "%d", &_Nk);
    if (_Nk != Nk) {
        printf("Next_izp: Nk %d, nk %s, _Nk %d\n", Nk, nk, _Nk);
        return -1;
    }
    strcpy(name, s1);
    strcat(name, "/");
    strcat(name, s2_0);
    memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));

    if ((f = fopen(name, "rb")) != NULL) {
        fseek(f, off, SEEK_SET);
        rd_cnt = fread(izp, sizeof (char), 8, f);
        if (rd_cnt != 8) {
            fclose(f);
            return -1;
        }
        if (izp->numa > 1) {
            rd_cnt = fread(&izp->pixs[1], sizeof (short), izp->numa - 1, f);
            if (rd_cnt != izp->numa - 1) {
                fclose(f);
                printf("Error: %d - can not fread %d from '%s'\n",
                    rd_cnt, izp->numa - 1, name);
                return -1;
            }
        }
        fclose(f);
    } else {
        printf("Error: can not fopen '%s'\n", name);
        return -1;
    }
    return 0;
}

int
Get_chksum(int Nk, char *s1, char *s2_0, unsigned short *chksum, long off)
{
    FILE *f;
    char name[256], nk[16];
    int _Nk;

    (void) snprintf(nk, 16, "%d", Nk);
    sscanf(nk, "%d", &_Nk);
    if (_Nk != Nk) {
        printf("Next_izp: Nk %d, nk %s, _Nk %d\n", Nk, nk, _Nk);
        return -1;
    }
    strcpy(name, s1);
    strcat(name, "/");
    strcat(name, s2_0);
    memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));

    if ((f = fopen(name, "rb")) != NULL) {
        fseek(f, off, SEEK_SET);
        fread(chksum, sizeof (unsigned short), 1, f);
        fclose(f);
    } else {
        printf("Fail to open file '%s'!\n", name);
        return -1;
    }
    return 0;
}

void
procIZP(int Nk, char *s_dc, short *X, unsigned int num_pixs, unsigned int nx)
{
    unsigned int NumIzp = 0;
    unsigned short chksum_fon0 = 0;
    unsigned short chksum_cim0 = 0;
    unsigned int chksum_fon = 0;
    unsigned int chksum_cim = 0;
    unsigned int j;
    size_t izp_len;
    long off;
    izp_t *izp, buf_izp;

    izp = &buf_izp;

    chksum_fon = checksum(X, num_pixs * sizeof (short));

    off = 0;
    if (Get_chksum(Nk, s_dc, "dc0000.bin", &chksum_fon0, off)) {
        return;
    }
    off += 2;
    Get_chksum(Nk, s_dc, "dc0000.bin", &chksum_cim0, off);
    off += 2;

    /* Вставка подыгрыша */
    NumIzp = 0;
    while (1) {
        if (Next_izp(Nk, s_dc, "dc0000.bin", izp, off))
            break;
        NumIzp++;
        izp_len = sizeof (izp_t) -
            (Nx_max - izp->numa) * sizeof (short);
        off += izp_len;
        for (j = 0; j < (unsigned int)izp->numa; j++)
            X[izp->ns * nx + izp->no + j] = izp->pixs[j];
    }
    printf("Nk %d: %d izp\n", Nk, NumIzp);
    if (chksum_fon != (unsigned int)chksum_fon0)
        printf("Error Nk %d: chksum_fon(0x%X) != chksum_fon0(0x%X)\n",
            Nk, chksum_fon, (int)chksum_fon0);
    chksum_cim = checksum(X, num_pixs * sizeof (short));
    if (chksum_cim != (unsigned int)chksum_cim0)
        printf("Error Nk %d: chksum_cim(0x%X) != chksum_cim0(0x%X)\n",
            Nk, chksum_cim, (int)chksum_cim0);
}
#endif

#if !defined _MultiCore || defined DBG_SPO_BO

void
nach_vosst_k(sd_ob_t *SD_ob, sd_t *SD, par_com_t *Par_com, par_com_t *Par_com_spk, int *stop, FCOupr_t *FCOupr, int ic,
             char *s1, char **s2_0, char *s_dc, short *X,
#ifndef _MultiCore
             struct _finddata_t *s1_fileinfo2
#else
             void *s1_fileinfo2
#endif
             )
{
    unsigned int num_pixs, nx;
    int Nk_lim;
    pasport_k_t *Pasp_k;
#ifndef _BAO_PI2
	double psi_Z, psi_Y;
	double az, bet, Ncol_c, Nstr_c;
    int pazb, pru;
#endif
#ifndef _MultiCore
    FILE *f;
    char name[256], nk[16];
#endif
#ifdef _SO_10to8
    int i, k;
#endif

//    if (SD->rastrUPKizm != 1) {
        memcpy(&SD->Pasp_k_prev2, &SD->Pasp_k_prev, sizeof (pasport_k_t));
        memcpy(&SD->Pasp_k_prev, &SD->Pasp_k, sizeof (pasport_k_t));
//    }
    memset(&SD->Pasp_k, 0, sizeof (pasport_k_t));

    Nk_lim = (ic == 0)? FCOupr->nkadrs: FCOupr->nkadrs2;

#ifndef _MultiCore
    if (SD_ob->Nk >= Nk_lim && ic == 1 && SD->Tip_inf != FKP4_TINF) {
        /* Проверить, нет ли кадров ФКПЧ */
        if (CheckFCOfkp4(s1, s1_fileinfo2, s2_0, FKP4_TINF, FCOupr)) {
            /* Моделирование изменения растра УПК */
            SD->rastrUPKizm = 1;
            Nk_lim = (ic == 0)? FCOupr->nkadrs: FCOupr->nkadrs2;
        }
    }
#endif

    if (SD_ob->Nk < Nk_lim) {
        Pasp_k = (ic == 0)? FCOupr->M_Pasp_k: FCOupr->M_Pasp_k_2;
        memcpy(&SD->Pasp_k, &Pasp_k[SD_ob->Nk], sizeof (pasport_k_t));
//-----------------------------
#ifndef _BAO_PI2
		if (SD->Tip_inf != SPK_TINF) {
		    if (SD->Pasp_k.P_PSI) {
                ((Ug_t *)&SD->Pasp_k.Coor_frag.Ug_pov)->Psi._y = SD->Pasp_k.Coor_frag.Nstr_c;
                ((Ug_t *)&SD->Pasp_k.Coor_frag.Ug_pov)->Psi._z = SD->Pasp_k.Coor_frag.Ncol_c;
                // Пересчет в пиксели центра УПК
                psi_Y = Psi2Rad(SD->Pasp_k.Coor_frag.Nstr_c);
                psi_Z = Psi2Rad(SD->Pasp_k.Coor_frag.Ncol_c);
                XMO_OH_2741(Par_com, Ny_upk/2, Nx_max/2, psi_Z, psi_Y, &az, &bet, &pazb);
                if (pazb == 0) {
                    XMO_OH_2732(Par_com_spk, az, bet, &Nstr_c, &Ncol_c, &pazb);
                    SD->Pasp_k.Coor_frag.Ncol_c = (unsigned short)Ncol_c;
                    SD->Pasp_k.Coor_frag.Nstr_c = (unsigned short)Nstr_c;
                }
            } else {
                XMO_OH_2731( Par_com, SD->Pasp_k.Coor_frag.Ncol_c, SD->Pasp_k.Coor_frag.Nstr_c, &az, &bet, &pazb);
                if (pazb == 0) {
                    XMO_OH_276(Par_com, az, bet, &psi_Z, &psi_Y, &pru);
                    ((Ug_t *)&SD->Pasp_k.Coor_frag.Ug_pov)->Psi._y = Rad2Psi(psi_Y);
                    ((Ug_t *)&SD->Pasp_k.Coor_frag.Ug_pov)->Psi._z = Rad2Psi(psi_Z);
                }
            }
		}
#endif
//-----------------------------

        if (Par_com->par_kadr.nx != SD->Pasp_k.Coor_frag.N &&
                SD->Pasp_k_prev.Coor_frag.N != SD->Pasp_k.Coor_frag.N) {
            printf("Error: Par_com->nx (%d) != SD->Pasp_k.Coor_frag.N (%d)\n",
                Par_com->par_kadr.nx, SD->Pasp_k.Coor_frag.N);
        }

        if (Par_com->par_kadr.ny != SD->Pasp_k.Coor_frag.M &&
                SD->Pasp_k_prev.Coor_frag.M != SD->Pasp_k.Coor_frag.M) {
            printf("Error: Par_com->ny (%d) != SD->Pasp_k.Coor_frag.M (%d)\n",
                Par_com->par_kadr.ny, SD->Pasp_k.Coor_frag.M);
        }
    } else {
        printf("Nk(%d) >= Nk_lim(%d)\n", SD_ob->Nk, Nk_lim);
        memcpy(&SD->Pasp_k, &SD->Pasp_k_prev, sizeof (pasport_k_t));
    }

    if ((SD_ob->Nk >= Nk_lim + 2) ||
        (ic == 1 && SD_ob->Nk >= Nk_lim && FCOupr->nkadrs2 < FCOupr->nkadrs)) {
    	/* С учетом 2-х кадров буферизации */
        *stop = 1;
    }

    if (!(*stop)) {

        if (X && SD_ob->Nk < Nk_lim) {
            num_pixs = SD->Pasp_k.Coor_frag.N * SD->Pasp_k.Coor_frag.M;
            nx = SD->Pasp_k.Coor_frag.N;
#ifndef _MultiCore
            (void) snprintf(nk, 16, "%d", SD_ob->Nk);
            strcpy(name, s1);
            strcat(name, *s2_0);
            memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));
            strcpy(SD->kadr_name, name);

            f = fopen(SD->kadr_name, "rb");
            if (f == NULL) {
                *stop = 1;
                return;
            }
            fseek(f, 48, SEEK_SET);

            if (SD->Pasp_k.Coor_frag.M == Ny_fkp4)
                num_pixs *= MAX_FRAGM_FKP4;

            fread(X, sizeof (short), num_pixs, f);
//            { unsigned int i; for (i = 0; i < num_pixs; i++) X[i] = 0x3ff * (i % 2);}

            if (s_dc) {
                /* Задан каталог результатов выделения подыгрыша ЦИМИТ */
                procIZP(SD_ob->Nk, s_dc, X, num_pixs, nx);
            }
        fclose(f);

#else
#ifdef _ZLIB_
//        mc_prepare_zkdr(SD->kadr_name, X, num_pixs);
#endif
#endif
#ifdef _SO_10to8
        /* Эмуляция эффекта приведения видеосигнала к 8 битам в ИК-15 */
        for (i = 0; i < (int)num_pixs; i++)
            X[i] &= 0x3fc;
#ifdef _SO_10to8_prorezh_upk
        /* Эмуляция эффекта прореживания и восстановления видеосигнала УПК в ИК-15 */
        if (SD->Tip_inf != SPK_TINF) {
            for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++)
                for (k = 0; k < (SD->Pasp_k.Coor_frag.N - 1) / 2; k++)
                    X[i * SD->Pasp_k.Coor_frag.N + 2 * k + 1] =
                        (X[i * SD->Pasp_k.Coor_frag.N + 2 * k] +
                        X[i * SD->Pasp_k.Coor_frag.N + 2 * (k + 1)]) >> 1;
                if (SD->Pasp_k.Coor_frag.N % 2 == 0)
                    for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++)
                        X[(i + 1) * SD->Pasp_k.Coor_frag.N - 1] =
                            X[(i + 1) * SD->Pasp_k.Coor_frag.N - 2];
        }
#endif
#endif
        }
    }
}

/* Инициализация структуры данных фильма фильмотеки ФЦО */
void
InitFCOupr(int both_cam, int nk1, int numk4inp,
    char *film_path, int tinf_1,
    char *film_path_2, int tinf_2,
    char *sis_bao_v_path, FCOupr_t *FCOupr)
{
    FILE *f;
    char fname[256];
	char *slash = "";
    size_t s1_len;
    //int ret = 0;
    int numk_lim;
#ifndef _MultiCore
    int nk;
#endif
    int fpasp_flag = 1;
    long sz;

    if (CBK_i01_SZ != sizeof (CBK_i01_t)) {
        printf("Error: CBK_i01_SZ(%d) != sizeof (CBK_i01_t)(%d)\n", CBK_i01_SZ, sizeof (CBK_i01_t));
        exit(-1);
    }

    memset(FCOupr, 0, sizeof (FCOupr_t));
    FCOupr->both_cam = both_cam;
    FCOupr->nk1 = nk1;
    FCOupr->nkadrs = 0;
    FCOupr->nkadrs2 = 0;

    if (numk4inp > 0)
    	numk_lim = numk4inp + nk1;
    else
    	numk_lim = FCO_KADRS_MAX;

    s1_len = strlen(film_path);
    if (s1_len && !(film_path[s1_len - 1] == '/' || film_path[s1_len - 1] == '\\')) {
        slash = "/";
#ifndef _MultiCore
        FCOupr->bukvaFU = film_path[s1_len - 4];
#endif
    }
#ifndef _MultiCore
    else
        FCOupr->bukvaFU = film_path[s1_len - 5];
#endif
#ifndef _MultiCore
    FCOupr->PFR_UPK = (tinf_2 == FKP4_TINF)? 1: 0;
#endif

	/* Проверить наличие файла паспортов */
	(void) snprintf(fname, 256, "%s%sfpasp.bin", film_path, slash);
    f = fopen(fname, "rb");
    if (f != NULL) {
        FCOupr->nkadrs = fread(&FCOupr->M_Pasp_k[0],
                sizeof (pasport_k_t), FCO_KADRS_MAX, f);
		fclose(f);
		if (FCOupr->nkadrs > numk_lim)
			FCOupr->nkadrs = numk_lim;
        FCOupr->nkadrs2 = FCOupr->nkadrs; 
	} else {
        fpasp_flag = 0;
	}

#ifndef _MultiCore
	/* Добавление паспортов из хвоста фильма */
    while (FCOupr->nkadrs < numk_lim) {
        (void) snprintf(fname, 256, "%s%sr%c%.4d.q10", film_path, slash,
        	(int)LETTER_TINF(tinf_1), FCOupr->nkadrs);
        if ((f = fopen(fname, "rb")) != NULL) {
            fread(&FCOupr->M_Pasp_k[FCOupr->nkadrs],
                sizeof (pasport_k_t), 1, f);
            fclose(f);
            FCOupr->nkadrs++;
            fpasp_flag = 0;
        } else {
            break;
        }
    };

	/* Добавление паспортов из начала фильма */
    nk = FCOupr->nk1;
    while (FCOupr->M_Pasp_k[nk].T_sev.Y == 0) {
        (void) snprintf(fname, 256, "%s%sr%c%.4d.q10", film_path, slash,
        	(int)LETTER_TINF(tinf_1), nk);
        if ((f = fopen(fname, "rb")) != NULL) {
            fread(&FCOupr->M_Pasp_k[nk],
                sizeof (pasport_k_t), 1, f);
            fclose(f);
            fpasp_flag = 0;
        } else {
            break;
        }
        nk++;
    };

    if (fpasp_flag == 0) {
        /* Сохраним файл паспортов на будущее */
        (void) snprintf(fname, 256, "%s%sfpasp.bin", film_path, slash);
        f = fopen(fname, "wb");
        if (f != NULL) {
            fwrite(&FCOupr->M_Pasp_k[0], sizeof (pasport_k_t), FCOupr->nkadrs, f);
            fclose(f);
            fpasp_flag = 1;
        }
    }
#endif

    (void) snprintf(fname, 256, "%s%sprogram.rcd", film_path, slash);
    f = fopen(fname, "rb");
    if (f != NULL) {
#ifndef _MultiCore
        fseek(f, 0, SEEK_END);
        sz = ftell(f);
        if (sz > FCO_BUF_P_SM_SZ)
            sz = FCO_BUF_P_SM_SZ;
        fseek(f, 0, SEEK_SET);
#else
        sz = FCO_BUF_P_SM_SZ;
#endif
        fread(FCOupr->buf_p_sm, sz, 1, f);

        fclose(f);
    } else {
        sz = 0;
    }
    FCOupr->buf_p_sm_sz = (int)sz;
    FCOupr->num_p_sm = FCOupr->buf_p_sm_sz / (FCO_P_1_SZ + FCO_SM_1_SZ);

    (void) snprintf(fname, 256, "%s%sizmer.rcd", film_path, slash);
    f = fopen(fname, "rb");
    if (f != NULL) {
#ifndef _MultiCore
        fseek(f, 0, SEEK_END);
        sz = ftell(f);
        if (sz > FCO_BUF_OR_SZ) {
            sz = FCO_BUF_OR_SZ;
            printf("Warn: %s sz(%d) > FCO_BUF_OR_SZ(%d)\n", fname, (int)sz, FCO_BUF_OR_SZ);
        }
        fseek(f, 0, SEEK_SET);
#else
        sz = FCO_BUF_OR_SZ;
#endif
        fread(FCOupr->buf_or, sz, 1, f);

        fclose(f);
    } else {
        sz = 0;
    }
    FCOupr->buf_or_sz = (int)sz;
    FCOupr->num_or = FCOupr->buf_or_sz / FCO_OR_1_SZ;

    (void) snprintf(fname, 256, "%s%si1.rcd", (!both_cam)? film_path: film_path_2, slash);
    f = fopen(fname, "rb");
    if (f != NULL) {
#ifndef _MultiCore
        fseek(f, 0, SEEK_END);
        sz = ftell(f);
        if (sz > FCO_BUFi01_SZ)
            sz = FCO_BUFi01_SZ;
        fseek(f, 0, SEEK_SET);
#else
        sz = FCO_BUFi01_SZ;
#endif
        fread(FCOupr->buf_i01, sz, 1, f);

        fclose(f);
    } else {
        sz = 0;
    }
    FCOupr->buf_i01_sz = (int)sz;
    FCOupr->num_i01 = FCOupr->buf_i01_sz / FCO_i01_SZ;

    memset(FCOupr->buf_SIS_BAO_V, 0, sizeof (FCOupr->buf_SIS_BAO_V));
    (void) snprintf(fname, 256, "%s%ssisbao-v.bin", sis_bao_v_path, slash);
    f = fopen(fname, "rb");
    if (f != NULL) {
#ifndef _MultiCore
        fseek(f, 0, SEEK_END);
        sz = ftell(f);
        if (sz > FCO_BUF_SIS_BAO_V_SZ)
            sz = FCO_BUF_SIS_BAO_V_SZ;
        fseek(f, 0, SEEK_SET);
#else
        sz = FCO_BUF_SIS_BAO_V_SZ;
#endif
        fread(FCOupr->buf_SIS_BAO_V, sz, 1, f);

        fclose(f);
    } else {
        sz = 0;
    }
    FCOupr->buf_SIS_BAO_V_sz = (int)sz;
    FCOupr->buf_SIS_BAO_V_off = 0;

    if (both_cam) {
    	/* Проверить наличие файла паспортов */

		slash = ""; s1_len = strlen(film_path_2);
	    if (s1_len && !(film_path_2[s1_len - 1] == '/' || film_path_2[s1_len - 1] == '\\')) {
	        slash = "/";
	    }

	    if (strcmp(film_path, film_path_2) != 0) {
			(void) snprintf(fname, 256, "%s%sfpasp.bin", film_path_2, slash);
			f = fopen(fname, "rb");
			if (f != NULL) {
				FCOupr->nkadrs2 = fread(&FCOupr->M_Pasp_k_2[0],
					sizeof (pasport_k_t), FCO_KADRS_MAX, f);
				fclose(f);
                fpasp_flag = 1;
			} else {
                fpasp_flag = 0;
            }
    	}

#ifndef _MultiCore
        /* Добавление паспортов из хвоста фильма */
        while (FCOupr->nkadrs2 < FCOupr->nkadrs) {
            (void) snprintf(fname, 256, "%s%sr%c%.4d.q10", film_path_2, slash,
            	(int)LETTER_TINF(tinf_2), FCOupr->nkadrs2);
            if ((f = fopen(fname, "rb")) != NULL) {
                fread(&FCOupr->M_Pasp_k_2[FCOupr->nkadrs2],
                    sizeof (pasport_k_t), 1, f);
                fclose(f);
                FCOupr->nkadrs2++;
                fpasp_flag = 0;
            } else {
                break;
            }
        }

	    /* Добавление паспортов из начала фильма */
        nk = FCOupr->nk1;
        while (FCOupr->M_Pasp_k_2[nk].T_sev.Y == 0) {
            (void) snprintf(fname, 256, "%s%sr%c%.4d.q10", film_path_2, slash,
        	    (int)LETTER_TINF(tinf_2), nk);
            if ((f = fopen(fname, "rb")) != NULL) {
                fread(&FCOupr->M_Pasp_k_2[nk],
                    sizeof (pasport_k_t), 1, f);
                fclose(f);
                fpasp_flag = 0;
            } else {
                break;
            }
            nk++;
        };

        if (fpasp_flag == 0 && strcmp(film_path, film_path_2) != 0) {
            /* Сохраним файл паспортов на будущее */
			(void) snprintf(fname, 256, "%s%sfpasp.bin", film_path_2, slash);
            f = fopen(fname, "wb");
            if (f != NULL) {
                fwrite(&FCOupr->M_Pasp_k_2[0], sizeof (pasport_k_t), FCOupr->nkadrs2, f);
                fclose(f);
                fpasp_flag = 1;
            }
        }
#endif
    }
}

void
read_SIS(double Tk, sis_bao_v_t *SIS_BAO_V, FCOupr_t *FCOupr)
{
    int i, j = 0, sz;
    double t_sis;

    SIS_BAO_V->Nsis = 0;
    i = 0;
    do {
        sz = sizeof (SIS_BAO_V->par_sis_v[i]) - sizeof (SIS_BAO_V->par_sis_v[i].par_s);
        if (FCOupr->buf_SIS_BAO_V_off + sz > FCOupr->buf_SIS_BAO_V_sz)
            break;
        memcpy(&SIS_BAO_V->par_sis_v[i], FCOupr->buf_SIS_BAO_V + FCOupr->buf_SIS_BAO_V_off, sz);
        if (SIS_BAO_V->par_sis_v[i].T_sev.Y == 0) {
            FCOupr->buf_SIS_BAO_V_off = FCOupr->buf_SIS_BAO_V_sz;
            break;
        }
        t_sis = kds2000(&SIS_BAO_V->par_sis_v[i].T_sev);
        if (!(t_sis < Tk))
            break;
        FCOupr->buf_SIS_BAO_V_off += sz;
        for (j = 0; j < SIS_BAO_V->par_sis_v[i].Ns; j++) {
            sz = sizeof (SIS_BAO_V->par_sis_v[i].par_s[j]);
            if (FCOupr->buf_SIS_BAO_V_off + sz > FCOupr->buf_SIS_BAO_V_sz)
                break;
            memcpy(&SIS_BAO_V->par_sis_v[i].par_s[j], FCOupr->buf_SIS_BAO_V + FCOupr->buf_SIS_BAO_V_off, sz);
            FCOupr->buf_SIS_BAO_V_off += sz;
        }
        if (!(t_sis > Tk - dT_k))
            continue;
        i++;
    } while (i < Nsis_max);
    SIS_BAO_V->Nsis = i;
}

void
empty_SIS(char *s1)
{
    char name[256];
    FILE *fs;

    snprintf(name, 256, "%s/sisbao-v.bin", s1);
    if ((fs = fopen(name, "wb")) != NULL)
        fclose(fs);
}

void
write_SIS(sis_bao_v_t *SIS_BAO_V, char *s1)
{
    char name[256];
    FILE *fs;
    int i, j = 0;
    size_t s_wr;

    snprintf(name, 256, "%s/sisbao-v.bin", s1);
    if ((fs = fopen(name, "ab+")) != NULL) {
        for (i = 0; i < SIS_BAO_V->Nsis; i++) {
            s_wr = fwrite(&SIS_BAO_V->par_sis_v[i],
                sizeof (SIS_BAO_V->par_sis_v[i]) - sizeof (SIS_BAO_V->par_sis_v[i].par_s), 1, fs);
            if (s_wr != 1)
                break;
            s_wr = 0;
            for (j = 0; j < SIS_BAO_V->par_sis_v[i].Ns; j++) {
                s_wr = fwrite(&SIS_BAO_V->par_sis_v[i].par_s[j],
                    sizeof (SIS_BAO_V->par_sis_v[i].par_s[j]), 1, fs);
                if (s_wr != 1)
                    break;
            }
            if (s_wr != 1)
                break;
        }
        fclose(fs);
    }
}

#endif /* !defined _MultiCore || defined DBG_SPO_BO */

#ifdef _FK_BAO
/* Формирование данных ОК по результатам ФК-БАО */
void
OK_FormRezFK_BAO_S(resFK_BAO_t *resFK_BAO,
    FK_BAO_ParOtUVP_StruType *FK_BAO_ParOtUVP_S)
{
    const int nbytes = sizeof (FK_BAO_ParOtUVP_S->RezKrStroba[0]);
    int i, j, nbit;
    unsigned char *bytes;

    memset(resFK_BAO, 0, sizeof (resFK_BAO_t));

    resFK_BAO->FK_VypolnenS = !(FK_BAO_ParOtUVP_S->SostFK.FK_Vypolnen == 0);

  if (resFK_BAO->FK_VypolnenS) {

    FK_BAO_ParOtUVP_S->SostFK.FK_Vypolnen = 0;

    resFK_BAO->ObschRezS = !FK_BAO_ParOtUVP_S->RezVsehKr.ObschRez;
    resFK_BAO->Rez1KrS = !FK_BAO_ParOtUVP_S->RezVsehKr.Rez1Kr;
    resFK_BAO->Rez2KrS = !FK_BAO_ParOtUVP_S->RezVsehKr.Rez2Kr;
    resFK_BAO->Rez3KrS = !FK_BAO_ParOtUVP_S->RezVsehKr.Rez3Kr;
    resFK_BAO->Rez4KrS = !FK_BAO_ParOtUVP_S->RezVsehKr.Rez4Kr;

    for (i = 0; i < 4; i++) {
        nbit = 0;
        bytes = (unsigned char *)(&FK_BAO_ParOtUVP_S->RezKrStroba[i]);
        for (j = 0; j < nbytes; j++) {
            nbit += NUM1IN_BYTE(bytes[j]);
        }

        nbit = FK_BAO_ParOtUVP_S->KolStrobov[i] - nbit;
        switch (i + 1) {
        case 1: resFK_BAO->Cnt1KrS = nbit;
                break;
        case 2: resFK_BAO->Cnt2KrS = nbit;
                break;
        case 3: resFK_BAO->Cnt3KrS_0 = nbit >> 2; /* разбито на 4 + 2 бита */
                resFK_BAO->Cnt3KrS_1 = nbit;
                break;
        case 4: resFK_BAO->Cnt4KrS = nbit;
                break;
        }
    }
  }
}

void
OK_FormRezFK_BAO_U(resFK_BAO_t *resFK_BAO,
    FK_BAO_ParOtUVP_StruType *FK_BAO_ParOtUVP_U)
{
    const int nbytes = sizeof (FK_BAO_ParOtUVP_U->RezKrStroba[0]);
    int i, j, nbit;
    unsigned char *bytes;

    resFK_BAO->FK_VypolnenU = !(FK_BAO_ParOtUVP_U->SostFK.FK_Vypolnen == 0);

  if (resFK_BAO->FK_VypolnenU) {

    FK_BAO_ParOtUVP_U->SostFK.FK_Vypolnen = 0;

    resFK_BAO->ObschRezU = !FK_BAO_ParOtUVP_U->RezVsehKr.ObschRez;
    resFK_BAO->Rez1KrU = !FK_BAO_ParOtUVP_U->RezVsehKr.Rez1Kr;
    resFK_BAO->Rez2KrU = !FK_BAO_ParOtUVP_U->RezVsehKr.Rez2Kr;
    resFK_BAO->Rez3KrU = !FK_BAO_ParOtUVP_U->RezVsehKr.Rez3Kr;
    resFK_BAO->Rez4KrU = !FK_BAO_ParOtUVP_U->RezVsehKr.Rez4Kr;

    for (i = 0; i < 4; i++) {
        nbit = 0;
        bytes = (unsigned char *)(&FK_BAO_ParOtUVP_U->RezKrStroba[i]);
        for (j = 0; j < nbytes; j++) {
            nbit += NUM1IN_BYTE(bytes[j]);
        }

        nbit = FK_BAO_ParOtUVP_U->KolStrobov[i] - nbit;
        switch (i + 1) {
        case 1: resFK_BAO->Cnt1KrU = nbit;
                break;
        case 2: resFK_BAO->Cnt2KrU_0 = nbit >> 2; /* разбито на 1 + 2 бита */
                resFK_BAO->Cnt2KrU_1 = nbit;
                break;
        case 3: resFK_BAO->Cnt3KrU = nbit;
                break;
        case 4: resFK_BAO->Cnt4KrU = nbit;
                break;
        }
    }
  }
}
#endif

#ifdef _MultiCore

#ifdef DBG_SPO_BO

int
snprintf(char *string, size_t length, const char * format, ...);

int std_vsscanf(char **ps, const char *format, va_list arg);

#define ALIGNED_BUF_LEN 512
char aligned_buf[ALIGNED_BUF_LEN];

#define MC_WR_TMP_FNAME ".\\mc_wr_tmp.bin"
#define MAX_MC_FNAME_LEN 256
#define MAX_MC_FMODE_LEN 16
char mc_file_name[MAX_MC_FNAME_LEN];
char mc_file_mode[MAX_MC_FMODE_LEN];
int mc_state_fopen = 0;
long mc_offset;
unsigned int mc_rd_cnt = 0;
unsigned int mc_wr_cnt = 0;
unsigned int mc_wr_into_air = 0;
char *mc_fprintf_buf;
int mc_fprintf_buf_len, mc_fprintf_buf_fill, mc_fprintf_buf_del;
int mc_fscanf_buf_fill;

#ifdef WIN32

int mc_file_size;

#undef fopen
#undef fseek
#undef fread
#undef fwrite
#undef fclose

#endif

void
mc_fprintf_buf_init(char *buf, int len, int del)
{
    mc_fprintf_buf = buf;
    mc_fprintf_buf_len = len;
    mc_fprintf_buf_del = del;
}

FILE
*mc_fopen(char *fname, char *mode)
{
    size_t fname_len;
#ifdef WIN32
    FILE *f;
#endif

    if (mc_state_fopen)
        printf("Error: на момент открытия '%s' файл '%s' не закрыт\n",
            fname, mc_file_name);
    fname_len = strlen(fname);
    if (fname_len > MAX_MC_FNAME_LEN - 1) {
        printf("Error: длина имени файла '%s' (%d) больше лимита %d\n",
            fname, fname_len, MAX_MC_FNAME_LEN - 1);
        return (FILE *)NULL;
    }
    strcpy(mc_file_name, fname);
    if (mode)
        strncpy(mc_file_mode, mode, MAX_MC_FMODE_LEN);
    else
        strcpy(mc_file_mode, "none");
    mc_state_fopen = 1;
    mc_offset = 0;
    mc_fprintf_buf_fill = 0;
    mc_fscanf_buf_fill = mc_fprintf_buf_len;
#ifndef WIN32
    return (FILE *)mc_file_name;
#else
    if ((f = fopen(mc_file_name, mode)) == NULL) {
        printf("Error in mc_fopen(): файл '%s' не открывается!\n",
            mc_file_name);
        EXIT_SIT(1);
    }
    fseek(f, 0, SEEK_END);
    mc_file_size = ftell(f);
    fseek(f, 0, SEEK_SET);
    return f;
#endif
}

int
mc_fseek(FILE *stream, long offset, int origin)
{
    if (!mc_state_fopen) {
        printf("Error in mc_fseek(): нет открытого файла\n");
        return -1;
    }
    if (origin != SEEK_SET) {
        printf("Error in mc_fseek(): origin != SEEK_SET\n");
        return -2;
    }
    mc_offset = offset;
#ifndef WIN32
    return 0;
#else
    return fseek(stream, mc_offset, SEEK_SET);
#endif
}

size_t
mc_fread(void *buf, size_t len_el, size_t num_el, FILE *f)
{
    size_t buf_size = num_el * len_el, abuf_size;
    int ret, cmd_len;
    unsigned int use_abuf = 0, soff;
    void *abuf;

    mc_rd_cnt++;

    if (!mc_state_fopen) {
        printf("Error in mc_fread() %d: нет открытого файла\n", mc_rd_cnt);
        return 0;
    }

    if (OFFSET4OFF(buf) | OFFSET4OFF(buf_size)) {
        /* адрес буфера или размер порции не выровнены на границу 4 байт */
        use_abuf = 1;
        abuf = aligned_buf;
        abuf_size = buf_size;
        soff = OFFSET4OFF(abuf_size);
        if (soff)
            abuf_size += (4 - soff);
        if (abuf_size > ALIGNED_BUF_LEN) {
            printf("Error in mc_fread() %d: too big length, abuf_size(%d) > ALIGNED_BUF_LEN(%d)\n",
                mc_rd_cnt, (int)abuf_size, (int)ALIGNED_BUF_LEN);
            return 0;
        }
    } else {
        abuf = buf;
        abuf_size = buf_size;
    }

    memset(dyn_cmd_beg, 0, DYN_CMD_LEN);

    ret = snprintf(dyn_cmd_beg, DYN_CMD_LEN,
        "write /%x,%x,%d %s\n\n\n\n",
        (unsigned)abuf, (int)mc_offset, abuf_size, mc_file_name);
    if (ret < 0) {
        printf("Error in mc_fread() %d: команда превысила размер буфера\n", mc_rd_cnt);
        return 0;
    }
    cmd_len = strlen(dyn_cmd_beg) & (~OFFSET4MASK);
    dyn_cmd_end = dyn_cmd_beg + cmd_len;
    if (break_info_flag)
        printf("mc_fread() %d: команда '%s'\n", mc_rd_cnt, dyn_cmd_beg);

#ifndef WIN32
    break_monitor(EXEC_CMD_BRK);
#else
    fread(abuf, 1, (mc_offset + (int)buf_size > mc_file_size)?
        (mc_file_size - mc_offset): buf_size, f);
#endif

    if (use_abuf)
        memcpy(buf, abuf, buf_size);

    mc_offset += buf_size;

    return num_el;
}

size_t
mc_fwrite(void *buf, size_t len_el, size_t num_el, FILE *f)
{
    size_t buf_size = num_el * len_el;
    int ret, cmd_len;
    unsigned int use_abuf = 0, append_mode = 0;
    void *abuf;

    mc_wr_cnt++;

    if (!mc_state_fopen) {
        printf("Error in mc_fwrite() %d: нет открытого файла\n", mc_wr_cnt);
        return 0;
    }

    if (OFFSET4OFF(buf)) {
        /* адрес буфера не выровнен на границу 4 байт */
        if (buf_size > ALIGNED_BUF_LEN) {
            printf("Error in mc_fwrite() %d: too big length, buf_size(%d) > ALIGNED_BUF_LEN(%d)\n",
                mc_wr_cnt, (int)buf_size, (int)ALIGNED_BUF_LEN);
            return 0;
        }
        use_abuf = 1;
        abuf = aligned_buf;
    } else {
        abuf = buf;
    }

    if (mc_offset)
        append_mode = 1;
    else if (mc_file_mode[0] == 'a')
        append_mode = 1;

    memset(dyn_cmd_beg, 0, DYN_CMD_LEN);

    ret = snprintf(dyn_cmd_beg, DYN_CMD_LEN,
        "dump /%x,%x %s\n\n\n\n",
        (unsigned)abuf, (unsigned)abuf + OFFSET4SIZE(buf_size),
        (append_mode)? MC_WR_TMP_FNAME: mc_file_name);
    if (ret < 0) {
        printf("Error in mc_fwrite() %d: команда превысила размер буфера\n", mc_wr_cnt);
        return 0;
    }
    cmd_len = strlen(dyn_cmd_beg) & (~OFFSET4MASK);
    dyn_cmd_end = dyn_cmd_beg + cmd_len;
    if (break_info_flag)
        printf("mc_fwrite() %d: команда '%s'\n", mc_wr_cnt, dyn_cmd_beg);

    if (use_abuf) {
        memcpy(abuf, buf, buf_size);
        memset((char *)abuf + buf_size, 0, OFFSET4SIZE(buf_size) - buf_size);
    }

#ifndef WIN32
    if (!mc_wr_into_air)
        break_monitor(EXEC_CMD_BRK);
#else
    fseek(f, mc_offset, SEEK_SET);
    fwrite(abuf, 1, buf_size, f);
#endif

    if (!mc_wr_into_air && append_mode) {
        /* Генерируем команду добавления временного файла к основному */
        memset(dyn_cmd_beg, 0, DYN_CMD_LEN);

        ret = snprintf(dyn_cmd_beg, DYN_CMD_LEN,
            "shell copy /Y %s /B + %s /B %s /B\n\n\n\n",
            mc_file_name, MC_WR_TMP_FNAME, mc_file_name);
        if (ret < 0) {
            printf("Error in mc_fwrite() %d: команда превысила размер буфера\n", mc_wr_cnt);
            return 0;
        }
        cmd_len = strlen(dyn_cmd_beg) & (~OFFSET4MASK);
        dyn_cmd_end = dyn_cmd_beg + cmd_len;
        if (break_info_flag)
            printf("mc_fwrite() %d: команда '%s'\n", mc_wr_cnt, dyn_cmd_beg);
        break_monitor(EXEC_CMD_BRK);
    }

    mc_offset += buf_size;

    return num_el;
}

int
mc_fprintf(FILE *f, char *frmt, ...)
{
    va_list    args;
    int        outl;

    if (mc_fprintf_buf_fill + mc_fprintf_buf_del > mc_fprintf_buf_len) {
        mc_fwrite(mc_fprintf_buf, 1, mc_fprintf_buf_fill, f);
        mc_fprintf_buf_fill = 0;
    }

    va_start(args, frmt);
    outl = ext_vsnprintf(mc_fprintf_buf + mc_fprintf_buf_fill,
        mc_fprintf_buf_len - mc_fprintf_buf_fill, frmt, args);
    if (outl > 0) mc_fprintf_buf_fill += outl;
    va_end (args);

    return (outl);
}

int
mc_fscanf(FILE *f, char *frmt, ...)
{
    va_list    args;
    char       *mod_buf;
    int        outn;

    if (mc_fscanf_buf_fill + mc_fprintf_buf_del > mc_fprintf_buf_len) {
        memcpy(mc_fprintf_buf, mc_fprintf_buf + mc_fscanf_buf_fill,
            mc_fprintf_buf_len - mc_fscanf_buf_fill);
        mc_fread(mc_fprintf_buf, 1, mc_fscanf_buf_fill, f);
        mc_fscanf_buf_fill = 0;
    }

    va_start(args, frmt);
    mod_buf = mc_fprintf_buf + mc_fscanf_buf_fill;
    outn = std_vsscanf(&mod_buf, frmt, args);
    mc_fscanf_buf_fill = (mod_buf - mc_fprintf_buf);
    va_end (args);

    return (outn);
}

int
mc_fclose(FILE *f)
{
    if (!mc_state_fopen) {
        printf("Error in mc_fclose(): нет открытого файла\n");
        return -1;
    }
    if (mc_fprintf_buf_fill) {
        mc_fwrite(mc_fprintf_buf, 1, mc_fprintf_buf_fill, f);
        mc_fprintf_buf_fill = 0;
    }
    mc_state_fopen = 0;
#ifndef WIN32
    return 0;
#else
    return fclose(f);
#endif
}
#endif
#endif

#ifndef _MultiCore

void
Form_cat_okr_ot(Cat_tr_t *CAT_tr, Cat_okr_t *Cat_okr)
{
    int i, Cnt_Pokr;
    par_okr_t *Pokr;
    Par_tr_t *par_tr;

    Pokr = Cat_okr->par_okr;
    par_tr = CAT_tr->par_tr;
    for (Cnt_Pokr = 0, i = 1; i <= CAT_tr->N_tr_okr; i++) {
        if (Ncel_max - i < CAT_tr->N_tr || Cnt_Pokr >= CNT_OKR_MAX)
            break;
        Pokr[Cnt_Pokr].nom_tr = par_tr[Ncel_max - i].nom_tr;
        Pokr[Cnt_Pokr].t_obn = par_tr[Ncel_max - i].t0;
        Pokr[Cnt_Pokr].t_sopr = par_tr[Ncel_max - i].t_sopr;
        Pokr[Cnt_Pokr].x0 = par_tr[Ncel_max - i].x0;
        Pokr[Cnt_Pokr].y0 = par_tr[Ncel_max - i].y0;
        Pokr[Cnt_Pokr].xend = par_tr[Ncel_max - i].xend;
        Pokr[Cnt_Pokr].yend = par_tr[Ncel_max - i].yend;
        Cnt_Pokr++;
    }
    Cat_okr->n_okr = Cnt_Pokr;
}

void
Form_cat_otm_ot(U10_t *U10, otm_U10_t *otm_U10)
{
    int i, Cnt_otm;
    par_otm_t *Cat_otm = otm_U10->Lb;

    for (Cnt_otm = 0, i = 0; i < U10->n_lb; i++) {
        if (Cnt_otm >= CNT_U10_MAX)
            break;
        memcpy(&Cat_otm[Cnt_otm], &U10->Lb[i], sizeof (par_otm_t)); 
        Cnt_otm++;
    }
    otm_U10->n_lb = Cnt_otm;
}

#ifdef _PKOOI_O2
void
Mod_cat_otm_ot_dno(otm_U10_t *otm_U10)
{
    int i;
    par_otm_t *Cat_otm = otm_U10->Lb;

    for (i = 0; i < otm_U10->n_lb; i++) {
        Cat_otm[i].Af = Cat_otm[i].n;
        Cat_otm[i].n = 1;
    }
}
#endif

void
Form_cat_otm4ngc(U10_t *U10, otm4ngc_U10_t *otm_U10)
{
    int i, Cnt_otm;
    par_otm4ngc_t *Cat_otm = otm_U10->Lb;

    for (Cnt_otm = 0, i = 0; i < U10->n_lb; i++) {
        memcpy(&Cat_otm[Cnt_otm], &U10->Lb[i], sizeof (par_otm4ngc_t)); 
        Cnt_otm++;
    }
    otm_U10->n_lb = Cnt_otm;
}

void
U10_from_otm4ngc(U10_t *U10, otm4ngc_U10_t *otm_U10)
{
    int i, Cnt_otm;
    par_otm4ngc_t *Cat_otm = otm_U10->Lb;

    memset(U10, 0, sizeof (U10_t));
    for (Cnt_otm = 0, i = 0; i < otm_U10->n_lb; i++) {
        memcpy(&U10->Lb[i], &Cat_otm[Cnt_otm], sizeof (par_otm4ngc_t)); 
        Cnt_otm++;
    }
    U10->n_lb = Cnt_otm;
}

void
Form_buf_to_ot(buf_to_ot_t *buf_to_ot, int both_cam, sd_ob_t *SD_ob, int Tip_inf_s, int Tip_inf_u,
	U10_t *U10, U10_t *upkU10, Cat_tr_t *CAT_tr, Cat_tr_t *upkCAT_tr,
    Cat_B_t *Cat_B, Mb_t *Mb, M_32_t *M32, M_33_t *M33,
	d_pr_t *D_pr, double t_po, double t_tr)
{
    int i;
    otM_32_t *otM32 = &buf_to_ot->M32;
    otM_33_t *otM33 = &buf_to_ot->M33;

	memset(buf_to_ot, 0, sizeof (buf_to_ot_t));
	buf_to_ot->both_cam = both_cam;
	buf_to_ot->t_po = t_po;
	buf_to_ot->t_tr = t_tr;
	buf_to_ot->Nk = SD_ob->Nk;
	buf_to_ot->Tk = SD_ob->Tk;
	buf_to_ot->Nka = SD_ob->Nka;
	buf_to_ot->Tip_inf = Tip_inf_s;
    if (D_pr)
        memcpy(&buf_to_ot->D_pr, D_pr, sizeof (buf_to_ot->D_pr));
	memcpy(&buf_to_ot->buf_upr_UPK, &SD_ob->buf_upr_UPK, sizeof (buf_to_ot->buf_upr_UPK));
	memcpy(&buf_to_ot->Mb, Mb, sizeof (buf_to_ot->Mb));

	otM32->attr = M32->attr;
    for (i = 0; i < M32->attr.Ncel; i++) {
        otM32->par_32[i].nom_b = M32->par_32[i].nom_b;
        otM32->par_32[i].p_soob = M32->par_32[i].p_soob;
        otM32->par_32[i].p_tr = M32->par_32[i].p_tr;
        otM32->par_32[i].t_obn = M32->par_32[i].t_obn;
        otM32->par_32[i].t_sopr = M32->par_32[i].t_sopr;
        otM32->par_32[i].a01 = M32->par_32[i].a01;
        otM32->par_32[i].b01 = M32->par_32[i].b01;
        otM32->par_32[i].shst = M32->par_32[i].shst;
        otM32->par_32[i].dlst = M32->par_32[i].dlst;
    }

	otM33->attr = M33->attr;
    for (i = 0; i < M33->attr.Ncel; i++) {
        otM33->par_33[i].nom_jv = M33->par_33[i].nom_jv;
        otM33->par_33[i].p_soob = M33->par_33[i].p_soob;
        otM33->par_33[i].p_bao = M33->par_33[i].p_bao;
        otM33->par_33[i].t_obn_s = M33->par_33[i].t_obn_s;
        otM33->par_33[i].tnab = M33->par_33[i].tnab;
        otM33->par_33[i].alfa = M33->par_33[i].alfa;
        otM33->par_33[i].beta = M33->par_33[i].beta;
        otM33->par_33[i].shst = M33->par_33[i].shst;
        otM33->par_33[i].dlst = M33->par_33[i].dlst;
    }

    if (U10)
        Form_cat_otm_ot(U10, &buf_to_ot->U10);
    else
        buf_to_ot->U10.n_lb = 0;

    if (CAT_tr)
      Form_cat_okr_ot(CAT_tr, &buf_to_ot->Cat_okr);

	if (both_cam) {
		buf_to_ot->Tip_inf_u = Tip_inf_u;
        if (upkU10)
            Form_cat_otm_ot(upkU10, &buf_to_ot->U10_u);
        else
            buf_to_ot->U10_u.n_lb = 0;
        if (upkCAT_tr)
            Form_cat_okr_ot(CAT_tr, &buf_to_ot->Cat_okr);
#ifdef _PKOOI_O2
	} else if (SD_ob->p_dno) {
		buf_to_ot->Tip_inf_u = Tip_inf_s;
        Form_cat_otm_ot(upkU10, &buf_to_ot->U10_u);
        Mod_cat_otm_ot_dno(&buf_to_ot->U10_u);
#endif
    }
//	buf_to_ot->CSum = CRC32(0x4C11DB7, (unsigned char *)buf_to_ot, sizeof (buf_to_ot_t) - 4);
	buf_to_ot->CSum = 0x4C11DB7;
}

void
Save2file(int Nk, char *s1, char *s2_0, char *buf, size_t sz)
{
    FILE *f;
    char name[256], nk[16];

    (void) snprintf(nk, 16, "%d", Nk);
    strcpy(name, s1);
    strcat(name, s2_0);
    memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));

    if ((f = fopen(name, "wb")) != NULL) {
        fwrite(buf, sz, 1, f);
        fclose(f);
    }
}

/*
 * Сохранение результатов комплекса обработки на некотором кадре
 * в файле с именем вида 'filmXX4OT/k_CCCC.txt', где
 *    XX   - код комплекса обработки (O1, KBO, DNO, ONO, ONO, O2, O3),
 *    CCCC - 4 цифры номера кадра.
 */
void
Save_ot_data(char *key_syms1, buf_to_ot_t *buf_to_ot)
{
    int i;
    char fname[256];
    FILE *f;

    (void) snprintf(fname, sizeof (fname) - 1, "film%s4OT/k_%.4d.txt", key_syms1, buf_to_ot->Nk);

    if ((f = fopen(fname, "wt")) != NULL) {
        fprintf(f, "[{\n\"time\":%f,\n", buf_to_ot->Tk);
        fprintf(f, "\"dl\":%f,\n\"sh\":%f,\n", buf_to_ot->Mb.sli_vih.dk, buf_to_ot->Mb.sli_vih.shk);
        fprintf(f, "\"rd\":%f,\n\"gr\":%f,\n", buf_to_ot->Mb.r_ka, 0.2);
        fprintf(f, "\"count\":%d,\n\"otmetki\"[{\n", buf_to_ot->M32.attr.Ncel);
        for (i = 0; i < buf_to_ot->M32.attr.Ncel - 1; i++) {
            fprintf(f, "{\"dl\":%f,\"sh\":%f},\n", buf_to_ot->M32.par_32[i].dlst, buf_to_ot->M32.par_32[i].shst);
        }
        /* Последняя отметка без запятой */
        if (buf_to_ot->M32.attr.Ncel)
            fprintf(f, "{\"dl\":%f,\"sh\":%f}\n", buf_to_ot->M32.par_32[i].dlst, buf_to_ot->M32.par_32[i].shst);
        fprintf(f, "}]\n}]\n");
        fclose(f);
    }
}

int
CHK_MK_DIR(char *dir_path, char *msg)
{
	int res, ret = 0;

    if (dir_path == NULL) {
        if (msg)
            printf("Check in CHK_MK_DIR(): Path is NULL\n");
    } else if (MK_DIR(dir_path, 0) == 0) {
		if (msg)
			printf("%s dir '%s' created\n", msg, dir_path);
	} else {
        res = errno;
        if (res == EACCES || res == EEXIST){
			//if (msg)
				//printf("%s dir '%s'\n", msg, dir_path);
        }
        else {
            if (res == ENOENT)
                printf("Path '%s' was not found\n", dir_path);
            else
                printf("Path '%s' isn't normal: %s\n", dir_path, strerror(res));
            ret = errno;
        }
	}
	return ret;
}

#endif

#ifdef _PKOOI_O1
void
PRINT_KDR_DLIST(pr_sboi_to_t *Psb, int num_fr, stat_fr_t *stat_fr)
{
	unsigned int i, diap_fr_cnt = 0, diap_cnt = 0, all_cnt = 0;
    unsigned char *P_no_fr = Psb->P_no_fr;

    for (i = 0; i <= num_fr; i++) {
        if ((i < num_fr) && (P_no_fr[i >> 3] & (1 << (i % 8)))) {
            if (diap_fr_cnt)
                diap_fr_cnt++;
            else {
            	if (diap_cnt++ % 10 == 9)
            		printf("\n");
                all_cnt += diap_fr_cnt;
                diap_fr_cnt = 1;
                printf("%d", i);
            }
        } else if (diap_fr_cnt) {
            if (diap_fr_cnt == 1)
            	printf(", ");
            else
            	printf("-%d, ", (i - 1));
            all_cnt += diap_fr_cnt;
            diap_fr_cnt = 0;
        }
    }
    printf("\nвсего %d сб. фреймов из %d, %d диапазонов\n", all_cnt, num_fr, diap_cnt);
    stat_fr->cnt++;
    stat_fr->all_cnt += all_cnt;
    stat_fr->diap_cnt += diap_cnt;
    stat_fr->num_fr += num_fr;
}

void
read_IK(int Nk, char *s1, char *s2, unsigned char *kadr_IK, int k_size, int *stop)
{
    FILE *f;
    char fname[256];
	char *slash = "", *sp;
    size_t s1_len;

    s1_len = strlen(s1);
    if (s1_len && !(s1[s1_len - 1] == '/' || s1[s1_len - 1] == '\\')) {
        slash = "/";
    }

    sp = strstr(s2, ".");
    if (sp) 
	{
		if(!strcmp(sp, ".bin"))
		{
			int size = strrchr(s2, '_') - s2 + 1;
			char common_name[60];
			strncpy(common_name, s2, size);
			common_name[size] = '\0';
			(void) snprintf(fname, 256, "%s%s%s%.4d%s", s1, slash, common_name, Nk, sp);
		}
		else
			(void) snprintf(fname, 256, "%s%sk_%.4d%s", s1, slash, Nk, sp);
        if ((f = fopen(fname, "rb")) != NULL) {
#ifdef _REAL_IK15
            /* Пропуск первых 20 байтов для кадров с аппаратуры Ващенка */
            fseek(f, 20, SEEK_SET);
#endif
            fread(kadr_IK, sizeof (unsigned char), k_size, f);
            fclose(f);
        } /*else {
            printf("Fail to open file '%s'!\n", fname);
            *stop = 1;
        }*/
    } else {
        printf("Fail to strstr('%s', '.')!\n", s2);
        *stop = 1;
    }
    return ;
}

int
IO_mrz(char *film_dir, MRZ_t *MRZ, int param)
{
    char name[256];
    FILE *f;
    size_t io_ret = 0;
    int ret = 0;
	char* tmp = 0;

    (void) snprintf(name, 256, "%s/mrz.bin", film_dir);

	if(param == 15)
		tmp = (char*)(GetResourcePtr(L"IDR_MRZ_BIN_15", L"MRZ_BIN_15"));
	if(param == 8)
		tmp = (char*)(GetResourcePtr(L"IDR_MRZ_BIN_8", L"MRZ_BIN_8"));
	
	if(tmp)
		memcpy(MRZ, tmp, sizeof (MRZ_t));
	
    return ret;
}

extern par_IK15_t Par_IK15_obj;

#define W(c) ((int)((1 << (c)) - 1))

void
get_IK15_rej(char *s1, char *kadr_IK15, short *rezh, short *p_fr, int *p_rej)
{
    FILE *f;
    int i;
    short rezh_s = 0, rezh_u = 0, p_fr_u = 0;
    par_IK15_t *Par_IK15 = &Par_IK15_obj;
    char fname[256];
    R1u_t *R1U;
    M_VIX_t M_VIX_obj, *M_VIX = &M_VIX_obj;
    char *slash = "";
    size_t s1_len;

    s1_len = strlen(s1);
    if (s1_len && !(s1[s1_len - 1] == '/' || s1[s1_len - 1] == '\\')) {
        slash = "/";
    }

	(void) snprintf(fname, 256, "%s%s%s", s1, slash, kadr_IK15);

    if ((f = fopen(fname, "rb")) != NULL) {
        fseek(f, IK15_PAR93_S_OFF * Par_IK15->B + Par_IK15->Bnach_si +
            IK15_PAR93_SPK_SI_BEG + sizeof (short) * 3, SEEK_SET);
        fread(&rezh_s, sizeof (short), 1, f);
		fseek(f, IK15_PAR93_S_OFF * Par_IK15->B + Par_IK15->Bnach_si +
            IK15_PAR93_UPK_SI_BEG, SEEK_SET);
        fread(&p_fr_u, sizeof (short), 1, f);
        fseek(f, IK15_PAR93_S_OFF * Par_IK15->B + Par_IK15->Bnach_si +
            IK15_PAR93_UPK_SI_BEG + sizeof (short) * 3, SEEK_SET);
        fread(&rezh_u, sizeof (short), 1, f);
        for (i = 0; i < Par_IK15->Sm_vix - 1; i++) {
            fseek(f, Par_IK15->Bsi * (i + 1) + Par_IK15->Bnach_si, SEEK_SET);
            fread((char *)M_VIX + Par_IK15->Bsi * i, Par_IK15->Bsi, 1, f);
        }
        fclose(f);

        R1U = (R1u_t *)M_VIX->R1_2;

        *p_rej =
            max((M_VIX->ZagR1s >> 16) & W(16), (R1U->ZagR1u[0]>>24)&W(8));

        *rezh = max(rezh_s, rezh_u);
		*p_fr = p_fr_u;
    } else {
        printf("Fail to open file '%s'!\n", fname);
        *p_rej = 0;
        *rezh = 0;
    }
}

void
read_IK8(int Nk, char *s1, unsigned char *kadr_IK8, int k_size,int *stop)
{
    FILE *f;
    char fname[256];
	char *slash = "";
    size_t s1_len;

    s1_len = strlen(s1);
    if (s1_len && !(s1[s1_len - 1] == '/' || s1[s1_len - 1] == '\\')) {
        slash = "/";
    }

	(void) snprintf(fname, 256, "%s%sk_%.4d.i8", s1, slash, Nk);
    if ((f = fopen(fname, "rb")) != NULL) {
        fread(kadr_IK8, sizeof (unsigned char), k_size, f);
        fclose(f);
    } else {
        printf("Fail to open file '%s'!\n", fname);
        *stop = 1;
        return ;
    }
}

void
packNSI(short *BufX, short *BufX_u, NSI_t *NSI)
{
#ifndef _ZLIB_

    memcpy(NSI->X, BufX, sizeof (NSI->X));
    if (BufX_u != NULL)
        memcpy(NSI->X_u, BufX_u, sizeof (NSI->X_u));

#else
    unsigned int sz0, sz1;

#ifndef _COMP4_
    sz0 = compress_kadr(
        (unsigned char *)BufX, sizeof (short) * Nx_max * Ny_max,
        (unsigned char *)(&NSI->zX), zX_BUF_SZ_CIK, Z_BEST_SPEED);
#else 
    sz0 = comp4all(1, BufX, Nx_max, Ny_max,
        (unsigned char *)(&NSI->zX), zX_BUF_SZ_CIK);
#endif
    NSI->sz0_zX = sz0;
    if (BufX_u != NULL) {
        if (sz0 < zX_BUF_SZ_CIK) {
            /* В буфере есть место */
#ifndef _COMP4_
            sz1 = compress_kadr(
                (unsigned char *)BufX_u, sizeof (short) * Nx_max * Ny_upk,
                (unsigned char *)(&NSI->zX) + sz0, zX_BUF_SZ_CIK - sz0, Z_BEST_SPEED);
#else
            sz1 = comp4all(1, BufX_u, Nx_max, Ny_upk,
                (unsigned char *)(&NSI->zX) + sz0, zX_BUF_SZ_CIK - sz0);
#endif
            NSI->sz1_zX = sz1;
        } else
            NSI->sz1_zX = 0;
    }

#endif
}

int
un_packNSI(short *BufX, short *BufX_u, NSI_t *NSI, int flag_UPK)
{
    int res = 0;
#ifndef _ZLIB_
            memcpy(BufX, NSI->X, Nx_max * Ny_max);
            if (BufX_u)
                memcpy(BufX_u, NSI->X_u, Nx_max * Ny_upk);
#else
    unsigned char *zX;
    unsigned int sz;

    zX = NSI->zX;
    sz = NSI->sz0_zX;
#ifndef _COMP4_
    res = uncompress_kadr(zX, sz, (unsigned char *)BufX, Nx_max * Ny_max);
#else
    res = rec4all(1, (unsigned short *)BufX, Nx_max, Ny_max, zX, sz);
#endif
    if (res)
        printf("un_packNSI(): X %d errors\n", res);
    else if (BufX_u) {
        zX = zX + sz;
        sz = NSI->sz1_zX;
#ifndef _COMP4_
        uncompress_kadr(zX, sz, BufX_u, sizeof (short) * Nx_max * Ny_upk);
#else
        if (flag_UPK)
            res = rec4all(1, BufX_u, Nx_max, Ny_upk, zX, sz);
        else
            res = rec4all(1, BufX_u, Nx_fkp4, Ny_fkp4 * MAX_FRAGM_FKP4, zX, sz);
#endif
        if (res)
            printf("un_packNSI(): X_u %d errors\n", res);
    }
#endif
        return res;
}

void
Form_Buf_dno(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, int both_cam,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_dno_t *buf_o1_dno)
{
	unsigned int sz1;

	buf_o1_dno->p_form = 1;
    buf_o1_dno->p_newMRZ = SD1->p_newMRZ;
    buf_o1_dno->Nk = SD1->Nk;
	//buf_o1_dno->Tk = Bvix_3->Tk;
	buf_o1_dno->Tk = SD1->Tk;
	memcpy(&buf_o1_dno->MCPP, &SD1->MCPP, sizeof (MCPP_t));
    if (SD1->MCPP.p_MRZ)
        memcpy(&buf_o1_dno->MRZ, &SD1->MRZ, sizeof (MRZ_t));

	memcpy(&buf_o1_dno->K_pr_sb, &Bvix_1->K_pr_sb, sizeof (k_pr_sb_t));
	memcpy(&buf_o1_dno->Par_tek_k, &Bvix_1->Par_tek_k, sizeof (par_tek_k_t));
#ifndef _UP2DATE_IK15
	memcpy(&buf_o1_dno->b2sli, &Bvix_2->b2sli, sizeof (b2sli_t));
#else
	memcpy(&buf_o1_dno->b2sli, &Bvix_3->b2sli, sizeof (b2sli_t));
#endif
	memcpy(&buf_o1_dno->Par_kadr, (both_cam)? &Bvix_3->Kpr_t_u: &Bvix_3->Kpr_t_s, sizeof (k_pr_t));
#ifndef _ZLIB_
	memcpy(&buf_o1_dno->par_k_neobr.X, BufX, sizeof (short) * Nx_max * Ny_max);
#else
    buf_o1_dno->NSI.sz0_zX = 0;
#ifndef _COMP4_
    sz1 = compress_kadr(
        (unsigned char *)BufX, sizeof (short) * Npix_fkp4_buf,
        (unsigned char *)(&buf_o1_dno->NSI.zX), zX_BUF_SZ, Z_BEST_SPEED);
#else           
    sz1 = comp4all(1, BufX, Nx_fkp4, Ny_fkp4 * MAX_FRAGM_FKP4,  
        (unsigned char *)(&buf_o1_dno->NSI.zX), zX_BUF_SZ);
#endif
    buf_o1_dno->NSI.sz1_zX = sz1;
#endif
	memset(&buf_o1_dno->NSI.par_k_neobr[0], 0, sizeof (par_k_neobr_t));
	memcpy(&buf_o1_dno->NSI.par_k_neobr[1].Mvos, (both_cam)? &Bvix_3->out_vosst_k.Mvos_u: &Bvix_3->out_vosst_k.Mvos_s, sizeof (Mvos_t));
	memcpy(&buf_o1_dno->NSI.par_k_neobr[1].Par_vos, (both_cam)? &Bvix_3->out_vosst_k.Par_vos_u: &Bvix_3->out_vosst_k.Par_vos_s, sizeof (Par_vos_t) * Npol_max);
	memcpy(&buf_o1_dno->NSI.par_k_neobr[1].Xszhat, (both_cam)? &Bvix_3->out_vosst_k.Xszhat_u: &Bvix_3->out_vosst_k.Xszhat_s, sizeof (Xszhat_t));
    memcpy(&buf_o1_dno->buf_upr_UPK, &SD1->buf_upr_UPK, sizeof (buf_upr_UPK_t));
  /*  if (Bvix_2->P_rej == 3 || Bvix_2->P_rej == 5)
        memcpy(&buf_o1_dno->par_k_neobr.Pasp_k, &SD1->Pasp_kZBK_f, sizeof (pasport_k_t));
    else
        memcpy(&buf_o1_dno->par_k_neobr.Pasp_k, &SD1->Pasp_kZBK_u, sizeof (pasport_k_t));
    if (Bvix_3->par_BSI[1].Rezh != 0) {
        memcpy(&buf_o1_dno->par_k_neobr.Xszhat, &Bvix_3->Xszhat_u, sizeof (Xszhat_t));
        memcpy(&buf_o1_dno->par_BSI, &Bvix_3->par_BSI[1], sizeof (par_BSI_t));
    } else {
        memcpy(&buf_o1_dno->par_k_neobr.Xszhat, &Bvix_3->Xszhat_s, sizeof (Xszhat_t));
        memcpy(&buf_o1_dno->par_BSI, &Bvix_3->par_BSI[0], sizeof (par_BSI_t));
    }*/

	memcpy(&buf_o1_dno->par_BSI, &Bvix_3->out_vosst_k.par_BSI[1], sizeof (par_BSI_t));

#ifdef _PAR_KA_BD
	if(FPO_par != NULL) {
		memcpy(&buf_o1_dno->FPO_par, FPO_par, sizeof(FPO_par_t)); 
		buf_o1_dno->p_par_KA = 1;
	}
#endif
}

void
Form_Buf_ono(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, short *BufX_u,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_ono_t *buf_o1_ono)
{
	buf_o1_ono->p_form = 1;
    buf_o1_ono->p_newMRZ = SD1->p_newMRZ;
    buf_o1_ono->Nk = SD1->Nk;
	buf_o1_ono->Tk = Bvix_3->Tk;

	memcpy(&buf_o1_ono->MCPP, &SD1->MCPP, sizeof (MCPP_t));
    if (SD1->MCPP.p_MRZ)
        memcpy(&buf_o1_ono->MRZ, &SD1->MRZ, sizeof (MRZ_t));

	memcpy(&buf_o1_ono->Par_tek_k, &Bvix_1->Par_tek_k, sizeof (par_tek_k_t));
	memcpy(&buf_o1_ono->K_pr_sb, &Bvix_1->K_pr_sb, sizeof (k_pr_sb_t));
#ifndef _UP2DATE_IK15
	memcpy(&buf_o1_ono->b2sli, &Bvix_2->b2sli, sizeof (b2sli_t));
	memcpy(&buf_o1_ono->SIS_BAO_V, &Bvix_2->SIS_BAO_V, sizeof (sis_bao_v_t));
    memcpy(&buf_o1_ono->Buf_zna4_sob, &Bvix_3->Buf_zna4_sob, sizeof (Buf_zna4_sob_t));
#else
	memcpy(&buf_o1_ono->b2sli, &Bvix_3->b2sli, sizeof (b2sli_t));
	memcpy(&buf_o1_ono->SIS_BAO_V, &Bvix_3->SIS_BAO_V, sizeof (sis_bao_v_t));
    memcpy(&buf_o1_ono->Buf_zna4_sob, &Bvix_2->Buf_zna4_sob, sizeof (Buf_zna4_sob_t));
#endif

	memcpy(&buf_o1_ono->par_BSI[0], &Bvix_3->out_vosst_k.par_BSI[0], sizeof (par_BSI_t));
	memcpy(&buf_o1_ono->par_BSI[1], &Bvix_3->out_vosst_k.par_BSI[1], sizeof (par_BSI_t));
	memcpy(&buf_o1_ono->Par_kadr, &Bvix_3->Kpr_t_s, sizeof (k_pr_t));
	memcpy(&buf_o1_ono->par_k_obr[0].R1, &Bvix_2->R1s, sizeof (R1_t));
	memcpy(&buf_o1_ono->par_k_obr[0].Psb_to, &Bvix_2->Psb_s, sizeof (pr_sboi_to_t));
    memcpy(&buf_o1_ono->buf_upr_UPK, &SD1->buf_upr_UPK, sizeof (buf_upr_UPK_t));

    memcpy(&buf_o1_ono->par_k_obr[1].R1, &Bvix_2->R1u, sizeof (R1_t));
	memcpy(&buf_o1_ono->par_k_obr[1].Psb_to, &Bvix_2->Psb_u, sizeof (pr_sboi_to_t));
	memcpy(&buf_o1_ono->Par_b_obr[0], &Bvix_2->Kpr_t[0], sizeof (k_pr_t));
	memcpy(&buf_o1_ono->Par_b_obr[1], &Bvix_2->Kpr_t[1], sizeof (k_pr_t));
	memcpy(&buf_o1_ono->bij_s, &SD1->bij_s, sizeof (koef_reg_t) * 3);
	memcpy(&buf_o1_ono->bij_u, &SD1->bij_u, sizeof (koef_reg_t) * 3);

#ifdef _PAR_KA_BD
	if(FPO_par != NULL) {
		memcpy(&buf_o1_ono->FPO_par, FPO_par, sizeof(FPO_par_t)); 
		buf_o1_ono->p_par_KA = 1;
	}
#endif

#ifdef _PAR_KA_BD
	if(FPO_par != NULL) {
		memcpy(&buf_o1_ono->FPO_par, FPO_par, sizeof(FPO_par_t)); 
		buf_o1_ono->p_par_KA = 1;
	}
#endif
}

void
Form_Buf_kbo(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, short *BufX_u, int flag_FKP4,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_kbo_t *buf_o1_kbo)
{
	unsigned int sz0, sz1;
#ifdef _COMP4_
   	DEF_TSTAMP();
#endif

	buf_o1_kbo->p_form = 1;
    buf_o1_kbo->p_newMRZ = SD1->p_newMRZ;
    buf_o1_kbo->Nk = SD1->Nk;
	//buf_o1_kbo->Tk = Bvix_3->Tk;
	buf_o1_kbo->Tk = SD1->Tk;
	memcpy(&buf_o1_kbo->MCPP, &SD1->MCPP, sizeof (MCPP_t));
    if (SD1->MCPP.p_MRZ)
        memcpy(&buf_o1_kbo->MRZ, &SD1->MRZ, sizeof (MRZ_t));

	memcpy(&buf_o1_kbo->Par_tek_k, &Bvix_1->Par_tek_k, sizeof (par_tek_k_t));
	memcpy(&buf_o1_kbo->K_pr_sb, &Bvix_1->K_pr_sb, sizeof (k_pr_sb_t));
#ifndef _UP2DATE_IK15
	memcpy(&buf_o1_kbo->b2sli, &Bvix_2->b2sli, sizeof (b2sli_t));
    memcpy(&buf_o1_kbo->SIS_BAO_V, &Bvix_2->SIS_BAO_V, sizeof(sis_bao_v_t));
#else
	memcpy(&buf_o1_kbo->b2sli, &Bvix_3->b2sli, sizeof (b2sli_t));
    memcpy(&buf_o1_kbo->SIS_BAO_V, &Bvix_3->SIS_BAO_V, sizeof(sis_bao_v_t));
#endif
	memcpy(&buf_o1_kbo->M32, &Bvix_2->M32, sizeof (M_32_t));
	memcpy(&buf_o1_kbo->M33, &Bvix_2->M33, sizeof (M_33_t));
	memcpy(&buf_o1_kbo->par_BSI[0], &Bvix_3->out_vosst_k.par_BSI[0], sizeof (par_BSI_t));
	memcpy(&buf_o1_kbo->par_BSI[1], &Bvix_3->out_vosst_k.par_BSI[1], sizeof (par_BSI_t));
	memcpy(&buf_o1_kbo->Par_kadr, &Bvix_3->Kpr_t_s, sizeof (k_pr_t));

	memcpy(&buf_o1_kbo->bij_s, &SD1->bij_s, sizeof (koef_reg_t) * 3);
	memcpy(&buf_o1_kbo->bij_u, &SD1->bij_u, sizeof (koef_reg_t) * 3);

#ifndef _ZLIB_
	memcpy(&buf_o1_kbo->par_k_neobr[0].X, BufX, sizeof (short) * Nx_max * Ny_max);
#else
#ifndef _COMP4_
    sz0 = compress_kadr(
        (unsigned char *)BufX, sizeof (short) * Nx_max * Ny_max,
        (unsigned char *)(&buf_o1_kbo->NSI.zX), zX_BUF_SZ, Z_BEST_SPEED);
#else
    sz0 = comp4all(1, BufX, Nx_max, Ny_max,  
        (unsigned char *)(&buf_o1_kbo->NSI.zX), zX_BUF_SZ);
    printf("Form_Buf_kbo: comp4all(SPK) to %d bytes\n", sz0);
#endif
    buf_o1_kbo->NSI.sz0_zX = sz0;
#endif
    memcpy(&buf_o1_kbo->buf_upr_UPK, &SD1->buf_upr_UPK, sizeof (buf_upr_UPK_t));

	memcpy(&buf_o1_kbo->NSI.par_k_neobr[0].Mvos, &Bvix_3->out_vosst_k.Mvos_s, sizeof (Mvos_t));
	memcpy(&buf_o1_kbo->NSI.par_k_neobr[0].Par_vos, &Bvix_3->out_vosst_k.Par_vos_s, sizeof (Par_vos_t) * Npol_max);
	memcpy(&buf_o1_kbo->NSI.par_k_neobr[0].Xszhat, &Bvix_3->out_vosst_k.Xszhat_s, sizeof (Xszhat_t));

    memcpy(&buf_o1_kbo->NSI.par_k_neobr[1].Mvos, &Bvix_3->out_vosst_k.Mvos_u, sizeof (Mvos_t));
    memcpy(&buf_o1_kbo->NSI.par_k_neobr[1].Par_vos, &Bvix_3->out_vosst_k.Par_vos_u, sizeof (Par_vos_t) * Npol_max);
    memcpy(&buf_o1_kbo->NSI.par_k_neobr[1].Xszhat, &Bvix_3->out_vosst_k.Xszhat_u, sizeof (Xszhat_t));
#ifdef _ZLIB_
    if (sz0 < zX_BUF_SZ) {
        /* В буфере есть место */
#ifndef _COMP4_
        sz1 = compress_kadr(
            (unsigned char *)BufX_u, sizeof (short) * Nx_max * Ny_upk,
            (unsigned char *)(&buf_o1_kbo->NSI.zX) + sz0, zX_BUF_SZ - sz0, Z_BEST_SPEED);
#else
        if (!flag_FKP4) {
            sz1 = comp4all(1, BufX_u, Nx_max, Ny_upk,
                (unsigned char *)(&buf_o1_kbo->NSI.zX) + sz0, zX_BUF_SZ - sz0);
            printf("Form_Buf_kbo: comp4all(UPK) to %d bytes\n", sz1);
        } else {
            sz1 = comp4all(1, BufX_u, Nx_fkp4, Ny_fkp4 * MAX_FRAGM_FKP4,  
                (unsigned char *)(&buf_o1_kbo->NSI.zX) + sz0, zX_BUF_SZ - sz0);
            printf("Form_Buf_kbo: comp4all(FKP4) to %d bytes\n", sz1);
        }
#endif
        buf_o1_kbo->NSI.sz1_zX = sz1;
	}
#endif

	//При работе с бортом копируем R1
	if (!SD1->MRZ.P_nb) {
	    memcpy(&buf_o1_kbo->par_k_obr[0].R1, &Bvix_2->R1s, sizeof (R1_t));
	    memcpy(&buf_o1_kbo->par_k_obr[1].R1, &Bvix_2->R1u, sizeof (R1_t));
	    memcpy(&buf_o1_kbo->Par_b_obr[0], &Bvix_2->Kpr_t[0], sizeof (k_pr_t));
	    memcpy(&buf_o1_kbo->Par_b_obr[1], &Bvix_2->Kpr_t[1], sizeof (k_pr_t));
	}

#ifdef _PAR_KA_BD
	if(FPO_par != NULL) {
		memcpy(&buf_o1_kbo->FPO_par, FPO_par, sizeof(FPO_par_t)); 
		buf_o1_kbo->p_par_KA = 1;
	}
#endif
}

void
Form_Buf_obz(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
#ifdef _PAR_KA_BD
    FPO_par_t *FPO_par,
#endif
    buf_o1_obz_t *buf_o1_obz)
{
    buf_o1_obz->Nk = SD1->Nk;
	//buf_o1_obz->Tk = Bvix_3->Tk;
	buf_o1_obz->Tk = SD1->Tk;
	memcpy(&buf_o1_obz->MCPP, &SD1->MCPP, sizeof (MCPP_t));
    if (SD1->MCPP.p_MRZ)
        memcpy(&buf_o1_obz->MRZ, &SD1->MRZ, sizeof (MRZ_t));
	buf_o1_obz->P_rej = Bvix_2->P_rej;
//	buf_o1_obz->par_OK.IK_attr = Bvix_2->IK_attr;
	buf_o1_obz->Rezh[0] = Bvix_3->out_vosst_k.par_BSI[0].Rezh;
	buf_o1_obz->Rezh[0] = Bvix_3->out_vosst_k.par_BSI[1].Rezh;

	buf_o1_obz->p_ru =
		//(Bvix_3->Tk >= SD1->MRZ.tn_pi && SD1->Tk <= SD1->MRZ.tk_pi && (SD1->MRZ.pk_ik8 || SD1->MRZ.pk_ik15)) ? 1 : 0;
		(SD1->Tk >= SD1->MRZ.tn_pi && SD1->Tk <= SD1->MRZ.tk_pi && (SD1->MRZ.pk_ik8 || SD1->MRZ.pk_ik15)) ? 1 : 0;

	//	memcpy(&buf_o1_obz->Pasp_k, &SD1->Pasp_kBO_u, sizeof (pasport_k_t));
    memcpy(&buf_o1_obz->buf_upr_UPK, &SD1->buf_upr_UPK, sizeof (buf_upr_UPK_t));
	memcpy(&buf_o1_obz->Par_tek_k, &Bvix_1->Par_tek_k, sizeof (par_tek_k_t));
	memcpy(&buf_o1_obz->K_pr_sb, &Bvix_1->K_pr_sb, sizeof (k_pr_sb_t));
#ifndef _UP2DATE_IK15
	memcpy(&buf_o1_obz->b2sli, &Bvix_2->b2sli, sizeof (b2sli_t));
	memcpy(&buf_o1_obz->SIS_BAO_V, &Bvix_2->SIS_BAO_V, sizeof (sis_bao_v_t));
	memcpy(&buf_o1_obz->Buf_zna4_sob, &Bvix_3->Buf_zna4_sob,sizeof(Buf_zna4_sob_t));
#else
	memcpy(&buf_o1_obz->b2sli, &Bvix_3->b2sli, sizeof (b2sli_t));
	memcpy(&buf_o1_obz->SIS_BAO_V, &Bvix_3->SIS_BAO_V, sizeof (sis_bao_v_t));
	memcpy(&buf_o1_obz->Buf_zna4_sob, &Bvix_2->Buf_zna4_sob,sizeof(Buf_zna4_sob_t));
#endif
	memcpy(&buf_o1_obz->M32, &Bvix_2->M32, sizeof (M_32_t));
	memcpy(&buf_o1_obz->M33, &Bvix_2->M33, sizeof (M_33_t));
	memcpy(&buf_o1_obz->FK, &Bvix_2->FK,sizeof(Res_fk_t) * 2);
	memcpy(&buf_o1_obz->cbk_i18, &Bvix_2->cbk_i18, sizeof(CBK_i18_t));

#ifdef _UP2DATE_IK15
	buf_o1_obz->zna4_sob_o1.p_sb_sli_zbk = Bvix_1->Xsb_zbk.p_km9 || Bvix_1->Xsb_zbk.p_km8 || Bvix_1->Xsb_zbk.p_km23;
#endif
	buf_o1_obz->zna4_sob_o1.p_mrz = SD1->MCPP.p_MRZ;
	buf_o1_obz->zna4_sob_o1.p_ik8 = SD1->MRZ.pk_ik8;
	buf_o1_obz->zna4_sob_o1.p_ik15 = SD1->MRZ.pk_ik15;
	if(SD1->MRZ.P_zad > 1) 
		buf_o1_obz->zna4_sob_o1.p_zap_obr = 1;
	else
		buf_o1_obz->zna4_sob_o1.p_sn_obr = 1;
	buf_o1_obz->zna4_sob_o1.Rezh_93 = buf_o1_obz->P_rej;
	buf_o1_obz->zna4_sob_o1.Rezh_mrz = SD1->MRZ.Rezh;
	buf_o1_obz->zna4_sob_o1.p_sb_mrz = SD1->sb_MRZ;
	buf_o1_obz->zna4_sob_o1.p_prop_k = !SD1->p_buf_ik;
	buf_o1_obz->zna4_sob_o1.Tk = SD1->Tk;
	if(buf_o1_obz->zna4_sob_o1.Rezh_mrz == A1_bsi)
		buf_o1_obz->zna4_sob_o1.p_sb_93 = Bvix_3->out_vosst_k.sb_93_s;
	if(buf_o1_obz->zna4_sob_o1.Rezh_mrz == A2_bsi)
		buf_o1_obz->zna4_sob_o1.p_sb_93 = Bvix_3->out_vosst_k.sb_93_u;
	if(buf_o1_obz->zna4_sob_o1.Rezh_mrz == A4_bsi)
		buf_o1_obz->zna4_sob_o1.p_sb_93 = Bvix_3->out_vosst_k.sb_93_s && Bvix_3->out_vosst_k.sb_93_u;

#ifdef _PAR_KA_BD
	if(FPO_par != NULL)
	{
		memcpy(&buf_o1_obz->FPO_par, FPO_par, sizeof(FPO_par_t)); 
		buf_o1_obz->zna4_sob_o1.p_par_KA = 1;
	}
#endif
}

void
Form_Buf_cim(bvix_1_t *Bvix_1, bvix_2_t *Bvix_2, bvix_3_t *Bvix_3, sd_o1_t *SD1,
    short *BufX, short *BufX_u, buf_o1_cim_t *buf_o1_cim)
{
	unsigned int sz0, sz1;

    buf_o1_cim->Nk = SD1->Nk;
	//buf_o1_cim->Tk = Bvix_3->Tk;
	buf_o1_cim->Tk = SD1->Tk;
	memcpy(&buf_o1_cim->MCPP, &SD1->MCPP, sizeof (MCPP_t));
    if (SD1->MCPP.p_MRZ)
        memcpy(&buf_o1_cim->MRZ, &SD1->MRZ, sizeof (MRZ_t));
	buf_o1_cim->P_rej = Bvix_2->P_rej;
	buf_o1_cim->flag_SPK = 1;

    memcpy(&buf_o1_cim->par_BSI[0], &Bvix_3->out_vosst_k.par_BSI[0], sizeof (par_BSI_t));
	memcpy(&buf_o1_cim->par_BSI[1], &Bvix_3->out_vosst_k.par_BSI[1], sizeof (par_BSI_t));
#ifndef _UP2DATE_IK15
	memcpy(&buf_o1_cim->b2sli, &Bvix_2->b2sli, sizeof (b2sli_t));
	memcpy(&buf_o1_cim->SIS_BAO_V, &Bvix_2->SIS_BAO_V, sizeof (sis_bao_v_t));
#else
	memcpy(&buf_o1_cim->b2sli, &Bvix_3->b2sli, sizeof (b2sli_t));
	memcpy(&buf_o1_cim->SIS_BAO_V, &Bvix_3->SIS_BAO_V, sizeof (sis_bao_v_t));
#endif
    memcpy(&buf_o1_cim->buf_upr_UPK, &SD1->buf_upr_UPK, sizeof (buf_upr_UPK_t));

	memcpy(&buf_o1_cim->bij_s, &SD1->bij_s, sizeof (koef_reg_t) * 3);
	memcpy(&buf_o1_cim->bij_u, &SD1->bij_u, sizeof (koef_reg_t) * 3);

    memcpy(&buf_o1_cim->Mzbk, &Bvix_1->Mzbk, SZOF_Mzbk);

//	memcpy(&buf_o1_cim->par_k_neobr[0].X, BufX, sizeof (short) * Nx_max * Ny_max);
#ifndef _COMP4_
    sz0 = compress_kadr(
        (unsigned char *)BufX, sizeof (short) * Nx_max * Ny_max,
        (unsigned char *)(&buf_o1_cim->NSI.zX), zX_BUF_SZ_CIK, Z_BEST_SPEED);
#else 
    sz0 = comp4all(1, BufX, Nx_max, Ny_max,
        (unsigned char *)(&buf_o1_cim->NSI.zX), zX_BUF_SZ_CIK);
    printf("Form_Buf_cim: comp4all(SPK) to %d bytes\n", sz0);
#endif
    buf_o1_cim->NSI.sz0_zX = sz0;
	memcpy(&buf_o1_cim->NSI.par_k_neobr[0].Mvos, &Bvix_3->out_vosst_k.Mvos_s, sizeof (Mvos_t));
	memcpy(&buf_o1_cim->NSI.par_k_neobr[0].Par_vos, &Bvix_3->out_vosst_k.Par_vos_s, sizeof (Par_vos_t) * Npol_max);
	memcpy(&buf_o1_cim->NSI.par_k_neobr[0].Xszhat, &Bvix_3->out_vosst_k.Xszhat_s, sizeof (Xszhat_t));
	memcpy(&buf_o1_cim->Pasp_k[0], &SD1->Pasp_k_spk, sizeof (pasport_k_t));
	if (BufX_u != NULL) {
        if (Bvix_2->P_rej == 3 || Bvix_2->P_rej == 5) {
            buf_o1_cim->flag_UPK = 0;
            buf_o1_cim->flag_FKP4 = 1;
        } else {
            buf_o1_cim->flag_UPK = 1;
            buf_o1_cim->flag_FKP4 = 0;
        }
//		memcpy(&buf_o1_cim->par_k_neobr[1].X, BufX_u, sizeof (short) * Nx_max * Ny_max);
        if (sz0 < zX_BUF_SZ_CIK) {
            /* В буфере есть место */
#ifndef _COMP4_
            sz1 = compress_kadr(
                (unsigned char *)BufX_u, sizeof (short) * Nx_max * Ny_upk,
                (unsigned char *)(&buf_o1_cim->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0, Z_BEST_SPEED);
#else
            if (buf_o1_cim->flag_UPK) {
                sz1 = comp4all(1, BufX_u, Nx_max, Ny_upk,
                    (unsigned char *)(&buf_o1_cim->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0);
                printf("Form_Buf_cim: comp4all(UPK) to %d bytes\n", sz1);
            } else {
                sz1 = comp4all(1, BufX_u, Nx_fkp4, Ny_fkp4 * MAX_FRAGM_FKP4,  
                    (unsigned char *)(&buf_o1_cim->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0);
                printf("Form_Buf_cim: comp4all(FKP4) to %d bytes\n", sz1);
            }
#endif
            buf_o1_cim->NSI.sz1_zX = sz1;
        } else
            buf_o1_cim->NSI.sz1_zX = 0;
        memcpy(&buf_o1_cim->NSI.par_k_neobr[1].Mvos, &Bvix_3->out_vosst_k.Mvos_u, sizeof (Mvos_t));
        memcpy(&buf_o1_cim->NSI.par_k_neobr[1].Par_vos, &Bvix_3->out_vosst_k.Par_vos_u, sizeof (Par_vos_t) * Npol_max);
        memcpy(&buf_o1_cim->NSI.par_k_neobr[1].Xszhat, &Bvix_3->out_vosst_k.Xszhat_u, sizeof (Xszhat_t));
        memcpy(&buf_o1_cim->Pasp_k[1], &SD1->Pasp_k_upk, sizeof (pasport_k_t));
	} else {
        buf_o1_cim->flag_UPK = 0;
        buf_o1_cim->flag_FKP4 = 0;
    }
}

/* Запускается после подготовки данных для следующего кадра */
void
Form_Buf_cik(sd_ob_t *SD_ob, M_VIX_t *M_VIX, b2sli_t *b2sli, sis_bao_v_t *SIS_BAO_V,
    short *BufX, short *BufX_u, int flag_FKP4, buf_o1_cim_t *buf_o1_cik)
{
	unsigned int sz0, sz1;

    memset(buf_o1_cik, 0, sizeof (buf_o1_cim_t));

    buf_o1_cik->Nk = SD_ob->Nk - 1; /* из-за инкрементации Nk по концу обработки кадра в ТО */
	buf_o1_cik->Tk = SD_ob->Tk;

	memcpy(&buf_o1_cik->b2sli, b2sli, sizeof (b2sli_t));
	memcpy(&buf_o1_cik->SIS_BAO_V, SIS_BAO_V, sizeof (sis_bao_v_t));
	memcpy(&buf_o1_cik->M_VIX, M_VIX, sizeof (M_VIX_t));
    memcpy(&buf_o1_cik->buf_upr_UPK, &SD_ob->buf_upr_UPK, sizeof (buf_upr_UPK_t));
    memcpy(&buf_o1_cik->cbk_i18, &SD_ob->cbk_i18, sizeof (CBK_i18_t));

    buf_o1_cik->flag_SPK = 1;
#ifndef _COMP4_
    sz0 = compress_kadr(
        (unsigned char *)BufX, sizeof (short) * Nx_max * Ny_max,
        (unsigned char *)(&buf_o1_cik->NSI.zX), zX_BUF_SZ_CIK, Z_BEST_SPEED);
#else 
    sz0 = comp4all(1, BufX, Nx_max, Ny_max,
        (unsigned char *)(&buf_o1_cik->NSI.zX), zX_BUF_SZ_CIK);
    printf("Form_Buf_cik: comp4all(SPK) to %d bytes\n", sz0);
#endif
    buf_o1_cik->NSI.sz0_zX = sz0;
	if (BufX_u != NULL) {
        buf_o1_cik->flag_FKP4 = flag_FKP4;
        buf_o1_cik->flag_UPK = !flag_FKP4;
        if (sz0 < zX_BUF_SZ_CIK) {
            /* В буфере есть место */
#ifndef _COMP4_
            sz1 = compress_kadr(
                (unsigned char *)BufX_u, sizeof (short) * Nx_max * Ny_upk,
                (unsigned char *)(&buf_o1_cik->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0, Z_BEST_SPEED);
#else
            if (buf_o1_cik->flag_UPK) {
                sz1 = comp4all(1, BufX_u, Nx_max, Ny_upk,
                    (unsigned char *)(&buf_o1_cik->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0);
                printf("Form_Buf_cik: comp4all(UPK) to %d bytes\n", sz1);
            } else {
                sz1 = comp4all(1, BufX_u, Nx_fkp4, Ny_fkp4 * MAX_FRAGM_FKP4,  
                    (unsigned char *)(&buf_o1_cik->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0);
                printf("Form_Buf_cik: comp4all(FKP4) to %d bytes\n", sz1);
            }
#endif
            buf_o1_cik->NSI.sz1_zX = sz1;
        } else
            buf_o1_cik->NSI.sz1_zX = 0;
    }
}

void
reForm_Buf_cik(M_VIX_t *M_VIX,
    short *BufX, short *BufX_u, buf_o1_cim_t *buf_o1_cik)
{
	unsigned int sz0, sz1;

    if (M_VIX != NULL)
        memcpy(&buf_o1_cik->M_VIX, M_VIX, sizeof (M_VIX_t));

  if (BufX != NULL) {
#ifndef _COMP4_
    sz0 = compress_kadr(
        (unsigned char *)BufX, sizeof (short) * Nx_max * Ny_max,
        (unsigned char *)(&buf_o1_cik->NSI.zX), zX_BUF_SZ_CIK, Z_BEST_SPEED);
#else 
    sz0 = comp4all(1, BufX, Nx_max, Ny_max,
        (unsigned char *)(&buf_o1_cik->NSI.zX), zX_BUF_SZ_CIK);
    printf("reForm_Buf_cik: comp4all(SPK) to %d bytes\n", sz0);
#endif
    buf_o1_cik->NSI.sz0_zX = sz0;
	if (BufX_u != NULL) {
        if (sz0 < zX_BUF_SZ_CIK) {
            /* В буфере есть место */
#ifndef _COMP4_
            sz1 = compress_kadr(
                (unsigned char *)BufX_u, sizeof (short) * Nx_max * Ny_upk,
                (unsigned char *)(&buf_o1_cik->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0, Z_BEST_SPEED);
#else
            if (buf_o1_cik->flag_UPK) {
                sz1 = comp4all(1, BufX_u, Nx_max, Ny_upk,
                    (unsigned char *)(&buf_o1_cik->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0);
                printf("reForm_Buf_cik: comp4all(UPK) to %d bytes\n", sz1);
            } else {
                sz1 = comp4all(1, BufX_u, Nx_fkp4, Ny_fkp4 * MAX_FRAGM_FKP4,  
                    (unsigned char *)(&buf_o1_cik->NSI.zX) + sz0, zX_BUF_SZ_CIK - sz0);
                printf("reForm_Buf_cik: comp4all(FKP4) to %d bytes\n", sz1);
            }
#endif
            buf_o1_cik->NSI.sz1_zX = sz1;
        } else
            buf_o1_cik->NSI.sz1_zX = 0;
    }
  }
}

#endif

#ifdef _PKOOI_O2

void FormBufSIS(int mode, double Tk, char *buf_o1_o2, sis_bao_v_t *SIS_BAO_V)
{
	 buf_o1_ono_t         *buf_o1_ono;
	 buf_o1_kbo_t         *buf_o1_kbo;

	 memcpy(SIS_BAO_V, SIS_BAO_V + 1, sizeof(sis_bao_v_t) * 3);

	if (mode == UVP_TO_ONO)
	{
		buf_o1_ono = (buf_o1_ono_t *)buf_o1_o2;
		memcpy(&SIS_BAO_V[3],&buf_o1_ono->SIS_BAO_V,sizeof(sis_bao_v_t));
	}
	else if (mode == UVP_TO_KBO)
	{
		buf_o1_kbo = (buf_o1_kbo_t *)buf_o1_o2;
		memcpy(&SIS_BAO_V[3],&buf_o1_kbo->SIS_BAO_V,sizeof(sis_bao_v_t));
	}

}

void
Form_Buf_ono_obz(int p_ru, sd_ob_t *SD_ob, buf_ono_obz_t *buf_ono_obz,
    M_32_t *M32, M_33_t *M33, U10_t *U10, U10_t *U10_u,
    Cat_B_t *CAT_B,  Cat_B_t *upkCAT_B, Cat_B_pix_t *CAT_B_pix, Cat_B_pix_t *upkCAT_B_pix, buf_to_ot_t *buf_to_ot)
{

	buf_ono_obz->Nk = SD_ob->Nk;
    buf_ono_obz->Tk = SD_ob->Tk;

	memcpy(&buf_ono_obz->MCPP, &SD_ob->MCPP, sizeof(MCPP_t));
	memcpy(&buf_ono_obz->Buf_zna4_sob, &SD_ob->Buf_zna4_sob, sizeof(Buf_zna4_sob_t));

    Form_cat_otm4ngc(U10, &buf_ono_obz->ngcU10);
    Form_cat_otm_ot(U10_u, &buf_ono_obz->otU10_u);
    memcpy(&buf_ono_obz->Cat_okr, &buf_to_ot->Cat_okr, sizeof (Cat_okr_t));
    memcpy(&buf_ono_obz->Cat_okr_u, &buf_to_ot->Cat_okr_u, sizeof (Cat_okr_t));

	memcpy(&buf_ono_obz->buf_upr_UPK, &SD_ob->buf_upr_UPK, sizeof (buf_upr_UPK_t));
	memcpy(&buf_ono_obz->CAT_B, CAT_B, sizeof (Cat_B_t));
	memcpy(&buf_ono_obz->CAT_B_pix, CAT_B_pix, sizeof (Cat_B_pix_t));
	memcpy(&buf_ono_obz->upkCAT_B, upkCAT_B, sizeof (Cat_B_t));
	memcpy(&buf_ono_obz->upkCAT_B_pix, upkCAT_B_pix, sizeof (Cat_B_pix_t));

	memcpy(&buf_ono_obz->M32, M32, sizeof (M_32_t));
	memcpy(&buf_ono_obz->M33, M33, sizeof (M_33_t));

	buf_ono_obz->p_obr = SD_ob->p_zap_ono && p_ru;

	buf_ono_obz->zna4_sob_ono.p_mrz = SD_ob->MCPP.p_MRZ;
	buf_ono_obz->zna4_sob_ono.p_bort = !SD_ob->MRZ.P_nb;
	if(SD_ob->MRZ.P_zad > 1) 
		buf_ono_obz->zna4_sob_ono.p_zap_obr = 1;
	else
		buf_ono_obz->zna4_sob_ono.p_sn_obr = 1;
	buf_ono_obz->zna4_sob_ono.Rezh = SD_ob->MRZ.Rezh;
	buf_ono_obz->zna4_sob_ono.p_ono = SD_ob->p_zap_ono;
	buf_ono_obz->zna4_sob_ono.Tk = SD_ob->Tk;
	buf_ono_obz->zna4_sob_ono.p_no_sli = buf_ono_obz->Buf_zna4_sob.p_no_sli;
	buf_ono_obz->zna4_sob_ono.p_no_U10 = (U10->n_lb == 0);
	buf_ono_obz->zna4_sob_ono.p_Cat_B_s = (buf_ono_obz->CAT_B.N_b != 0);
	buf_ono_obz->zna4_sob_ono.p_Cat_B_u = (buf_ono_obz->upkCAT_B.N_b != 0);
	buf_ono_obz->zna4_sob_ono.p_m32 = (buf_ono_obz->M32.attr.Ncel > 0);
	buf_ono_obz->zna4_sob_ono.p_m33 = (buf_ono_obz->M33.attr.Ncel > 0);
	buf_ono_obz->zna4_sob_ono.p_par_KA = SD_ob->p_par_KA;
}

void
Form_Buf_dno_obz(int p_ru, sd_ob_t *SD_ob, buf_dno_obz_t *buf_dno_obz, U10_t *U10_u,
    Cat_B_t *upkCAT_B, Cat_B_pix_t *upkCAT_B_pix, buf_to_ot_t *buf_to_ot)
{
    buf_dno_obz->Nk = SD_ob->Nk;
    buf_dno_obz->Tk = SD_ob->Tk;

	memcpy(&buf_dno_obz->MCPP, &SD_ob->MCPP, sizeof(MCPP_t));
	memcpy(&buf_dno_obz->Buf_zna4_sob, &SD_ob->Buf_zna4_sob, sizeof(Buf_zna4_sob_t));
	buf_dno_obz->MCPP.p_MRZ = 0;

    Form_cat_otm_ot(U10_u, &buf_dno_obz->otU10_u);
    memcpy(&buf_dno_obz->Cat_okr_u, &buf_to_ot->Cat_okr_u, sizeof (Cat_okr_t));

	memcpy(&buf_dno_obz->buf_upr_UPK, &SD_ob->buf_upr_UPK, sizeof (buf_upr_UPK_t));
	memcpy(&buf_dno_obz->upkCAT_B, upkCAT_B, sizeof (Cat_B_t));
	memcpy(&buf_dno_obz->upkCAT_B_pix, upkCAT_B_pix, sizeof (Cat_B_pix_t));

	buf_dno_obz->p_obr = SD_ob->p_zap_dno && p_ru;

	buf_dno_obz->zna4_sob_dno.p_mrz = SD_ob->MCPP.p_MRZ;
	buf_dno_obz->zna4_sob_dno.p_bort = !SD_ob->MRZ.P_nb;
	if(SD_ob->MRZ.P_zad > 1) 
		buf_dno_obz->zna4_sob_dno.p_zap_obr = 1;
	else
		buf_dno_obz->zna4_sob_dno.p_sn_obr = 1;
	buf_dno_obz->zna4_sob_dno.Rezh = SD_ob->MRZ.Rezh;
	buf_dno_obz->zna4_sob_dno.p_dno = SD_ob->p_zap_dno;
	buf_dno_obz->zna4_sob_dno.Tk = SD_ob->Tk;
	buf_dno_obz->zna4_sob_dno.p_no_sli = buf_dno_obz->Buf_zna4_sob.p_no_sli;
	buf_dno_obz->zna4_sob_dno.p_no_kadr = buf_dno_obz->Buf_zna4_sob.p_no_kadr_1;
	buf_dno_obz->zna4_sob_dno.p_Cat_B = (buf_dno_obz->upkCAT_B.N_b != 0);
	buf_dno_obz->zna4_sob_dno.p_par_KA = SD_ob->p_par_KA;
}

#endif

#ifndef PAR_FPO_INTERNAL
char *s3_cat[] = {"_spk", "_upk", "_fkp4"};
#endif

void
init_par(int Tip_inf, addrFPO_par_t *FPO_par,
    par_com_t *Par_com, par_target_t *Par_target,
    par_to_t *Par_to, par_po_t *Par_po,
    par_op_t *Par_op, par_ngc_t *Par_ngc,
    par_gospr_t *Par_gospr, 
#ifdef _PKOOI_O2
	par_op_XKO_26_t *Par_op_XKO_26, par_gospr_2_7_t *Par_gospr_2_7,
#endif
	par_JV_z_t *Par_jv_z,
    par_dost_t *Par_dost, par_sli_t *Par_sli
#ifndef _WITHOUT_FK
    ,par_fk_t *Par_fk
#endif
#ifndef _WITHOUT_PER
    ,par_per_t *Par_per
#endif
         )
{
#ifndef PAR_FPO_INTERNAL
    char *s3 = s3_cat[Tip_inf];
    FILE *f;
    char name[256];
#endif

    init_par_tip(Tip_inf, FPO_par, Par_com, Par_target,
        Par_to, Par_po
#ifndef _WITHOUT_FK
        ,Par_fk
#endif
        );

#ifndef PAR_FPO_INTERNAL

    if (Tip_inf != SPK_TINF)
        s3 = "_upk";

    strcpy(name, "data_ngc");
    strcat(name, s3);
    if ((f = fopen(name, "rb")) != NULL) {
        fread(Par_ngc, sizeof (par_ngc_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

    if ((f = fopen("data_op", "rb")) != NULL) {
        fread(Par_op, sizeof (par_op_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

    if ((f = fopen("data_gospr", "rb")) != NULL) {
        fread(Par_gospr, sizeof (par_gospr_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

    if ((f = fopen("data_jv", "rb")) != NULL) {
        fread(Par_jv_z, sizeof (par_JV_z_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

#ifndef _WITHOUT_PER
    if ((f = fopen("data_per", "rb")) != NULL) {
        fread(Par_per, sizeof (par_per_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }
#endif

#ifndef _WITHOUT_FK
    if ((f = fopen("data_fk", "rb")) != NULL) {
        fread(FPO_par->fk->Par1, sizeof (par1_fk_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }
#endif

#else /* PAR_FPO_INTERNAL */
#if 0
    {
        FILE *f1;

        f1 = fopen("Par_jv_z.bin", "wb");
        if (f1) {
            fwrite(FPO_par->jv_z_obj, sizeof (par_JV_z_t), 1, f1);
            fclose(f1);
        }
    }
#endif

    memcpy(Par_op, FPO_par->op_obj, sizeof (par_op_t));
    memcpy(Par_gospr, FPO_par->gospr_obj, sizeof (par_gospr_t));
#ifdef _PKOOI_O2
    memcpy(Par_op_XKO_26, FPO_par->op_XKO_26_obj, sizeof (par_op_XKO_26_t));
    memcpy(Par_gospr_2_7, FPO_par->gospr_2_7_obj, sizeof (par_gospr_2_7_t));
#endif
    memcpy(Par_jv_z, FPO_par->jv_z_obj, sizeof (par_JV_z_t));
#ifndef _WITHOUT_PER
    memcpy(Par_per, FPO_par->per_obj, sizeof (par_per_t));
#endif
    memcpy(Par_dost, FPO_par->dost_obj, sizeof (par_dost_t));
    memcpy(Par_sli, FPO_par->sli_obj, sizeof (par_sli_t));
    memcpy(Par_ngc, FPO_par->ngc_obj, sizeof (par_ngc_t));

#endif
}

void
init_par_tip(int Tip_inf, addrFPO_par_t *FPO_par, par_com_t *Par_com, par_target_t *Par_target,
         par_to_t *Par_to, par_po_t *Par_po
#ifndef _WITHOUT_FK
         ,par_fk_t *Par_fk
#endif
         )
{
#ifndef PAR_FPO_INTERNAL
    char *s3 = s3_cat[Tip_inf];
    FILE *f;
    char name[256];

    strcpy(name, "data_po");
    strcat(name, s3);
    if ((f = fopen(name, "rb")) != NULL) {
        fread(Par_po, sizeof (par_po_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

    strcpy(name, "data_to");
    strcat(name, s3);
    if ((f = fopen(name, "rb")) != NULL) {
        fread(Par_to, sizeof (par_to_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

    strcpy(name, "data_com");
    strcat(name, s3);
    if ((f = fopen(name, "rb")) != NULL) {
        fread(Par_com, sizeof (par_com_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

    if (Tip_inf != SPK_TINF)
        s3 = "_upk";

    strcpy(name, "data_target");
    strcat(name, s3);
    if ((f = fopen(name, "rb")) != NULL) {
        fread(Par_target, sizeof (par_target_t), 1, f);
        fclose(f);
    } else {
        EXIT_SIT(1);
    }

#else /* PAR_FPO_INTERNAL */
#if 0
    FILE *f1;

  if (Tip_inf == SPK_TINF) {
    f1 = fopen("Par_po_spk.bin", "wb");
    if (f1) {
        fwrite(FPO_par->po_spk_obj, sizeof (par_po_t), 1, f1);
        fclose(f1);
    }
    f1 = fopen("Par_target_spk.bin", "wb");
    if (f1) {
        fwrite(FPO_par->target_spk_obj, sizeof (par_target_t), 1, f1);
        fclose(f1);
    }
    f1 = fopen("Par_com_spk.bin", "wb");
    if (f1) {
        fwrite(FPO_par->com_spk_obj, sizeof (par_com_t), 1, f1);
        fclose(f1);
    }
    f1 = fopen("Par_to_spk.bin", "wb");
    if (f1) {
        fwrite(FPO_par->to_spk_obj, sizeof (par_to_t), 1, f1);
        fclose(f1);
    }
  }
#endif

    if (Tip_inf == SPK_TINF) {
        memcpy(Par_po, FPO_par->po_spk_obj, sizeof (par_po_t));
        memcpy(Par_to, FPO_par->to_spk_obj, sizeof (par_to_t));
        memcpy(Par_com, FPO_par->com_spk_obj, sizeof (par_com_t));
        memcpy(Par_target, FPO_par->target_spk_obj, sizeof (par_target_t));
#ifndef _WITHOUT_FK
        memcpy(Par_fk, FPO_par->fk_spk_obj, sizeof (par_fk_t));
#endif
    } else if (Tip_inf == UPK_TINF) {
        memcpy(Par_po, FPO_par->po_upk_obj, sizeof (par_po_t));
        memcpy(Par_to, FPO_par->to_upk_obj, sizeof (par_to_t));
        memcpy(Par_com, FPO_par->com_upk_obj, sizeof (par_com_t));
        memcpy(Par_target, FPO_par->target_upk_obj, sizeof (par_target_t));
#ifndef _WITHOUT_FK
        memcpy(Par_fk, FPO_par->fk_upk_obj, sizeof (par_fk_t));
#endif
    } else {
        memcpy(Par_po, FPO_par->po_fkp4_obj, sizeof (par_po_t));
        memcpy(Par_to, FPO_par->to_fkp4_obj, sizeof (par_to_t));
        memcpy(Par_com, FPO_par->com_fkp4_obj, sizeof (par_com_t));
        memcpy(Par_target, FPO_par->target_upk_obj, sizeof (par_target_t));
#ifndef _WITHOUT_FK
        memcpy(Par_fk, FPO_par->fk_fkp4_obj, sizeof (par_fk_t));
#endif
    }

#endif
}

#ifndef _PAR_KA_BD
/* Инициализация указателей структур параметров функциональных ПРА */
void
allFPO_par_init(addrFPO_par_t *FPO_par)
{
	FPO_par_init(FPO_par);
    par_jv_init(&FPO_par->jv_z_obj);
    par_target_spk_init(&FPO_par->target_spk_obj);
    par_target_upk_init(&FPO_par->target_upk_obj);
}

#endif

#ifndef _MultiCore
unsigned
_crc32(
    unsigned crc,      /*исходное значение контрольной суммы*/
    const void *vbuf,  /*адрес массива*/
    unsigned size);      /*размер массива в байтах*/
#else
void crc32initDSP(void);
unsigned crcXORor32(
	unsigned flag32,// признак расчета по алгоритму CRC32
	unsigned crc, 	// исходное значение контрольной суммы
	void *ADDR_X, 	// адрес массива
	unsigned size);	// размер массива в байтах (кратно 4)
#endif

#ifndef _PKOOI_O2
/* Контроль настраиваемых параметров обработки */
void
Ctrl_nastr_par(sd_ob_t *SD_ob)
{
    par_IN_t *par_IN = (par_IN_t *)&SD_ob->buf_cbk_i10;
    Buf_zna4_sob_t *buf_zna4_sob = &SD_ob->Buf_zna4_sob;
    unsigned int KS_v = 0;

    if (!SD_ob->p_buf_cbk_i10) {
		buf_zna4_sob->p_i10_CBK = 0;
		buf_zna4_sob->p_i10_0 = 0;
		buf_zna4_sob->p_i10_csum = 0;
    } else {
		SD_ob->p_buf_cbk_i10 = 0;
		buf_zna4_sob->p_i10_CBK = 1;
		buf_zna4_sob->p_i10_0 = (par_IN->Ks == 0);
		if (!buf_zna4_sob->p_i10_0) {
#ifdef _MultiCore
			crc32initDSP();
			KS_v = crcXORor32(1, 0x4C11DB7, (unsigned char *)par_IN, sizeof (par_IN_t) - sizeof (par_IN->Ks));
#else
			KS_v = _crc32(0x4C11DB7, (unsigned char *)par_IN, sizeof (par_IN_t) - sizeof (par_IN->Ks));
#endif
			buf_zna4_sob->p_i10_csum = (KS_v == par_IN->Ks);
		} else {
			buf_zna4_sob->p_i10_csum = 0;
		}

		if (buf_zna4_sob->p_i10_csum) {
			/* Контрольная сумма И10 корректна */
			memcpy(&SD_ob->cbk_i10, &SD_ob->buf_cbk_i10, sizeof (CBK_i10_t));
			SD_ob->p_cbk_i10 = 1;
			buf_zna4_sob->p_i10_proc = 1;
		}
    }
}
#endif

void rotx(double u, double M[3][3]);
void roty(double u, double M[3][3]);
void rotz(double u, double M[3][3]);
void umnmm(double V[3][3], double A[3][3], double W[3][3]);

void Rot_SSK_VSK(double RotXYZ[3][3], double ux, double uy, double uz)
{
	double WX[3][3], WY[3][3], WZ[3][3], W_XY[3][3];

	rotx(ux, WX);
	roty(uy, WY);
	rotz(uz, WZ);
	umnmm(WX, WY, W_XY);
	umnmm(W_XY, WZ, RotXYZ);
}

/* Установка настраиваемых параметров пересчета */
void
Set_RotXYZ(
	par_com_t *par_com_spk, par_com_t *par_com_upk, par_com_t *par_com_fkp4)
{

	//Расчет RotXYZ, RotXYZ_1 для ШПК и УПК
	Rot_SSK_VSK(par_com_spk->RotXYZ, par_com_spk->ux, par_com_spk->uy, par_com_spk->uz);
	Rot_SSK_VSK(par_com_spk->RotXYZ_1, -par_com_spk->ux, -par_com_spk->uy, -par_com_spk->uz);
	Rot_SSK_VSK(par_com_upk->RotXYZ, par_com_upk->ux, par_com_upk->uy, par_com_upk->uz);
	Rot_SSK_VSK(par_com_upk->RotXYZ_1, -par_com_upk->ux, -par_com_upk->uy, -par_com_upk->uz);
    memcpy(par_com_fkp4->RotXYZ, par_com_upk->RotXYZ, sizeof (par_com_fkp4->RotXYZ));
    memcpy(par_com_fkp4->RotXYZ_1, par_com_upk->RotXYZ_1, sizeof (par_com_fkp4->RotXYZ_1));
}

void Print_Buf_zna4_sob(int Nk, Buf_zna4_sob_t *Buf_zna4_sob, int p);
void Print_i01(sd_ob_t *SD_ob, b2i01_t *b2i01, int p);

#define e_psi 0.001

void
Form_buf_cbk(sd_ob_t *SD_ob, b2i01_t *b2i01)
{
    int i;

    if (b2i01->nz_i01 > 0) {
	    i = b2i01->nz_i01 - 1;

	    SD_ob->buf_upr_UPK.t_pr = b2i01->tpr[i];
	    SD_ob->buf_upr_UPK.rastrUPK = b2i01->cbk_i01[i].rastrUPK;
	    SD_ob->buf_upr_UPK.SPN_UPK = b2i01->cbk_i01[i].SPN_UPK;
	    SD_ob->buf_upr_UPK.psiY = b2i01->cbk_i01[i].psiY;
	    SD_ob->buf_upr_UPK.psiZ = b2i01->cbk_i01[i].psiZ;
	    SD_ob->buf_upr_UPK.psi_Y = Psi2Rad(b2i01->cbk_i01[i].psiY);
	    SD_ob->buf_upr_UPK.psi_Z = Psi2Rad(b2i01->cbk_i01[i].psiZ);
	    SD_ob->buf_upr_UPK.x_ug_f = b2i01->cbk_i01[i].jFR; // >> 1;
	    SD_ob->buf_upr_UPK.y_ug_f = b2i01->cbk_i01[i].iFR;

	    SD_ob->buf_upr_UPK.sostSZK = b2i01->cbk_i01[i].sostSZK;

	    SD_ob->buf_cbk_fk_bao.t_pr = b2i01->tpr[i];
	    SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_s = b2i01->cbk_i01[i].fkbaoSPKtt;
	    SD_ob->buf_cbk_fk_bao.p_fk_bao_s = b2i01->cbk_i01[i].fkbaoSPK;
	    SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_u = b2i01->cbk_i01[i].fkbaoUPKtt;
	    SD_ob->buf_cbk_fk_bao.p_fk_bao_u = b2i01->cbk_i01[i].fkbaoUPK;
	    SD_ob->buf_cbk_fk_bao.A1 = b2i01->cbk_i01[i].bsiA1;
	    SD_ob->buf_cbk_fk_bao.A2 = b2i01->cbk_i01[i].bsiA2;

	    SD_ob->buf_upr_UPK.rastrUPK_K1 = b2i01->cbk_i01[i].rastrUPK_K1;
	    SD_ob->buf_upr_UPK.K2 = b2i01->cbk_i01[i].GeoUPK_K2;
	    SD_ob->buf_upr_UPK.K3 = b2i01->cbk_i01[i].PN_UPK_K3;
	    SD_ob->buf_upr_UPK.K4 = b2i01->cbk_i01[i].PN_UPK_K4;
    }
}

void
Form_pr_ob_FKBAO(sd_ob_t *SD_ob)
{
	int p = 0;


	SD_ob->p_ob_FKBAO = 0;

	p = SD_ob->buf_cbk_fk_bao.A1 | SD_ob->buf_cbk_fk_bao.p_fk_bao_u | SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_s |
		SD_ob->buf_cbk_fk_bao.A2 | SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_u;

	if (SD_ob->buf_cbk_fk_bao.p_fk_bao_s == 1 && p == 0)
		SD_ob->p_ob_FKBAO = 1;
}

void
Form_pr_UPK(sd_ob_t *SD_ob)
{
	if (SD_ob->p_bx_upk == 0) {

		SD_ob->p_bx_upk = 1;
	} else {
	    SD_ob->buf_upr_UPK.p_izm[0] = 0; SD_ob->buf_upr_UPK.p_izm[1] = 0;
	    SD_ob->buf_upr_UPK.p_izm[2] = 0;

        if (fabs(SD_ob->buf_upr_UPK.psi_Y - SD_ob->buf_upr_UPK_p.psi_Y) > e_psi ||
                fabs(SD_ob->buf_upr_UPK.psi_Z - SD_ob->buf_upr_UPK_p.psi_Z) > e_psi)
            SD_ob->buf_upr_UPK.p_izm[0] = 1;
        if ((SD_ob->buf_upr_UPK.y_ug_f != SD_ob->buf_upr_UPK_p.y_ug_f) ||
                (SD_ob->buf_upr_UPK.x_ug_f != SD_ob->buf_upr_UPK_p.x_ug_f))
			SD_ob->buf_upr_UPK.p_izm[0] |= 1;

	    if (SD_ob->buf_upr_UPK.rastrUPK != SD_ob->buf_upr_UPK_p.rastrUPK)
			    SD_ob->buf_upr_UPK.p_izm[1] = 1;

	    if (SD_ob->buf_upr_UPK.rastrUPK_K1 != SD_ob->buf_upr_UPK_p.rastrUPK_K1 ||
            SD_ob->buf_upr_UPK.K2 != SD_ob->buf_upr_UPK_p.K2 ||
		    SD_ob->buf_upr_UPK.K3 != SD_ob->buf_upr_UPK_p.K3 ||
            SD_ob->buf_upr_UPK.K4 != SD_ob->buf_upr_UPK_p.K4)
			    SD_ob->buf_upr_UPK.p_izm[2] = 1;
    }
}

void
obr_1par_OK(par_ok_fk_t M_ok, int p_st, int p_tek, int p_pr, int *p_sb_ok, int *p_zns)
{
	if (p_st != p_tek) {
		if (p_tek != 0) {
			if (p_pr == 1) {
				if (M_ok.p_n == 0) {
					M_ok.p_n = 1;
					*p_zns = 1;
					M_ok.n++;
				} else
					M_ok.p_sb = 1;
			} else
				*p_sb_ok = 1;
		} else
			M_ok.p_ok = 1;
	} else if (p_tek != 0) {
        if (M_ok.p_sb != 1)
            M_ok.n++;
    }
}

void
obr_par_OK_FKBAO(sd_ob_t *SD_ob, int *p_sb_ok)
{
	int p_pr;
	int  p_zns;

	p_pr = 1;
	obr_1par_OK(SD_ob->M_izm_par_ok[0], SD_ob->buf_cbk_fk_bao_p.p_fk_bao_s, SD_ob->buf_cbk_fk_bao.p_fk_bao_s, p_pr, p_sb_ok, &p_zns);
	p_pr &= SD_ob->buf_cbk_fk_bao.p_fk_bao_s;
	obr_1par_OK(SD_ob->M_izm_par_ok[1], SD_ob->buf_cbk_fk_bao_p.A1, SD_ob->buf_cbk_fk_bao.A1, p_pr, p_sb_ok, &p_zns);
	p_pr &= SD_ob->buf_cbk_fk_bao.A1;
	obr_1par_OK(SD_ob->M_izm_par_ok[2], SD_ob->buf_cbk_fk_bao_p.p_fk_bao_u, SD_ob->buf_cbk_fk_bao.p_fk_bao_u, p_pr, p_sb_ok, &p_zns);
	p_pr &= SD_ob->buf_cbk_fk_bao.p_fk_bao_u;
	obr_1par_OK(SD_ob->M_izm_par_ok[3], SD_ob->buf_cbk_fk_bao_p.p_fk_bao_tt_s, SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_s, p_pr, p_sb_ok, &p_zns);
	p_pr &= SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_s;
	obr_1par_OK(SD_ob->M_izm_par_ok[4], SD_ob->buf_cbk_fk_bao_p.A2, SD_ob->buf_cbk_fk_bao.A2, p_pr, p_sb_ok, &p_zns);
	p_pr &= SD_ob->buf_cbk_fk_bao.A2;
	obr_1par_OK(SD_ob->M_izm_par_ok[5], SD_ob->buf_cbk_fk_bao_p.p_fk_bao_tt_u, SD_ob->buf_cbk_fk_bao.p_fk_bao_tt_u, p_pr, p_sb_ok, &p_zns);

	if (*p_sb_ok == 0)
		SD_ob->p_fk_bao = 1;
	else
		SD_ob->p_fk_bao = 0;
}

/* Предкадровая запись в буфер значимых событий по И1 */
void
Form_zna4_sob_i01(sd_ob_t *SD_ob, b2i01_t *b2i01, int p_sb_ok)
{
	int i;

	if (b2i01->nz_i01 != 0) {
		i = b2i01->nz_i01 - 1;

		SD_ob->Buf_zna4_sob.bsiA1 = b2i01->cbk_i01[i].bsiA1;
		SD_ob->Buf_zna4_sob.bsiA2 = b2i01->cbk_i01[i].bsiA2;
		SD_ob->Buf_zna4_sob.bsiA4 = b2i01->cbk_i01[i].bsiA4;
		SD_ob->Buf_zna4_sob.fkbaoSPK = b2i01->cbk_i01[i].fkbaoSPK;
		SD_ob->Buf_zna4_sob.fkbaoSPKtt = b2i01->cbk_i01[i].fkbaoSPKtt;
		SD_ob->Buf_zna4_sob.fkbaoUPK = b2i01->cbk_i01[i].fkbaoUPK;
		SD_ob->Buf_zna4_sob.fkbaoUPKtt = b2i01->cbk_i01[i].fkbaoUPKtt;
		SD_ob->Buf_zna4_sob.rastrUPK_K1 = b2i01->cbk_i01[i].rastrUPK_K1;
		SD_ob->Buf_zna4_sob.GeoUPK_K2 = b2i01->cbk_i01[i].GeoUPK_K2;
		SD_ob->Buf_zna4_sob.PN_UPK_K3 = b2i01->cbk_i01[i].PN_UPK_K3;
		SD_ob->Buf_zna4_sob.PN_UPK_K4 = b2i01->cbk_i01[i].PN_UPK_K4;
		SD_ob->Buf_zna4_sob.SPN_UPK = b2i01->cbk_i01[i].SPN_UPK;
		SD_ob->Buf_zna4_sob.sostSZK = b2i01->cbk_i01[i].sostSZK;
		SD_ob->Buf_zna4_sob.p_sb_ok = p_sb_ok;
	}
}

void
OBR_inf_cbk(sd_ob_t *SD_ob, b2i01_t *b2i01)
{
    int p_sb_ok = 0;

    if (SD_ob->p_bx_cbk == 0) { // первый вход
	    // начальные восстановления
	    SD_ob->p_SZK0 = 0;
	    SD_ob->n_SZK0 = 0;
	    SD_ob->p_SZK1 = 0;
	    SD_ob->n_SZK1 = 0;

	    Form_buf_cbk(SD_ob, b2i01);
	    SD_ob->p_bx_cbk = 1;
#ifndef _MultiCore
        if (SD_ob->fout_ctrl.OUT_UVP)
	        Print_i01(SD_ob, b2i01, 1);
#endif
	    if (SD_ob->buf_upr_UPK.sostSZK == 1) { //открыты
		    Form_pr_ob_FKBAO(SD_ob);
		    SD_ob->p_SZK1 = 1;
		    SD_ob->n_SZK1++;
	    } else {
		    SD_ob->p_SZK0 = 1;
		    SD_ob->n_SZK0++;
	    }

    } else { // SD_ob->p_bx_cbk = 1
	    memcpy(&SD_ob->buf_cbk_fk_bao_p, &SD_ob->buf_cbk_fk_bao, sizeof(buf_cbk_fk_bao_t));
		memcpy(&SD_ob->buf_upr_UPK_p2, &SD_ob->buf_upr_UPK_p, sizeof(buf_upr_UPK_t));
		memcpy(&SD_ob->buf_upr_UPK_p, &SD_ob->buf_upr_UPK, sizeof(buf_upr_UPK_t));

	    Form_buf_cbk(SD_ob, b2i01);
#ifndef _MultiCore
        if (SD_ob->fout_ctrl.OUT_UVP)
	        Print_i01(SD_ob, b2i01, 0);
#endif

	    if (SD_ob->buf_upr_UPK.sostSZK == 1) { //открыты
		    Form_pr_UPK(SD_ob);
		    SD_ob->p_SZK1 = 1;
		    SD_ob->n_SZK1++;
	    }
	    else{
		    obr_par_OK_FKBAO(SD_ob, &p_sb_ok);
		    SD_ob->p_SZK0 = 1;
		    SD_ob->n_SZK0++;
	    }
    }

    /* Контроль сдвига УПК */
    SD_ob->p_sdvUPK_prev2 = SD_ob->p_sdvUPK_prev;
    SD_ob->p_sdvUPK_prev = SD_ob->p_sdvUPK;
    SD_ob->p_sdvUPK = SD_ob->buf_upr_UPK.p_izm[0];

    Form_zna4_sob_i01(SD_ob, b2i01, p_sb_ok);
}
