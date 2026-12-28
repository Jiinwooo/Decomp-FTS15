/* Gestão dos efeitos da partida, torcida e narração. */
#include "uvria_CXGSAudio_SoundPlayer.h"
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(SNDGAME_Crowd_pSourceIDs) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_Crowd_pSourceIDs;
UVRIA_JOGO(SNDGAME_ChantReaction_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_ChantReaction_pSource[4];
UVRIA_JOGO(SNDGAME_Anticipate_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_Anticipate_pSource;
UVRIA_JOGO(SNDGAME_Commentary_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_Commentary_pSource;
UVRIA_JOGO(SNDGAME_pRainSound) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_pRainSound;
UVRIA_JOGO(SNDGAME_pTrainingSound) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_pTrainingSound;
UVRIA_JOGO(SNDGAME_bInitialised) extern bool uvria_SNDGAME_bInitialised;
UVRIA_JOGO(SNDGAME_bCommentaryEnabled) extern bool uvria_SNDGAME_bCommentaryEnabled;
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer5PauseEv) extern void uvria_CXGSAudio_SoundPlayer_Pause(uvria_CXGSAudio_SoundPlayer *este);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer6ResumeEv) extern void uvria_CXGSAudio_SoundPlayer_Resume(uvria_CXGSAudio_SoundPlayer *este);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_CXGSAudio_SoundPlayer *este);

/* _Z19SNDGAME_Crowd_Pausev @00364180
*/
void uvria_SNDGAME_Crowd_Pause(void)
{
    if (uvria_CMatchSetup_ms_tInfo.modo==7) return;
    if (uvria_SNDGAME_Crowd_pSourceIDs) uvria_CXGSAudio_SoundPlayer_Pause(uvria_SNDGAME_Crowd_pSourceIDs);
    for (size_t i=0;i<sizeof uvria_SNDGAME_ChantReaction_pSource/sizeof *uvria_SNDGAME_ChantReaction_pSource;++i) {
        uvria_CXGSAudio_SoundPlayer *s=uvria_SNDGAME_ChantReaction_pSource[i];
        if (s && s->estado==1) uvria_CXGSAudio_SoundPlayer_Pause(s);
    }
    if (uvria_SNDGAME_Anticipate_pSource) uvria_CXGSAudio_SoundPlayer_Pause(uvria_SNDGAME_Anticipate_pSource);
}

/* _Z20SNDGAME_Crowd_Resumev @003643b8
*/
void uvria_SNDGAME_Crowd_Resume(void)
{
    if (uvria_CMatchSetup_ms_tInfo.modo==7) return;
    if (uvria_SNDGAME_Crowd_pSourceIDs && uvria_SNDGAME_Crowd_pSourceIDs->estado==2) uvria_CXGSAudio_SoundPlayer_Resume(uvria_SNDGAME_Crowd_pSourceIDs);
    for (size_t i=0;i<sizeof uvria_SNDGAME_ChantReaction_pSource/sizeof *uvria_SNDGAME_ChantReaction_pSource;++i) {
        uvria_CXGSAudio_SoundPlayer *s=uvria_SNDGAME_ChantReaction_pSource[i];
        if (s && s->estado==2) uvria_CXGSAudio_SoundPlayer_Resume(s);
    }
    if (uvria_SNDGAME_Anticipate_pSource) uvria_CXGSAudio_SoundPlayer_Resume(uvria_SNDGAME_Anticipate_pSource);
}

static void solta_fonte(uvria_CXGSAudio_SoundPlayer **fonte)
{
    if (*fonte) {
        uvria_CXGSAudio_SoundPlayer_ReleasePlayer(*fonte);
        *fonte=NULL;
    }
}

/* _Z22SNDGAME_Crowd_Shutdownv @00363ed8 */
void uvria_SNDGAME_Crowd_Shutdown(void)
{
    solta_fonte(&uvria_SNDGAME_Crowd_pSourceIDs);
    solta_fonte(&uvria_SNDGAME_Anticipate_pSource);
    for (size_t i=0;i<sizeof uvria_SNDGAME_ChantReaction_pSource/sizeof *uvria_SNDGAME_ChantReaction_pSource;++i) solta_fonte(&uvria_SNDGAME_ChantReaction_pSource[i]);
}

/* _Z13SNDGAME_Pauseb @003640b0 */
void uvria_SNDGAME_Pause(bool narracao)
{
    if (!uvria_SNDGAME_bInitialised) return;
    uvria_SNDGAME_Crowd_Pause();
    if (narracao) solta_fonte(&uvria_SNDGAME_Commentary_pSource);
    if (uvria_SNDGAME_pRainSound) uvria_CXGSAudio_SoundPlayer_Pause(uvria_SNDGAME_pRainSound);
    if (uvria_SNDGAME_pTrainingSound) uvria_CXGSAudio_SoundPlayer_Pause(uvria_SNDGAME_pTrainingSound);
}

/* _Z16SNDGAME_Shutdownb @00363dc0 */
void uvria_SNDGAME_Shutdown(bool narracao)
{
    if (!uvria_SNDGAME_bInitialised) return;
    uvria_SNDGAME_Crowd_Shutdown();
    if (narracao) {
        solta_fonte(&uvria_SNDGAME_Commentary_pSource);
        uvria_SNDGAME_bCommentaryEnabled=false;
    }
    uvria_SNDGAME_bInitialised=false;
    if (uvria_SNDGAME_pRainSound) uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_SNDGAME_pRainSound);
    uvria_SNDGAME_pRainSound=NULL;
    if (uvria_SNDGAME_pTrainingSound) uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_SNDGAME_pTrainingSound);
    uvria_SNDGAME_pTrainingSound=NULL;
}

/* Fila da narração e canais de fundo. As chamadas externas são dublês na prova. */
typedef struct { int trecho, prioridade; } uvria_EntradaComentario_2;
typedef struct { int ultima_reacao; uvria_EntradaComentario_2 fila[3]; int total, prioridade_atual; } uvria_FilaSom_2;
UVRIA_TAMANHO_FIXO(uvria_FilaSom_2,36);
typedef struct { uint8_t desconhecido_0[0x8c3c + UVRIA_PONTEIROS(6)]; int volume_treino; } uvria_PerfilSomTreino_2;
typedef struct uvria_EfeitoSom_FE uvria_EfeitoSom_FE;
UVRIA_JOGO(GSND_tInfo) extern uvria_FilaSom_2 uvria_GSND_info;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilSomTreino_2 uvria_MP_cMyProfile;
UVRIA_JOGO(SNDGAME_iSfxBeingPlayed) extern int uvria_SNDGAME_efeitos;
UVRIA_JOGO(SNDGAME_Crowd_fVolume) extern float uvria_SNDGAME_Crowd_fVolume;
UVRIA_JOGO(SNDGAME_Crowd_fVolumeTarget) extern float uvria_SNDGAME_Crowd_fVolumeTarget;
UVRIA_JOGO(SNDGAME_Anticipate_fVolume) extern float uvria_SNDGAME_Anticipate_fVolume;
UVRIA_JOGO(SNDGAME_Anticipate_fVolumeTarget) extern float uvria_SNDGAME_Anticipate_fVolumeTarget;
UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(SNDGEN_pPatchBank) extern void *uvria_SNDGEN_pPatchBank;
UVRIA_JOGO(_ZN14CXGSAudio_Bank8GetPatchEj) extern uvria_EfeitoSom_FE *uvria_CXGSAudio_Bank_GetPatch(void *banco,uint32_t id);
UVRIA_JOGO(_ZN9CXGSAudio9GetPlayerEPP21CXGSAudio_SoundPlayerP15CXGSAudio_Patch) extern uvria_CXGSAudio_SoundPlayer *uvria_CXGSAudio_GetPlayer(uvria_CXGSAudio_SoundPlayer **destino,uvria_EfeitoSom_FE *efeito);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer4PlayEfb) extern void uvria_CXGSAudio_SoundPlayer_Play(uvria_CXGSAudio_SoundPlayer *canal,float volume,bool repetir);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer9SetVolumeEf) extern void uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_CXGSAudio_SoundPlayer *canal,float volume);

static void fundo_som_2(uvria_CXGSAudio_SoundPlayer **destino,uint32_t id,float volume){
    if(!*destino){
        uvria_CXGSAudio_GetPlayer(destino,uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGEN_pPatchBank,id));
        if(!*destino)return;
        uvria_CXGSAudio_SoundPlayer_Play(*destino,volume,true);
    }
    uvria_CXGSAudio_SoundPlayer_SetVolume(*destino,volume);
}

UVRIA_JOGO(SNDGAME_iCommSincePlayed) extern int32_t uvria_SNDGAME_iCommSincePlayed;
UVRIA_JOGO(SNDGAME_pCommentaryBank) extern void *uvria_SNDGAME_pCommentaryBank;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x,float a,float b,float c,float d);

typedef struct {
    uvria_TPoint3D posicao;
    uvria_TPoint passo;int passo_z;
    uint8_t desconhecido_18[0xc];
    int rapidez_plana,desconhecido_28;
    uvria_TPoint passo_anterior;int passo_anterior_z;
} uvria_BolaSom_2;
UVRIA_LAYOUT32(uvria_BolaSom_2,passo,0xc);
UVRIA_LAYOUT32(uvria_BolaSom_2,rapidez_plana,0x24);
UVRIA_LAYOUT32(uvria_BolaSom_2,passo_anterior,0x2c);
UVRIA_JOGO(cBall) extern uvria_BolaSom_2 uvria_cBall;
UVRIA_JOGO(SNDGEN_bInitialised) extern bool uvria_SNDGEN_bInitialised;
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int32_t uvria_XMATH_Distance(const uvria_TPoint *,const uvria_TPoint *);

