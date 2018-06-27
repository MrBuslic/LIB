/*
 * СПО-БО, Заголовочный файл par_fk.h
 * $Revision: 1.6 $
 *
 */

#ifndef _par_fk_H
#define _par_fk_H

/* Матрица эталонных сигналов */
#define NST_MAX 10 /* Максимальное число столбцов */
#define NSB_MAX  3  /* Максимальное число строк */

typedef struct
{
    int xS, yS, dxS, dyS;
}
sth_t;

typedef struct
{
    int NS, DS;
    double H1n0, H1v0, H2n0, H2v0,
        H1n1, H1v1, H2n1, H2v1,
        H3n0, H3v0, H4n0, H4v0,
        H3n1, H3v1, H4n1, H4v1,
        H5, H6;
    int KP;
    int NSB, NST, M[NSB_MAX][NST_MAX];
    int NS_2, SSB[4], SST[4];
}
par0_fk_t;

typedef struct
{
    double Nmax, Nmin;
    double Ndmax, Ndmin;
}
par1_fk_t;

typedef struct
{
    par0_fk_t Par0;
    par1_fk_t Par1;
}
par_fk_t;

#endif
