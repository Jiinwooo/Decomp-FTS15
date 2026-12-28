/* Preenchimento e sincronização dos dois buffers do arquivo. */
#include "uvria_CXGSFile_Buffered.h"
typedef struct uvria_EventoBuffer_2 uvria_EventoBuffer_2;
typedef struct uvria_CallbackBuffer_2 {
    void (*funcao)(uvria_EventoBuffer_2 *,const uvria_RetornoBuf *,void *);
    void *contexto;
    struct uvria_CallbackBuffer_2 *proximo;
} uvria_CallbackBuffer_2;
struct uvria_EventoBuffer_2 {
    uint8_t sinalizado,mantem,desconhecido_2[2];
    int32_t tipo;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
    uvria_CallbackBuffer_2 *callbacks;
    uint8_t desconhecido_3c[4];
    uvria_RetornoBuf retorno;
    int32_t esperando;
    uint8_t desconhecido_6c[4];
};
UVRIA_LAYOUT32(uvria_EventoBuffer_2,retorno,0x40);
UVRIA_TAMANHO32(uvria_EventoBuffer_2,0x70);
typedef struct {_Alignas(uint32_t) uint8_t opaco[UINTPTR_MAX==UINT32_MAX?36:72];} uvria_MutexBuffer_2;
typedef struct {void *livre;uint32_t tamanho,total;uint8_t desconhecido_c[4];} uvria_PoolBuffer_2;
UVRIA_JOGO(_ZN17CXGSFile_Buffered9ms_pEventE) extern uvria_EventoBuffer_2 *uvria_CXGSFile_Buffered_ms_pEvent;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataEC2E13EXGSEventTypebb) extern uvria_EventoBuffer_2 *uvria_CXGSAsyncEvent_arquivo_cria(uvria_EventoBuffer_2 *este,int tipo,bool a,bool b);
UVRIA_JOGO(CXGSAsyncEvent_tCallbackMutex) extern uvria_MutexBuffer_2 uvria_CXGSAsyncEvent_tCallbackMutex;
UVRIA_JOGO(CXGSAsyncEvent_pCallbackPool) extern uvria_PoolBuffer_2 *uvria_CXGSAsyncEvent_pCallbackPool;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(uvria_MutexBuffer_2 *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_MutexBuffer_2 *);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern uvria_CallbackBuffer_2 *uvria_CXGSMemPool_Resizing_Allocate(uvria_PoolBuffer_2 *este);
UVRIA_JOGO(_ZN17CXGSFile_Buffered12ReadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv) extern void uvria_CXGSFile_Buffered_ReadCallback(uvria_EventoBuffer_2 *,const uvria_RetornoBuf *,void *);

void uvria_CXGSFile_Buffered_Initialise(void)
{
    if(uvria_CXGSFile_Buffered_ms_pEvent)return;
    uvria_EventoBuffer_2 *ev=uvria_novo(sizeof *ev,0,0);
    uvria_CXGSAsyncEvent_arquivo_cria(ev,1,false,true);
    uvria_CXGSFile_Buffered_ms_pEvent=ev;
    uvria_XGSMutex_Lock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    if(!ev->sinalizado||!ev->mantem){
        uvria_CallbackBuffer_2 *c=uvria_CXGSMemPool_Resizing_Allocate(uvria_CXGSAsyncEvent_pCallbackPool);
        c->funcao=uvria_CXGSFile_Buffered_ReadCallback;
        c->contexto=NULL;
        c->proximo=ev->callbacks;
        ev->callbacks=c;
        if(!ev->sinalizado){uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);return;}
    }
    uvria_RetornoBuf r=ev->retorno;
    uvria_XGSMutex_Unlock(&uvria_CXGSAsyncEvent_tCallbackMutex);
    uvria_CXGSFile_Buffered *d=r.dono;
    d->ocupado[d->bloco[0]==r.destino?0:1]=0;
    if(r.resultado<0)d->erro=r.origem->erro;
}

UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int32_t);
/* ocupado[0] e [1]: leitura em andamento; [2] e [3]: escrita que ainda não foi para o arquivo. */
static int64_t cabe(const uvria_CXGSFile_Buffered *este,int64_t posicao)
{
    int64_t resta=este->tamanho-posicao;
    return resta<(int64_t)este->capacidade?resta:(int64_t)este->capacidade;
}
static bool grava_pendente(uvria_CXGSFile_Buffered *este,int qual)
{
    int outro=qual^1;
    while(este->ocupado[outro])uvria_XGSThread_Sleep(1);
    int32_t erro=20;
    int64_t r=este->origem->vt->buscar(este->origem,este->inicio[qual],0);
    if(r==este->inicio[qual]){
        r=este->origem->vt->Write(este->origem,este->bloco[qual],cabe(este,r));
        if(r==cabe(este,este->inicio[qual])){este->ocupado[2+qual]=0;return true;}
        erro=19;
    }
    if(r<0)erro=((const uvria_OrigemBuf *)este->origem)->erro;
    este->erro=erro;
    este->ocupado[2+outro]=este->ocupado[2+qual]=0;
    este->base.vt->fechar(&este->base);
    return false;
}

/* _ZN17CXGSFile_Buffered10FillBufferEix @003ae8e4
*/
bool uvria_CXGSFile_Buffered_FillBuffer(uvria_CXGSFile_Buffered *este,int qual,int64_t posicao)
{
    if(!este->origem)return false;
    while(este->ocupado[qual])uvria_XGSThread_Sleep(1);
    if(este->ocupado[2+qual]&&!grava_pendente(este,qual))return false;
    unsigned passo=(este->origem->vt->modo(este->origem)&3)==1?este->alinhamento:este->capacidade;
    este->inicio[qual]=posicao&-(int64_t)passo;
    if(este->inicio[qual]>=este->tamanho||(este->origem->vt->modo(este->origem)&3)==2)return true;
    este->ocupado[qual]=1;
    uint32_t bytes=(uint32_t)este->tamanho-(uint32_t)este->inicio[qual];
    if(bytes>este->capacidade)bytes=este->capacidade;
    bytes=(bytes+este->alinhamento-1u)&(0u-este->alinhamento);
    if(este->origem->vt->leitura_assincrona(este->origem,este->bloco[qual],este->inicio[qual],(int64_t)bytes,este,uvria_CXGSFile_Buffered_ms_pEvent))return true;
    este->ocupado[qual]=0;
    este->erro=20;
    este->base.vt->fechar(&este->base);
    return false;
}
