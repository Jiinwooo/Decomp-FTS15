/* Controle de estado do tocador: chamadas de áudio da plataforma, sem reproduzir arquivos. */
#include "uvria_CXGSAudio_SoundPlayer.h"
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uint8_t uvria_CXGSAudio_mutex[];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
void uvria_CXGSAudio_SoundPlayer_PlatformSetPitch(uvria_CXGSAudio_SoundPlayer *,float);
bool uvria_CXGSAudio_SoundPlayer_PlatformPause(uvria_CXGSAudio_SoundPlayer *);
bool uvria_CXGSAudio_SoundPlayer_PlatformResume(uvria_CXGSAudio_SoundPlayer *);
extern void uvria_CXGSAudio_SoundPlayer_PlatformSetVolume(uvria_CXGSAudio_SoundPlayer *,float);

/* _ZN21CXGSAudio_SoundPlayer9SetVolumeEf @003a1d14 */
void uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_CXGSAudio_SoundPlayer *este,float volume)
{
    if(!uvria_CXGSAudio_iniciado) return;
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    uvria_CXGSAudio_SoundPlayer_PlatformSetVolume(este,volume); este->volume=volume;
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}

/* _ZN21CXGSAudio_SoundPlayer8SetPitchEf @003a1d90 */
void uvria_CXGSAudio_SoundPlayer_SetPitch(uvria_CXGSAudio_SoundPlayer *este,float tom)
{
    if(!uvria_CXGSAudio_iniciado) return;
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    uvria_CXGSAudio_SoundPlayer_PlatformSetPitch(este,tom);
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
}

/* _ZN21CXGSAudio_SoundPlayer5PauseEv @003a2280 */
void uvria_CXGSAudio_SoundPlayer_Pause(uvria_CXGSAudio_SoundPlayer *este)
{
    if(uvria_CXGSAudio_iniciado && este->canal){ uvria_CXGSAudio_SoundPlayer_PlatformPause(este); este->estado=2; }
}

/* _ZN21CXGSAudio_SoundPlayer6ResumeEv @003a22c8 */
void uvria_CXGSAudio_SoundPlayer_Resume(uvria_CXGSAudio_SoundPlayer *este)
{
    if(uvria_CXGSAudio_iniciado && este->canal){ uvria_CXGSAudio_SoundPlayer_PlatformResume(este); este->estado=1; }
}

/* _ZN21CXGSAudio_SoundPlayer12PlatformStopEv @003a4294 */
bool uvria_CXGSAudio_SoundPlayer_PlatformStop(uvria_CXGSAudio_SoundPlayer *este)
{
    uvria_CanalSom *c=este->canal;
    if(uvria_CXGSAudio_iniciado){
        if(c->reproducao) c->reproducao->vt->definir(c->reproducao,1);
        if(c->fila) c->fila->vt->limpar(c->fila);
    }
    c->dono=NULL; c->ligado=0; return true;
}

/* _ZN21CXGSAudio_SoundPlayer16PlatformSetPitchEf @003a445c */
void uvria_CXGSAudio_SoundPlayer_PlatformSetPitch(uvria_CXGSAudio_SoundPlayer *este,float tom)
{
    (void)este; (void)tom;
}

/* _ZN21CXGSAudio_SoundPlayer13PlatformPauseEv @003a4460 */
bool uvria_CXGSAudio_SoundPlayer_PlatformPause(uvria_CXGSAudio_SoundPlayer *este)
{
    uvria_ControleSom *p=este->canal->reproducao;
    if(p) p->vt->definir(p,2); return true;
}

/* _ZN21CXGSAudio_SoundPlayer14PlatformResumeEv @003a448c */
bool uvria_CXGSAudio_SoundPlayer_PlatformResume(uvria_CXGSAudio_SoundPlayer *este)
{
    uvria_ControleSom *p=este->canal->reproducao;
    if(p) p->vt->definir(p,3); return true;
}

/* LDRSH, índice deslocado de um bit: 150 níveis int16_t, não floats. */
UVRIA_JOGO(dado_00931fbc) extern int16_t uvria_ganhos[150];
static int nivel_volume(float volume){
    float indice=volume*100.0f;
    return uvria_ganhos[!(indice>0) ? 0 : indice>=149.0f ? 149 : (int)indice];
}

/* _ZN21CXGSAudio_SoundPlayer12PlatformPlayEv @003a4308
*/
bool uvria_CXGSAudio_SoundPlayer_PlatformPlay(uvria_CXGSAudio_SoundPlayer *este)
{
    uvria_CanalSom *c=este->canal;
    if(c->fila){c->fila->vt->limpar(c->fila); c->fila->vt->enfileirar(c->fila,este->buffer->amostras,este->buffer->bytes);}
    if(c->volume)c->volume->vt->definir(c->volume,nivel_volume(este->volume));
    if(c->reproducao)c->reproducao->vt->definir(c->reproducao,3); return true;
}

/* _ZN21CXGSAudio_SoundPlayer17PlatformSetVolumeEf @003a43d8 */
void uvria_CXGSAudio_SoundPlayer_PlatformSetVolume(uvria_CXGSAudio_SoundPlayer *este,float volume)
{
    if(este->canal && este->canal->volume){uvria_ControleSom *v=este->canal->volume; v->vt->definir(v,nivel_volume(volume));}
}


