#include "uvria_CXGSFile_AsyncQueue.h"
UVRIA_JOGO(_ZTV19CXGSFile_AsyncQueue) extern const void *const uvria_vt_CXGSFile_AsyncQueue[];
UVRIA_JOGO(_ZN12XGSSemaphoreC1EiiPKc12EXGSProtocol) extern void uvria_XGSSemaphore_cria(void *,int,int,const char *,int);
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue16ms_pDummyAsyncOpE) extern uvria_OpArquivo *uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp;
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue13ms_tAsyncPoolE) extern uint32_t uvria_CXGSFile_AsyncQueue_ms_tAsyncPool[4];
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern void *uvria_CXGSMemPool_Resizing_Allocate(void *);
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue11AsyncThreadEPv) extern int uvria_CXGSFile_AsyncQueue_AsyncThread(void *);
UVRIA_JOGO(_Z22XGSThread_CreateThreadPFiPvES_iiPKc) extern int uvria_XGSThread_CreateThread(int (*)(void *),void *,int,int,const char *);
UVRIA_JOGO(_Z22XGSThread_ResumeThreadi) extern void uvria_XGSThread_ResumeThread_handle(int);
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueueD2Ev) extern uvria_AsyncQueue *uvria_CXGSFile_AsyncQueue_destroi(uvria_AsyncQueue *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE8CompleteEPKS0_) extern void uvria_CXGSAsyncEvent_arquivo_Complete(void *,const uvria_OpArquivo *);

/* _ZN19CXGSFile_AsyncQueue9ProcessOpEPNS_8TAsyncOpE @003b0f84 */
void uvria_CXGSFile_AsyncQueue_ProcessOp(uvria_OpArquivo *op)
{
    uvria_CXGSFile *arquivo=op->arquivo;
    if(!op->escrita || !(arquivo->vt->modo(arquivo)&4)){
        int64_t pos=arquivo->vt->buscar(arquivo,op->posicao,0);
        if(pos!=op->posicao){ op->resultado=pos<0 ? pos:0; goto completa; }
    }
    op->resultado=op->escrita ? arquivo->vt->Write(arquivo,op->dados,op->bytes) : arquivo->vt->Read(arquivo,op->dados,op->bytes);
completa:
    uvria_CXGSAsyncEvent_arquivo_Complete(op->evento,op);
}

/* _ZN19CXGSFile_AsyncQueueC2E18EXGSThreadPriority @003b0cf8 */
uvria_AsyncQueue *uvria_CXGSFile_AsyncQueue_cria(uvria_AsyncQueue *este,int prioridade)
{
    const char *nome="CXGSFile_AsyncQueue";
    este->base.vt=(const uvria_FilaArquivo_vt *)(uvria_vt_CXGSFile_AsyncQueue+2);
    uvria_XGSSemaphore_cria(este->semaforo,0,255,nome,0);
    if(!uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp) uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp=uvria_CXGSMemPool_Resizing_Allocate(uvria_CXGSFile_AsyncQueue_ms_tAsyncPool);
    este->inicio=NULL; este->fim=NULL; este->parar=false;
    este->thread=uvria_XGSThread_CreateThread(uvria_CXGSFile_AsyncQueue_AsyncThread,este,prioridade,32768,nome);
    uvria_XGSThread_ResumeThread_handle(este->thread); return este;
}
/* _ZN19CXGSFile_AsyncQueueD0Ev @003b0f74 */
void uvria_CXGSFile_AsyncQueue_destroi_e_apaga(uvria_AsyncQueue *este) { uvria_apaga(uvria_CXGSFile_AsyncQueue_destroi(este)); }

