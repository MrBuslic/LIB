
#ifndef MIN
#define MIN(a,b) ((a)<(b) ? (a):(b))
#define MAX(a,b) ((a)>(b) ? (a):(b))
#endif

/* типы упакованных */
#define  d_to_2_tc  0  /* разностные <=2 */
#define  d_to_3_tc  1  /* разностные >2 */
#define  cnt_tc  3  /* счетчик      */
#define  no_tc  8
#define  cd0_tc 7
#define  cd1_tc 0
#define  cd21_tc 4
#define  cd22_tc 5
#define  cd3_tc 6
#define  cd1_tc_3 0
#define  cd21_tc_4 64
#define  cd22_tc_3 40
#define  cd3_tc_5 192

void initcomp4(void);
unsigned comp4(unsigned p1, unsigned short  *kadr, unsigned dd, unsigned dk, unsigned i4, unsigned char *comk);
unsigned recomp4(unsigned p1, unsigned short *kadr, unsigned dd, unsigned dk, unsigned i4, unsigned char *comk);
unsigned comp4all(unsigned p1, unsigned short *bfr, unsigned dd, unsigned dk, unsigned char *bmem, unsigned sizebmem);
unsigned rec4all(unsigned p1, unsigned short *bnewfr, unsigned dd, unsigned dk, unsigned char *bmem, unsigned sizebmem);

const
unsigned char
 N4K=8
,N2K=2
,N3K=4
,M20=0x33
,M21=0xCC
;

/* маски упаковок */
#define _N1 0x00010001L
#define _N2 0x00020002L
#define _N3 0x00040004L
#define _N4 0x00080008L
#define _N5 0x00100010L
#define _N6 0x00200020L
#define _Nmax 0x04000400L
#define _M_F 0xFFFFFFFFL

const /* маски упаковок */
unsigned long
 N1=_N1
,N2=_N2
,N3=_N3
,N4=_N4
,N5=_N5
,N6=_N6
,Nmax=_Nmax
,M_F=_M_F
,N_2=(_Nmax - _N2)
,N_3=(_Nmax - _N3)
,N_4=(_Nmax - _N4)
,N_5=(_Nmax - _N5)
,N_6=(_Nmax - _N6)
,M_2=_M_F - (_N2 + _N1)
,M_3=_M_F - (_N3 + _N2 + _N1)
,M_4=_M_F - (_N4 + _N3 + _N2 + _N1)
,M_5=_M_F - (_N5 + _N4 + _N3 + _N2 + _N1)
,M_6=_M_F - (_N6 + _N5 + _N4 + _N3 + _N2 + _N1)

,M03FF0000=0x03FF0000L
,M00000003=0x00000003L

,M000000FF=0x000000FFL
,MFFF00000=0xFFF00000L
,M000FFFFF=0x000FFFFFL
;

unsigned long
 M00FF00FF=0x00FF00FFL

,M3F003F00=0x3F003F00L
,M003F003F=0x003F003FL
,M00FFF000=0x00FFF000L
,M00000FFF=0x00000FFFL
,M0FC00FC0=0x0FC00FC0L
,M000FFC00=0x000FFC00L
,M000003FF=0x000003FFL
,M03E003E0=0x03E003E0L
,M001F001F=0x001F001FL
,M1F001F00=0x1F001F00L
;
const /* маски распаковок */
unsigned short
 M40=0x0F0F
,M41=0xF0F0
,M40_3=0x0707
,M41_3=0x3838
,M20_6=0x003F
,M21_6=0x0FC0
;
const
unsigned char
/* коды для выбора номера большой амплитуды в четверке */
 numcod[16]=
{
  5    /* 0000 */
 ,3    /* 0001 */
 ,2    /* 0010 */
 ,4    /* 0011 */
 ,1    /* 0100 */
 ,4    /* 0101 */
 ,4    /* 0110 */
 ,6    /* 0111 */
 ,0    /* 1000 */
 ,4    /* 1001 */
 ,4    /* 1010 */
 ,6    /* 1011 */
 ,4    /* 1100 */
 ,4    /* 1101 */
 ,6    /* 1110 */
 ,6    /* 1111 */
}
/* коды для упаковки изменений в 1 в 3 бита */
,d1_tc_code[8]=
{
  0x6A /* 0110 1010 */
 ,0x9A /* 1001 1010 */
 ,0xA6 /* 1010 0110 */
 ,0xA9 /* 1010 1001 */
 ,0xEA /* 1110 1010 */
 ,0xBA /* 1011 1010 */
 ,0xAE /* 1010 1110 */
 ,0xAB /* 1010 1011 */
}
/* коды для упаковки изменений в 2 в 4 бит */
,d21_tc_code[16]=
{
  0x7A /* 0111 1010 */
 ,0x6E /* 0110 1110 */
 ,0x6B /* 0110 1011 */
 ,0x9E /* 1001 1110 */
 ,0x9B /* 1001 1011 */
 ,0xA7 /* 1010 0111 */

 ,0xDA /* 1101 1010 */
 ,0xE6 /* 1110 0110 */
 ,0xE9 /* 1110 1001 */
 ,0xB6 /* 1011 0110 */
 ,0xB9 /* 1011 1001 */
 ,0xAD /* 1010 1101 */

 ,0xFA /* 1111 1010 */
 ,0xEE /* 1110 1110 */
 ,0xEB /* 1110 1011 */
 ,0xBE /* 1011 1110 */
}
/* коды для упаковки изменений в 2 в 3 бит */
,d22_tc_code[8]=
{
  0xBB /* 1011 1011 */
 ,0xAF /* 1010 1111 */

 ,0x5A /* 0101 1010 */
 ,0x66 /* 0110 0110 */
 ,0x69 /* 0110 1001 */
 ,0x96 /* 1001 0110 */
 ,0x99 /* 1001 1001 */
 ,0xA5 /* 1010 0101 */
}
/* коды для упаковки изменений в 3 в 5 бит */
,d3_tc_code[32]=
{
  0x95 /* 1001 0101 */
 ,0x97 /* 1001 0111 */
 ,0x9D /* 1001 1101 */
 ,0x9F /* 1001 1111 */
 ,0xB5 /* 1011 0101 */
 ,0xB7 /* 1011 0111 */
 ,0xBD /* 1011 1101 */
 ,0xBF /* 1011 1111 */

 ,0x65 /* 0110 0101 */
 ,0x67 /* 0110 0111 */
 ,0x6D /* 0110 1101 */
 ,0x6F /* 0110 1111 */
 ,0xE5 /* 1110 0101 */
 ,0xE7 /* 1110 0111 */
 ,0xED /* 1110 1101 */
 ,0xEF /* 1110 1111 */

 ,0x59 /* 0101 1001 */
 ,0x5B /* 0101 1011 */
 ,0x79 /* 0111 1001 */
 ,0x7B /* 0111 1011 */
 ,0xD9 /* 1101 1001 */
 ,0xDB /* 1101 1011 */
 ,0xF9 /* 1111 1001 */
 ,0xFB /* 1111 1011 */

 ,0x56 /* 0101 0110 */
 ,0x5E /* 0101 1110 */
 ,0x76 /* 0111 0110 */
 ,0x7E /* 0111 1110 */
 ,0xD6 /* 1101 0110 */
 ,0xDE /* 1101 1110 */
 ,0xF6 /* 1111 0110 */
 ,0xFE /* 1111 1110 */
}
;
unsigned char d_tc_scale[256]  /* шкала типов кодов упаковки*/
   , d_tc_code[256]   /* шкала кодов кодировки     */
   ;

/* Инициализация шкал кодировок упаковок 4 байт в 1 */
void initcomp4(void)
 {int i;
  for(i=0; i<256; i++) d_tc_scale[i]=cd0_tc;
  for(i=0; i<8; i++) d_tc_scale[d1_tc_code[i]]=cd1_tc;
  for(i=0; i<16; i++) d_tc_scale[d21_tc_code[i]]=cd21_tc;
  for(i=0; i<8; i++) d_tc_scale[d22_tc_code[i]]=cd22_tc;
  for(i=0; i<32; i++) d_tc_scale[d3_tc_code[i]]=cd3_tc;

  for(i=0; i<8; i++) d_tc_code[d1_tc_code[i]]=i;
  for(i=0; i<16; i++) d_tc_code[d21_tc_code[i]]=i;
  for(i=0; i<8; i++) d_tc_code[d22_tc_code[i]]=i;
  for(i=0; i<32; i++) d_tc_code[d3_tc_code[i]]=i;
 }
