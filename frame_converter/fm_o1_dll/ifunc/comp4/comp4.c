#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "comp4.h"

unsigned long stat_tc[3], stat_cnt[2];

#define stat_cnt_cnt stat_tc[2]

typedef union bbbbbbbb {
	unsigned long w4[2];
	unsigned short w2[4];
	unsigned char b[8];
} tbbbbbbbb;
typedef union bbbb {
	unsigned long w4;
	unsigned short w2[2];
	unsigned char b[4];
} tbbbb;
typedef union bb {
	unsigned short w2;
	unsigned char b[2];
} tbb;

/* упаковка 4-х каналов фрагмента */
unsigned comp4(
    unsigned p1, /* одноканальный режим */
    unsigned short *kadr, /* массив фрагмента */
    unsigned dd, /* число опросов */
    unsigned dk, /* число каналов  */
    unsigned i4, /* индекс пакуемой 4-ки каналов */
    unsigned char *comk) /* буфер для байтовых фрагментов упаковки */
{
	register unsigned char cur1, curtcomp, btc, cntcomp;
	register unsigned char hcomk = 0; /* буфер для заголовка упаковки */
	register unsigned char comd_to_1 = 0; /* буфер для битовых фрагментов упаковки */
	unsigned short cur2, cur2_12;
	unsigned long cur4, i, j, ik, is, lim_dd;
	tbbbbbbbb cur8, prev8, diff, diffN, cur8_40;
	int stc1;
	tbbbb bbbb;
	tbb bb;
	int ibit = 0, ibitd = 0;
	unsigned short ibytec = 2, ibyte = ibytec++, ibyte1 = ibytec++, ibyted = ibytec++, 
			locibytec;

	/* сжатие 8-х байт в 4 */
#define from8to4(p8, p4) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    p4.w4 = p8.w4[0] | (p8.w4[1]<<8)

	/* сжатие 4-х байт в 2 */
#define from4to2(p4, p2) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    bbbb.w4 = p4; p2 = bbbb.w2[0] | (bbbb.w2[1]<<4)

	/* сжатие 4-х коротких слов в 2 байт*/
#define from8to2(p8, p2) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    bbbb.w4 = p8.w4[0] | (p8.w4[1]<<8);\
    p2 = bbbb.w2[0] | (bbbb.w2[1]<<4)

	/* сжатие 2-х байт в 1 */
#define from2to1(p2, p1) bb.w2 = p2; p1 = bb.b[0] | (bb.b[1]<<4)

	/* сжатие 4-х байт в 1 */
#define from4to1(p4, p1) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    bbbb.w4 = p4; bb.w2 = bbbb.w2[0] | (bbbb.w2[1]<<4);\
    p1 = bb.b[0] | (bb.b[1]<<2)

	/* сжатие 4-х коротких слов в 1 байт */
#define from8to1(p8, p1) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    bbbb.w4 = p8.w4[0] | (p8.w4[1]<<8);\
    bb.w2 = bbbb.w2[0] | (bbbb.w2[1]<<4);\
    p1 = bb.b[0] | (bb.b[1]<<2)

	/* сжатие 4-х байт в 2 при 3-х битовых значениях байтов */
#define from4to2_3(p4, p2) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    bbbb.w4 = p4; p2 = bbbb.w2[0] | (bbbb.w2[1]<<3)

	/* сжатие 4-х коротких слов в 2 при 3-х битовых значениях слов */
#define from8to2_3(p8, p2) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    bbbb.w4 = p8.w4[0] | (p8.w4[1]<<8);\
    p2 = bbbb.w2[0] | (bbbb.w2[1]<<3)

	/* сжатие 2-х байт в 12 бит при 6-ти битовых значениях байтов */
#define from2_3to2_12(p2, p1_2) bb.w2 = p2; p1_2 = bb.b[0] | (bb.b[1]<<6)

	/* сжатие 4-х коротких слов в 20 бит при 5-ти битовых значениях слов */
#define from8_5to4_20(p8, p4_20) \
    bbbb.w4 = p8.w4[0] | (p8.w4[1]<<8);\
    bbbb.w4 = ((bbbb.w4 & M1F001F00)>>3) | (bbbb.w4 & M001F001F);\
    p4_20 = bbbb.w2[0] | (bbbb.w2[1]<<10)

	/* сжатие 4-х коротких слов в 24 бит при 6-ти битовых значениях слов */
#define from8_6to4_24(p8, p4_24) \
    bbbb.w4 = p8.w4[0] | (p8.w4[1]<<8);\
    bbbb.w4 = ((bbbb.w4 & M3F003F00)>>2) | (bbbb.w4 & M003F003F);\
    p4_24 = bbbb.w2[0] | (bbbb.w2[1]<<12)

	/* сжатие 4-x коротких слов в 40 бит при 10-ти битовых значениях слов */
#define from4_10to8_40(p8, p8_40) \
    /*           bbbb.w4 = p4; printf(" \n c comp %2X %2X %2X %2X", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/\
    p8_40.w4[0] = ((p8.w4[0]&M03FF0000)>>6) | (p8.w4[0]&M000003FF);\
    p8_40.w4[1] = ((p8.w4[1]&M03FF0000)>>6) | (p8.w4[1]&M000003FF);\
    p8_40.w4[0] |= (p8_40.w4[1] << 20);\
    p8_40.w4[1] >>= 12;

	/* занесение битов в заголовок упаковки */
#define  ifcanbyteh     if (ibyte == ibyte1) ibyte1 = ibytec++;

#define inhc8(bbb, ccc)          \
{btc = (unsigned char)(bbb); \
    if ((stc1 = 8-ibit-(ccc)) >= 0) hcomk |= (btc<<stc1); \
      else hcomk |= (btc>>(-stc1));             \
      if ((ibit += (ccc))>7)  \
{comk[ibyte] = hcomk;\
    if (ibyte == ibyte1) return 1;	 \
    ibyte = ibyte1;  \
    if ((ibit -= 8)>0) hcomk = (btc<<(8-ibit)); else hcomk = 0;\
}\
}

#define inhc8_0_1          \
{if ((++ibit)>7)  \
{comk[ibyte] = hcomk;\
    /*	    if (ibyte == ibyte1) return 1;*/	 \
    ibyte = ibyte1;  \
    ibit -= 8; hcomk = 0;\
}\
}

#define inhc8_1_1 {hcomk |= (1<<(7-ibit)); inhc8_0_1}

	/* занесение счетчика типа в упаковку */
#define cnttohc if (cntcomp == 1)\
{if (curtcomp!= 0) inhc8_1_1 \
    inhc8_0_1\
}\
        else \
{ \
    /*		  stat_cnt[curtcomp] += cntcomp; stat_cnt_cnt++; */\
    if (cntcomp<5) \
    inhc8(0xC | (cntcomp-2), 4) \
          else   /* cntcomp<20 */ \
          inhc8(0xF0 | (cntcomp-5), 8) \
}

	/* учет очередного типа элемента упаковки */
#define tc_tohc(ttt) {if ((ttt) == curtcomp && cntcomp<19) {cntcomp++;}\
             else  \
{if (cntcomp>0) {cnttohc; ifcanbyteh;}  \
    cntcomp = 0; curtcomp = ttt;   \
    if (curtcomp!= 0) inhc8_1_1 \
    inhc8_0_1\
}\
    /*		     stat_tc[curtcomp]++;*/\
}
	/* занесение битов в битовую часть упаковки */
#define indc8(bbb, ccc)          \
    btc = (unsigned char)(bbb); \
    /*      printf(" \n c ind[%d].%d:%d = %2X comd_to_1 = %2X", ibyted, ibitd, stc, btc, comd_to_1); */\
    if ((stc1 = 8-ibitd-(ccc)) >= 0) comd_to_1 |= (btc<<stc1); \
      else comd_to_1 |= (btc >> (-stc1));             \
      /*      printf(",  = %2X", comd_to_1); */\
      if ((ibitd += (ccc)) > 7)  \
{comk[ibyted] = comd_to_1; ibyted = ibytec++;	 \
    if ((ibitd -= 8) > 0) comd_to_1 = (btc << (8-ibitd));\
        else comd_to_1 = 0;          \
        /*      printf(" \n c +ind[%d].%d:%d = %2X comd_to_1 = %2X", ibyted, ibitd, stc, btc, comd_to_1); */\
        /*	  printf(",  = %2X", comd_to_1); */ \
}

#define indc8_0_1          \
    if ((ibitd += 1)>7)  \
{comk[ibyted] = comd_to_1; ibyted = ibytec++;	 \
    ibitd -= 8; comd_to_1 = 0;}

#define indc8_1_1  {comd_to_1 |= (1<<(7-ibitd)); indc8_0_1}	\

	/* занесение 1-4 байт в байтовую часть упаковки */
#define toc1(t1) comk[ibytec++] = (unsigned char)t1 /*; printf("\n toc1[%d] = %2X", ibytec-1, t1)*/
#define toc2(t2) bb.w2 = (unsigned short)t2; toc1(bb.b[0]); toc1(bb.b[1])
	/*#define toc2(t2) pbb = (tbb*)t2; toc1(pbb->b[0]); toc1(pbb->b[1])*/
#define toc3(t4) bbbb.w4 = t4; toc2(bbbb.w2[0]); toc1(bbbb.b[2])
#define toc4(t4) bbbb.w4 = t4; toc2(bbbb.w2[0]); toc2(bbbb.w2[1])
#define toc5(t8) toc4(t8.w4[0]); toc1(t8.b[4])

	cntcomp = 0;
	curtcomp = no_tc;
	hcomk = 0;
	comd_to_1 = 0;
    lim_dd = (p1)? (dd + 3) / 4: dd;
	cur8.w4[0] = 0;
	cur8.w4[1] = 0;

	for (i = 0; i < lim_dd; i++) { /* по опросам */
        if (!p1)
            prev8 = cur8;
#ifdef DEBUGCOMF
		/*    bbbb.w4 = cur8;*/
		/*    printf("\n c pre4 = %2X %2X %2X %2X ", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3]);*/
#endif /*DEBUGCOMF*/
        if (!p1)
            for (j = 0; j < 4; j++) {
                if (i4 * 4 + j >= dk) /* неполная четверка каналов */
                    cur8.w2[j] = 0;
                else
                    cur8.w2[j] = kadr[(i4 * 4 + j) * dd + i];
            }
		else {
            prev8.w2[0] = (i > 0)? cur8.w2[3]: 0;
            for (j = 0; j < 4; j++) {
                is = i * 4 + j;
                ik = i4 * dd + is;
                if (is >= dd) /* неполная четверка опросов */
                    cur8.w2[j] = 0;
                else
                    cur8.w2[j] = kadr[ik];
                if (j < (4 - 1))
                    prev8.w2[j + 1] = cur8.w2[j];
            }
        }
#ifdef DEBUGCOMF
		/*    printf("  cur8 = %4X %4X %4X %4X , i = %d", (int)bbbbbbbb.w2[0], (int)bbbbbbbb.w2[1], (int)bbbbbbbb.w2[2], (int)bbbbbbbb.w2[3], i+1);*/
#endif /*DEBUGCOMF*/

		if (cur8.w4[0] == prev8.w4[0] && cur8.w4[1] == prev8.w4[1]) /* равные четверки */
		{
			tc_tohc(d_to_2_tc);
			indc8_0_1;
		} else {
            diff.w4[0] = cur8.w4[0] + Nmax - prev8.w4[0];
            diff.w4[1] = cur8.w4[1] + Nmax - prev8.w4[1];
            diffN.w4[0] = diff.w4[0] - N_2; diffN.w4[1] = diff.w4[1] - N_2;
			if ((diffN.w4[0] & M_2) == 0 && (diffN.w4[1] & M_2) == 0) {/* разность текущей и предыдущей умещается в 2 бита */
				tc_tohc(d_to_2_tc);
				indc8_1_1;
				from8to1(diffN, cur1);
#ifdef DEBUGCOMF
				/*  printf(" cur1 = %2X ", cur1);*/
#endif /*DEBUGCOMF*/
				switch (d_tc_scale[cur1]) {
				case cd0_tc:
					indc8(cd0_tc, 3);
					toc1(cur1);
					break;
				case cd1_tc:
					indc8((cd1_tc_3) | d_tc_code[cur1], 4);
					break;
				case cd21_tc:
					indc8((cd21_tc_4) | d_tc_code[cur1], 7);
					break;
				case cd22_tc:
					indc8((cd22_tc_3) | d_tc_code[cur1], 6);
					break;
				case cd3_tc:
					indc8((cd3_tc_5) | d_tc_code[cur1], 8);
					break;
				}
			} else {
				tc_tohc(d_to_3_tc);
                diffN.w4[0] = diff.w4[0] - N_3; diffN.w4[1] = diff.w4[1] - N_3;
                if ((diffN.w4[0] & M_3) == 0 && (diffN.w4[1] & M_3) == 0) {/* разность текущей и предыдущей умещается в 3 бита */
					from8to2_3(diffN, cur2);
					from2_3to2_12(cur2, cur2_12);
#ifdef DEBUGCOMF
					/*  printf(" cur2_12 = %4X cur2 = %4X", cur2_12, cur2);*/
#endif /*DEBUGCOMF*/
					indc8(cur2_12>>8, 5);
					toc1(cur2_12);
				} else {
                    diffN.w4[0] = diff.w4[0] - N_4; diffN.w4[1] = diff.w4[1] - N_4; 
                    if ((diffN.w4[0] & M_4) == 0 && (diffN.w4[1] & M_4) == 0) {/* разность текущей и предыдущей умещается в 4 бита */
						indc8(4, 3);
						from8to2(diffN, cur2);
						toc2(cur2);
					} else {
                        diffN.w4[0] = diff.w4[0] - N_5; diffN.w4[1] = diff.w4[1] - N_5;
                        if ((diffN.w4[0] & M_5) == 0 && (diffN.w4[1] & M_5) == 0) {/* разность текущей и предыдущей умещается в 5 бит */
							from8_5to4_20(diffN, cur4);
							indc8(0x60 | (cur4>>16), 7);
							toc2(cur4);
						} else {
                            diffN.w4[0] = diff.w4[0] - N_6; diffN.w4[1] = diff.w4[1] - N_6;
                            if ((diffN.w4[0] & M_6) == 0 && (diffN.w4[1] & M_6) == 0) {/* разность текущей и предыдущей умещается в 6 бит */
							    indc8(5, 3);
							    from8_6to4_24(diffN, cur4);
							    toc3(cur4);
						    } else {/* текущая четверка с нулевыми 6-ю старшими битами */
							    indc8(7, 3);
							    from4_10to8_40(cur8, cur8_40);
							    toc5(cur8_40);
						    }
                        }
					}
				}
			}
		}
		ifcanbyteh;
	} /* конец цикла по опросам */

	if (cntcomp > 0) {
		cnttohc; /* запоминание ненулевого счетчика типов */
	}
	if ((ibytec - 1) == ibyte1 && ibyte1 !=  ibyte)
		ibytec--; /* сжатие резервного байта */
	if (ibit > 0)
		comk[ibyte] = hcomk; /* запоминание последних битов упаковок */
	if (ibitd > 0)
		comk[ibyted] = comd_to_1; /* запоминание последних битов упаковок */
	else if ((ibytec - 1) == ibyted)
		ibytec--; /* сжатие резервного байта */

	/* запоминание размеров частей элементов упаковки */
	locibytec = ibytec;
	ibytec = 0;
	toc2(locibytec); /* размер области полных байтов */

	return 0;
}

/* распаковка 4-х каналов фрагмента */
unsigned recomp4(
    unsigned p1, /* одноканальный режим */
    unsigned short *kadr, /* массив указателей каналов фрагмента */
    unsigned dd, /* число опросов */
    unsigned dk, /* число каналов  */
    unsigned i4, /* индекс распакуемой 4-ки каналов */
    unsigned char *comk) /* буфер байтовых фрагментов упаковки */
{
	unsigned char cur1, curtcomp, tcomp = no_tc, btc;
	unsigned char hcomk = 0, hcomk1 = 0, /* буфер для заголовка упаковки */
	    comd_to_1 = 0;/* буфер для битовых фрагментов упаковки */
	unsigned short cur2, cur2_12, cntcomp, sizec;
	unsigned short ibytec = 0, ibyte, ibyte1, ibyted;
	unsigned long cur4, i = 0, ik, is, j, n, lim_dd, dN;
	tbbbbbbbb cur8, prev8, diff, cur8_40;
	int stc, ibit = 0, ibitd = 0;
	tbbbb bbbb;
	tbb bb;

#define fromc1(t1) t1 = comk[ibytec++]/*; printf("\nfromc1 = [%d](%2X)\n", ibytec-1, t1)*/

#define fromc2(t2) if (ibytec >= sizec) return 1; fromc1(bb.b[0]); if (ibytec >= sizec) return 1; fromc1(bb.b[1]); t2 = bb.w2

#define fromc3(t4)  fromc2(bbbb.w2[0]); if (ibytec >= sizec) return 1; bbbb.b[3] = 0; fromc1(bbbb.b[2]); t4 = bbbb.w4

#define fromc4(t4) fromc2(bbbb.w2[0]); if (ibytec >= sizec) return 1; fromc2(bbbb.w2[1]); t4 = bbbb.w4

#define fromc5(t8) fromc4(t8.w4[0]); if (ibytec >= sizec) return 1; t8.w4[1] = 0; fromc1(t8.b[4])

#define from2to4(p2, p4) p4 = p2; p4 = (p4 & M40) | ((p4 & M41)<<12);\
    /*           bbbb.w4 = p4; printf(" \n r comp %2X %2X %2X %2X , i = %d", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3], i)*/

#define from2to8(p2, p8) bbbb.w4 = p2; bbbb.w4 = (bbbb.w4 & M40) | ((bbbb.w4 & M41)<<12);\
    p8.w4[0] = bbbb.w4 & M00FF00FF;\
    p8.w4[1] = (bbbb.w4 >> 8) & M00FF00FF;\
    /*           bbbb.w4 = p4; printf(" \n r comp %2X %2X %2X %2X , i = %d", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3], i)*/

#define from1to2(p1, p2) p2 = p1; p2 = (p2 & M20) | ((p2 & M21)<<6)

#define from2_3to4(p2, p4) p4 = p2; p4 = (p4 & M40_3) | ((p4 & M41_3)<<13);\
    /*           bbbb.w4 = p4; printf(" \n r comp %2X %2X %2X %2X , i = %d", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3], i)*/

#define from2_3to8(p2, p8) bbbb.w4 = p2; bbbb.w4 = (bbbb.w4 & M40_3) | ((bbbb.w4 & M41_3)<<13);\
    p8.w4[0] = bbbb.w4 & M00FF00FF;\
    p8.w4[1] = (bbbb.w4 >> 8) & M00FF00FF;
    /*           bbbb.w4 = p4; printf(" \n r comp %2X %2X %2X %2X , i = %d", bbbb.b[0], bbbb.b[1], bbbb.b[2], bbbb.b[3], i)*/

#define from2_12to2_3(p1, p2)  p2 = (p1 & M20_6) | ((p1 & M21_6)<<2)

#define from8_40to4_10(p8_40, p8) \
    p8.w2[0] = (unsigned short)(p8_40.w4[0] & M000003FF);\
    p8.w2[1] = (unsigned short)((p8_40.w4[0] >> 10) & M000003FF);\
    p8.w2[2] = (unsigned short)((p8_40.w4[0] >> 20) & M000003FF);\
    p8.w2[3] = (unsigned short)(((p8_40.w4[0] >> 30) & M00000003) | (p8_40.w4[1] << 2));

#define from4_20to4_5(p4_20, p4) \
    p4 = ((p4_20&M000FFC00)<<6) | (p4_20&M000003FF);\
    p4 = ((p4&M03E003E0)<<3) | (p4&M001F001F);

#define from4_20to8_5(p4_20, p8) \
    bbbb.w4 = ((p4_20&M000FFC00)<<6) | (p4_20&M000003FF);\
    bbbb.w4 = ((bbbb.w4&M03E003E0)<<3) | (bbbb.w4&M001F001F);\
    p8.w4[0] = bbbb.w4 & M00FF00FF;\
    p8.w4[1] = (bbbb.w4 >> 8) & M00FF00FF;

#define from4_24to8_6(p4_24, p8) \
    bbbb.w4 = ((p4_24&M00FFF000)<<4) | (p4_24&M00000FFF);\
    bbbb.w4 = ((bbbb.w4&M0FC00FC0)<<2) | (bbbb.w4&M003F003F);\
    p8.w4[0] = bbbb.w4 & M00FF00FF;\
    p8.w4[1] = (bbbb.w4 >> 8) & M00FF00FF;

#define  ifcanbytehr     if (ibyte == ibyte1) {ibyte1 = ibytec; if (ibytec<sizec) {fromc1(hcomk1);}}

#define outhc8(bbb, ccc) stc = (ccc);  \
    if (ibyte >= sizec) return 1; \
    bbb = hcomk<<ibit; \
    bbb>>= (8-stc); \
    ibit += stc;                           \
    if (ibit>7)    \
{hcomk = hcomk1; ibyte = ibyte1;\
    if ((ibit -= 8)>0) \
{if (ibyte >= sizec) return 1; \
    bbb |= hcomk>>(8-ibit);\
}\
}

#define cntfromhc outhc8(btc, 2);             \
    if (btc<3) cntcomp = btc+2;   \
          else                       \
{outhc8(btc, 4);           \
    cntcomp = btc+5;\
}

#define outdc8(bbb, ccc) {stc = (ccc);  \
    if (ibyted >= sizec) return 1; \
    bbb = comd_to_1<<ibitd; \
    bbb >>= (8-stc); \
    if ((ibitd += stc)>7) \
{ibyted = ibytec; if (ibytec < sizec) {fromc1(comd_to_1);} \
    if ((ibitd -= 8)>0) \
{if (ibyted >= sizec) return 1; \
    bbb |= comd_to_1>>(8-ibitd);} \
}\
}

	prev8.w4[0] = 0;
	prev8.w4[1] = 0;
    if (p1)
        cur8.w2[3] = 0;

    lim_dd = (p1)? (dd + 3) / 4: dd;
    sizec = (p1)? dd: dd * 4;

	fromc2(sizec);
	ibyte = ibytec;
	fromc1(hcomk);
	ibyte1 = ibytec;
	fromc1(hcomk1);
	ibyted = ibytec;
	fromc1(comd_to_1);
#ifdef DEBUGCOMF
	printf("\n r sc = %d hc = %2X d = %2X", sizec, hcomk, comd_to_1);
#endif /*DEBUGCOMF*/
	while (i < lim_dd) {
		outhc8(curtcomp, 1);
		cntcomp = 1;
		if (curtcomp == 1) {
			outhc8(btc, 1);
			curtcomp |=  (btc << 1);
		}
        if (curtcomp == cnt_tc) {
            if (tcomp == no_tc)
                tcomp = d_to_3_tc;
            else {
                cntfromhc;
            }
		} else
			tcomp = curtcomp;
#ifdef DEBUGCOMF
		printf("\n r tcomp = %2X cntcomp = %d", tcomp, cntcomp);
#endif /*DEBUGCOMF*/
		for (n = 0; n < cntcomp; n++) {
			if (i >= lim_dd)
				break;
#ifdef DEBUGCOMF
			printf("\n r tcomp = %2X n = %d i = %d", tcomp, n, i);
#endif /*DEBUGCOMF*/

            dN = 0;
			if (tcomp == d_to_2_tc) {
				outdc8(btc, 1);
				if (btc == 0) {
                    if (p1 && i > 0)
                        cur8.w2[0] = cur8.w2[1] = cur8.w2[2] = cur8.w2[3];
                    else
                        cur8 = prev8;
				} else {
					outdc8(btc, 1);
					if (btc !=  cd1_tc) {
						outdc8(btc, 2);
						btc +=  4;
					}
					switch (btc) {
					case cd0_tc:
						fromc1(cur1);
						break;
					case cd1_tc:
						outdc8(btc, 3);
						cur1 = d1_tc_code[btc];
						break;
					case cd21_tc:
						outdc8(btc, 4);
						cur1 = d21_tc_code[btc];
						break;
					case cd22_tc:
						outdc8(btc, 3)
						cur1 = d22_tc_code[btc];
						break;
					case cd3_tc:
						outdc8(btc, 5);
						cur1 = d3_tc_code[btc];
						break;
					}
					from1to2(cur1, cur2);
					from2to8(cur2, diff);
					dN = N2;
				}
			} else { /* d_to_3_tc */
				outdc8(btc, 1);
				if (btc == 0) {
					outdc8(btc, 4);
					fromc1(cur1);
					cur2_12 = (btc << 8) | cur1;
					from2_12to2_3(cur2_12, cur2);
					from2_3to8(cur2, diff);
					dN = N3;
				} else {
					outdc8(btc, 2);
					switch (btc) {
					case 0:
						fromc2(cur2);
						from2to8(cur2, diff);
                        dN = N4;
						break;

					case 1:
						fromc3(cur4);
						from4_24to8_6(cur4, diff);
                        dN = N6;
						break;

					case 2:
						outdc8(btc, 4);
						cur4 = btc;
						fromc2(cur2);
						cur4 = (cur4 << 16) | cur2;
						from4_20to8_5(cur4, diff);
                        dN = N5;
						break;

					case 3:
						fromc5(cur8_40);
						from8_40to4_10(cur8_40, cur8);
						break;
					}
				}
			}
            if (dN) {
              if (p1) {
                dN >>= 16;
                cur8.w2[0] = cur8.w2[3] + diff.w2[0] - dN;
                cur8.w2[1] = cur8.w2[0] + diff.w2[1] - dN;
                cur8.w2[2] = cur8.w2[1] + diff.w2[2] - dN;
                cur8.w2[3] = cur8.w2[2] + diff.w2[3] - dN;
              } else {
                cur8.w4[0] = prev8.w4[0] + diff.w4[0] - dN;
                cur8.w4[1] = prev8.w4[1] + diff.w4[1] - dN;
              }
            }

            for (j = 0; j < 4; j++) {
                if (p1) {
                    is = i * 4 + j;
                    if (is >= dd) /* неполная четверка опросов */
                        break;
                    ik = i4 * dd + is;
                    kadr[ik] = cur8.w2[j];
                } else {
                    if (i4 * 4 + j >= dk) /* неполная четверка каналов */
                        break;
                    kadr[(i4 * 4 + j) * dd + i] = cur8.w2[j];
                }
            }
			i++;
#ifdef DEBUGCOMF
			if (n>0) printf("\n                   ");
			printf(" k = %2X %2X %2X %2X , i = %d", cur8.w2[0], cur8.w2[1], cur8.w2[2], cur8.w2[3], i);
#endif /*DEBUGCOMF*/
            if (!p1)
                prev8 = cur8;
		}
		ifcanbytehr;
	}

	return 0;
}

/* Упаковка фрагмента */
/* возвращает значение занятого обьема буфера упаковки */
unsigned comp4all(
    unsigned p1, /* одноканальный режим */
    unsigned short *bfr, /* массив фрагмента */
    unsigned dd, /* число опросов */
    unsigned dk, /* число каналов  */
    unsigned char *bmem, /* буфер упаковки */
    unsigned sizebmem) /* размер буфера для упаковки */
{
	unsigned curbmem = 0;
	unsigned ibytec = 0, sizec = dd * 4;
	unsigned short ls0;
	unsigned char *comk;
	unsigned kan4, errkan4, lim_kan;
	union {
		unsigned short w2;
		unsigned char b[2];
	} bb;

#define fromc1a(t1) t1 = comk[ibytec++]; /*printf("fromc1 = %2X\n", t1);*/if (ibytec>sizec) return 1

#define fromc2a(t2) fromc1a(bb.b[0]); fromc1a(bb.b[1]); t2 = bb.w2

	initcomp4();

    lim_kan = (p1)? dk: (dk + 3) / 4;

	/*  for(kan4 = 0; kan4<1; kan4++) */
	for (kan4 = 0; kan4 < lim_kan; kan4++) {
#ifdef DEBUGCOMF
        printf("c kan4 =  %d\n", kan4);
#endif /*DEBUGCOMF*/
		if (curbmem + dd * 5 > sizebmem) {
			curbmem = 0;
			errkan4 = kan4;
			break;
		}
		comk = (unsigned char *) (&(bmem[curbmem]));
#ifdef DEBUGCOMF
        printf(" comk =  %p\n", comk);
#endif /*DEBUGCOMF*/

		if (comp4(p1, bfr, dd, dk, kan4, comk) !=  0) {
			curbmem = 0;
			errkan4 = kan4;
			break;
		}
		ibytec = 0;
		fromc2a(ls0);
		curbmem += ls0;
	}
	if (curbmem == 0)
        printf("!!! вышли за пределы буфера при упаковке %d\n", errkan4);
	return curbmem;
}

/* Распаковка фрагмента */
unsigned rec4all(
    unsigned p1, /* одноканальный режим */
    unsigned short *bnewfr, /* массив буфера распакованного фрагмента */
    unsigned dd, /* число опросов */
    unsigned dk, /* число каналов  */
    unsigned char *bmem, /* буфер упаковки */
    unsigned sizebmem) /* размер буфера упаковки */
{
	unsigned char *comk;
	unsigned kan4, lim_kan, scomk, comerr1 = 0, comerr2 = 0, comerrkan4,
        ibytec = 0, sizec;
	unsigned curbmem = 0;
	unsigned short ls0;
	union {
		unsigned short w2;
		unsigned char b[2];
	} bb;

#define fromc1b(t1) t1 = comk[ibytec++]; /*printf("fromc1 = %2X\n", t1);*/if (ibytec>sizec) return 1

#define fromc2b(t2) fromc1b(bb.b[0]); fromc1b(bb.b[1]); t2 = bb.w2

	initcomp4();

    lim_kan = (p1)? dk: (dk + 3) / 4;
    sizec = (p1)? dd: dd * 4;

  if (sizebmem < 2) {
      comerr2++;
      printf("!!! недостаточный размер упаковки: %d\n", sizebmem);
  } else {
	for (kan4 = 0; kan4 < lim_kan; kan4++) {
#ifdef DEBUGCOMF
        printf("r kan4 =  %d\n", kan4);
#endif /*DEBUGCOMF*/
		comk = (unsigned char *) (&(bmem[curbmem]));

		ibytec = 0;
		fromc2(ls0);
		curbmem += ls0;
        if (ls0 == 0 || curbmem > sizebmem) {
			comerr1++;
			comerrkan4 = kan4;
			break;
		}
		scomk = recomp4(p1, bnewfr, dd, dk, kan4, comk);
		if (scomk !=  0) {
			comerr2++;
            printf("!!! вышли за пределы упаковки 2 %d\n", kan4);
            break;
		}
	}
	if (comerr1 > 0)
        printf("!!! вышли за пределы буфера упаковки 1 %d\n", comerrkan4);
  }
	return (comerr1 + comerr2);
}

/*#include "comp4_1k.c"*/
