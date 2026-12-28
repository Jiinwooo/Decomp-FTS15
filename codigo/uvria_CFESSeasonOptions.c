/* Opções e páginas de estatísticas da temporada. */
#include "uvria_CFESSeasonOptions.h"
#include "uvria_CFEPanelMenu.h"
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZTV17CFESSeasonOptions) extern const void *const uvria_vt_CFESSeasonOptions[];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN7CSeason6IsOverEv) extern bool uvria_CSeason_IsOver(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason11GetSaveSlotEv) extern int32_t uvria_CSeason_GetSaveSlot(void);
UVRIA_JOGO(_ZN7CSeason6DeleteE9ESaveSlotb) extern void uvria_CSeason_Delete(int32_t slot,bool definitivo);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int32_t total,int32_t *telas);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
/* _ZN17CFESSeasonOptionsC1Ev @0025428c */
uvria_CFESSeasonOptions *uvria_CFESSeasonOptions_cria(uvria_CFESSeasonOptions *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonOptions+2);
    este->calendario=NULL; este->resultados=NULL; este->classificacao=NULL;
    este->estatisticas_time=NULL; este->estatisticas_torneio=NULL; return este;
}
/* _ZN17CFESSeasonOptionsD2Ev @002542cc */
uvria_CFESSeasonOptions *uvria_CFESSeasonOptions_destroi(uvria_CFESSeasonOptions *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); return este;
}
/* _ZN17CFESSeasonOptionsD0Ev @002542d0 */
void uvria_CFESSeasonOptions_destroi_e_apaga(uvria_CFESSeasonOptions *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); uvria_apaga(este);
}
/* _ZN17CFESSeasonOptions12InitHelpTextEv @002542e0
*/
void uvria_CFESSeasonOptions_InitHelpText(uvria_CFESSeasonOptions *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
    if (!uvria_CSeason_IsOver() && (uvria_FE_eMode==4 || !uvria_CSeason_GetIsManagerMode()))
        uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,5,NULL,-1);
}
/* _ZN17CFESSeasonOptions19DeleteTournCallbackEiPv @002559f4
*/
bool uvria_CFESSeasonOptions_DeleteTournCallback(int32_t opcao,void *dados)
{
    (void)dados;
    if (!opcao) {
        int32_t slot=uvria_FE_eMode==4?10:uvria_CSeason_GetSaveSlot();
        uvria_CSeason_Delete(slot,true); uvria_FE_DeleteScreenStack(0,NULL);
        uvria_FE_ForwardToScreen(1,true,NULL,NULL);
    }
    return false;
}
/* _ZN17CFESSeasonOptions12IsFullscreenEv @00255b34 */
bool uvria_CFESSeasonOptions_IsFullscreen(const uvria_CFESSeasonOptions *este)
{
    (void)este; return true;
}
UVRIA_JOGO(_ZN17CFESSeasonOptions7m_pMenuE) extern uvria_CFEPanelMenu *uvria_CFESSeasonOptions_menu;
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
static void uvria_fecha_pagina_temporada(uvria_CFEComponent **campo)
{
    uvria_CFEComponent *peca=*campo;
    if (peca) { peca->vt->destroi_e_apaga(peca); *campo=NULL; }
}
/* _ZN17CFESSeasonOptions4ExitEv @00254dd8
*/
void uvria_CFESSeasonOptions_Exit(uvria_CFESSeasonOptions *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESSeasonOptions_menu) {
        uvria_CFEComponent *peca=&uvria_CFESSeasonOptions_menu->peca;
        peca->vt->destroi_e_apaga(peca); uvria_CFESSeasonOptions_menu=NULL;
    }
    uvria_fecha_pagina_temporada(&este->calendario);
    uvria_fecha_pagina_temporada(&este->resultados);
    uvria_fecha_pagina_temporada(&este->classificacao);
    uvria_fecha_pagina_temporada(&este->estatisticas_time);
    uvria_fecha_pagina_temporada(&este->estatisticas_torneio);
}
static void uvria_desenha_pagina_temporada(uvria_CFEComponent *peca)
{
    if (peca) peca->vt->Render(peca);
}
/* _ZN17CFESSeasonOptions6RenderEv @00255a60
*/
void uvria_CFESSeasonOptions_Render(uvria_CFESSeasonOptions *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    uvria_CFEComponent *menu=&uvria_CFESSeasonOptions_menu->peca; menu->vt->Render(menu);
    uvria_desenha_pagina_temporada(este->estatisticas_torneio);
    uvria_desenha_pagina_temporada(este->calendario);
    uvria_desenha_pagina_temporada(este->estatisticas_time);
    uvria_desenha_pagina_temporada(este->resultados);
    uvria_desenha_pagina_temporada(este->classificacao);
}
