/* Mutex do motor: tamanho nativo do pthread_mutex_t do Bionic. */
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
UVRIA_TAMANHO32(uvria_Mutex_2,36);
UVRIA_JOGO(pthread_mutex_lock) extern int uvria_pthread_mutex_lock(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_unlock) extern int uvria_pthread_mutex_unlock(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_destroy) extern int uvria_pthread_mutex_destroy(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_init) extern int uvria_pthread_mutex_init(uvria_PthreadMutex_2 *,const uvria_PthreadMutexAttr_2 *);
UVRIA_JOGO(pthread_mutexattr_init) extern int uvria_pthread_mutexattr_init(uvria_PthreadMutexAttr_2 *);
UVRIA_JOGO(pthread_mutexattr_settype) extern int uvria_pthread_mutexattr_settype(uvria_PthreadMutexAttr_2 *,int);

/* _ZN8XGSMutex6UnlockEv @003c3a8c */
void uvria_XGSMutex_Unlock(uvria_Mutex_2 *este)
{
    uvria_pthread_mutex_unlock(&este->mutex);
}
/* _ZN8XGSMutex4LockEv @003c3a60 */
bool uvria_XGSMutex_Lock(uvria_Mutex_2 *este)
{
    uvria_pthread_mutex_lock(&este->mutex);
    return true;
}
/* _ZN8XGSMutexD1Ev @003c3a4c */
uvria_Mutex_2 *uvria_XGSMutex_destroi(uvria_Mutex_2 *este)
{
    uvria_pthread_mutex_destroy(&este->mutex);
    return este;
}
/* _ZN8XGSMutexC1EPKc12EXGSProtocol @003c39e8
*/
uvria_Mutex_2 *uvria_XGSMutex_cria(uvria_Mutex_2 *este,const char *nome,int protocolo)
{
    (void)protocolo;
    uvria_PthreadMutexAttr_2 attr;
    uvria_pthread_mutexattr_init(&attr);
    uvria_pthread_mutexattr_settype(&attr,1);
    uvria_pthread_mutex_init(&este->mutex,&attr);
    if(nome)strncpy(este->nome,nome,sizeof este->nome);
    else este->nome[0]=0;
    return este;
}
