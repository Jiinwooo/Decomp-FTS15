/* Posicionamento, leitura do fluxo compactado e fila assíncrona. */
#include "uvria_CXGSFile_ZLib.h"
#include "uvria_fts15_libc.h"
typedef struct {
    uvria_FilaArquivo base;
    int32_t thread;
    void *primeiro,*ultimo;
    uint8_t termina,desconhecido_11[3];
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
} uvria_FilaZLib_2;
UVRIA_LAYOUT32(uvria_FilaZLib_2,semaforo,0x14);
UVRIA_TAMANHO32(uvria_FilaZLib_2,0x44);
typedef struct {
    void *livre;
    uint32_t tamanho,capacidade;
    uint8_t desconhecido_c[4];
} uvria_PoolZLib_2;
UVRIA_TAMANHO32(uvria_PoolZLib_2,16);
UVRIA_JOGO(_ZN13CXGSFile_ZLib14ms_pAsyncQueueE) extern uvria_FilaZLib_2 *uvria_CXGSFile_ZLib_ms_pAsyncQueue;
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue16ms_pDummyAsyncOpE) extern void *uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp;
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue13ms_tAsyncPoolE) extern uvria_PoolZLib_2 uvria_CXGSFile_AsyncQueue_ms_tAsyncPool;
UVRIA_JOGO(_ZTV19CXGSFile_AsyncQueue) extern const void *const uvria_vt_CXGSFile_AsyncQueue[];
UVRIA_JOGO(_ZN12XGSSemaphoreC1EiiPKc12EXGSProtocol) extern void *uvria_XGSSemaphore_cria(void *este,int inicial,int maximo,const char *nome,int protocolo);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern void *uvria_CXGSMemPool_Resizing_Allocate(uvria_PoolZLib_2 *este);
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue11AsyncThreadEPv) extern int uvria_CXGSFile_AsyncQueue_AsyncThread(void *contexto);
UVRIA_JOGO(_Z22XGSThread_CreateThreadPFiPvES_iiPKc) extern int uvria_XGSThread_CreateThread(int (*fn)(void *),void *contexto,int prioridade,int tamanho,const char *nome);
UVRIA_JOGO(_Z22XGSThread_ResumeThreadi) extern void uvria_XGSThread_ResumeThread_handle(int thread);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);

/* _ZN13CXGSFile_ZLib15GetAsyncHandlerEv @003b0b8c
*/
uvria_FilaArquivo *uvria_CXGSFile_ZLib_GetAsyncHandler(uvria_CXGSFile_ZLib *este)
{
    (void)este;
    if(!uvria_CXGSFile_ZLib_ms_pAsyncQueue){
        uvria_FilaZLib_2 *q=uvria_novo(sizeof *q,0,0);
        q->base.vt=(const uvria_FilaArquivo_vt *)(uvria_vt_CXGSFile_AsyncQueue+2);
        uvria_XGSSemaphore_cria(q->semaforo,0,255,"CXGSFile_AsyncQueue",0);
        if(!uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp)
            uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp=uvria_CXGSMemPool_Resizing_Allocate(&uvria_CXGSFile_AsyncQueue_ms_tAsyncPool);
        q->primeiro=q->ultimo=NULL;q->termina=0;
        q->thread=uvria_XGSThread_CreateThread(uvria_CXGSFile_AsyncQueue_AsyncThread,q,12,0x8000,"CXGSFile_AsyncQueue");
        uvria_XGSThread_ResumeThread_handle(q->thread);
        uvria_CXGSFile_ZLib_ms_pAsyncQueue=q;
    }
    return &uvria_CXGSFile_ZLib_ms_pAsyncQueue->base;
}

typedef struct {uvria_CXGSFile base;int32_t erro;} uvria_ArquivoComErro;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(inflateInit_) extern int uvria_inflateInit_(uvria_FluxoZ *fluxo,const char *versao,int tamanho);
UVRIA_JOGO(inflate) extern int uvria_inflate(uvria_FluxoZ *fluxo,int modo);

static bool origem_acabou(uvria_CXGSFile_ZLib *este)
{
    int64_t onde=este->origem->vt->posicao(este->origem);
    return onde==este->origem->vt->atributos(este->origem)->tamanho;
}
static int64_t falha_leitura(uvria_CXGSFile_ZLib *este,int32_t erro)
{
    este->erro=erro;
    este->base.vt->fechar(&este->base);
    return -1;
}

/* _ZN13CXGSFile_ZLib4ReadEPvx @003b0660
*/
int64_t uvria_CXGSFile_ZLib_Read(uvria_CXGSFile_ZLib *este,void *destino,int64_t bytes)
{
    int64_t restam=este->atributos.tamanho-(int64_t)este->fluxo.total_out.baixo;
    if(restam<bytes)bytes=restam;
    if(!bytes)return 0;
    if(bytes<0){este->erro=14;este->base.vt->fechar(&este->base);}
    if(!este->origem)return -1;
    if(!este->buffer){
        este->buffer=uvria_novo_vetor(0x4000,0,0);
        if(uvria_inflateInit_(&este->fluxo,"1.2.1",(int)sizeof este->fluxo)){
            este->base.vt->fechar(&este->base);
            este->erro=20;
            return -1;
        }
    }
    bool quer_mais=false;
    este->fluxo.saida=destino;
    este->fluxo.disponiveis_out=(uint32_t)bytes;
    while(este->fluxo.disponiveis_out){
        if((quer_mais||este->fluxo.disponiveis_in<0x200)&&!origem_acabou(este)){
            uint32_t sobra=este->fluxo.disponiveis_in;
            if(sobra)memmove(este->buffer,este->fluxo.entrada,sobra);
            int64_t lidos=este->origem->vt->Read(este->origem,este->buffer+sobra,(int64_t)(0x4000u-sobra));
            if(lidos<0)return falha_leitura(este,((const uvria_ArquivoComErro *)este->origem)->erro);
            este->fluxo.disponiveis_in+=(uint32_t)lidos;
            este->fluxo.entrada=este->buffer;
        }
        int r=uvria_inflate(&este->fluxo,2);
        if(r==-5){
            if(origem_acabou(este))return falha_leitura(este,15);
            quer_mais=true;
        }else if(r==1){
            if(este->fluxo.disponiveis_out)return falha_leitura(este,15);
        }else if(r!=0)return falha_leitura(este,15);
    }
    return bytes;
}

/* _ZN13CXGSFile_ZLib4SeekExi @003b0924
 * Só anda para a frente: descompacta e joga fora até chegar.
*/
int64_t uvria_CXGSFile_ZLib_Seek(uvria_CXGSFile_ZLib *este,int64_t posicao,int modo)
{
    if(!este->origem)return -1;
    if(modo==2)posicao=este->atributos.tamanho-posicao;
    else if(modo!=0)posicao+=(int64_t)este->fluxo.total_out.baixo;
    int64_t atual=este->fluxo.total_out.baixo;
    if(posicao<atual){
        este->base.vt->fechar(&este->base);
        este->erro=14;
        return -1;
    }
    if(posicao==atual)return posicao;
    if(posicao>este->atributos.tamanho){este->erro=14;return -1;}
    do{
        uint8_t descarte[256];
        int64_t pedido=posicao-atual;
        if(pedido>256)pedido=256;
        int32_t lidos=(int32_t)este->base.vt->Read(&este->base,descarte,pedido);
        if(lidos<0)return lidos;
        if(lidos!=pedido){
            este->base.vt->fechar(&este->base);
            este->erro=20;
            return -1;
        }
        atual=este->fluxo.total_out.baixo;
    }while(atual<posicao);
    return posicao;
}
