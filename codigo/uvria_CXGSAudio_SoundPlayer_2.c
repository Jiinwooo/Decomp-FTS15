#include "uvria_CXGSAudio_StreamHandler.h"
typedef struct uvria_FluxoSom_2 {
    uint8_t ativo,desconhecido_1[3];
    uvria_BufferSom *buffer;
    uint8_t desconhecido_8[12];
    uint8_t liberar,desconhecido_15[3];
    uint32_t posicao,restante;
    uvria_BlocoFluxo blocos[2];
    uint8_t espaco_audio[0x14000];
    uvria_CanalSom *canal;
    void *recurso;
    bool usado;
} uvria_FluxoSom_2;
typedef struct uvria_SoundPlayer_2 {
    uint8_t ativo,desconhecido_1[3];
    float volume;
    uint8_t desconhecido_8[4],repetir,desconhecido_d[3];
    uvria_BufferSom *buffer;
    uvria_FluxoSom_2 *fluxo;
    uvria_CanalSom *canal;
    struct uvria_SoundPlayer_2 **dono;
    int estado;
} uvria_SoundPlayer_2;
UVRIA_LAYOUT32(uvria_FluxoSom_2,buffer,4);
UVRIA_LAYOUT32(uvria_FluxoSom_2,liberar,0x14);
UVRIA_LAYOUT32(uvria_FluxoSom_2,canal,0x14038);
UVRIA_LAYOUT32(uvria_FluxoSom_2,recurso,0x1403c);
UVRIA_LAYOUT32(uvria_FluxoSom_2,usado,0x14040);
UVRIA_LAYOUT32(uvria_SoundPlayer_2,fluxo,0x14);
UVRIA_LAYOUT32(uvria_SoundPlayer_2,estado,0x20);
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uint8_t uvria_CXGSAudio_mutex[];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer12PlatformStopEv) extern bool uvria_CXGSAudio_SoundPlayer_PlatformStop(uvria_SoundPlayer_2 *);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer12PlatformPlayEv) extern bool uvria_CXGSAudio_SoundPlayer_PlatformPlay(uvria_SoundPlayer_2 *);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer17PlatformSetVolumeEf) extern void uvria_CXGSAudio_SoundPlayer_PlatformSetVolume(uvria_SoundPlayer_2 *,float);
UVRIA_JOGO(_ZN23CXGSAudio_StreamHandler16BufferFirstBlockEv) extern void uvria_CXGSAudio_StreamHandler_BufferFirstBlock(uvria_FluxoSom_2 *);

/* _ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv @003a0d68
*/
void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_SoundPlayer_2 *este)
{
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    if(este->fluxo){
        uvria_FluxoSom_2 *f=este->fluxo;
        if(f->ativo)f->liberar=1;
        else if(f->usado){
            if(f->recurso){uvria_apaga(f->recurso); f->recurso=NULL;}
            f->usado=false;
        }
    }
    este->estado=3;
    if(este->canal){uvria_CXGSAudio_SoundPlayer_PlatformStop(este);este->canal=NULL;}
    este->fluxo=NULL;
    if(este->dono)*este->dono=NULL;
    este->dono=NULL;
    este->ativo=0;
    este->buffer=NULL;
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}

/* _ZN21CXGSAudio_SoundPlayer4PlayEfb @003a2148 */
void uvria_CXGSAudio_SoundPlayer_Play(uvria_SoundPlayer_2 *este,float volume,bool repetir)
{
    if(!uvria_CXGSAudio_iniciado)return;
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    este->repetir=repetir;
    if(uvria_CXGSAudio_iniciado){
        uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
        uvria_CXGSAudio_SoundPlayer_PlatformSetVolume(este,volume);
        este->volume=volume;
        uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
    }
    if(este->fluxo){
        este->repetir=0;
        este->fluxo->liberar=0;
        este->fluxo->buffer=este->buffer;
        este->fluxo->canal=este->canal;
        este->fluxo->recurso=NULL;
        este->fluxo->posicao=0;
        uvria_CXGSAudio_StreamHandler_BufferFirstBlock(este->fluxo);
        este->estado=1;
    }else if(este->canal){
        uvria_CXGSAudio_SoundPlayer_PlatformPlay(este);
        este->estado=1;
    }
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}
