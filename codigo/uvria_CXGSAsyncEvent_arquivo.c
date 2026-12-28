/* Evento do motor que entrega o resultado de leitura ou escrita a quem espera. */
#include "uvria_CXGSAsyncEvent_arquivo.h"

/* Os métodos abaixo só passam o endereço do mutex ao jogo. */
typedef struct { uint8_t bytes[36 + UVRIA_PONTEIROS(9)]; } uvria_Mutex_async;

UVRIA_JOGO(CXGSAsyncEvent_tCallbackMutex) extern uvria_Mutex_async uvria_CXGSAsyncEvent_tCallbackMutex;
UVRIA_JOGO(CXGSAsyncEvent_tWakeupMutex) extern uvria_Mutex_async uvria_CXGSAsyncEvent_tWakeupMutex;
UVRIA_JOGO(CXGSAsyncEvent_pCallbackPool) extern uvria_PoolAvisoArquivo *uvria_CXGSAsyncEvent_pCallbackPool;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(uvria_Mutex_async *mutex);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Mutex_async *mutex);
UVRIA_JOGO(_ZN12XGSSemaphoreD2Ev) extern uvria_Semaforo_async *uvria_XGSSemaphore_destroi(uvria_Semaforo_async *este);
UVRIA_JOGO(_ZN12XGSSemaphore8WaitSemaEi) extern bool uvria_XGSSemaphore_WaitSema(uvria_Semaforo_async *este, int32_t espera);
UVRIA_JOGO(_ZN12XGSSemaphore10SignalSemaEi) extern void uvria_XGSSemaphore_SignalSema(uvria_Semaforo_async *este, int32_t quantidade);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern uvria_NoAvisoArquivo *uvria_CXGSMemPool_Resizing_Allocate(uvria_PoolAvisoArquivo *pool);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing10DeallocateEPv) extern void uvria_CXGSMemPool_Resizing_Deallocate(uvria_PoolAvisoArquivo *pool, void *elemento);
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int32_t periodo);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

static void ajusta_esperas(uvria_CXGSAsyncEvent_arquivo *este, uint32_t delta)
{
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tWakeupMutex);
    este->esperas += delta;
    uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tWakeupMutex);
}

/* _ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE17WaitForCompletionEPS0_ @003a0714
*/
void uvria_CXGSAsyncEvent_arquivo_WaitForCompletion(uvria_CXGSAsyncEvent_arquivo *este, uvria_TXGSFileAsyncEventData *saida)
{
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    if (este->concluido) {
        if (saida) *saida = este->dados;
        uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
        return;
    }
    ajusta_esperas(este, 1);
    uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    if (uvria_XGSSemaphore_WaitSema(&este->semaforo, -1) != 1) return;
    ajusta_esperas(este, UINT32_MAX);
    if (saida) *saida = este->dados;
    uvria_XGSSemaphore_SignalSema(&este->semaforo, 1);
}

/* _ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataED2Ev @003a0848
 * A original consulta o primeiro campo do pool antes de testar o próprio ponteiro. */
uvria_CXGSAsyncEvent_arquivo *uvria_CXGSAsyncEvent_arquivo_destroi(uvria_CXGSAsyncEvent_arquivo *este)
{
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    while (este->avisos) {
        uvria_NoAvisoArquivo *n = este->avisos;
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

/* _ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE11AddCallbackEPFvPS1_PKS0_PvES5_ @003a1b20
*/
void uvria_CXGSAsyncEvent_arquivo_AddCallback(uvria_CXGSAsyncEvent_arquivo *este, uvria_AvisoArquivo chamar, void *usuario)
{
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    if (!este->concluido || !este->retira_avisos) {
        uvria_NoAvisoArquivo *n = uvria_CXGSMemPool_Resizing_Allocate(uvria_CXGSAsyncEvent_pCallbackPool);
        n->chamar = chamar; n->usuario = usuario; n->proximo = este->avisos;
        este->avisos = n;
        if (!este->concluido) {
            uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
            return;
        }
    }
    uvria_TXGSFileAsyncEventData copia = este->dados;
    uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    chamar(este, &copia, usuario);
}

static void avisa(uvria_NoAvisoArquivo *n, uvria_CXGSAsyncEvent_arquivo *este, const uvria_TXGSFileAsyncEventData *dados)
{
    for (; n; n = n->proximo) n->chamar(este, dados, n->usuario);
}

/* _ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE8CompleteEPKS0_ @003b1030
 * 0x3b1138 e 0x3b113c exigem que outra thread reduza esperas durante Sleep; o dublê não muda o evento.
 * 0x3b1274 só volta com este nulo, mas a original já leu este->concluido ao entrar.
*/
void uvria_CXGSAsyncEvent_arquivo_Complete(uvria_CXGSAsyncEvent_arquivo *este, const uvria_TXGSFileAsyncEventData *dados)
{
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    if (este->concluido) {
        uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
        return;
    }
    este->dados = *dados;
    uvria_NoAvisoArquivo *lista = este->avisos;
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
            uvria_NoAvisoArquivo *prox = lista->proximo;
            uvria_CXGSMemPool_Resizing_Deallocate(uvria_CXGSAsyncEvent_pCallbackPool, lista);
            lista = prox;
        }
        uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    }
    if (este->tipo == 2) {
        uvria_CXGSAsyncEvent_arquivo_destroi(este);
        uvria_apaga(este);
    }
}
