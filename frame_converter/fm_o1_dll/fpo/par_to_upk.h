/*
 * СПО-БО, Заголовочный файл par_to_upk.h
 *
 */

{
#ifndef _BAO_PI2
{
    7,	/* Amin0 */
    13,	/* Amin1 */
    23,	/* Amin2 */
    41,	/* Amin3 */
    71,	/* Amin4 */
    126,	/* Amin5 */
    221,	/* Amin6 */
    401,	/* Amin7 */
},
{
    12,	/* Amax0 */
    22,	/* Amax1 */
    40,	/* Amax2 */
    70,	/* Amax3 */
    125,	/* Amax4 */
    220,	/* Amax5 */
    400,	/* Amax6 */
#if defined _BAO_KA1
    682,	/* Amax7 */
#elif defined _BAO_KA2
    683,	/* Amax7 */
#else
    668,	/* Amax7 */
#endif
},
{
    10,	/* A0 */
    18,	/* A1 */
    32,	/* A2 */
    56,	/* A3 */
    98,	/* A4 */
    173,	/* A5 */
    311,	/* A6 */
#if defined _BAO_KA1
    542,	/* A7 */
#elif defined _BAO_KA2
    542,	/* A7 */
#else
    545,	/* A7 */
#endif
},
#else
{
    3,	/* Amin0 */
    7,	/* Amin1 */
    13,	/* Amin2 */
    26,	/* Amin3 */
    51,	/* Amin4 */
    101,	/* Amin5 */
    201,	/* Amin6 */
    411,	/* Amin7 */
},
{
    7,	/* Amax0 */
    13,	/* Amax1 */
    26,	/* Amax2 */
    51,	/* Amax3 */
    101,	/* Amax4 */
    201,	/* Amax5 */
    411,	/* Amax6 */
    821,	/* Amax7 */
},
{
    5,	/* A0 */
    10,	/* A1 */
    19,	/* A2 */
    39,	/* A3 */
    76,	/* A4 */
    151,	/* A5 */
    306,	/* A6 */
    616,	/* A7 */
},
#endif
    10,	/* Wend */
    20,	/* W12per */
    10,	/* W23per */
{
    25.0,	/* Wsopr00 */
    0.0,	/* Wsopr01 -30.0*/
    20.0,	/* Wsopr02 */
},
{
    20.0,	/* Wprop0 */
    10.0,	/* Wprop1 */
    5.0,	/* Wprop2 */
},
{
    15.0,	/* Wzav00 */
    -20.0,	/* Wzav01 -30.0*/
    -25.0,	/* Wzav02 */
},
    5.0, //8.0,	/* n2 */
    4.0,	/* n3 */
#ifndef _BAO_PI2
{
{
    42,	/* dstr0x_1 */
    14,	/* dstr0y_1 */
},
{
    36,	/* dstr1x_1 */
    12,	/* dstr1y_1 */
},
{
    24,	/* dstr2x_1 */
    12,	/* 8dstr2y_1 */
},
},
{
{
    60,	/* dstr0x_12 */
    20,	/* dstr0y_12 */
},
{
    54,	/* dstr1x_12 */
    18,	/* dstr1y_12 */
},
{
    42,	/* dstr2x_12 */
    14,	/* dstr2y_12 */
},
},
{
{
    40,	/* dstr0x_per */
    30,	/* dstr0y_per */
},
{
    40,	/* dstr1x_per */
    30,	/* dstr1y_per */
},
{
    40,	/* dstr2x_per */
    30,	/* dstr2y_per */
},
},
#else
{
{
    8,	/* dstr0x */
    6,	/* dstr0y */
},
{
    6,	/* dstr1x */
    6,	/* dstr1y */
},
{
    6,	/* dstr2x */
    6,	/* dstr2y */
},
},
{
{
    8,	/* dstr0x */
    6,	/* dstr0y */
},
{
    6,	/* dstr1x */
    6,	/* dstr1y */
},
{
    6,	/* dstr2x */
    6,	/* dstr2y */
},
},
{
{
    8,	/* dstr0x */
    6,	/* dstr0y */
},
{
    6,	/* dstr1x */
    6,	/* dstr1y */
},
{
    6,	/* dstr2x */
    6,	/* dstr2y */
},
},
#endif
{
#ifndef _BAO_PI2
    1.44,	/* SigmA0 */
    2.59,	/* SigmA1 */
    4.9,	/* SigmA2 */
    8.37,	/* SigmA3 */
    15.6,	/* SigmA4 */
    27.13,	/* SigmA5 */
    51.67,	/* SigmA6 */
    82.85,	/* SigmA7 */
#else
    1.15,	/* SigmA0 */
    1.73,	/* SigmA1 */
    3.75,	/* SigmA2 */
    7.22,	/* SigmA3 */
    14.43,	/* SigmA4 */
    28.87,	/* SigmA5 */
    60.62,	/* SigmA6 */
    118.36,	/* SigmA7 */
#endif
},
{
    4.43,	/* MAf00 */
    8.71,	/* MAf01 */
    15.9,	/* MAf03 */
    15.96,	/* MAf02 */
    15.94,	/* MAf04 */
    15.94,	/* MAf05 */
    16.46,	/* MAf06 */
    17,	/* MAf07 */
},
{
    0.57,	/* sigAf00 */
    0.78,	/* sigAf01 */
    0.64,	/* sigAf02 */
    0.85,	/* sigAf03 */
    1.13,	/* sigAf04 */
    0.93,	/* sigAf05 */
    0.78,	/* sigAf06 */
    1.11,	/* sigAf07 */
},
{
    5.35,	/* MAf10 */
    8.52,	/* MAf11 */
    12.38,	/* MAf12 */
    16.2,	/* MAf13 */
    19.89,	/* MAf14 */
    23.71,	/* MAf15 */
    25.17,	/* MAf16 */
    28.2,	/* MAf17 */
},
{
    1.12,	/* sigAf10 */
    1.53,	/* sigAf11 */
    2.09,	/* sigAf12 */
    2.32,	/* sigAf13 */
    3.28,	/* sigAf14 */
    4.61,	/* sigAf15 */
    6.12,	/* sigAf16 */
    7,	/* sigAf17 */
},
{
    4,	/* Nmin0 */
    10,	/* Nmin1 */
    10,	/* Nmin2 */
},
{
    2,	/* Vmin0 */
    5,	/* Vmin1 */
    8.4,	/* Vmin2 */
},
{
    10,	/* Vmax0 */
    29,	/* Vmax1 */
    39,	/* Vmax2 */
},
{
    500,/* Tmax0, откладываем контроль до определения типа */
    500,/* Tmax1 */
    500,	/* Tmax2 */
},
{
    7.5,	/* Rmin0 */
    10,	/* Rmin1 */
    10,	/* Rmin2 */
},
{
    6,	/* LRmax0 */
    2,	/* LRmax1 */
    2,	/* LRmax2 */
},
0, 0, 0, 0, /* deleted alfa_min, beta_min, alfa_max, beta_max,*/
    10,	/* c01_min */
    0,	/* c11_min */
{
    0,	/* Npr_max0 */
    2,	/* Npr_max1 */
    2,	/* Npr_max2 */
},
    0,	/* h */
    0.5,	/* z */
    0.2,	/* za */
    4.104,	/* dTk */
#ifndef _BAO_PI2
    0.0026859,	/* Tstr */
    5.83E-7,	/* Totsch */
#else
    0.00268586,	/* Tstr */
    5.828697E-7,	/* Totsch */
#endif
{
    0.1,	/* S0 */
    0.8,	/* S1 */
    1,	/* S2 */
    0.8,	/* S3 */
    0.1,	/* S4 */
},
    4,	/* Ncan_min */
    2,	/* n_pix_max */
    15.0,	/* Wpad */
    60.0,	/* tpad_max */
#ifndef NEW_NEV_TO
    22.0,	/* Nev_max */
    40.0,	/* Nev_max_2 */
#else
    7.0,	/* Nev_max */
    12.0,	/* Nev_max_2 */
#endif
#ifndef _BAO_PI2
#if defined _BAO_KA1
    0.42,	/* C_NEVYAZKI */
#elif defined _BAO_KA2
    0.44,	/* C_NEVYAZKI */
#else
    0.3,	/* C_NEVYAZKI */
#endif
#if defined _BAO_KA1
    3.0,	/* SigmX */
    1.1,	/* SigmY */
#elif defined _BAO_KA2
    3.2,	/* SigmX */
    1.1,	/* SigmY */
#else
    3.0,	/* SigmX */
    1.0,	/* SigmY */
#endif
    4,	/* C1_MIN */
#ifndef _PKOOI_O2
    0,	/* LOC_MAX_U10 */
#else
    1,	/* LOC_MAX_U10 */
#endif
#else
    0.25,	/* C_NEVYAZKI */
    1.0,	/* SigmX */
    0.5,	/* SigmY */
    8,	/* C1_MIN */
    0,	/* LOC_MAX_U10 */
#endif
    7,	/* Npix_drob */
    6,	/* Ncmin_loc */
    2,	/* Nsb_pdr_max*/
    5, 	/* Nsb_max*/
    82, 	/* Nsdv_max*/
	5,	/*K_CELEPOD_1NBU*/
	2,	/*K_CELEPOD_1BU*/
#if defined _BAO_KA1
    2.9559,	/* Dxy */
#elif defined _BAO_KA2
    3.0157,	/* Dxy */
#else
    3.0232,	/* Dxy */
#endif
{
	4,//1,/*Ndef_max[0]*/
	4,/*Ndef_max[1]*/
	4,/*Ndef_max[2]*/
},
	4,/*N_def_pdr_max_vzm*/
	40, /*Ntr_max*/
	50,/*delta_x0*/
#ifdef _NEW_JV
	5,/*Nmin_jv*/
	4.104,/*dT_sis*/
	60.0,/*dT_sis1*/
	90.0,/*dT_sis2*/
#endif
}
