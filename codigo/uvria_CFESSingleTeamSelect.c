/* Escolha de um time e recusa de proposta de trabalho. */
#include "uvria_CFESSingleTeamSelect.h"

UVRIA_JOGO(_ZTV20CFESSingleTeamSelect) extern const void *const uvria_vt_CFESSingleTeamSelect[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t etapa);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN20CFESSingleTeamSelect11ms_eTSFlagsE) extern int32_t uvria_CFESSingleTeamSelect_ms_eTSFlags;
UVRIA_JOGO(_ZN20CFESSingleTeamSelect15m_pTeamSelectorE) extern uvria_CFEComponent *uvria_CFESSingleTeamSelect_m_pTeamSelector;

static void encerra(uvria_CFESSingleTeamSelect *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESSingleTeamSelect_m_pTeamSelector) {
        uvria_CFESSingleTeamSelect_m_pTeamSelector->vt->destroi_e_apaga(uvria_CFESSingleTeamSelect_m_pTeamSelector);
        uvria_CFESSingleTeamSelect_m_pTeamSelector = NULL;
    }
}

static void finaliza(uvria_CFESSingleTeamSelect *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSingleTeamSelect + 2);
    encerra(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN20CFESSingleTeamSelect26DontAcceptJobOfferCallbackEiPv @00273534
*/
bool uvria_CFESSingleTeamSelect_DontAcceptJobOfferCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0 && uvria_CFESSingleTeamSelect_ms_eTSFlags == 0x40) {
        uvria_FE_SetFlowStep(9);
        uvria_FE_FlowForward();
    }
    return false;
}

/* _ZN20CFESSingleTeamSelectC1Ev @00273578 */
uvria_CFESSingleTeamSelect *uvria_CFESSingleTeamSelect_cria(uvria_CFESSingleTeamSelect *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSingleTeamSelect + 2);
    uvria_CFESSingleTeamSelect_m_pTeamSelector = NULL;
    return este;
}

/* _ZN20CFESSingleTeamSelectD2Ev @002735b8
*/
uvria_CFESSingleTeamSelect *uvria_CFESSingleTeamSelect_destroi(uvria_CFESSingleTeamSelect *este)
{
    finaliza(este);
    return este;
}

/* _ZN20CFESSingleTeamSelectD0Ev @00273630
*/
void uvria_CFESSingleTeamSelect_destroi_e_apaga(uvria_CFESSingleTeamSelect *este)
{
    finaliza(este);
    uvria_apaga(este);
}

/* _ZN20CFESSingleTeamSelect12InitHelpTextEv @00273b54 */
void uvria_CFESSingleTeamSelect_InitHelpText(uvria_CFESSingleTeamSelect *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(55), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 6, false);
}

/* _ZN20CFESSingleTeamSelect4ExitEv @00273bc4
*/
void uvria_CFESSingleTeamSelect_Exit(uvria_CFESSingleTeamSelect *este)
{
    encerra(este);
}

/* _ZN20CFESSingleTeamSelect6RenderEv @0027442c */
void uvria_CFESSingleTeamSelect_Render(uvria_CFESSingleTeamSelect *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
}

/* _ZN20CFESSingleTeamSelect12IsFullscreenEv @002747b8 */
bool uvria_CFESSingleTeamSelect_IsFullscreen(uvria_CFESSingleTeamSelect *este)
{
    (void)este;
    return true;
}
