/*
* СПО-БО, Моделирование искажений входной информации
* $Revision: 1.0 $
*
*/

#ifdef _IMIT_SBOI_IK

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

typedef struct
{
    int p1, /*признак сбоя R1_SHPK*/
		p2, /*признак сбоя R1_UPK*/
		p3, /*признак сбоя M32 tsopr*/
		p4, /*признак сбоя M32 azst*/
		p5; /*признак сбоя M33 */
    int M_kdr[5][10];
	struct
	{
		int n, m;
	}sp_zon[Nzk_max];
	int sp_bs_tr[N_M32_max];
	int sp_bs_op[N_M32_max];
	int sp_bs_M33[N_M33_max];
}
par_im_sb_IK8_IK15_t;

par_im_sb_IK8_IK15_t Zad_im_IK8_IK15 =
#include "par_sboi_IK8_IK15.h"
    ;
void Get_mn(par_com_t *Par_com, int x, int y, int *m, int *n);

void Print_SBOI_IK8_IK15(sd_ob_t *SD_ob, par_im_sb_IK8_IK15_t *par_im, char *s, int N)
{
    int i, k, m;
    unsigned char *P;
    FILE *f1;

    if ((f1 = fopen("Sboi_IK8_IK15.txt", "a+")) == NULL)
        return;
    fprintf(f1, "\n\nNk = %d\nИмитация: сбой %s", SD_ob->Nk, s);
	m = strncmp(s, "R1", 2);
	if(m == 0)
    fprintf(f1, "\nN_sb_otm = %d\n", N);

	m = strncmp(s, "M32 tsopr", 8);
	if(m == 0)
    fprintf(f1, "\ndelta_t_sopr = %d\n", N);

	m = strncmp(s, "M32 azst", 8);
	if(m == 0)
    fprintf(f1, "\ndelta_azst = %d\n", N);

	m = strncmp(s, "M33", 3);
	if(m == 0)
    fprintf(f1, "\ndelta_t_obn_s = %d\n", N); 
	fprintf(f1, "\ndelta_q_min = %d\n", N);
	fprintf(f1, "\ndelta_h_min = %d\n", N);

    fclose(f1);
}
#define iskazh_tsopr 15
#define iskazh_M33 100

void	Imit_sb0i_IK8_IK15(sd_ob_t *SD_ob, par_com_t *Par_com, M_32_t *M32, M_33_t *M33, R1_t *R1, R1_t *R1_2){
	int i, j, p, k, p_sb, N_sb_otm;
	int m, n, z;
	char ch = 0;
	char s1[40] = "";
    FILE *f1;

#define NEXT_SYM(sym) \
    do {\
        n = fscanf(f1, "%c", &ch); if (n <= 0) break;\
    }  while (ch != sym)
#define NEXT_LINE NEXT_SYM('\n')

    if(SD_ob->P_sboi_IK8_IK15.p_bx == 0){
        f1 = fopen("Sboi_IK8_IK15.txt", "w");
        fclose(f1);
        SD_ob->P_sboi_IK8_IK15.p_bx = 1;
        if ((f1 = fopen("par_sboi_IK8_IK15.h", "r")) != NULL) {
          memset(&Zad_im_IK8_IK15, 0,  sizeof (par_im_sb_IK8_IK15_t));
          NEXT_SYM('{');
          while (1) {
          k = 0;
          n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im_IK8_IK15.p1 = p; NEXT_LINE;
          n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im_IK8_IK15.p2 = p; NEXT_LINE;
          n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im_IK8_IK15.p3 = p; NEXT_LINE;
          n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im_IK8_IK15.p4 = p; NEXT_LINE;
          n = fscanf(f1, "%d", &p); if (n == 0) break; k++; Zad_im_IK8_IK15.p5 = p; NEXT_LINE;
		  NEXT_SYM('{');NEXT_SYM('{');
            for (j = 0; j < 10; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.M_kdr[0][j] = p; NEXT_LINE;
            }
		  NEXT_SYM('{');
            for (j = 0; j < 10; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.M_kdr[1][j] = p; NEXT_LINE;
            }
		  NEXT_SYM('{');
            for (j = 0; j < 10; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.M_kdr[2][j] = p; NEXT_LINE;
            }
		  NEXT_SYM('{');
            for (j = 0; j < 10; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.M_kdr[3][j] = p; NEXT_LINE;
            }
		  NEXT_SYM('{');
            for (j = 0; j < 10; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.M_kdr[4][j] = p; NEXT_LINE;
            }
		  NEXT_SYM('{');
            for (j = 0; j < Nzk_max; j++) 
				{
				  n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.sp_zon[j].n = p; NEXT_SYM(',');/*NEXT_LINE;*/
				  n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.sp_zon[j].m = p; NEXT_LINE;
				}
		  NEXT_SYM('{');
            for (j = 0; j < N_M32_max; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.sp_bs_tr[j] = p; NEXT_LINE;
            }
		  NEXT_SYM('{');
            for (j = 0; j < N_M32_max; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.sp_bs_op[j] = p; NEXT_LINE;
            }
		  NEXT_SYM('{');
            for (j = 0; j < N_M33_max; j++) {
              n = fscanf(f1, "%d", &p); if (n == 0) break; Zad_im_IK8_IK15.sp_bs_M33[j] = p; NEXT_LINE;
            }
          break;
          }
          fclose(f1);
          if (k < 5) {
              f1 = fopen("Sboi_IK8_IK15.txt", "a+");
              fprintf(f1, "Error: %d flags of Zad_im_IK8_IK15, should be 5\n", k);
              fclose(f1);
          }
        }     
	}
	k = 0; N_sb_otm = 0;
	if(Zad_im_IK8_IK15.p1){
	while(Zad_im_IK8_IK15.M_kdr[0][k]){
		if(SD_ob->Nk == Zad_im_IK8_IK15.M_kdr[0][k]){
			   p_sb = 0; N_sb_otm = 0;
			for(i = 0; i < R1->n_r; i++){
				Get_mn(Par_com, R1->pix[i].x, R1->pix[i].y, &n, &m);
				z = n * m;
				j = 0;
			while(j < Nzk_max){
				if(Zad_im_IK8_IK15.sp_zon[j].n == n && Zad_im_IK8_IK15.sp_zon[j].m == m){
						R1->pix[i].x += 10;
						if(R1->pix[i].x > Par_com->par_kadr.nx)
							R1->pix[i].x = Par_com->par_kadr.nx -1;
						p_sb = 1;
						N_sb_otm++;
						break;
				}
					j++;
			}

			}
			if(p_sb){
				strcpy(s1,"R1_SHPK");
				Print_SBOI_IK8_IK15(SD_ob, &Zad_im_IK8_IK15, s1, N_sb_otm);
			}
		   }
			k++;
		}		
	}//!= p1

	k = 0; N_sb_otm = 0;
	if(R1_2 != NULL && Zad_im_IK8_IK15.p2){
	while(Zad_im_IK8_IK15.M_kdr[1][k]){
		if(SD_ob->Nk == Zad_im_IK8_IK15.M_kdr[1][k]){
			p_sb = 0; N_sb_otm = 0;
			for(i = 0; i < R1_2->n_r; i++){
				Get_mn(Par_com, R1_2->pix[i].x, R1_2->pix[i].y, &n, &m);
				z = n * m;
				j = 0;
			while(j < Nzk_max){
				if(Zad_im_IK8_IK15.sp_zon[j].n == n && Zad_im_IK8_IK15.sp_zon[j].m == m){
						R1_2->pix[i].x += 10;
						if(R1_2->pix[i].x > Par_com->par_kadr.nx)
							R1_2->pix[i].x = Par_com->par_kadr.nx -1;
						p_sb = 1;
						N_sb_otm++;
						break;
				}
					j++;
			}

			}
			if(p_sb){
				strcpy(s1,"R1_UPK");
				Print_SBOI_IK8_IK15(SD_ob, &Zad_im_IK8_IK15, s1, N_sb_otm);
			}
			}
			k++;
		}	   		
	}///!= p2

	k = 0;
	if(Zad_im_IK8_IK15.p3){
	while(Zad_im_IK8_IK15.M_kdr[2][k]){
		if(SD_ob->Nk == Zad_im_IK8_IK15.M_kdr[2][k]){
				p_sb = 0;
			for(i = 0; i < M32->attr.Ncel; i++){
				j = 0;
				while(Zad_im_IK8_IK15.sp_bs_tr[j] != 0){
					if(Zad_im_IK8_IK15.sp_bs_tr[j] == i + 1){
						M32->par_32[i].t_sopr += iskazh_tsopr;
						sprintf(s1,"M32 tsopr BSI N = %d", i + 1);
						Print_SBOI_IK8_IK15(SD_ob, &Zad_im_IK8_IK15, s1, iskazh_tsopr);
						break;
					}
						j++;
				}
			}

		   }
			k++;
		}
		   		
	}//!= p3
	k = 0;
	if(Zad_im_IK8_IK15.p4){
	while(Zad_im_IK8_IK15.M_kdr[3][k]){
		if(SD_ob->Nk == Zad_im_IK8_IK15.M_kdr[3][k]){
			   p_sb = 0;
			for(i = 0; i < M32->attr.Ncel; i++){
				j = 0;
				while(Zad_im_IK8_IK15.sp_bs_op[j] != 0){
					if(Zad_im_IK8_IK15.sp_bs_op[j] == i + 1){
						M32->par_32[i].azst += M_PI_2;//10;//(10 * GRADr);//obr_GRADr);
						sprintf(s1,"M32 azst BSI N = %d", i + 1);
						Print_SBOI_IK8_IK15(SD_ob, &Zad_im_IK8_IK15, s1, (int)M_PI_2);
						break;
					}
						j++;
				}
			}
		   }
		   k++;
		}	
	}//!= p4

	k = 0;
	if(Zad_im_IK8_IK15.p5){
	while(Zad_im_IK8_IK15.M_kdr[4][k]){
		if(SD_ob->Nk == Zad_im_IK8_IK15.M_kdr[4][k]){
			   p_sb = 0;
			for(i = 0; i < M33->attr.Ncel; i++){
				j = 0;
				while(Zad_im_IK8_IK15.sp_bs_M33[j] != 0){
					if(Zad_im_IK8_IK15.sp_bs_M33[j] == i + 1){
						if(M33->par_33[i].p_bao){
						M33->par_33[i].t_obn_s += iskazh_tsopr;
						M33->par_33[i].q_min += iskazh_M33;
						M33->par_33[i].h_min += iskazh_M33;
						M33->par_33[i].p_bao = 0;
						sprintf(s1,"M33 BSI N = %d", i + 1);
						Print_SBOI_IK8_IK15(SD_ob, &Zad_im_IK8_IK15, s1, iskazh_M33);
						break;
						}
					}
						j++;
				}
			}
		   }
		   k++;
		}
		
	}//!= p5
}

#endif
