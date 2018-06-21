/*
 * СПО-БО, Процедуры печати данных
 * $Revision: 1.36 $
 *
 */

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

/* Формирование строки суточного времени (до 8 символов) в структурированном виде */
void
f_time_C(double T, char *time)
{
    int h, m, sek;

    if (T < 0) T = 0;

	T -= DBL2INT(T / 86400) * 86400;
	h = DBL2INT(T / 3600.0);
	m = DBL2INT((T - h * 3600.0) / 60.0);
	sek = DBL2INT(T - h * 3600.0 - m * 60.0);

	(void) snprintf(time, 9, "%.2d:%.2d:%.2d", h, m, sek);
}

void
Print_Mb(sd_ob_t *SD, Mb_t *Mb, b2sli_t *b2sli)
{
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Mb.txt");
    if (!SD->fout_ctrl.Mb || (f1 = fopen(fname,
            (SD->fout_init.Mb)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Mb) {
        SD->fout_init.Mb = 1;
    }

    fprintf(f1, "\nNk=%d\ttk=%.9e\t\n"
		"Coor_KA\tX=%f\tY=%f\tZ=%f\tNcol_c_upk=%d\tNstr_c_upk=%d\n"
		"Coor_S\tX=%f\tY=%f\tZ=%f\tCoor_M\tX=%f\tY=%f\tZ=%f\n"
		"M:\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\n"
		"Выход: alfa_tzo=%.9e\tbeta_tzo=%.9e\n"
		"alfa_ka=%.9e\tbeta_ka=%.9e\tr_ka=%f\n"
		"r1=%f\tr2=%f\tfi=%f\talfa_b=%.9e\tbeta_b=%.9e\tr_b=%f\tp0=%f\talfa_pb=%.9e\tbeta_pb=%.9e\n"
		"alfa_l=%.9e\tbeta_l=%.9e\tpr_out=%d\tpr_tzo=%d\tpr_gor_bl=%d\n"
		"alfa_upk=%.9e\tbeta_upk=%.9e\n"
		"sh_tzo=%.9e\tdl_tzo=%.9e\n"
#ifdef _PKOOI_O2
		"sh_nav_upk=%.9f\tdl_nav_upk=%.9f\n"
#endif
        "",
		SD->Nk, SD->Tk,
		b2sli->M_SLI_p[0].Coor_KA.X, b2sli->M_SLI_p[0].Coor_KA.Y, b2sli->M_SLI_p[0].Coor_KA.Z,
		Mb->Ncol_c_upk, Mb->Nstr_c_upk,
		b2sli->M_SLI_sm[0].Coor_S.X, b2sli->M_SLI_sm[0].Coor_S.Y, b2sli->M_SLI_sm[0].Coor_S.Z,
		b2sli->M_SLI_sm[0].Coor_M.X, b2sli->M_SLI_sm[0].Coor_M.Y, b2sli->M_SLI_sm[0].Coor_M.Z,
		b2sli->M_SLI_or->par_or[0].M[0], b2sli->M_SLI_or->par_or[0].M[1], b2sli->M_SLI_or->par_or[0].M[2],
		b2sli->M_SLI_or->par_or[0].M[3], b2sli->M_SLI_or->par_or[0].M[4], b2sli->M_SLI_or->par_or[0].M[5],
		b2sli->M_SLI_or->par_or[0].M[6], b2sli->M_SLI_or->par_or[0].M[7], b2sli->M_SLI_or->par_or[0].M[8],
		Mb->alfa_tzo, Mb->beta_tzo,
		Mb->alfa_ka, Mb->beta_ka, Mb->r_ka,
		Mb->r1, Mb->r2, Mb->fi, Mb->alfa_b, Mb->beta_b, Mb->r_b, Mb->p0, Mb->alfa_pb, Mb->beta_pb,
		Mb->alfa_l, Mb->beta_l, Mb->pr_out, Mb->pr_tzo, Mb->pr_gor_bl,
		Mb->alfa_upk, Mb->beta_upk,
                Mb->sli_vih.ftzo * 180 / M_PI, Mb->sli_vih.ltzo * 180 / M_PI
#ifdef _PKOOI_O2
        ,Mb->sh_nav_upk, Mb->dl_nav_upk
#endif
        );

	fclose(f1);
}


void
Print_Mb_new(sd_ob_t *SD, Mb_t *Mb)
{
    FILE *f1;
    char fname[24];
	int i;

    snprintf(fname, 24, "Mb.txt");
    if (!SD->fout_ctrl.Mb || (f1 = fopen(fname,
            (SD->fout_init.Mb)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Mb) {
        SD->fout_init.Mb = 1;
    }

    fprintf(f1, "\nNk=%d\ttk=%.9e\t\n"
		"alfa_tzo=%.9e\tbeta_tzo=%.9e\n"
		"alfa_ka=%.9e\tbeta_ka=%.9e\tr_ka=%f\n"
		"r1=%f\tr2=%f\tfi=%f\talfa_b=%.9e\tbeta_b=%.9e\tr_b=%f\tp0=%f\talfa_pb=%.9e\tbeta_pb=%.9e\n"
		"alfa_l=%.9e\tbeta_l=%.9e\t"
		"pr_out=%d\tpr_tzo=%d\tpr_gor_bl=%d\n"
		"alfa_upk=%.9e\tbeta_upk=%.9e\n"
		"sli_vih : sh_tzo=%.9e\tdl_tzo=%.9e\tshk=%.9e\tdk=%.9e\tshs=%.9e\tds=%.9e\n"
		"psi_Z=%.9e\tpsi_Y=%.9e\n"
#ifdef _PKOOI_O2
		"sh_nav_upk=%.9f\tdl_nav_upk=%.9f\n"
#endif
        "",
		SD->Nk, SD->Tk,

		Mb->alfa_tzo, Mb->beta_tzo,
		Mb->alfa_ka, Mb->beta_ka, Mb->r_ka,
		Mb->r1, Mb->r2, Mb->fi, Mb->alfa_b, Mb->beta_b, Mb->r_b, Mb->p0, Mb->alfa_pb, Mb->beta_pb,
		Mb->alfa_l, Mb->beta_l, Mb->pr_out, Mb->pr_tzo, Mb->pr_gor_bl,
		Mb->alfa_upk, Mb->beta_upk,
		Mb->sli_vih.ftzo * 180 / M_PI, Mb->sli_vih.ltzo * 180 / M_PI,
		Mb->sli_vih.shk, Mb->sli_vih.dk, Mb->sli_vih.shs, Mb->sli_vih.ds,
		Mb->psi_Z, Mb->psi_Y
#ifdef _PKOOI_O2
        ,Mb->sh_nav_upk, Mb->dl_nav_upk
#endif
        );
	for(i=0;i<9;i++)
		fprintf(f1,"ma[%d] = %lf\t",i,Mb->ma[i]);
	fprintf(f1,"\n");
	for(i=0;i<3;i++)
		fprintf(f1,"ek[%d] = %lf\t",i,Mb->ek[i]);
	fprintf(f1,"\n");
#ifdef _PKOOI_O2
	fprintf(f1,"Gr_bl\n");
	for(i=0;i<N_gbl;i++)
		fprintf(f1,"T_gr[%d].sh = %lf\t",i,Mb->Gr_bl.T_gr[i].sh);
	fprintf(f1,"\n");
	for(i=0;i<N_gbl;i++)
		fprintf(f1,"T_gr[%d].dl = %lf\t",i,Mb->Gr_bl.T_gr[i].dl);
	fprintf(f1,"\n");
	for(i=0;i<K_bl;i++)
		fprintf(f1,"T_cn[%d].sh = %lf\t",i,Mb->Gr_bl.T_cn[i].sh);
	fprintf(f1,"\n");
	for(i=0;i<K_bl;i++)
		fprintf(f1,"T_cn[%d].dl = %lf\t",i,Mb->Gr_bl.T_cn[i].dl);
	fprintf(f1,"\n");
	fprintf (f1,"ki = %d\n",Mb->ki);
	fprintf (f1,"Zhd\t");
	for(i=0;i<5;i++)
		fprintf(f1,"%lf\t%lf\n",Mb->Zhd[i][0],Mb->Zhd[i][1]);
#endif

	fclose(f1);
}

void Print_Tnp(Desc_BM_PO_t *BM_data, par_po_t *Par_po, int Tnp[Nf][Kn][Qn])
{
    int i, k, m;
    FILE *f1;

    if (BM_data->NBM > 0)
        return;

    if ((f1 = fopen((BM_data->Tip_inf == SPK_TINF)? "Tnp_s.txt":  "Tnp_u.txt", "w")) == NULL)
    	return;
    fprintf(f1, "Tnp\n");
    for (m = 0; m < Par_po->Nt; m += 2) {
        for (k = 0; k < Kn; k++) {
            fprintf(f1, "m = %d, k = %d\n", m, k);
            for (i = 0; i < Par_po->Qt; i++) {
                fprintf(f1, "%3d ", Tnp[m][k][i]);
                if ((i % 16) == 15) fprintf(f1, "\n");
            }
            fprintf(f1, "\n");
        }
    }
    fclose(f1);
}

void Print_Tlp(int n_k, par_po_t *Par_po, int Tlp[Nf][Qn])
{
    int i,m;
    FILE *f1;

    f1 = fopen("Tlp_t.txt", "w");
  if (f1 != NULL) {
    fprintf(f1, "\n\tn_k=%d \n", n_k);
    for (i = 0; i < Par_po->Qt; i++) {
        fprintf(f1, "%d\t", (i + 1));
        for (m = 0; m < Par_po->Nt; m += 1)
                fprintf(f1, "%4d\t", Tlp[m][i]);
            fprintf(f1, "\n");

 //       fprintf(f1, "\n");

    }
    fclose(f1);
  }
}
void Print_Plp(int n_k, par_po_t *Par_po, int Plp[Nf][Np])
{
    int i,m;
    FILE *f1;

    f1 = fopen("Plp_t.txt", "w");
  if (f1 != NULL) {
    fprintf(f1, "\n\tn_k=%d \n", n_k);
     for (m = 0; m < Par_po->Nt; m ++){
        fprintf(f1, "%d\t", (m + 1));
         for (i = 0; i < Np; i++)
                fprintf(f1, "%4d\t", Plp[m][i]);
            fprintf(f1, "\n");

    }
    fclose(f1);
  }
}

void Print_Pnp_FM(int Pnp[Nf][Np][Kn])
{
    int i, j, k;
    FILE *f1;

    f1 = fopen("Pnp_FM.txt", "w");
  if (f1 != NULL) {
    fprintf(f1, "Pnp_FM\n");
    for (i = 0; i < 5; i++) {
        fprintf(f1, "%d\n", i);
        for (j = 0; j < 10; j++) {
            for (k = 0; k < Kn; k++)
                fprintf(f1, "%3d ", (int)Pnp[i * 2][j][k]);
            fprintf(f1, "\n");
        }
        fprintf(f1, "\n\n");
    }
    fclose(f1);
  }
}

void Print_Pnp_DSP(short P_np[5][10][Kn])
{
    int i, j, k;

    printf("Pnp_DSP\n");
    for (i = 0; i < 5; i++) {
        printf("%d\n", i);
        for (j = 0; j < 10; j++) {
            for (k = 0; k < Kn; k++)
                printf("%3d ", (int)P_np[i][j][k]);
            printf("\n");
        }
        printf("\n\n");
    }
}

#if !defined _MultiCore || defined DBG_SPO_BO
void Read_Tnp()
{
    int i, j, k, n_k;
    int Tnp[Nf][Kn][Qn], T[Qn][Nf][Kn];

    FILE *f1;

    f1 = fopen("Tnp.txt", "r");
    if (f1 != NULL) {
        for (i = 0; i < Qn; ++i) {
            fscanf(f1, "%d", &n_k);
            for (j = 0; j < Nf;++j)
                for (k = 0; k < Kn; k++)
                    fscanf(f1, "%d", &T[i][j][k]);
        }

    }
    fclose(f1);

    for (i = 0; i < Qn; i++)
        for (j = 0; j < Nf; j++)
            for (k = 0; k < Kn; k++)
                Tnp[j][k][i] = T[i][j][k];

    f1 = fopen("Tnp", "wb");
    if (f1 != NULL) {
        fwrite(Tnp, sizeof(Tnp), 1, f1);
        fclose(f1);
    }
}

void Print_X1( sd_t *SD, short *X)
{
    int i, j;
    FILE *f2;

    f2 = fopen("rab.txt", "w");
  if (f2 != NULL) {
    fprintf(f2, "\n\tn_k=%s \n", SD->str_Nk);
    for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++) {
        fprintf(f2, "\n%4d \n", i);
        for (j = 0; j < SD->Pasp_k.Coor_frag.N; j++)
            fprintf(f2, "%03d ", X[i*SD->Pasp_k.Coor_frag.N + j]);
    }
    fclose(f2);
  }
}

void Print_X1_( short *X, int Nx, int Ny, int beg_ny, int Nk)
{
    int i, j;
	char s[48];
    FILE *f2;

    f2 = fopen("rab.txt", "a+");
  if (f2 != NULL) {
    fprintf(f2, "\n\tn_k=%d \n", Nk);
    for (i = 0; i < Ny; i++) {
        fprintf(f2, "\n%4d \n", beg_ny + i);
        for (j = 0; j < Nx; j++)
            fprintf(f2, "%03d ", X[i*Nx + j]);
    }
    fclose(f2);
  }

  if(beg_ny == 0){
  f2 = fopen("rs0014.q10", "rb");
  fread(s, 48, 1, f2);
  fclose(f2);
  f2 = fopen("X000.q10", "wb");
  fwrite(s,sizeof(char),48,f2);
  }
  else
  f2 = fopen("X000.q10", "ab+");

  fwrite(X, sizeof(short) * Nx * Ny, 1 , f2);

    fclose(f2);
}

void
Print_allX(sd_t *SD, short *X)
{
    int i, j;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "allX%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.allX || (f1 = fopen(fname,
            (SD->fout_init.allX)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.allX) {
        SD->fout_init.allX = 1;
    }

    fprintf(f1, "\n\nkadr %s, X %dx%d", SD->str_Nk,
            SD->Pasp_k.Coor_frag.N, SD->Pasp_k.Coor_frag.M);

    for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++) {
        fprintf(f1, "\n%4d \n", i);
        for (j = 0; j < SD->Pasp_k.Coor_frag.N; j++)
            fprintf(f1, "%03d ", X[i*SD->Pasp_k.Coor_frag.M + j]);
    }

    fclose(f1);
}

void Print_can(sd_t *SD, short *X)
{
    int i, j;
    FILE *f2;

    f2 = fopen("can.txt", "w");
  if (f2 != NULL) {
    fprintf(f2, "\n\tn_k=%s \n", SD->str_Nk);
    for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++) {
        fprintf(f2, "\n%4d \n", i);
        for (j = 0; j < SD->Pasp_k.Coor_frag.N; j++)
            fprintf(f2, "%03d ", X[i*SD->Pasp_k.Coor_frag.M + j]);
    }
    fclose(f2);
  }
}

void Print_b_f(sd_t *SD, par_po_t *Par_po, int b_f[][3][11])
{
    int i, j, k;
    FILE *f1;
    f1 = fopen("b_f.txt", "w");
  if (f1 != NULL) {
    fprintf(f1, "\n\tn_k=%s \n", SD->str_Nk);
    for (i = 0; i < Kn; i++) {
        fprintf(f1, "\n\tk=%d", i);
        for (j = 0; j < Par_po->S_uv.U; j++) {
            fprintf(f1, "\ni=%d\t", j);
            for (k = 0; k < Par_po->S_uv.V + 2; k++)
                fprintf(f1, "%d ", b_f[i][j][k]);
        }
    }
    fclose(f1);
  }
}

void Print_Z(sd_t *SD, z_t *Z, int Nz)
{
    int i;
    FILE *f1;

    f1 = fopen("Z.txt", "w");
  if (f1 != NULL) {
    fprintf(f1, "\n\tn_k=%s \n", SD->str_Nk);
    for (i = 0; i < Nz; i++) {
        fprintf(f1, "\n\tk=%d\n", i);
        fprintf(f1, "x=%d\ty=%d\tsx=%d\tsy=%d\n ",
                Z[i].x, Z[i].y, Z[i].sx, Z[i].sy);
    }
    fclose(f1);
  }
}

void
Print_Mtot(Desc_BM_PO_t *BM_data, par_po_t *Par_po, mtot_t *Mtot, int Bz, int Nz)
{
    int i, j;
    FILE *f1;

    f1 = fopen("Mtot.txt", "w");

  if (f1 != NULL) {
    fprintf(f1, "\n\tn_k=%d \n", BM_data->n_k);
    for (i = Bz; i < Bz + Nz; i++) {
        fprintf(f1, "\n\tk=%d\n", i);
        for (j = 0; j < Par_po->Nzd; j++)
            fprintf(f1, "a=%d (0x%X)\tstr=%d\tots=%d\n ",
//(int)Mtot[i][j].a, (int)Mtot[i][j].str, (int)Mtot[i][j].ots);
                    (int)Mtot[i * Par_po->Nzd + j].a, (int)Mtot[i * Par_po->Nzd + j].a,
					(int)Mtot[i* Par_po->Nzd + j].str,
					(int)Mtot[i* Par_po->Nzd + j].ots);
    }
    fclose(f1);
  }
}

void
Save_X1(sd_t *SD, short *X, int Nx, int Ny)
{
    FILE *f2;

    f2 = fopen("X1.txt", "w");
  if (f2 != NULL) {
    fwrite(X, sizeof(short), Nx * Ny, f2);
    /*    fprintf(f2, "\n\tn_k=%s \n", SD->str_Nk);
        for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++) {
            fprintf(f2, "\n%4d \n", i);
            for (j = 0; j < SD->Pasp_k.Coor_frag.N; j++)
                fprintf(f2, "%03d ", X[i*SD->Pasp_k.Coor_frag.N + j]);
        }    */
    fclose(f2);
  }
}

void Print_kontur_M(sd_t * SD, short *X1, short *X, char *s1)
{
    int i, j, j_min, j_max, pr_bl = 0;
    FILE *f2, *f;
    char name[256] = "", s2[] = "/cs0003.q10";
    j_min = 7777;
    j_max = 0;

    strcpy(name, s1);
    strcat(name, s2);

    f = fopen(name, "rb");
  if (f != NULL) {
    fseek(f, 46, 0);
    fread(X1, sizeof(short), SD->Pasp_k.Coor_frag.N*SD->Pasp_k.Coor_frag.M, f);
    fclose(f);
  }

    f2 = fopen("Lesiv_kontur.txt", "w");
  if (f2 != NULL) {
    fprintf(f2, "\n%s\n", s2);
    fprintf(f2, "\nn_k=%s\tLes\ni\tj\n", SD->str_Nk);
    for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++) {

        for (j = 0; j < SD->Pasp_k.Coor_frag.N; j++)
            //        if(X[i*SD->Pasp_k.Coor_frag.N + j]- X1[i*SD->Pasp_k.Coor_frag.N + j]!=0)
            if (X1[i*SD->Pasp_k.Coor_frag.N + j] == 0) {
                j_min = min(j_min, j);
                j_max = max(j_max, j);
                pr_bl = 1;
            } else
                if (pr_bl == 1) {
                    fprintf(f2, "%d\t%d\n%d\t%d\n", i, j_min, i, j_max);
                    j_min = 7777;
                    j_max = 0;
                    pr_bl = 0;
                }
        //            fprintf(f2, "%d\t%d\t%03d\t%03d\n ",
        //            i,j, X[i*SD->Pasp_k.Coor_frag.N + j],X1[i*SD->Pasp_k.Coor_frag.N + j]);
    }
    fclose(f2);
  }
}

void Print_kontur_C(sd_t * SD, short *X1)
{
    int i, j, j_min, j_max, pr_bl = 0;
    FILE *f2;

    j_min = 7777;
    j_max = 0;
    f2 = fopen("C_kontur.txt", "w");
  if (f2 != NULL) {
    fprintf(f2, "\nn_k=%s\tC\ni\tj\n", SD->str_Nk);
    for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++) {

        for (j = 0; j < SD->Pasp_k.Coor_frag.N; j++)
            if (X1[i*SD->Pasp_k.Coor_frag.N + j] == 0) {
                j_min = min(j_min, j);
                j_max = max(j_max, j);
                pr_bl = 1;

            } else if (pr_bl == 1) {
                fprintf(f2, "%d\t%d\n%d\t%d\n", i, j_min, i, j_max);
                j_min = 7777;
                j_max = 0;
                pr_bl = 0;
            }
    }
    fclose(f2);
  }
}

void Print_R1_ml(sd_t *SD, R1_t *R1)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "R1%s.xls", SD->name_ext);
    if (!SD->fout_ctrl.R1 || (f1 = fopen(fname,
            (SD->fout_init.R1)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.R1) {
        SD->fout_init.R1 = 1;
        fprintf(f1, "n_k\ti\tX\tY\tA\tAf\tn");
    }

    for (i = 0; i < R1->n_r; i++) {

        fprintf(f1, "\n%s\t%d\t%d\t%d\t%d\t%f\t%d",
                SD->str_Nk, i, R1->pix[i].x, R1->pix[i].y, R1->pix[i].Af_i, R1->pix[i].Af, R1->pix[i].n);

    }
    fclose(f1);
}

void Print_R1(sd_t *SD, R1_t *R1)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Catalogi%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Catalogi || (f1 = fopen(fname,
            (SD->fout_init.Catalogi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Catalogi) {
        SD->fout_init.Catalogi = 1;
    }

    fprintf(f1, "\nn_k=%s\n--------R1-------", SD->str_Nk);
    for (i = 0; i < R1->n_r; i++)
        fprintf(f1, "\ni=%d\tX=%d\tY=%d\tA=%f\tn=%d",
                i, R1->pix[i].x, R1->pix[i].y, R1->pix[i].Af, R1->pix[i].n);
    fclose(f1);

}

void Print_U10(sd_t *SD, U10_t *U10)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Catalogi%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Catalogi || (f1 = fopen(fname,
            (SD->fout_init.Catalogi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Catalogi) {
        SD->fout_init.Catalogi = 1;
    }

    fprintf(f1, "\n\n--------U10--n_lb=%d--n_k=%s---", U10->n_lb, SD->str_Nk);
    for (i = 0; i < U10->n_lb; i++)
        fprintf(f1, "\ni=[%d]\tnom=%d\tx=%d\ty=%d\tAf=%f\tn=%d\tDx=%d\tDy=%d\tn_pix=%d\tA_pr=%d\tcp=%d"
#ifdef _PKOOI_O2
                "\tp_filt=%d"
#endif
                ,i, U10->Lb[i].nom, U10->Lb[i].x, U10->Lb[i].y, U10->Lb[i].Af, U10->Lb[i].n,
                U10->Lb[i].Dx, U10->Lb[i].Dy, U10->Lb[i].n_pix, U10->Lb[i].A_pr_U,
				U10->Lb[i].pr_celepod.celepod
#ifdef _PKOOI_O2
                ,U10->Lb[i].p_filt
#endif
                );
    fclose(f1);
}

void Print_P_U10(sd_t *SD, P_U10_t *P_U10)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Catalogi%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Catalogi || (f1 = fopen(fname,
            (SD->fout_init.Catalogi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Catalogi) {
        SD->fout_init.Catalogi = 1;
    }

    fprintf(f1, "\n\n----P_U10--N_y=%d\ty_min=%d\ty_max=%d-----",
            P_U10->N_y, P_U10->y_min, P_U10->y_max);
    for (i = 0; i < SD->Pasp_k.Coor_frag.M; i++)
        if (P_U10->par_y[i].n_lby != 0)
            fprintf(f1, "\ni=[%d]\ti_lb0=%d\ti_lb1=%d\tx_min=%d\tx_max=%d\ti_x_min=%d\ti_x_max=%d\tn_lb=%d",
                    i, P_U10->par_y[i].i_lb0, P_U10->par_y[i].i_lb1, P_U10->par_y[i].x_min,
                    P_U10->par_y[i].x_max, P_U10->par_y[i].i_x_min, P_U10->par_y[i].i_x_max,
                    P_U10->par_y[i].n_lby);
    fclose(f1);
}

void Print_CAT_K_obs(sd_t *SD, K_obs_t *K_obs)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Catalogi%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Catalogi || (f1 = fopen(fname,
            (SD->fout_init.Catalogi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Catalogi) {
        SD->fout_init.Catalogi = 1;
    }

    fprintf(f1, "\n--------K_obs--n_obs=%d-----", K_obs->n_obs);
    for (i = 0; i < K_obs->n_obs; i++)
        fprintf(f1, "\ni=[%d]\tx0=%d\tx1=%d\tnom=%d\tApr=%d\ty=%d\ti_pix=%d",
                i, K_obs->par_obs[i].x0, K_obs->par_obs[i].x1, K_obs->par_obs[i].nom,
                K_obs->par_obs[i].Apr, K_obs->par_obs[i].y, K_obs->par_obs[i].i_pix);
    fclose(f1);
}

void Print_CAT_K_str(sd_t *SD, K_str_t *K_str)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Catalogi%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Catalogi || (f1 = fopen(fname,
            (SD->fout_init.Catalogi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Catalogi) {
        SD->fout_init.Catalogi = 1;
    }

    fprintf(f1, "\n\n--------K_str=%d-------", K_str->n_str);
    for (i = 0; i < K_str->n_str; i++)
        fprintf(f1, "\ni=[%d]\ty_otm=%d\ti_obs_0=%d\ti_obs_1=%d\tx_min=%d\tx_max=%d\t",
                i, K_str->par_str[i].y_otm, K_str->par_str[i].i_obs_0,
                K_str->par_str[i].i_obs_1, K_str->par_str[i].x_min, K_str->par_str[i].x_max);
    fclose(f1);
}

void Print_CAT_K_otm(sd_t *SD, K_otm_t *K_otm)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Catalogi%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Catalogi || (f1 = fopen(fname,
            (SD->fout_init.Catalogi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Catalogi) {
        SD->fout_init.Catalogi = 1;
    }

    fprintf(f1, "\n\n--------K_otm=%d-------", K_otm->n_otm);
    for (i = 0; i < K_otm->n_otm; i++)
        fprintf(f1, "\ni=[%d]\ti_otm_0=%d\ti_otm_1=%d\tnom_otm=%d",
                i, K_otm->par_otm[i].i_otm_0, K_otm->par_otm[i].i_otm_1,
                K_otm->par_otm[i].nom_otm);
    fclose(f1);
}

void Print_CAT_B(sd_ob_t *SD_ob, sd_t *SD, Cat_B_t *CAT_B, Cat_B_pix_t *CAT_B_pix)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Cat_B%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Cat_B_txt || (f1 = fopen(fname,
            (SD->fout_init.Cat_B_txt)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Cat_B_txt) {
        SD->fout_init.Cat_B_txt = 1;
    }

    for (i = 0; i < CAT_B_pix->N_b; i++) {
        if (CAT_B_pix->par_b[i].p_soob != 0) {
            fprintf(f1, "\n\n--------CAT_B_pix-------\n\t\tN_b=%d", CAT_B_pix->N_b);
            fprintf(f1, "\nNk=%s\nTk=%20.15e\nnom_b=%d\nt_obn=%20.15e\nt_sopr=%f"
                    "\nt[0]=%f\nt[1]=%f\nt[2]=%f\nx0=%d\ny0=%d"
                    "\nx_pt=%d\ny_pt=%d"
                    "\na0=%20.15e\na1=%20.15e\na2=%20.15e\nb0=%20.15e\nb1=%e\nb2=%20.15e"
                    "\nnom_stp=%d\nnom_cam=%d\np_soob=%d\np_d=%d", SD->str_Nk, SD_ob->Tk, CAT_B_pix->par_b[i].nom_b,
                    CAT_B_pix->par_b[i].t_obn, CAT_B_pix->par_b[i].t_sopr,
                    CAT_B_pix->par_b[i].t[0], CAT_B_pix->par_b[i].t[1], CAT_B_pix->par_b[i].t[2],
                    CAT_B_pix->par_b[i].x0, CAT_B_pix->par_b[i].y0,
                    CAT_B_pix->par_b[i].x_pt, CAT_B_pix->par_b[i].y_pt,
                    CAT_B_pix->par_b[i].a0, CAT_B_pix->par_b[i].a1, CAT_B_pix->par_b[i].a2,
                    CAT_B_pix->par_b[i].b0, CAT_B_pix->par_b[i].b1, CAT_B_pix->par_b[i].b2,
                    CAT_B_pix->par_b[i].nom_stp,
                    CAT_B_pix->par_b[i].p_cam, CAT_B_pix->par_b[i].p_soob,
                    CAT_B_pix->par_b[i].p_d);

            fprintf(f1, "\n\n--------CAT_B-------\n\t\tN_b=%d", CAT_B->N_b);
            fprintf(f1, "\nnom_b=%d\nt_obn=%e\nt_sopr=%f\n"
                    "t[0]=%f\nt[1]=%f\nt[2]=%f"
                    "\nalfa0=%20.15e\nbeta0=%20.15e\nalfa_pt=%20.15e\nbeta_pt=%20.15e"
                    "\na0=%e\na1=%e\na2=%e\nb0=%e\nb1=%e\nb2=%e"
                    "\nnom_stp=%d\nnom_cam=%d\np_soob=%d\np_d=%d",
                    CAT_B->par_b[i].nom_b,
                    CAT_B->par_b[i].t_obn, CAT_B->par_b[i].t_sopr,
                    CAT_B->par_b[i].t[0], CAT_B->par_b[i].t[1], CAT_B->par_b[i].t[2],
                    CAT_B->par_b[i].alfa0, CAT_B->par_b[i].beta0,
                    CAT_B->par_b[i].alfa_pt, CAT_B->par_b[i].beta_pt,

                    CAT_B->par_b[i].a01, CAT_B->par_b[i].a11, CAT_B->par_b[i].a21,
                    CAT_B->par_b[i].b01, CAT_B->par_b[i].b11, CAT_B->par_b[i].b21,

                    CAT_B->par_b[i].nom_stp,
                    CAT_B->par_b[i].p_cam, CAT_B->par_b[i].p_soob,
                    CAT_B->par_b[i].p_d);
        }
    }
    fclose(f1);
}

void Print_CAT_B_ml(sd_ob_t *SD_ob, sd_t *SD, Cat_B_t *CAT_B, Cat_B_pix_t *CAT_B_pix)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Cat_B%s.xls", SD->name_ext);
    if (!SD->fout_ctrl.Cat_B || (f1 = fopen(fname,
            (SD->fout_init.Cat_B)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Cat_B) {
        SD->fout_init.Cat_B = 1;
        fprintf(f1, "Nk\tnom_b\tt_obn\tt_sopr"
                "\tt[0]\tt[1]\tt[2]"
                "\talfa0\tbeta0\talfa_pt\tbeta_pt"
                "\tx0\ty0\tx_pt\ty_pt"
                "\ta01\ta11\ta21\tb01\tb11\tb21"
                "\ta02\ta12\ta22\tb02\tb12\tb22"
                "\tnom_stp\tnom_cam\tp_soob\tp_d"
                "\tT\tV\tR\tLr\tW1\tnev\tpbl\tnbu\tNnc\tcnt_napr_x\tcnt_napr_y"
				"\tp_par\tnom_c");
    }

    for (i = 0; i < CAT_B->N_b; i++) {
//        if (CAT_B->par_b[i].p_soob != 0) {
            fprintf(f1, "\n%d\t%d\t%.2f\t%.2f"
                    "\t%.2f\t%.2f\t%.2f"
                    "\t%.6f\t%.6f\t%.6f\t%.6f"
                    "\t%d\t%d\t%d\t%d"
                    "\t%.6f\t%.6f\t%.9f\t%.6f\t%.6f\t%.9f"
                    "\t%.6f\t%.6f\t%.9f\t%.6f\t%.6f\t%.9f"
                    "\t%d\t%d\t%d\t%d"
                    "\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%d\t%d\t%d\t%d\t%d"
					"\t%d\t%d",
                    SD_ob->Nk,
                    CAT_B->par_b[i].nom_b,
                    CAT_B->par_b[i].t_obn, CAT_B->par_b[i].t_sopr,
                    CAT_B->par_b[i].t[0], CAT_B->par_b[i].t[1], CAT_B->par_b[i].t[2],
                    CAT_B->par_b[i].alfa0, CAT_B->par_b[i].beta0,
                    CAT_B->par_b[i].alfa_pt, CAT_B->par_b[i].beta_pt,

                    CAT_B_pix->par_b[i].x0, CAT_B_pix->par_b[i].y0,
                    CAT_B_pix->par_b[i].x_pt, CAT_B_pix->par_b[i].y_pt,

                    CAT_B->par_b[i].a01, CAT_B->par_b[i].a11, CAT_B->par_b[i].a21,
                    CAT_B->par_b[i].b01, CAT_B->par_b[i].b11, CAT_B->par_b[i].b21,
                    CAT_B->par_b[i].a02, CAT_B->par_b[i].a12, CAT_B->par_b[i].a22,
                    CAT_B->par_b[i].b02, CAT_B->par_b[i].b12, CAT_B->par_b[i].b22,

                    CAT_B->par_b[i].nom_stp,
                    CAT_B->par_b[i].p_cam, CAT_B->par_b[i].p_soob,
                    CAT_B->par_b[i].p_d,
                    CAT_B_pix->par_b[i].T,
                    CAT_B_pix->par_b[i].V,
                    CAT_B_pix->par_b[i].R,
                    CAT_B_pix->par_b[i].Lr,
                    CAT_B_pix->par_b[i].W_1st,
                    CAT_B_pix->par_b[i].nev,
                    CAT_B_pix->par_b[i].pr_pbl,
                    CAT_B_pix->par_b[i].num_nbu,
                    CAT_B_pix->par_b[i].num_nc_1st,
                    CAT_B_pix->par_b[i].cnt_napr_x,
                    CAT_B_pix->par_b[i].cnt_napr_y,
					CAT_B_pix->par_b[i].p_par, CAT_B_pix->par_b[i].nom_c
                    );
//        }
    }
    fclose(f1);
}
void Print_CAT_B_ml_ob(sd_ob_t *SD, Cat_B_t *CAT_B)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Cat_B%s.xls", "_ob");
    if (!SD->fout_ctrl.Cat_B_ob || (f1 = fopen(fname,
            (SD->fout_init.Cat_B_ob)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Cat_B_ob) {
        SD->fout_init.Cat_B_ob = 1;
        fprintf(f1, "Nk\tnom_b\tt_obn\tt_sopr"
                "\tt[0]\tt[1]\tt[2]"
                "\talfa0\tbeta0\talfa_pt\tbeta_pt"
                "\tx0\ty0"
				"\tnom_stp\tnom_cam\tnom_cam1\tp_soob\tp_d"
                "\ta01\ta11\ta21\tb01\tb11\tb21"
                "\ta02\ta12\ta22\tb02\tb12\tb22"
#ifdef _TEST_TIME
				"\tt0_sev_s\tt0_sis_s\tt0_sev_u\tt0_sis_u\tt_pred_s\tt_itog_s\tt_pred_u\tt_itog_u\tt_pred_o\tt_itog_o"
#endif
				);
    }
	
    for (i = 0; i < CAT_B->N_b; i++) {
            fprintf(f1, "\n%d\t%d\t%.2f\t%.2f"
                    "\t%.2f\t%.2f\t%.2f"
                    "\t%.6f\t%.6f\t%.6f\t%.6f"
                    "\t%d\t%d"
					"\t%d\t%d\t%d\t%d\t%d"
                    "\t%.6f\t%.6f\t%.9f\t%.6f\t%.6f\t%.9f"
                    "\t%.6f\t%.6f\t%.9f\t%.6f\t%.6f\t%.9f"
#ifdef _TEST_TIME
					"\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f"
#endif					
					,
                    SD->Nk,
                    CAT_B->par_b[i].nom_b,
                    CAT_B->par_b[i].t_obn, CAT_B->par_b[i].t_sopr,
                    CAT_B->par_b[i].t[0], CAT_B->par_b[i].t[1], CAT_B->par_b[i].t[2],
                    CAT_B->par_b[i].alfa0, CAT_B->par_b[i].beta0,
                    CAT_B->par_b[i].alfa_pt, CAT_B->par_b[i].beta_pt,

                    CAT_B->par_b[i].x0, CAT_B->par_b[i].y0,
                    CAT_B->par_b[i].nom_stp,
                    CAT_B->par_b[i].p_cam, CAT_B->par_b[i].p_cam1, CAT_B->par_b[i].p_soob,
                    CAT_B->par_b[i].p_d,
                    CAT_B->par_b[i].a01, CAT_B->par_b[i].a11, CAT_B->par_b[i].a21,
                    CAT_B->par_b[i].b01, CAT_B->par_b[i].b11, CAT_B->par_b[i].b21,
                    CAT_B->par_b[i].a02, CAT_B->par_b[i].a12, CAT_B->par_b[i].a22,
                    CAT_B->par_b[i].b02, CAT_B->par_b[i].b12, CAT_B->par_b[i].b22
#ifdef _TEST_TIME
					,CAT_B->par_b[i].time_tr_sev.t0_sev_s, CAT_B->par_b[i].time_tr_sev.t0_sis_s,
					CAT_B->par_b[i].time_tr_sev.t0_sev_u, CAT_B->par_b[i].time_tr_sev.t0_sis_u,
					CAT_B->par_b[i].time_tr_sev.t_pred_s, CAT_B->par_b[i].time_tr_sev.t_itog_s,
					CAT_B->par_b[i].time_tr_sev.t_pred_u, CAT_B->par_b[i].time_tr_sev.t_itog_u,
					CAT_B->par_b[i].time_tr_sev.t_pred_o, CAT_B->par_b[i].time_tr_sev.t_itog_o
#endif
                    );
    }
    fclose(f1);
}
/* Если не 0 - номер траектории для сокращения печати */
#define PRINT_CAT_TR_NUM 0

void Print_CAT_tr_ml(sd_ob_t *SD_ob, sd_t *SD, Cat_tr_t *CAT_tr, int beg_ind)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Cat_tr%s.xls", SD->name_ext);
    if (!SD->fout_ctrl.Cat_tr || (f1 = fopen(fname,
            (SD->fout_init.Cat_tr)? "a+": "w")) == NULL)
        return;

  if (!SD->fout_init.Cat_tr) {
    SD->fout_init.Cat_tr = 1;
    fprintf(f1, "Nk\tTk\tnom_tr\ttk0\tt0\tt_pt\tts_pred\tt_pr\tt_sopr"
            "\tx0\ty0\tx_pt\ty_pt\tx_pred\ty_pred\tx_pr\ty_pr\t"
            "A_pt\tA_pr\tA_prw[0]\tA1_max\tA2\tA_prw[1]\tA3\tA_prw[2]\tAf\tN_can\t"
            "a0\ta1\tb0\tb1\tc0\tc1\ta0_pred\ta1_pred\tb0_pred\tb1_pred\t"
            "dx\tdy\tN\tNst\tNpr[0]\tNpr[1]\tNpr[2]\tiProp\t"
            "W[0]\tWmax[0]\tW[1]\tWmax[1]\tW[2]\tWmax[2]\t"
            "SW23max\tP\tpbl\tnbu\t"
            "k_end[0]\tk_start[0]\tk_end[1]\tk_start[1]\tk_end[2]\tkend\t"
            "x_end[0]\ty_end[0]\tx_start[0]\ty_start[0]\t"
            "x_end[1]\ty_end[1]\tx_start[1]\ty_start[1]\t"
            "x_end[2]\ty_end[2]\txend\tyend\t"
            "t_end[0]\tt_end[1]\tt_end[2]\ttend\t"
            "a0_end[0]\ta1_end[0]\tb0_end[0]\tb1_end[0]\t"
            "a0_end[1]\ta1_end[1]\tb0_end[1]\tb1_end[1]\t"
            "a0_end[2]\ta1_end[2]\tb0_end[2]\tb1_end[2]\t"
            "a0end\ta1end\tb0end\tb1end\t"
            "L1\tL2\tL3\t"
            "S1\tS2\tS3\tV\tR\tT\tLr\tnev\tW4\tW4max\tt1max\tK1max\tP_okr\tSdelta_ti\tSdelta_tj\tm\tn"
            "\tcnt_napr_x\tcnt_napr_y\tN_M\ttfon"
            "\tDx\tDy\tn_pix\tJVpod\tNNC0\tp_def1\tp_def2\n");
  }

    for (i = beg_ind; i < CAT_tr->N_tr; i++) {
        if (PRINT_CAT_TR_NUM && PRINT_CAT_TR_NUM != CAT_tr->par_tr[i].nom_tr) continue;

        fprintf(f1, "%s\t%.9e\t%d\t%.9e\t%.9e\t%.9e\t%.9e\t%.9e\t%.9e\t"
                "%d\t%d\t%d\t%d\t%d\t%d\t"
                "%.9e\t%.9e\t"
                "%.9e\t%.9e\t%.9e\t"                  /*A*/
                "%.9e\t%.9e\t%.9e\t"
                "%.9e\t%.9e\t%.9e\t"
                "%d\t"
                "%.9e\t%.9e\t%.9e\t%e\t%.9e\t%.9e\t"   /*a0-c1*/
                "%.9e\t%.9e\t%.9e\t%.9e\t"

                "%d\t%d\t%d\t%d\t"
                "%d\t%d\t%d\t%d\t"
                "%f\t%f\t%f\t"        /*W*/
                "%f\t%f\t%f\t%f\t"
                "%d\t%d\t%d\t"        /*P, pr_pbl, num_nbu */
                "%d\t%d\t%d\t%d\t%d\t%d\t"
                "%d\t%d\t%d\t"   /*end-start*/
                "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t"
                "%.9e\t%.9e\t%.9e\t%.9e\t"   /*t end-start*/
                "%.9e\t%.9e\t%.9e\t%.9e\t"   /*a0-b0 end-start*/
                "%.9e\t%.9e\t%.9e\t%.9e\t"
                "%.9e\t%.9e\t%.9e\t%.9e\t"
                "%.9e\t%.9e\t%.9e\t%.9e\t"

                "%.9e\t%.9e\t%.9e\t"            /*L*/
                "%.9e\t%.9e\t%.9e\t"
                "%.9e\t%.9e\t%.9e\t%.9e\t"   /*R,T,V,Lr*/
                "%.9e\t%.9e\t%.9e\t%.9e\t%d\t"        /*nev,W4,W4max,t1max,K1max*/
                "_%s\t"
                "%f\t%f\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",  /*S*/
                SD->str_Nk, SD_ob->Tk, CAT_tr->par_tr[i].nom_tr,
                CAT_tr->par_tr[i].tk0,
                CAT_tr->par_tr[i].t0, CAT_tr->par_tr[i].t_pt, CAT_tr->par_tr[i].ts_pred,
                CAT_tr->par_tr[i].t_pr, CAT_tr->par_tr[i].t_sopr,

                CAT_tr->par_tr[i].x0, CAT_tr->par_tr[i].y0, CAT_tr->par_tr[i].x_pt,
                CAT_tr->par_tr[i].y_pt, CAT_tr->par_tr[i].x_pred, CAT_tr->par_tr[i].y_pred,
                CAT_tr->par_tr[i].x_pr, CAT_tr->par_tr[i].y_pr,
                CAT_tr->par_tr[i].A_pt, CAT_tr->par_tr[i].A_pr,
                CAT_tr->par_tr[i].A_prw[0], CAT_tr->par_tr[i].A1_max, CAT_tr->par_tr[i].A2,
                CAT_tr->par_tr[i].A_prw[1], CAT_tr->par_tr[i].A3, CAT_tr->par_tr[i].A_prw[2],
                CAT_tr->par_tr[i].Af,
                CAT_tr->par_tr[i].N_can,

                CAT_tr->par_tr[i].a0, CAT_tr->par_tr[i].a1, CAT_tr->par_tr[i].b0,
                CAT_tr->par_tr[i].b1, CAT_tr->par_tr[i].c0, CAT_tr->par_tr[i].c1,
                CAT_tr->par_tr[i].a0_pred, CAT_tr->par_tr[i].a1_pred,
                CAT_tr->par_tr[i].b0_pred, CAT_tr->par_tr[i].b1_pred,

                CAT_tr->par_tr[i].dx, CAT_tr->par_tr[i].dy,
                CAT_tr->par_tr[i].N, CAT_tr->par_tr[i].Nst,
                CAT_tr->par_tr[i].Npr[0], CAT_tr->par_tr[i].Npr[1], CAT_tr->par_tr[i].Npr[2],
                CAT_tr->par_tr[i].iProp,

                CAT_tr->par_tr[i].W[0], CAT_tr->par_tr[i].Wmax[0],
                CAT_tr->par_tr[i].W[1], CAT_tr->par_tr[i].Wmax[1],
                CAT_tr->par_tr[i].W[2], CAT_tr->par_tr[i].Wmax[2],

                CAT_tr->par_tr[i].SW23max,
                CAT_tr->par_tr[i].P,
                CAT_tr->par_tr[i].pr_pbl, CAT_tr->par_tr[i].num_nbu,
                CAT_tr->par_tr[i].k_end[0], CAT_tr->par_tr[i].k_start[0],
                CAT_tr->par_tr[i].k_end[1], CAT_tr->par_tr[i].k_start[1],
                CAT_tr->par_tr[i].k_end[2], CAT_tr->par_tr[i].kend,
                CAT_tr->par_tr[i].x_end[0], CAT_tr->par_tr[i].y_end[0],
                CAT_tr->par_tr[i].x_start[0], CAT_tr->par_tr[i].y_start[0],
                CAT_tr->par_tr[i].x_end[1], CAT_tr->par_tr[i].y_end[1],
                CAT_tr->par_tr[i].x_start[1], CAT_tr->par_tr[i].y_start[1],
                CAT_tr->par_tr[i].x_end[2], CAT_tr->par_tr[i].y_end[2],
                CAT_tr->par_tr[i].xend, CAT_tr->par_tr[i].yend,
                CAT_tr->par_tr[i].t_end[0], CAT_tr->par_tr[i].t_end[1], CAT_tr->par_tr[i].t_end[2],
                CAT_tr->par_tr[i].tend,
                CAT_tr->par_tr[i].a0_end[0], CAT_tr->par_tr[i].a1_end[0],
                CAT_tr->par_tr[i].b0_end[0], CAT_tr->par_tr[i].b1_end[0],
                CAT_tr->par_tr[i].a0_end[1], CAT_tr->par_tr[i].a1_end[1],
                CAT_tr->par_tr[i].b0_end[1], CAT_tr->par_tr[i].b1_end[1],
                CAT_tr->par_tr[i].a0_end[2], CAT_tr->par_tr[i].a1_end[2],
                CAT_tr->par_tr[i].b0_end[2], CAT_tr->par_tr[i].b1_end[2],
                CAT_tr->par_tr[i].a0end, CAT_tr->par_tr[i].a1end,
                CAT_tr->par_tr[i].b0end, CAT_tr->par_tr[i].b1end,
                CAT_tr->par_tr[i].L[0], CAT_tr->par_tr[i].L[1], CAT_tr->par_tr[i].L[2],
                CAT_tr->par_tr[i].S1, CAT_tr->par_tr[i].S2, CAT_tr->par_tr[i].S3,
                CAT_tr->par_tr[i].V, CAT_tr->par_tr[i].R, CAT_tr->par_tr[i].T, CAT_tr->par_tr[i].Lr,
                CAT_tr->par_tr[i].nev,
                CAT_tr->par_tr[i].W4, CAT_tr->par_tr[i].Wmax4,
                CAT_tr->par_tr[i].t1max, CAT_tr->par_tr[i].K1max,
                CAT_tr->par_tr[i].Sms,
                CAT_tr->par_tr[i].Sdelta_ti, CAT_tr->par_tr[i].Sdelta_tj,
                CAT_tr->par_tr[i].m, CAT_tr->par_tr[i].n,
                CAT_tr->par_tr[i].cnt_napr_x,
                CAT_tr->par_tr[i].cnt_napr_y,
                CAT_tr->par_tr[i].N_M,
                CAT_tr->par_tr[i].tfon,
                CAT_tr->par_tr[i].Dx,
                CAT_tr->par_tr[i].Dy,
                CAT_tr->par_tr[i].n_pix,
				CAT_tr->par_tr[i].flagJVpod,
 				CAT_tr->par_tr[i].num_ne_celepod[0],
				CAT_tr->par_tr[i].p_def1,
				CAT_tr->par_tr[i].p_def2
				);

#ifdef _MultiCore
                SAVE_DBL4DBG(SD->Nk);
                SAVE_DBL4DBG(SD->Tk);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].nom_tr);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].tk0);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].t0);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].t_pt);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].ts_pred);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].t_pr);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].t_sopr);

                SAVE_DBL4DBG(CAT_tr->par_tr[i].x0);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y0);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_pt);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_pt);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_pred);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_pred);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_pr);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_pr);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A_pt);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A_pr);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A_prw[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A1_max);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A2);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A_prw[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A3);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].A_prw[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Af);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].N_can);

                SAVE_DBL4DBG(CAT_tr->par_tr[i].a0);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a1);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b0);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b1);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].c0);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].c1);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a0_pred);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a1_pred);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b0_pred);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b1_pred);

                SAVE_DBL4DBG(CAT_tr->par_tr[i].dx);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].dy);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].N);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Nst);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Npr[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Npr[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Npr[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].iProp);

                SAVE_DBL4DBG(CAT_tr->par_tr[i].W[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Wmax[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].W[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Wmax[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].W[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Wmax[2]);

                SAVE_DBL4DBG(CAT_tr->par_tr[i].SW12max);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].SW23max);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].P);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].k_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].k_start[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].k_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].k_start[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].k_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].kend);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_start[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_start[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_start[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_start[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].x_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].y_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].xend);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].yend);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].t_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].t_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].t_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].tend);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a0_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a1_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b0_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b1_end[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a0_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a1_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b0_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b1_end[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a0_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a1_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b0_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b1_end[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a0end);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].a1end);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b0end);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].b1end);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].L[0]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].L[1]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].L[2]);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].S1);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].S2);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].S3);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].V);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].R);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].T);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Lr);

                SAVE_DBL4DBG(CAT_tr->par_tr[i].Sdelta_ti);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Sdelta_tj);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].m);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].n);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].cnt_napr_x);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].cnt_napr_y);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].N_M);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].tfon);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Dx);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].Dy);
                SAVE_DBL4DBG(CAT_tr->par_tr[i].n_pix);
#endif
        if (PRINT_CAT_TR_NUM && PRINT_CAT_TR_NUM == CAT_tr->par_tr[i].nom_tr) {
            fprintf(f1, "\n");
            break;
        }
    }

    fclose(f1);
}

void Print_CAT_tr_short(sd_t *SD, Cat_tr_t *CAT_tr, int beg_ind)
{
    int i;
    FILE *f1 = NULL;
    char fname[24];

    snprintf(fname, 24, "Cat_tr_short%s.xls", SD->name_ext);
    if (!SD->fout_ctrl.Cat_tr_short || (f1 = fopen(fname,
            (SD->fout_init.Cat_tr_short)? "a+": "w")) == NULL)
        return;
    if (!SD->fout_init.Cat_tr_short) {
        SD->fout_init.Cat_tr_short = 1;
        fprintf(f1, "Nk\tnom_tr"
            "\tx_pt\ty_pt\tx_pr\ty_pr"
            "\tA_pt\tA_pr\tAf\tN_can"
            "\tN_M\tP\tNM2\tpbl\tnbu\tP_okr"
            "\tW[0]\tW[1]\tW[2]\tW[3]\tA_prw[3]\tA1max"
            "\tSW23max\tNdef\tNdef_pdr\tNdef_max\n");
    }
    for (i = beg_ind; i < CAT_tr->N_tr; i++) {
        if (PRINT_CAT_TR_NUM && PRINT_CAT_TR_NUM != CAT_tr->par_tr[i].nom_tr)
            continue;

        fprintf(f1,
            "%s\t%d\t"      /* Nk, nom_tr */
            "%d\t%d\t"      /* x_pt, y_pt*/
            "%.1f\t%.1f\t"  /* x_pr, y_pr */
            "%.1f\t%.1f\t"  /* A_pt, A_pr */
            "%.2f\t%d\t"    /* Af, N_can*/
            "%d\t%d\t%d\t%d\t%d\t"  /* N_M, P, pr_pbl, num_nbu */
            "_%s\t"         /* Sms(P_okr) */
            "%.1f\t%.1f\t%.1f\t" /* W[0, 1, 2] */
            "%.1f\t%.1f\t%.1f\t" /*W[3]  A_prw[3]*/
            "%.1f\t%d\t"    /* SW23max, Ndef */
            "%d\t%d\n",     /* Ndef_pdr, Ndef_pdr_max */

            SD->str_Nk, CAT_tr->par_tr[i].nom_tr,
            CAT_tr->par_tr[i].x_pt, CAT_tr->par_tr[i].y_pt,
            CAT_tr->par_tr[i].x_pr, CAT_tr->par_tr[i].y_pr,
            CAT_tr->par_tr[i].A_pt, CAT_tr->par_tr[i].A_pr,
            CAT_tr->par_tr[i].Af, CAT_tr->par_tr[i].N_can,
            CAT_tr->par_tr[i].N_M, CAT_tr->par_tr[i].P, CAT_tr->par_tr[i].cnt_NM2,
            CAT_tr->par_tr[i].pr_pbl, CAT_tr->par_tr[i].num_nbu,
            CAT_tr->par_tr[i].Sms,
            CAT_tr->par_tr[i].W[0], CAT_tr->par_tr[i].W[1],
            CAT_tr->par_tr[i].W[2],CAT_tr->par_tr[i].W[3],
#ifdef _PKOOI_O2
            CAT_tr->par_tr[i].A_prw[3],
#else
            0.0,
#endif
            CAT_tr->par_tr[i].A1_max,
            CAT_tr->par_tr[i].SW23max,
            CAT_tr->par_tr[i].Ndef[0] + CAT_tr->par_tr[i].Ndef[1] + CAT_tr->par_tr[i].Ndef[2],
            CAT_tr->par_tr[i].Ndef_pdr, CAT_tr->par_tr[i].Ndef_pdr_max);
/*
            if (CAT_tr->par_tr[i].k_end[0])
                fprintf(f1, "\nAf_c1 %.7f n/Af:", CAT_tr->par_tr[i].Af_c1);
            for (j = 0; j < CAT_tr->par_tr[i].k_end[0]; j++)
                fprintf(f1, " %d/%.1f",
                    CAT_tr->par_tr[i].N_can_1st[j], CAT_tr->par_tr[i].Af_1st[j]);
*/
        if (PRINT_CAT_TR_NUM && PRINT_CAT_TR_NUM == CAT_tr->par_tr[i].nom_tr) {
            fprintf(f1, "\n");
            break;
        }
    }
    fclose(f1);
}

void Print_CAT_tr_KJV(sd_t *SD,  KJV_t *KJV)
{
    int i, j;
    FILE *f1 = NULL;


    if (!SD->fout_ctrl.KJV || (f1 = fopen("Cat_tr_KJV.txt",
            (SD->fout_init.KJV)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.KJV)
        SD->fout_init.KJV = 1;

    for (i = 0; i < KJV->Ntr; i++) {
         fprintf(f1,
            "\nNk = %s\tnom_tr = %d\nNotm = %d\n"
			"t0 = %.1lf\nRka = %.1f\nPrU = %d\n"
			"C_Alpha = %f\nC_Beta = %f\n"
            "p_sb = %d\tp_blag = %d\n",
             SD->str_Nk, KJV->par_tr[i].nom_tr, KJV->par_tr[i].Notm,
			KJV->par_tr[i].t0, KJV->par_tr[i].Rka, KJV->par_tr[i].PrU,
			KJV->par_tr[i].C_Alpha, KJV->par_tr[i].C_Beta,
			KJV->par_tr[i].p_sb, KJV->par_tr[i].p_blag);

		for (j = 0; j < KJV->par_tr[i].Notm; j++) {
			fprintf(f1,
            "t = %.1f\tR = %.1f\t"
            "A = %d\tda = %d\tdb = %d\t"
            "x = %d\ty = %d\n",
            KJV->par_tr[i].par_otm[j].t, KJV->par_tr[i].par_otm[j].R,
            KJV->par_tr[i].par_otm[j].A, KJV->par_tr[i].par_otm[j].da, KJV->par_tr[i].par_otm[j].db,
            KJV->par_tr[i].par_otm[j].x, KJV->par_tr[i].par_otm[j].y);
		}
    }
    fclose(f1);

}

void
Print_BAO_V(sd_ob_t *SD, buf_bao_v_t *BUF_BAO_V)
{
    int i;
    FILE *f1 = NULL;

    if (!SD->fout_ctrl.BAO_V || (f1 = fopen("BUF_BAO_V.txt",
            (SD->fout_init.BAO_V)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.BAO_V)
        SD->fout_init.BAO_V = 1;

	if (BUF_BAO_V->Nsis_b) {
		fprintf(f1, "N_k %s\tNsis_b %d\n", SD->str_Nk, BUF_BAO_V->Nsis_b);
		fprintf(f1, "tsis_s\tc1\tXX\tYY\tPrU\talfa_jv\tbeta_jv\n");
		for (i=0;i<BUF_BAO_V->Nsis_b;i++)
		{
			fprintf(f1, "%f\t%d\t%d\t%d\t%d\t%f\t%f\n",
					BUF_BAO_V->par_buf_v[i].tsis_s,BUF_BAO_V->par_buf_v[i].cl,BUF_BAO_V->par_buf_v[i].XX,
					BUF_BAO_V->par_buf_v[i].YY,BUF_BAO_V->par_buf_v[i].PrU,
					BUF_BAO_V->par_buf_v[i].par_33.alfa,
					BUF_BAO_V->par_buf_v[i].par_33.beta);
		}
	}
    fclose(f1);
}

void
Print_KJV(sd_ob_t *SD, KJV_t *BUF_KJV)
{
    int i, j;
    FILE *f1 = NULL;

    if (!SD->fout_ctrl.BUF_KJV || (f1 = fopen("BUF_KJV.txt",
            (SD->fout_init.BUF_KJV)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.BUF_KJV)
        SD->fout_init.BUF_KJV = 1;

	if (BUF_KJV->Ntr) {
		fprintf(f1, "Nk %s\tNtr %d\n", SD->str_Nk, BUF_KJV->Ntr);
#ifndef _TEST_TIME						
		fprintf(f1, "\titr\tNotm\tt0\tPrU\tC_Alpha\tC_Beta\n");
#else
		fprintf(f1, "\titr\tNotm\tt0\tPrU\tC_Alpha\tC_Beta\tt0_jv\ttk_jv\n");
#endif
		for(i=0;i<BUF_KJV->Ntr;i++)
		{
			fprintf(f1, "%d\t%f\t%d\t%f\t%f\t%f\t%f\n",
						i, BUF_KJV->par_tr[i].Notm,BUF_KJV->par_tr[i].t0,BUF_KJV->par_tr[i].PrU,
						BUF_KJV->par_tr[i].C_Alpha,BUF_KJV->par_tr[i].C_Beta
#ifdef _TEST_TIME						
						,BUF_KJV->par_tr[i].t0_jv, BUF_KJV->par_tr[i].tk_jv
#endif						
						);
			fprintf(f1, "\tind\tR\tA\t%x\t%y\n");
			for(j=0;j<BUF_KJV->par_tr[i].Notm;j++)
			{
				fprintf(f1, "\t%d\t%d\t%d\t%d\n",
					j, BUF_KJV->par_tr[i].par_otm[j].R, BUF_KJV->par_tr[i].par_otm[j].A, BUF_KJV->par_tr[i].par_otm[j].x, BUF_KJV->par_tr[i].par_otm[j].y);
			}
		}
	}
    fclose(f1);
}

void Print_BUF_JV(sd_ob_t *SD, BUF_JV_t *BUF_JV)
{
    int i;
    FILE *f1 = NULL;

    if (!SD->fout_ctrl.BUF_JV || (f1 = fopen("BUF_JV.txt",
            (SD->fout_init.BUF_JV)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.BUF_JV)
        SD->fout_init.BUF_JV = 1;


	if(BUF_JV->Njv)
		fprintf(f1,"\nNk = %s\tNjv = %d\n", SD->str_Nk, BUF_JV->Njv);
	for (i = 0; i < BUF_JV->Njv; i++) {
         fprintf(f1,
            "nom_tr = %d\talfa_jv = %f\t"
			"beta_jv = %f\tH = %f\tHmax = %f\tHmin = %f\tP = %f\tPr = %d\tQ = %f\tQmax = %f\tQmin = %f\tTn = %lf\ttnab = %f\n",
			BUF_JV->par_jv[i].nom_tr, BUF_JV->par_jv[i].alfa_jv, BUF_JV->par_jv[i].beta_jv,
			BUF_JV->par_jv[i].H, BUF_JV->par_jv[i].Hmax, BUF_JV->par_jv[i].Hmin,
			BUF_JV->par_jv[i].P, BUF_JV->par_jv[i].Pr, BUF_JV->par_jv[i].Q,
			BUF_JV->par_jv[i].Qmax, BUF_JV->par_jv[i].Qmin, BUF_JV->par_jv[i].Tn, BUF_JV->par_jv[i].tnab);

		}
    fclose(f1);

}

void Print_KJV_tr(sd_ob_t *SD,  KJV_t *KJV)
{
    int i;
    FILE *f1 = NULL;

    if (!SD->fout_ctrl.KJV || (f1 = fopen("KJV_tr.txt",
            (SD->fout_init.KJV)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.KJV)
        SD->fout_init.KJV = 1;


	if(KJV->Ntr)
		fprintf(f1,"\nNk = %s\tNtr = %d\n", SD->str_Nk, KJV->Ntr);
	for (i = 0; i < KJV->Ntr; i++) {
         fprintf(f1,
            "\tnom_tr = %d\tt0 = %lf\talfa = %f\tbeta = %f\n",
			KJV->par_tr[i].nom_tr, KJV->par_tr[i].t0, KJV->par_tr[i].C_Alpha, KJV->par_tr[i].C_Beta);
		}
    fclose(f1);

}

#endif /* !defined _MultiCore || defined DBG_SPO_BO */

/* Док-ние результатов по опред-ю пар-в */
void
Print_rez_m32(buf_m32_t *buf_m32, int i, int j, int i1)
{
    int j1;
    FILE *f1 = NULL;
    char time_o[9], time_s[9], t_min[9], t_max[9];


    if (!buf_m32->vars.init_flag) {
        printf("Print_rez_m32 error: buf_m32 is incorrectly initialized\n");
        return ;
    }

    f1 = fopen("out_rezM32.xls", "a+");
    if (f1 == NULL) {
        printf("Print_rez_m32 error: out_rezM32.xls can't be open\n");
        return ;
    }

    fprintf(f1, "%d\t%d\t", i1, buf_m32->attr[i].n_k);

    for (j1 = 0; j1 < buf_m32->attr[i].Ncel; j1++) {
        f_time_C(buf_m32->par_32[j].t_obn, time_o);
        f_time_C(buf_m32->par_32[j].t_sopr, time_s);
        f_time_C(buf_m32->par_32[j].tmin, t_min);
        f_time_C(buf_m32->par_32[j].tmax, t_max);
        fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%.9lf\t%.9lf\t%.9lf\t%.9lf\t%.9lf"
                "\t%s\t%s\t%.9lf\t%.9lf\t%d\t%d\t%s\t%s\t%d"
                "\t%.9lf\t%.12lf\t%.12lf\t%.9lf\t%.12lf\t%.12lf\t%.9lf\t%.12lf\t%.12lf\t%.9lf\t%.12lf\t%.12lf"
				"\t%d\t%d\t%d\t%d\t%d\n\t\t",
                j1, buf_m32->par_32[j].nom_b, buf_m32->par_32[j].nom_M,
                buf_m32->par_32[j].p_soob, buf_m32->par_32[j].p_tr,
                buf_m32->par_32[j].shst * obr_GRADr, buf_m32->par_32[j].dlst * obr_GRADr,
                buf_m32->par_32[j].ee, buf_m32->par_32[j].ae, buf_m32->par_32[j].be,
                time_o, time_s,
                buf_m32->par_32[j].azst * obr_GRADr, buf_m32->par_32[j].dazst,
                buf_m32->par_32[j].n_n, buf_m32->par_32[j].n_v,
                t_min, t_max,
                buf_m32->par_32[j].Pd,
                buf_m32->par_32[j].a01, buf_m32->par_32[j].a11, buf_m32->par_32[j].a21,
				buf_m32->par_32[j].a02, buf_m32->par_32[j].a12, buf_m32->par_32[j].a22,
                buf_m32->par_32[j].b01, buf_m32->par_32[j].b11, buf_m32->par_32[j].b21,
				buf_m32->par_32[j].b02, buf_m32->par_32[j].b12, buf_m32->par_32[j].b22,
#if defined _PKOOI_O1 || defined _PKOOI_O2 || defined _PKOOI_O3
				buf_m32->par_32[j].ROR,
#else
                0,
#endif
                buf_m32->par_32[j].tip, buf_m32->par_32[j].kl, buf_m32->par_32[j].gos,
                buf_m32->par_32[j].n_st);
        j = (j + 1) % buf_m32->vars.max2;
    }
    fprintf(f1, "\n");

    fclose(f1);
}

/* Док-ние результатов по опред-ю пар-в */
void
doc_rez_M32(buf_m32_t *buf_m32)
{
    int i, i1, j, j1;
    FILE *f1 = NULL;
    char time_o[9], time_s[9], t_min[9], t_max[9];


    if (!buf_m32->vars.init_flag || buf_m32->vars.max1 != BUF_TR_MAX1 || buf_m32->vars.max2 != BUF_TR_MAX2) {
        printf("Error: buf_m32 is incorrectly initialized, "
               "init: %d, max1: %d (?= %d), max2: %d (?= %d)\n",
               buf_m32->vars.init_flag, buf_m32->vars.max1, BUF_TR_MAX1, buf_m32->vars.max2, BUF_TR_MAX2);
        return ;
    }

    f1 = fopen("out_rezM32.xls", "w");
    if (f1 == NULL) {
        printf("Error: out_rezM32.xls can't be open\n");
        return ;
    }
    fprintf(f1, "\n№\tN_k\t№cel\tnom_b\tnom_M\tp_soob\tp_tr\tshst\tdlst\t"
            "ee\tae\tbe\tt_obn\tt_sopr\tazst\tdazst\t"
            "n_n\tn_v\ttmin\ttmax\tPd\ta01\ta11\ta21\ta02\ta12\ta22\tb01\tb11\tb21\tb02\tb12\tb22\tROR\ttip\tkl\tgos\tn_st\n");
    fclose(f1);

    i = buf_m32->vars.start_attr;
    j = buf_m32->vars.start_ind;
    for (i1 = 0; i1 < buf_m32->vars.buf_nk_cel; i1++) {
        Print_rez_m32(buf_m32, i, j, i1);
        j = (j + buf_m32->attr[i].Ncel) % BUF_TR_MAX2;
        i = (i + 1) % BUF_TR_MAX1;
    }
}

#if defined _PKOOI_O1 || defined _PKOOI_O2 || defined _PKOOI_O3
//***************************************************************************************************
/* Док-ние результатов по опред-ю пар-в в БД*/
void
Print_MRZ_BD(int p, char *name, struct tm * _Tm, MRZ_t *MRZ)
{
    FILE *f1 = NULL;
	char fname[24];
	T_sev_t tn_pi;

	snprintf(fname, 24, "MRZ_BD%s.xls", name);
	if(p == 0)
	{
	f1 = fopen(fname, "w");
	if (f1 == NULL) {
        printf("Error: %s can't be open\n", fname);
        return ;
		}
    fprintf(f1, "Date\tTime\tTn_pi\tNkou\tNrius\tNka\tPrr\tPsmrz\tFrr\tdtmod\tNka_zav\ttip_orb"
			"\tt_obn\ttn_pi\ttk_pi\ttn_bao_v\t"
			"\tpk_ik15\tpk_ik8\tP_nb"
			"\tpar_BSI.p_fr\tpar_BSI.p_szhat\tpar_BSI.Rezh\n");
	fclose(f1);
    return;
	}

    f1 = fopen(fname, "a+");

	SKD2000((int)(MRZ->tn_pi/ 86400), MRZ->tn_pi - (int)(MRZ->tn_pi/86400) * 86400, &tn_pi);

	fprintf(f1, "%d/%d/%d\t%d:%d:%d\t"
			"%d:%d:%d\t"
			"%d\t%d\t%d\t%d\t%d\t%d\t"
			"%.12lf\t%d\t%d\t"
			"%.12lf\t%.12lf\t%.12lf\t%.12lf\t"
			"%d\t%d\t%d\t"
			"%d\t%d\t%d\n",
			_Tm->tm_mday, _Tm->tm_mon + 1, _Tm->tm_year + 1900, _Tm->tm_hour, _Tm->tm_min, _Tm->tm_sec,
			tn_pi.h, tn_pi.m, (int)tn_pi.s,
			MRZ->Nkou, MRZ->Nrius, MRZ->Nka, MRZ->Prr, MRZ->P_zad, MRZ->Frr,
			MRZ->dtmod, MRZ->Nka_zav, MRZ->tip_orb,
			MRZ->t_obn, MRZ->tn_pi, MRZ->tk_pi, MRZ->tn_bao_v,
			MRZ->pk_ik15, MRZ->pk_ik8, MRZ->P_nb,
			MRZ->p_fr, MRZ->p_szhat, MRZ->Rezh);

        fprintf(f1, "\n");


    fclose(f1);
}

void
Print_M32_BD(int p, char *name, struct tm * _Tm, double Tk1, MRZ_t *MRZ, M_32_t *M32, int Nnapr, int pim)
{
    int j, i;
    FILE *f1 = NULL;
    char time_o[9], time_s[9], t_min[9], t_max[9], t[4][9];
	char fname[24];
	T_sev_t tn_pi;

	snprintf(fname, 24, "M32_BD%s.xls", name);
	if(p == 0)
	{
	f1 = fopen(fname, "w");
	if (f1 == NULL) {
        printf("Error: %s can't be open\n", fname);
        return ;
		}
    fprintf(f1, "Date\tTime\tTn_pi\tNka\tNnapr\tpim\t");
	fprintf(f1, "N_k\t№cel\tnom_b\tnom_M\tp_soob\tp_tr\tshst\tdlst\t"
		"ee\tae\tbe\tt_obn\tt_sopr\tt[0]\tt[1]\tt[2]\tt[3]\tazst\tdazst\t"
		"p_cam\tp_cam1\tp_ident0\tp_blag\tn_n\tn_v\tPd\tn_st\t"
        "x0\ty0\ttmin\ttmax\ta0\ta1\ta2\tb0\tb1\tb2\ttip\tkl\tgos\t"
		"p_vosst\tp_sb\tNsbkdr\tNsbfr\tNsbPO\tNB_SLI\n");
	fclose(f1);
    return;
	}

    f1 = fopen(fname, "a+");

    for (j = 0; j < M32->attr.Ncel; j++) {

	SKD2000((int)(Tk1/ 86400), Tk1 - (int)(Tk1/86400) * 86400, &tn_pi);

		fprintf(f1, "%d/%d/%d\t%d:%d:%d\t"
			"%d:%d:%d\t"
			"%d\t%d\t%d\t",
			_Tm->tm_mday, _Tm->tm_mon + 1, _Tm->tm_year + 1900, _Tm->tm_hour, _Tm->tm_min, _Tm->tm_sec,
			tn_pi.h, tn_pi.m, (int)tn_pi.s,
			MRZ->Nka, Nnapr, pim);

        fprintf(f1, "%d\t%d", M32->attr.n_k, j);

        f_time_C(M32->par_32[j].t_obn, time_o);
        f_time_C(M32->par_32[j].t_sopr, time_s);
        f_time_C(M32->par_32[j].tmin, t_min);
        f_time_C(M32->par_32[j].tmax, t_max);
		for(i = 0; i < 4; i++)
			f_time_C(M32->par_32[j].t[i], t[i]);

        fprintf(f1, "\t%d\t%d\t%d\t%d\t"
					"%.9lf\t%.9lf\t"
					"%.9lf\t%.9lf\t%.9lf\t"
                    "%s\t%s\t%s\t%s\t%s\t%s\t"
					"%.9lf\t%.9lf\t"
					"%d\t%d\t%d\t%d\t"
					"%d\t%d\t%d\t%d\t"
					"%d\t%d\t%s\t%s"
                    "\t%.9lf\t%.12lf\t%.12lf\t%.9lf\t%.12lf\t%.12lf\t"
					"%d\t%d\t%d\t"
					"%d\t%d\t%d\t"
					"%d\t%d\t%d\t\n\t\t",
                    M32->par_32[j].nom_b, M32->par_32[j].nom_M, M32->par_32[j].p_soob, M32->par_32[j].p_tr,
                    M32->par_32[j].shst * obr_GRADr, M32->par_32[j].dlst * obr_GRADr,
                    M32->par_32[j].ee, M32->par_32[j].ae, M32->par_32[j].be,
                    time_o, time_s, t[0], t[1], t[2], t[3],
                    M32->par_32[j].azst * obr_GRADr, M32->par_32[j].dazst,
					M32->par_32[j].p_cam, M32->par_32[j].p_cam1, M32->par_32[j].p_ident0, M32->par_32[j].p_blag,
                    M32->par_32[j].n_n, M32->par_32[j].n_v, M32->par_32[j].Pd, M32->par_32[j].n_st,
					M32->par_32[j].x0, M32->par_32[j].y0, t_min, t_max,
                    M32->par_32[j].a01, M32->par_32[j].a11, M32->par_32[j].a21,
                    M32->par_32[j].b01, M32->par_32[j].b11, M32->par_32[j].b21,
                    M32->par_32[j].tip, M32->par_32[j].kl, M32->par_32[j].gos,
					M32->par_32[j].p_vosst, M32->par_32[j].p_sb, M32->par_32[j].Nsbkdr,
					M32->par_32[j].Nsbfr, M32->par_32[j].NsbPO, M32->par_32[j].NB_SLI
                    );
        fprintf(f1, "\n");
	}

    fclose(f1);
}

void
Print_M33_BD(int p, char *name, struct tm * _Tm, double Tk1, MRZ_t *MRZ, M_33_t *M33, int Nnapr, int pim)
{
    int j;
    FILE *f1 = NULL;
    char time_o[9], time_ds[9], tnab[9];
	char fname[24];
	T_sev_t tn_pi;

	snprintf(fname, 24, "M33_BD%s.xls", name);
	if(p == 0)
	{
	f1 = fopen(fname, "w");
	if (f1 == NULL) {
        printf("Error: %s can't be open\n", fname);
        return ;
		}
    fprintf(f1, "Date\tTime\tTn_pi\tNka\tNnapr\tpim\t");
	fprintf(f1, "N_k\t№cel\tnom_jv\tnom_tr\tp_soob\tnn_jv\tpr_k\t"
		"shst\tdlst\tee\tae\tbe\tt_obn_s\tt_obn_ds\ttnab"
		"\tp_ds\tp_bao\tq_min\tq_max\th_min\th_max"
		"\talfa\tbeta\tp_cam\tp_vosst\tp_sb\tp_blag\tt0_jv\ttk_jv\tt_pred_ono\tt_itog_ono\tt_27\n");
	fclose(f1);
    return;
	}


    f1 = fopen(fname, "a+");

    for (j = 0; j < M33->attr.Ncel; j++) {

	SKD2000((int)(Tk1/ 86400), Tk1 - (int)(Tk1/86400) * 86400, &tn_pi);

		fprintf(f1, "%d/%d/%d\t%d:%d:%d\t"
			"%d:%d:%d\t"
			"%d\t%d\t%d\t",
			_Tm->tm_mday, _Tm->tm_mon + 1, _Tm->tm_year + 1900, _Tm->tm_hour, _Tm->tm_min, _Tm->tm_sec,
			tn_pi.h, tn_pi.m, (int)tn_pi.s,
			MRZ->Nka, Nnapr, pim);

        fprintf(f1, "%d\t%d", M33->attr.n_k, j);

        f_time_C(M33->par_33[j].t_obn_s, time_o);
        f_time_C(M33->par_33[j].t_obn_ds, time_ds);
        f_time_C(M33->par_33[j].tnab, tnab);

        fprintf(f1, "\t%d\t%d\t%d\t%d\t%d\t"
					"%.9lf\t%.9lf\t%.9lf\t%.9lf\t%.9lf\t"
                    "%s\t%s\t%s\t"
					"%d\t%d\t"
					"%f\t%f\t%f\t%f\t"
					"%f\t%f\t"
                    "%d\t%d\t%d\t%d\t%f\t%f\t%f\t%f\t%f\t\n\t\t",
					M33->par_33[j].nom_jv, M33->par_33[j].nom_tr, M33->par_33[j].p_soob, M33->par_33[j].nn_jv, M33->par_33[j].pr_k,
					M33->par_33[j].shst, M33->par_33[j].dlst, M33->par_33[j].ee, M33->par_33[j].ae, M33->par_33[j].be,
					time_o, time_ds, tnab,
					M33->par_33[j].p_ds, M33->par_33[j].p_bao,
					M33->par_33[j].q_min, M33->par_33[j].q_max, M33->par_33[j].h_min, M33->par_33[j].h_max,
					M33->par_33[j].alfa, M33->par_33[j].beta,
					M33->par_33[j].p_cam, M33->par_33[j].p_vosst, M33->par_33[j].p_sb, M33->par_33[j].p_blag
#ifdef _TEST_TIME
					,M33->par_33[j].t0_jv,M33->par_33[j].tk_jv,M33->par_33[j].t_pred_ono,M33->par_33[j].t_itog_ono,M33->attr.t_27
#endif
                    );
        fprintf(f1, "\n");
	}

    fclose(f1);
}
#endif

//******************************************************************************************************
void
Print_M32(int p, char *name, M_32_t *M32)
{
    int j;
    FILE *f1 = NULL;
    char time_o[9], time_s[9], t_min[9], t_max[9];
	char fname[24];

	snprintf(fname, 24, "M32%s.xls", name);
	if(p == 0)
	{
	f1 = fopen(fname, "w");
	if (f1 == NULL) {
        printf("Error: %s can't be open\n", fname);
        return ;
		}
    fprintf(f1, "N_k\t№cel\tnom_b\tnom_M\tp_soob\tp_tr\tshst\tdlst\t"
            "ee\tae\tbe\tt_obn\tt_sopr\tazst\tdazst\t"
            "n_n\tn_v\ttmin\ttmax\tPd\ta0\ta1\ta2\tb0\tb1\tb2\ttip\tkl\tgos\tn_st\n");
	fclose(f1);
    return;
	}


    f1 = fopen(fname, "a+");

    for (j = 0; j < M32->attr.Ncel; j++) {
        fprintf(f1, "%d\t%d", M32->attr.n_k, j);

        f_time_C(M32->par_32[j].t_obn, time_o);
        f_time_C(M32->par_32[j].t_sopr, time_s);
        f_time_C(M32->par_32[j].tmin, t_min);
        f_time_C(M32->par_32[j].tmax, t_max);

        fprintf(f1, "\t%d\t%d\t%d\t%d\t%.9lf\t%.9lf\t%.9lf\t%.9lf\t%.9lf"
                    "\t%s\t%s\t%.9lf\t%.9lf\t%d\t%d\t%s\t%s\t%d"
                    "\t%.9lf\t%.12lf\t%.12lf\t%.9lf\t%.12lf\t%.12lf\t%d\t%d\t%d\t%d\n\t\t",
                    M32->par_32[j].nom_b, M32->par_32[j].nom_M,
                    M32->par_32[j].p_soob, M32->par_32[j].p_tr,
                    M32->par_32[j].shst * obr_GRADr, M32->par_32[j].dlst * obr_GRADr,
                    M32->par_32[j].ee, M32->par_32[j].ae, M32->par_32[j].be,
                    time_o, time_s,
                    M32->par_32[j].azst * obr_GRADr, M32->par_32[j].dazst,
                    M32->par_32[j].n_n, M32->par_32[j].n_v,
                    t_min, t_max, M32->par_32[j].Pd,
                    M32->par_32[j].a01, M32->par_32[j].a11, M32->par_32[j].a21,
                    M32->par_32[j].b01, M32->par_32[j].b11, M32->par_32[j].b21,
                    M32->par_32[j].tip, M32->par_32[j].kl, M32->par_32[j].gos,
                    M32->par_32[j].n_st);
        fprintf(f1, "\n");
	}


    fclose(f1);
}

#if 0
void
Print_R1_KZ(int N_to, sd_t *SD, R1_t *R1)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "allR1%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.allR1 || (f1 = fopen(fname,
            (SD->fout_init.allR1)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.allR1) {
        SD->fout_init.allR1 = 1;
        fprintf(f1, "\nN_to= %d\n\n  N  N_str  N_otsch  Ampl  N_can\n", N_to);
    }
    fprintf(f1, "\nkadr %s", SD->str_Nk);

    for (i = 0; i < R1->n_r; i++)
        fprintf(f1, "\n%3d %4d %6d %9.2f %4d",
                i + 1, R1->pix[i].y, R1->pix[i].x, R1->pix[i].Af, R1->pix[i].n);

    fclose(f1);
}
#endif

void Print_U10_Nevyazki(sd_t *SD, U10_t *U10)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "U10_Nevyazki%s.xls", SD->name_ext);
    if (!SD->fout_ctrl.U10_Nevyazki || (f1 = fopen(fname,
            (SD->fout_init.U10_Nevyazki)? "a+": "w")) == NULL)
        return;
    if (!SD->fout_init.U10_Nevyazki) {
        SD->fout_init.U10_Nevyazki = 1;
        fprintf(f1, "n_pix\tDx\tDy\tNcan\tNevyazka\n");
    }
    for (i = 0; i < U10->n_lb; i++) {
        if (U10->Lb[i].n < 4 || U10->Lb[i].n_pix < 5)
            continue;
        fprintf(f1, "%d\t%d\t%d\t%d\t%f\n", U10->Lb[i].n_pix, U10->Lb[i].Dx,
            U10->Lb[i].Dy, U10->Lb[i].n, U10->Lb[i].Nevyazka);
    }
    fclose(f1);
}

void
Print_allU10(sd_t *SD, par_com_t *Par_com, U10_t *U10, int l_flag)
{
    int i, j, gt7pix = 0;
    char U10_suffix[4];
    FILE *f1 = NULL;
    char fname[24];

    snprintf(fname, 24, "allU10%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.allU10 || (f1 = fopen(fname,
            (SD->fout_init.allU10)? "a+": "w")) == NULL)
        return;
    if (!SD->fout_init.allU10) {
        SD->fout_init.allU10 = 1;
    }

    if (!l_flag)
        U10_suffix[0] = 0;
    else
        strcpy(U10_suffix, "_l");

    for (i = 7; i <= Nzd_max; i++)
        gt7pix += U10->hist_n_pix[i];
    fprintf(f1, "\nkadr %s, U10%s, n_lb %d, z/celepod %d/%d, gt7pix/lm/n_lm %d/%d/%d",
        SD->str_Nk, U10_suffix, U10->n_lb, U10->num_z, U10->num_celepod,
            gt7pix, U10->num_otm_loc_max, U10->num_loc_max);

    fprintf(f1, "\nn_pix histogram:");
    for (i = 0; i <= Nzd_max; i++)
        if (U10->hist_n_pix[i])
            fprintf(f1, " %d-%d", i + 1, U10->hist_n_pix[i]);

    fprintf(f1, "\ncanal histogram:");
    for (i = 0; i < Kn; i++)
        if (U10->hist_can[i])
            fprintf(f1, " %d-%d", i + 1, U10->hist_can[i]);

    fprintf(f1, "\n1pix canal histogram:");
    for (i = 0; i < Kn; i++)
        if (U10->hist_can_1pix[i])
            fprintf(f1, " %d-%d", i + 1, U10->hist_can_1pix[i]);

    fprintf(f1, "\nDx<Dy by canal histogram:");
    for (i = 0; i < Kn; i++)
        if (U10->histDx_lt_Dy[i])
            fprintf(f1, " %d-%d", i + 1, U10->histDx_lt_Dy[i]);

    fprintf(f1, "\n2npix_ne2x1: %d, max1sosed: %d, 2max: %d,"
        " ogrDxDy: %d nevyazka: %d 2pixN<6: %d",
        U10->num2npix_ne2x1, U10->num_max1sosed, U10->num2max,
        U10->num_ogrDxDy, U10->num_porog_nevyazki, U10->num_n_pix_n_can);

    fprintf(f1, "\nby zones nbu/all/celepod[i, j] =\n");
    for (i = 0; i < Par_com->par_kadr.Nzs; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++) {
            fprintf(f1, "  %d/%.2d/%.2d", (int)SD->NBU[i][j],
                (int)U10->z[i][j], (int)U10->z_celepod[i][j]);
        }
        fprintf(f1, "\n");
    }

    for (i = 0; i < U10->n_lb; i++) {
        if (U10->Lb[i].n < 1 && U10->Lb[i].Dy == 1 && U10->Lb[i].Dx == 1)
            continue;
        if (U10->Lb[i].Dy == 1 && U10->Lb[i].Dx > 9 && U10->Lb[i].Af < -9.41)
            continue;
        if (l_flag && U10->Lb[i].Af < 1.0)
            continue;
//        if (U10->Lb[i].n < 3 && U10->Lb[i].p_u == 0)
//            continue;
        fprintf(f1, "\ni=[%3d] x=%4d y=%4d Af=%f n=%d Dx=%2d Dy=%2d n_pix=%2d 0nbu=%2d"
            " celepod=%d [Nevyazka=%f 2npix_ne2x1=%d m1s=%d Dx<Dy=%d 2max=%d ogrDxDy=%d"
            " nevyazka=%d 2pixN<6=%d]",
            i,  /*U10->Lb[i].nom,*/ U10->Lb[i].x, U10->Lb[i].y, U10->Lb[i].Af, U10->Lb[i].n,
            U10->Lb[i].Dx, U10->Lb[i].Dy, U10->Lb[i].n_pix,
            U10->Lb[i].n_pix != U10->Lb[i].num_nbu && U10->Lb[i].num_nbu > 0,
            U10->Lb[i].pr_celepod.celepod,
            U10->Lb[i].Nevyazka,
            U10->Lb[i].pr_celepod._2npix_ne2x1, U10->Lb[i].pr_celepod.max1sosed,
            U10->Lb[i].pr_celepod.Dx_lt_Dy, U10->Lb[i].pr_celepod._2max,
            U10->Lb[i].pr_celepod.ogrDxDy,
            U10->Lb[i].pr_celepod.porog_nevyazki,
            U10->Lb[i].pr_celepod.n_pix_n_can
            /*, U10->Lb[i].A_pr_U*/);
    }
    fprintf(f1, "\n");

    fclose(f1);
}

#if 0
void
Print_Mtot_KZ(sd_t *SD, int n_r, mtot_t *Mtot)
{
    int i;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "allMtot%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.allMtot || (f1 = fopen(fname,
            (SD->fout_init.allMtot)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.allMtot) {
        SD->fout_init.allMtot = 1;
    }
    fprintf(f1, "\nkadr %s", SD->str_Nk);

    for (i = 0; i < n_r; i++)
        fprintf(f1, "\n%3d %4d %4d %4d",
                i + 1, DBL2INT(Mtot[i].str), DBL2INT(Mtot[i].ots), DBL2INT(Mtot[i].a));

    fclose(f1);
}
#endif

void stat_M32(stat_obn_t *stat_obn, M_32_t *M32)
{
    int i, sum_gr;

    for (i = 0; i < M32->attr.Ncel; i++) {
        if (M32->par_32[i].p_soob) {
            if (M32->par_32[i].p_tr) {
                sum_gr =
                        (M32->par_32[i].n_n + M32->par_32[i].n_v) / 2;
                if (M32->par_32[i].p_soob == 2) {
                    stat_obn->num_lgr++;
                    stat_obn->sum_lgr += sum_gr;
                } else {
                    stat_obn->num_gr++;
                    stat_obn->sum_gr += sum_gr;
                }
            } else {
                stat_obn->num_od++;
            }
        }
    }
}

void stat_M33(stat_obn_t *stat_obn, M_33_t *M33)
{
    int i;

    for (i = 0; i < M33->attr.Ncel; i++) {
        if (M33->par_33[i].p_soob) {
                stat_obn->num_c2++;
                if (M33->par_33[i].p_bao)
                    stat_obn->num_c2bao++;
        }
    }
}

void collect_M32(M_32_t *M32, buf_m32_t *buf_m32, int need_xls)
{
    int i, last_attr, last_ind;

#define UPDATE_START_ATTR_M32 \
    buf_m32->vars.start_ind += buf_m32->attr[buf_m32->vars.start_attr].Ncel;\
    buf_m32->vars.start_ind %= BUF_TR_MAX2;\
    buf_m32->vars.buf_cel -= buf_m32->attr[buf_m32->vars.start_attr].Ncel;\
    if (++buf_m32->vars.start_attr == BUF_TR_MAX1) buf_m32->vars.start_attr = 0;\
    buf_m32->vars.buf_nk_cel--

    if (!buf_m32->vars.init_flag) {
#ifndef _MultiCore
		if(need_xls)
		{
			FILE *f1 = fopen("out_rezM32.xls", "w");
			if (f1 == NULL) {
				printf("Error: out_rezM32.xls can't be open\n");
				return ;
			}
			fprintf(f1, "\n№\tN_k\t№cel\tnom_b\tnom_M\tp_soob\tp_tr\tshst\tdlst\t"
					"ee\tae\tbe\tt_obn\tt_sopr\tazst\tdazst\t"
					"n_n\tn_v\ttmin\ttmax\tPd\ta01\ta11\ta21\ta02\ta12\ta22\tb01\tb11\tb21\tb02\tb12\tb22\tROR\ttip\tkl\tgos\tn_st\n");
			fclose(f1);
		}
#endif
        buf_m32->vars.init_flag = 1;
        buf_m32->vars.max1 = BUF_TR_MAX1;
        buf_m32->vars.max2 = BUF_TR_MAX2;
    }
    if (M32->attr.Ncel) {
        if (buf_m32->vars.count_nk_cel && buf_m32->vars.last_attr == buf_m32->vars.start_attr) {
            /* не в первый раз */
            UPDATE_START_ATTR_M32;
        }

        for (i = 0; i < M32->attr.Ncel; i++) {
            if (buf_m32->vars.count_nk_cel && buf_m32->vars.last_ind == buf_m32->vars.start_ind) {
                UPDATE_START_ATTR_M32;
            }
            if (i == 0)
                last_ind = buf_m32->vars.last_ind;
            memcpy(&buf_m32->par_32[buf_m32->vars.last_ind], &M32->par_32[i], sizeof (m32_t));

            if (++buf_m32->vars.last_ind == BUF_TR_MAX2)
                buf_m32->vars.last_ind = 0;
        }

        buf_m32->attr[last_attr = buf_m32->vars.last_attr] = M32->attr;
        if (++buf_m32->vars.last_attr == BUF_TR_MAX1)
            buf_m32->vars.last_attr = 0;

        buf_m32->vars.count_nk_cel++;
        buf_m32->vars.buf_nk_cel++;
        buf_m32->vars.count_cel += M32->attr.Ncel;
        buf_m32->vars.buf_cel += M32->attr.Ncel;

	#ifndef _MultiCore
		if(need_xls)
			Print_rez_m32(buf_m32, last_attr, last_ind, buf_m32->vars.buf_nk_cel - 1);
	#endif
    }
}


void Print_M33(sd_ob_t *SD_ob, M_33_t *m33, int i)
{
    int j=0, j1;
    FILE *f1;

    if (!SD_ob->fout_ctrl.M33 || (f1 = fopen("out_rezM33.xls",
            (SD_ob->fout_init.M33)? "a+": "w")) == NULL)
        return;

    if (!SD_ob->fout_init.M33) {
        SD_ob->fout_init.M33 = 1;
        fprintf(f1, "\n№\tN_k\t№cel\tnom_jv\tp_soob\tpr_k\tshst\tdlst\t"
            "ee\tae\tbe\tt_obn_s\tt_obn_ds\ttnab\tp_ds\t"
            "p_bao\tnom_tr\tq_min\tq_max\th_min\th_max\talfa\tbeta\tt0_jv\ttk_jv\tt_pred_ono\tt_itog_ono\n");
    }

  if (m33->attr.Ncel) {
    fprintf(f1, "%d\t%d\t", i, m33->attr.n_k);

    for (j1 = 0; j1 < m33->attr.Ncel; j1++)
	{
        fprintf(f1, "%d\t%d\t%d\t%d\t%.9lf\t%.9lf\t%.9lf\t%.9lf\t%.9lf"
                "\t%.9lf\t%.9lf\t%.9lf"
                "\t%d\t%d\t%d\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\n\t\t",
                j1, m33->par_33[j1].nom_jv, m33->par_33[j1].p_soob,
				m33->par_33[j1].pr_k,
                m33->par_33[j1].shst * obr_GRADr, m33->par_33[j1].dlst * obr_GRADr,
                m33->par_33[j1].ee, m33->par_33[j1].ae, m33->par_33[j1].be,
                m33->par_33[j1].t_obn_s, m33->par_33[j1].t_obn_ds,
                m33->par_33[j1].tnab, m33->par_33[j1].p_ds,
				m33->par_33[j1].p_bao, m33->par_33[j1].nom_tr,
                m33->par_33[j1].q_min, m33->par_33[j1].q_max,
                m33->par_33[j1].h_min, m33->par_33[j1].h_max,
				m33->par_33[j1].alfa, m33->par_33[j1].beta
#ifdef _TEST_TIME
				,m33->par_33[j1].t0_jv, m33->par_33[j1].tk_jv,
				m33->par_33[j1].t_pred_ono, m33->par_33[j1].t_itog_ono
#endif
				);
        if (++j == BUF_TR_MAX2)
            j = 0;
    }
    fprintf(f1, "\n");
  }

    fclose(f1);
}

#ifdef _PKOOI_O2
void Print_M33_O1(sd_o1_t *SD, M_33_t *m33, int i)
{
    int j=0, j1;
    FILE *f1;

    if (!SD->fout_ctrl.M33 || (f1 = fopen("out_rezM33_O1.xls",
            (SD->fout_init.M33)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.M33) {
        SD->fout_init.M33 = 1;
        fprintf(f1, "\n№\tN_k\t№cel\tnom_jv\tp_soob\tpr_k\tshst\tdlst\t"
            "ee\tae\tbe\tt_obn_s\tt_obn_ds\ttnab\tp_ds\t"
            "p_bao\tnom_tr\tq_min\tq_max\th_min\th_max\talfa\tbeta\n");
    }

  if (m33->attr.Ncel) {
    fprintf(f1, "%d\t%d\t", i, m33->attr.n_k);

    for (j1 = 0; j1 < m33->attr.Ncel; j1++)
	{
        fprintf(f1, "%d\t%d\t%d\t%d\t%.9lf\t%.9lf\t%.9lf\t%.9lf\t%.9lf"
                "\t%.9lf\t%.9lf\t%.9lf"
                "\t%d\t%d\t%d\t%f\t%f\t%f\t%f\t%f\t%f\n\t\t",
                j1, m33->par_33[j1].nom_jv, m33->par_33[j1].p_soob,
				m33->par_33[j1].pr_k,
                m33->par_33[j1].shst * obr_GRADr, m33->par_33[j1].dlst * obr_GRADr,
                m33->par_33[j1].ee, m33->par_33[j1].ae, m33->par_33[j1].be,
                m33->par_33[j1].t_obn_s, m33->par_33[j1].t_obn_ds,
                m33->par_33[j1].tnab, m33->par_33[j1].p_ds,
				m33->par_33[j1].p_bao, m33->par_33[j1].nom_tr,
                m33->par_33[j1].q_min, m33->par_33[j1].q_max,
                m33->par_33[j1].h_min, m33->par_33[j1].h_max,
                m33->par_33[j1].alfa, m33->par_33[j1].beta);
        if (++j == BUF_TR_MAX2)
            j = 0;
    }
    fprintf(f1, "\n");
  }

    fclose(f1);
}

#endif

void
Print_Q_per(sd_t *SD, Q_per_t *Q_per)
{
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Q_per%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Q_per || (f1 = fopen(fname,
            (SD->fout_init.Q_per)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Q_per) {
        SD->fout_init.Q_per = 1;
    }

    fprintf(f1, "\nN_tr=%d\ntk=%20.15e\n"
            "x_fr=%d\ny_fr=%d\nx_pr=%d\ny_pr=%d"
            "\na0_end=%20.15e\na1_end=%20.15e\nb0_end=%20.15e\nb1_end=%e"
            "\nnom_stp=%d\n",
            Q_per->nom_tr, Q_per->tk,
            Q_per->x_fr, Q_per->y_fr,
            Q_per->x_pr_u, Q_per->y_pr_u,
            Q_per->a0_end_u, Q_per->a1_end,
            Q_per->b0_end_u, Q_per->b1_end,
            Q_per->nom_stp);
    fclose(f1);
}


int GetAmpl(int n, par_to_t *Par_to);


void OutputDxDyTable(par_to_t *Par_to, FILE *f1)
{
    int i, n;
    int limDx, limDy;
    double A0, Amin, prom;

    fprintf(f1, "\nТаблица ограничений размера отметки (Dx,Dy) в U10\n"
        "по целеподобности в зависимости от ее номера канала"
        "и порога номера канала по R1 в зоне\n"
        "Канал\t8\t7\t6\t5\t4\t3\t2\t1\n"
        "Порог\n");

    /* Ограничения на Dx, Dy */
    for (i = Kn; i > 0; i--) {
        fprintf(f1, "%5d", i);
        Amin = GetAmpl(i - 1, Par_to);
        for (n = Kn; n >= i; n--) {
            A0 = GetAmpl(n - 1, Par_to);
            prom = sqrt(2 * log(A0/Amin));

            limDx = DBL2INT(2 * Par_to->SigmX * prom + 0.5);
            limDy = DBL2INT(2 * Par_to->SigmY * prom + 0.5);
            fprintf(f1, "\t%dx%d", limDx, limDy);
        }
        fprintf(f1, "\n");
    }
}

void Print_Par(sd_ob_t *SD_ob, sd_t *SD, par_po_t *Par_po, par_to_t *Par_to,
    par_com_t *Par_com, par_ngc_t *Par_ngc, char *film_path, char *dcim_path)
{

    FILE *f1 = NULL;
    char fname[24];

    char *t_str = "none, run on MultiCore";
#ifndef _MultiCore
    time_t t;

    time(&t);
    t_str = ctime(&t);
#endif

    snprintf(fname, 24, "Par_pr%s.txt", SD->name_ext);
    if ((f1 = fopen(fname, "w")) == NULL)
        return;
    fprintf(f1, "СПО-БО, версия %X\n", SPO_BO_RELEASE);
    fprintf(f1, "Компиляция %s, %s\n", SD_ob->comp_date, SD_ob->comp_time);

#ifdef LINUX
    fprintf(f1, "LINUX - вариант для исполнения на платформе под управлением МСВС\n");
#endif

#ifdef WIN32
    fprintf(f1, "WIN32 - вариант для исполнения на платформе под управлением MSWin\n");
#endif

#ifdef _SPO_KOY
    fprintf(f1, "_SPO_KOY - функциональность соответствует задачам штатного ПКООИ\n");
#endif

#ifdef _FM_PKOOI
    fprintf(f1, "_FM_PKOOI - функциональность ограничена задачами ФМ ПКООИ\n");
#endif

#ifndef _BAO_PI2
#if defined _BAO_KA1
    fprintf(f1, "_BAO_KA1 - настройка по данным для БАО КА1 (ЭРТИ)\n");
#elif defined _BAO_KA2
    fprintf(f1, "_BAO_KA2 - настройка по данным для БАО КА2\n");
#else
    fprintf(f1, "Настройка по данным для БАО ПИ3\n");
#endif
#else
    fprintf(f1, "_BAO_PI2 -настройка по данным для модели БАО ПИ2\n");
#endif
#ifdef _RASTR
    fprintf(f1, "_RASTR: подключен учет искажений растра\n");
#else
    fprintf(f1, "ПРА ПО требует данных структурной помехи\n");
#endif

#ifdef _MT_ENABLED
    fprintf(f1, "_MT_ENABLED - параллельная первичная обработка частей кадра\n");
#else
    fprintf(f1, "Последовательная первичная обработка частей кадра\n");
#endif

#ifdef PAR_FPO_INTERNAL
    fprintf(f1, "PAR_FPO_INTERNAL - параметры обработки заданы массивами констант в коде\n");
#else
    fprintf(f1, "Параметры обработки не заданы в коде, а инициализируются из файлов\n");
#endif

#ifndef _PO_ENABLED
    fprintf(f1, "Код ограничен вторичной обработкой\n");
#endif

#ifndef _FK_BAO
    fprintf(f1, "Код не предусматривает режим ФК БАО\n");
#endif

#ifdef _ZLIB_
    fprintf(f1, "_ZLIB_ - код включает функции ZLIB\n");
#endif

#ifdef _IMIT_SBOI
    fprintf(f1, "_IMIT_SBOI - с функциями имитации сбоев\n");
#endif

#ifdef _IMIT_SBOI_F_IK15
    fprintf(f1, "_IMIT_SBOI_F_IK15 - с функциями имитации сбоев ИК-15\n");
#endif

#ifdef _LOC_joinFon
    fprintf(f1, "_LOC_joinFon - обмен граничным фоном между ВМ ПО без посредничества ТО\n");
#endif

#ifdef OLD_NEV_TO
    fprintf(f1, "OLD_NEV_TO - старый вариант расчета невязки в ТО\n");
#endif


#ifdef _PKOOI_O1
    fprintf(f1, "_PKOOI_O1 - код включает функции ПКООИ О1\n");
#endif
#ifdef _PKOOI_O2
    fprintf(f1, "_PKOOI_O2 - код включает функции ПКООИ О2\n");
#endif
#ifdef _PKOOI_O3
    fprintf(f1, "_PKOOI_O3 - код включает функции ПКООИ О3\n");
#endif
#ifdef _PKOOI_CIK
    fprintf(f1, "_PKOOI_CIK - код включает функции компиляции ИК15 и ИК8\n");
#endif
#ifdef _PKOOI_CIM
    fprintf(f1, "_PKOOI_CIM - код включает функции обеспечения интерфейса и библиотеки ЦИМИТ\n");
#endif

#ifdef OLD_BAO_SLI01
    fprintf(f1, "OLD_BAO_SLI01 - старая структура массива И1\n");
#endif

#ifdef RAND_MOD_FON 
    fprintf(f1, "RAND_MOD_FON - с добавлением случайной шумовой составляющей фона\n");
#endif

#ifdef _UP2DATE_IK15 
    fprintf(f1, "_UP2DATE_IK15 - с модификацией ПКООИ для работы по кадрам ИК-15 (ИК-8) с МЦА\n");
#else
    fprintf(f1, "Работа со старым форматом кадров ИК-15 (ИК-8)\n");
#endif

#ifdef _NEW_PNV
    fprintf(f1, "_NEW_PNV - с доработками по Радькову в xko_oph_1_3\n");
#endif

#ifdef _NEW_26
    fprintf(f1, "_NEW_26 - с доработками по Радькову в ОП ОНО\n");
#endif

#ifdef _NEW_JV
    fprintf(f1, "_NEW_JV - с доработками ПРА ОЯВ\n");
#endif

#ifdef _TEST_TIME
    fprintf(f1, "_TEST_TIME - с доработками для контроля времен формирования ТС\n");
#endif

#ifdef MOD_Z2_NGC
    fprintf(f1, "MOD_Z2_NGC - с корректировкой параметров Z2 НГЦ\n");
#endif

#ifdef _NEW_GOSPR
    fprintf(f1, "_NEW_GOSPR - с корректировкой параметров и модификацией ПРА Опред.Госпр.\n");
#endif

    if (film_path)
        fprintf(f1, "\nFilm '%s'\n", film_path);
    if (dcim_path && strlen (dcim_path) > 0)
        fprintf(f1, "\ndcim '%s'\n", dcim_path);
    fprintf(f1, "Date: %s\n", t_str);
#ifdef _SO_10to8
    fprintf(f1, "\nВнимание! Режим эмуляции 8-битового видеосигнала в ИК-15\n");
#ifdef _SO_10to8_prorezh_upk
    fprintf(f1, "Включено прореживание и восстановление кадра УПК\n");
#else
    fprintf(f1, "Не включено прореживание и восстановление кадра УПК\n");
#endif
#endif
    fprintf(f1, "\n----PO----\nNzd=%d, nNs=%d\n", Par_po->Nzd, Par_po->Ns);
//    fprintf(f1, "h_1=%d, nh_2=%d\n", Par_po->h_1, Par_po->h_2);

    fprintf(f1, "\n----TO----\n\nNcan_min=%d\ndTk=%f",
            Par_to->Ncan_min, Par_to->dTk);
    fprintf(f1, "\nNCAN_MIN_NBU=%d", NCAN_MIN_NBU);
    fprintf(f1, "\nLOC_MAX_U10=%d, Npix_drob=%d, Ncmin_loc=%d",
        Par_to->LOC_MAX_U10, Par_to->Npix_drob, Par_to->Ncmin_loc);
    fprintf(f1, "\nWend=%d\nW12per=%d\nW23per=%d\n"
        "\nWsopr[0]=%f\nWsopr[1]=%f\nWsopr[2]=%f\n"
        "\nWprop[0]=%f\nWprop[1]=%f\nWprop[2]=%f\n"
        "\nWzav[0]=%f\nWzav[1]=%f\nWzav[2]=%f\n"
        "\nn2=%lf\nn3=%lf"
        "\nh=%lf",
        Par_to->Wend, Par_to->W12per, Par_to->W23per,
        Par_to->Wsopr[0], Par_to->Wsopr[1], Par_to->Wsopr[2],
        Par_to->Wprop[0], Par_to->Wprop[1], Par_to->Wprop[2],
        Par_to->Wzav[0], Par_to->Wzav[1], Par_to->Wzav[1],
        Par_to->n2, Par_to->n3,
        Par_to->h);

    fprintf(f1, "\nz=%lf"
        "\nc01_min=%lf\nc11_min=%lf\n"
        "\nNpr_max[0]=%d\nNpr_max[1]=%d\nNpr_max[2]=%d\n"
        "\ndstr\nx=(%d, %d, %d)\ny=(%d, %d, %d)\n",
        Par_to->z, Par_to->c01_min, Par_to->c11_min,
        Par_to->Npr_max[0], Par_to->Npr_max[1], Par_to->Npr_max[2],
        Par_to->dstr[0].x, Par_to->dstr[1].x, Par_to->dstr[2].x,
        Par_to->dstr[0].y, Par_to->dstr[1].y, Par_to->dstr[2].y);

    fprintf(f1, "\n\nNmin[0]=%d\nNmin[1]=%d\nNmin[2]=%d\n"
        "\nVmin[0]=%lf\nVmin[1]=%lf\nVmin[2]=%lf\n"
        "\nVmax[0]=%lf\nVmax[1]=%lf\nVmax[2]=%lf\n"
        "\nTmax[0]=%lf\nTmax[1]=%lf\nTmax[2]=%lf\n"
        "\nRmin[0]=%lf\nRmin[1]=%lf\nRmin[2]=%lf\n"
        "\nLRmax[0]=%lf\nLRmax[1]=%lf\nLRmax[2]=%lf\n",
        Par_to->Nmin[0], Par_to->Nmin[1], Par_to->Nmin[2],
        Par_to->Vmin[0], Par_to->Vmin[1], Par_to->Vmin[2],
        Par_to->Vmax[0], Par_to->Vmax[1], Par_to->Vmax[2],
        Par_to->Tmax[0], Par_to->Tmax[1], Par_to->Tmax[2],
        Par_to->Rmin[0], Par_to->Rmin[1], Par_to->Rmin[2],
        Par_to->LRmax[0], Par_to->LRmax[1], Par_to->LRmax[2]);

    fprintf(f1, "\nWpad=%e\ntpad_max=%e\nNev_max=%e\n"
        "Tstr=%e\nTotsch=%e\nK2_pbl=%lf\n",
        Par_to->Wpad, Par_to->tpad_max, Par_to->Nev_max,
        Par_to->Tstr, Par_to->Totsch, Par_com->K2_pbl);
#ifdef _BAO_PI2
    fprintf(f1, "\n----COM----\nd_alfa=%e\nd_beta=%e\nNx_cen=%f\nNy_cen=%f\n",
        Par_com->d_alfa, Par_com->d_beta, Par_com->Nx_cen, Par_com->Ny_cen);
#endif

    OutputDxDyTable(Par_to, f1);

    fprintf(f1, "\n----НГЦ---\nGamma0=%.1f\n", Par_ngc->Gamma[0]);
    fprintf(f1, "a1[0] = %e, a1[1] = %e, a1[2] = %e\n",
        Par_ngc->a1[0], Par_ngc->a1[1], Par_ngc->a1[2]);
    fprintf(f1, "b1[0] = %e, b1[1] = %e, b1[2] = %e\n",
        Par_ngc->b1[0], Par_ngc->b1[1], Par_ngc->b1[2]);
    fprintf(f1, "a1[0] = %e, a2[1] = %e, a2[2] = %e\n",
        Par_ngc->a2[0], Par_ngc->a2[1], Par_ngc->a2[2]);
    fprintf(f1, "b1[0] = %e, b2[1] = %e, b2[2] = %e\n",
        Par_ngc->b2[0], Par_ngc->b2[1], Par_ngc->b2[2]);
    fprintf(f1, "delta[0] = %lf, delta[1] = %lf, delta[2] = %lf, delta[3] = %lf\n",
        Par_ngc->delta[0], Par_ngc->delta[1], Par_ngc->delta[2], Par_ngc->delta[3]);
    fprintf(f1, "it1_z1_h = %lf, it1_h_z2 = %lf, it1_H_z2 = %lf, it2_z2 = %lf, it3_z2 = %lf\n",
        Par_ngc->it1_z1_h, Par_ngc->it1_h_z2, Par_ngc->it1_H_z2, Par_ngc->it2_z2, Par_ngc->it3_z2);

    fclose(f1);
}

void Print_H(sd_t *SD, H_t *H, int Nzo, int Nzs)
{
    int i, j;
#ifdef ZONE_HIST_CAN
    int k;
#endif
#ifdef H_ZONE_STAT
    int pr;
#endif
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Porogi%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Porogi || (f1 = fopen(fname,
            (SD->fout_init.Porogi)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Porogi) {
        SD->fout_init.Porogi = 1;
    }

    fprintf(f1, "\n\nKadr %s, H_Can[i, j] =\n", SD->str_Nk);
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++)
            fprintf(f1, "%d\t", /* H->z[i][j].h,*/ H->z[i][j].k);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\nH[i, j] =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++)
            fprintf(f1, "%d\t", H->z[i][j].h);
        fprintf(f1, "\n");
    }

    fprintf(f1, "\nNBU[i, j] =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++)
            fprintf(f1, "%d\t", (int)SD->NBU[i][j]);
        fprintf(f1, "\n");
    }
#ifdef ZONE_HIST_CAN
#ifdef ZONE_HIST_CAN_MAX
    fprintf(f1, "\nH[i, j].max_k =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++)
            fprintf(f1, "%d\t", (int)H->z[i][j].max_k);
        fprintf(f1, "\n");
    }
#endif
    fprintf(f1, "X1_hist[i, j] =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++) {
            for (k = 0; k < Kn; k++)
                fprintf(f1, "%d:", (int)H->z[i][j].X1hist_can[k]);
            fprintf(f1, "\t");
        }
        fprintf(f1, "\n");
    }
#endif
#ifdef H_ZONE_STAT
    fprintf(f1, "\nd100_MO[i, j] =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++)
            fprintf(f1, "%d\t",  DBL2INT(100 * (H->z[i][j].mato - 341.0)));
        fprintf(f1, "\n");
    }

    fprintf(f1, "\n10Sigm[i, j] =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++)
            fprintf(f1, "%d\t",  DBL2INT(10 * H->z[i][j].sigm));
        fprintf(f1, "\n");
    }
    fprintf(f1, "\nPr_s2s3[i, j] =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++) {
            pr = ((H->z[i][j].X1hist_can[1] + H->z[i][j].X1hist_can[2]) > 300) &&
                (H->z[i][j].X1hist_can[2] > 12) && H->z[i][j].sigm > 8;
            fprintf(f1, " %d", pr);
        }
        fprintf(f1, "\n");
    }
    fprintf(f1, "\nH_Can-H_min-R1_hist[i, j]=X1_hist[i, j] =\n");
    for (i = 0; i < Nzs; i++) {
        for (j = 0; j < Nzo; j++) {
            fprintf(f1, "%d-%d-", H->z[i][j].k, H->z[i][j].min_k);
            for (k = 0; k < Kn; k++)
                fprintf(f1, "%d:", H->z[i][j].R1hist_can[k]);
            fprintf(f1, "=");
            for (k = 0; k < Kn; k++)
                fprintf(f1, "%d:", H->z[i][j].X1hist_can[k]);
            fprintf(f1, "\t");
        }
        fprintf(f1, "\n");
    }
#endif

    fclose(f1);
}

void Print_H_PO(Desc_BM_PO_t *BM_data, int Nzo, char *name_ext)
{
    int i, j;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "H_PO%s_%d_%d.txt", name_ext, BM_data->Num_BM, BM_data->NBM);

    if ((f1 = fopen(fname, (BM_data->cntOUT_PO)? "a+": "w")) == NULL)
        return;

    fprintf(f1, "\nNk %d, H[i][j]\n", BM_data->buf_to_so.Nk);

    for (i = 0; i < BM_data->NUM_ZONE_Y; i++)
    {
        for (j = 0; j < Nzo; j++)
            fprintf(f1, "%d\t", BM_data->buf_so_to.H.z[i][j].h);
        fprintf(f1, "\n");
    }
    fclose(f1);
}


void Print_R1_PO(Desc_BM_PO_t *BM_data, char *name_ext)
{
    int i, i_fr = 0;
    poR1_t *R1 = &BM_data->buf_so_to.R1;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "R1_PO%s_%d_%d.txt", name_ext, BM_data->Num_BM, BM_data->NBM);

    if ((f1 = fopen(fname, (BM_data->cntOUT_PO)? "a+": "w")) == NULL)
        return;

    fprintf(f1, "\nNk %d, R1, n_r %d\n", BM_data->buf_to_so.Nk, R1->n_r);

    fprintf(f1, "  N  N_str  N_otsch  Ampl  N_can\n");

    for (i = 0; i < R1->n_r; i++) {
        if (i && R1->pix[i].y < R1->pix[i - 1].y) {
            i_fr++;
            fprintf(f1, "\nNk %d, fr %d\n", BM_data->buf_to_so.Nk, i_fr);
        }
        fprintf(f1, "\n%4d\t%4d\t%4d\t%4d\t%d",
                i, (int)R1->pix[i].y, (int)R1->pix[i].x, (int)R1->pix[i].Af_i, (int)R1->pix[i].n);
    }
    fprintf(f1, "\n");
    for (i = 0; i < MAX_FRAGM_FKP4; ++i) {
	    fprintf(f1, "%d\t", R1->fr_n_r[i]);
    }
    fprintf(f1, "\n");
    fclose(f1);
}

void Print_R1_RASTR(Desc_BM_PO_t *BM_data, poR1_t *R1, int n, int Nu)
{
    int i;
    FILE *f1;
    char fname[64];

    snprintf(fname, 64, "R1_R%c/BM%d-%d_k%d_f%d_n%d.txt", LETTER_TINF(BM_data->Tip_inf),
        BM_data->Num_BM, BM_data->NBM, BM_data->buf_to_so.Nk, BM_data->i_fr, n);

    if ((f1 = fopen(fname, "w")) == NULL)
        return;

    fprintf(f1, "\nNk %d, n %d, n_r %d, Nu %d\n", BM_data->buf_to_so.Nk, n, R1->n_r, Nu);

    fprintf(f1, "  N  N_str  N_otsch  Ampl  N_can\n");

    for (i = 0; i < R1->n_r; i++) {
        fprintf(f1, "\n%4d\t%4d\t%4d\t%4d\t%d",
                i, (int)R1->pix[i].y, (int)R1->pix[i].x, (int)R1->pix[i].Af_i, (int)R1->pix[i].n);
    }
    fprintf(f1, "\n");
    fclose(f1);
}

void Print_R1_ONO(R1_t *R1, int Nk, int tip)
{
    int i, i_fr = 0;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, (!tip)?"R1_s.txt":"R1_u.txt");

    if ((f1 = fopen(fname, "a+")) == NULL)
        return;

    fprintf(f1, "\nNk %d, R1, n_r %d\n", Nk, R1->n_r);

    fprintf(f1, "  N  N_str  N_otsch  Ampl  N_can\n");

    for (i = 0; i < R1->n_r; i++) {
        if (i && R1->pix[i].y < R1->pix[i - 1].y) {
            i_fr++;
            fprintf(f1, "\nNk %d, fr %d\n", Nk, i_fr);
        }
        fprintf(f1, "\n%4d\t%4d\t%4d\t%4d\t%d",
                i, (int)R1->pix[i].y, (int)R1->pix[i].x, (int)R1->pix[i].Af_i, (int)R1->pix[i].n);
    }
    fprintf(f1, "\n");
    for (i = 0; i < MAX_FRAGM_FKP4; ++i) {
	    fprintf(f1, "%d\t", R1->fr_n_r[i]);
    }
    fprintf(f1, "\n");
    fclose(f1);
}

void Print_sr_SDV(sd_t *SD, par_com_t *Par_com)
{
    int i, j; //del;
    sdv_data_t *sdv = &SD->sdv;
    int num_fr = 1, i_fr, m, n, m1, n1;
    FILE *f1 = NULL;
    char fname[24];

    snprintf(fname, 24, "Sr_SDV%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Sr_SDV || (f1 = fopen(fname,
            (SD->fout_init.Sr_SDV)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Sr_SDV) {
        SD->fout_init.Sr_SDV = 1;
    }

    fprintf(f1, "\nNk=%s\n", SD->str_Nk);
//    fprintf(f1, "\nt_p=%f\tt_or=%f\n", SD->t_p, SD->t_or);
    fprintf(f1, "\nt_p=%d mls\tt_or=%d mls\n",
        DBL2INT(SD->t_p * 1000), DBL2INT(SD->t_or * 1000));

    if (SD->Tip_inf == FKP4_TINF)
        num_fr = MAX_FRAGM_FKP4;

  for (i_fr = 0; i_fr < num_fr; i_fr ++) {
    if (SD->Tip_inf == FKP4_TINF)
        for (m = 0; m < Par_com->par_kadr.Nzs; m++)
            for (n = 0; n < Par_com->par_kadr.Nzo; n++) {
                m1 = m + Par_com->par_kadr.Nzs * ((i_fr + 1) / 3);
                n1 = n + Par_com->par_kadr.Nzo * ((i_fr + 1) % 3);
                sdv->delta_i[m][n]= sdv->delta_i[m1][n1];
                sdv->delta_j[m][n]= sdv->delta_j[m1][n1];
                sdv->Pz[m * Nzo_max + n] = sdv->Pz[m1 * Nzo_max + n1];
            }

    fprintf(f1, "\nPz[i][j]\n");
    for (i = 0; i < Par_com->par_kadr.Nzs; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++)
            fprintf(f1, "%d\t", (int)sdv->Pz[i * Nzo_max + j]);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\ndelta_i[i][j]\n");
    for (i = 0; i < Par_com->par_kadr.Nzs; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++) {
            fprintf(f1, "%.6f\t", sdv->delta_i[i][j]);
/*            del = DBL2INT(sdv->delta_i[i][j] * 1000000 + 0.5);
            if (del < 0) {
                fprintf(f1, "-");
                del = -del;
            }
            fprintf(f1, "0.%.6d\t", del);
*/        }
        fprintf(f1, "\n");
    }
    fprintf(f1, "\ndelta_j[i][j]\n");
    for (i = 0; i < Par_com->par_kadr.Nzs; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++) {
            fprintf(f1, "%.6f\t", sdv->delta_j[i][j]);
/*            del = DBL2INT(sdv->delta_j[i][j] * 1000000 + 0.5);
            if (del < 0) {
                fprintf(f1, "-");
                del = -del;
            }
            fprintf(f1, "0.%.6d\t", del);
*/        }
        fprintf(f1, "\n");
    }
  }
    fclose(f1);
}

#if 0
void Print_sr_SDV_Lesiv(sd_t *SD, par_com_t *Par_com,
        fcoor_t *Rka, fcoor_t *Vka, fcoor_t *Omega_KA, float *G)
{
    int i, j;
    FILE *f1;
    char fname[24];
    double d_i, d_j;

    snprintf(fname, 24, "Sr_SDV%s.txt", SD->name_ext);
    if (!SD->fout_ctrl.Sr_SDV || (f1 = fopen(fname,
            (SD->fout_init.Sr_SDV)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Sr_SDV) {
        SD->fout_init.Sr_SDV = 1;
    }
    fprintf(f1, "\nNk=%s\n", SD->str_Nk);
   fprintf(f1, "\nTk=%f \nRka=\n%f\t%f\t%f\n",
        SD->Tk, Rka->X, Rka->Y, Rka->Z);
   fprintf(f1, "\nVka=\n%f\t%f\t%f\n",
         Vka->X, Vka->Y, Vka->Z);
   fprintf(f1, "\n Omega_KA=\n%e\t%e\t%e\n",
         Omega_KA->X, Omega_KA->Y, Omega_KA->Z);

   fprintf(f1, "\nG[3][3]\n");
   for (i = 0;i < 3;i++)
   { fprintf(f1, "\n");
        for (j = 0;j < 3;j++)
   fprintf(f1, "%f\t", G[i * 3 + j]);
   }

    fprintf(f1, "\n\nt_p=%d mls\tt_or=%d mls\n",
        DBL2INT(SD->t_p * 1000), DBL2INT(SD->t_or * 1000));

    fprintf(f1, "\nalfa_pr[i][j]\n");
    for (i = 0; i < Nzs_max; i++) {
        for (j = 0; j < Nzo_max; j++)
            fprintf(f1, "%f\t", SD->alfa_pr[i][j]);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\nbeta_pr[i][j]\n");
    for (i = 0; i < Nzs_max; i++) {
        for (j = 0; j < Nzo_max; j++)
            fprintf(f1, "%f\t", SD->beta_pr[i][j]);
        fprintf(f1, "\n");
    }

    fprintf(f1, "\ndelta_i[i][j]\n", SD->str_Nk);
    for (i = 0; i < Par_com->Nzs; i++)
    {
        for (j = 0; j < Par_com->Nzo; j++)
            fprintf(f1, "%f\t", SD->sdv.delta_i[i][j]);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\ndelta_j[i][j]\n");
    for (i = 0; i < Par_com->Nzs; i++)
    {
        for (j = 0; j < Par_com->Nzo; j++)
            fprintf(f1, "%f\t", SD->sdv.delta_j[i][j]);
        fprintf(f1, "\n");
    }


    d_j=  SD->d_j[i][j]*0.9-SD->sdv.delta_j[i][j];
    fprintf(f1, "\nd_i[i][j] накопленный d_i=d_i*c1-delta_i\n");
    for (i = 0; i < Par_com->Nzs; i++)
    {
        for (j = 0; j < Par_com->Nzo; j++) {
        if(SD->Nk!=10) d_i=  SD->d_i[i][j]*0.9-SD->sdv.delta_i[i][j];
        else   d_i=  SD->d_i[i][j];
            fprintf(f1, "%f\t", d_i); }
        fprintf(f1, "\n");
    }
    fprintf(f1, "\nd_j[i][j] накопленный d_j=d_j*c1-delta_j\n");
    for (i = 0; i < Par_com->Nzs; i++)
    {
        for (j = 0; j < Par_com->Nzo; j++){
        if(SD->Nk!=10) d_j=  SD->d_j[i][j]*0.9-SD->sdv.delta_j[i][j];
        else   d_j=  SD->d_j[i][j];
            fprintf(f1, "%f\t", d_j); }
        fprintf(f1, "\n");
    }
/*        fprintf(f1, "\ndelta_ti[i][j]\n", SD->str_Nk);
    for (i = 0; i < Par_com->Nzs; i++)
    {
        for (j = 0; j < Par_com->Nzo; j++)
            fprintf(f1, "%f\t", SD->delta_ti[i][j]);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\ndelta_tj[i][j]\n");
    for (i = 0; i < Par_com->Nzs; i++)
    {
        for (j = 0; j < Par_com->Nzo; j++)
            fprintf(f1, "%f\t", SD->delta_tj[i][j]);
        fprintf(f1, "\n");
    }  */
    fclose(f1);
}
#endif

void Print_SDV_PO(Desc_BM_PO_t *BM_data, char *name_ext, par_com_t *Par_com)
{
    int i, j;
    FILE *f1;
    char fname[24];

    snprintf(fname, 24, "Sr_SDV_PO%s_%d_%d.txt", name_ext, BM_data->Num_BM, BM_data->NBM);

    if ((f1 = fopen(fname, (BM_data->cntOUT_PO)? "a+": "w")) == NULL)
        return;

    fprintf(f1, "\nNk %d\n\nd_i[i][j]\n", BM_data->buf_to_so.Nk);
    for (i = BM_data->BEG_ZONE_Y; i < BM_data->BEG_ZONE_Y + BM_data->NUM_ZONE_Y; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++)
            fprintf(f1, "%lf\t",BM_data->d_i[i][j]);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\nd_j[i][j]\n");
    for (i = BM_data->BEG_ZONE_Y; i < BM_data->BEG_ZONE_Y + BM_data->NUM_ZONE_Y; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++)
            fprintf(f1, "%lf\t",BM_data->d_j[i][j]);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\ndelta_ti[i][j]\n");
    for (i = BM_data->BEG_ZONE_Y; i < BM_data->BEG_ZONE_Y + BM_data->NUM_ZONE_Y; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++)
            fprintf(f1, "%d\t", BM_data->kdelta_ti[i][j]);
        fprintf(f1, "\n");
    }
    fprintf(f1, "\ndelta_tj[i][j]\n");
    for (i = BM_data->BEG_ZONE_Y; i < BM_data->BEG_ZONE_Y + BM_data->NUM_ZONE_Y; i++) {
        for (j = 0; j < Par_com->par_kadr.Nzo; j++)
            fprintf(f1, "%d\t", BM_data->kdelta_tj[i][j]);
        fprintf(f1, "\n");
    }

    fclose(f1);
}

#define MAX_OUT_NGC 9
int nn_z[MAX_OUT_NGC + 1];

void Print_K1M(sd_t *SD, int Nrm, int K12, K1M_t *K1M)
{
    FILE *f;
    char str1[8], str2[4], name1[20], name2[20], name3[20], name4[20];
    char name5[20];
    char name6[20];
    int i, k, Nzk, np_z;

    if (!SD->fout_ctrl.NGC)
        return;

    snprintf(name1, 20, "NGC%s.xls", SD->name_ext);
    snprintf(name2, 20, "k1m%s.xls", SD->name_ext);
    snprintf(name3, 20, "Z%s.xls", SD->name_ext);
    snprintf(name4, 20, "R%s.xls", SD->name_ext);
    snprintf(name5, 20, "Gistogram%s.xls", SD->name_ext);
    snprintf(name6, 20, "Kappa%s.xls", SD->name_ext);

    if (!SD->fout_init.NGC) {
        SD->fout_init.NGC = 1;
        f = fopen("nn_z.txt", "r");
        if (f == NULL)
        {
            nn_z[0] = 0;
        } else {
            fscanf(f, "%d", &nn_z[0]);
            if (nn_z[0] > MAX_OUT_NGC) nn_z[0] = MAX_OUT_NGC;
            for (i = 1; i <= nn_z[0]; i++)
                fscanf(f, "%d", &nn_z[i]);
            fclose(f);
        }

        for (i = 1; i < nn_z[0]; i++)
            for (k = 1; k <= nn_z[0] - i; k++) {
                if (nn_z[k + 1] < nn_z[k]) {
                    Nzk = nn_z[k];
                    nn_z[k] = nn_z[k + 1];
                    nn_z[k + 1] = Nzk;
                }
            }

        f = fopen(name1, "w");
      if (f != NULL) {
        fprintf(f, "Nk\tNzk\tNtr\tpc\tkc\ttn\ttc\tn_min\tn_max\tn_b\tit\tz1\t");
        for(k = 0; k < Kn; k++)
			fprintf(f, "rf[%d]\t", k);

		for (i = 0; i < 10; i++) {
            strcpy(str1, "TR[");
            snprintf(str2, 4, "%d", i);
            strcat(str1, str2);
            strcat(str1, "]");
            fprintf(f, " %s\t", str1);
        }
        fprintf(f, "\n");
        fclose(f);
      }

        f = fopen(name2, "w");
      if (f != NULL) {
        fprintf(f, "Nk\tNzk\tkb\tpg\tS\tkc\tkappa\tZt\tn_otm_0\n");
        fclose(f);
      }

        f = fopen(name3, "w");
      if (f != NULL) {
        fprintf(f, "Nk\tNzk");
        for (i = 0; i < K12; i++) {
            strcpy(str1, "Z[");
            snprintf(str2, 4, "%d", i);
            strcat(str1, str2);
            strcat(str1, "]");
            fprintf(f, "\t %s", str1);
        }
        fprintf(f, "\n");
        fclose(f);
      }

        f = fopen(name4, "w");
      if (f != NULL) {
        fprintf(f, "Nk\tNzk\t");
        for (i = 0;i < K12;i++) {
            strcpy(str1, "R[");
            snprintf(str2, 4, "%d", i);
            strcat(str1, str2);
            strcat(str1, "]");
            fprintf(f, "%s\t", str1);
        }
        fprintf(f, "\n");
        fclose(f);
      }

	   f = fopen(name5, "w");
      if (f != NULL) {
        fprintf(f, "Nk\tn_z\tOtm/Tr\tnum\t");
        for (i = 0; i < Kn; i++) {
            strcpy(str1, "Kn[");
            snprintf(str2, 4, "%d", i);
            strcat(str1, str2);
            strcat(str1, "]");
            fprintf(f, "%s\t", str1);
        }
        fprintf(f, "\n");
        fclose(f);
      }
	   f = fopen(name6, "w");
      if (f != NULL) {
        fprintf(f, "Nk\tn_z\tKappa\n");
        fclose(f);
      }
    }

    f = fopen(name1, "a+");
  if (f != NULL) {
    for (Nzk = 0; Nzk < Nrm; Nzk++)
        if (K1M[Nzk].pp != 0) {
            fprintf(f, "%s\t%d\t%d\t%d\t%d\t%.2lf\t%.2lf\t%d\t%d\t%d\t%d_%d_%d_%d_%d\t%lf\t",
                SD->str_Nk, (Nzk + 1), K1M[Nzk].NTR, K1M[Nzk].pc,
                K1M[Nzk].kc, K1M[Nzk].tn,
                K1M[Nzk].tc, K1M[Nzk].n_min, K1M[Nzk].n_max,
                K1M[Nzk].TN_z.n_b_z, K1M[Nzk].it, K1M[Nzk].tip_obr[0], K1M[Nzk].tip_obr[1],
                    K1M[Nzk].tip_obr[2], K1M[Nzk].tip_obr[3], K1M[Nzk].z1);
			for(k = 0; k < Kn; k++)
				fprintf(f, "%lf\t", K1M[Nzk].f[k]);

            if (K1M[Nzk].TN_z.n_b_z >= 1) {
                for (k = 0; k < K1M[Nzk].TN_z.n_b_z; k++)
                    fprintf(f, "%d\t", K1M[Nzk].TN_z.par[k].N);
            }
            fprintf(f, "\n");
        }
    fclose(f);
  }

    f = fopen(name2, "a+");
  if (f != NULL) {
    Nzk = 0; np_z = 1;
    while ((Nzk < Nrm) && (np_z <= nn_z[0])) {
        Nzk = nn_z[np_z] - 1;
        fprintf(f, " %s\t%d\t%d\t%d\t%.3lf\t%d\t%.3lf\t%.3lf\n",
                SD->str_Nk, (Nzk + 1), K1M[Nzk].kb, K1M[Nzk].pg, K1M[Nzk].S,
                K1M[Nzk].kc, K1M[Nzk].kappa, K1M[Nzk].Z0);
        np_z++;
    }
    fclose(f);
  }

    f = fopen(name3, "a+");
  if (f != NULL) {
    Nzk = 0; np_z = 1;
    while ((Nzk < Nrm) && (np_z <= nn_z[0])) {
        Nzk = nn_z[np_z] - 1;
        fprintf(f, "  %s\t  %d", SD->str_Nk, (Nzk + 1));
        for (i = 0;i < K12;i++)
            fprintf(f, "\t%lf", K1M[Nzk].Z[i]);
        fprintf(f, "\n");
        np_z++;
    }
    fclose(f);
  }

    f = fopen(name4, "a+");
  if (f != NULL) {
    Nzk = 0; np_z = 1;
    while ((Nzk < Nrm) && (np_z <= nn_z[0])) {
        Nzk = nn_z[np_z] - 1;
        fprintf(f, "  %s\t  %d", SD->str_Nk, (Nzk + 1));
        for (i = 0;i < K12;i++)
            fprintf(f, "\t%d", K1M[Nzk].R[i]);
        fprintf(f, "\n");

        np_z++;
    }
    fclose(f);
  }
    f = fopen(name5, "a+");
    if (f != NULL) {
        Nzk = 0;
        while (Nzk < Nrm) {
			if (K1M[Nzk].n_K2) {
                fprintf(f, "%s\t%d\tU10\t%d", SD->str_Nk, Nzk + 1, K1M[Nzk].n_K2);
                for (i = 0; i < Kn; i++)
                    fprintf(f, "\t%d", K1M[Nzk].hist_can_U10.cnt[i]);
                fprintf(f, "\n");
            }
#ifdef HIST_CAN_TO
            if (K1M[Nzk].n_M32) {
                fprintf(f, "%s\t%d\tM32\t%d", SD->str_Nk, Nzk + 1, K1M[Nzk].n_M32);
                for (i = 0; i < Kn; i++)
                    fprintf(f, "\t%d", K1M[Nzk].hist_can_M32.cnt[i]);
                fprintf(f, "\n");
            }
#endif
            Nzk++;
        }
        fclose(f);
      }
    f = fopen(name6, "a+");
  if (f != NULL) {
    for (Nzk = 0; Nzk < Nrm; Nzk++)
        if (K1M[Nzk].pg != 0) {
            fprintf(f, "%s\t%d\t%f\n",
                SD->str_Nk, (Nzk + 1), K1M[Nzk].kappa);
        }
    fclose(f);
  }
}

void doc_rez_M33(sd_ob_t *SD_ob, M_33_t *buf_m33, int N_k)
{
    int i;

    for (i = 0; i < N_k; i++)
        Print_M33(SD_ob, &buf_m33[i], i);
}

short PreobrPsi(
#ifdef OLD_BAO_SLI01
    unsigned
#endif
    short Psi)
{
#ifdef OLD_BAO_SLI01
    return SIGN_PSI(Psi) *(double)MOD_PSI(Psi);
#else
    return Psi;
#endif
}

void Print_i16(sd_ob_t *SD_ob, par_com_t *par_com_upk)
{
    CBK_i16_t *CBK_i16 = &SD_ob->cbk_i16;
	short Psi_y_kod, Psi_z_kod;
	float Psi_y, Psi_z, alfa_lvu = 0, beta_lvu = 0;
    FILE *f1;


    if (!SD_ob->fout_ctrl.CBK_i16 || (f1 = fopen("cbk_i16.xls",
            (SD_ob->fout_init.CBK_i16)? "a+": "w")) == NULL)
        return;

    if (!SD_ob->fout_init.CBK_i16) {
        SD_ob->fout_init.CBK_i16 = 1;
		fprintf(f1, "Nk\tD\tM\tY\tH\tm\ts\tRastr\tPsopr"
            "\tPsi_y_kod\tPsi_z_kod\tPsi_y\tPsi_z\tiF\tjF\talfa_lvu\tbeta_lvu\n");
	}

	Psi_y_kod = PreobrPsi(CBK_i16->Psi_y);
	Psi_z_kod = PreobrPsi(CBK_i16->Psi_z);
	Psi_y = RAD_IN_PSI * Psi_y_kod;
	Psi_z = RAD_IN_PSI * Psi_z_kod;

	if (CBK_i16->PS == 0) {
		alfa_lvu = atan((CBK_i16->jFMR - par_com_upk->j0) * par_com_upk->dj);
		beta_lvu = atan((CBK_i16->iFMR - par_com_upk->i0) * par_com_upk->di * cos(alfa_lvu));
		alfa_lvu *= obr_GRADr;
		beta_lvu *= obr_GRADr;
	}

	fprintf(f1, "%i\t%i\t%i\t%i\t%i\t%i\t%i\t%i\t%i\t%i\t%i\t%f\t%f\t%i\t%i\t%f\t%f\n",
        SD_ob->Nk, (int)CBK_i16->t_p.dayUTC, (int)CBK_i16->t_p.mesUTC, (int)CBK_i16->t_p.godUTC,
        (int)((CBK_i16->t_p.ch1UTC << 4) + CBK_i16->t_p.ch2UTC), (int)CBK_i16->t_p.minUTC,
        (int)CBK_i16->t_p.secUTC, (int)CBK_i16->RR, (int)CBK_i16->PS,
        (int)Psi_y_kod, (int)Psi_z_kod, Psi_y, Psi_z, (int)CBK_i16->iFMR, (int)CBK_i16->jFMR,
         alfa_lvu, beta_lvu);

    fclose(f1);
}

#ifdef _FORM_IK15

void
Print_szhat_kadr(int Nk, short *X, int Nx, int Ny, int p, int *Mksa)
{
    int i;
    FILE *f2;
    short zero_buf[Nx_max];
    char name[256], nk[16];

    memset(zero_buf, 0, sizeof (zero_buf));

    if (p==0)
       strcpy(name, "./inSZHAT/kdr");
    else
       strcpy(name, "./outSZHAT/kdr");

    (void) sprintf(nk, "%04d.bin", Nk);
    strcat(name, nk);

    if ((f2 = fopen(name, "wb")) != NULL) {
        if (Mksa) {
            for (i = 0; i < Ny; i++) {
                fwrite(X + Nx * i, sizeof (short), Mksa[i], f2);
                if (Mksa[i] < Nx)
                    fwrite(zero_buf, sizeof (short), Nx - Mksa[i], f2);
            }
        } else {
            fwrite(X, sizeof (short), Nx * Ny, f2);
        }
        fclose(f2);
    }
}
//******************************************************************************

void PrintMChI(par_inter_t *Par_inter,
#ifndef _UP2DATE_IK15
    MChI_t
#else
    MChI_f_t
#endif
    *MChI){
int j;
FILE *f1;
double t;
    f1= fopen("prom_ik15.txt","a+");
        fprintf(f1, "\n****MChI****\n");

        for(j=0; j < Par_inter->N4s; j++){
        fprintf(f1, "Y=%d M=%d D=%d\n",MChI[j].T_sev.Y,MChI[j].T_sev.M,MChI[j].T_sev.D);
        fprintf(f1, "h=%d m=%d s=%f\n",MChI[j].T_sev.h,MChI[j].T_sev.m,MChI[j].T_sev.s);

        t = kds2000(&MChI[j].T_sev);
        fprintf(f1, "t=%f\n",t);

        fprintf(f1, "Coor_KA=\n%f\t%f\t%f\n",
                MChI[j].Coor_KA.X,MChI[j].Coor_KA.Y,MChI[j].Coor_KA.Z);  //
        fprintf(f1, "Coor_VKA\n=%f\t%f\t%f\n",
                MChI[j].Coor_VKA.X,MChI[j].Coor_VKA.Y,MChI[j].Coor_VKA.Z);  //
        fprintf(f1, "sm=%f\n",MChI[j].sm);
        fprintf(f1, "Coor_S=\n%f\t%f\t%f\n",
                MChI[j].Coor_S.X,MChI[j].Coor_S.Y,MChI[j].Coor_S.Z);
        fprintf(f1, "Coor_M=\n%f\t%f\t%f\n",
                MChI[j].Coor_M.X,MChI[j].Coor_M.Y,MChI[j].Coor_M.Z);
        fprintf(f1, "Coor_Om=\n%e\t%e\t%e\n",
                MChI[j].Coor_Om.X,MChI[j].Coor_Om.Y,MChI[j].Coor_Om.Z);
       /* fprintf(f1, "PSR=%d\n",MChI[j].PSR);
        fprintf(f1, "Psi_Y=%lf\n",MChI[j].Psi_Y);
        fprintf(f1, "Psi_Z=%lf\n",MChI[j].Psi_Z);
        fprintf(f1, "PUupk=%d\n",MChI[j].PUupk);
        fprintf(f1, "iFR=%d\n",MChI[j].iFR);
        fprintf(f1, "jFR=%d\n",MChI[j].jFR);
        fprintf(f1, "PFupk=%d\n",MChI[j].PFupk);*/
        fprintf(f1, "Coor_Sigma=\n%e\t%e\t%e\n",
                MChI[j].Coor_Sigma.X,MChI[j].Coor_Sigma.Y,MChI[j].Coor_Sigma.Z);
        fprintf(f1, "PR=%d\n",MChI[j].PR);
        }
fclose(f1);
 }

//******************************************************************************

void PrintOK(par_inter_t *Par_inter, OK_t *OK){
int j;
FILE *f1;

    f1= fopen("prom_ik15.txt","a+");
        fprintf(f1, "\n****OK****\n");

        for(j=0; j < Par_inter->N4s; j++){
      fprintf(f1, "p_ik15=%d\n",OK[j].p_ik15);
      fprintf(f1, "spk_on=%d\n",OK[j].spk_on);
      fprintf(f1, "upk_on=%d\n",OK[j].upk_on);
      fprintf(f1, "fkp4_on=%d\n",OK[j].fkp4_on);

      fprintf(f1, "p_szk_op=%d\n",OK[j].p_szk_op);
      fprintf(f1, "p_szk_cl=%d\n",OK[j].p_szk_cl);

      fprintf(f1, "p_per2=%d\n",OK[j].p_per2);
      fprintf(f1, "p_per1=%d\n",OK[j].p_per1);
    /*  fprintf(f1, "z_ug_per2=%d\n",OK[j].z_ug_per2);
      fprintf(f1, "z_ug_per1=%d\n",OK[j].z_ug_per1);

 */     fprintf(f1, "t_ug_per1=%d\n",OK[j].t_ug_per1);
      fprintf(f1, "t_ug_per2=%d\n",OK[j].t_ug_per2);
        }
fclose(f1);
 }
//******************************************************************************

void PrintSIS_M(par_inter_t *Par_inter, sis_bao_v_t *SIS_M){
int i, j, m;
FILE *f1;
double t;
    f1= fopen("prom_ik15.txt","a+");
        fprintf(f1, "\n****SIS_M****\n");
/*
typedef struct
{
    int Nsis;
    struct _par_sis_v {
        int Ns, Nom_s;
        T_sev_t T_sev;
        struct _par_s{
            unsigned char c;
            int t;
            short dt;
            int YY, XX;
        }
        par_s[Ns_max];
    }
    par_sis_v[Nsis_max];
}
sis_bao_v_t;
*/

        for(m = 0; m < Par_inter->N_inter; m++){

                if(Par_inter->par_s[m].p_pr[13] == 1){
                fprintf(f1, "Nsis=%d\n",SIS_M[m].Nsis);
                for(j=0; j< SIS_M[m].Nsis; j++){
                fprintf(f1, "Ns=%d\n",SIS_M[m].par_sis_v[j].Ns);
                fprintf(f1, "Nom_s=%d\n",SIS_M[m].par_sis_v[j].Nom_s);
        fprintf(f1, "Y=%d M=%d D=%d\n",SIS_M[m].par_sis_v[j].T_sev.Y,SIS_M[m].par_sis_v[j].T_sev.M,SIS_M[m].par_sis_v[j].T_sev.D);
        fprintf(f1, "h=%d m=%d s=%f\n",SIS_M[m].par_sis_v[j].T_sev.h,SIS_M[m].par_sis_v[j].T_sev.m,SIS_M[m].par_sis_v[j].T_sev.s);

        t = kds2000(&SIS_M[m].par_sis_v[j].T_sev);
        fprintf(f1, "t=%f\n",t);
                for(i=0; i< Ns_max; i++){
                fprintf(f1, "c=%c\n",SIS_M[m].par_sis_v[j].par_s[i].cl);
                fprintf(f1, "t=%d\n",SIS_M[m].par_sis_v[j].par_s[i].t);
                fprintf(f1, "dt=%d\n",SIS_M[m].par_sis_v[j].par_s[i].dt);
                fprintf(f1, "XX=%d\n",SIS_M[m].par_sis_v[j].par_s[i].XX);
                fprintf(f1, "YY=%d\n",SIS_M[m].par_sis_v[j].par_s[i].YY);
                }

                        }
         }
        }

fclose(f1);
 }
//******************************************************************************

 void PrintPar_inter(par_inter_t *Par_inter){
int i, j;
FILE *f1;

    f1= fopen("prom_ik15.txt","a+");

        fprintf(f1, "\n****Par_inter ****\n");

      fprintf(f1, "N_inter=%d\tN4s=%d\n",Par_inter->N_inter,Par_inter->N4s);
      fprintf(f1, "N1_4[0]=%d\tN1_4[1]=%d\n",Par_inter->N1_4[0],Par_inter->N1_4[1]);
        for(j=0; j < Par_inter->N_inter; j++){
      fprintf(f1, "\nN4=%d\n",Par_inter->par_s[j].N4);
      fprintf(f1, "t_n=%d\n",Par_inter->par_s[j].t_n);
      fprintf(f1, "t_k=%d\n",Par_inter->par_s[j].t_k);
      fprintf(f1, "Nstr_int=%d\n",Par_inter->par_s[j].Nstr_int);
      fprintf(f1, "p_tip=%d\n",Par_inter->par_s[j].p_tip);
      fprintf(f1, "p_pr=\n");
        for(i=0; i < 25; i++)
      fprintf(f1, "%d ",Par_inter->par_s[j].p_pr[i]);
        }
fclose(f1);
 }

void print_M_VIX(sd_ob_t *SD, M_VIX_t *M_VIX, int p)
{ FILE *f1;
   int i, j;
   char name[256], nk[16];

    if(p==0)
       strcpy(name, "./inM_VIX/in");
     else
       strcpy(name, "./outM_VIX/out");

    (void) sprintf(nk, "%04d", SD->Nk);
    strcat(name, nk);
    strcat(name, ".xls");
    memcpy(name + strlen(name) - 4 - strlen(nk), nk, strlen(nk));

    f1 = fopen(name, "w");
      fprintf(f1,"Tsut[0]\tTsut[1]\n%d\t%d", (int)M_VIX->Nsut, M_VIX->Tsut_mls);

        fprintf(f1,"\npar_or\n");
         fprintf(f1,"nz_tsut[0]\tnz_tsut[1]\t");
         for(j = 0; j < 9; j++) fprintf(f1,"M1_p[%d]\t", j);
//         for(j = 0; j < 6; j++) fprintf(f1,"dM[%d]\t", j);

         fprintf(f1,"\n%d\t%d\t",
              M_VIX->par_or.nz_tsut[0], M_VIX->par_or.nz_tsut[1]);
         for(j = 0; j < 9; j++) fprintf(f1,"%f\t", M_VIX->par_or.M1_p[j]);
//         for(j = 0; j < 6; j++) fprintf(f1,"%d\t", M_VIX->par_or.dM[j]);

      for(i = 0; i < 2; i++)
        {fprintf(f1,"\npar_KA[%d]\n", i);
         fprintf(f1,"nz_tsut[0]\tnz_tsut[1]\t");
         for(j = 0; j < 3; j++) fprintf(f1,"Coor_KA[%d]\t", j);
         for(j = 0; j < 3; j++) fprintf(f1,"V_KA[%d]\t", j);
         for(j = 0; j < 3; j++) fprintf(f1,"sko_KA[%d]\t", j);

         fprintf(f1,"\n%d\t%d\t",
              M_VIX->par_KA[i].nz_tsut[0], M_VIX->par_KA[i].nz_tsut[1]);
         fprintf(f1,"%f\t", M_VIX->par_KA[i].Coor_KA.X);
         fprintf(f1,"%f\t", M_VIX->par_KA[i].Coor_KA.Y);
         fprintf(f1,"%f\t", M_VIX->par_KA[i].Coor_KA.Z);

         fprintf(f1,"%f\t", M_VIX->par_KA[i].V_KA.X);
         fprintf(f1,"%f\t", M_VIX->par_KA[i].V_KA.Y);
         fprintf(f1,"%f\t", M_VIX->par_KA[i].V_KA.Z);

         fprintf(f1,"%f\t", M_VIX->par_KA[i].sko_KA.X);
         fprintf(f1,"%f\t", M_VIX->par_KA[i].sko_KA.Y);
         fprintf(f1,"%f\t", M_VIX->par_KA[i].sko_KA.Z);
        }

       fprintf(f1,"\nKS_SLI\t%d", M_VIX->KS_SLI);
       fprintf(f1,"\nZag_BS[0]\t%d\tZag_BS[1]\t%d",
               M_VIX->zag_BS[0], M_VIX->zag_BS[1]);
       fprintf(f1,"\nKS_BS\t%d", M_VIX->KS_BS);

//       fprintf(f1,"\nSLI_BKOI\t");
//       for(j = 0; j < 12; j++) fprintf(f1,"%d\t", M_VIX->SLI_BKOI[j]);

       fprintf(f1,"\nFK\t%d", M_VIX->FK_SPK);

       fprintf(f1,"\nKS_BKOI\t%d\t", M_VIX->KS_BKOI);
       fprintf(f1,"\nZag_R1s\t%d\t", M_VIX->ZagR1s);
       fprintf(f1,"\nKS_R1s\t%d\t", M_VIX->KS_R1s);
       fprintf(f1,"\nKS_R1u\t%d\t", M_VIX->KS_R1u);

       fprintf(f1,"\nFK1\t%d", M_VIX->FK_UPK);

    fclose(f1);

}

#endif

#ifdef _MultiCore
//#define fprintf mem_fprintf
#endif

void
print_Buf_sli_p(sd_ob_t *SD, buf_sli_p_t *buf_sli_p)
{
	int i, Nk = SD->Nk;
	char fname[24], Tsev[32];
	FILE *f1;


    snprintf(fname, 24, "buf_sli_p.xls");
    if (!SD->fout_ctrl.Sli_p || (f1 = fopen(fname,
            (SD->fout_init.Sli_p)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Sli_p) {
        SD->fout_init.Sli_p = 1;
        fprintf(f1,"Nk\tTk\tTs\tTsev\tCoor_KA.X\tCoor_KA.Y\tCoor_KA.Z\tV_KA.X\tV_KA.Y\tV_KA.Z\t"
				"sko_KA.X\tsko_KA.Y\tsko_KA.Z\tP_ASN\t");
	    for(i = 0; i < 9; i++)
			fprintf(f1, "M[%d]\t", i);
	    fprintf(f1,"Omega_KA.X\tOmega_KA.Y\tOmega_KA.Z\tS0\t");
	    for(i = 0; i < 9; i++)
			fprintf(f1, "K[%d]\t", i);
	    fprintf(f1,"p_vosst\n");
    }

	(void) snprintf(Tsev, 32, "%04d.%02d.%02d.%02d:%02d:%05.3lf",
        buf_sli_p->par_m_sli_p.T_sev.Y, buf_sli_p->par_m_sli_p.T_sev.M, buf_sli_p->par_m_sli_p.T_sev.D,
        buf_sli_p->par_m_sli_p.T_sev.h, buf_sli_p->par_m_sli_p.T_sev.m, buf_sli_p->par_m_sli_p.T_sev.s);

	fprintf(f1,"%d\t%lf\t%lf\t%s\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%d\t",
        Nk, buf_sli_p->tk, buf_sli_p->ts, Tsev,
		buf_sli_p->par_m_sli_p.Coor_KA.X, buf_sli_p->par_m_sli_p.Coor_KA.Y,
        buf_sli_p->par_m_sli_p.Coor_KA.Z,
		buf_sli_p->par_m_sli_p.V_KA.X, buf_sli_p->par_m_sli_p.V_KA.Y,
		buf_sli_p->par_m_sli_p.V_KA.Z,
		buf_sli_p->par_m_sli_p.sko_KA.X, buf_sli_p->par_m_sli_p.sko_KA.Y,
		buf_sli_p->par_m_sli_p.sko_KA.Z,
		(int)buf_sli_p->par_m_sli_p.P_ASN);
	for(i = 0; i < 9; i++)
		fprintf(f1, "%f\t", buf_sli_p->par_m_sli_p.M[i]);
	fprintf(f1,"%f\t%f\t%f\t%f\t", buf_sli_p->par_m_sli_p.Omega_KA.X,
		buf_sli_p->par_m_sli_p.Omega_KA.Y,buf_sli_p->par_m_sli_p.Omega_KA.Z,
		buf_sli_p->par_m_sli_p.S0);
	for(i = 0; i < 9; i++)
		fprintf(f1, "%f\t", buf_sli_p->par_m_sli_p.K[i]);
	fprintf(f1,"%d\n", buf_sli_p->par_m_sli_p.p_vost);

    fclose(f1);
}

void
print_Buf_sli_or(sd_ob_t *SD, buf_sli_or_t *buf_sli_or)
{
	int i, Nk = SD->Nk;
	char fname[24];
	FILE *f1;

    snprintf(fname, 24, "buf_sli_or.xls");
    if (!SD->fout_ctrl.Sli_or || (f1 = fopen(fname,
            (SD->fout_init.Sli_or)? "a+": "w")) == NULL)
        return;

    if (!SD->fout_init.Sli_or) {
        SD->fout_init.Sli_or = 1;
        fprintf(f1,"Nk\tTk\tTs\tTmatr\t");

	    for(i = 0; i < 9; i++)
		    fprintf(f1, "M[%d]\t", i);
	    fprintf(f1,"Omega_KA.X\tOmega_KA.Y\tOmega_KA.Z\tp_ori\tp_vosst\n");
    }


	fprintf(f1,"%d\t%lf\t%lf\t%lf\t", Nk, buf_sli_or->tk, buf_sli_or->ts, buf_sli_or->t_matr);

	for(i = 0; i < 9; i++)
		fprintf(f1, "%f\t", buf_sli_or->par_or.M[i]);
	fprintf(f1,"%e\t%e\t%e\t", buf_sli_or->par_or.Omega_KA.X, buf_sli_or->par_or.Omega_KA.Y,
		buf_sli_or->par_or.Omega_KA.Z);
	fprintf(f1,"%d\t%d\n", buf_sli_or->par_or.p_ori, buf_sli_or->par_or.p_vost);

    fclose(f1);
}

#ifdef _RASTR
void
Print_Oc_reg(Desc_BM_PO_t *BM_data, par_po_t *Par_po, par_rdef_t *rs, int s_cnt[3], int Nd, int tip_reg,
    double dimax, double djmax, double dmax, int imax)
{
    FILE *f1;
    int r_i;
    char fname[24];

    snprintf(fname, 24, "Oc_reg_PO_%c_%d.txt", LETTER_TINF(BM_data->Tip_inf), BM_data->NBM);

    if ((f1 = fopen(fname, (!BM_data->fOc_reg_init)? "w": "a+")) == NULL)
        return;

    if (!BM_data->fOc_reg_init) {
        BM_data->fOc_reg_init = 1;
        fprintf(f1, "Nk\ts/Rd/Nd:Pd\tbi0\tbi1\tbi2\tbj0\tbj1\tbj2\tdi\tdj\tdmax\timax\n");
        fprintf(f1, "\ts\tn\tis\tjs\tdis\tdjs\n");
    }

    fprintf(f1, "%d\t%d/%d/%d:%d\n%f\t%f\t%f\t%f\t%f\t%f\n%f\t%f\t%f\t%d\n",
        BM_data->buf_to_so.Nk, s_cnt[0], s_cnt[2], s_cnt[1], BM_data->Pd,
        BM_data->bij.bi0, BM_data->bij.bi1, BM_data->bij.bi2,
        BM_data->bij.bj0, BM_data->bij.bj1, BM_data->bij.bj2,
        dimax, djmax, dmax, imax);

	for (r_i = 0; r_i < s_cnt[0]; r_i++) {
        fprintf(f1, "\t%d\t%d\t%d\t%d\t%.2f\t%.2f\n", r_i, rs[r_i].ns,
            (int)rs[r_i].is, (int)rs[r_i].js, rs[r_i].dis, rs[r_i].djs);
    }
    fclose(f1);
}
#endif
#ifdef _MultiCore
//#undef fprintf
#endif

#ifdef _FK_BAO
/* Печать результатов ФК-БАО */
void
PrintRezFK_BAO(FK_BAO_ParOtUVP_StruType *FK_BAO_ParOtUVP)
{
    const int nbytes = sizeof (FK_BAO_ParOtUVP->RezKrStroba[0]);
    int i, j, nbit;
    unsigned char *bytes;
    char str[2 * sizeof (FK_BAO_ParOtUVP->RezKrStroba[0]) + 4], *pstr;

    printf("FK_BAO: ObschRez %d (Kr1/Kr2/Kr3/Kr4 %d/%d/%d/%d)\n",
        FK_BAO_ParOtUVP->RezVsehKr.ObschRez,
        FK_BAO_ParOtUVP->RezVsehKr.Rez1Kr,
        FK_BAO_ParOtUVP->RezVsehKr.Rez2Kr,
        FK_BAO_ParOtUVP->RezVsehKr.Rez3Kr,
        FK_BAO_ParOtUVP->RezVsehKr.Rez4Kr);

    for (i = 0; i < 4; i++) {
        nbit = 0;
        bytes = (unsigned char *)(&FK_BAO_ParOtUVP->RezKrStroba[i]);
        for (j = 0; j < nbytes; j++) {
            nbit += NUM1IN_BYTE(bytes[j]);
        }
        pstr = str;
        for (j = nbytes - 1; j >= 0; j--) {
            *pstr++ = hex_letters[(bytes[j] >> 4) & 0xF];
            *pstr++ = hex_letters[bytes[j] & 0xF];
        }
        *pstr = 0;

        printf("Strobs Kr%d(%d): 0x%s(%d)\n", i + 1,
            FK_BAO_ParOtUVP->KolStrobov[i], str, nbit);
    }
}
#endif
void
Print_i01(sd_ob_t *SD, b2i01_t *b2i01, int p)
{
	int i;
    FILE *f1;


if(p){
		f1= fopen("i01.xls","w");
        if (f1 == NULL)
            return;
        fprintf(f1, "\nNk\tSPN_UPK\tSPN_UPK_Z\tSPN_UPK_Y\tsostSZK\trastrUPK"
			"\tpsiY\tpsiZ"
#ifdef OLD_BAO_SLI01
            "\tbsiB3"
#endif
            "\tbsiA4\tbsiA2\tbsiA1"
			"\tfkUPKtt\tfkSPKtt\tfkUPK\tfkSPK"
#ifndef OLD_BAO_SLI01
			"\tUPK\tSPK"
#endif
			"\tpsiYf0\tpsiYf1\tpsiZf0\tpsiZf1\tiFR\tjFR"
			"\tK4\tK3\tK2\tK1"
			"\tFi_f0\tFi_f1\tLya_f0\tLya_f1\tRUPK_f0\tRUPK_f1\n");
		fclose(f1);
}
		f1= fopen("i01.xls","a+");
        if (f1 == NULL)
            return;
for(i = 0; i < b2i01->nz_i01; i++)
   fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d"
#ifdef OLD_BAO_SLI01
        "\t%d"
#endif
        "\t%d\t%d\t%d\t%d\t%d\t%d\t%d"
#ifndef OLD_BAO_SLI01
        "\t%d\t%d"
#endif
        "\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        SD->Nk, b2i01->cbk_i01[i].SPN_UPK, b2i01->cbk_i01[i].SPN_UPK_Z, b2i01->cbk_i01[i].SPN_UPK_Y, b2i01->cbk_i01[i].sostSZK, b2i01->cbk_i01[i].rastrUPK,
        b2i01->cbk_i01[i].psiY, b2i01->cbk_i01[i].psiZ,
#ifdef OLD_BAO_SLI01
        b2i01->cbk_i01[i].bsiB3,
#endif
        b2i01->cbk_i01[i].bsiA4, b2i01->cbk_i01[i].bsiA2, b2i01->cbk_i01[i].bsiA1,
		b2i01->cbk_i01[i].fkbaoUPKtt, b2i01->cbk_i01[i].fkbaoSPKtt, b2i01->cbk_i01[i].fkbaoUPK, b2i01->cbk_i01[i].fkbaoSPK,
#ifndef OLD_BAO_SLI01
        b2i01->cbk_i01[i].baoUPK, b2i01->cbk_i01[i].baoSPK,
#endif
		b2i01->cbk_i01[i].psiYf0, b2i01->cbk_i01[i].psiYf1, b2i01->cbk_i01[i].psiZf0, b2i01->cbk_i01[i].psiZf1, b2i01->cbk_i01[i].iFR, b2i01->cbk_i01[i].jFR,
		b2i01->cbk_i01[i].PN_UPK_K4, b2i01->cbk_i01[i].PN_UPK_K3, b2i01->cbk_i01[i].GeoUPK_K2, b2i01->cbk_i01[i].rastrUPK_K1,
		b2i01->cbk_i01[i].Fi_f0, b2i01->cbk_i01[i].Fi_f1, b2i01->cbk_i01[i].Lya_f0, b2i01->cbk_i01[i].Lya_f1, b2i01->cbk_i01[i].RUPK_f0, b2i01->cbk_i01[i].RUPK_f1);
		fclose(f1);
 }

#ifdef _MultiCore
//#define fprintf mem_fprintf
#endif

#ifdef _PKOOI_O2
/* Запись в буфер значимых событий*/
void
Form_zna4_sob_obr_PKOOI(sd_ob_t *SD_ob, sd_t *SD, buf_sli_t *BUF_SLI, M_32_t *M32, M_33_t *M33)
{
    int i;

    SD_ob->Buf_zna4_sob.p_M32 = (M32->attr.Ncel > 0);
	SD_ob->Buf_zna4_sob.p_M33 = (M33->attr.Ncel > 0);

	SD_ob->Buf_zna4_sob.p_no_sli = BUF_SLI->p_no_sli;

    SD_ob->Buf_zna4_sob.p_new_fon_po_0 = SD->P_sb_to.P_new_fon_po;

	SD_ob->Buf_zna4_sob.P_po_0 = 1;
	for (i = 0; i < SD->P_sb_to.Num_BM; i++)
			SD_ob->Buf_zna4_sob.P_po_0 &= SD->P_sb_to.P_pvx_po[i];
	/* SD_ob->Buf_zna4_sob.pbx_po_0 = (SD_ob->buf_upr_UPK.p_izm[0] | SD_ob->buf_upr_UPK.p_izm[1] == 0)?1:0;*/

	SD_ob->Buf_zna4_sob.p_no_kadr_0 = 1;
	for (i = 0; i < SD->P_sb_to.Num_BM; i++)
		SD_ob->Buf_zna4_sob.p_no_kadr_0 &= SD->P_sb_to.P_no_kadr_li[i];


    SD_ob->Buf_zna4_sob.P_to_0 = SD->pbx_to;

}
#endif

void
Print_Buf_zna4_sob(int Nk, Buf_zna4_sob_t *Buf_zna4_sob, int p)
{
    FILE *f1 = NULL;

#ifndef _MultiCore
    if (p) {
		f1 = fopen("Buf_zna4_sob.xls","w");
        if (f1 == NULL)
            return;
#endif

        fprintf(f1, "\nNk\tSPN_UPK\tsostSZK\tbsiA4\tbsiA2\tbsiA1"
			"\tfkUPKtt\tfkSPKtt\tfkUPK\tfkSPK\tK4\tK3\tK2\tK1"
			"\tp_sb_ok\tCBK_i10\tks_i10_0\tks_i10\tproc_i10\tio_i11\tend_i11\tks_i11_0\tks_i11\tstate_i11"
            "\tP_po_0\tP_po_1\tp_new_fon_po_0\tp_new_fon_po_1\tp_no_kadr_0\tp_no_kadr_1\tp_no_sli"
			"\tP_to_0\tP_to_1\tp_M32\tp_M33\tp_i16_OD\tp_i16_NGC\tp_ok_per\n");
#ifndef _MultiCore
		fclose(f1);
        return;
    }
    f1 = fopen("Buf_zna4_sob.xls","a+");
    if (f1 == NULL)
        return;
#endif

    fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d"
        "\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        Nk, Buf_zna4_sob->SPN_UPK, Buf_zna4_sob->sostSZK,
        Buf_zna4_sob->bsiA4, Buf_zna4_sob->bsiA2, Buf_zna4_sob->bsiA1,
		Buf_zna4_sob->fkbaoUPKtt, Buf_zna4_sob->fkbaoSPKtt, Buf_zna4_sob->fkbaoUPK, Buf_zna4_sob->fkbaoSPK,
		Buf_zna4_sob->PN_UPK_K4, Buf_zna4_sob->PN_UPK_K3, Buf_zna4_sob->GeoUPK_K2, Buf_zna4_sob->rastrUPK_K1,
		Buf_zna4_sob->p_sb_ok,
        Buf_zna4_sob->p_i10_CBK, Buf_zna4_sob->p_i10_0, Buf_zna4_sob->p_i10_csum, Buf_zna4_sob->p_i10_proc,
        Buf_zna4_sob->p_io_i11, Buf_zna4_sob->p_end_i11, Buf_zna4_sob->p_i11_0, Buf_zna4_sob->p_i11_csum, Buf_zna4_sob->state_i11,
        Buf_zna4_sob->P_po_0, Buf_zna4_sob->P_po_1,
		Buf_zna4_sob->p_new_fon_po_0, Buf_zna4_sob->p_new_fon_po_1, Buf_zna4_sob->p_no_kadr_0, Buf_zna4_sob->p_no_kadr_1,
		Buf_zna4_sob->p_no_sli, Buf_zna4_sob->P_to_0, Buf_zna4_sob->P_to_1,
		Buf_zna4_sob->p_M32, Buf_zna4_sob->p_M33,
		Buf_zna4_sob->p_i16_OD, Buf_zna4_sob->p_i16_NGC, Buf_zna4_sob->p_ok_per);
		fclose(f1);
 }
#ifdef _MultiCore
//#undef fprintf
#endif

#ifndef _MultiCore
void
Print_i18(CBK_i18_t *cbk_i18, int Nk, diagn_i18_t *diagn_i18, int p)
{
    OK_SPO_t *OK_SPO = &cbk_i18->OK_BSO.OK_SPO;
    double Tk;
    FILE *f1;
    resFK_BAO_t *resFK_BAO;
    diagn_i18_t n_diagn_i18;

    if (p) {
		f1 = fopen("cbk_i18.xls","w");
        if (f1 == NULL)
            return;
        fprintf(f1, "Nk\tTk\tOKcnt\tflagBO\tReady\tNKcnt\tregBO\tregST\tMKO0\tMKO1"
            "\tp_BSOs\tp_BSOu\tmapFC\tFCs\tFCu\tPropFRs\tPropFRu\tnetHK\tnetCM\tp_FKBs\tp_FKBu\tp_FK1s\tp_FK1u\n");
		fclose(f1);
        memset(diagn_i18, 0, sizeof (diagn_i18_t)); 
        return;
    }
    f1 = fopen("cbk_i18.xls","a+");
    if (f1 == NULL)
        return; 
    
    memset(&n_diagn_i18, 0, sizeof (diagn_i18_t));
    n_diagn_i18.pFKB_S = diagn_i18->pFKB_S;
    n_diagn_i18.pFKB_U = diagn_i18->pFKB_U;

    Tk = UTCp3DBL(&cbk_i18->t_p);

    resFK_BAO = &OK_SPO->resFK_BAO;

    n_diagn_i18.flagsMKO0 = ((OK_SPO->initMKO0 << 1) << 1) | (OK_SPO->ioMKO0 << 2) | (OK_SPO->vdMKO0 << 3) |
        (OK_SPO->flag_i01 << 4) | (OK_SPO->flag_i03 << 5) | (OK_SPO->flag_i04 << 6) |
        (OK_SPO->flag_i06 << 7) | (OK_SPO->flag_i06 << 8) | (OK_SPO->flag_i12 << 9);

    n_diagn_i18.flagsMKO1 = (OK_SPO->mkoBSOuBM0 << 1) | (OK_SPO->imkoBSOuBM0 << 2) | (OK_SPO->initMKO1 << 3) | (OK_SPO->ioMKO1 << 4) | (OK_SPO->flagM_VIX << 5);

    n_diagn_i18.flagsFCs = (OK_SPO->initFCs << 1) | (OK_SPO->infoFCs << 2) | (OK_SPO->ioFCs << 3) |
        (OK_SPO->faz_manipFCs << 4) | (OK_SPO->num_strokFCs << 5) | (OK_SPO->num_vsigFCs << 6) | (OK_SPO->BC_BAO_FCs << 7);

    n_diagn_i18.flagsFCu = (OK_SPO->initFCu << 1) | (OK_SPO->infoFCu << 2) | (OK_SPO->ioFCu << 3) |
        (OK_SPO->faz_manipFCu << 4) | (OK_SPO->num_strokFCu << 5) | (OK_SPO->num_vsigFCu << 6) | (OK_SPO->BC_BAO_FCu << 7);

    fprintf(f1, "%d\t%u\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d"
        "\t%d_%d\t%d_%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d"
        "\t%d_%d\t%d_%d\t%d_%d\t%d_%d\n",
        Nk, (unsigned)Tk, cbk_i18->ok_cnt, cbk_i18->flag_bo, cbk_i18->ready, cbk_i18->nk_cnt,
        cbk_i18->reg_bo, cbk_i18->reg_st, n_diagn_i18.flagsMKO0, n_diagn_i18.flagsMKO1,
        OK_SPO->pBSOs, OK_SPO->BSOs, OK_SPO->pBSOu, OK_SPO->BSOu, OK_SPO->mapFCs, n_diagn_i18.flagsFCs, n_diagn_i18.flagsFCu,
        OK_SPO->num_prop_fr, OK_SPO->num_prop_fr_u, OK_SPO->netHK, OK_SPO->netCM,
        resFK_BAO->FK_VypolnenS, resFK_BAO->ObschRezS, resFK_BAO->FK_VypolnenU, resFK_BAO->ObschRezU,
        OK_SPO->FK_SPK.FK1doneBAO, OK_SPO->FK_SPK.FK1stateBAO, OK_SPO->FK_UPK.FK1doneBAO, OK_SPO->FK_UPK.FK1stateBAO);

    if (n_diagn_i18.flagsMKO0 != diagn_i18->flagsMKO0) {
        fprintf(f1, "MKO0 flags\tini\tio\tvd\ti01\ti03\ti04\ti05\ti06\ti12\n"
            "\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->initMKO0, OK_SPO->ioMKO0, OK_SPO->vdMKO0,
            OK_SPO->flag_i01, OK_SPO->flag_i03, OK_SPO->flag_i04,
            OK_SPO->flag_i05, OK_SPO->flag_i06, OK_SPO->flag_i12);
    }

    if (n_diagn_i18.flagsMKO1 != diagn_i18->flagsMKO1) {
        fprintf(f1, "MKO1 flags\tBM0\tio0\tini\tio\tM_VIX\n"
            "\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->mkoBSOuBM0, OK_SPO->imkoBSOuBM0, OK_SPO->initMKO1, OK_SPO->ioMKO1, OK_SPO->flagM_VIX);
    }

    if (n_diagn_i18.flagsFCs != diagn_i18->flagsFCs) {
        fprintf(f1, "FCs flags\tini\tinf\tio\tfaz\tstr\tvsig\tBC_BAO\n"
            "\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->initFCs, OK_SPO->infoFCs, OK_SPO->ioFCs,
            OK_SPO->faz_manipFCs, OK_SPO->num_strokFCs, OK_SPO->num_vsigFCs, OK_SPO->BC_BAO_FCs);
    }

    if (n_diagn_i18.flagsFCu != diagn_i18->flagsFCu) {
        fprintf(f1, "FCu flags\tini\tinf\tio\tfaz\tstr\tvsig\tBC_BAO\n"
            "\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->initFCu, OK_SPO->infoFCu, OK_SPO->ioFCu,
            OK_SPO->faz_manipFCu, OK_SPO->num_strokFCu, OK_SPO->num_vsigFCu, OK_SPO->BC_BAO_FCu);
    }

    if (!(n_diagn_i18.pFKB_S) && resFK_BAO->FK_VypolnenS) {
        n_diagn_i18.pFKB_S = 1;
        fprintf(f1, "FKB_RezS\t1KrS\t2KrS\t3KrS\t4KrS\tn1S\tn2S\tn3S\tn4S\n"
            "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            resFK_BAO->ObschRezS, resFK_BAO->Rez1KrS, resFK_BAO->Rez2KrS, resFK_BAO->Rez3KrS, resFK_BAO->Rez4KrS,
            resFK_BAO->Cnt1KrS, resFK_BAO->Cnt2KrS, (resFK_BAO->Cnt3KrS_0 << 2) + resFK_BAO->Cnt3KrS_1, resFK_BAO->Cnt4KrS);
    }
    if (!(n_diagn_i18.pFKB_U) && resFK_BAO->FK_VypolnenU) {
        n_diagn_i18.pFKB_U = 1;
        fprintf(f1, "FKB_RezU\t1KrU\t2KrU\t3KrU\t4KrU\tn1U\tn2U\tn3U\tn4U\n"
            "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            resFK_BAO->ObschRezU, resFK_BAO->Rez1KrU, resFK_BAO->Rez2KrU, resFK_BAO->Rez3KrU, resFK_BAO->Rez4KrU,
            resFK_BAO->Cnt1KrU, (resFK_BAO->Cnt2KrU_0 << 2) + resFK_BAO->Cnt2KrU_1, resFK_BAO->Cnt3KrU, resFK_BAO->Cnt4KrU);
    }

    n_diagn_i18.isoBSOs = (OK_SPO->isoBSOsBM1 << 1) | (OK_SPO->isoBSOsBM2 << 2) | (OK_SPO->isoBSOsBM3 << 3);
    n_diagn_i18.isoBSOu = (OK_SPO->isoBSOuBM1 << 1) | (OK_SPO->isoBSOuBM2 << 2) | (OK_SPO->isoBSOuBM3 << 3);
    if (n_diagn_i18.isoBSOs != diagn_i18->isoBSOs || n_diagn_i18.isoBSOu != diagn_i18->isoBSOu) {
        fprintf(f1, "isoBSO\tsBM1\tsBM2\tsBM3\tuBM1\tuBM2\tuBM3\n\t%d\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->isoBSOsBM1, OK_SPO->isoBSOsBM2, OK_SPO->isoBSOsBM3,
            OK_SPO->isoBSOuBM1, OK_SPO->isoBSOuBM2, OK_SPO->isoBSOuBM3);
    }

    if (OK_SPO->FK_SPK.FK1doneBAO) {
        n_diagn_i18.resFK1s = (OK_SPO->FK_SPK.FK1stateBAO << 1) | (OK_SPO->FK_SPK.vmBAO << 2) |
            (OK_SPO->FK_SPK.vskoBAO << 3) | (OK_SPO->FK_SPK.vmdBAO << 4) | (OK_SPO->FK_SPK.vskodBAO << 5);
        if (n_diagn_i18.resFK1s != diagn_i18->resFK1s)
        fprintf(f1, "FK1 SPK\tstate\tvm\tsko\tvmd\tskod\n"
            "\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->FK_SPK.FK1stateBAO, OK_SPO->FK_SPK.vmBAO, OK_SPO->FK_SPK.vskoBAO, OK_SPO->FK_SPK.vmdBAO, OK_SPO->FK_SPK.vskodBAO);
    }

    if (OK_SPO->FK_UPK.FK1doneBAO) {
        n_diagn_i18.resFK1u = (OK_SPO->FK_UPK.FK1stateBAO << 1) | (OK_SPO->FK_UPK.vmBAO << 2) |
            (OK_SPO->FK_UPK.vskoBAO << 3) | (OK_SPO->FK_UPK.vmdBAO << 4) | (OK_SPO->FK_UPK.vskodBAO << 5);
        if (n_diagn_i18.resFK1u != diagn_i18->resFK1u)
        fprintf(f1, "FK1 UPK\tstate\tvm\tsko\tvmd\tskod\n"
            "\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->FK_UPK.FK1stateBAO, OK_SPO->FK_UPK.vmBAO, OK_SPO->FK_UPK.vskoBAO, OK_SPO->FK_UPK.vmdBAO, OK_SPO->FK_UPK.vskodBAO);
    }

    n_diagn_i18.resFK2s = (OK_SPO->FK_SPK.FK2modeBAO_0 << 1) | (OK_SPO->FK_SPK.FK2modeBAO_1 << 2) | (OK_SPO->FK_SPK.FK2modeBAO_2 << 3);
    if (n_diagn_i18.resFK2s != diagn_i18->resFK2s) {
        fprintf(f1, "resFK2s\tmBM1s\tpBM1s\tmBM2s\tpBM2s\tmBM3s\tpBM3s\n"
            "\t%d\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->FK_SPK.FK2modeBAO_0, OK_SPO->FK_SPK.FK2pBAO_0, OK_SPO->FK_SPK.FK2modeBAO_1,
            OK_SPO->FK_SPK.FK2pBAO_1, OK_SPO->FK_SPK.FK2modeBAO_2, OK_SPO->FK_SPK.FK2pBAO_2);
    }
    n_diagn_i18.resFK2u = (OK_SPO->FK_UPK.FK2modeBAO_0 << 1) | (OK_SPO->FK_UPK.FK2modeBAO_1 << 2) | (OK_SPO->FK_UPK.FK2modeBAO_2 << 3);
    if (n_diagn_i18.resFK2u != diagn_i18->resFK2u) {
        fprintf(f1, "resFK2u\tmBM1u\tpBM1u\tmBM2u\tpBM2u\tmBM3u\tpBM3u\n"
            "\t%d\t%d\t%d\t%d\t%d\t%d\n",
            OK_SPO->FK_UPK.FK2modeBAO_0, OK_SPO->FK_UPK.FK2pBAO_0, OK_SPO->FK_UPK.FK2modeBAO_1,
            OK_SPO->FK_UPK.FK2pBAO_1, OK_SPO->FK_UPK.FK2modeBAO_2, OK_SPO->FK_UPK.FK2pBAO_2);
    }

    fclose(f1);

    *diagn_i18 = n_diagn_i18;
}
#endif

void
Print_str_jv(sd_ob_t *SD_ob, sd_t *SD, to_str_jv_t *to_str_jv, int p)
{
	int i;
	FILE *f1;

    if (p) {
		f1 = fopen("str_jv.xls","w");
        if (f1 == NULL)
            return;
        fprintf(f1, "Nk\tTk\tNsis_b\tTip_INF\tPrU\timin\timax\tjmin\tjmax\n");
		fclose(f1);
        return;
    }
    f1 = fopen("str_jv.xls","a+");
    if (f1 == NULL)
        return;
	for(i = 0; i < to_str_jv->Nsis_b; i++){
		    fprintf(f1, "%d\t%f\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        SD_ob->Nk, to_str_jv->par_jv[i].tsis_s,i,
			SD->Tip_inf,to_str_jv->par_jv[i].PrU,
			to_str_jv->par_jv[i].imin,
			to_str_jv->par_jv[i].imax,
			to_str_jv->par_jv[i].jmin,
			to_str_jv->par_jv[i].jmax);
	}
	fclose(f1);
}

void
Print_upr_UPK(int Nk, buf_upr_UPK_t *Buf_upr_UPK, int p)
{
    FILE *f1;


if(p){
		f1= fopen("buf_upr_UPK.xls","w");
        if (f1 == NULL)
            return;
        fprintf(f1, "\nNk\tsostSZK\tp_izm[0]\tp_izm[1]\tp_izm[2]"
			"\tpsi_Y\tpsi_Z\tpsiY\tpsiZ\tx_ug_f\ty_ug_f"
			"\trastrUPK\tSPN_UPK\tK1\tK2"
			"\tK3\tK4\n");
		fclose(f1);
		return;

}

		f1= fopen("buf_upr_UPK.xls","a+");
        if (f1 == NULL)
            return;

   fprintf(f1, "%d\t%d\t%d\t%d\t%d\t%lf\t%lf\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
	   Nk,Buf_upr_UPK->sostSZK,Buf_upr_UPK->p_izm[0],Buf_upr_UPK->p_izm[1],Buf_upr_UPK->p_izm[2],/*Buf_upr_UPK->t_pr,*/
	   Buf_upr_UPK->psi_Y,Buf_upr_UPK->psi_Z,Buf_upr_UPK->psiY,Buf_upr_UPK->psiZ,Buf_upr_UPK->x_ug_f,Buf_upr_UPK->y_ug_f,
	   Buf_upr_UPK->rastrUPK,Buf_upr_UPK->SPN_UPK,Buf_upr_UPK->rastrUPK_K1,Buf_upr_UPK->K2,Buf_upr_UPK->K3,Buf_upr_UPK->K4);
		fclose(f1);
 }
