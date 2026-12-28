/* Estatísticas gerais, carreira, títulos e finanças do usuário. */
#include "uvria_CFESUserStats.h"

UVRIA_JOGO(_ZTV13CFESUserStats) extern const void *const uvria_vt_CFESUserStats[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t colunas, int32_t linha, float peso);
typedef struct {
    uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)];
    int32_t estado;
} uvria_CContext_CFESUserStats;
UVRIA_LAYOUT32(uvria_CContext_CFESUserStats, estado, 0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_CFESUserStats *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN13CFESUserStats13InitPanelMenuEv) extern void uvria_CFESUserStats_InitPanelMenu(uvria_CFESUserStats *este);
UVRIA_JOGO(_ZN13CFESUserStats29SetupAndFillOverallStatsTableEv) extern void uvria_CFESUserStats_SetupAndFillOverallStatsTable(uvria_CFESUserStats *este);
UVRIA_JOGO(_ZN13CFESUserStats33SetupAndFillManagerModeStatsTableEv) extern void uvria_CFESUserStats_SetupAndFillManagerModeStatsTable(uvria_CFESUserStats *este);
UVRIA_JOGO(_ZN13CFESUserStats42SetupAndFillManagerModeTournWinsStatsTableEv) extern void uvria_CFESUserStats_SetupAndFillManagerModeTournWinsStatsTable(uvria_CFESUserStats *este);
UVRIA_JOGO(_ZN13CFESUserStats40SetupAndFillManagerModeFinanceStatsTableEv) extern void uvria_CFESUserStats_SetupAndFillManagerModeFinanceStatsTable(uvria_CFESUserStats *este);
UVRIA_JOGO(_ZN13CFESUserStats9SetOptionEv) extern void uvria_CFESUserStats_SetOption(uvria_CFESUserStats *este);
UVRIA_JOGO(_ZN13CFESUserStats4ExitEv) extern void uvria_CFESUserStats_Exit(uvria_CFESUserStats *este);

static void finaliza(uvria_CFESUserStats *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESUserStats + 2);
    uvria_CFESUserStats_Exit(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN13CFESUserStatsC1Ev @00246338 */
uvria_CFESUserStats *uvria_CFESUserStats_cria(uvria_CFESUserStats *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESUserStats + 2);
    este->menu = NULL;
    este->geral = NULL;
    este->carreira = NULL;
    este->titulos = NULL;
    este->financas = NULL;
    return este;
}

/* _ZN13CFESUserStatsD2Ev @00246378 */
uvria_CFESUserStats *uvria_CFESUserStats_destroi(uvria_CFESUserStats *este)
{
    finaliza(este);
    return este;
}

/* _ZN13CFESUserStatsD0Ev @002463b4 */
void uvria_CFESUserStats_destroi_e_apaga(uvria_CFESUserStats *este)
{
    finaliza(este);
    uvria_apaga(este);
}

/* _ZN13CFESUserStats12InitHelpTextEv @002463f8 */
void uvria_CFESUserStats_InitHelpText(uvria_CFESUserStats *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
}

/* _ZN13CFESUserStats4InitEPvS0_ @002479bc
*/
void uvria_CFESUserStats_Init(uvria_CFESUserStats *este, void *dados, void *extra)
{
    (void)dados;
    (void)extra;
    if (uvria_CContext_ms_pThis->estado == 2) return;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x15a, -1);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 1, 4, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 14, 1, 1.0f);
    uvria_CFESUserStats_InitPanelMenu(este);
    uvria_CFESUserStats_SetupAndFillOverallStatsTable(este);
    uvria_CFESUserStats_SetupAndFillManagerModeStatsTable(este);
    uvria_CFESUserStats_SetupAndFillManagerModeTournWinsStatsTable(este);
    uvria_CFESUserStats_SetupAndFillManagerModeFinanceStatsTable(este);
    este->opcao = 0;
    uvria_CFESUserStats_SetOption(este);
}

/* _ZN13CFESUserStats6RenderEv @00247e34
*/
void uvria_CFESUserStats_Render(uvria_CFESUserStats *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    este->menu->vt->Render(este->menu);
}

/* _ZN13CFESUserStats12IsFullscreenEv @00248408 */
bool uvria_CFESUserStats_IsFullscreen(uvria_CFESUserStats *este)
{
    (void)este;
    return true;
}
