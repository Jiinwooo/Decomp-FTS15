/* Fila de operações de arquivo. Semáforos, threads e I/O são dublês
 * emulados; nenhuma tarefa assíncrona é lançada no host. */
#include "uvria_CXGSFile.h"
typedef struct uvria_OperacaoAsync_2 uvria_OperacaoAsync_2;
struct uvria_OperacaoAsync_2 {
    uvria_CXGSFile *arquivo;
    void *dados;
    int64_t posicao,pedido;
    void *contexto;
    bool escrita;
    uint8_t desconhecido_1d[3];
    int64_t resultado;
    void *evento;
    uvria_OperacaoAsync_2 *proximo;
};
typedef struct {
    uvria_FilaArquivo base;
    int32_t thread;
    uvria_OperacaoAsync_2 *primeiro,*ultimo;
    uint8_t termina,desconhecido_11[3];
    /* Reserva opaca do XGSSemaphore nativo: 48/64 bytes. */
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
} uvria_FilaAsync_2;
typedef struct {
    void *livre;
    uint32_t tamanho,capacidade;
    uint8_t desconhecido_c[4];
} uvria_PoolAsync_2;
UVRIA_TAMANHO32(uvria_PoolAsync_2,16);
UVRIA_LAYOUT32(uvria_OperacaoAsync_2,proximo,0x2c);
UVRIA_TAMANHO32(uvria_OperacaoAsync_2,0x30);
UVRIA_LAYOUT32(uvria_FilaAsync_2,semaforo,0x14);
UVRIA_TAMANHO32(uvria_FilaAsync_2,0x44);
UVRIA_JOGO(_ZTV19CXGSFile_AsyncQueue) extern const void *const uvria_vt_CXGSFile_AsyncQueue[];
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue16ms_pDummyAsyncOpE) extern uvria_OperacaoAsync_2 *uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp;
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue13ms_tAsyncPoolE) extern uvria_PoolAsync_2 uvria_CXGSFile_AsyncQueue_ms_tAsyncPool;
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue14ms_tAsyncMutexE) extern uint8_t uvria_CXGSFile_AsyncQueue_ms_tAsyncMutex[UINTPTR_MAX==UINT32_MAX?36:72];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern uvria_OperacaoAsync_2 *uvria_CXGSMemPool_Resizing_Allocate(uvria_PoolAsync_2 *);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing10DeallocateEPv) extern void uvria_CXGSMemPool_Resizing_Deallocate(uvria_PoolAsync_2 *,void *);
UVRIA_JOGO(_ZN12XGSSemaphore10SignalSemaEi) extern void uvria_XGSSemaphore_SignalSema(void *,int);
UVRIA_JOGO(_ZN12XGSSemaphoreD2Ev) extern void *uvria_XGSSemaphore_destroi(void *);
UVRIA_JOGO(_Z21XGSThread_GetExitCodeiPi) extern bool uvria_XGSThread_GetExitCode(int,int *);
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int);
UVRIA_JOGO(_Z22XGSThread_DeleteThreadi) extern void uvria_XGSThread_DeleteThread(int);
UVRIA_JOGO(_Z26XGSThread_GetCurrentThreadv) extern int uvria_XGSThread_GetCurrentThread(void);
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue9ProcessOpEPNS_8TAsyncOpE) extern void uvria_CXGSFile_AsyncQueue_ProcessOp(uvria_OperacaoAsync_2 *);

/* _ZN19CXGSFile_AsyncQueueD1Ev @003b0e94
*/
uvria_FilaAsync_2 *uvria_CXGSFile_AsyncQueue_destroi(uvria_FilaAsync_2 *este)
{
    este->base.vt=(const uvria_FilaArquivo_vt *)(uvria_vt_CXGSFile_AsyncQueue+2);
    este->termina=1;uvria_XGSSemaphore_SignalSema(este->semaforo,1);
    int codigo;
    if(!uvria_XGSThread_GetExitCode(este->thread,&codigo)){
        do{uvria_XGSThread_Sleep(10);}while(!uvria_XGSThread_GetExitCode(este->thread,&codigo));
    }
    uvria_XGSThread_DeleteThread(este->thread);
    if(uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp){
        uvria_CXGSMemPool_Resizing_Deallocate(&uvria_CXGSFile_AsyncQueue_ms_tAsyncPool,uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp);
        uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp=NULL;
    }
    uvria_XGSSemaphore_destroi(este->semaforo);
    return este;
}

/* Arranque: a original grava 48 e 16 direto na imagem. Em 64 bits a operação é maior. */
void uvria_CXGSFile_AsyncQueue_prepara_reserva(void)
{
    uvria_CXGSFile_AsyncQueue_ms_tAsyncPool=(uvria_PoolAsync_2){.tamanho=sizeof(uvria_OperacaoAsync_2),.capacidade=16};
}

static bool adiciona_op(uvria_FilaAsync_2 *este,uvria_CXGSFile *arquivo,void *dados,int64_t posicao,int64_t pedido,void *contexto,void *evento,bool escrita)
{
    uvria_XGSMutex_Lock(uvria_CXGSFile_AsyncQueue_ms_tAsyncMutex);
    uvria_OperacaoAsync_2 *op=uvria_CXGSMemPool_Resizing_Allocate(&uvria_CXGSFile_AsyncQueue_ms_tAsyncPool);
    op->arquivo=arquivo;op->dados=dados;op->posicao=posicao;op->pedido=pedido;
    op->contexto=contexto;op->escrita=escrita;op->evento=evento;op->proximo=NULL;
    if(uvria_XGSThread_GetCurrentThread()==este->thread){
        uvria_OperacaoAsync_2 copia=*op;
        uvria_CXGSMemPool_Resizing_Deallocate(&uvria_CXGSFile_AsyncQueue_ms_tAsyncPool,op);
        uvria_XGSMutex_Unlock(uvria_CXGSFile_AsyncQueue_ms_tAsyncMutex);
        uvria_CXGSFile_AsyncQueue_ProcessOp(&copia);
    }else{
        if(!este->ultimo)este->primeiro=op;else este->ultimo->proximo=op;
        este->ultimo=op;
        uvria_XGSMutex_Unlock(uvria_CXGSFile_AsyncQueue_ms_tAsyncMutex);
        uvria_XGSSemaphore_SignalSema(este->semaforo,1);
    }
    return true;
}

/* _ZN19CXGSFile_AsyncQueue9ReadAsyncEP8CXGSFilePvxxS2_P14CXGSAsyncEventI22TXGSFileAsyncEventDataE @003b12c8
*/
bool uvria_CXGSFile_AsyncQueue_ReadAsync(uvria_FilaAsync_2 *este,uvria_CXGSFile *arquivo,void *destino,int64_t posicao,int64_t pedido,void *contexto,void *evento)
{
    return adiciona_op(este,arquivo,destino,posicao,pedido,contexto,evento,false);
}

/* _ZN19CXGSFile_AsyncQueue10WriteAsyncEP8CXGSFilePKvxxPvP14CXGSAsyncEventI22TXGSFileAsyncEventDataE @003b13e4
*/
bool uvria_CXGSFile_AsyncQueue_WriteAsync(uvria_FilaAsync_2 *este,uvria_CXGSFile *arquivo,const void *origem,int64_t posicao,int64_t pedido,void *contexto,void *evento)
{
    return adiciona_op(este,arquivo,(void *)origem,posicao,pedido,contexto,evento,true);
}

UVRIA_JOGO(_ZN12XGSSemaphore8WaitSemaEi) extern bool uvria_XGSSemaphore_WaitSema(void *,int);

/* _ZN19CXGSFile_AsyncQueue11AsyncThreadEPv @003b0dd8
*/
int uvria_CXGSFile_AsyncQueue_AsyncThread(uvria_FilaAsync_2 *este)
{
    for(;;){
        uvria_XGSSemaphore_WaitSema(este->semaforo,-1);
        if(este->termina)return 0;
        uvria_OperacaoAsync_2 *op=este->primeiro;
        uvria_CXGSFile_AsyncQueue_ProcessOp(op);
        uvria_XGSMutex_Lock(uvria_CXGSFile_AsyncQueue_ms_tAsyncMutex);
        uvria_OperacaoAsync_2 *proximo=op->proximo;
        uvria_CXGSMemPool_Resizing_Deallocate(&uvria_CXGSFile_AsyncQueue_ms_tAsyncPool,op);
        este->primeiro=proximo;
        if(!proximo)este->ultimo=NULL;
        uvria_XGSMutex_Unlock(uvria_CXGSFile_AsyncQueue_ms_tAsyncMutex);
    }
}
