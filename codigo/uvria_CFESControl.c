/* Tela de configuração dos controles da partida. */
#include "uvria_CFESControl.h"

UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float largura, float altura, uint32_t cor);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);

static void apaga_componente(uvria_CFEComponent **item)
{
    if (*item) {
        (*item)->vt->destroi_e_apaga(*item);
        *item = NULL;
    }
}

/* _ZN11CFESControl12InitHelpTextEv @00227f08 */
void uvria_CFESControl_InitHelpText(uvria_CFESControl *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 6, false);
}

/* _ZN11CFESControl4ExitEv @00227f58
*/
void uvria_CFESControl_Exit(uvria_CFESControl *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    apaga_componente(&este->menu);
    apaga_componente(&este->menu_painel);
    apaga_componente(&este->controles[1]);
    apaga_componente(&este->controles[0]);
}

/* _ZN11CFESControl6RenderEv @002285e0
*/
void uvria_CFESControl_Render(uvria_CFESControl *este)
{
    if (este->em_partida) {
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
        float x = uvria_CFEComponent_GetDrawX(&painel->peca);
        uvria_FTS2D_DrawRectCol(x, 0.0f, uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight, 0x801e1e1eu);
    }
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    este->menu_painel->vt->Render(este->menu_painel);
}

/* _ZN11CFESControlD0Ev @0022876c */
void uvria_CFESControl_destroi_e_apaga(uvria_CFESControl *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN11CFESControl12IsFullscreenEv @0022877c */
bool uvria_CFESControl_IsFullscreen(uvria_CFESControl *este)
{
    (void)este;
    return true;
}
