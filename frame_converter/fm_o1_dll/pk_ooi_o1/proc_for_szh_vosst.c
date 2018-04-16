
#include "../fpo/structs.h"

#ifdef _PKOOI_O1

//******************************************************************************
void Opr_par_szh(int L_buf[][5][2], sizeB_t *sizeB,
                 par_kadr_t *par_kadr, par_kadr_t *par_kadr1,int p_fr,
                 int p_szhat, int p_szhat1, int Rezh, Xkadr_t *Xkadr)
{
	par_kadr_t *par_kadr_ob;

	if (Rezh == A2_bsi && par_kadr1)
        par_kadr_ob = par_kadr1;
	else
        par_kadr_ob = par_kadr;

	if (Rezh == A1_bsi) {
	    sizeB->s = L_buf[0][0][p_szhat];
	    sizeB->bit = L_buf[1][0][p_szhat];
        sizeB->si = L_buf[2][0][p_szhat];
    } else if (Rezh == A2_bsi  && !p_fr) {
	    sizeB->s = L_buf[0][1][p_szhat1];
	    sizeB->bit = L_buf[1][1][p_szhat1];
        sizeB->si = L_buf[2][1][p_szhat1];
    } else if (Rezh == A2_bsi  && p_fr) {
	    sizeB->s = L_buf[0][4][p_szhat1];
	    sizeB->bit = L_buf[1][4][p_szhat1];
        sizeB->si = L_buf[2][4][p_szhat1];
    } else if (Rezh == A4_bsi) {
	    sizeB->s = L_buf[0][3][p_szhat];
	    sizeB->bit = L_buf[1][3][p_szhat];
        sizeB->si = L_buf[2][3][p_szhat];
    }

    if (Rezh == A4_bsi) {
        sizeB->s1 = L_buf[4][0][p_szhat1];
        sizeB->bit1 = L_buf[4][1][p_szhat1];
        sizeB->si1 = L_buf[4][2][p_szhat1];  
    }


 	if (!(Rezh == A2_bsi && p_fr)) {
		Xkadr[0].Nstr = getZstr(par_kadr_ob); 
		Xkadr[0].Nots = par_kadr_ob->nx;
		Xkadr[0].Nstr_k = par_kadr_ob->ny;
		Xkadr[0].npol = par_kadr_ob->Nzs;
	} else {
		Xkadr[0].Nstr_k = par_kadr_ob->ny * MAX_FRAGM_FKP4 / 3;
		Xkadr[0].Nstr = 120;
		Xkadr[0].Nots = par_kadr_ob->nx * 3;
		Xkadr[0].npol = Xkadr[0].Nstr_k / Xkadr[0].Nstr + 1;
	}

    if (Rezh == A1_bsi || Rezh == A4_bsi)
       Xkadr[0].dNstr_k = dNstr_kSPK;
    else if (Rezh == A2_bsi)
       Xkadr[0].dNstr_k = (p_fr)? dNstr_kFKP4: dNstr_kUPK;

    if (Rezh == A4_bsi)
       Xkadr[1].dNstr_k = (p_fr)? dNstr_kFKP4: dNstr_kUPK;

    if (Rezh == A4_bsi && par_kadr1 != NULL) {
        if (!p_fr) {
            Xkadr[1].Nstr = getZstr(par_kadr1);
            Xkadr[1].Nots = par_kadr1->nx;
		    Xkadr[1].Nstr_k = par_kadr1->ny;
            Xkadr[1].npol = par_kadr1->Nzs;
        } else {
		    Xkadr[1].Nstr_k = par_kadr1->ny * MAX_FRAGM_FKP4 / 3;
		    Xkadr[1].Nstr = 120;
		    Xkadr[1].Nots = par_kadr1->nx * 3;
		    Xkadr[1].npol = Xkadr[1].Nstr_k / Xkadr[1].Nstr + 1;
        }
    }

    Xkadr[0].n1 = IK15_BEG_SI_B;
    Xkadr[0].n2 = IK15_END_SI_B;

    Xkadr[0].L = sizeB->si;

    if (Rezh == A4_bsi) {
        Xkadr[0].n1 = IK15_BEG_SI_B;
        Xkadr[0].n2 = IK15_BEG_SI_B + L4;
        Xkadr[1].n2 = IK15_END_SI_B;
        Xkadr[1].n1 = IK15_BEG_SI_B + L4;
        Xkadr[1].L = sizeB->si1;
    }

    Xkadr[0].Nstr_k -= Xkadr[0].dNstr_k;
    if (par_kadr1)
        Xkadr[1].Nstr_k -= Xkadr[1].dNstr_k;

}
//***********************************************************************************
int unsigned CRC32(int unsigned magic, unsigned char *STR, int L)
{ int i, j;
  const int short unsigned magicSize=4;
  int unsigned reg=0;
  char unsigned data=0;
  int unsigned msb,msbDat;
  const int unsigned mask8=1<<7, mask32=1<<(magicSize*8-1);

        //Initialize register with 1s
  reg=~reg;

  //Start CRC32 calculation
  for(i = 0; i < L; i++)
    {data = STR[i]; //Get next data byte
     for(j = 0; j < 8; j++) //Calculate CRC
     {msb=reg&mask32;
      reg<<=1;
      msbDat=data&mask8;
      if(msbDat!=0) reg|=1;
      data<<=1;
      if(msb!=0)
           reg^=magic;
     }
    }
      //Return CRC32 value
    return(reg);

}
//******************************************************************************
int Bit_to_Str(int size, unsigned char *StrBit, unsigned char *Str)
{
    int i, j;

    memset(Str, 0, size / 8);

    for (i = 0; i < size / 8; i++)
        for (j = 0; j < 8; j++)
            Str[i] = Str[i] | ((StrBit[j + i * 8] & 0x01) << (8 - j - 1));
    return i;
}

//******************************************************************************
void Form_Lbuf(int L_buf[][5][2])
{
    L_buf[0][0][0] = 2788 * 2;      //Buf_s & Buf_s_up
    L_buf[0][0][1] = 4608 * 2;
    L_buf[0][1][0] = 3718 * 2;
    L_buf[0][1][1] = 4608 * 2;
    L_buf[0][2][0] = 1392 * 2;
    L_buf[0][2][1] = /*3340*/4608 * 2;
    L_buf[0][3][0] = 696 * 2;
    L_buf[0][3][1] = 1670 * 2;
    L_buf[0][4][0] = 1236 * 3 * 2;
    L_buf[0][4][1] = 1328 * 3 * 2;

    L_buf[1][0][0] = 2789 * 10;         //StrBit
    L_buf[1][0][1] = 4608 * 10;
    L_buf[1][1][0] = 3718 * 10;
    L_buf[1][1][1] = 4608 * 10;
    L_buf[1][2][0] = 1392 * 10;
    L_buf[1][2][1] = 3340 * 10;
    L_buf[1][3][0] = 696 * 10;
    L_buf[1][3][1] = 1670 * 10;
    L_buf[1][4][0] = 1236 * 3 * 10;
    L_buf[1][4][1] = 1328 * 3 * 10;

    L_buf[2][0][0] = 3486;         //SI
    L_buf[2][0][1] = 3486;
    L_buf[2][1][0] = 4648;
    L_buf[2][1][1] = 4648;
    L_buf[2][2][0] = 1740;
    L_buf[2][2][1] = 1742;
    L_buf[2][3][0] = 870;
    L_buf[2][3][1] = 870;
    L_buf[2][4][0] = 4648;//1550;
    L_buf[2][4][1] = 3486;//1550;


    L_buf[3][0][0] = 1862 * 2;   //Buf_s & Buf_s_up
    L_buf[3][0][1] = 4470 * 2;
    L_buf[4][0][0] = 2790 * 2;
    L_buf[4][0][1] = 4608 * 2;

    L_buf[3][1][0] = 1862 * 10;      //StrBit
    L_buf[3][1][1] = 4470 * 10;
    L_buf[4][1][0] = 2790 * 10;
    L_buf[4][1][1] = 4608 * 10;

    L_buf[3][2][0] = 2328;           //SI
    L_buf[3][2][1] = 2328;
    L_buf[4][2][0] = 3488;
    L_buf[4][2][1] = 3488;
}

#endif
