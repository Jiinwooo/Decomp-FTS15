/* Leitura assíncrona de uma entrada do pacote através de seu arquivo hospedeiro.
 * O evento POSIX tem reserva nativa, mas é opaco ao leitor: os campos
 * são inicializados/usados pela classe de evento, não por Read. O retorno
 * de WaitForCompletion é um buffer tipado, que o leitor compara integralmente. */
#include "uvria_CXGSFile_PAK.h"
#include "uvria_CXGSFile_Buffered.h"
typedef struct {
    uint8_t flags[4];
    int32_t tipo;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
    void *callbacks;
    uint8_t desconhecido_3c[4];
    uvria_RetornoBuf retorno;
    int32_t esperando;
    uint8_t desconhecido_6c[4];
} uvria_EventoPAK_2;
UVRIA_LAYOUT32(uvria_EventoPAK_2,retorno,0x40);
UVRIA_LAYOUT32(uvria_EventoPAK_2,esperando,0x68);
UVRIA_TAMANHO32(uvria_EventoPAK_2,0x70);
typedef struct uvria_ArquivoPAK_2 uvria_ArquivoPAK_2;
typedef struct {
    void *destrutores[2],*ler,*escrever,*posicao,*buscar,*atributos;
    bool (*fechar)(uvria_ArquivoPAK_2 *);
    void *aberto;
    bool (*ReadAsync)(uvria_ArquivoPAK_2 *,void *,int64_t,int64_t,void *,void *);
} uvria_ArquivoPAKVT_2;
struct uvria_ArquivoPAK_2 {const uvria_ArquivoPAKVT_2 *vt;int32_t erro;};
typedef struct {
    const void *vt;void *aviso;
    uvria_ArquivoPAK_2 *hospedeiro;
} uvria_SistemaPAK_2;
/* Entrada completa confirmada pela classe CXGSFileSystem_PAK neste bloco. */
typedef struct {const char *nome;uint32_t tamanho,offset,marcas,instante,comprimido;} uvria_EntradaPAK_2;
UVRIA_TAMANHO32(uvria_EntradaPAK_2,0x18);
UVRIA_LAYOUT32(uvria_EntradaPAK_2,offset,8);
typedef struct {
    uvria_ArquivoPAK_2 base;
    const uvria_EntradaPAK_2 *entrada;
    uint32_t posicao;
    uvria_SistemaPAK_2 *sistema;
    uint8_t folga[4]; uvria_AtributosPAK atributos;
} uvria_CXGSFile_PAK_2;
UVRIA_LAYOUT32(uvria_CXGSFile_PAK_2,entrada,8);
UVRIA_LAYOUT32(uvria_CXGSFile_PAK_2,atributos,24);
UVRIA_LAYOUT32(uvria_ArquivoPAKVT_2,ReadAsync,0x24);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataEC2E13EXGSEventTypebb) extern void *uvria_CXGSAsyncEvent_arquivo_cria(void *este,int tipo,bool a,bool b);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE17WaitForCompletionEPS0_) extern void uvria_CXGSAsyncEvent_arquivo_WaitForCompletion(void *este,uvria_RetornoBuf *retorno);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataED2Ev) extern void *uvria_CXGSAsyncEvent_arquivo_destroi(void *este);

/* _ZN12CXGSFile_PAK4ReadEPvx @003a0470
 * Defeito original: posição física dentro do pacote calculada em 32 bits. O canário somente falha com corrupção de memória.
*/
int64_t uvria_CXGSFile_PAK_Read(uvria_CXGSFile_PAK_2 *este,void *destino,int64_t pedido)
{
    if(!este->entrada){este->base.erro=14;return -1;}
    int64_t restante=(int64_t)((uint64_t)este->atributos.tamanho-este->posicao);
    int64_t n=pedido<restante?pedido:restante;
    if(!n)return 0;
    uvria_EventoPAK_2 evento;
    void *e=uvria_CXGSAsyncEvent_arquivo_cria(&evento,0,false,false);
    uvria_ArquivoPAK_2 *h=este->sistema->hospedeiro;
    uint32_t p=este->posicao+este->entrada->offset;
    int64_t r;
    if(h->vt->ReadAsync(h,destino,p,n,NULL,e)){
        uvria_RetornoBuf retorno;
        uvria_CXGSAsyncEvent_arquivo_WaitForCompletion(&evento,&retorno);
        if(retorno.resultado<0){
            este->base.erro=este->sistema->hospedeiro->erro;
            este->base.vt->fechar(&este->base);
        }else este->posicao+=(uint32_t)retorno.resultado;
        r=retorno.resultado;
    }else{
        este->base.vt->fechar(&este->base);
        este->base.erro=14;
        r=-1;
    }
    uvria_CXGSAsyncEvent_arquivo_destroi(&evento);
    return r;
}
