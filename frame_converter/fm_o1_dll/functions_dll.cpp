#define _GLOB_DEF

#define FPO_OUT_TSTAMP_UVP

/* To ignore max(), min() on MSVC */
#ifdef _MSC_VER
#define NOMINMAX
#endif
#if defined WIN32 && defined _MT_ENABLED
#include <process.h>
#endif

#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#ifndef _MultiCore

#ifndef _BUF_CTRL
#define BUF_CTRL_t unsigned
#define init_buf_ctrl_ipio(ip, nport, sock_type, server_mode, num_clients, to0from1, nbuf, buflen, event_delay, flog) (BUF_CTRL_t *) (~0)
#define fini_buf_ctrl_ipio(b, s)
#endif

#endif

#include "fpo/structs.h"
#include "fpo/SD.h"
#include "fpo/par_mod.h"

#include "tpo/ils_def.h"

#include "uvp/uvp_glob.h"
#include "uvp/uvp_ctrl.h"
#include "functions_dll.h"

//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************

int min_decimals = 4;

void M33DataToMsg(M_33_t* m33_buf, MessagesData_2* msgs_data)
{
	if (m33_buf == NULL)
		return;

	int tmp_cel_count = m33_buf->attr.Ncel;
	msgs_data->service.count_cel = tmp_cel_count;
	msgs_data->data.resize(tmp_cel_count);

	typedef MessagesData_2 MD;
	for (int i = 0; i < tmp_cel_count; i++)
	{
		m33_t& tmp_buf = m33_buf->par_33[i];
		msgs_data->data[i].resize(MD::PARAMS_COUNT);
		msgs_data->data[i][MD::N_CEL] = MsgParam(i + 1);
		msgs_data->data[i][MD::SHST] = MsgParam(tmp_buf.shst * obr_GRADr);
		msgs_data->data[i][MD::DLST] = MsgParam(tmp_buf.dlst * obr_GRADr);
		msgs_data->data[i][MD::T_OBN_S] = MsgParam(tmp_buf.t_obn_s, MsgParam::MDT_TIME);

		msgs_data->data[i][MD::NOM_JV] = MsgParam(tmp_buf.nom_jv);
		msgs_data->data[i][MD::P_SOOB] = MsgParam(tmp_buf.p_soob);
		msgs_data->data[i][MD::NN_JV] = MsgParam(tmp_buf.nn_jv);
		msgs_data->data[i][MD::PR_K] = MsgParam(tmp_buf.pr_k);
		msgs_data->data[i][MD::EE] = MsgParam(tmp_buf.ee);
		msgs_data->data[i][MD::AE] = MsgParam(tmp_buf.ae);
		msgs_data->data[i][MD::BE] = MsgParam(tmp_buf.be);
		msgs_data->data[i][MD::T_OBN_DS] = MsgParam(tmp_buf.t_obn_ds, MsgParam::MDT_TIME);
		msgs_data->data[i][MD::TNAB] = MsgParam(tmp_buf.tnab, MsgParam::MDT_TIME);

		msgs_data->data[i][MD::P_DS] = MsgParam(tmp_buf.p_ds);
		msgs_data->data[i][MD::P_BAO] = MsgParam(tmp_buf.p_bao);
		msgs_data->data[i][MD::NOM_TR] = MsgParam(tmp_buf.nom_tr);
		msgs_data->data[i][MD::Q_MIN] = MsgParam(tmp_buf.q_min);
		msgs_data->data[i][MD::Q_MAX] = MsgParam(tmp_buf.q_max);
		msgs_data->data[i][MD::H_MIN] = MsgParam(tmp_buf.h_min);
		msgs_data->data[i][MD::H_MAX] = MsgParam(tmp_buf.h_max);
		msgs_data->data[i][MD::ALFA] = MsgParam(tmp_buf.alfa);
		msgs_data->data[i][MD::BETA] = MsgParam(tmp_buf.beta);
		msgs_data->data[i][MD::P_CAM] = MsgParam(tmp_buf.p_cam);
		msgs_data->data[i][MD::P_VOSST] = MsgParam(tmp_buf.p_vosst);
		msgs_data->data[i][MD::P_SB] = MsgParam(tmp_buf.p_sb);
		msgs_data->data[i][MD::P_BLAG] = MsgParam(tmp_buf.p_blag);
		msgs_data->data[i][MD::PID] = MsgParam(tmp_buf.Pid);
	}
}

void M32DataToMsg(const BUF_TR_vars_t& vars, int n_k, 
				m32_t* par_32, MessagesData* msgs_data)
{
	//service
	msgs_data->service.init_flag = vars.init_flag;
	msgs_data->service.max1 = vars.max1;
	msgs_data->service.max2 = vars.max2;
	msgs_data->service.count_nk_cel = vars.count_nk_cel;
	msgs_data->service.buf_nk_cel = vars.buf_nk_cel;
	msgs_data->service.count_cel = vars.count_cel;
	msgs_data->service.buf_cel = vars.buf_cel;
	msgs_data->service.start_attr = vars.start_attr;
	msgs_data->service.last_attr = vars.last_attr;
	msgs_data->service.start_ind = vars.start_ind;
	msgs_data->service.last_ind = vars.last_ind;

	//msgs_data->data.resize(msgs_data->service.count_nk_cel);
	std::vector<int> indexes_to_remove;
	msgs_data->data.resize(msgs_data->service.count_cel);
	typedef MessagesData MD;
	for(int i = 0; i < msgs_data->service.count_cel; ++i)
	{
		msgs_data->data[i].resize(MD::PARAMS_COUNT);
		msgs_data->data[i][MD::N_CEL] = MsgParam(i + 1);
		msgs_data->data[i][MD::N_K] = MsgParam(n_k);
		
		msgs_data->data[i][MD::NOM_B] = MsgParam(par_32[i].nom_b);
		msgs_data->data[i][MD::NOM_M] = MsgParam(par_32[i].nom_M);
		msgs_data->data[i][MD::P_SOOB] = MsgParam(par_32[i].p_soob);
		msgs_data->data[i][MD::P_TR] = MsgParam(par_32[i].p_tr);

		msgs_data->data[i][MD::SHST] = MsgParam(par_32[i].shst * obr_GRADr);
		msgs_data->data[i][MD::DLST] = MsgParam(par_32[i].dlst * obr_GRADr);
		msgs_data->data[i][MD::EE] = MsgParam(par_32[i].ee);
		msgs_data->data[i][MD::AE] = MsgParam(par_32[i].ae);
		msgs_data->data[i][MD::BE] = MsgParam(par_32[i].be);

		msgs_data->data[i][MD::T_OBN] = MsgParam(par_32[i].t_obn, MsgParam::MDT_TIME);
		msgs_data->data[i][MD::T_SOPR] = MsgParam(par_32[i].t_sopr, MsgParam::MDT_TIME);
		msgs_data->data[i][MD::T1] = MsgParam(par_32[i].t[0], MsgParam::MDT_TIME);
		msgs_data->data[i][MD::T2] = MsgParam(par_32[i].t[1], MsgParam::MDT_TIME);
		msgs_data->data[i][MD::T3] = MsgParam(par_32[i].t[2], MsgParam::MDT_TIME);
		msgs_data->data[i][MD::T4] = MsgParam(par_32[i].t[3], MsgParam::MDT_TIME);
		msgs_data->data[i][MD::AZST] = MsgParam(par_32[i].azst * obr_GRADr);
		msgs_data->data[i][MD::DAZST] = MsgParam(par_32[i].dazst);

		msgs_data->data[i][MD::P_CAM] = MsgParam(par_32[i].p_cam);
		msgs_data->data[i][MD::P_CAM1] = MsgParam(par_32[i].p_cam1);
		msgs_data->data[i][MD::P_IDENT0] = MsgParam(par_32[i].p_ident0);
		msgs_data->data[i][MD::P_BLAG] = MsgParam(par_32[i].p_blag);
		msgs_data->data[i][MD::N_N] = MsgParam(par_32[i].n_n);
		if ((par_32[i].n_n > 1) || (par_32[i].n_v > 1))
			indexes_to_remove.push_back(i);
		msgs_data->data[i][MD::N_V] = MsgParam(par_32[i].n_v);
		msgs_data->data[i][MD::PD] = MsgParam(par_32[i].Pd);
		msgs_data->data[i][MD::N_ST] = MsgParam(par_32[i].n_st);

		msgs_data->data[i][MD::X0] = MsgParam(par_32[i].x0);
		msgs_data->data[i][MD::Y0] = MsgParam(par_32[i].y0);

		msgs_data->data[i][MD::T_MIN] = MsgParam(par_32[i].tmin, MsgParam::MDT_TIME);
		msgs_data->data[i][MD::T_MAX] = MsgParam(par_32[i].tmax, MsgParam::MDT_TIME);

		msgs_data->data[i][MD::A01] = MsgParam(par_32[i].a01);
		msgs_data->data[i][MD::A11] = MsgParam(par_32[i].a11);
		msgs_data->data[i][MD::A21] = MsgParam(par_32[i].a21);
		msgs_data->data[i][MD::B01] = MsgParam(par_32[i].b01);
		msgs_data->data[i][MD::B11] = MsgParam(par_32[i].b11);
		msgs_data->data[i][MD::B21] = MsgParam(par_32[i].b21);

		msgs_data->data[i][MD::A02] = MsgParam(par_32[i].a02);
		msgs_data->data[i][MD::A12] = MsgParam(par_32[i].a12);
		msgs_data->data[i][MD::A22] = MsgParam(par_32[i].a22);
		msgs_data->data[i][MD::B02] = MsgParam(par_32[i].b02);
		msgs_data->data[i][MD::B12] = MsgParam(par_32[i].b12);
		msgs_data->data[i][MD::B22] = MsgParam(par_32[i].b22);

		msgs_data->data[i][MD::TIP] = MsgParam(par_32[i].tip);
		msgs_data->data[i][MD::KL] = MsgParam(par_32[i].kl);
		msgs_data->data[i][MD::GOS] = MsgParam(par_32[i].gos);

		msgs_data->data[i][MD::P_VOSST] = MsgParam(par_32[i].p_vosst);
		msgs_data->data[i][MD::P_SB] = MsgParam(par_32[i].p_sb);
		msgs_data->data[i][MD::NSBKDR] = MsgParam(par_32[i].Nsbkdr);
		msgs_data->data[i][MD::NSBFR] = MsgParam(par_32[i].Nsbfr);
		msgs_data->data[i][MD::NSBPO] = MsgParam(par_32[i].NsbPO);
		msgs_data->data[i][MD::NB_SLI] = MsgParam(par_32[i].NB_SLI);

		msgs_data->data[i][MD::N_AM32] = MsgParam(par_32[i].n_aM32);


		#if defined _PKOOI_O1 || defined _PKOOI_O2 || defined _PKOOI_O3
			msgs_data->data[i][MD::P_AZIM] = MsgParam(par_32[i].p_azim);
			msgs_data->data[i][MD::PR] = MsgParam(par_32[i].Pr);
			msgs_data->data[i][MD::R] = MsgParam(par_32[i].R);
			msgs_data->data[i][MD::ROR] = MsgParam(par_32[i].ROR);
		#endif

		
	}

	for (size_t i = indexes_to_remove.size()-1; i >= 0; i--)
	{
		msgs_data->data.erase(msgs_data->data.begin() + i);
		msgs_data->service.count_nk_cel--;
	}
}



int getNumByName(const char* fname)
{
	std::string fname_str(fname);
	std::string tmp = fname_str.substr(0, fname_str.find_last_of('.'));
	int start = tmp.find_first_of("0123456789");
	if(start != -1)
		return strtoul(tmp.substr(start, tmp.size()).c_str(), (char **)NULL, 10);
	return -1;
}

int processFrame(UVP_O1_CTRL_t *uvp_o1_ctrl, const char* fname)
{
	FILE *f;
	uvp_glob_t          *globals = uvp_o1_ctrl->globals;
	piel_t              *ukils = globals->ukils;
	get_eils(sd_o1_t, SD1, ukils);

	if ((f = fopen(fname, "rb")) != NULL) 
	{
		fread((unsigned char *)uvp_o1_ctrl->buf_ik, sizeof (unsigned char), uvp_o1_ctrl->buf_ik_sz, f);
		fclose(f);
	}
	else
		return 1;

	if (!uvp_o1_ctrl->globals->stop)
		uvp_o1_ctrl->p_buf_ik = 1;
	/*
    * Обработка кадра
    */
	BeforeKadrActionsO1(uvp_o1_ctrl);

    KadrDataProcessing(uvp_o1_ctrl->globals);

    /* Подготовка выдачи результатов */
    AfterKadrActionsO1(uvp_o1_ctrl);

	
	fflush(stdout);
	return 0;
}

int initAll(UVP_CTRL_t& uvp_ctrl_loc, int nk1, char* Film_dir, int need_xls = 0)
{
	int     pnodes = 0,  pnode = 0, 
			iolog_flag = 0, role = UVP_TO,
			broadcast_kadr = 0, create_film_dirs = 0,
			m32_count = 0, i = 0;

	char    *Film_dir_u = NULL, *Dcim_dir = NULL, 
			*Dcim_dir_u = NULL,	*ip = NULL;

	 UVP_CTRL_t *uvp_ctrl = &uvp_ctrl_loc;

	 unsigned int print_scale = need_xls ? 0xFFFFFFFF : 0;

	 gupr_t  Gupr_loc, *Gupr = &Gupr_loc;

	#ifdef _FM_O1
		role = UVP_O1;
	#endif

	UVP_ctrl_init(uvp_ctrl, (unsigned char)(role == UVP_TO),
        (unsigned char)pnode, (unsigned char)role, (unsigned char)pnodes, iolog_flag,
        Film_dir, Film_dir_u, nk1, create_film_dirs, print_scale);

    UVP_Dcim_init(uvp_ctrl, Dcim_dir, Dcim_dir_u);

	kooiSIGinit();

	if (UVP_o1_ctrl_init(uvp_ctrl, ip, broadcast_kadr))
        return -1;
	else
	{
		return 0;
	}
}

void UVP_o1_ctrl_kadr_One(UVP_O1_CTRL_t *uvp_o1_ctrl, int n, char* format)
{
	char full_fname[256];
	sprintf(full_fname, format, n);
	processFrame(uvp_o1_ctrl, full_fname);
}

void UVP_o1_ctrl_kadr_BinVersion(
    UVP_O1_CTRL_t *uvp_o1_ctrl, int st_nk, int end_nk)
{
	char full_fname[256];
	struct _finddata_t fileinfo;
	int cur_num = -1, res = 0;
	char* tmp_ss = uvp_o1_ctrl->uvp_ctrl->s2;
	long hFile = 0;
	if(st_nk == -1)
		st_nk = 1;
	{
		char dir[256];
		(void) snprintf(dir, 256, "%s%s", uvp_o1_ctrl->uvp_ctrl->Film_dir, "/*frame*.bin");
		hFile = _findfirst(dir, &fileinfo);
	}
	
	if (hFile == -1)
		return;
	
	cur_num = getNumByName(fileinfo.name);
	uvp_o1_ctrl->globals->nk = cur_num;
	

	while(cur_num < st_nk)
	{
		res = _findnext(hFile, &fileinfo);
		if (res)
			return;
		else
			cur_num = getNumByName(fileinfo.name);
	}
	if (res)
	{
		(void) snprintf(full_fname, 256, "%s/%s", uvp_o1_ctrl->uvp_ctrl->Film_dir, fileinfo.name);
		if(processFrame(uvp_o1_ctrl, full_fname))
			printf("Error not found file %s", full_fname);
	}
	while(1)
	{
		res = _findnext(hFile, &fileinfo);
		if (res)
			break;

		cur_num = getNumByName(fileinfo.name);
		uvp_o1_ctrl->globals->nk = cur_num;
		(void) snprintf(full_fname, 256, "%s/%s", uvp_o1_ctrl->uvp_ctrl->Film_dir, fileinfo.name);
		processFrame(uvp_o1_ctrl, full_fname);
	}
	_findclose(hFile);
}

int catchSP(char* Film_dir, int st_nk, int end_nk, BUF_TR_vars_t* vars, 
			std::vector<BUF_TR_attr_t>& attr, std::vector<m32_t>& par_32,
			int need_xls)
{
	int i = 0;
	int nk1 =  (st_nk == -1) ? 1 : st_nk;
	UVP_CTRL_t uvp_ctrl_loc;
	if(initAll(uvp_ctrl_loc, nk1, Film_dir, need_xls))
		return -1;

	 if(end_nk != -1)
	 {
		long hFile = 0;
		char dir[256];
		char format[256];
		struct _finddata_t fileinfo;
		char common_part[50];
		if(st_nk == -1)
			st_nk = 1;
		{
			if(end_nk < st_nk)
			{
				i = st_nk;
				st_nk = end_nk;
				end_nk = i;
			}

			(void) snprintf(dir, 256, "%s/%s", uvp_ctrl_loc.uvp_o1_ctrl->uvp_ctrl->Film_dir, 
						"*frame*.bin");

			hFile = _findfirst(dir, &fileinfo);
		}
		sscanf(fileinfo.name,"%[^0-9]", &common_part);
		for(i = st_nk; i <= end_nk; ++i)
		{
			(void) snprintf(format, 256, "%s/%s%.*d.bin", uvp_ctrl_loc.uvp_o1_ctrl->uvp_ctrl->Film_dir, 
			common_part, min_decimals, i);

			UVP_o1_ctrl_kadr_One(uvp_ctrl_loc.uvp_o1_ctrl, i, &format[0]);
		}
	 }
	 else
		UVP_o1_ctrl_kadr_BinVersion(uvp_ctrl_loc.uvp_o1_ctrl, st_nk, end_nk);

	*vars = uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->vars;

	attr.resize(vars->count_cel);
	std::copy_n(uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->attr, vars->count_nk_cel, attr.begin());

	par_32.resize(vars->count_cel);
	std::copy_n(uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->par_32, vars->count_nk_cel, par_32.begin());

	UVP_o1_ctrl_fini(&uvp_ctrl_loc.uvp_o1_ctrl);

	return 0;
};




///EXPORT FUNCTIONS
void setMinDecimalsInFname(int min_dec)
{
	min_decimals = min_dec;
}

int catchMessages(char* dir, int start_num, int end_num, MessagesData* msgs_data, int need_xls)
{
	BUF_TR_vars_t vars;
	std::vector<BUF_TR_attr_t> attr;
	std::vector<m32_t> par_32;

	int res = catchSP(dir, start_num, end_num, &vars, attr, par_32, need_xls);
	if (par_32.size() > 0)
	{
		for (int i = 0; i < attr.size(); ++i)
			M32DataToMsg(vars, attr[i].n_k, par_32.data(), msgs_data);
	}
		
	return res;
}


int catchMessagesFromOneFrame(const std::string& fname, MessagesData* msgs_data, MessagesData_2* msgs_data_2, int need_xls)
{
	int num = getNumByName(fname.c_str());

	int n = fname.find_last_of("\\/");
	char dir[256];
	std::copy_n(fname.begin(), n, dir);
	
	dir[n] = '\0';
	UVP_CTRL_t uvp_ctrl_loc;
	if(initAll(uvp_ctrl_loc, 1, dir, need_xls))
		return -1;

	int res = processFrame(uvp_ctrl_loc.uvp_o1_ctrl, fname.c_str());

	uvp_glob_t          *globals = uvp_ctrl_loc.uvp_o1_ctrl->globals;
	piel_t              *ukils = globals->ukils;
	get_eils(buf_o1_obz_t, buf_o1_obz, ukils);


	buf_m32_t *buf_m32 = uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32;
	for (int i = 0; i < buf_m32->vars.buf_nk_cel; ++i) 
	{
		int n_k = buf_m32->attr[0].n_k;

		M32DataToMsg(buf_m32->vars, n_k, &buf_m32->par_32[0], msgs_data);
	}

	M_33_t *buf_m33 = &buf_o1_obz->M33;
	M33DataToMsg(buf_m33, msgs_data_2);

	UVP_o1_ctrl_fini(&uvp_ctrl_loc.uvp_o1_ctrl);

	return 0;
}

//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************


