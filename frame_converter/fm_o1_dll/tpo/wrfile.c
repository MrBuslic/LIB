/*
 * Средства архивации входа-выхода ФПМ
 *
 * $Revision: 1.0 $
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#include "../fpo/structs.h"
#include "../fpo/SD.h"
#include "../fpo/par_mod.h"

#include "../tpo/ils_def.h"

#ifdef SGNT
const uint32_t            msz = 0x08040201L;  /* for signature */
#endif

#define KOLF_film       2           /* число файлов за фильм */
#define MAX_kolkvfilm   300         /* число кадров в фильме */

/* Запись параметров ФПМ */
int32_t
writeparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,     /* номер ФПМ */
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              tnkadra)    /* время начала кадра */
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            i;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* индекс по массиву инф.-лог. схемы */
    i = ifpm[numfpm].setofiel_fpm[numpar];

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(strcat(strcat(nf, path), "/f1_"), ils[i].name_iel), ".bbb");

    /* вычисление размера заполненной области */
    shapkf.razmb = ils[i].valueram_iel* ils[i].kolel;

    /* номер кадра */
    shapkf.nk = nkadra;

    /* время начала кадра */
    shapkf.tn = tnkadra;

    /* открытие файла на перезапись */
    f = fopen(nf, "wb");

    if (f != NULL) {
        /* удалось открыть файл */
        printf("ФАЙЛ %s открыт по записи\n", nf);

        /* запись шапки заполненной области  */
        cnt = fwrite(&shapkf, sizeof (shapkaf_t), 1, f);

        if (cnt != 1) {
            status = 1;
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
        } else if (shapkf.razmb) {
            /* размер заполненной области не нулевой - есть что записать */
            cnt = fwrite(getpi_eils(ukils, i), sizeof (uint8_t), shapkf.razmb, f);
            if (cnt != shapkf.razmb) {
                status = 1;
                printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            }
        }
        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s НЕ согли открыть по записи"
            " для par[%d] fpm[%d] ils[%d] (writeparamfpm)\n",
            nf, numpar, numfpm, i);
    }
    return status;
}

#ifdef SGNT
/* Конвертация данных фильма с учетом их сигнатуры */
int32_t
sgnt_convert(
    uint8_t             *ukaz_ielbeg,
    uint16_t            valueram_iel,
    uint8_t             *sgnt,
    uint16_t            kolel)
{
    uint8_t             *pmsz = (uint8_t *) & msz;
    uint16_t            ind, i, j, sizeoft, numt, sgnt_curt, izt4, izt3, izt2;
    uint8_t             cur_uint8, *curukaz_iel, *ukaz_iel= ukaz_ielbeg;

    for (ind = 0; ind < kolel; ind++) {
        i = 0;
        sizeoft = 0;
        izt4 = 0;
        izt3 = 0;
        izt2 = 0;
        while ((sgnt_curt = sgnt[i]) != 0) {
            if (sgnt_curt > 4) {
                numt = sgnt_curt;
                sgnt_curt = sgnt[++i];
            } else {
                numt = 1;
            }
            if (sgnt_curt == 4) {
                /* double */
                izt4 = 1;
                sizeoft = 8 * (int)((sizeoft + 7) / 8);
                curukaz_iel= ukaz_iel+ sizeoft;
                for (j = 0; j < numt; j++) {
                    cur_uint8 = curukaz_iel[0];
                    curukaz_iel[0] = curukaz_iel[7];
                    curukaz_iel[7] = cur_uint8;
                    cur_uint8 = curukaz_iel[1];
                    curukaz_iel[1] = curukaz_iel[6];
                    curukaz_iel[6] = cur_uint8;
                    cur_uint8 = curukaz_iel[2];
                    curukaz_iel[2] = curukaz_iel[5];
                    curukaz_iel[5] = cur_uint8;
                    cur_uint8 = curukaz_iel[3];
                    curukaz_iel[3] = curukaz_iel[4];
                    curukaz_iel[4] = cur_uint8;
                    curukaz_iel+= 8;
                }
            } else if (sgnt_curt == 3) {
                /* float, long */
                izt3 = 1;
                sizeoft = 4 * (int)((sizeoft + 3) / 4);
                curukaz_iel= ukaz_iel+ sizeoft;
                for (j = 0; j < numt; j++) {
                    cur_uint8 = curukaz_iel[0];
                    curukaz_iel[0] = curukaz_iel[3];
                    curukaz_iel[3] = cur_uint8;
                    cur_uint8 = curukaz_iel[1];
                    curukaz_iel[1] = curukaz_iel[2];
                    curukaz_iel[2] = cur_uint8;
                    curukaz_iel+= 4;
                }
            } else if (sgnt_curt == 2) {
                /* short */
                izt2 = 1;
                sizeoft = 2 * (int)((sizeoft + 1) / 2);
                curukaz_iel= ukaz_iel+ sizeoft;
                for (j = 0; j < numt; j++) {
                    cur_uint8 = curukaz_iel[0];
                    curukaz_iel[0] = curukaz_iel[1];
                    curukaz_iel[1] = cur_uint8;
                    curukaz_iel+= 2;
                }
            }
            sizeoft += (pmsz[sgnt_curt - 1] * numt);
            i++;
        }
        if (izt4 == 1)
            sizeoft = 8 * (int)((sizeoft + 7) / 8);
        else if (izt3 == 1)
            sizeoft = 4 * (int)((sizeoft + 3) / 4);
        else if (izt2 == 1)
            sizeoft = 2 * (int)((sizeoft + 1) / 2);
        if (sizeoft != valueram_iel) {
            printf("Error на сигнатуре: sizeoft (%d) != valueram_iel(%d)\n",
                   sizeoft, valueram_iel);
            return 1;
        }
        ukaz_iel+= sizeoft;
    }
    return 0;
}
#endif

/* Чтение параметров ФПМ */
int32_t
readparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,     /* номер ФПМ */
    uint16_t            numpar,     /* индекс */
    uint32_t            *nkadra,     /* номер кадра */
    double              *tnkadra)    /* время начала кадра */
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            i;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* индекс по массиву инф.-лог. схемы */
    i = ifpm[numfpm].setofiel_fpm[numpar];

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(strcat(strcat(nf, path), "/f1_"), ils[i].name_iel), ".bbb");

    /*  открытие файла на чтение */
    f = fopen(nf, "rb");

    if (f != NULL) {
        /*  файл открыт по чтению */
        printf("ФАЙЛ %s открыт по чтению\n", nf);

        /* чтение шапки заполненной области  */
        cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);

        if (cnt != 1) {
            status = 1;
            printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
        } else {
#ifdef SGNT
            status = sgnt_convert(
                (uint8_t *) & shapkf,
                sizeof (shapkaf_t),
                sgnshapkaf_t,
                1);
            if (status) {
                fclose(f);
                return 1;
            }
#endif
            *nkadra = shapkf.nk;    /* номер кадра */
            *tnkadra = shapkf.tn;   /* время начала кадра */
            ils[i].kolel = (uint32_t) (shapkf.razmb / ils[i].valueram_iel);
            if (shapkf.razmb) {
                /* размер заполненной области не ноль: чтение */
                cnt = fread(getpi_eils(ukils, i), sizeof (uint8_t), shapkf.razmb, f);
                if (cnt != shapkf.razmb) {
                    printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
#ifdef SGNT
                } else {
                    status = sgnt_convert(
                        (uint8_t *)getpi_eils(ukils, i),
                        ils[i].valueram_iel,
                        ils[i].sgnt,
                        ils[i].kolel);
#endif
                }
            }
        }
        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по чтению", nf);
    }
    return status;
}

/* Контроль целостности данных ФПМ */
int32_t
checkparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,
    uint16_t            numpar)
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            i, ii;
    uint8_t             *ukaz_iel;
    FILE                *f;
    shapkaf_t           shapkf;  /* шапка кадра */
    uint8_t             *buf;   /* указатель на буфер чтения файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* индекс по массиву инф.-лог. схемы */
    i = ifpm[numfpm].setofiel_fpm[numpar];

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(strcat(strcat(nf, path), "/f1_"), ils[i].name_iel), ".bbb");

    /*  открытие файла на чтение */
    f = fopen(nf, "rb");

    if (f != NULL) {
        /*  файл открыт по чтению */
        printf("ФАЙЛ %s открыт по чтению\n", nf);

        /* чтение шапки заполненной области  */
        cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);

        if (cnt != 1) {
            status = 1;
            printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
        } else {
#ifdef SGNT
            status = sgnt_convert(
                (uint8_t *) & shapkf,
                sizeof (shapkaf_t),
                sgnshapkaf_t,
                1);
            if (status) {
                fclose(f);
                return 1;
            }
#endif
            ils[i].kolel = (uint32_t) (shapkf.razmb / ils[i].valueram_iel);
            if (shapkf.razmb) {
                /* размер заполненной области не ноль: чтение */

                /* выделение памяти под буфер чтения   */
                buf = (uint8_t *) calloc(shapkf.razmb, sizeof (uint8_t));
                if (buf != NULL) {
                    /* память выделена - чтение файла */
                    cnt = fread(getpi_eils(ukils, i), sizeof (uint8_t), shapkf.razmb, f);
                    if (cnt != shapkf.razmb) {
                        status = 1;
                        printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
#ifdef SGNT
                    } else {
                        status = sgnt_convert(
                            (uint8_t *)getpi_eils(ukils, i),
                            ils[i].valueram_iel,
                            ils[i].sgnt,
                            ils[i].kolel);
#endif
                    }
                    if (!status) {
                    	ukaz_iel = (uint8_t *)getpi_eils(ukils, i);
                        for (ii = 0;ii < shapkf.razmb;ii++) {
                            if (ukaz_iel[ii] != buf[ii]) {
                                /* несличение информации - криминал */
                                status = 2;
                                break;
                            }
                        }
                    }
                    free(buf);
                } else {
                    status = 1;
                    printf("Error: нет памяти для буфера чтения из ФАЙЛа %s\n", nf);
                }
            }
        }
        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по чтению", nf);
    }
    return status;
}

/* Запись в хвост файла фильма - добавление */
int32_t
writefilmparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,     /* номер ФПМ */
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              tnkadra)    /* время начала кадра */
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            i;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    uint16_t            numf;       /* номер файла     */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* индекс по массиву инф.-лог. схемы */
    i = ifpm[numfpm].setofiel_fpm[numpar];

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    numf = (uint16_t) ((nkadra % (2 * MAX_kolkvfilm)) / MAX_kolkvfilm);
    if (numf)
        strcat(strcat(strcat(strcat(nf, path), "/f2_"), ils[i].name_iel), ".bbb");
    else
        strcat(strcat(strcat(strcat(nf, path), "/f1_"), ils[i].name_iel), ".bbb");

    /* вычисление размера заполненной области */
    shapkf.razmb = (uint32_t) (ils[i].valueram_iel* ils[i].kolel);

    /* номер кадра         */
    shapkf.nk = (uint32_t)nkadra;
    /* время начала кадра  */
    shapkf.tn = (double)tnkadra;

    /*  открытие файла на запись */
    if ((nkadra % (2*MAX_kolkvfilm)) == 0) {
        /* первичное открытие файла  */
        f = fopen(nf, "wb");
    } else { /* запись в конец файла - добавление в хвост */
        f = fopen(nf, "ab");
    }

    if (f != NULL) {
        /*  файл открыт по записи */
        cnt = fwrite(&shapkf, sizeof (shapkaf_t), 1, f);
        if (cnt != 1) {
            status = 1;
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
        } else if (shapkf.razmb) {
            /* размер заполненной области не нулевой - есть что записать */
            cnt = fwrite(getpi_eils(ukils, i), sizeof (uint8_t), shapkf.razmb, f);
            if (cnt != shapkf.razmb) {
                status = 1;
                printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            }
        }
        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s НЕ согли открыть по записи"
            " для par[%d] fpm[%d] ils[%d] (writefilmparamfpm)\n",
            nf, numpar, numfpm, i);
    }
    return status;
}

/* Чтение фильма по номеру кадра */
int32_t
readfilmparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,     /* номер ФПМ */
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra)   /* время начала кадра */
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            i, ii;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    uint32_t            numf;       /* номер файла */
    int                 res;
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* индекс по массиву инф.-лог. схемы */
    i = ifpm[numfpm].setofiel_fpm[numpar];

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    numf = (nkadra % (2 * MAX_kolkvfilm)) / MAX_kolkvfilm;
    if (numf)
        strcat(strcat(strcat(strcat(nf, path), "/f2_"), ils[i].name_iel), ".bbb");
    else
        strcat(strcat(strcat(strcat(nf, path), "/f1_"), ils[i].name_iel), ".bbb");

    /*  открытие файла на чтение */
    f = fopen(nf, "rb");
    if (f != NULL) {
        /*  файл открыт по чтению */
        for (ii = 0; ii < MAX_kolkvfilm;ii++) {  /*  цикл по записям - кадрам */
            /* чтение шапки заполненной области  */
            cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);
            if (cnt != 1) {
                status = 1;
                printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                break;
            } else if (feof(f)) {
                status = 1;
                printf("Error: Неожиданный конец ФАЙЛ %s кадр N %5d\n", nf, nkadra);
                break;
            }
#ifdef SGNT
            status = sgnt_convert((uint8_t *) & shapkf,
                sizeof (shapkaf_t),
                sgnshapkaf_t,
                1);
            if (status)
                break;
#endif

            if (shapkf.nk == nkadra) {
                /* номер кадра в фильме равен требуемомоу - читать */

                /* вычисление числа заполненных элементов  */
                ils[i].kolel = shapkf.razmb / ils[i].valueram_iel;
                if (ils[i].kolel > ils[i].maxkolel
                        || ils[i].kolel*ils[i].valueram_iel!= shapkf.razmb) {
                    printf("Error: ФАЙЛ %s - Неожиданный format _iel, кадр N %5d\n", nf, nkadra);
                    status = 1;
                    break;
                }
                /* время начала кадра */
                *tnkadra = shapkf.tn;
                if (shapkf.razmb) {
                    /* размер заполненной области не нулевой - есть что прочитать */
                    cnt = fread(getpi_eils(ukils, i), sizeof (uint8_t), shapkf.razmb, f);
                    if (cnt != shapkf.razmb) {
                        status = 1;
                        printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                    }
#ifdef SGNT
                    status = sgnt_convert(
                    	getpi_eils(ukils, i),
                        ils[i].valueram_iel,
                        ils[i].sgnt,
                        ils[i].kolel);
#endif
                }
                break;
            } else if (shapkf.nk > nkadra) {
                /* номер кадра в фильме больше требуемого */
                status = 1;
                printf("Error: ФАЙЛ %s - НЕТ кадра N %5d", nf, nkadra);
                break;

            /* номер кадра в фильме пока не тот - пропуск */
            } else if (shapkf.razmb) {
                /* размер заполненной области не нулевой - пропустить */
                res = fseek(f, shapkf.razmb, SEEK_CUR);
                if (res) {
                    status = 1;
                    printf("Error: не проходит fseek для ФАЙЛа %s\n", nf);
                    break;
                }
            }
        } /*  конец цикла по кадрам */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по чтению", nf);
    }
    return status;
}

/* Чтение и контроль параметров фильма по номеру кадра */
int32_t
checkfilmparamfpm(
    piel_t              *ukils,
    spec_iel_t          *ils,
    spec_fpm_t          *ifpm,
    int8_t              *path,
    uint16_t            numfpm,     /* номер ФПМ */
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra)   /* время начала кадра */
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            i, ii, ib;
    uint32_t            kolel;
    uint8_t             *ukaz_iel;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    uint8_t             numf;       /* номер файла     */
    uint8_t             *buf;
    int                 res;
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* индекс по массиву инф.-лог. схемы */
    i = ifpm[numfpm].setofiel_fpm[numpar];

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    numf = 1 + (uint16_t) ((nkadra % (2 * MAX_kolkvfilm)) / MAX_kolkvfilm);
    if (ifpm[numfpm].access2iel_fpm[numpar].update_acc||
            ifpm[numfpm].access2iel_fpm[numpar].fromscratch_acc) {
        sprintf(nf, "%s/f%d_%d_%s.bbb", path, numf, numfpm, ils[i].name_iel);
    } else if (ils[i].numfpmmod >= 0) {
        if (ils[i].numfpmmod > numfpm && nkadra > 1)
            nkadra = nkadra - 1;
        sprintf(nf, "%s/f%d_%d_%s.bbb", path, numf, ils[i].numfpmmod, ils[i].name_iel);
    } else {
        sprintf(nf, "%s/f%d_%s.bbb", path, numf, ils[i].name_iel);
    }

    /* открытие файла на чтение */
    f = fopen(nf, "rb");
    if (f != NULL) {
        /*  файл открыт по чтению */
        for (ii = 0; ii < MAX_kolkvfilm; ii++) {
            /*  цикл по записям - кадрам */

            /* чтение шапки заполненной области  */
            cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);
            if (cnt != 1) {
                status = 1;
                printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                break;
            } else if (feof(f)) {
                status = 1;
                printf("Error: Неожиданный конец ФАЙЛ %s кадр N %5d\n", nf, nkadra);
                break;
            }
            if (shapkf.nk == nkadra) {
                /* номер кадра в фильме равен требуемомоу - читать */

                /* вычисление числа заполненных элементов  */
                kolel = (uint32_t)(shapkf.razmb / ils[i].valueram_iel);

                /* время начала кадра  */
                *tnkadra = shapkf.tn;

                printf("%s parametr %s size (bytes) %6d kolel %5d\n",
                       ifpm[numfpm].name_fpm, ils[i].name_iel, shapkf.razmb, kolel);

                /* выделение памяти под буфер чтения   */
                buf = (uint8_t*) calloc(shapkf.razmb, sizeof (uint8_t));

                if (buf != NULL) {
                    /* память выделена - чтение файла */
                    cnt = fread(buf, sizeof (uint8_t), shapkf.razmb, f);
                    if (cnt != shapkf.razmb) {
                        status = 1;
                        printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                    }
#ifdef SGNT
                    status = sgnt_convert(
                        buf,
                        ils[i].valueram_iel,
                        ils[i].sgnt,
                        ils[i].kolel);
#endif
                    if (status)
                        shapkf.razmb = 0;

                    ukaz_iel = (uint8_t *)getpi_eils(ukils, i);
                    for (ib = 0; ib < shapkf.razmb; ib++) {
                        if (ukaz_iel[ib] != buf[ib]) {
                            /* несличение информации - криминал */
                            printf("not equal byte %d el %d "
                                "(byte %d of new %8x old %8x)\n",
                                ib, ib / ils[i].valueram_iel, ib % 4,
                                ((uint32_t *)(ukaz_iel))[ib / 4],
                                ((uint32_t *)buf)[ib / 4]);
                            status = 2;
                            break;
                        }
                    }
                    free(buf);
                    break;
                } else {
                    status = 3;
                    printf("Error: нет памяти для буфера при чтении из ФАЙЛа %s\n", nf);
                    break;
                }
            } else if (shapkf.nk > nkadra) {
                /* номер кадра в фильме больше требуемого */
                printf("Error: ФАЙЛ %s - Нет кадра N %5d", nf, nkadra);
                status = 1;
                break;
            /* номер кадра в фильме пока не тот - пропуск */
            } else if (shapkf.razmb) {
                /* размер заполненной области не нулевой - пропустить */
                res = fseek(f, shapkf.razmb, SEEK_CUR);
                if (res) {
                    status = 1;
                    printf("Error: не проходит fseek для ФАЙЛа %s\n", nf);
                    break;
                }
            }
        } /*  конец цикла по кадрам */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по чтению\n", nf);
    }
    return status;
}

int32_t
print_structILS(int8_t *path, int8_t *name, spec_iel_t*ils, uint16_t N_ILS);

/* Запись фильма по номеру кадра и номеру элемента ИЛС */
int32_t
writefilmils(
    piel_t              *ukils,
    spec_iel_t          *ils,
    int8_t              *path,
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              tnkadra,    /* время начала кадра */
    uint32_t            *nkmin,     /* минимальный номер кадра в фильме */
    uint16_t            numfpm)     /* номер ФПМ */
{
    int32_t             status = 0;
    size_t              cnt;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    uint8_t             numf;        /* номер файла     */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    numf = 1 + (uint16_t) ((nkadra % (2 * MAX_kolkvfilm)) / MAX_kolkvfilm);
    sprintf(nf, "%s/f%d_%d_%s.bbb", path, numf, numfpm, ils[numpar].name_iel);

    /* вычисление размера заполненной области */
    shapkf.razmb = (uint32_t) (ils[numpar].valueram_iel* ils[numpar].kolel);
    /* номер кадра         */
    shapkf.nk = (uint32_t)nkadra;
    /* время начала кадра  */
    shapkf.tn = (double)tnkadra;

    /*  открытие файла на запись */
    if ((nkadra % (2*MAX_kolkvfilm)) == 1) {
        /* первичное открытие файла  */
        f = fopen(nf, "wb");
        *nkmin = (nkadra < 2 * MAX_kolkvfilm) ? nkadra : nkadra - MAX_kolkvfilm + 1;
    } else {
        /* запись в конец файла - добавление в хвост */
        f = fopen(nf, "ab");
    }
    if (f != NULL) {
        /*  файл открыт по записи */

        /* запись шапки заполненной области  */
        cnt = fwrite(&shapkf, sizeof (shapkaf_t), 1, f);
        if (cnt != 1) {
            status = 1;
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
        } else if (shapkf.razmb) {
            /* размер заполненной области не нулевой - есть что записать */
            cnt = fwrite(getpi_eils(ukils, numpar), sizeof (uint8_t), shapkf.razmb, f);
            if (cnt != shapkf.razmb) {
                status = 1;
                printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            }
        }
        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s НЕ согли открыть по записи"
            " для ils[%d] '%s' (writefilmils)\n",
            nf, (uint32_t)numpar, ils[numpar].name_iel);
    }
    return status;
}

/* Чтение и контроль параметров фильма по номеру кадра и номеру элемента ИЛС */
int32_t
checkfilm(
    spec_iel_t          *ils,
    int8_t              *path,
    uint16_t            numpar,     /* индекс */
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra)   /* время начала кадра */
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            ii;
    uint32_t            kolel;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    uint32_t            numf;       /* номер файла */
    int                 res;
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    numf = (nkadra % (2 * MAX_kolkvfilm)) / MAX_kolkvfilm;
    if (numf)
        strcat(strcat(strcat(strcat(nf, path), "/f2_"), ils[numpar].name_iel), ".bbb");
    else
        strcat(strcat(strcat(strcat(nf, path), "/f1_"), ils[numpar].name_iel), ".bbb");

    /* открытие файла на чтение */
    f = fopen(nf, "rb");
    if (f != NULL) {
        /*  файл открыт по чтению */
        for (ii = 0; ii < MAX_kolkvfilm; ii++) {
            /* цикл по записям - кадрам */

            /* чтение шапки заполненной области  */
            cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);
            if (cnt != shapkf.razmb) {
                status = 1;
                printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                break;
            }
            if (shapkf.nk == nkadra) {
                /* номер кадра в фильме равен требуемомоу - читать */

                /* вычисление числа заполненных элементов  */
                kolel = (uint32_t)(shapkf.razmb / ils[numpar].valueram_iel);

                /* время начала кадра  */
                *tnkadra = shapkf.tn;

                printf("Параметр %s размер байт %6d, эл-тов %5d размер эл-та %5d\n",
                       ils[numpar].name_iel, shapkf.razmb, kolel, ils[numpar].valueram_iel);
                break;
            } else if (shapkf.nk > nkadra) {
                /* номер кадра в фильме больше требуемого */
                status = 1;
                printf("ФАЙЛ  %12s, Пропуск кадра No. %5u\n", nf, nkadra);
                break;
            } else {
                /* номер кадра в фильме пока не тот - пропуск */
                if (shapkf.razmb) { /* размер заполненной области не нулевой - пропустить */
                    res = fseek(f, shapkf.razmb, SEEK_CUR);
                    if (res) {
                        status = 1;
                        printf("Error: не проходит fseek для ФАЙЛа %s\n", nf);
                        break;
                    }
                }
            }
        } /*  конец цикла по кадрам */
        fclose(f);
    } else {
         status = 1;
         printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по чтению\n", nf);
    }
    return status;
}

/* Чтение параметров фильма по номеру кадра и номеру элемента ИЛС */
int32_t
readfilmils(
    piel_t              *ukils,
    spec_iel_t          *ils,
    extspec_iel_t       *extils,
    int8_t              *path,
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra,   /* время начала кадра */
    uint16_t            numpar,     /* индекс */
    uint16_t            numfpm)     /* номер ФПМ */
{
    int32_t             status = 0;
    size_t              cnt;
    uint16_t            ii;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    uint8_t             numf;       /* номер файла */
    int                 res;
    int8_t              nf[240];    /* рабочее поле для имя файла */

    numf = 1 + (uint16_t) ((nkadra % (2 * MAX_kolkvfilm)) / MAX_kolkvfilm);
    if (numf != extils[numpar].numf) {
        extils[numpar].curnk = 0;
        extils[numpar].curposf = 0;
    }
    if (nkadra <= extils[numpar].curnk)
        extils[numpar].curposf = 0;

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    sprintf(nf, "%s/f%d_%d_%s.bbb", path, numf, numfpm, ils[numpar].name_iel);

    /*  открытие файла на чтение */
    f = fopen(nf, "rb");
    if (f != NULL) {
        /*  файл открыт по чтению */
        res = fseek(f, extils[numpar].curposf, SEEK_SET);
        if (res) {
            printf("Error: не проходит fseek для ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }
        for (ii = 0; ii < MAX_kolkvfilm; ii++) {
            /*  цикл по записям - кадрам */

            /* чтение шапки заполненной области  */
            cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);
            if (cnt != 1) {
                status = 1;
                printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                break;
            }
            if (shapkf.nk == nkadra) {
                /* номер кадра в фильме равен требуемомоу - читать */

                /* вычисление количества заполненных элементов     */
                ils[numpar].kolel = (uint32_t)(shapkf.razmb / ils[numpar].valueram_iel);
                /* время начала кадра  */
                *tnkadra = shapkf.tn;

                if (shapkf.razmb) { /* размер заполненной области не нулевой - есть что прочитать */
                    cnt = fread(getpi_eils(ukils, numpar), sizeof (uint8_t), shapkf.razmb, f);
                    if (cnt != shapkf.razmb) {
                        status = 1;
                        printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                        break;
                    }
#ifdef SGNT

                    status = sgnt_convert(getpi_eils(ukils, numpar)
                                          , ils[numpar].valueram_iel
                                          , ils[numpar].sgnt
                                          , ils[numpar].kolel
                                        );
#endif

                }
                break;
            } else if (shapkf.nk > nkadra) {
                /* номер кадра в фильме больше требуемого */
                status = 1;
                printf("Error: ФАЙЛ %s  Пропуск кадра N %5d\n", nf, nkadra);
                break;
            /* номер кадра в фильме пока не тот - пропуск */
            } else if (shapkf.razmb) {
                /* размер заполненной области не нулевой - пропустить */
                res = fseek(f, shapkf.razmb, SEEK_CUR);
                if (res) {
                    printf("Error: не проходит fseek для ФАЙЛа %s\n", nf);
                    fclose(f);
                    return 1;
                }
            }
        } /*  конец цикла по кадрам */
        extils[numpar].curnk = nkadra;
        extils[numpar].curposf = ftell(f);
        fclose(f);
    } else {
         status = 1;
         printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по чтению\n", nf);
    }
    return status;
}

/* Запись паспорта фильма */
int32_t
writefilmpasp(
    int8_t              *path,      /* путь */
    uint32_t            nk,         /* номер кадра */
    int8_t              *namepasp,  /* имя файла паспорта */
    uint32_t            nkmin)      /* минимальный номер кадра в фильме */
{
    int32_t             status = 0;
    size_t              cnt;
    FILE                *f;         /* указатель файла */
    uint8_t             numf;       /* номер файла */
    uint16_t            maxkf = MAX_kolkvfilm;
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(nf, path), namepasp);

    /*  открытие файла на запись */
    f = fopen(nf, "wb");

    if (f != NULL) {
        /*  файл открыт по записи */

        /* запись максимального числа кадров в фильме  */
        cnt = fwrite(&maxkf, sizeof (uint16_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            fclose(f);
            return 1;
        }

        /* запись минимального номера кадра в фильме */
        cnt = fwrite(&nkmin, sizeof (uint32_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            fclose(f);
            return 1;
        }

        /* запись номера кадра текущего, он и станет максимальным */
        cnt = fwrite(&nk, sizeof (uint32_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            fclose(f);
            return 1;
        }

        /* запись номера файла фильма */
        numf = (uint8_t) ((nk % (2 * maxkf)) / maxkf);
        cnt = fwrite(&numf, sizeof (uint8_t), 1, f);
        if (cnt != 1) {
            status = 1;
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
        }

        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по записи\n", nf);
    }
    return status;
}

/* Чтение паспорта фильма */
int32_t
readfilmpasp(
    int8_t              *path,      /* путь к архивному каталогу */
    int8_t              *namepasp,  /* имя файла паспорта */
    uint32_t            *nkmin,     /* номер кадра минимальный */
    uint32_t            *nkmax,     /* номер кадра максимальный */
    uint8_t             *numf,      /* номер файла */
    uint16_t            *maxkf)     /* макс.число кадров в фильме */
{
    int32_t             status = 0;
    size_t              cnt;
    FILE                *f;         /* указатель файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(nf, path), namepasp);

    /* открытие файла на чтение */
    f = fopen(nf, "rb");
    if (f != NULL) {
        /*  файл открыт по чтению */
        printf("ФАЙЛ паспорта фильма '%s' открыт по чтению\n", nf);

        /* чтение максимального числа кадров в фильме  */
        cnt = fread(maxkf, sizeof (uint16_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }

#ifdef SGNT
        status = sgnt_convert((uint8_t *) maxkf
                              , sizeof (uint16_t)
                              , "\02"
                              , 1
                            );
        if (status) {
            printf("Error: при конвертации данных из ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }
#endif
        /* чтение минимального номера кадра  */
        cnt = fread(nkmin, sizeof (uint32_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }

#ifdef SGNT
        status = sgnt_convert((uint8_t *) nkmin
                              , sizeof (uint32_t)
                              , "\03"
                              , 1
                            );
        if (status) {
            printf("Error: при конвертации данных из ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }
#endif
        /* чтение максимального номера кадра  */
        cnt = fread(nkmax, sizeof (uint32_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }
#ifdef SGNT

        status = sgnt_convert((uint8_t *) nkmax
                              , sizeof (uint32_t)
                              , "\03"
                              , 1
                            );
        if (status) {
            printf("Error: при конвертации данных из ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }
#endif
        /* чтение номера файла фильма  */
        cnt = fread(numf, sizeof (uint8_t), 1, f);
        if (cnt != 1) {
            status = 1;
            printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
        }

        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s !!! НЕ открыт по чтению\n", nf);
    }
    return status;
}

/* Запись ИЛС */
int32_t
writeils(
    int8_t              *path,      /* путь к архивному каталогу */
    spec_iel_t          *ils,       /* ИЛС */
    uint16_t            N_ILS)      /* число элементов */
{
    int32_t             status = 0;
    size_t              cnt;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(strcat(nf, path), "/ils"), ".bbb");

    /* вычисление размера заполненной области */
    shapkf.razmb = (uint32_t) (sizeof (spec_iel_t) * N_ILS);

    /* номер кадра */
    shapkf.nk = 0;
    /* время начала кадра */
    shapkf.tn = 0;

    /*  открытие файла на запись */
    f = fopen(nf, "wb");
    if (f != NULL) {
        /*  файл открыт по записи */

        /* запись шапки заполненной области  */
        cnt = fwrite(&shapkf, sizeof (shapkaf_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            fclose(f);
            return 1;
        }

        if (shapkf.razmb) {
            /* размер заполненной области не нулевой - есть что записать */
            cnt = fwrite(ils, sizeof (uint8_t), shapkf.razmb, f);
            if (cnt != shapkf.razmb) {
                status = 1;
                printf("Error: не проходит запись в ФАЙЛ %s\n", nf);
            }
        }
        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("Error: ФАЙЛ %s !!! НЕ открыт по записи\n", nf);
    }

    return status;
}

/* Сравнение настоящей ИЛС с ИЛС фильма */
int32_t
compareils(
    int8_t              *path,      /* путь к архивному каталогу */
    spec_iel_t          *ils,       /* ИЛС */
    uint16_t            N_ILS)      /* число элементов */
{
    int32_t             status = 0;
    size_t              cnt;
    int                 i, ib;
    shapkaf_t           shapkf;     /* шапка кадра */
    spec_iel_t   rils;
    FILE                *f;         /* указатель файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    strcat(strcat(strcat(nf, path), "/ils"), ".bbb");

    /*  открытие файла на чтение */
    f = fopen(nf, "rb");
    if (f != NULL) {
        /*  файл открыт */

        /*  шапка заполненной области  */
        cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);
        if (cnt != 1) {
            printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
            fclose(f);
            return 1;
        }
       /* размер заполненной области */
        if (shapkf.razmb != (uint32_t) (sizeof (spec_iel_t) * N_ILS)) {
            printf("Error: несоответствие размеров ИЛС по ФАЙЛу %s\n", nf);
            fclose(f);
            return 1;
        }
        for (i = 0; i < N_ILS; i++) {
            cnt = fread(&rils, sizeof (spec_iel_t), 1, f);
            if (cnt != 1) {
                printf("Error: не проходит чтение элемента %d ИЛС из ФАЙЛа %s\n", i, nf);
                fclose(f);
                return 1;
            }
            for (ib = 0; ib < sizeof (spec_iel_t); ib++) {
                if (((char*)&rils)[ib] != ((char*)(ils + i))[ib]) {
                    printf("Error: несравнение элемента %d ИЛС по ФАЙЛу %s\n", i, nf);
                    fclose(f);
                    return 1;
                }
            }
        }
        /* закрытие файла */
        fclose(f);
    } else {
        status = 1;
        printf("ФАЙЛ  %12s  !!! НЕ открыт по записи\n", nf);
    }
    return status;
}

/* Чтение параметров фильма по номеру кадра и имени элемента ИЛС */
int
readfilmilsname(
    char                *ukelils,
    char                *nameelils,
    int                 sizeofelils,
    extspec_iel_t*extils,
    uint8_t             *path,      /* путь */
    uint32_t            nkadra,     /* номер кадра */
    double              *tnkadra,   /* время начала кадра */
    uint32_t            numfpm)
{
    int                 kolel = -1;
    int                 res;
    size_t              cnt;
    uint16_t            ii;
    shapkaf_t           shapkf;     /* шапка кадра */
    FILE                *f;         /* указатель файла */
    uint8_t             numf;       /* номер файла */
    int8_t              nf[240];    /* рабочее поле для имя файла */

    numf = 1 + (uint16_t) ((nkadra % (2 * MAX_kolkvfilm)) / MAX_kolkvfilm);
    if (numf != extils->numf) {
        extils->curnk = 0;
        extils->curposf = 0;
    }
    if (nkadra <= extils->curnk)
        extils->curposf = 0;

    /* формирование имени файла с путем доступа */
    nf[0] = 0;
    if (numfpm < 0)
        sprintf(nf, "%s/f%d_%s.bbb", path, (int)numf, nameelils);
    else
        sprintf(nf, "%s/f%d_%u_%s.bbb", path, (int)numf, (int)numfpm, nameelils);

    /*  открытие файла на чтение */
    f = fopen(nf, "rb");
    if (f != NULL) {
        /* файл открыт */

        res = fseek(f, extils->curposf, SEEK_SET);
        if (res) {
            printf("Error: не проходит fseek для ФАЙЛа %s\n", nf);
            fclose(f);
            return -1;
        }

        for (ii = 0; ii < MAX_kolkvfilm;ii++) {
            /*  цикл по записям - кадрам */

            /* чтение шапки заполненной области  */
            cnt = fread(&shapkf, sizeof (shapkaf_t), 1, f);
            if (cnt != 1) {
                printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                break;
            }

            if (feof(f)) {
                printf("Error: Неожиданный конец ФАЙЛа %s, кадр N %5d\n", nf, nkadra);
                break;
            }

            if (shapkf.nk == nkadra) {
                /* номер кадра в фильме равен требуемому - читать */

                if (shapkf.razmb) {
                    /* размер заполненной области не нулевой - есть что прочитать */
                    cnt = fread(ukelils, sizeof (uint8_t), shapkf.razmb, f);
                    if (cnt != shapkf.razmb) {
                        printf("Error: не проходит чтение из ФАЙЛа %s\n", nf);
                        break;
                    }
                }
                /* вычисление количества заполненных элементов     */
                kolel = shapkf.razmb / sizeofelils;
                /* время начала кадра  */
                *tnkadra = shapkf.tn;

                break;
            } else if (shapkf.nk > nkadra) {
                /* номер кадра в фильме больше требуемого */
                printf("ФАЙЛ %s  Пропуск кадра N %5d\n", nf, nkadra);
                break;
            } else if (shapkf.razmb) {
                /* номер кадра в фильме пока не тот - пропуск */
                res = fseek(f, shapkf.razmb, SEEK_CUR);
                if (res) {
                    printf("Error: не проходит fseek для ФАЙЛа %s\n", nf);
                    break;
                }
            }
        } /*  конец цикла по кадрам */
        if (kolel >= 0) {
            extils->curnk = nkadra;
            extils->curposf = ftell(f);
        }
        fclose(f);
    } else {
        printf("Error: ФАЙЛ %s !!! НЕ смогли открыть по чтению\n", nf);
    }
    return kolel;
}
