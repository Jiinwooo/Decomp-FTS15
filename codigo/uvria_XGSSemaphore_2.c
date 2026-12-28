/* Semáforo do motor; estados/pthread testados por dublês. */
#include "uvria_fts15_tipos.h"
typedef struct {
#if UINTPTR_MAX==UINT32_MAX
    uint32_t opaco[1];
#else
    uint32_t opaco[10];
#endif
} uvria_PthreadMutex_2;
typedef struct {int32_t valor;} uvria_PthreadMutexAttr_2;
typedef struct {uvria_PthreadMutex_2 mutex;char nome[32];} uvria_Mutex_2;
typedef struct {
#if UINTPTR_MAX==UINT32_MAX
    uint32_t opaco[1];
#else
    uint32_t opaco[4];
#endif
} uvria_SemPosix_2;
typedef struct {
    uvria_SemPosix_2 semaforo;
    uvria_Mutex_2 *mutex;
    int32_t atual,maximo;
    char nome[32];
} uvria_Semaforo_2;
UVRIA_TAMANHO32(uvria_Mutex_2,36);
UVRIA_TAMANHO32(uvria_Semaforo_2,48);
UVRIA_LAYOUT32(uvria_Semaforo_2,nome,0x10);
UVRIA_JOGO(pthread_mutex_lock) extern int uvria_pthread_mutex_lock(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_unlock) extern int uvria_pthread_mutex_unlock(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_destroy) extern int uvria_pthread_mutex_destroy(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_init) extern int uvria_pthread_mutex_init(uvria_PthreadMutex_2 *,const uvria_PthreadMutexAttr_2 *);
UVRIA_JOGO(pthread_mutexattr_init) extern int uvria_pthread_mutexattr_init(uvria_PthreadMutexAttr_2 *);
UVRIA_JOGO(pthread_mutexattr_settype) extern int uvria_pthread_mutexattr_settype(uvria_PthreadMutexAttr_2 *,int);
UVRIA_JOGO(sem_init) extern int uvria_sem_init(uvria_SemPosix_2 *,int,uint32_t);
UVRIA_JOGO(sem_destroy) extern int uvria_sem_destroy(uvria_SemPosix_2 *);
UVRIA_JOGO(sem_post) extern int uvria_sem_post(uvria_SemPosix_2 *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);

/* _ZN12XGSSemaphoreD2Ev @003c3de8 */
uvria_Semaforo_2 *uvria_XGSSemaphore_destroi(uvria_Semaforo_2 *este)
{
    if(este->mutex){uvria_pthread_mutex_destroy(&este->mutex->mutex);uvria_apaga(este->mutex);}
    uvria_sem_destroy(&este->semaforo);
    return este;
}
/* _ZN12XGSSemaphore10SignalSemaEi @003c3eb0
*/
void uvria_XGSSemaphore_SignalSema(uvria_Semaforo_2 *este,int n)
{
    while(n>0){
        uvria_sem_post(&este->semaforo);
        uvria_pthread_mutex_lock(&este->mutex->mutex);
        este->atual=(int32_t)((uint32_t)este->atual+1);
        uvria_pthread_mutex_unlock(&este->mutex->mutex);
        --n;
    }
}
/* _ZN12XGSSemaphoreC1EiiPKc12EXGSProtocol @003c3d48
*/
uvria_Semaforo_2 *uvria_XGSSemaphore_cria(uvria_Semaforo_2 *este,int inicial,int maximo,const char *nome,int protocolo)
{
    (void)protocolo;
    if(nome)strncpy(este->nome,nome,sizeof este->nome);else este->nome[0]=0;
    uvria_sem_init(&este->semaforo,0,(uint32_t)inicial);
    uvria_Mutex_2 *mutex=uvria_novo(sizeof *mutex,0,0);
    uvria_PthreadMutexAttr_2 attr;
    uvria_pthread_mutexattr_init(&attr);
    uvria_pthread_mutexattr_settype(&attr,1);
    uvria_pthread_mutex_init(&mutex->mutex,&attr);
    mutex->nome[0]=0;
    este->mutex=mutex;este->atual=inicial;este->maximo=maximo;
    return este;
}

typedef struct {intptr_t segundos,nanos;} uvria_EsperaPosix_2;
UVRIA_JOGO(sem_wait) extern int uvria_sem_wait(uvria_SemPosix_2 *);
UVRIA_JOGO(sem_timedwait) extern int uvria_sem_timedwait(uvria_SemPosix_2 *,const uvria_EsperaPosix_2 *);

/* _ZN12XGSSemaphore8WaitSemaEi @003c3e1c
 * Defeito original: sem_timedwait espera uma hora absoluta e recebe a duração, então volta na hora.
*/
bool uvria_XGSSemaphore_WaitSema(uvria_Semaforo_2 *este,int espera)
{
    if(espera==-1)uvria_sem_wait(&este->semaforo);
    else{
        uvria_EsperaPosix_2 t={espera/1000,espera%1000*1000000};
        if(uvria_sem_timedwait(&este->semaforo,&t))return false;
    }
    uvria_pthread_mutex_lock(&este->mutex->mutex);
    este->atual=(int32_t)((uint32_t)este->atual-1);
    uvria_pthread_mutex_unlock(&este->mutex->mutex);
    return true;
}
