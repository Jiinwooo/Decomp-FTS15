/* Estatísticas do time com menu e campo. */
#include "uvria_CFESTeamStats.h"

UVRIA_JOGO(_ZTV13CFESTeamStats) extern const void *const uvria_vt_CFESTeamStats[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);

/* _ZN13CFESTeamStatsC1Ev @00243df8 */
uvria_CFESTeamStats *uvria_CFESTeamStats_cria(uvria_CFESTeamStats *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESTeamStats + 2);
    return este;
}

/* _ZN13CFESTeamStatsD2Ev @00243e24 */
uvria_CFESTeamStats *uvria_CFESTeamStats_destroi(uvria_CFESTeamStats *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN13CFESTeamStatsD0Ev @00243e28 */
void uvria_CFESTeamStats_destroi_e_apaga(uvria_CFESTeamStats *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN13CFESTeamStats12InitHelpTextEv @002441d4 */
void uvria_CFESTeamStats_InitHelpText(uvria_CFESTeamStats *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
}

/* _ZN13CFESTeamStats4ExitEv @002441fc
*/
void uvria_CFESTeamStats_Exit(uvria_CFESTeamStats *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->menu) {
        este->menu->vt->destroi_e_apaga(este->menu);
        este->menu = NULL;
    }
    if (este->campo) {
        este->campo->vt->destroi_e_apaga(este->campo);
        este->campo = NULL;
    }
}

/* _ZN13CFESTeamStats6RenderEv @00244308
*/
void uvria_CFESTeamStats_Render(uvria_CFESTeamStats *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    este->menu->vt->Render(este->menu);
}

/* _ZN13CFESTeamStats12IsFullscreenEv @00244348 */
bool uvria_CFESTeamStats_IsFullscreen(uvria_CFESTeamStats *este)
{
    (void)este;
    return true;
}
