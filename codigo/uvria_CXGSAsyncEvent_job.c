/* Evento de conclusão de um trabalho do motor. */
#include "uvria_CXGSAsyncEvent_job.h"

/* Os métodos abaixo só passam o endereço do mutex ao jogo. */
typedef struct { uint8_t bytes[36 + UVRIA_PONTEIROS(9)]; } uvria_Mutex_async;

UVRIA_JOGO(CXGSAsyncEvent_tCallbackMutex) extern uvria_Mutex_async uvria_CXGSAsyncEvent_tCallbackMutex;
UVRIA_JOGO(CXGSAsyncEvent_pCallbackPool) extern uvria_PoolAvisoArquivo *uvria_CXGSAsyncEvent_pCallbackPool;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(uvria_Mutex_async *mutex);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Mutex_async *mutex);
UVRIA_JOGO(_ZN12XGSSemaphoreD2Ev) extern uvria_Semaforo_async *uvria_XGSSemaphore_destroi(uvria_Semaforo_async *este);
UVRIA_JOGO(_ZN12XGSSemaphore8WaitSemaEi) extern bool uvria_XGSSemaphore_WaitSema(uvria_Semaforo_async *este, int32_t espera);
UVRIA_JOGO(_ZN12XGSSemaphore10SignalSemaEi) extern void uvria_XGSSemaphore_SignalSema(uvria_Semaforo_async *este, int32_t quantidade);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing10DeallocateEPv) extern void uvria_CXGSMemPool_Resizing_Deallocate(uvria_PoolAvisoArquivo *pool, void *elemento);
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int32_t periodo);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);


uvria_CXGSAsyncEvent_job *uvria_CXGSAsyncEvent_job_destroi(uvria_CXGSAsyncEvent_job *este);

static void avisa(uvria_NoAvisoJob *n, uvria_CXGSAsyncEvent_job *este, const uvria_PtrJob *dados)
{
    for (; n; n = n->proximo) n->chamar(este, dados, n->usuario);
}

/* _ZN14CXGSAsyncEventIP7CXGSJobE8CompleteEPKS1_ @003b229c
 * 0x3b2388 e 0x3b238c exigem que outra thread reduza esperas durante Sleep; o dublê não muda o evento.
 * 0x3b24c4 só volta com este nulo, mas a original já leu este->concluido ao entrar.
*/
void uvria_CXGSAsyncEvent_job_Complete(uvria_CXGSAsyncEvent_job *este, const uvria_PtrJob *dados)
{
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    if (este->concluido) {
        uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
        return;
    }
    este->dados = *dados;
    uvria_NoAvisoJob *lista = este->avisos;
    if (este->retira_avisos) este->avisos = NULL;
    if (lista && este->chama_sob_mutex) avisa(lista, este, dados);
    if (este->tipo != 1) este->concluido = 1;
    bool somente_sinaliza = este->tipo == 0 && (!lista || (este->chama_sob_mutex && !este->retira_avisos));
    uvria_XGSSemaphore_SignalSema(&este->semaforo, 8);
    if (!somente_sinaliza && este->tipo == 1) {
        while (este->esperas) uvria_XGSThread_Sleep(1);
        for (int i = 0; i < 8; ++i) uvria_XGSSemaphore_WaitSema(&este->semaforo, -1);
    }
    uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    if (somente_sinaliza) return;
    if (lista && !este->chama_sob_mutex) avisa(lista, este, dados);
    if (lista && este->retira_avisos) {
        uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
        while (lista) {
            uvria_NoAvisoJob *prox = lista->proximo;
            uvria_CXGSMemPool_Resizing_Deallocate(uvria_CXGSAsyncEvent_pCallbackPool, lista);
            lista = prox;
        }
        uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    }
    if (este->tipo == 2) {
        uvria_CXGSAsyncEvent_job_destroi(este);
        uvria_apaga(este);
    }
}

/* _ZN14CXGSAsyncEventIP7CXGSJobED2Ev @003b2504
 * A original consulta o primeiro campo do pool antes de testar o próprio ponteiro. */
uvria_CXGSAsyncEvent_job *uvria_CXGSAsyncEvent_job_destroi(uvria_CXGSAsyncEvent_job *este)
{
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    while (este->avisos) {
        uvria_NoAvisoJob *n = este->avisos;
        este->avisos = n->proximo;
        uvria_CXGSMemPool_Resizing_Deallocate(uvria_CXGSAsyncEvent_pCallbackPool, n);
    }
    if (!uvria_CXGSAsyncEvent_pCallbackPool->blocos) {
        if (uvria_CXGSAsyncEvent_pCallbackPool) uvria_apaga(uvria_CXGSAsyncEvent_pCallbackPool);
        uvria_CXGSAsyncEvent_pCallbackPool = NULL;
    }
    uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    uvria_XGSSemaphore_destroi(&este->semaforo);
    return este;
}
