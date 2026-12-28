/* Objetivos mensais e da temporada. */
#include "uvria_CFESSeasonObjectives.h"

UVRIA_JOGO(_ZTV20CFESSeasonObjectives) extern const void *const uvria_vt_CFESSeasonObjectives[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
typedef struct {
    uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)];
    int32_t estado;
} uvria_CContext_CFESSeasonObjectives;
UVRIA_LAYOUT32(uvria_CContext_CFESSeasonObjectives, estado, 0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_CFESSeasonObjectives *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN20CFESSeasonObjectives15ms_bForwardOnlyE) extern bool uvria_CFESSeasonObjectives_ms_bForwardOnly;
UVRIA_JOGO(_ZN20CFESSeasonObjectives15ms_bSetupTablesE) extern bool uvria_CFESSeasonObjectives_ms_bSetupTables;
UVRIA_JOGO(_ZN20CFESSeasonObjectives11SetupTablesEv) extern void uvria_CFESSeasonObjectives_SetupTables(uvria_CFESSeasonObjectives *este);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern void *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo17GetInvestedInClubEv) extern bool uvria_CSeasonMonthlyInfo_GetInvestedInClub(void *mes);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool limpar, bool som);

/* _ZN20CFESSeasonObjectivesC1Ev @00253800 */
uvria_CFESSeasonObjectives *uvria_CFESSeasonObjectives_cria(uvria_CFESSeasonObjectives *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonObjectives + 2);
    return este;
}

/* _ZN20CFESSeasonObjectivesD1Ev @0025382c */
uvria_CFESSeasonObjectives *uvria_CFESSeasonObjectives_destroi(uvria_CFESSeasonObjectives *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN20CFESSeasonObjectivesD0Ev @00253830 */
void uvria_CFESSeasonObjectives_destroi_e_apaga(uvria_CFESSeasonObjectives *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN20CFESSeasonObjectives4ExitEv @00253840
*/
void uvria_CFESSeasonObjectives_Exit(uvria_CFESSeasonObjectives *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->temporada) {
        este->temporada->vt->destroi_e_apaga(este->temporada);
        este->temporada = NULL;
    }
    if (este->mes) {
        este->mes->vt->destroi_e_apaga(este->mes);
        este->mes = NULL;
    }
}

/* _ZN20CFESSeasonObjectives4InitEPvS0_ @00253890
*/
void uvria_CFESSeasonObjectives_Init(uvria_CFESSeasonObjectives *este, void *dados, void *extra)
{
    (void)dados;
    (void)extra;
    uvria_CFESSeasonObjectives_ms_bSetupTables = false;
    este->investiu = uvria_CSeasonMonthlyInfo_GetInvestedInClub(uvria_CSeason_GetMonthlyInfo());
    if (uvria_CContext_ms_pThis->estado == 2) return;
    este->temporada = NULL;
    este->mes = NULL;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x9b0, -1);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
    uvria_CFESSeasonObjectives_SetupTables(este);
}

/* _ZN20CFESSeasonObjectives12InitHelpTextEv @002540bc */
void uvria_CFESSeasonObjectives_InitHelpText(uvria_CFESSeasonObjectives *este)
{
    bool avancar = uvria_CFESSeasonObjectives_ms_bForwardOnly;
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, avancar ? 0 : 1,
                                        uvria_FTSstring(avancar ? 54 : 52), -1);
}

/* _ZN20CFESSeasonObjectives7ProcessEv @00254120
*/
void uvria_CFESSeasonObjectives_Process(uvria_CFESSeasonObjectives *este)
{
    if (uvria_CFESSeasonObjectives_ms_bSetupTables) {
        uvria_CFESSeasonObjectives_SetupTables(este);
        uvria_CFESSeasonObjectives_ms_bSetupTables = false;
    }
    uvria_CFEPanelScreen_Process(&este->tela);
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 1) uvria_FE_BackToScreen(true, false, true);
    else if (botao == 0) uvria_FE_FlowForward();
    if (!este->investiu && uvria_CSeasonMonthlyInfo_GetInvestedInClub(uvria_CSeason_GetMonthlyInfo())) {
        uvria_CFESSeasonObjectives_SetupTables(este);
        este->investiu = true;
    }
}

/* _ZN20CFESSeasonObjectives6RenderEv @002541d4 */
void uvria_CFESSeasonObjectives_Render(uvria_CFESSeasonObjectives *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
}

/* _ZN20CFESSeasonObjectives12IsFullscreenEv @00254284 */
bool uvria_CFESSeasonObjectives_IsFullscreen(uvria_CFESSeasonObjectives *este)
{
    (void)este;
    return true;
}
