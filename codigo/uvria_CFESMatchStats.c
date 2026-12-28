/* Estatísticas, resultados de torneio e revanche. */
#include "uvria_CFESMatchStats.h"

UVRIA_JOGO(_ZTV14CFESMatchStats) extern const void *const uvria_vt_CFESMatchStats[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
typedef struct uvria_Seletor_stats {
    const uvria_CFEComponent_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    bool visivel;
} uvria_Seletor_stats;
UVRIA_LAYOUT32(uvria_Seletor_stats, visivel, 0x1c);
typedef struct { int32_t tipo; uint8_t desconhecido_4[12]; } uvria_Turno_stats;
typedef struct { uint8_t desconhecido_0[0x8abf + UVRIA_PONTEIROS(93)]; bool pausa; } uvria_TGame_partida;
UVRIA_LAYOUT32(uvria_TGame_partida, pausa, 0x8abf);
typedef struct { uint8_t desconhecido_0[12]; int32_t modo; } uvria_CMatchSetup_partida;
UVRIA_LAYOUT32(uvria_CMatchSetup_partida, modo, 12);

UVRIA_JOGO(tGame) extern uvria_TGame_partida uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_CMatchSetup_partida uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentEi) extern void *uvria_CSeason_GetSpecificTournament_turno(int32_t id);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *torneio);
UVRIA_JOGO(_ZN7CSeason16GetTurnMatchInfoER17TScheduleTurnInfoi) extern void uvria_CSeason_GetTurnMatchInfo(uvria_Turno_stats *turno, int32_t id);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t tipo);
UVRIA_JOGO(_ZN14CFESMatchStats14ms_iRematchSelE) extern int32_t uvria_CFESMatchStats_ms_iRematchSel;
UVRIA_JOGO(_ZN14CFESMatchStats11ms_bRematchE) extern bool uvria_CFESMatchStats_ms_bRematch;
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(_ZN14CFESMatchStats11RenderLogosEv) extern void uvria_CFESMatchStats_RenderLogos(uvria_CFESMatchStats *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager6RenderEv) extern void uvria_CFEHelpTextManager_Render(uvria_CFEHelpTextManager *este);

/* _ZN14CFESMatchStatsC2Ev @0022d7cc */
uvria_CFESMatchStats *uvria_CFESMatchStats_cria(uvria_CFESMatchStats *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESMatchStats + 2);
    este->menu = NULL;
    este->seletor_grupo = NULL;
    for (int i = 0; i < 12; ++i) {
        este->resultados[i] = NULL;
        este->classificacao[i] = NULL;
        este->rodadas[i] = NULL;
    }
    return este;
}

/* _ZN14CFESMatchStats12SetResultsIDEv @0022dc60
*/
void uvria_CFESMatchStats_SetResultsID(uvria_CFESMatchStats *este)
{
    if (!uvria_CMatchSetup_IsAnyTournMode()) {
        este->resultado = 0;
        return;
    }
    void *torneio = uvria_CSeason_GetSpecificTournament_turno(este->torneio);
    int32_t id = uvria_CTournament_GetID(torneio);
    uvria_Turno_stats turno;
    uvria_CSeason_GetTurnMatchInfo(&turno, este->torneio);
    switch (uvria_MCU_GetTournamentIndex(turno.tipo)) {
    case -1: case 10: este->resultado = 1; break;
    case 0: este->resultado = id == 24 ? 5 : 2; break;
    case 1: case 2: case 13: este->resultado = 3; break;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12:
        este->resultado = 4;
        break;
    }
}

/* _ZN14CFESMatchStats12InitHelpTextEv @002309dc
*/
void uvria_CFESMatchStats_InitHelpText(uvria_CFESMatchStats *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    if (uvria_tGame.pausa) {
        uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(52), -1);
    } else {
        uvria_CFEHelpTextManager_NewHelpText(ajuda, 0, uvria_FTSstring(54), -1);
        if (uvria_CMatchSetup_ms_tInfo.modo == 0)
            uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 10, uvria_FTSstring(23), -1);
    }
}

/* _ZN14CFESMatchStats9RematchCBEiPv @00231068 */
bool uvria_CFESMatchStats_RematchCB(int32_t resposta, void *dados)
{
    (void)resposta;
    (void)dados;
    uvria_CFESMatchStats_ms_iRematchSel = 0;
    uvria_SNDFE_PlaySFX(36, 1.0f);
    uvria_CFESMatchStats_ms_bRematch = true;
    return true;
}

/* _ZN14CFESMatchStats6RenderEv @00231a14
*/
void uvria_CFESMatchStats_Render(uvria_CFESMatchStats *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (este->menu) este->menu->vt->Render(este->menu);
    uvria_CFESMatchStats_RenderLogos(este);
    if (este->seletor_grupo && este->seletor_grupo->visivel)
        este->seletor_grupo->vt->Render((uvria_CFEComponent *)este->seletor_grupo);
    uvria_CFEHelpTextManager_Render(este->tela.tela.ajuda);
}

/* _ZN14CFESMatchStats12IsFullscreenEv @00231c10 */
bool uvria_CFESMatchStats_IsFullscreen(uvria_CFESMatchStats *este)
{
    (void)este;
    return true;
}
