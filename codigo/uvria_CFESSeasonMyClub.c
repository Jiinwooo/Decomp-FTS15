/* Tela do clube e acesso às estatísticas do campeonato. */
#include "uvria_CFESSeasonMyClub.h"

UVRIA_JOGO(_ZTV16CFESSeasonMyClub) extern const void *const uvria_vt_CFESSeasonMyClub[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela, bool animar, void *dados, void *extra);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason14GetCurCompMaskEv) extern uint32_t uvria_CSeason_GetCurCompMask(void);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t tipo);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_ZN7CSeason20SetDisplayTournIndexE16ETournamentIndex) extern void uvria_CSeason_SetDisplayTournIndex(int32_t indice);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(void *torneio);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t sombra);

/* _ZN16CFESSeasonMyClubC2Ev @00252874 */
uvria_CFESSeasonMyClub *uvria_CFESSeasonMyClub_cria(uvria_CFESSeasonMyClub *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonMyClub + 2);
    este->itens = NULL;
    este->menu = NULL;
    return este;
}

/* _ZN16CFESSeasonMyClubD1Ev @002528ac */
uvria_CFESSeasonMyClub *uvria_CFESSeasonMyClub_destroi(uvria_CFESSeasonMyClub *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN16CFESSeasonMyClubD0Ev @002528b0 */
void uvria_CFESSeasonMyClub_destroi_e_apaga(uvria_CFESSeasonMyClub *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN16CFESSeasonMyClub12InitHelpTextEv @002528c0 */
void uvria_CFESSeasonMyClub_InitHelpText(uvria_CFESSeasonMyClub *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 13, uvria_FTSstring(0x893), -1);
}

/* _ZN16CFESSeasonMyClub12StatsPressedEv @002534bc */
void uvria_CFESSeasonMyClub_StatsPressed(void)
{
    if (uvria_CSeason_GetIsManagerMode()) {
        uvria_FE_ForwardToScreen(54, true, NULL, NULL);
    } else {
        int32_t indice = uvria_MCU_GetTournamentIndex(uvria_CSeason_GetCurCompMask());
        uvria_CSeason_SetDisplayTournIndex(indice);
        uvria_CTournament_HasStarted(uvria_CSeason_GetSpecificTournament(indice));
        uvria_FE_ForwardToScreen(48, true, NULL, NULL);
    }
}

/* _ZN16CFESSeasonMyClub6RenderEv @00253630
*/
void uvria_CFESSeasonMyClub_Render(uvria_CFESSeasonMyClub *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    uvria_XGSColour_AddPercentileAlpha(UINT32_MAX, uvria_CFEComponent_s_fAlpha_General);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(1);
    uint32_t cor = uvria_XGSColour_AddPercentileAlpha(UINT32_MAX, uvria_CFEComponent_s_fAlpha_General);
    uvria_XGSFont_SetColour(cor, 0);
    if (este->menu) este->menu->vt->Render(este->menu);
}

/* _ZN16CFESSeasonMyClub12IsFullscreenEv @002537f8 */
bool uvria_CFESSeasonMyClub_IsFullscreen(uvria_CFESSeasonMyClub *este)
{
    (void)este;
    return true;
}
