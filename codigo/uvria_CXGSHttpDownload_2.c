/* Callbacks de transferência HTTP e inicialização do contexto. */
#include "uvria_CXGSHttpDownload.h"
#include "uvria_fts15_libc.h"
typedef struct {_Alignas(uint32_t) uint8_t opaco[UINTPTR_MAX==UINT32_MAX?36:72];} uvria_MutexHTTP_2;
typedef struct {
    const uvria_CXGSHttpDownload_vt *vt;
    char data_http[48];
    int progresso;
    double total_down,recebidos,total_up,enviados;
    char localizacao[1024];
    uint8_t cancelado,terminado,opcao,desconhecido_45b;
    uvria_ContextoHTTP contexto;
    uint8_t desconhecido_464[16];
    uint16_t total_campos;
    uint8_t desconhecido_476[2];
    void *campos;
    uint8_t desconhecido_47c[4];
    void *auxiliar;
    uint8_t desconhecido_484[4];
    void *fila;
    uvria_MutexHTTP_2 mutex;
    uint8_t *dados;
    int32_t bytes;
} uvria_HTTPDownload_2;
UVRIA_LAYOUT32(uvria_HTTPDownload_2,data_http,4);
UVRIA_LAYOUT32(uvria_HTTPDownload_2,localizacao,0x58);
UVRIA_LAYOUT32(uvria_HTTPDownload_2,terminado,0x459);
UVRIA_LAYOUT32(uvria_HTTPDownload_2,opcao,0x45a);
UVRIA_LAYOUT32(uvria_HTTPDownload_2,mutex,0x48c);
UVRIA_LAYOUT32(uvria_HTTPDownload_2,dados,0x4b0);
typedef struct {
    uvria_JobHTTP *livres,*primeiro,**fim,*reserva;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
    _Alignas(void *) uint8_t thread[UINTPTR_MAX==UINT32_MAX?52:72];
    uint8_t termina,desconhecido_75[3];
} uvria_JobQueueHTTP_2;
UVRIA_TAMANHO32(uvria_JobQueueHTTP_2,0x78);
UVRIA_JOGO(_ZTV16CXGSHttpDownload) extern const void *const uvria_vt_CXGSHttpDownload[];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN8XGSMutexC1EPKc12EXGSProtocol) extern uvria_MutexHTTP_2 *uvria_XGSMutex_cria(uvria_MutexHTTP_2 *este,const char *nome,int protocolo);
UVRIA_JOGO(curl_global_init) extern int uvria_curl_global_init(int flags);
UVRIA_JOGO(_ZN12CXGSJobQueueC1Ei18EXGSThreadPriorityiPKc) extern uvria_JobQueueHTTP_2 *uvria_CXGSJobQueue_cria(uvria_JobQueueHTTP_2 *este,int total,int prioridade,int a,const char *nome);

/* _ZN16CXGSHttpDownload10HeaderDataEPvjjS0_ @00455480
 * Defeito original: retorna quantidade em vez do produto tamanho*quantidade.
 * Prova complementar com os bytes de Location: abc CR NUL em parâmetro ponteiro de mesmo ABI: 600 casos iguais; mutante do terminador 0->1 reprovado. Junto com as dicas de texto, todos os trechos de cabeçalho foram exercitados.
*/
uint32_t uvria_CXGSHttpDownload_HeaderData(const char *entrada,uint32_t tamanho,uint32_t quantidade,uvria_HTTPDownload_2 *este)
{
    (void)tamanho;
    if(strstr(entrada,"Date:"))strncpy(este->data_http,entrada+6,47);
    if(strstr(entrada,"404 Not Found"))este->terminado=1;
    if(strstr(entrada,"302 Moved"))este->opcao=1;
    if(strstr(entrada,"Location")){
        const char *s=entrada+10,*fim=strchr(s,'\r');
        if(fim){
            size_t n=(size_t)(fim-s);
            strncpy(este->localizacao,s,n);
            este->localizacao[n]=0;
        }else strncpy(este->localizacao,s,1023);
    }
    return quantidade;
}

/* _ZN16CXGSHttpDownloadC1Ev @00454aa0
*/
uvria_HTTPDownload_2 *uvria_CXGSHttpDownload_cria(uvria_HTTPDownload_2 *este)
{
    este->vt=(const uvria_CXGSHttpDownload_vt *)(uvria_vt_CXGSHttpDownload+2);
    uvria_XGSMutex_cria(&este->mutex,NULL,0);
    uvria_curl_global_init(3);
    este->dados=NULL;este->bytes=0;
    este->data_http[0]=0;este->progresso=0;
    este->contexto=(uvria_ContextoHTTP){0};
    memset(este->desconhecido_464,0,sizeof este->desconhecido_464);
    este->total_campos=0;
    memset(este->desconhecido_476,0,sizeof este->desconhecido_476);
    este->campos=NULL;
    memset(este->desconhecido_47c,0,sizeof este->desconhecido_47c);
    este->auxiliar=NULL;
    memset(este->desconhecido_484,0,sizeof este->desconhecido_484);
    uvria_JobQueueHTTP_2 *fila=uvria_novo(sizeof *fila,0,0);
    este->fila=uvria_CXGSJobQueue_cria(fila,0,8,0,NULL);
    return este;
}

/* _ZN16CXGSHttpDownload9WriteDataEPvjjS0_ @004553c8
*/
uint32_t uvria_CXGSHttpDownload_WriteData(const uint8_t *entrada,uint32_t tamanho,uint32_t quantidade,uvria_HTTPDownload_2 *este)
{
    uint32_t novos=tamanho*quantidade;
    if(!este->dados){
        este->dados=uvria_novo_vetor(novos,0,0);
        este->bytes=(int32_t)novos;
        memcpy(este->dados,entrada,novos);
        return novos;
    }
    uint8_t *junto=uvria_novo_vetor((uint32_t)este->bytes+novos,0,0);
    memcpy(junto,este->dados,(uint32_t)este->bytes);
    memcpy(junto+este->bytes,entrada,novos);
    if(este->dados)uvria_apaga_vetor(este->dados);
    este->dados=junto;
    este->bytes+=(int32_t)novos;
    return novos;
}
