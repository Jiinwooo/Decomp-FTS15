/* Atualização das fontes e dos níveis de reação da torcida. */
#include "uvria_CXGSAudio_SoundPlayer.h"
#include "uvria_CMatchSetup.h"
typedef struct {int quadro;uint8_t d4[0x8a00-4 + UVRIA_PONTEIROS(93)];int fase,etapa;uint8_t d8a08[0x38];int lado;uint8_t d8a44[0x8c68-0x8a44 + UVRIA_PONTEIROS(8)];int distancia_gol[2];} uvria_PartidaSom_3;
typedef struct {int ultima_reacao;uint8_t d4[0x20];} uvria_FilaSom_3;
UVRIA_JOGO(tGame) extern uvria_PartidaSom_3 uvria_tGame;
UVRIA_JOGO(GSND_tInfo) extern uvria_FilaSom_3 uvria_GSND_info;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(SNDGAME_Crowd_pSourceIDs) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_Crowd_pSourceIDs;
UVRIA_JOGO(SNDGAME_ChantReaction_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_ChantReaction_pSource[4];
UVRIA_JOGO(SNDGAME_Anticipate_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_Anticipate_pSource;
UVRIA_JOGO(SNDGAME_Crowd_fVolume) extern float uvria_SNDGAME_Crowd_fVolume;
UVRIA_JOGO(SNDGAME_Crowd_fVolumeTarget) extern float uvria_SNDGAME_Crowd_fVolumeTarget;
UVRIA_JOGO(SNDGAME_Anticipate_fVolume) extern float uvria_SNDGAME_Anticipate_fVolume;
UVRIA_JOGO(SNDGAME_Anticipate_fVolumeTarget) extern float uvria_SNDGAME_Anticipate_fVolumeTarget;
UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer8SetPitchEf) extern void uvria_CXGSAudio_SoundPlayer_SetPitch(uvria_CXGSAudio_SoundPlayer *s,float p);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer9SetVolumeEf) extern void uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_CXGSAudio_SoundPlayer *s,float v);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_CXGSAudio_SoundPlayer *s);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x,float a,float b,float c,float d);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float x,float a,float b);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int n);
UVRIA_JOGO(_Z18SNDGAME_Crowd_Playif) extern void uvria_SNDGAME_Crowd_Play(int tipo,float volume);
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern void *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZNK13CNISInterface7GetTimeEv) extern int uvria_CNISInterface_GetTime(const void *n);
static void uvria_alvo_torcida_3(void){
    switch(uvria_tGame.fase){
    case 1:{
        float d=(float)uvria_tGame.distancia_gol[1-uvria_tGame.lado];
        uvria_SNDGAME_Crowd_fVolumeTarget=uvria_XMATH_InterpolateClampFloat(d,2293760.f,983040.f,0.4f,0.8f);
        uvria_SNDGAME_Anticipate_fVolumeTarget=uvria_XMATH_InterpolateClampFloat(d,1310720.f,655360.f,0.f,0.8f);break;
    }
    case 6:case 7:
        uvria_SNDGAME_Crowd_fVolumeTarget=uvria_XMATH_InterpolateClampFloat(0.75f,0.f,1.f,0.4f,0.8f);
        uvria_SNDGAME_Anticipate_fVolumeTarget=uvria_XMATH_InterpolateClampFloat(0.5f,0.f,1.f,0.f,0.8f);break;
    default:uvria_SNDGAME_Crowd_fVolumeTarget=0.4f;uvria_SNDGAME_Anticipate_fVolumeTarget=0.f;break;
    }
}
static void uvria_volume_torcida_3(void){
    if(uvria_SNDGAME_Crowd_pSourceIDs)uvria_CXGSAudio_SoundPlayer_SetPitch(uvria_SNDGAME_Crowd_pSourceIDs,1.f);
    if(uvria_SNDGAME_Crowd_fVolume!=-1.f){
        uvria_SNDGAME_Crowd_fVolume+=uvria_SNDGAME_Crowd_fVolumeTarget>uvria_SNDGAME_Crowd_fVolume?0.0088888891f:-0.0088888891f;
        uvria_SNDGAME_Crowd_fVolume=uvria_XMATH_ClampFloat(uvria_SNDGAME_Crowd_fVolume,0.4f,0.8f);
        if(uvria_SNDGAME_Crowd_pSourceIDs)uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_Crowd_pSourceIDs,uvria_SNDGEN_fVolume[3]*uvria_SNDGAME_Crowd_fVolume);
    }
    uvria_SNDGAME_Anticipate_fVolume+=uvria_SNDGAME_Anticipate_fVolumeTarget>uvria_SNDGAME_Anticipate_fVolume?0.0088888891f:-0.0088888891f;
    uvria_SNDGAME_Anticipate_fVolume=uvria_XMATH_ClampFloat(uvria_SNDGAME_Anticipate_fVolume,0.f,0.8f);
    if(uvria_SNDGAME_Anticipate_pSource)uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_Anticipate_pSource,uvria_SNDGEN_fVolume[3]*uvria_SNDGAME_Anticipate_fVolume);
}
static void uvria_reacao_torcida_3(float volume){
    int i=uvria_XSYS_RandomNoSync(5);uvria_SNDGAME_Crowd_Play(i+9,volume*uvria_SNDGEN_fVolume[3]);uvria_GSND_info.ultima_reacao=uvria_tGame.quadro;
}
/* _Z21SNDGAME_Crowd_Processv @00363748
*/
void uvria_SNDGAME_Crowd_Process(void){
    if(uvria_CMatchSetup_ms_tInfo.modo==7)return;
    uvria_alvo_torcida_3();uvria_volume_torcida_3();
    for(int i=0;i<4;i++){uvria_CXGSAudio_SoundPlayer *s=uvria_SNDGAME_ChantReaction_pSource[i];if(s&&s->estado==3){uvria_CXGSAudio_SoundPlayer_ReleasePlayer(s);uvria_SNDGAME_ChantReaction_pSource[i]=NULL;break;}}
    if(uvria_CMatchSetup_ms_tInfo.modo!=7){
        if((!uvria_GSND_info.ultima_reacao||(int)((unsigned)uvria_tGame.quadro-uvria_GSND_info.ultima_reacao)>1200)&&!uvria_XSYS_RandomNoSync(100))uvria_reacao_torcida_3(0.8f);
        if(uvria_tGame.fase==1){const volatile int *etapa=&uvria_tGame.etapa;if(*etapa==2&&uvria_CNISInterface_GetTime(uvria_CNISInterface_GetInstance())==180)uvria_reacao_torcida_3(0.9f);}
    }
}
