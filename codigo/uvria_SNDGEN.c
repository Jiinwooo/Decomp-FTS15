/* Estado e níveis das fontes do jogo. A verificação usa somente chamadas simuladas. */
#include "uvria_CMyProfile.h"
#include "uvria_CXGSAudio_SoundPlayer.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(SNDGEN_bInitialised) extern uint8_t uvria_SNDGEN_bInitialised;
UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(SNDGEN_pPatchBank) extern void *uvria_SNDGEN_pPatchBank;
UVRIA_JOGO(SNDGAME_pCrowdBank) extern void *uvria_SNDGAME_pCrowdBank;
UVRIA_JOGO(SNDGAME_pCommentaryBank) extern void *uvria_SNDGAME_pCommentaryBank;
UVRIA_JOGO(SNDFE_Music_pSource) extern void *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(SNDGAME_Commentary_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_Commentary_pSource;
UVRIA_JOGO(SNDGAME_ChantReaction_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_ChantReaction_pSource[4];
UVRIA_JOGO(_ZN9CXGSAudio4InitEv) extern void uvria_CXGSAudio_Init(void);
UVRIA_JOGO(_ZN9CXGSAudio8ShutdownEv) extern void uvria_CXGSAudio_Shutdown(void);
UVRIA_JOGO(_ZN14CXGSAudio_Bank6CreateEPKcbb) extern void *uvria_CXGSAudio_Bank_Create(const char *,bool,bool);
UVRIA_JOGO(_ZN14CXGSAudio_Bank7ReleaseEv) extern void uvria_CXGSAudio_Bank_Release(void *);
UVRIA_JOGO(_Z14SNDFE_Shutdownv) extern void uvria_SNDFE_Shutdown(void);
UVRIA_JOGO(_Z16SNDGAME_Shutdownb) extern void uvria_SNDGAME_Shutdown(bool);
UVRIA_JOGO(_ZN15CXGSMusicPlayer9SetVolumeEf) extern void uvria_CXGSMusicPlayer_SetVolume(void *,float);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer9SetVolumeEf) extern void uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_CXGSAudio_SoundPlayer *,float);
void uvria_SNDGEN_SetOptionsVolumes(void);
void uvria_SNDGEN_SetVolume(int,float);

/* _Z11SNDGEN_Initv @00362ad8
*/
void uvria_SNDGEN_Init(void)
{
    if(!uvria_SNDGEN_bInitialised){
        uvria_CXGSAudio_Init();uvria_SNDGEN_pPatchBank=uvria_CXGSAudio_Bank_Create("data/audio/se.bnk",false,false);
        uvria_SNDGEN_bInitialised=1;
    }
    uvria_SNDGEN_SetOptionsVolumes();
}

/* _Z12SNDGEN_InitBv @00362c98 */
void uvria_SNDGEN_InitB(void)
{
    uvria_SNDGAME_pCrowdBank=uvria_CXGSAudio_Bank_Create("data/audio/crowd.bnk",true,false);
    uvria_SNDGAME_pCommentaryBank=uvria_CXGSAudio_Bank_Create("data/audio/commentary.bnk",true,false);
}

/* _Z15SNDGEN_Shutdownv @00362d00
*/
void uvria_SNDGEN_Shutdown(void)
{
    if(!uvria_SNDGEN_bInitialised) return;
    uvria_SNDFE_Shutdown();uvria_SNDGAME_Shutdown(true);
    uvria_CXGSAudio_Bank_Release(uvria_SNDGEN_pPatchBank);
    uvria_CXGSAudio_Bank_Release(uvria_SNDGAME_pCrowdBank);
    uvria_CXGSAudio_Bank_Release(uvria_SNDGAME_pCommentaryBank);
    uvria_SNDGEN_pPatchBank=NULL;uvria_SNDGAME_pCrowdBank=NULL;uvria_SNDGAME_pCommentaryBank=NULL;
    uvria_CXGSAudio_Shutdown();uvria_SNDGEN_bInitialised=0;
}

/* _Z24SNDGEN_SetOptionsVolumesv @00362b4c
*/
void uvria_SNDGEN_SetOptionsVolumes(void)
{
    if(uvria_SNDGEN_bInitialised){
        float v=(int32_t)uvria_MP_cMyProfile.opcoes.volumes[1]*0.06f;uvria_SNDGEN_fVolume[0]=v;
        if(uvria_SNDFE_Music_pSource) uvria_CXGSMusicPlayer_SetVolume(uvria_SNDFE_Music_pSource,v);
    }
    uvria_SNDGEN_SetVolume(2,(int32_t)uvria_MP_cMyProfile.opcoes.volumes[0]*0.1f);
    if(uvria_SNDGEN_bInitialised){
        uvria_SNDGEN_fVolume[3]=(int32_t)uvria_MP_cMyProfile.opcoes.volumes[0]*0.1f;
        float v=(int32_t)uvria_MP_cMyProfile.opcoes.volumes[2]*0.1f;uvria_SNDGEN_fVolume[1]=v;
        if(uvria_SNDGAME_Commentary_pSource) uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_Commentary_pSource,v);
    }
}

/* _Z16SNDGEN_SetVolume12eAUDIO_TYPESf @00362d9c
*/
void uvria_SNDGEN_SetVolume(int tipo,float volume)
{
    if((unsigned)tipo>=4 || !uvria_SNDGEN_bInitialised) return;
    uvria_SNDGEN_fVolume[tipo]=volume;
    if(tipo==0){if(uvria_SNDFE_Music_pSource) uvria_CXGSMusicPlayer_SetVolume(uvria_SNDFE_Music_pSource,volume);}
    else if(tipo==1){if(uvria_SNDGAME_Commentary_pSource) uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_Commentary_pSource,volume);}
    else if(tipo==2) for(unsigned i=0;i<sizeof uvria_SNDGAME_ChantReaction_pSource/sizeof uvria_SNDGAME_ChantReaction_pSource[0];i++) if(uvria_SNDGAME_ChantReaction_pSource[i])
        uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_ChantReaction_pSource[i],volume);
}
