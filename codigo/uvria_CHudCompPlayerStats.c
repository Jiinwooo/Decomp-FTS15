/* Estatísticas do jogador exibidas durante as cenas da partida. */
#include "uvria_CHudCompPlayerStats.h"

typedef struct { uint8_t desconhecido_0[0x74]; } uvria_TPlayerInfo_stats;
typedef struct { uint8_t desconhecido_0[0x2b4]; } uvria_Estatisticas;
typedef struct {
    uvria_Estatisticas dados;
    uint8_t desconhecido_2b4;
    uint8_t desconhecido_2b5[3];
    int32_t jogador, time;
} uvria_Estatisticas_hud;
UVRIA_LAYOUT32(uvria_Estatisticas_hud, desconhecido_2b4, 0x2b4);
UVRIA_LAYOUT32(uvria_Estatisticas_hud, jogador, 0x2b8);
UVRIA_LAYOUT32(uvria_Estatisticas_hud, time, 0x2bc);
UVRIA_TAMANHO32(uvria_Estatisticas_hud, 0x2c0);

typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    struct {
        uint8_t inicio_do_item[0x18];
        uint8_t desconhecido_0[0x10d4];
        uvria_TPlayerInfo_stats *jogadores;
        uint8_t desconhecido_10d8[0x8 + UVRIA_PONTEIROS(2)];
    } times[2];
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    bool lados_invertidos;
} uvria_TGame_stats;
UVRIA_LAYOUT32(uvria_TGame_stats, times[0].jogadores, 0x392c);
UVRIA_LAYOUT32(uvria_TGame_stats, times[1].jogadores, 0x4a24);
UVRIA_LAYOUT32(uvria_TGame_stats, lados_invertidos, 0x8aab);

typedef struct {
    uint8_t desconhecido_0[0x10c8 + UVRIA_PONTEIROS(4)];
    int32_t uniformes[2];
} uvria_CMatchSetup_stats;
UVRIA_LAYOUT32(uvria_CMatchSetup_stats, uniformes, 0x10c8);

UVRIA_JOGO(tGame) extern uvria_TGame_stats uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_CMatchSetup_stats uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(STAT_tPlayerHUDStats) extern uvria_Estatisticas_hud uvria_STAT_tPlayerHUDStats;
UVRIA_JOGO(_Z25STAT_GetPlayerStatPointeriP11TPlayerInfo) extern const uvria_Estatisticas *uvria_STAT_GetPlayerStatPointer(int32_t time, uvria_TPlayerInfo_stats *jogador);
UVRIA_JOGO(_ZTV19CHudCompPlayerStats) extern const void *const uvria_vt_CHudCompPlayerStats[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN12CGraphicsHUD8IsActiveE12EGameHudComp) extern bool uvria_CGraphicsHUD_IsActive(int32_t componente);
UVRIA_JOGO(_ZN13CHudComponent21UpdateTransitionStateEv) extern void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponent23GetBestTextTeamColourBWEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColourBW(int32_t time, int32_t uniforme);

/* _ZN19CHudCompPlayerStatsC1Ev @002833b0 */
uvria_CHudCompPlayerStats *uvria_CHudCompPlayerStats_cria(uvria_CHudCompPlayerStats *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompPlayerStats + 2);
    return este;
}

/* _ZN19CHudCompPlayerStatsD1Ev @002833dc */
uvria_CHudCompPlayerStats *uvria_CHudCompPlayerStats_destroi(uvria_CHudCompPlayerStats *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN19CHudCompPlayerStatsD0Ev @002833e0 */
void uvria_CHudCompPlayerStats_destroi_e_apaga(uvria_CHudCompPlayerStats *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN19CHudCompPlayerStats4InitEi @002833f0 */
void uvria_CHudCompPlayerStats_Init(uvria_CHudCompPlayerStats *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN19CHudCompPlayerStats7ProcessEi @002833f4
*/
void uvria_CHudCompPlayerStats_Process(uvria_CHudCompPlayerStats *este, int32_t jogador)
{
    (void)jogador;
    if (uvria_MR_bReplayViewer || uvria_CReplay_Playing() || !uvria_NIS_Active(true) || uvria_CGraphicsHUD_IsActive(13))
        este->peca.vt->SetState(&este->peca, UVRIA_HUD_ESCONDIDO, -1);
    else
        uvria_CHudComponent_UpdateTransitionState(&este->peca);
}

/* _ZN19CHudCompPlayerStats16SetupPlayerStatsEii @00283e28
*/
void uvria_CHudCompPlayerStats_SetupPlayerStats(uvria_CHudCompPlayerStats *este, int32_t time, int32_t jogador)
{
    uvria_STAT_tPlayerHUDStats.jogador = jogador;
    uvria_STAT_tPlayerHUDStats.time = time;
    uvria_TPlayerInfo_stats *elenco = uvria_tGame.times[time].jogadores;
    const uvria_Estatisticas *dados = uvria_STAT_GetPlayerStatPointer(time, &elenco[jogador]);
    if (!dados) return;
    memcpy(&uvria_STAT_tPlayerHUDStats.dados, dados, sizeof *dados);
    uvria_STAT_tPlayerHUDStats.desconhecido_2b4 = 0;
    este->peca.vt->SetState(&este->peca, UVRIA_HUD_ENTRANDO, 80);
}

/* _ZN19CHudCompPlayerStats10SetColoursEv @00283ff0 */
void uvria_CHudCompPlayerStats_SetColours(uvria_CHudCompPlayerStats *este)
{
    este->cores[0] = uvria_CHudComponent_GetBestTextTeamColourBW(
        uvria_tGame.lados_invertidos, uvria_CMatchSetup_ms_tInfo.uniformes[0] != 0);
    este->cores[1] = uvria_CHudComponent_GetBestTextTeamColourBW(
        !uvria_tGame.lados_invertidos, uvria_CMatchSetup_ms_tInfo.uniformes[1] != 0);
}
