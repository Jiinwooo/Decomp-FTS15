#include "uvria_OpenSL.h"
#include "uvria_CXGSAudio_StreamHandler.h"
#include "uvria_CXGSFile_Buffered.h"
#include "uvria_CXGSHttpDownload.h"
typedef struct uvria_CanalAudio_2 uvria_CanalAudio_2;
typedef struct uvria_PlayerAudio_2 uvria_PlayerAudio_2;
typedef struct uvria_FluxoAudio_2 uvria_FluxoAudio_2;
typedef struct uvria_EventoAudio_2 uvria_EventoAudio_2;
typedef struct uvria_ArquivoAudio_2 uvria_ArquivoAudio_2;
typedef struct {
    void *anteriores[9];
    bool (*ler_async)(uvria_ArquivoAudio_2 *,void *,int64_t,int64_t,void *,uvria_EventoAudio_2 *);
} uvria_ArquivoAudioVT_2;
struct uvria_ArquivoAudio_2 {const uvria_ArquivoAudioVT_2 *vt;};
typedef struct {
    uvria_ArquivoAudio_2 *arquivo;
    void *banco;
    int32_t formato;
    uint8_t canais,desconhecido_d[3];
    int32_t frequencia;
    void *amostras;
    int32_t tamanho,blocos_adpcm;
    uint8_t desconhecido_20[0x28];
    int64_t inicio;
    int32_t tamanho_total;
    uint8_t folga_do_fim[4];
} uvria_PatchAudio_2;
typedef struct {
    uint8_t primeiro,desconhecido_1[3];
    void *destino;
    int32_t tamanho;
    uvria_FluxoAudio_2 *fluxo;
} uvria_RecursoAudio_2;
struct uvria_FluxoAudio_2 {
    uint8_t ativo,desconhecido_1[3];
    uvria_PatchAudio_2 *patch;
    int32_t inicial,ultimo,atual;
    uint8_t liberar,desconhecido_15[3];
    uint32_t posicao;
    int32_t restante;
    uvria_BlocoFluxo blocos[2];
    uint8_t espaco_audio[0x14000];
    uvria_CanalAudio_2 *canal;
    uvria_RecursoAudio_2 *recurso;
    bool usado;
    uint8_t desconhecido_14041[3];
};
struct uvria_PlayerAudio_2 {
    uint8_t ativo,desconhecido_1[3];
    float volume;
    uint8_t desconhecido_8[4],repetir,desconhecido_d[3];
    uvria_BufferSom *buffer;
    uvria_FluxoAudio_2 *fluxo;
    uvria_CanalAudio_2 *canal;
    uvria_PlayerAudio_2 **dono;
    int estado;
};
typedef struct uvria_FilaCanalAudio_2 uvria_FilaCanalAudio_2;
typedef void (*uvria_CallbackCanal_2)(void *,uvria_CanalAudio_2 *);
typedef struct {
    int (*enfileirar)(uvria_FilaCanalAudio_2 *,const void *,unsigned);
    int (*limpar)(uvria_FilaCanalAudio_2 *);
    int (*consultar)(uvria_FilaCanalAudio_2 *,unsigned *);
    int (*registrar)(uvria_FilaCanalAudio_2 *,uvria_CallbackCanal_2,uvria_CanalAudio_2 *);
} uvria_FilaCanalVT_2;
struct uvria_FilaCanalAudio_2 {const uvria_FilaCanalVT_2 *vt;};
struct uvria_CanalAudio_2 {
    uint8_t ligado,desconhecido_1[3];
    uvria_PlayerAudio_2 *dono;
    uvria_ObjetoSL *nativo;
    uvria_ControleSom *reproducao;
    uvria_FilaCanalAudio_2 *fila;
    uvria_ControleSom *volume;
    uintptr_t desconhecido_18;
    void *efeito;
};
typedef struct uvria_MotorSL uvria_MotorSL;
typedef struct {
    uvria_ObjetoSL *mix;
    uvria_MotorSL *motor_interface;
    uvria_ObjetoSL *motor;
    uvria_CanalAudio_2 canais[12];
} uvria_PlataformaAudio_2;
typedef struct uvria_CallbackEventoAudio_2 {
    void (*funcao)(uvria_EventoAudio_2 *,const uvria_RetornoBuf *,void *);
    void *contexto;
    struct uvria_CallbackEventoAudio_2 *proximo;
} uvria_CallbackEventoAudio_2;
struct uvria_EventoAudio_2 {
    uint8_t sinalizado,mantem,desconhecido_2[2];int32_t tipo;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
    uvria_CallbackEventoAudio_2 *callbacks;
    uint8_t desconhecido_3c[4];
    uvria_RetornoBuf retorno;
    int32_t esperando;
    uint8_t desconhecido_6c[4];
};
typedef struct {
    uvria_JobHTTP *livres,*primeiro,**fim,*reserva;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
    _Alignas(void *) uint8_t thread[UINTPTR_MAX==UINT32_MAX?52:72];
    uint8_t termina,desconhecido_75[3];
} uvria_JobQueueAudio_2;
UVRIA_TAMANHO32(uvria_JobQueueAudio_2,0x78);
UVRIA_TAMANHO32(uvria_EventoAudio_2,0x70);
UVRIA_TAMANHO32(uvria_PlayerAudio_2,0x24);
UVRIA_TAMANHO32(uvria_CanalAudio_2,0x20);
UVRIA_TAMANHO32(uvria_FluxoAudio_2,0x14044);
UVRIA_LAYOUT32(uvria_PlataformaAudio_2,canais,0xc);
UVRIA_LAYOUT32(uvria_PatchAudio_2,tamanho_total,0x50);

UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(dado_00931e30) extern uvria_PlataformaAudio_2 uvria_plataforma_audio;
UVRIA_JOGO(dado_00891af0) extern uvria_PlayerAudio_2 uvria_canais_som[8];
UVRIA_JOGO(dado_00891c10) extern uvria_FluxoAudio_2 uvria_audio_fluxos[8];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12CXGSJobQueueC1Ei18EXGSThreadPriorityiPKc) extern uvria_JobQueueAudio_2 *uvria_CXGSJobQueue_cria(uvria_JobQueueAudio_2 *,int,int,int,const char *);
UVRIA_JOGO(_ZN9CXGSAudio12ms_pJobQueueE) extern uvria_JobQueueAudio_2 *uvria_CXGSAudio_ms_pJobQueue;
UVRIA_JOGO(_ZN9CXGSAudio12PlatformInitEv) extern void uvria_CXGSAudio_PlatformInit(void);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_PlayerAudio_2 *);
UVRIA_JOGO(_ZN23CXGSAudio_StreamHandler7SetUsedEb) extern void uvria_CXGSAudio_StreamHandler_SetUsed(uvria_FluxoAudio_2 *,bool);
UVRIA_JOGO(_ZN23CXGSAudio_StreamHandler15BufferNextBlockEv) extern void uvria_CXGSAudio_StreamHandler_BufferNextBlock(uvria_FluxoAudio_2 *);

static void para_canal(uvria_CanalAudio_2 *canal)
{
    if(canal->reproducao)canal->reproducao->vt->definir(canal->reproducao,1);
}

/* FUN_003b41c4 @003a41c4
*/
void uvria_CXGSAudio_CallbackSom(void *interface,uvria_CanalAudio_2 *canal)
{
    (void)interface;
    if(!canal||!canal->dono)return;
    uvria_PlayerAudio_2 *p=canal->dono;
    if(p->estado==3){
        para_canal(canal);
        if(p->dono)return;
        canal->ligado=0;
    }else{
        if(p->repetir){
            if(canal->fila)canal->fila->vt->enfileirar(canal->fila,p->buffer->amostras,p->buffer->bytes);
            return;
        }
        para_canal(canal);p->estado=3;
        if(p->dono)return;
        canal->ligado=0;canal->dono=NULL;
    }
    p->ativo=0;
}

static void finaliza_canal(uvria_CanalAudio_2 *c)
{
    if(c->dono)uvria_CXGSAudio_SoundPlayer_ReleasePlayer(c->dono);
    if(c->nativo&&c->nativo->vt)c->nativo->vt->destruir(c->nativo);
    c->nativo=NULL;c->reproducao=NULL;
}

/* _ZN9CXGSAudio16PlatformShutdownEv @003a3be0 */
void uvria_CXGSAudio_PlatformShutdown(void)
{
    if(!uvria_CXGSAudio_iniciado)return;
    uvria_CXGSAudio_iniciado=false;
    for(int i=4;i<12;i++)finaliza_canal(&uvria_plataforma_audio.canais[i]);
    for(int i=0;i<4;i++)finaliza_canal(&uvria_plataforma_audio.canais[i]);
    if(uvria_plataforma_audio.mix)uvria_plataforma_audio.mix->vt->destruir(uvria_plataforma_audio.mix);
    if(uvria_plataforma_audio.motor)uvria_plataforma_audio.motor->vt->destruir(uvria_plataforma_audio.motor);
    uvria_plataforma_audio.mix=uvria_plataforma_audio.motor=NULL;
}

/* FUN_003b40b0 @003a40b0
*/
void uvria_CXGSAudio_CallbackFluxo(void *interface,uvria_CanalAudio_2 *canal)
{
    (void)interface;
    if(!canal||!canal->dono)return;
    uvria_PlayerAudio_2 *p=canal->dono;
    uvria_FluxoAudio_2 *f=p->fluxo;
    f->blocos[f->atual].bytes=0;
    if(f->liberar){
        para_canal(canal);p->estado=3;p->ativo=0;canal->ligado=0;
        uvria_CXGSAudio_StreamHandler_SetUsed(f,false);
        if(p->dono)*p->dono=NULL;
    }else if(f->inicial==f->ultimo){
        para_canal(canal);p->estado=3;
        if(!p->dono)p->ativo=0;
        uvria_CXGSAudio_StreamHandler_SetUsed(f,false);p->fluxo=NULL;
    }else{
        f->inicial=f->ultimo;
        if(p->fluxo->restante!=0){
            f->atual=1-f->atual;uvria_CXGSAudio_StreamHandler_BufferNextBlock(p->fluxo);
        }
    }
}

/* _ZN9CXGSAudio4InitEv @003a0b58
*/
void uvria_CXGSAudio_Init(void)
{
    uvria_CXGSAudio_ms_pJobQueue=uvria_CXGSJobQueue_cria(uvria_novo(sizeof(uvria_JobQueueAudio_2),0,0),0,8,0,"AudioJobQueue");
    uvria_CXGSAudio_PlatformInit();
    for(int i=0;i<8;i++){uvria_canais_som[i].ativo=0;uvria_canais_som[i].estado=3;}
    for(int i=0;i<8;i++){
        uvria_FluxoAudio_2 *f=&uvria_audio_fluxos[i];
        if(f->usado){
            if(f->recurso){uvria_apaga(f->recurso);f->recurso=NULL;}
            f->usado=false;
        }
        f->blocos[0].dados=f->espaco_audio+0x4000;
        f->blocos[1].dados=f->espaco_audio+0xc000;
    }
}

UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataEC2E13EXGSEventTypebb) extern uvria_EventoAudio_2 *uvria_CXGSAsyncEvent_arquivo_cria(uvria_EventoAudio_2 *este,int tipo,bool a,bool b);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataED2Ev) extern uvria_EventoAudio_2 *uvria_CXGSAsyncEvent_arquivo_destroi(uvria_EventoAudio_2 *);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE17WaitForCompletionEPS0_) extern void uvria_CXGSAsyncEvent_arquivo_WaitForCompletion(void *este,uvria_RetornoBuf *retorno);

/* _ZN9CXGSAudio17OggVorbisReadFuncEPvjjS0_ @003a2454
*/
uint32_t uvria_CXGSAudio_OggVorbisReadFunc(void *destino,uint32_t tamanho,uint32_t quantos,uvria_RecursoAudio_2 *dados)
{
    uvria_PatchAudio_2 *patch=dados->fluxo->patch;
    int32_t posicao=(int32_t)dados->fluxo->posicao,bytes=(int32_t)(tamanho*quantos);
    if(bytes>patch->tamanho_total-posicao)bytes=patch->tamanho_total-posicao;
    if(!bytes)return 0;
    uvria_EventoAudio_2 evento;
    uvria_RetornoBuf retorno;
    uvria_CXGSAsyncEvent_arquivo_cria(&evento,0,true,false);
    patch->arquivo->vt->ler_async(patch->arquivo,destino,(int32_t)patch->inicio+posicao,bytes,NULL,&evento);
    uvria_CXGSAsyncEvent_arquivo_WaitForCompletion(&evento,&retorno);
    uint32_t itens=(uint32_t)retorno.resultado;
    if(retorno.resultado>0){
        dados->fluxo->posicao+=(uint32_t)retorno.resultado;
        itens=(uint32_t)(retorno.resultado/(int64_t)tamanho);
    }
    uvria_CXGSAsyncEvent_arquivo_destroi(&evento);
    return itens;
}

/* Estruturas do OpenSL ES: fila de blocos de PCM saindo no mix. */
typedef struct {uint32_t tipo,blocos;} uvria_FilaSL;
typedef struct {uint32_t tipo,canais,taxa,bits,bits_guardados,alto_falantes,ordem_bytes;} uvria_PCM_SL;
typedef struct {
    void *cria_led,*cria_vibra;
    uint32_t (*cria_tocador)(uvria_MotorSL *,uvria_ObjetoSL **,const uvria_DadosSL *origem,const uvria_DadosSL *destino,uint32_t total,const void *const *interfaces,const uint32_t *exige);
} uvria_MotorSL_vt;
struct uvria_MotorSL {const uvria_MotorSL_vt *vt;};
UVRIA_JOGO(SL_IID_BUFFERQUEUE) extern const void *const uvria_SL_IID_BUFFERQUEUE;
UVRIA_JOGO(SL_IID_EFFECTSEND) extern const void *const uvria_SL_IID_EFFECTSEND;
UVRIA_JOGO(SL_IID_VOLUME) extern const void *const uvria_SL_IID_VOLUME;
UVRIA_JOGO(SL_IID_PLAY) extern const void *const uvria_SL_IID_PLAY;

static bool pega_interface(uvria_CanalAudio_2 *canal,const void *qual,void *saida)
{
    return !canal->nativo||canal->nativo->vt->interface(canal->nativo,qual,saida)==0;
}

/* FUN_003b39dc @003a39dc
*/
void uvria_CXGSAudio_CriaCanal(uvria_CanalAudio_2 *canal,uint32_t taxa,uint32_t bits)
{
    uvria_FilaSL fila={0x800007bd,2};
    uvria_PCM_SL pcm={2,1,taxa,bits,bits,4,2};
    uvria_SaidaSL saida={4,uvria_plataforma_audio.mix};
    uvria_DadosSL origem={&fila,&pcm},destino={&saida,NULL};
    const void *interfaces[3]={uvria_SL_IID_BUFFERQUEUE,uvria_SL_IID_EFFECTSEND,uvria_SL_IID_VOLUME};
    static const uint32_t exige[3]={1,1,1};
    uvria_MotorSL *motor=uvria_plataforma_audio.motor_interface;
    if(motor->vt->cria_tocador(motor,&canal->nativo,&origem,&destino,3,interfaces,exige)!=0){canal->nativo=NULL;return;}
    if(!canal->nativo)return;
    if(canal->nativo->vt->realizar(canal->nativo,0)!=0
        ||!pega_interface(canal,uvria_SL_IID_PLAY,&canal->reproducao)
        ||!pega_interface(canal,interfaces[0],&canal->fila)
        ||!pega_interface(canal,interfaces[1],&canal->efeito)
        ||!pega_interface(canal,interfaces[2],&canal->volume))canal->nativo=NULL;
}

/* _ZN9CXGSAudio16PlatformGetVoiceENS_7EFormatEibP21CXGSAudio_SoundPlayer @003a3e74
 * Os quatro primeiros canais tocam PCM de 16 bits; os oito seguintes, o resto.
*/
uvria_CanalAudio_2 *uvria_CXGSAudio_PlatformGetVoice(int32_t formato,int32_t frequencia,bool repetir,uvria_PlayerAudio_2 *player)
{
    (void)frequencia;(void)repetir;
    int i,fim;
    if(formato==2){i=0;fim=4;}
    else if(formato==1||formato==4||formato==10){i=4;fim=12;}
    else return NULL;
    while(i<fim&&uvria_plataforma_audio.canais[i].ligado)i++;
    if(i==fim)return NULL;
    uvria_CanalAudio_2 *c=&uvria_plataforma_audio.canais[i];
    c->ligado=1;
    if(c->fila&&c->fila->vt->registrar(c->fila,player->fluxo?uvria_CXGSAudio_CallbackFluxo:uvria_CXGSAudio_CallbackSom,c)!=0){c->ligado=0;return NULL;}
    player->canal=c;
    c->ligado=1;
    c->dono=player;
    return c;
}
