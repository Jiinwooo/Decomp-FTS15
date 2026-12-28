/* Menu de configurações do jogo. */
#include "uvria_CFESSettings.h"

UVRIA_JOGO(_ZTV12CFESSettings) extern const void *const uvria_vt_CFESSettings[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);

/* _ZN12CFESSettingsC1Ev @00240c6c */
uvria_CFESSettings *uvria_CFESSettings_cria(uvria_CFESSettings *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSettings + 2);
    return este;
}

/* _ZN12CFESSettingsD1Ev @00240c98 */
uvria_CFESSettings *uvria_CFESSettings_destroi(uvria_CFESSettings *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN12CFESSettingsD0Ev @00240c9c */
void uvria_CFESSettings_destroi_e_apaga(uvria_CFESSettings *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN12CFESSettings12InitHelpTextEv @00240f38 */
void uvria_CFESSettings_InitHelpText(uvria_CFESSettings *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
}

/* _ZN12CFESSettings4ExitEv @00240f60
*/
void uvria_CFESSettings_Exit(uvria_CFESSettings *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->menu) {
        este->menu->vt->destroi_e_apaga(este->menu);
        este->menu = NULL;
    }
}

/* _ZN12CFESSettings6RenderEv @00241080
*/
void uvria_CFESSettings_Render(uvria_CFESSettings *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    este->menu->vt->Render(este->menu);
}

/* _ZN12CFESSettings12IsFullscreenEv @002410c0 */
bool uvria_CFESSettings_IsFullscreen(uvria_CFESSettings *este)
{
    (void)este;
    return true;
}
