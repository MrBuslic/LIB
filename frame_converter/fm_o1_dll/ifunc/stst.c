/*
 * файл stst.c - реализация средств ведения обобщенной
 * статистики процесса поддержки состояния
 */

#include <stdio.h>
#include <stdlib.h>
 
#include "../ifunc/rt_serv.h"
#include "../ifunc/stst.h"

/*
 * инициализация статистики поддержки состояния
 */
void
init_state_stat(state_stat_t *stst)
{
    stst->init_stamp = rt_stamp();
    stst->state = UNREADY_STST;
    stst->unready_stamp = stst->init_stamp;
    stst->ready_stamp = stst->init_stamp;
    stst->attempt_stamp = stst->init_stamp;
    stst->trans_num = 0;
    stst->attempts_num = 0;
    stst->cur_attempts_num = 0;
    stst->ready_time.t64 = 0;
}

/*
 * статистика поддержки состояния: переход в готовность
 */
void
ready_state_stat(state_stat_t *stst)
{
    stst->state = READY_STST;
    stst->ready_stamp = rt_stamp();
    stst->trans_num++;
    stst->attempts_num += stst->cur_attempts_num;
    stst->cur_attempts_num = 0;
}

/*
 * статистика поддержки состояния: переход в неготовность
 */
void
unready_state_stat(state_stat_t *stst)
{
    RT_STAMP_t    dt_stamp;

    stst->state = UNREADY_STST;
    stst->unready_stamp = rt_stamp();
    dt_stamp = rt_stamp_minus(stst->unready_stamp, stst->ready_stamp);
    stst->ready_time = rt_stamp_plus(stst->ready_time, dt_stamp);
}

/*
 * статистика поддержки состояния: попытка восстановления готовности
 */
void
attempt_state_stat(state_stat_t *stst)
{
    stst->attempt_stamp = rt_stamp();
    stst->cur_attempts_num++;
}

/*
 * печать статистики поддержки состояния
 */
void
print_state_stat(state_stat_t *stst, char * title, FILE *flog)
{
    RT_STAMP_t    stamp;
    int    tsec, total_dt, state_dt, prsnt;

    stamp = rt_stamp();
    tsec = RT_SECS(stamp);
    total_dt = tsec - RT_SECS(stst->init_stamp);
    state_dt = tsec - ((stst->state == READY_STST)?
        RT_SECS(stst->ready_stamp): RT_SECS(stst->unready_stamp));
    prsnt = (total_dt == 0)? 0: 100 * READY_TIME(stst, tsec) / total_dt;
    fprintf(flog, "%s: %s for last %d secs (%d%% READY of %d secs)\n",
        title, (stst->state == READY_STST)? "READY": "UNREADY",
        state_dt,  prsnt, total_dt);
    fprintf(flog, "sets %d (try total %d, curr. #%d for %d secs.\n",
        stst->trans_num, stst->attempts_num + stst->cur_attempts_num,
        stst->cur_attempts_num,
        (stst->cur_attempts_num)?
            tsec - RT_SECS(stst->attempt_stamp): 0);
}

