/* Entrada do nome do técnico na temporada. */
#include "uvria_CFESSeasonManagerName.h"

UVRIA_JOGO(_ZTV21CFESSeasonManagerName) extern const void *const uvria_vt_CFESSeasonManagerName[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN11CFEKeyboard18CheckMinimumLengthEv) extern bool uvria_CFEKeyboard_CheckMinimumLength(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard9GetStringEv) extern uvria_letra *uvria_CFEKeyboard_GetString(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN7CSeason14SetManagerNameEPKw) extern void uvria_CSeason_SetManagerName(const uvria_letra *nome);
UVRIA_JOGO(_ZN11CFEKeyboard13HideTextFieldEv) extern void uvria_CFEKeyboard_HideTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard13ShowTextFieldEv) extern void uvria_CFEKeyboard_ShowTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);

static void encerra(uvria_CFESSeasonManagerName *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->teclado) {
        este->teclado->peca.vt->destroi_e_apaga(&este->teclado->peca);
        este->teclado = NULL;
    }
}

static void finaliza(uvria_CFESSeasonManagerName *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonManagerName + 2);
    encerra(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN21CFESSeasonManagerNameC1Ev @00252514 */
uvria_CFESSeasonManagerName *uvria_CFESSeasonManagerName_cria(uvria_CFESSeasonManagerName *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonManagerName + 2);
    return este;
}

/* _ZN21CFESSeasonManagerNameD1Ev @00252540
*/
uvria_CFESSeasonManagerName *uvria_CFESSeasonManagerName_destroi(uvria_CFESSeasonManagerName *este)
{
    finaliza(este);
    return este;
}

/* _ZN21CFESSeasonManagerNameD0Ev @0025259c
*/
void uvria_CFESSeasonManagerName_destroi_e_apaga(uvria_CFESSeasonManagerName *este)
{
    finaliza(este);
    uvria_apaga(este);
}

/* _ZN21CFESSeasonManagerName12InitHelpTextEv @00252600 */
void uvria_CFESSeasonManagerName_InitHelpText(uvria_CFESSeasonManagerName *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(55), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
}

/* _ZN21CFESSeasonManagerName4ExitEv @0025277c
*/
void uvria_CFESSeasonManagerName_Exit(uvria_CFESSeasonManagerName *este)
{
    encerra(este);
}

/* _ZN21CFESSeasonManagerName7ProcessEv @002527ac
*/
void uvria_CFESSeasonManagerName_Process(uvria_CFESSeasonManagerName *este)
{
    este->teclado->peca.vt->Process(&este->teclado->peca);
    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case -1:
        uvria_CFEKeyboard_ShowTextField(este->teclado);
        break;
    case 0:
        if (uvria_CFEKeyboard_CheckMinimumLength(este->teclado)) {
            uvria_CSeason_SetManagerName(uvria_CFEKeyboard_GetString(este->teclado));
            uvria_CFEKeyboard_HideTextField(este->teclado);
            uvria_FE_FlowForward();
        }
        break;
    case 1:
        uvria_FE_FlowBack();
        break;
    case 11:
        uvria_CFEKeyboard_HideTextField(este->teclado);
        break;
    }
}

/* _ZN21CFESSeasonManagerName6RenderEv @00252844 */
void uvria_CFESSeasonManagerName_Render(uvria_CFESSeasonManagerName *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
}

/* _ZN21CFESSeasonManagerName12IsFullscreenEv @0025286c */
bool uvria_CFESSeasonManagerName_IsFullscreen(uvria_CFESSeasonManagerName *este)
{
    (void)este;
    return true;
}
