/* Estado e filas de som da partida; os serviços de reprodução continuam no motor. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desconhecido_0[32 + UVRIA_PONTEIROS(4)]; int estado; } uvria_CanalSom;
typedef struct { int trecho, prioridade; } uvria_EntradaComentario;
typedef struct { int desconhecido_0; uvria_EntradaComentario fila[3]; int total, desconhecido_20; } uvria_FilaSom;
typedef struct { uint8_t desconhecido_0[0x8a00 + UVRIA_PONTEIROS(93)]; int modo; } uvria_TGame_som;
typedef struct { uint8_t desconhecido_0[12]; int tipo; } uvria_Setup_som;
UVRIA_JOGO(tGame) extern uvria_TGame_som uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Setup_som uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(SNDGAME_iSfxBeingPlayed) extern int uvria_SNDGAME_efeitos;
UVRIA_JOGO(SNDGAME_bInitialised) extern bool uvria_SNDGAME_bInitialised;
UVRIA_JOGO(SNDGAME_bCommentaryEnabled) extern bool uvria_SNDGAME_bCommentaryEnabled;
UVRIA_JOGO(SNDGAME_Commentary_pSource) extern uvria_CanalSom *uvria_SNDGAME_Commentary_pSource;
UVRIA_JOGO(SNDGAME_Crowd_pSourceIDs) extern uvria_CanalSom *uvria_SNDGAME_Crowd_pSourceIDs;
UVRIA_JOGO(SNDGAME_Anticipate_pSource) extern uvria_CanalSom *uvria_SNDGAME_Anticipate_pSource;
UVRIA_JOGO(SNDGAME_pRainSound) extern uvria_CanalSom *uvria_SNDGAME_pRainSound;
UVRIA_JOGO(SNDGAME_pTrainingSound) extern uvria_CanalSom *uvria_SNDGAME_pTrainingSound;
UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(GSND_tInfo) extern uvria_FilaSom uvria_GSND_info;
/* As entradas abaixo também são alcançadas por ponteiros da tabela X_iCommXRef. */
UVRIA_JOGO(X_iCommXRef_CALL_CORNER) extern const uint16_t uvria_ref_escanteio[15];
UVRIA_JOGO(X_iCommXRef_CALL_FK_DIRECT) extern const uint16_t uvria_ref_falta_direta[6];
UVRIA_JOGO(X_iCommXRef_CALL_FREEKICK) extern const uint16_t uvria_ref_falta[6];
UVRIA_JOGO(X_iCommXRef) extern uint16_t *uvria_X_indices_narracao[1462];
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_Z18SNDGAME_Crowd_Playif) extern void uvria_SNDGAME_Crowd_Play(int reacao,float volume);
UVRIA_JOGO(_Z19SNDFE_Music_Processv) extern void uvria_SNDFE_Music_Process(void);
UVRIA_JOGO(_Z20SNDGAME_Crowd_Resumev) extern void uvria_SNDGAME_Crowd_Resume(void);
UVRIA_JOGO(_Z21SNDGAME_Crowd_Processv) extern void uvria_SNDGAME_Crowd_Process(void);
UVRIA_JOGO(_Z26SNDGAME_Commentary_Processv) extern void uvria_SNDGAME_Commentary_Process(void);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_CanalSom *canal);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer6ResumeEv) extern void uvria_CXGSAudio_SoundPlayer_Resume(uvria_CanalSom *canal);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer9SetVolumeEf) extern void uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_CanalSom *canal,float volume);
static void libera_narracao(void)
{
 if(uvria_SNDGAME_Commentary_pSource) { uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_SNDGAME_Commentary_pSource);uvria_SNDGAME_Commentary_pSource=NULL; }
}
/* _Z27SNDGAME_ResetSfxBeingPlayedv @003633dc */
void uvria_SNDGAME_ResetSfxBeingPlayed(void)
{
    uvria_SNDGAME_efeitos=0;
}
/* _Z15SNDGAME_Processv @00363400
*/
void uvria_SNDGAME_Process(void)
{
    uvria_SNDFE_Music_Process();
    if(!uvria_SNDGAME_bInitialised)return;
    uvria_SNDGAME_Commentary_Process();uvria_SNDGAME_Crowd_Process();if(uvria_NIS_Active(false))return;
    int modo=uvria_tGame.modo;
    uvria_XSYS_RandomNoSync(modo==4 || modo==7 || modo==8 ? 45 : 120);
}
/* _Z27SNDGAME_Commentary_Shutdownv @00364048 */
void uvria_SNDGAME_Commentary_Shutdown(void)
{
    libera_narracao();uvria_SNDGAME_bCommentaryEnabled=false;
}
/* _Z23SNDGAME_Commentary_Stopv @003642b8 */
void uvria_SNDGAME_Commentary_Stop(void)
{
    libera_narracao();
}
/* _Z14SNDGAME_Resumev @00364300
*/
void uvria_SNDGAME_Resume(void)
{
    if(!uvria_SNDGAME_bInitialised)return;
    uvria_SNDGAME_Crowd_Resume();
    if(uvria_SNDGAME_Commentary_pSource && uvria_SNDGAME_Commentary_pSource->estado==2)uvria_CXGSAudio_SoundPlayer_Resume(uvria_SNDGAME_Commentary_pSource);
    if(uvria_SNDGAME_pRainSound)uvria_CXGSAudio_SoundPlayer_Resume(uvria_SNDGAME_pRainSound);
    if(uvria_SNDGAME_pTrainingSound)uvria_CXGSAudio_SoundPlayer_Resume(uvria_SNDGAME_pTrainingSound);
}
/* _Z26SNDGAME_Crowd_PlayReactioni @00364764
*/
void uvria_SNDGAME_Crowd_PlayReaction(int reacao)
{
    if(!uvria_SNDGAME_bInitialised || uvria_CMatchSetup_ms_tInfo.tipo==7 || uvria_CMatchSetup_ms_tInfo.tipo==12)return;
    float fator=0.0f;
    if ((unsigned)reacao<=8u) fator=0.8f;
    else if (reacao==14) fator=0.9f;
    else if (reacao==15 || reacao==16) fator=1.0f;
    uvria_SNDGAME_Crowd_Play(reacao,fator*uvria_SNDGEN_fVolume[3]);
}
/* _Z30SNDGAME_Crowd_SilenceMainCrowdv @003649ec */
void uvria_SNDGAME_Crowd_SilenceMainCrowd(void)
{
    if(uvria_SNDGAME_Crowd_pSourceIDs)uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_Crowd_pSourceIDs,0.0f);
    if(uvria_SNDGAME_Anticipate_pSource)uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_Anticipate_pSource,0.0f);
}
/* _Z26SNDGAME_Commentary_Playingv @00364a4c
*/
bool uvria_SNDGAME_Commentary_Playing(void)
{
    return uvria_SNDGAME_Commentary_pSource && uvria_SNDGAME_Commentary_pSource->estado==1;
}
/* _Z37SNDGAME_Commentary_QueueTypeXPriorityiii @00364bdc
*/
void uvria_SNDGAME_Commentary_QueueTypeXPriority(int tipo,int indice,int prioridade)
{
    int n=uvria_GSND_info.total;
    for(int i=0;i<n;++i) if(uvria_GSND_info.fila[i].prioridade<prioridade){n=i;uvria_GSND_info.total=i;break;}
    if(n>=3)return;
    uvria_GSND_info.fila[n].trecho=uvria_X_indices_narracao[tipo][indice];
    uvria_GSND_info.fila[uvria_GSND_info.total].prioridade=prioridade;
    ++uvria_GSND_info.total;
}
/* _Z29SNDGAME_Commentary_SetEnabledb @00364c98 */
void uvria_SNDGAME_Commentary_SetEnabled(bool ativo)
{
    uvria_SNDGAME_bCommentaryEnabled=ativo;
}
/* _Z36SNDGAME_Commentary_ShutdownIfStoppedv @00364cb8
*/
void uvria_SNDGAME_Commentary_ShutdownIfStopped(void)
{
    if(uvria_SNDGAME_Commentary_pSource && uvria_SNDGAME_Commentary_pSource->estado!=1){
        libera_narracao();uvria_SNDGAME_bCommentaryEnabled=false;
    }
}
/* _Z25SNDGAME_GetSfxBeingPlayedv @0036501c */
int uvria_SNDGAME_GetSfxBeingPlayed(void)
{
    return uvria_SNDGAME_efeitos;
}
