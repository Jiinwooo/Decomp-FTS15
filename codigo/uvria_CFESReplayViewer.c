/* Controles do visualizador de replays e envio do vídeo. */
#include "uvria_CFESReplayViewer.h"

UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool limpar, bool som);
typedef struct {
    uint8_t desconhecido_0[0x8c50 + UVRIA_PONTEIROS(6)];
    bool envio;
} uvria_Perfil_replay;
UVRIA_LAYOUT32(uvria_Perfil_replay, envio, 0x8c50);

typedef struct {
    uint8_t desconhecido_0[0x500];
    int32_t percentual;
} uvria_Envio_replay;
UVRIA_LAYOUT32(uvria_Envio_replay, percentual, 0x500);

UVRIA_JOGO(_ZN16CFESReplayViewer19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CFESReplayViewer_ms_pHelpTextManager;
UVRIA_JOGO(_ZN16CFESReplayViewer18ms_bReplaysDeletedE) extern bool uvria_CFESReplayViewer_ms_bReplaysDeleted;
UVRIA_JOGO(_ZN11CMatchSetup9MatchKillEv) extern void uvria_CMatchSetup_MatchKill(void);
UVRIA_JOGO(_Z13FE_SetupStackPii) extern void uvria_FE_SetupStack(int32_t *telas, int32_t total);
UVRIA_JOGO(_Z23FE_SetNextForwardScreenib) extern void uvria_FE_SetNextForwardScreen(int32_t tela, bool animar);
UVRIA_JOGO(_Z16MR_DeleteReplaysv) extern void uvria_MR_DeleteReplays(void);
UVRIA_JOGO(MR_eReplayUploadMode) extern int32_t uvria_MR_eReplayUploadMode;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_replay uvria_MP_cMyProfile;
UVRIA_JOGO(MR_tYouTubeInfo) extern uvria_Envio_replay uvria_MR_tYouTubeInfo;
UVRIA_JOGO(_ZN16CFELoadingDialog10SetPercentEf) extern void uvria_CFELoadingDialog_SetPercent(float percentual);

/* _ZN16CFESReplayViewer12InitHelpTextEv @0023e0e0 */
void uvria_CFESReplayViewer_InitHelpText(uvria_CFESReplayViewer *este)
{
    uvria_CFESReplayViewer_ms_pHelpTextManager = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(uvria_CFESReplayViewer_ms_pHelpTextManager, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(uvria_CFESReplayViewer_ms_pHelpTextManager, 6, NULL, -1);
    uvria_CFEHelpTextManager_NewHelpText(uvria_CFESReplayViewer_ms_pHelpTextManager, 5, uvria_FTSstring(0xad7), -1);
}

/* _ZN16CFESReplayViewer16EndMatchCallbackEv @0023e158 */
void uvria_CFESReplayViewer_EndMatchCallback(void)
{
    uvria_MR_bReplayViewer = false;
    uvria_CMatchSetup_MatchKill();
    int32_t telas[] = {1, 30};
    uvria_FE_SetupStack(telas, 2);
    uvria_FE_SetNextForwardScreen(25, true);
}

/* _ZN16CFESReplayViewer24DeleteAllReplaysCallbackEiPv @0023e934 */
bool uvria_CFESReplayViewer_DeleteAllReplaysCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_MR_DeleteReplays();
        uvria_CFESReplayViewer_ms_bReplaysDeleted = true;
        uvria_FE_BackToScreen(true, false, true);
    }
    return false;
}

/* _ZN16CFESReplayViewer6RenderEv @0023e97c
*/
void uvria_CFESReplayViewer_Render(uvria_CFESReplayViewer *este)
{
    if (uvria_CFESReplayViewer_ms_bReplaysDeleted) return;
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (uvria_MR_eReplayUploadMode == 8 && uvria_MP_cMyProfile.envio)
        uvria_CFELoadingDialog_SetPercent((float)uvria_MR_tYouTubeInfo.percentual);
}

/* _ZN16CFESReplayViewerD0Ev @0023ed14 */
void uvria_CFESReplayViewer_destroi_e_apaga(uvria_CFESReplayViewer *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN16CFESReplayViewer12IsFullscreenEv @0023ed24 */
bool uvria_CFESReplayViewer_IsFullscreen(uvria_CFESReplayViewer *este)
{
    (void)este;
    return true;
}
