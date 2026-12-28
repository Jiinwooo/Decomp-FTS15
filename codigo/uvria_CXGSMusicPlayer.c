/* Controle da sessão do reprodutor da plataforma. */
#include "uvria_CXGSMusicPlayer.h"
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(_ZN15CXGSMusicPlayer19m_bUserMusicPlayingE) extern bool uvria_CXGSMusicPlayer_m_bUserMusicPlaying;
static void transporte(uvria_CXGSMusicPlayer *este,int comando,int estado)
{
    if(!uvria_CXGSAudio_iniciado) return;
    if(este->transporte) este->transporte->vt->definir(este->transporte,comando);
    este->estado=estado;
}

/* _ZN15CXGSMusicPlayer19GetUserMusicPlayingEv @003a2310 */
bool uvria_CXGSMusicPlayer_GetUserMusicPlaying(void)
{
    return uvria_CXGSMusicPlayer_m_bUserMusicPlaying;
}

/* _ZN15CXGSMusicPlayer8GetStateEv @003a244c */
int uvria_CXGSMusicPlayer_GetState(uvria_CXGSMusicPlayer *este)
{
    return este->estado;
}

/* _ZN15CXGSMusicPlayer4StopEb @003a4620 */
void uvria_CXGSMusicPlayer_Stop(uvria_CXGSMusicPlayer *este,bool imediato)
{
    (void)imediato; transporte(este,1,3);
}

/* _ZN15CXGSMusicPlayer10FreeNativeEv @003a4934 */
void uvria_CXGSMusicPlayer_FreeNative(uvria_CXGSMusicPlayer *este)
{
    if(uvria_CXGSAudio_iniciado && este->nativo){ este->nativo->vt->destruir(este->nativo); este->nativo=NULL; }
}

/* _ZN15CXGSMusicPlayer4PlayEv @003a4980 */
void uvria_CXGSMusicPlayer_Play(uvria_CXGSMusicPlayer *este)
{
    transporte(este,3,1);
}

/* _ZN15CXGSMusicPlayer5PauseEv @003a49d4 */
void uvria_CXGSMusicPlayer_Pause(uvria_CXGSMusicPlayer *este)
{
    transporte(este,2,2);
}

/* _ZN15CXGSMusicPlayerD1Ev @003a2434 */
uvria_CXGSMusicPlayer *uvria_CXGSMusicPlayer_destroi(uvria_CXGSMusicPlayer *este)
{
    uvria_CXGSMusicPlayer_FreeNative(este); return este;
}

/* LDRSH, índice deslocado de um bit: 150 níveis int16_t, não floats. */
UVRIA_JOGO(dado_00931fbc) extern int16_t uvria_ganhos[150];
static int nivel_volume(float volume){
    float indice=volume*100.0f;
    return uvria_ganhos[!(indice>0) ? 0 : indice>=149.0f ? 149 : (int)indice];
}

/* _ZN15CXGSMusicPlayer9SetVolumeEf @003a4a28 */
void uvria_CXGSMusicPlayer_SetVolume(uvria_CXGSMusicPlayer *este,float volume)
{
    if(uvria_CXGSAudio_iniciado && este->volume) este->volume->vt->definir(este->volume,nivel_volume(volume));
}


