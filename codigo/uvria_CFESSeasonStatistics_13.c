/* Tela de estatísticas da temporada: montagem dos painéis e o que entra em cada quadro. */
#include "uvria_CFESSeasonStatistics.h"
#include "uvria_CFESSeasonSummary_3.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CStat_13.h"
typedef struct uvria_CTournament uvria_CTournament;
#include "uvria_TPlayerInfo.h"

enum { TEXTO = 256, LINHA = 512, NOME = 128 };
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t estado; } uvria_Contexto_estatisticas_13;
typedef struct { uint8_t fase, jogo, quantos, grupos; uint16_t *times; uint8_t *gols, *quantidades; } uvria_Rodada_estatisticas_13;     /* TTournamentRoundInfoBasic */
UVRIA_LAYOUT32(uvria_Rodada_estatisticas_13, times, 4);

UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(void *torneio);
UVRIA_JOGO(_ZN11CTournament8IsLeagueEv) extern bool uvria_CTournament_IsLeague(void *torneio);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(void *torneio);
UVRIA_JOGO(_ZN11CTournament20GetNumStartingGroupsEv) extern int32_t uvria_CTournament_GetNumStartingGroups(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(void *torneio);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t indice,bool curto);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN7CSeason6IsOverEv) extern bool uvria_CSeason_IsOver(void);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_ZN11CTournament12DidTeamEnterEi) extern bool uvria_CTournament_DidTeamEnter(uvria_CTournament *este,int32_t time);
UVRIA_JOGO(_ZN11CTournament12GetTeamStatsEi) extern uvria_Estatisticas_equipe_3 *uvria_CTournament_GetTeamStats(uvria_CTournament *este,int32_t time);
UVRIA_JOGO(_Z38MCU_InsertionSortTTournamentPlayerStatP21TTournamentPlayerStatiPFiS0_E) extern void uvria_MCU_InsertionSortTTournamentPlayerStat(uvria_Estatistica_jogador_3 *jogadores,int32_t total,int32_t (*valor)(uvria_Estatistica_jogador_3 *));
UVRIA_JOGO(_Z18MCU_GetPlayerGoalsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerGoals(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_Z20MCU_GetPlayerAssistsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerAssists(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_ZN11CTournament16GetHighStatsInfoEiP13THighStatInfoS1_S1_S1_) extern void uvria_CTournament_GetHighStatsInfo(void *este, int32_t total, uvria_Destaques_13 *gols, uvria_Destaques_13 *assistencias, uvria_Destaques_13 *amarelos, uvria_Destaques_13 *vermelhos);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_estatisticas_13 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN20CFESSeasonStatistics7m_pMenuE) extern uvria_CFEPanelMenu_13 *uvria_CFESSeasonStatistics_menu;
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPPKwiibi) extern uvria_CFEPanelMenu_13 *uvria_CFEPanelMenu_cria_textos(void *este, uvria_CFEPanel **paineis, uvria_letra **textos, int32_t total, int32_t tamanho, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN20CFESSeasonStatistics9InitStatsEv) extern void uvria_CFESSeasonStatistics_InitStats(uvria_CFESSeasonStatistics *este);
UVRIA_JOGO(_ZN20CFESSeasonStatistics14GetLeagueTableER5CStat16ETournamentIndexi) extern bool uvria_CFESSeasonStatistics_GetLeagueTable(const uvria_CFESSeasonStatistics *este, void *quadro, int32_t indice, int32_t opcao);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void *uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(void *caixa, void *item);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ehhb) extern void uvria_TTournamentRoundInfoBasic_cria(uvria_Rodada_estatisticas_13 *este, uint8_t times, uint8_t grupos, bool completa);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern void uvria_TTournamentRoundInfoBasic_destroi(uvria_Rodada_estatisticas_13 *este);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(void *este, uvria_Rodada_estatisticas_13 *rodada);
UVRIA_JOGO(_Z24MCU_GetPlayerAppearancesP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerAppearances(uvria_Estatistica_jogador_3 *jogador);

/* Tabela da liga; na copa, os times da rodada ou, no fim, o campeão. */
/* _ZN20CFESSeasonStatistics23GetTournTableOrFixturesE16ETournamentIndexP11CFEStatsBox @0025c3f4
 * GetLeagueTable recebe na original o que sobrou no r0 e no r3; ela não usa esses dois parâmetros. O primeiro CStat é criado e nunca usado.
*/
void uvria_CFESSeasonStatistics_GetTournTableOrFixtures(uvria_CFESSeasonStatistics *este, int32_t indice, void *caixa)
{
    uvria_CStat_13 sobra;
    uvria_CStat_cria_tipo(&sobra, UVRIA_STAT_TEXTOS);
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(indice);
    uvria_CTournament_GetLeagueTable(torneio);
    if (torneio && uvria_CTournament_IsLeague(torneio)) {
        uvria_CStat_13 liga;
        uvria_CStat_cria_tipo(&liga, UVRIA_STAT_LIGA);
        if (uvria_CFESSeasonStatistics_GetLeagueTable(este, &liga, indice, 0)) uvria_CFEStatsBox_AddStat(caixa, &liga);
        return;
    }
    uvria_Rodada_estatisticas_13 rodada;
    uint8_t times = (uint8_t)uvria_CTournament_GetNumStartingTeams(torneio);
    uvria_TTournamentRoundInfoBasic_cria(&rodada, times, (uint8_t)uvria_CTournament_GetNumStartingGroups(torneio), true);
    uvria_CTournament_GetCurRoundInfo(torneio, &rodada);
    if (uvria_CTournament_IsOver(torneio)) {
        uvria_CStat_13 campeao;
        uvria_letra nome[NOME];
        uvria_CStat_cria_tipo(&campeao, UVRIA_STAT_TEXTOS);
        uvria_xsnprintf(nome, NOME, u"%s", uvria_CDataBase_GetTeamName(rodada.times[0], 2, true, -1));
        uvria_xsnprintf(campeao.linhas[0], LINHA, u"%s", uvria_FTSstring(0x81d));
        uvria_xsprintf_c(campeao.linhas[1], "%s", nome);
        campeao.total = 2;
        uvria_CFEStatsBox_AddStat(caixa, &campeao);
    } else {
        uvria_CStat_rodada_13 jogos;
        uvria_CStat_cria_tipo(&jogos, UVRIA_STAT_RODADA);
        uvria_xstrlcpy(jogos.titulo, uvria_FTSstring(0xaf), TEXTO);
        jogos.time_usuario = uvria_CSeason_GetUserTeamID();
        jogos.total = rodada.quantos;
        for (int32_t i = 0; i < rodada.quantos; ++i) jogos.times[i] = rodada.times[i];
        uvria_CFEStatsBox_AddStat(caixa, &jogos);
    }
    uvria_TTournamentRoundInfoBasic_destroi(&rodada);
}

/* _ZN20CFESSeasonStatistics4InitEPvS0_ @0025b1f0

 * novo=uvria_PonteiroPainel_13|uvria_CFEPanelMenu_13!512 opcoes=! paineis=! */
void uvria_CFESSeasonStatistics_Init(uvria_CFESSeasonStatistics *este, void *dados, void *extra)
{
    (void)dados; (void)extra;
    static const struct { int32_t coluna, ordem; } lugares[2][5] = { { {0, 0}, {1, 0}, {2, 0}, {3, 0}, {3, 1} }, { {0, 0}, {2, 0}, {3, 0}, {0, 0}, {0, 0} } };
    static const int32_t torneios[5] = { -1, 0, 3, 1, 2 };
    if (uvria_CContext_ms_pThis->estado == 2) return;
    uvria_CFEPanelScreen *tela = &este->tela;
    bool curta = (uint32_t)(uvria_CSeason_GetSeasonID() - 7) < 2u;      /* temporada só de seleções: três quadros */
    if (curta) {
        uvria_CFEPanelScreen_AddPanel(tela, 3, 1, 1.0f);
        uvria_CFEPanelScreen_AddPanel(tela, 4, 1, 1.0f);
    } else {
        uvria_CFEPanelScreen_AddPanel(tela, 1, 1, 1.0f);
        uvria_CFEPanelScreen_AddPanel(tela, 2, 1, 1.0f);
        uvria_CFEPanelScreen_AddPanel(tela, 4, 1, 1.0f);
    }
    uvria_CFEPanelScreen_AddPanel(tela, 8, curta ? 1 : 2, 1.0f);
    uvria_CFEPanel *primeiro = uvria_CFEPanelScreen_GetPanel(tela, 0, 0);
    int32_t total = curta ? 3 : 5;
    este->total = total;
    este->textos = uvria_novo_vetor((uint32_t)total * sizeof *este->textos, 0, 0);
    memset(este->textos, 0, (uint32_t)total * sizeof *este->textos);
    for (int32_t i = 0; i < total; ++i) {
        uvria_letra *texto = uvria_novo_vetor(TEXTO * sizeof *texto, 0, 0);
        uvria_xsnprintf(texto, TEXTO, u"%s", i == 0 ? uvria_FTSstring(0x7e5) : uvria_FESU_GetTournamentName_indice(torneios[i], false));
        este->textos[i] = texto;
    }
    uvria_PonteiroPainel_13 *paineis = uvria_novo_vetor((uint32_t)total * sizeof *paineis, 0, 0);
    memset(paineis, 0, (uint32_t)total * sizeof *paineis);
    for (int32_t i = 0; i < total; ++i) paineis[i].painel = uvria_CFEPanelScreen_GetPanel(tela, lugares[curta][i].coluna, lugares[curta][i].ordem);
    uvria_CFEComponent_GetDrawRect(&primeiro->peca);
    uvria_CFEPanelMenu_13 *menu = uvria_novo(sizeof *menu, 0, 0);
    uvria_CFESSeasonStatistics_menu = uvria_CFEPanelMenu_cria_textos(menu, &paineis->painel, este->textos, este->total, 90, false, -1);
    if (uvria_CSeason_IsOver()) {
        uvria_CFESSeasonStatistics_menu->opcoes[0].desconhecido_8[1] = 1;
        uvria_CFESSeasonStatistics_menu->paineis[0]->desconhecido_155[0] = 1;
    }
    uvria_CFETitle_Setup_texto(tela->tela.titulo, uvria_FTSstring(0x15a), -1);
    uvria_CFESSeasonStatistics_InitStats(este);
}

/* "Nome - quantos" na linha pedida; falso quando a ficha não é achada. */
static bool poe_jogador(uvria_CStat_13 *s, int32_t linha, int32_t jogador, int32_t quantos)
{
    uvria_TPlayerInfo ficha;
    uvria_letra nome[TEXTO];
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, jogador, -2, true, NULL, -1)) return false;
    uvria_xsnprintf(s->linhas[linha], LINHA, u"%s - %i", uvria_FESU_GetPlayerName(nome, &ficha, 256.0f), quantos);
    return true;
}
static void abre(uvria_CStat_13 *s, int32_t titulo)
{
    uvria_CStat_cria_tipo(s, UVRIA_STAT_TEXTOS);
    memset(s, 0, offsetof(uvria_CStat_13, altura));
    if (titulo) uvria_xsprintf_c(s->linhas[0], "%s", uvria_FTSstring(titulo));
}
static void poe_destaques(uvria_CStat_13 *s, int32_t titulo, const uvria_Destaque_temporada_3 *d)
{
    s->total = 1;
    uvria_xsprintf_c(s->linhas[0], "%s", uvria_FTSstring(titulo));
    for (int32_t i = 0; i < 3; ++i)
        if (d[i].valor > 0 && poe_jogador(s, s->total, d[i].jogador, d[i].valor)) ++s->total;
}

/* Artilheiros e garçons: os três do nosso time ou, em torneio que não disputamos, os três do torneio.
 * As assistências só aparecem com o torneio em andamento. */
/* _ZN20CFESSeasonStatistics13GetTournStatsE16ETournamentIndexP11CFEStatsBox @0025bb58

 * gols.itens.valor=0,1,2 assistencias.itens.valor=0,1,2 ret(uvria_CDataBase_GetPlayerInfo)=0,1,1 uvria_CDataBase_GetPlayerInfo.sai.nomes=0,65,66 ret(uvria_CTournament_IsOver)=0,0,1 */
void uvria_CFESSeasonStatistics_GetTournStats(uvria_CFESSeasonStatistics *este, int32_t indice, void *caixa)
{
    (void)este;
    uvria_CStat_13 s;
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(indice);
    if (uvria_CTournament_DidTeamEnter(torneio, uvria_CSeason_GetUserTeamID())) {
        uvria_Estatistica_jogador_3 *j = uvria_CTournament_GetTeamStats(torneio, uvria_CSeason_GetUserTeamID())->jogadores;
        uvria_MCU_InsertionSortTTournamentPlayerStat(j, 32, uvria_MCU_GetPlayerAppearances);
        if (j[0].desconhecido_2[3] == 0) return;        /* ninguém jogou */
        uvria_MCU_InsertionSortTTournamentPlayerStat(j, 32, uvria_MCU_GetPlayerGoals);
        if (j[2].gols) {
            abre(&s, 0x6df);
            for (int32_t i = 0; i < 3; ++i) poe_jogador(&s, i + 1, j[i].jogador, j[i].gols);
            s.total = 4;
            uvria_CFEStatsBox_AddStat(caixa, &s);
        }
        uvria_MCU_InsertionSortTTournamentPlayerStat(j, 32, uvria_MCU_GetPlayerAssists);
        if (j[2].assistencias && !uvria_CTournament_IsOver(torneio)) {
            abre(&s, 0x81a);
            for (int32_t i = 0; i < 3; ++i) poe_jogador(&s, i + 1, j[i].jogador, j[i].assistencias);
            s.total = 4;
            uvria_CFEStatsBox_AddStat(caixa, &s);
        }
        return;
    }
    uvria_Destaques_13 gols, assistencias, amarelos, vermelhos;
    uvria_CTournament_GetHighStatsInfo(torneio, 3, &gols, &assistencias, &amarelos, &vermelhos);
    abre(&s, 0);
    if (gols.itens[0].valor > 0) {
        poe_destaques(&s, 0x6df, gols.itens);
        uvria_CFEStatsBox_AddStat(caixa, &s);
    }
    if (assistencias.itens[0].valor > 0 && !uvria_CTournament_IsOver(torneio)) {
        poe_destaques(&s, 0x81a, assistencias.itens);
        uvria_CFEStatsBox_AddStat(caixa, &s);
    }
}
