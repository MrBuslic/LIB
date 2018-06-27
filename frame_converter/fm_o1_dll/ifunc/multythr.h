/*
 * СПО-БО, Заголовочный файл multythr.h - описания для
 * обеспечения параллельного исполнения вычислительного процесса
 * $Revision: 1.1 $
 *
 */

#ifndef _MULTYTHR_H_
#define _MULTYTHR_H_

#ifdef LINUX
#define POSIX_THREADS
#endif

#ifdef WIN32

#if defined _MSC_VER || defined __BORLANDC__
#define i386
#endif

//#ifndef    _MT_DISABLED
//#define _MT

#include <process.h>
#include <stdarg.h>

#if defined _MSC_VER || defined __BORLANDC__
#define _X86_
#endif

/* To suppress "NOTE: WINVER has been defined as 0x0500 or greater" warning */
#ifndef WINVER
#define WINVER 0x0400
#endif

#include <windef.h>
#include <winbase.h>

#define MUTEX_INIT(m, t, p)    m = CreateSemaphore( NULL, 1, 1, NULL)
#define MUTEX_FINI(m)    CloseHandle(m)
#define MUTEX_LOCK(mutex) \
        WaitForSingleObject(mutex, INFINITE)
#define MUTEX_UNLOCK(mutex) \
        ReleaseSemaphore(mutex, 1, NULL)

#define EVENT_INIT(e)        e = CreateEvent(NULL, 0, 0, NULL)
#define EVENT_FINI(m)    CloseHandle(m)
#define WAIT_EVENT(e, t, m, r) \
        r = WaitForSingleObject(e, t);\
        ResetEvent(e)

#define SET_EVENT(event)    SetEvent(event)

#define mutex_t HANDLE
#define event_t HANDLE
#define thread_t HANDLE

//#endif    /* _MT_DISABLED */

#else

#ifdef _MultiCore

#include "bos.h"

#ifdef OPO_v3_31
#include "MaConst.h"
#endif

#define MUTEX_INIT(m, t, p) m = semCreate()
#define MUTEX_FINI(m)       semDelete(m)
#define MUTEX_LOCK(mutex)   semLock(mutex, WAIT_FOREVER)
#define MUTEX_UNLOCK(mutex) semUnlock(mutex)

#define EVENT_INIT(e)       e = EventInit(EVENT_Q_FIFO)
#define WAIT_EVENT(e, t, m, r) r = EventWait(e)

#define SET_EVENT(event)    EventDone(event, 0)

#define mutex_t             UINT
#define event_t             EVENT_ID
#define thread_t            pid_t

#else

#ifdef POSIX_THREADS

#include <pthread.h>
#include <signal.h>

#define MUTEX_UNLOCK(m)  pthread_mutex_unlock(&(m))
#define MUTEX_LOCK(m)    pthread_mutex_lock(&(m))
#define MUTEX_INIT(m, t, p)    pthread_mutex_init(&(m), (t))
#define MUTEX_FINI(m)    pthread_mutex_destroy(&(m))

#define EVENT_INIT(e)    pthread_cond_init(&(e), NULL)
#define WAIT_EVENT(e, t, m, r)    \
    MUTEX_LOCK(m);        \
    r = pthread_cond_wait(&(e), &(m));    \
    MUTEX_UNLOCK(m)

#define SET_EVENT(e)    pthread_cond_signal(&(e))

#define USYNC_THREAD NULL
#define mutex_t pthread_mutex_t
#define event_t pthread_cond_t
#define thread_t pthread_t

#else

#include <sys/types.h>
#include <sys/processor.h>
#include <sys/procset.h>
#include <sys/lwp.h>

#ifdef OSRT

#define mutex_t mutex_rt_t
#define thread_t tid_rt_t

#include <e90_proc.h>

#define MUTEX_UNLOCK(m)    mutex_unlock_rt(m)
#define MUTEX_LOCK(m)    mutex_lock_rt(m)

#else

#include <thread.h>
#include <synch.h>

#define MUTEX_UNLOCK(m)    mutex_unlock(&(m))
#define MUTEX_LOCK(m)    mutex_lock(&(m))
#define MUTEX_INIT(m, t, p)    mutex_init(&(m), (t), (p))
#define wait_activ(t)
#define run_thread_rt(t)
#define wait_to_run_rt()
#define print_msg printf
#define my_thread_rt thr_self
#define wait_thread_to_run_rt(tid)    while(thr_kill(tid, 0) == 0)

#endif /* OSRT */
#endif /* POSIX_THREADS */
#endif /* _MultiCore */
#endif /* WIN32 */

//#ifndef    _MT_DISABLED
#ifndef POSIX_THREADS
typedef  void (*start_address)(void *);
#else
typedef  void *(*start_address)(void *);
#endif /* POSIX_THREADS */
//#endif    /* _MT_DISABLED */

#endif    /* _MULTYTHR_H_ */
