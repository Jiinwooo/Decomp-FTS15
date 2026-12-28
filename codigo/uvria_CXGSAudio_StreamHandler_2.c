#include "uvria_CXGSAudio_StreamHandler.h"
#include "uvria_CXGSFile_Buffered.h"
#include "uvria_CXGSHttpDownload.h"
typedef struct uvria_EventoStream_2 uvria_EventoStream_2;
typedef struct uvria_FluxoStream_2 uvria_FluxoStream_2;
typedef void (*uvria_CallbackStreamFunc_2)(uvria_EventoStream_2 *,const uvria_RetornoBuf *,uvria_FluxoStream_2 *);
typedef struct uvria_CallbackStream_2 {
    uvria_CallbackStreamFunc_2 funcao;
    void *contexto;
    struct uvria_CallbackStream_2 *proximo;
} uvria_CallbackStream_2;
struct uvria_EventoStream_2 {
    uint8_t sinalizado,mantem,desconhecido_2[2];
    int32_t tipo;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
    uvria_CallbackStream_2 *callbacks;
    uint8_t desconhecido_3c[4];
    uvria_RetornoBuf retorno;
    int32_t esperando;
    uint8_t desconhecido_6c[4];
};
UVRIA_TAMANHO32(uvria_EventoStream_2,0x70);
typedef struct uvria_ArquivoStream_2 uvria_ArquivoStream_2;
typedef struct {
    void *anteriores[9];
    bool (*ler_async)(uvria_ArquivoStream_2 *,void *,int64_t,int64_t,void *,uvria_EventoStream_2 *);
} uvria_ArquivoStreamVT_2;
struct uvria_ArquivoStream_2 {const uvria_ArquivoStreamVT_2 *vt;};
typedef struct {
    uvria_ArquivoStream_2 *arquivo;
    void *banco;
    int32_t formato;
    uint8_t canais,desconhecido_d[3];
    int32_t frequencia;
    void *amostras;
    int32_t tamanho,blocos_adpcm;
    uint8_t desconhecido_20[0x28];
    int64_t inicio;
} uvria_PatchStream_2;
UVRIA_LAYOUT32(uvria_PatchStream_2,formato,8);
UVRIA_LAYOUT32(uvria_PatchStream_2,inicio,0x48);
typedef struct {
    uint8_t primeiro,desconhecido_1[3];
    void *destino;
    int32_t tamanho;
    uvria_FluxoStream_2 *fluxo;
    /* OggVorbis_File, do tamanho usado em uvria_CXGSAudio_3.c, e a seção atual. */
    _Alignas(8) uint8_t ogg[UINTPTR_MAX==UINT32_MAX?0x2d0:944];
    int32_t secao;
    uint8_t folga_do_fim[4];
} uvria_RecursoStream_2;
UVRIA_TAMANHO32(uvria_RecursoStream_2,0x2e8);
struct uvria_FluxoStream_2 {
    uint8_t ativo,desconhecido_1[3];
    uvria_PatchStream_2 *patch;
    int32_t inicial,ultimo,atual;
    uint8_t liberar,desconhecido_15[3];
    uint32_t posicao;
    int32_t restante;
    uvria_BlocoFluxo blocos[2];
    uint8_t espaco_audio[0x14000];
    uvria_CanalSom *canal;
    uvria_RecursoStream_2 *recurso;
    bool usado;
};
UVRIA_LAYOUT32(uvria_FluxoStream_2,patch,4);
UVRIA_LAYOUT32(uvria_FluxoStream_2,espaco_audio,0x38);
UVRIA_LAYOUT32(uvria_FluxoStream_2,canal,0x14038);
UVRIA_LAYOUT32(uvria_FluxoStream_2,recurso,0x1403c);
UVRIA_LAYOUT32(uvria_RecursoStream_2,tamanho,8);
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uint8_t uvria_CXGSAudio_mutex[];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Z17DecodeADPCMBlocksPsPciP15CXGSAudio_Patch) extern uint32_t uvria_DecodeADPCMBlocks(int16_t *,char *,int32_t,uvria_PatchStream_2 *);
UVRIA_JOGO(_ZN23CXGSAudio_StreamHandler19PlatformBeginStreamEv) extern void uvria_CXGSAudio_StreamHandler_PlatformBeginStream(uvria_FluxoStream_2 *);
UVRIA_JOGO(_ZN23CXGSAudio_StreamHandler21PlatformEnqueueStreamEv) extern void uvria_CXGSAudio_StreamHandler_PlatformEnqueueStream(uvria_FluxoStream_2 *);

static void libera_stream(uvria_FluxoStream_2 *f)
{
    if(f->usado){
        if(f->recurso){uvria_apaga(f->recurso);f->recurso=NULL;}
        f->usado=false;
    }
}
static void decodifica_bloco(uvria_FluxoStream_2 *f)
{
    if(f->patch->formato==4){
        uvria_BlocoFluxo *b=&f->blocos[f->atual];
        uint32_t n=uvria_DecodeADPCMBlocks(b->dados,(char *)f->espaco_audio,(int32_t)b->bytes,f->patch);
        f->blocos[f->atual].bytes=n;
    }
}
void uvria_CXGSAudio_StreamHandler_BufferNextBlock(uvria_FluxoStream_2 *este);

/* _ZN23CXGSAudio_StreamHandler17AsyncLoadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv @003a1c10
*/
void uvria_CXGSAudio_StreamHandler_AsyncLoadCallback(uvria_EventoStream_2 *evento,const uvria_RetornoBuf *retorno,uvria_FluxoStream_2 *f)
{
    (void)evento;(void)retorno;
    if(!uvria_CXGSAudio_iniciado)return;
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    f->ativo=0;
    if(!f->liberar){
        decodifica_bloco(f);
        uvria_CXGSAudio_StreamHandler_PlatformEnqueueStream(f);
        f->ultimo=f->atual;
    }else libera_stream(f);
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}

/* _ZN23CXGSAudio_StreamHandler22AsyncLoadCallbackFirstEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv @003a1580
*/
void uvria_CXGSAudio_StreamHandler_AsyncLoadCallbackFirst(uvria_EventoStream_2 *evento,const uvria_RetornoBuf *retorno,uvria_FluxoStream_2 *f)
{
    (void)evento;(void)retorno;
    if(!uvria_CXGSAudio_iniciado)return;
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    f->ativo=0;
    if(!f->liberar){
        decodifica_bloco(f);
        uvria_CXGSAudio_StreamHandler_PlatformBeginStream(f);
        f->inicial=f->ultimo=f->atual;
        if(f->restante>0){f->atual=1-f->atual;uvria_CXGSAudio_StreamHandler_BufferNextBlock(f);}
    }else libera_stream(f);
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN7CXGSJobC2EPFvPS_PvES1_P14CXGSAsyncEventIS0_E) extern uvria_JobHTTP *uvria_CXGSJob_cria(uvria_JobHTTP *,void (*)(uvria_JobHTTP *,void *),void *,void *);
UVRIA_JOGO(_ZN12CXGSJobQueue9InsertJobEP7CXGSJob) extern void uvria_CXGSJobQueue_InsertJob(void *,uvria_JobHTTP *);
UVRIA_JOGO(_ZN9CXGSAudio12ms_pJobQueueE) extern void *uvria_CXGSAudio_ms_pJobQueue;
UVRIA_JOGO(_ZN9CXGSAudio18DecodeOggVorbisJobEP7CXGSJobPv) extern void uvria_CXGSAudio_DecodeOggVorbisJob(uvria_JobHTTP *,void *);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataEC2E13EXGSEventTypebb) extern uvria_EventoStream_2 *uvria_CXGSAsyncEvent_arquivo_cria(uvria_EventoStream_2 *este,int tipo,bool a,bool b);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE11AddCallbackEPFvPS1_PKS0_PvES5_) extern void uvria_CXGSAsyncEvent_arquivo_AddCallback(uvria_EventoStream_2 *,uvria_CallbackStreamFunc_2,void *);

static void decodifica_ogg(uvria_FluxoStream_2 *f)
{
    uvria_JobHTTP *t=uvria_novo(sizeof *t,0,0);
    uvria_CXGSJob_cria(t,uvria_CXGSAudio_DecodeOggVorbisJob,f->recurso,NULL);
    uvria_CXGSJobQueue_InsertJob(uvria_CXGSAudio_ms_pJobQueue,t);
}
static void le_arquivo(uvria_FluxoStream_2 *f,void *destino,int32_t bytes,uvria_CallbackStreamFunc_2 aviso)
{
    int64_t inicio=f->patch->inicio;
    int32_t posicao=(int32_t)f->posicao;
    f->posicao+=(uint32_t)bytes;
    uvria_EventoStream_2 *ev=uvria_novo(sizeof *ev,0,0);
    uvria_CXGSAsyncEvent_arquivo_cria(ev,2,true,false);
    uvria_CXGSAsyncEvent_arquivo_AddCallback(ev,aviso,f);
    f->patch->arquivo->vt->ler_async(f->patch->arquivo,destino,inicio+posicao,bytes,f,ev);
}
static int32_t reserva_bytes(uvria_FluxoStream_2 *f,int32_t limite)
{
    int32_t bytes=f->restante<limite?f->restante:limite;
    f->ativo=1;
    f->restante-=bytes;
    f->blocos[f->atual].bytes=(uint32_t)bytes;
    return bytes;
}

/* _ZN23CXGSAudio_StreamHandler15BufferNextBlockEv @003a16a4
*/
void uvria_CXGSAudio_StreamHandler_BufferNextBlock(uvria_FluxoStream_2 *este)
{
    if(!uvria_CXGSAudio_iniciado)return;
    int32_t formato=este->patch->formato;
    void *destino=formato==4?este->espaco_audio:este->blocos[este->atual].dados;
    int32_t bytes=reserva_bytes(este,formato==4?este->patch->blocos_adpcm*16:0x4000);
    if(formato==10){
        este->recurso->primeiro=0;
        este->recurso->tamanho=bytes;
        este->recurso->destino=destino;
        decodifica_ogg(este);
    }else le_arquivo(este,destino,bytes,uvria_CXGSAudio_StreamHandler_AsyncLoadCallback);
}

/* _ZN23CXGSAudio_StreamHandler16BufferFirstBlockEv @003a1844
*/
void uvria_CXGSAudio_StreamHandler_BufferFirstBlock(uvria_FluxoStream_2 *este)
{
    if(!uvria_CXGSAudio_iniciado)return;
    int32_t formato=este->patch->formato;
    este->inicial=este->ultimo=este->atual=0;
    este->restante=este->patch->tamanho;
    void *destino=formato==4?este->espaco_audio:este->blocos[0].dados;
    int32_t bytes=reserva_bytes(este,formato==4?este->patch->blocos_adpcm*16:0x8000);
    if(formato==10){
        este->recurso=uvria_novo(sizeof *este->recurso,0,0);
        este->recurso->primeiro=1;
        este->recurso->tamanho=bytes;
        este->recurso->destino=destino;
        este->recurso->fluxo=este;
        decodifica_ogg(este);
    }else le_arquivo(este,destino,bytes,uvria_CXGSAudio_StreamHandler_AsyncLoadCallbackFirst);
}
