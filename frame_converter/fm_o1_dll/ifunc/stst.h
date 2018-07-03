/*
 * файл stst.h - описани€ средств ведени€ обобщенной
 * статистики процесса поддержки состо€ни€
 */

#ifndef _STST_H_
#define _STST_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * структура данных обобщенной статистики
 * процесса поддержки состо€ни€
 */
typedef struct _state_stat  {
    int                 state;  /* текущее состо€ние
                                 * 1 - есть, 0 - отсутствует
                                 */
    int                 trans_num;  /* общеее число переходов 
                                     * в состо€ние готовности
                                     */
    int                 attempts_num;   /* общеее и текущее число попыток
                                         * перейти в состо€ние готовности
                                         */
    int                 cur_attempts_num;

    /* отметки времени моментов переходов состо€ни€ */
    RT_STAMP_t          init_stamp;     /* начало процесса */
    RT_STAMP_t          unready_stamp;  /* последн€€ неготовность */
    RT_STAMP_t          attempt_stamp;  /* момент попытки готовности */
    RT_STAMP_t          ready_stamp;    /* последн€€ готовность */

    RT_STAMP_t          ready_time;     /* прежнее врем€ готовности */
} state_stat_t;

/*
 * состо€ние готовности
 */
#define UNREADY_STST    0
#define READY_STST      1

#define READY_TIME(stst, tsec)  (RT_SECS(stst->ready_time) +    \
    (stst->state == READY_STST)? tsec - RT_SECS(stst->ready_stamp): 0)

/*
 * инициализаци€ статистики поддержки состо€ни€
 */
void init_state_stat(state_stat_t *stst);

/*
 * статистика поддержки состо€ни€: переход в готовность
 */
void ready_state_stat(state_stat_t *stst);

/*
 * статистика поддержки состо€ни€: переход в неготовность
 */
void unready_state_stat(state_stat_t *stst);

/*
 * статистика поддержки состо€ни€: попытка восстановлени€ готовности
 */
void attempt_state_stat(state_stat_t *stst);

/*
 * печать статистики поддержки состо€ни€
 */
void print_state_stat(state_stat_t *stst, char * title, FILE *flog);

#ifdef __cplusplus
}
#endif

#endif /* _STST_H_ */
