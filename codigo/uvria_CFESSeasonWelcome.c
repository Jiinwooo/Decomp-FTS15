/* Boas-vindas e escolha do time para a temporada. */
#include "uvria_CFESSeasonWelcome.h"

UVRIA_JOGO(_ZTV17CFESSeasonWelcome) extern const void *const uvria_vt_CFESSeasonWelcome[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN17CFESSeasonWelcome15m_pTeamSelectorE) extern uvria_CFEComponent *uvria_CFESSeasonWelcome_m_pTeamSelector;
UVRIA_JOGO(_ZN17CFESSeasonWelcome7m_pMenuE) extern uvria_CFEComponent *uvria_CFESSeasonWelcome_m_pMenu;
UVRIA_JOGO(_ZN17CFESSeasonWelcome14m_bUnlockedVIPE) extern bool uvria_CFESSeasonWelcome_m_bUnlockedVIP;
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);

/* _ZN17CFESSeasonWelcomeC2Ev @0025f12c */
uvria_CFESSeasonWelcome *uvria_CFESSeasonWelcome_cria(uvria_CFESSeasonWelcome *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonWelcome + 2);
    return este;
}

/* _ZN17CFESSeasonWelcomeD1Ev @0025f158 */
uvria_CFESSeasonWelcome *uvria_CFESSeasonWelcome_destroi(uvria_CFESSeasonWelcome *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN17CFESSeasonWelcomeD0Ev @0025f15c */
void uvria_CFESSeasonWelcome_destroi_e_apaga(uvria_CFESSeasonWelcome *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN17CFESSeasonWelcome12InitHelpTextEv @0025f16c */
void uvria_CFESSeasonWelcome_InitHelpText(uvria_CFESSeasonWelcome *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(55), -1);
}

/* _ZN17CFESSeasonWelcome4ExitEv @0025f5b0
*/
void uvria_CFESSeasonWelcome_Exit(uvria_CFESSeasonWelcome *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESSeasonWelcome_m_pTeamSelector) {
        uvria_CFESSeasonWelcome_m_pTeamSelector->vt->destroi_e_apaga(uvria_CFESSeasonWelcome_m_pTeamSelector);
        uvria_CFESSeasonWelcome_m_pTeamSelector = NULL;
    }
    if (uvria_CFESSeasonWelcome_m_pMenu) {
        uvria_CFESSeasonWelcome_m_pMenu->vt->destroi_e_apaga(uvria_CFESSeasonWelcome_m_pMenu);
        uvria_CFESSeasonWelcome_m_pMenu = NULL;
    }
    uvria_CGfxKits_EndBuildKit();
}

/* _ZN17CFESSeasonWelcome6RenderEv @0025fe64
*/
void uvria_CFESSeasonWelcome_Render(uvria_CFESSeasonWelcome *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (uvria_CFESSeasonWelcome_m_pMenu)
        uvria_CFESSeasonWelcome_m_pMenu->vt->Render(uvria_CFESSeasonWelcome_m_pMenu);
}

/* _ZN17CFESSeasonWelcome11UnlockedVipEv @0025fec0 */
void uvria_CFESSeasonWelcome_UnlockedVip(void)
{
    uvria_CFESSeasonWelcome_m_bUnlockedVIP = true;
}

/* _ZN17CFESSeasonWelcome12IsFullscreenEv @00260134 */
bool uvria_CFESSeasonWelcome_IsFullscreen(uvria_CFESSeasonWelcome *este)
{
    (void)este;
    return true;
}
