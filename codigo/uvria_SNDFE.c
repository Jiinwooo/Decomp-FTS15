/* Controle do áudio de interface: estado, transporte e metadados. Não contém áudio. */
#include "uvria_CXGSMusicPlayer.h"
#include "uvria_CXGSAudio_SoundPlayer.h"
typedef struct uvria_BancoSom_FE uvria_BancoSom_FE;
typedef struct uvria_EfeitoSom_FE uvria_EfeitoSom_FE;
UVRIA_JOGO(SNDGEN_bInitialised) extern bool uvria_SNDGEN_bInitialised;
UVRIA_JOGO(SNDFE_Music_bShouldPlay) extern bool uvria_SNDFE_Music_bShouldPlay;
UVRIA_JOGO(SNDFE_Music_bPaused) extern bool uvria_SNDFE_Music_bPaused;
UVRIA_JOGO(dado_007efc4c) extern bool uvria_SNDFE_retomar;
UVRIA_JOGO(SNDFE_Music_pSource) extern uvria_CXGSMusicPlayer *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_Z19SNDFE_Music_Processv) extern void uvria_SNDFE_Music_Process(void);
void uvria_SNDFE_Music_Shutdown(void);
UVRIA_JOGO(_ZN15CXGSMusicPlayer8GetStateEv) extern int32_t uvria_CXGSMusicPlayer_GetState(uvria_CXGSMusicPlayer *fonte);
UVRIA_JOGO(_ZN15CXGSMusicPlayer4PlayEv) extern void uvria_CXGSMusicPlayer_Play(uvria_CXGSMusicPlayer *fonte);
UVRIA_JOGO(_ZN15CXGSMusicPlayer5PauseEv) extern void uvria_CXGSMusicPlayer_Pause(uvria_CXGSMusicPlayer *fonte);
UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(SNDGEN_pPatchBank) extern uvria_BancoSom_FE *uvria_SNDGEN_pPatchBank;
UVRIA_JOGO(_ZN14CXGSAudio_Bank8GetPatchEj) extern uvria_EfeitoSom_FE *uvria_CXGSAudio_Bank_GetPatch(uvria_BancoSom_FE *banco,uint32_t id);
UVRIA_JOGO(_ZN9CXGSAudio9GetPlayerEPP21CXGSAudio_SoundPlayerP15CXGSAudio_Patch) extern uvria_CXGSAudio_SoundPlayer *uvria_CXGSAudio_GetPlayer(uvria_CXGSAudio_SoundPlayer **destino,uvria_EfeitoSom_FE *efeito);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer4PlayEfb) extern void uvria_CXGSAudio_SoundPlayer_Play(uvria_CXGSAudio_SoundPlayer *canal,float volume,bool repetir);
UVRIA_JOGO(SNDFE_Music_iCurrentPlaying) extern int32_t uvria_SNDFE_Music_iCurrentPlaying;
UVRIA_JOGO(SNDFE_Music_spTrackNames) extern const char **uvria_SNDFE_Music_spTrackNames;
UVRIA_JOGO(SNDFE_Music_spArtistNames) extern const char **uvria_SNDFE_Music_spArtistNames;
/* _Z13SNDFE_Processv @00362320 */
void uvria_SNDFE_Process(void)
{if(uvria_SNDGEN_bInitialised&&uvria_SNDFE_Music_bShouldPlay)uvria_SNDFE_Music_Process();}
/* _Z14SNDFE_Shutdownv @00362754 */
void uvria_SNDFE_Shutdown(void)
{if(uvria_SNDGEN_bInitialised)uvria_SNDFE_Music_Shutdown();}
/* _Z18SNDFE_Music_ReInitv @0036286c */
void uvria_SNDFE_Music_ReInit(void)
{if(uvria_SNDGEN_bInitialised)uvria_SNDFE_Music_bShouldPlay=uvria_SNDFE_retomar&&!uvria_SNDFE_Music_bPaused;}
/* _Z19SNDFE_Music_UnPausev @003628d4
*/
void uvria_SNDFE_Music_UnPause(void)
{
    if(!uvria_SNDFE_Music_pSource){if(uvria_SNDFE_Music_bPaused)uvria_SNDFE_Music_bShouldPlay=true;return;}
    if(uvria_CXGSMusicPlayer_GetState(uvria_SNDFE_Music_pSource)==2)uvria_CXGSMusicPlayer_Play(uvria_SNDFE_Music_pSource);
}
/* _Z13SNDFE_PlaySFXif @00362970 */
void uvria_SNDFE_PlaySFX(int32_t id,float volume)
{
    if(!uvria_SNDGEN_bInitialised)return;
    float mestre=uvria_SNDGEN_fVolume[2];
    uvria_EfeitoSom_FE *efeito=uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGEN_pPatchBank,(uint32_t)id);
    uvria_CXGSAudio_SoundPlayer *canal=uvria_CXGSAudio_GetPlayer(NULL,efeito);
    if(canal)uvria_CXGSAudio_SoundPlayer_Play(canal,(mestre*volume)/1.3f,false);
}
/* _Z24SNDFE_Music_GetTrackNamev @00362a18
*/
const char *uvria_SNDFE_Music_GetTrackName(void)
{int32_t i=uvria_SNDFE_Music_iCurrentPlaying;return i<0?NULL:uvria_SNDFE_Music_spTrackNames[i];}
/* _Z25SNDFE_Music_GetArtistNamev @00362a64
*/
const char *uvria_SNDFE_Music_GetArtistName(void)
{int32_t i=uvria_SNDFE_Music_iCurrentPlaying;return i<0?NULL:uvria_SNDFE_Music_spArtistNames[i];}
/* _Z17SNDFE_Music_Pausev @00362ab0 */
void uvria_SNDFE_Music_Pause(void)
{if(uvria_SNDFE_Music_pSource)uvria_CXGSMusicPlayer_Pause(uvria_SNDFE_Music_pSource);}
typedef struct {uint8_t reserva[20];int32_t sessoes;} uvria_PerfilSom_FE;
UVRIA_LAYOUT32(uvria_PerfilSom_FE,sessoes,0x14);
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilSom_FE uvria_MP_cMyProfile;
UVRIA_JOGO(SNDFE_Music_eMode) extern int32_t uvria_SNDFE_Music_eMode;
UVRIA_JOGO(SNDFE_Music_iTrackCount) extern int32_t uvria_SNDFE_Music_iTrackCount;
UVRIA_JOGO(SNDFE_Music_iPlaylistCount) extern int32_t uvria_SNDFE_Music_iPlaylistCount;
UVRIA_JOGO(SNDFE_Music_bSetInitialPlaylist) extern bool uvria_SNDFE_Music_bSetInitialPlaylist;
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
/* _Z10SNDFE_Initb @00361fe4; 99%: XSYS_Random só altera a semente, nunca desliga o áudio no meio da chamada.
*/
void uvria_SNDFE_Init(bool alternativo)
{
    if(!uvria_SNDGEN_bInitialised)return;
    uvria_SNDFE_Music_eMode=alternativo?1:0;
    uvria_SNDFE_Music_iPlaylistCount=uvria_SNDFE_Music_iTrackCount;
    if(!alternativo){
        if(uvria_MP_cMyProfile.sessoes>=2&&!uvria_SNDFE_Music_bSetInitialPlaylist){
            int32_t anterior=uvria_SNDFE_Music_iCurrentPlaying;
            uint32_t sorteado=(uint32_t)uvria_XSYS_Random(uvria_SNDFE_Music_iTrackCount);
            uvria_SNDFE_Music_iCurrentPlaying=(int32_t)sorteado;
            uint32_t total=(uint32_t)uvria_SNDFE_Music_iPlaylistCount;
            if(total){
                if((uint32_t)anterior==(sorteado-1u)%total)++sorteado;
                uvria_SNDFE_Music_iCurrentPlaying=(int32_t)(sorteado%total);
            }
            uvria_SNDFE_Music_bSetInitialPlaylist=true;
            if(!uvria_SNDGEN_bInitialised)return;
        }else uvria_SNDFE_Music_bSetInitialPlaylist=true;
    }
    uvria_SNDFE_Music_bShouldPlay=true;
}
UVRIA_JOGO(_ZN15CXGSMusicPlayer4StopEb) extern void uvria_CXGSMusicPlayer_Stop(uvria_CXGSMusicPlayer *fonte,bool imediato);
UVRIA_JOGO(_ZN15CXGSMusicPlayerD1Ev) extern uvria_CXGSMusicPlayer *uvria_CXGSMusicPlayer_destroi(uvria_CXGSMusicPlayer *fonte);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _Z20SNDFE_Music_Shutdownv @0036277c
*/
void uvria_SNDFE_Music_Shutdown(void)
{
    if(!uvria_SNDGEN_bInitialised)return;
    uvria_SNDFE_retomar=uvria_SNDFE_Music_bShouldPlay;uvria_SNDFE_Music_bShouldPlay=false;
    if(uvria_SNDFE_Music_pSource){
        uvria_SNDFE_Music_bPaused=uvria_CXGSMusicPlayer_GetState(uvria_SNDFE_Music_pSource)==2;
        if(!uvria_SNDFE_Music_pSource)return;
        uvria_CXGSMusicPlayer_Stop(uvria_SNDFE_Music_pSource,false);
        if(uvria_SNDFE_Music_pSource)uvria_apaga(uvria_CXGSMusicPlayer_destroi(uvria_SNDFE_Music_pSource));
        uvria_SNDFE_Music_pSource=NULL;
    }
}
