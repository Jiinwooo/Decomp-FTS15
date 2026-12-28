/* Leitura do resumo das oito temporadas salvas. */
#include "uvria_CFESSeasonManager.h"

UVRIA_JOGO(_ZTV17CFESSeasonManager) extern const void *const uvria_vt_CFESSeasonManager[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason16LoadFileInfoOnlyE9ESaveSlot) extern bool uvria_CSeason_LoadFileInfoOnly(int32_t vaga);
UVRIA_JOGO(_ZN7CSeason17GetCycleYearIndexEv) extern int32_t uvria_CSeason_GetCycleYearIndex(void);
UVRIA_JOGO(_ZN7CSeason25GetTeamManTournamentIndexEv) extern int32_t uvria_CSeason_GetTeamManTournamentIndex(void);

/* _ZN17CFESSeasonManagerC1Ev @00251984 */
uvria_CFESSeasonManager *uvria_CFESSeasonManager_cria(uvria_CFESSeasonManager *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonManager + 2);
    return este;
}

/* _ZN17CFESSeasonManagerD1Ev @002519b0 */
uvria_CFESSeasonManager *uvria_CFESSeasonManager_destroi(uvria_CFESSeasonManager *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN17CFESSeasonManagerD0Ev @002519b4 */
void uvria_CFESSeasonManager_destroi_e_apaga(uvria_CFESSeasonManager *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN17CFESSeasonManager13GetSeasonInfoEv @00251a80 */
void uvria_CFESSeasonManager_GetSeasonInfo(uvria_CFESSeasonManager *este)
{
    este->total = 0;
    este->primeira_livre = -1;
    for (int32_t vaga = 2; vaga < 10; ++vaga) {
        if (uvria_CSeason_LoadFileInfoOnly(vaga)) {
            uvria_ResumoTemporada *info = &este->salvas[este->total];
            info->vaga = vaga;
            info->time = uvria_CSeason_GetUserTeamID();
            info->temporada = uvria_CSeason_GetSeasonID();
            info->ano = uvria_CSeason_GetCycleYearIndex();
            info->torneio = uvria_CSeason_GetTeamManTournamentIndex();
            ++este->total;
        } else if (este->primeira_livre == -1) {
            este->primeira_livre = vaga;
        }
    }
}

/* _ZN17CFESSeasonManager12InitHelpTextEv @00252030 */
void uvria_CFESSeasonManager_InitHelpText(uvria_CFESSeasonManager *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
}

/* _ZN17CFESSeasonManager6RenderEv @00252310
*/
void uvria_CFESSeasonManager_Render(uvria_CFESSeasonManager *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (este->menu) este->menu->vt->Render(este->menu);
}

/* _ZN17CFESSeasonManager12IsFullscreenEv @0025250c */
bool uvria_CFESSeasonManager_IsFullscreen(uvria_CFESSeasonManager *este)
{
    (void)este;
    return true;
}
