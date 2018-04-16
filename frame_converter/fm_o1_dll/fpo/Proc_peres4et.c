
#ifndef _BAO_PI2

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#define umax	0.2
//#define psiZ_max	0.14835
//#define psiZ_min	-0.14835
//#define psiY_max	0.14835
//#define psiY_min	-0.14835

void
rotx(double u, double M[3][3]);
void
roty(double u, double M[3][3]);
void
rotz(double u, double M[3][3]);
double norm(double c[3]);
double stD(double x, int st);

void
umnvectm(double V[3], double A[3][3], double W[3]);
void
umnmm(double V[3][3], double A[3][3], double W[3][3]);

double Mz[3][3] = {{0.0, 1.0, 0.0}, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0}};

double N0[3] = {0.70710678118654752,  -0.70710678118654752,  0 };

void UM_MV_3(double M[][3], double U[], double V[]);

//********************************************************************************************
void
wizshprm(double r, double az, double bet, double R[3])
{
	R[0] = r * cos(bet) * cos(az);
	R[1] = -r * sin(bet);
	R[2] = -r *cos(bet) * sin(az);
}

//********************************************************************************************
void
prmshwiz(double R[3], double *r, double *az, double *bet)
{
	double r_v, az_v, bet_v;

	r_v = norm(R);
	if(r_v)
	{
		az_v = -atan(R[2] / R[0]);
		bet_v = -asin(R[1] / (r_v));
	}
	else
	{
		az_v = 0;
		bet_v = 0;
	}
    STORE_DBL(r, &r_v);
    STORE_DBL(az, &az_v);
    STORE_DBL(bet, &bet_v);
}

//********************************************************************************************
void
zerotr(double N[3], double A[3][3])
{
	A[0][0] = 1 - 2 * N[0] * N[0];
	A[0][1] = -2 * N[0] * N[1];
	A[0][2] = -2 * N[0] * N[2];
	A[1][0] = -2 * N[0] * N[1];
	A[1][1] = 1 - 2 * N[1] * N[1];
	A[1][2] = -2 * N[1] * N[2];
	A[2][0] = -2 * N[0] * N[2];
	A[2][1] = -2 * N[1] * N[2];
	A[2][2] = 1 - 2 * N[2] * N[2];

}

//********************************************************************************************
//ÏÅÐÅÑ×ÅÒ ÊÎÎÐÄÈÍÀÒ ÒÎ×ÊÈ ÈÇÎÁÐÀÆÅÍÈß ÈÇ ÐÀÑÒÐÎÂÎÉ ÑÈÑÒÅÌÛ ÊÎÎÐÄÈÍÀÒ ØÏÊ Â ÂÈÇÈÐÍÓÞ ÑÔÅÐÈ×ÅÑÊÓÞ
//	(ÀËÃÎÐÈÒÌ ÕÌÎ.ÎÍ.2.7.3.1)
void
XMO_OH_2731(par_com_t *Par_com, double i, double j, double *az, double *bet, int *pazb)
{
	double xp, zp, tgw, tgw1, xdp, zdp, x, z,
           normW0, W0[3], W0n[3], WP[3], WK[3], r, Rvs;
	double az_v, bet_v;
	int k;

	xp = (i - Par_com->i0) * Par_com->di;
	zp = (Par_com->j0 - j) * Par_com->dj;

	tgw1 = xp * xp + zp * zp;
	tgw = 1 + Par_com->K03 * tgw1 + Par_com->K05 * pow2(tgw1);

	xdp = tgw * xp;
	zdp = tgw * zp;

	x = xdp * Par_com->cos_ftrub - zdp * Par_com->sin_ftrub;
	z = xdp * Par_com->sin_ftrub + zdp * Par_com->cos_ftrub;

	W0[0] = -1 * x; W0[1] = 1; W0[2] =  -1 * z;
    normW0 = norm(W0);
	for(k = 0; k < 3; k++)
		W0n[k] = W0[k] / normW0;

	UM_MV_3(Mz, W0n, WP);

	umnvectm(WP, Par_com->RotXYZ, WK);

	prmshwiz(WK, &r, az, bet);
    STORE_DBL(&az_v, az);
    STORE_DBL(&bet_v, bet);

	Rvs = sqrt(pow2(az_v) + pow2(bet_v));
	if(Rvs > umax)
		*pazb = 1;
	else
		*pazb = 0;
}

//**********************************************************************************************
//ÏÅÐÅÑ×ÅÒ ÊÎÎÐÄÈÍÀÒ ÒÎ×ÊÈ ÈÇÎÁÐÀÆÅÍÈß ÈÇ ÂÈÇÈÐÍÎÉ ÑÔÅÐÈ×ÅÑÊÎÉ ÑÈÑÒÅÌÛ ÊÎÎÐÄÈÍÀÒ Â ÐÀÑÒÐÎÂÓÞ  ØÏÊ
//	(ÀËÃÎÐÈÒÌ ÕÌÎ.ÎÍ.2.7.3.2)
void
XMO_OH_2732(par_com_t *Par_com, double az, double bet, double *i, double *j, int *pij)
{
	double xd, zd, xp, zp, x, z, WP[3], tgw, tgwd, W0[3], WK[3];

	wizshprm(1, az, bet, WK);

	umnvectm(WK, Par_com->RotXYZ_1, WP);

	UM_MV_3(Mz, WP, W0);

	x = -W0[0] / W0[1];
	z = -W0[2] / W0[1];

	tgw = x * x + z * z;

	tgwd = 1 + Par_com->K3 * tgw + Par_com->K5 * tgw * tgw;

	xd = tgwd * x;
	zd = tgwd * z;

	xp = xd * Par_com->cos_ftrub + zd * Par_com->sin_ftrub;
	zp = -xd * Par_com->sin_ftrub + zd * Par_com->cos_ftrub;
	*i = xp / Par_com->di  + Par_com->i0;
	*j = Par_com->j0 - zp / Par_com->dj;

	if(*i >= Ny_max || *i < 0 || *j >= Nx_max || *j < 0)
		*pij = 1;
	else
		*pij = 0;
}

//********************************************************************************************
//ÏÅÐÅÑ×ÅÒ ÊÎÎÐÄÈÍÀÒ ÒÎ×ÊÈ ÈÇÎÁÐÀÆÅÍÈß ÈÇ ÐÀÑÒÐÎÂÎÉ ÑÈÑÒÅÌÛ ÊÎÎÐÄÈÍÀÒ ÓÏÊ Â ÂÈÇÈÐÍÓÞ ÑÔÅÐÈ×ÅÑÊÓÞ
//	(ÀËÃÎÐÈÒÌ ÕÌÎ.ÎÍ.2.7.4.1)
void
XMO_OH_2741(par_com_t *Par_com, double i, double j, double psi_Z, double psi_Y, double *az, double *bet, int *pazb)
{
	double xp, zp, r, x, z, W0[3], W0n[3], WP[3],
		N[3], NZ[3][3], NY[3][3], M[3][3], WK[3],
		ei, ej, i0_upe, j0_upe, normW0;
	int k;

	ei = Par_com->etta0 * psi_Y * psi_Y + Par_com->etta1 * psi_Y + Par_com->etta4 * psi_Z * psi_Z + Par_com->etta5 * psi_Z;
	ej = (Par_com->etta2 * psi_Y * psi_Y + Par_com->etta3 * psi_Y + Par_com->etta6 * psi_Z * psi_Z + Par_com->etta7 * psi_Z) / 2;
	i0_upe = Par_com->i0 + ei;
	j0_upe = Par_com->j0 + ej;

	xp = (i - i0_upe) * Par_com->di;
	zp = (j0_upe - j) * Par_com->dj;

	x = xp * Par_com->cos_ftrub - zp * Par_com->sin_ftrub;
	z = xp * Par_com->sin_ftrub + zp * Par_com->cos_ftrub;

	W0[0] = -1 * x; W0[1] = 1; W0[2] =  -1 * z;
	
	normW0= norm(W0);
	for(k = 0; k < 3; k++)
		W0n[k] = W0[k] / normW0;

	rotz(-psi_Z/2, NZ);
	roty(psi_Y, NY);

	umnvectm(N0, NZ, W0);
	umnvectm(W0, NY, N);

	zerotr(N, M);

	UM_MV_3(M, W0n, WP);

	umnvectm(WP, Par_com->RotXYZ, WK);

	prmshwiz(WK, &r, az, bet);

	if(sqrt((*az) * (*az) + (*bet) * (*bet)) > umax)
		*pazb = 1;
	else
		*pazb = 0;

}

//**********************************************************************************************
//ÏÅÐÅÑ×ÅÒ ÊÎÎÐÄÈÍÀÒ ÒÎ×ÊÈ ÈÇÎÁÐÀÆÅÍÈß ÈÇ ÂÈÇÈÐÍÎÉ ÑÔÅÐÈ×ÅÑÊÎÉ  ÑÈÑÒÅÌÛ ÊÎÎÐÄÈÍÀÒ Â ÐÀÑÒÐÎÂÓÞ  ÓÏÊ
//	(ÀËÃÎÐÈÒÌ ÕÌÎ.ÎÍ.2.7.4.2)
void
XMO_OH_2742(par_com_t *Par_com, double az, double bet, double psi_Z, double psi_Y, double *i, double *j, int *pij)
{
	double xp, zp, x, z, W0[3], WP[3],
		N[3], NZ[3][3], NY[3][3], M[3][3], WK[3],
		ei, ej, i0_upe, j0_upe;

	wizshprm(1, az, bet, WK);

	umnvectm(WK, Par_com->RotXYZ_1, WP);

	rotz(-psi_Z/2, NZ);
	roty(psi_Y, NY);

	umnvectm(N0, NZ, W0);
	umnvectm(W0, NY, N);

	zerotr(N, M);

	UM_MV_3(M, WP, W0);

	x = -W0[0] * W0[1];
	z = -W0[2] * W0[1];

	xp = x * Par_com->cos_ftrub + z * Par_com->sin_ftrub;
	zp = -x * Par_com->sin_ftrub + z * Par_com->cos_ftrub;

	ei = Par_com->etta0 * psi_Y * psi_Y + Par_com->etta1 * psi_Y + Par_com->etta4 * psi_Z * psi_Z + Par_com->etta5 * psi_Z;
	ej = (Par_com->etta2 * psi_Y * psi_Y + Par_com->etta3 * psi_Y + Par_com->etta6 * psi_Z * psi_Z + Par_com->etta7 * psi_Z) / 2;
	i0_upe = Par_com->i0 + ei;
	j0_upe = Par_com->j0 + ej;

	*i = xp / Par_com->di + i0_upe;
	*j = j0_upe - zp / Par_com->dj;

	if(*i >= Ny_upk || *i < 0 || *j >= Nx_max || *j < 0)
		*pij = 1;
	else
		*pij = 0;
}

//**********************************************************************************************
//îïðåäåëåíèå óãëîâ ïîâîðîòà  çåðêàëüíîãî áëîêà ÓÏÊ íà öåëü ïî âèçèðíûì ñôåðè÷åñêèì êîîðäèíàòàì
//öåëè â ÏÑÊ ÃÀ
void
XMO_OH_276(par_com_t *Par_com, double az, double bet, double *psi_Z, double *psi_Y, int *pru)
{
	double ei, ej, i0_upe, j0_upe,
		az1, bet1;
	int pazb;

	ei = Par_com->etta0 * az * az + Par_com->etta1 * az + Par_com->etta4 * bet * bet + Par_com->etta5 * bet;
	ej = (Par_com->etta2 * az * az + Par_com->etta3 * az + Par_com->etta6 * bet * bet + Par_com->etta7 * bet) / 2;

	i0_upe = Par_com->i0 + ei;
	j0_upe = Par_com->j0 + ej;

	XMO_OH_2741(Par_com, i0_upe, j0_upe, bet, az, &az1, &bet1, &pazb);

	*psi_Y = az - (az1 - az);
	*psi_Z = bet - (bet1 - bet);

	if((*psi_Z >= Par_com->psiZ_min) && (*psi_Z <= Par_com->psiZ_max) && (*psi_Y >= Par_com->psiY_min) && (*psi_Y <= Par_com->psiY_max))
		*pru = 0;
	else
		*pru = 1;
}

//**********************************************************************************************

#ifdef OLD_BAO_SLI01
unsigned
#endif
short
Rad2Psi(double Rad)
{
    int iPsi;
#ifdef OLD_BAO_SLI01
    unsigned
#endif
    short Psi;

    iPsi = (int)(Rad / RAD_IN_PSI);
#ifdef OLD_BAO_SLI01
    Psi =  abs(iPsi);
    if (iPsi < 0)
        Psi |=  0x8000;
#else
    Psi =  (short)iPsi;
#endif

    return Psi;
}

//**********************************************************************************************

double
Psi2Rad(
#ifdef OLD_BAO_SLI01
unsigned
#endif
short Psi)
{
    return RAD_IN_PSI *
#ifdef OLD_BAO_SLI01
        SIGN_PSI(Psi) *(double)MOD_PSI(Psi);
#else
        Psi;
#endif
}

#endif

#if defined _PKOOI_O2 || !defined _BAO_PI2
/************************************************************************
	Ôóíêöèÿ		:	UM_MV_3
	Íàçíà÷åíèå	:	Óìíîæåíèå ìàòpèöû íà âåêòîp â òðåõìåðíîì ïðîñòðàíñòâå
	Îïèñàíèå	:	Ôóíêöèÿ âû÷èñëÿåò âåêòîð, êîòîðûé ÿâëåòñÿ ðåçóëüòàòîì
				:	óìíîæåíèÿ ìàòpèöû ðàçìåðîì 3õ3 íà òðåõìåðíûé âåêòîp.
				:	Âûõîäíîé âåêòîð ìîæåò ñîâïàäàòü ñ âõîäíûì âåêòîðîì.
**-----------------------------------------------------------------------
	Âõîä		:	M[][3]		- ìàòðèöà ðàçìåðîì 3õ3
				:	U[]			- âåêòîð â òðåõìåðíîì ïðîñòðàíñòâå
	Âõîä/Âûõîä	:	íåò
	Âûõîä		:	V[]			- âåêòîð â òðåõìåðíîì ïðîñòðàíñòâå,
								  êîòîðûé ÿâëÿåòñÿ ïðîèçâåäåíèåì ìàòðèöû M
								  íà âåêòîð U
	Âîçâðàò		:	íåò	
	Îøèáêè		:	íåò
**-----------------------------------------------------------------------
	Âûçîâû		:	íåò
	Ïåðåìåííûå
	-ãëîáàëüíûå	:	íåò
	-ñòàòè÷åñêèå:	íåò
	-âíåøíèå	:	íåò
	Ìàêðîñû		:	íåò
*************************************************************************/

#endif

void UM_MV_3(double M[][3], double U[], double V[])
{
	int				i, j;
	double			R[3], sum;

	for (i = 0; i < 3; i++)
		R[i] = U[i];
	for (i = 0; i < 3; i++)
	{
		sum = 0.;
		for (j = 0; j < 3; j++)
			sum += M[i][j]*R[j];
		V[i] = sum;
	}
}
