/* Nascimento do evento de arquivo; o primeiro de todos cria o pool de avisos. */
#include "uvria_CXGSAsyncEvent_arquivo.h"
typedef struct { uint8_t bytes[36 + UVRIA_PONTEIROS(9)]; } uvria_Mutex_async;

typedef struct {
    uvria_PoolAvisoArquivo pool;
#if UINTPTR_MAX > UINT32_MAX
    uint64_t folga;
#endif
} uvria_PoolAvisoNovo_3;
UVRIA_JOGO(CXGSAsyncEvent_tCallbackMutex) extern uvria_Mutex_async uvria_CXGSAsyncEvent_tCallbackMutex;
UVRIA_JOGO(CXGSAsyncEvent_pCallbackPool) extern uvria_PoolAvisoArquivo *uvria_CXGSAsyncEvent_pCallbackPool;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(uvria_Mutex_async *mutex);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Mutex_async *mutex);
UVRIA_JOGO(_ZN12XGSSemaphoreC1EiiPKc12EXGSProtocol) extern void uvria_XGSSemaphore_cria(void *este, int inicial, int maximo, const char *nome, int protocolo);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);

/* _ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataEC2E13EXGSEventTypebb @003a0618
 * 0x3a068c só salta se outra thread criar o pool durante o Lock.
*/
uvria_CXGSAsyncEvent_arquivo *uvria_CXGSAsyncEvent_arquivo_cria(uvria_CXGSAsyncEvent_arquivo *este, int32_t tipo, bool retira_avisos, bool chama_sob_mutex)
{
    uvria_XGSSemaphore_cria(&este->semaforo, 0, 8, NULL, 0);
    este->concluido = 0;
    if (!uvria_CXGSAsyncEvent_pCallbackPool) {
        uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
        if (!uvria_CXGSAsyncEvent_pCallbackPool) {
            uvria_PoolAvisoNovo_3 *novo = uvria_novo(sizeof *novo, 0, 0);
            uvria_PoolAvisoArquivo *pool = &novo->pool;
            pool->blocos = NULL;
            pool->bytes_elemento = sizeof(uvria_NoAvisoArquivo);
            pool->por_bloco = 64;
            pool->opcao = 0;
            uvria_CXGSAsyncEvent_pCallbackPool = pool;
        }
        uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    }
    este->avisos = NULL;
    este->tipo = tipo;
    este->retira_avisos = retira_avisos;
    este->chama_sob_mutex = chama_sob_mutex;
    este->esperas = 0;
    return este;
}
