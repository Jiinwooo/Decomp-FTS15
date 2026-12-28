/* Calendário da temporada: a lista dos jogos que faltam e o quadro do próximo jogo de cada torneio. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable_13.h"
#include "uvria_CStat_13.h"

enum { TEXTO = 256, SEM_TIME = -2, LINHAS_ANTES = 4, TORNEIOS = 14 };
enum { UVRIA_JOGO_AMISTOSO = 0x1000, UVRIA_JOGO_COM_FASE = 0x3e };        /* bits de uvria_TTurnInfo.jogos */
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFETable_13 *agenda;
    void *tabelas;
    float rolagem;                      /* 0xf4: para o jogo de hoje aparecer na tela */
} uvria_CFESSeasonSchedule_13;
UVRIA_LAYOUT32(uvria_CFESSeasonSchedule_13, rolagem, 0xf4);
typedef struct { uint16_t desconhecido_0, casa, fora; uint8_t desconhecido_6[0xfc - 6]; } uvria_Confronto_13;       /* TSeasonMatchScoreInfo */
typedef struct uvria_CTournament uvria_CTournament;

UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN11CTournament18IsTeamInTournamentEi) extern bool uvria_CTournament_IsTeamInTournament(uvria_CTournament *torneio,int32_t time);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(void *torneio);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t indice,bool curto);
UVRIA_JOGO(_ZN7CSeason7GetDateEi) extern uvria_CDateInfo uvria_CSeason_GetDate(int32_t turno);
UVRIA_JOGO(_ZN7CSeason19GetTurnHasUserMatchEiRb) extern bool uvria_CSeason_GetTurnHasUserMatch(int32_t turno,bool *flag);
UVRIA_JOGO(_ZN7CSeason25GetTurnCouldHaveUserMatchEi) extern bool uvria_CSeason_GetTurnCouldHaveUserMatch(int32_t turno);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_13 *uvria_CFETable_cria(uvria_CFETable_13 *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_13 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_13 *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_13 *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_13 *tab,int32_t coluna,int32_t linha,int32_t tipo,const char *nome,int32_t time,float largura,float altura,int32_t indice);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN11CTournament12DidTeamEnterEi) extern bool uvria_CTournament_DidTeamEnter(uvria_CTournament *este,int32_t time);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason19GetCurFriendlyIndexEv) extern int32_t uvria_CSeason_GetCurFriendlyIndex(void);
UVRIA_JOGO(_ZN7CSeason16GetTurnMatchInfoER17TScheduleTurnInfoi) extern void uvria_CSeason_GetTurnMatchInfo(uvria_TTurnInfo *info,int32_t turno);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable_13 *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_CFETable_13 *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason18GetTurnTeamFixtureEiiRiS0_S0_) extern bool uvria_CSeason_GetTurnTeamFixture(int32_t time, int32_t turno, int32_t *rodada, int32_t *casa, int32_t *fora);
UVRIA_JOGO(_Z18FESU_GetDateStringPwPK9CDateInfob) extern uvria_letra *uvria_FESU_GetDateString(uvria_letra *destino,const uvria_CDateInfo *data,bool regional);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t tipo);
UVRIA_JOGO(_ZN7CSeason32GetSpecificTournamentRoundStringE16ETournamentIndexiib) extern const uvria_letra *uvria_CSeason_GetSpecificTournamentRoundString(int32_t torneio, int32_t turno, int32_t rodada, bool curto);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN11CTournament19GetStartingTeamsSetEv) extern bool uvria_CTournament_GetStartingTeamsSet(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament22GetCurRoundTeamFixtureEiR21TSeasonMatchScoreInfo) extern bool uvria_CTournament_GetCurRoundTeamFixture(uvria_CTournament *este, int32_t time, uvria_Confronto_13 *jogo);
UVRIA_JOGO(_ZN7CSeason19GetFriendlyOpponentEiRiRb) extern void uvria_CSeason_GetFriendlyOpponent(int32_t amistoso, int32_t *adversario, bool *em_casa);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void *uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(void *caixa, void *item);
UVRIA_JOGO(_ZN7CSeason38GetSpecificTournamentNextTurnMatchInfoE16ETournamentIndexR17TScheduleTurnInfoRi) extern bool uvria_CSeason_GetSpecificTournamentNextTurnMatchInfo(int32_t torneio, uvria_TTurnInfo *partida, int32_t *turno);

/* A liga e a copa principal; as de baixo só enquanto a fase seguinte delas (5 e 4) não começou. */
static bool torneio_conta(int32_t i)
{
    if (i != 1 && i != 2) return i == 0 || i == 3;
    uvria_CTournament *seguinte = uvria_CSeason_GetSpecificTournament(i == 2 ? 5 : 4);
    return !seguinte || !uvria_CTournament_HasStarted(seguinte);
}

/* _ZN18CFESSeasonSchedule16GetScheduleStatsEP11CFEStatsBox @002566c8

 * ret(uvria_CTournament_GetCurRoundTeamFixture)=0,1,1 */
bool uvria_CFESSeasonSchedule_GetScheduleStats(void *caixa)
{
    bool algum = false;
    for (int32_t i = 0; i < TORNEIOS; ++i) {
        uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(i);
        if (!torneio_conta(i) || !torneio) continue;
        if (!uvria_CTournament_IsTeamInTournament(torneio, uvria_CSeason_GetUserTeamID()) || uvria_CTournament_IsOver(torneio)) continue;
        uvria_CStat_jogo_13 s;
        uvria_Confronto_13 jogo;
        uvria_TTurnInfo partida;
        int32_t turno;
        uvria_CStat_cria_tipo(&s, UVRIA_STAT_JOGO);
        uvria_xsnprintf(s.titulo, 256, u"%s", uvria_FTSstring(0x1e6));
        uvria_xsnprintf(s.torneio, 512, u"%s", uvria_FESU_GetTournamentName_indice(i, false));
        if (!uvria_CTournament_GetCurRoundTeamFixture(torneio, uvria_CSeason_GetUserTeamID(), &jogo)) continue;
        s.casa = jogo.casa;
        s.fora = jogo.fora;
        uvria_CSeason_GetSpecificTournamentNextTurnMatchInfo(i, &partida, &turno);
        s.data = uvria_CSeason_GetDate(turno);
        uvria_CFEStatsBox_AddStat(caixa, &s);
        algum = true;
    }
    return algum;
}

static bool tem_jogo(int32_t turno)
{
    bool em_casa;
    return uvria_CSeason_GetTurnHasUserMatch(turno, &em_casa) || uvria_CSeason_GetTurnCouldHaveUserMatch(turno);
}

static uvria_CFETable_13 *cria_agenda(int32_t linhas, uvria_CFEPanel *painel)
{
    uvria_CFETable_13 *t = uvria_CFETable_cria(uvria_novo(sizeof *t, 0, 0), linhas, 4, 0, 0, NULL);
    uvria_CFETable_SetColTextAlign(t, 0, 0);
    uvria_CFETable_SetColTextAlign(t, 1, 0);
    uvria_CFETable_SetColTextAlign(t, 2, 1);
    uvria_CFETable_SetColTextAlign(t, 3, 0);
    uvria_CFETable_SetCellLabel(t, 0, -1, uvria_FTSstring(0x1e4), false, 0);
    uvria_CFETable_SetCellLabel(t, 1, -1, uvria_FTSstring(0x2cd), false, 0);
    uvria_CFETable_SetCellLabel(t, 3, -1, uvria_FTSstring(0x1e6), false, 0);
    uvria_CFETable_SetColWidth(t, 0, 60.0f);
    uvria_CFETable_SetColWidth(t, 1, uvria_CFEComponent_GetDrawW(&painel->peca) - 60.0f - 110.0f);
    uvria_CFETable_SetColWidth(t, 2, 32.0f);
    uvria_CFETable_SetColWidth(t, 3, 110.0f);
    uvria_CFETable_SetRowHeight(t, -2, 16.0f);
    return t;
}

/* O adversário com "(C)" ou "(F)"; "a definir" se ainda podemos jogar; vazio se não. */
static void poe_adversario(uvria_CFETable_13 *t, int32_t linha, uvria_CTournament *torneio, int32_t casa, int32_t fora)
{
    uvria_letra texto[TEXTO];
    bool tem_casa = uvria_CDataBase_IsTeamIDValid(casa), tem_fora = uvria_CDataBase_IsTeamIDValid(fora);
    if (tem_casa && tem_fora) {
        bool nosso = casa == uvria_CSeason_GetUserTeamID();
        int32_t outro = nosso ? fora : casa;
        uvria_CFETable_SetCellImageOverride(t, 2, linha, 0, NULL, outro, -1.0f, -1.0f, -1);
        const uvria_letra *nome = uvria_CDataBase_GetTeamName(outro, 2, true, -1);
        uvria_xsnprintf(texto, TEXTO, u"%s (%s)", nome, uvria_FTSstring(nosso ? 0x8f9 : 0x8fa));
        uvria_CFETable_SetCellLabel(t, 3, linha, texto, false, 0);
        return;
    }
    bool falta_definir = !tem_casa && !tem_fora &&
        (!uvria_CTournament_GetStartingTeamsSet(torneio) || uvria_CTournament_DidTeamEnter(torneio, uvria_CSeason_GetUserTeamID()));
    uvria_CFETable_SetCellLabel(t, 3, linha, uvria_FTSstring(falta_definir ? 0x1d3 : 0x717), false, 0);
}

/* _ZN18CFESSeasonSchedule25SetupAndFillScheduleTableEv @00255c6c

 * linhas=0..6 celulas=! uvria_CSeason_GetTurnMatchInfo.info.jogos=0,1,2,4,0x1000,0x1020,0x40 ret(uvria_CSeason_GetUserTeamID)=1,2 uvria_CSeason_GetTurnTeamFixture.casa=1,2,3 uvria_CSeason_GetTurnTeamFixture.fora=1,2,3
 * ret(uvria_CDataBase_IsTeamIDValid)=0,1 ret(uvria_CFETable_GetCellIndex)=0..5 */
void uvria_CFESSeasonSchedule_SetupAndFillScheduleTable(uvria_CFESSeasonSchedule_13 *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    int32_t atual = uvria_CSeason_GetCurrentTurn(), linhas = 0;
    for (int32_t t = atual; t < UVRIA_TURNOS; ++t) linhas += tem_jogo(t);
    uvria_CFETable_13 *agenda = cria_agenda(linhas, painel);
    este->agenda = agenda;
    int32_t amistoso = uvria_CSeason_GetCurFriendlyIndex(), turno = atual;
    este->rolagem = 0.0f;
    for (int32_t linha = 0; linha < agenda->linhas; ++linha, ++turno) {
        uvria_letra data[TEXTO], nome[TEXTO];
        uvria_TTurnInfo partida = { UINT32_MAX, -1, -1, UINT32_MAX };
        while (!tem_jogo(turno)) ++turno;
        uvria_CSeason_GetTurnMatchInfo(&partida, turno);
        if (turno == atual) {
            uvria_CFETable_SetSelection(agenda, 0, linha);
            int32_t primeira = uvria_XMATH_Clamp(linha, LINHAS_ANTES, agenda->linhas - 5);
            uvria_CFEComponent *celula = (uvria_CFEComponent *)agenda->celulas[uvria_CFETable_GetCellIndex(agenda, 0, 0)];
            este->rolagem = (float)(LINHAS_ANTES - primeira) * uvria_CFEComponent_GetDrawH(celula);
        }
        int32_t rodada = -1, casa = SEM_TIME, fora = SEM_TIME;
        if (partida.jogos & UVRIA_JOGO_AMISTOSO) {
            int32_t adversario = SEM_TIME;
            bool em_casa = false;
            uvria_CSeason_GetFriendlyOpponent(amistoso, &adversario, &em_casa);
            int32_t nosso = uvria_CSeason_GetUserTeamID();
            casa = em_casa ? nosso : adversario;
            fora = em_casa ? adversario : nosso;
            rodada = amistoso++;
        } else uvria_CSeason_GetTurnTeamFixture(uvria_CSeason_GetUserTeamID(), turno, &rodada, &casa, &fora);
        uvria_CDateInfo dia = uvria_CSeason_GetDate(turno);
        uvria_FESU_GetDateString(data, &dia, true);
        uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament_partida(partida.jogos);
        int32_t id = uvria_CTournament_GetID(torneio);
        uvria_CFETable_SetCellLabel(agenda, 0, linha, data, false, 0);
        if (partida.jogos & UVRIA_JOGO_COM_FASE) {
            int32_t indice = uvria_MCU_GetTournamentIndex(partida.jogos);
            const uvria_letra *qual = uvria_FESU_GetTournamentName_indice(indice, false);
            uvria_xsnprintf(nome, TEXTO, u"%s - %s", qual, uvria_CSeason_GetSpecificTournamentRoundString(indice, turno, rodada, false));
        } else uvria_xstrlcpy(nome, uvria_FESU_GetTournamentName_id(id, false), TEXTO);
        uvria_CFETable_SetCellLabel(agenda, 1, linha, nome, false, 0);
        poe_adversario(agenda, linha, torneio, casa, fora);
    }
    uvria_CFEPanel_AddComponent(painel, &agenda->peca, 0.0f, 0.0f, 0, true, false);
}
