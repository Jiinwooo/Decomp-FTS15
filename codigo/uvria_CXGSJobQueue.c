#include "uvria_CXGSJobQueue.h"
UVRIA_JOGO(_ZN11CXGSJobList9ms_tMutexE) extern uvria_MutexHTTP uvria_lista_jobs_mutex;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(uvria_MutexHTTP *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_MutexHTTP *);
UVRIA_JOGO(_ZN12XGSSemaphore10SignalSemaEi) extern void uvria_XGSSemaphore_SignalSema(void *,int);


/* _ZN12CXGSJobQueue9InsertJobEP7CXGSJob @003b21ac */
void uvria_CXGSJobQueue_InsertJob(uvria_FilaJobs *este,uvria_JobHTTP *job)
{
    job->fila=NULL; uvria_XGSMutex_Lock(&uvria_lista_jobs_mutex);
    *este->insercao=job; este->insercao=(uvria_JobHTTP **)&job->fila;
    uvria_XGSMutex_Unlock(&uvria_lista_jobs_mutex); uvria_XGSSemaphore_SignalSema(este->semaforo,1);
}


