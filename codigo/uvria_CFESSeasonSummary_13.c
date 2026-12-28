/* Resumo do fim da temporada: colocação em cada competição, artilheiro e a passagem para as estatísticas. */
#include "uvria_CFESSeasonSummary_3.h"
#include "uvria_TPlayerInfo.h"
typedef struct uvria_CTournament uvria_CTournament;

enum { TEXTO = 256, TORNEIOS = 14, JOGADORES = 32, UVRIA_COPA_CAMPEAO = 7 };
enum { UVRIA_TELA_ESTATISTICAS = 0x30, UVRIA_TELA_ESCOLHE_TORNEIO = 0x36 };
enum { UVRIA_COMP_LIGA = 1, UVRIA_COMP_COPA = 2, UVRIA_COMP_CONTINENTAL = 4, UVRIA_COMP_SUPERCOPA = 0x40, UVRIA_COMP_SUPERCOPA_CONT = 0x80, UVRIA_COMP_13 = 0x2000 };
typedef struct {
    uint8_t posicao;
    bool ganhou_copa;
    int32_t rodada_copa;
    bool ganhou_continental;            /* 8 */
    int32_t rodada_continental;
    bool ganhou_segunda;                /* 0x10, a copa continental menor */
    int32_t rodada_segunda;
    bool ganhou_supercopa, ganhou_supercopa_cont, subiu, caiu;           /* 0x18 */
} uvria_ResumoTemporada_13;
UVRIA_LAYOUT_FIXO(uvria_ResumoTemporada_13, rodada_segunda, 0x14);
UVRIA_LAYOUT_FIXO(uvria_ResumoTemporada_13, caiu, 0x1b);
typedef struct {
    uvria_CFEPanelScreen tela;
    const uvria_ResumoTemporada_13 *resumo;
    uvria_CFEComponent *quadro_inicio;
    uvria_CFETable *tabela;             /* 0xf4 */
    uint8_t desconhecido_f8[0x70c - 0xf8 + UVRIA_PONTEIROS(3)];
    bool conferiu_objetivos;            /* 0x70c */
} uvria_CFESSeasonSummary_13;
UVRIA_LAYOUT32(uvria_CFESSeasonSummary_13, tabela, 0xf4);
UVRIA_LAYOUT32(uvria_CFESSeasonSummary_13, conferiu_objetivos, 0x70c);
typedef struct { uvria_CFEComponent_vt peca; void (*SetPosition)(uvria_CFETable *, float x, float y, int32_t ancora); } uvria_VirtualResumo_13;
UVRIA_LAYOUT32(uvria_VirtualResumo_13, SetPosition, 0x20);
typedef struct { const uvria_VirtualResumo_13 *vt; uint8_t restante[sizeof(uvria_Tabela_temporada_resumo_3) - sizeof(void *)]; } uvria_TabelaDoResumo_13;      /* a CFETable vista por quem só chama SetPosition */

UVRIA_JOGO(_ZN7CSeason22GetNumSeasonObjectivesEv) extern int32_t uvria_CSeason_GetNumSeasonObjectives(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(void *torneio);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason27GetSpecificTournamentExistsE16ETournamentIndex) extern bool uvria_CSeason_GetSpecificTournamentExists(int32_t torneio);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN7CSeason18GetInitialCompMaskEv) extern int32_t uvria_CSeason_GetInitialCompMask(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t tipo);
UVRIA_JOGO(_ZN7CSeason20SetDisplayTournIndexE16ETournamentIndex) extern void uvria_CSeason_SetDisplayTournIndex(int32_t indice);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool maiusculas,int32_t opcoes);
UVRIA_JOGO(_ZN11CTournament12DidUserEnterEv) extern bool uvria_CTournament_DidUserEnter(void *torneio);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern void uvria_FESU_GetTeamPositionText(uint16_t,uvria_letra *);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t indice,bool curto);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN7CSeason18GetOverallCompMaskEv) extern uint32_t uvria_CSeason_GetOverallCompMask(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason19GetOverallUserStatsEP19TTournamentTeamStat) extern void uvria_CSeason_GetOverallUserStats(uvria_Estatisticas_equipe_3 *estatisticas);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN7CSeason29CheckSeasonObjectivesCompleteEbb) extern void uvria_CSeason_CheckSeasonObjectivesComplete(bool avisar, bool salvar);
UVRIA_JOGO(_ZN7CSeason32GetSpecificTournamentRoundStringE18EScheduleMatchType10ECupFinishb) extern const uvria_letra *uvria_CSeason_GetSpecificTournamentRoundString_partida(int32_t tipo, int32_t fim, bool curto);
UVRIA_JOGO(_ZN11CTournament14GetUpdateStatsEv) extern bool uvria_CTournament_GetUpdateStats(uvria_CTournament *este);

void uvria_CFESSeasonSummary_StatsPressed(void);

/* _ZN17CFESSeasonSummary7ProcessEv @0025eaec
*/
void uvria_CFESSeasonSummary_Process(uvria_CFESSeasonSummary_13 *este)
{
    if (!este->conferiu_objetivos && uvria_CSeason_GetNumSeasonObjectives()) {
        uvria_CSeason_CheckSeasonObjectivesComplete(true, true);
        este->conferiu_objetivos = true;
    }
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 17) uvria_CFESSeasonSummary_StatsPressed();
    else if (botao == 0) uvria_FE_FlowForward();
}

/* Diz se a competição entra na lista; as que ainda valem pela fase seguinte ficam de fora para não aparecer duas vezes. */
static bool entra_na_lista(int32_t torneio)
{
    switch (torneio) {
    case 1: case 2: return !uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(torneio));
    case 4: case 5: return uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(torneio - 3));
    case 6: case 7: case 11: return uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(0));
    case 8: case 9: case 10: return false;
    case 12: return uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(11));
    default: return true;
    }
}

static void guarda_nome(uvria_letra *nome, int32_t torneio)
{
    uvria_xstrlcpy(nome, uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(torneio)), false), TEXTO);
}

/* _ZN17CFESSeasonSummary12StatsPressedEv @0025eb48
*/
void uvria_CFESSeasonSummary_StatsPressed(void)
{
    uvria_letra nomes[TORNEIOS][TEXTO];
    int32_t indices[TORNEIOS], total = 0, torneio;
    if (uvria_CSeason_GetIsManagerMode()) {
        for (int32_t i = 0; i < TORNEIOS; ++i) {
            if (!uvria_CSeason_GetSpecificTournamentExists(i) || !entra_na_lista(i)) continue;
            guarda_nome(nomes[total], i);
            indices[total++] = i;
        }
        if (total != 1) {
            uvria_FE_ForwardToScreen(UVRIA_TELA_ESCOLHE_TORNEIO, true, NULL, NULL);
            return;
        }
        torneio = indices[0];
    } else {
        uint32_t tipo = uvria_CSeason_GetInitialCompMask();
        if (tipo == 4) tipo = 0x10;
        else if (tipo == 8) tipo = 0x20;
        else if (uvria_CSeason_GetSeasonID() == 8 && tipo == 1) tipo = 0x800;
        torneio = uvria_MCU_GetTournamentIndex(tipo);
        guarda_nome(nomes[0], torneio);
    }
    uvria_CSeason_SetDisplayTournIndex(torneio);
    uvria_CTournament_HasStarted(uvria_CSeason_GetSpecificTournament(torneio));
    uvria_FE_ForwardToScreen(UVRIA_TELA_ESTATISTICAS, true, NULL, NULL);
}

static void poe_linha(uvria_CFETable *const *tabela, int32_t *linha, const uvria_letra *nome, const uvria_letra *valor)
{
    uvria_CFETable_SetCellLabel(*tabela, 0, *linha, nome, false, 0);
    uvria_CFETable_SetCellLabel(*tabela, 1, *linha, valor, false, 0);
    ++*linha;
}

static bool usuario_jogou(void)
{
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(0);
    if (torneio && uvria_CTournament_DidUserEnter(torneio) && uvria_CTournament_GetUpdateStats(torneio)) return true;
    static const int32_t outros[3] = { 13, 4, 1 };
    for (int32_t i = 0; i < 3; ++i) {
        torneio = uvria_CSeason_GetSpecificTournament(outros[i]);
        if (torneio && uvria_CTournament_DidUserEnter(torneio)) return true;
    }
    return false;
}

static bool poe_destaque(uvria_CFETable *const *tabela, int32_t *linha, int32_t titulo, int32_t jogador, int32_t valor)
{
    uvria_TPlayerInfo ficha;
    uvria_letra nome[TEXTO], texto[TEXTO];
    if (!uvria_CDataBase_GetPlayerInfo(&ficha, jogador, uvria_CSeason_GetUserTeamID(), true, NULL, -1)) return false;
    uvria_FESU_GetPlayerName(nome, &ficha, 256.0f);
    uvria_xsnprintf(texto, TEXTO, u"%s - %i", nome, valor);
    poe_linha(tabela, linha, uvria_FTSstring(titulo), texto);
    return true;
}

static void poe_competicoes(const uvria_CFESSeasonSummary_13 *este, uint32_t competicoes, int32_t *linha)
{
    uvria_CFETable *const *tabela = &este->tabela;
    uvria_letra posicao[TEXTO], texto[TEXTO];
    if (competicoes & UVRIA_COMP_LIGA) {
        uvria_FESU_GetTeamPositionText((uint16_t)(este->resumo->posicao + 1), posicao);
        if (este->resumo->subiu || este->resumo->caiu) uvria_xsnprintf(texto, TEXTO, u"%s (%s)", posicao, uvria_FTSstring(este->resumo->subiu ? 0x81b : 0x81c));
        else uvria_xsprintf_c(texto, "%s", posicao);
        poe_linha(tabela, linha, uvria_FESU_GetTournamentName_indice(0, false), texto);
    }
    if (competicoes & UVRIA_COMP_COPA) {
        uvria_xsprintf_c(texto, "%s", este->resumo->ganhou_copa ? uvria_FTSstring(0x81d) : uvria_CSeason_GetSpecificTournamentRoundString_partida(2, este->resumo->rodada_copa, false));
        poe_linha(tabela, linha, uvria_FESU_GetTournamentName_indice(3, false), texto);
    }
    if (competicoes & UVRIA_COMP_CONTINENTAL) {
        const uvria_ResumoTemporada_13 *r = este->resumo;
        const uvria_letra *fim;
        if (r->ganhou_continental) fim = uvria_FTSstring(0x81d);
        else if (r->rodada_continental != UVRIA_COPA_CAMPEAO) fim = uvria_CSeason_GetSpecificTournamentRoundString_partida(0x10, r->rodada_continental, false);
        else if (r->ganhou_segunda) fim = uvria_FTSstring(0x81d);       /* caiu para a menor e ganhou */
        else if (r->rodada_segunda == UVRIA_COPA_CAMPEAO) fim = uvria_FTSstring(0xc1);
        else fim = uvria_CSeason_GetSpecificTournamentRoundString_partida(0x20, r->rodada_segunda, false);
        uvria_xsprintf_c(texto, "%s", fim);
        poe_linha(tabela, linha, uvria_FESU_GetTournamentName_indice(uvria_CSeason_GetInitialCompMask() & 4 ? 4 : 5, false), texto);
    }
    if (competicoes & UVRIA_COMP_SUPERCOPA) {
        uvria_xsprintf_c(texto, "%s", uvria_FTSstring(este->resumo->ganhou_supercopa ? 0x81d : 0x81e));
        poe_linha(tabela, linha, uvria_FTSstring(0x77b), texto);
    }
    if (competicoes & UVRIA_COMP_SUPERCOPA_CONT) {
        uvria_xsprintf_c(texto, "%s", uvria_FTSstring(este->resumo->ganhou_supercopa_cont ? 0x81d : 0x81e));
        poe_linha(tabela, linha, uvria_FTSstring(0x77c), texto);
    }
}

/* _ZN17CFESSeasonSummary22SetupAndFillStatsTableEv @0025d368
*/
void uvria_CFESSeasonSummary_SetupAndFillStatsTable(uvria_CFESSeasonSummary_13 *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 1);
    uvria_CFEComponent *area = (uvria_CFEComponent *)painel;
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x394));
    uint32_t competicoes = uvria_CSeason_GetOverallCompMask();
    uvria_Tabela_temporada_resumo_3 *nova = uvria_novo(sizeof *nova, 0, 0);
    int32_t linhas = 2 + (int32_t)((competicoes & 1) + (competicoes >> 1 & 1) + (competicoes >> 2 & 1) + (competicoes >> 6 & 1) + (competicoes >> 7 & 1) + (competicoes >> 13 & 1));
    este->tabela = uvria_CFETable_cria(&nova->tabela, linhas, 2, 0, 0, NULL);
    float altura = uvria_CFEComponent_GetDrawH(area);
    ((const uvria_TabelaDoResumo_13 *)(const void *)este->tabela)->vt->SetPosition(este->tabela, uvria_CContext_s_fViewportWidth * 0.5f - 120.0f, uvria_CContext_s_fViewportHeight * 0.5f + 2.0f, 0);
    uvria_CFETable_SetRowHeight(este->tabela, -2, (altura - 20.0f) / (float)linhas);
    uvria_CFETable *tabela = este->tabela;
    uvria_CFETable_SetColWidth(tabela, -2, uvria_CFEComponent_GetDrawW(area) * 0.5f);

    int32_t linha = 0;
    poe_competicoes(este, competicoes, &linha);
    uvria_Estatisticas_equipe_3 time;
    uvria_CSeason_GetOverallUserStats(&time);
    if (!usuario_jogou()) return;
    int32_t gols = -1, passes = -1, artilheiro = -1, garcom = -1;
    for (int32_t i = 0; i < JOGADORES; ++i) {
        const uvria_Estatistica_jogador_3 *j = &time.jogadores[i];
        if (j->assistencias > passes) { passes = j->assistencias; garcom = j->jogador; }
        if (j->gols > gols) { gols = j->gols; artilheiro = j->jogador; }
    }
    bool achou = poe_destaque(&este->tabela, &linha, 0x6df, artilheiro, gols);
    poe_destaque(&este->tabela, &linha, achou ? 0x81a : 0x6df, garcom, passes);
    uvria_CFEPanel_AddComponent(painel, &este->tabela->peca, 0.0f, 20.0f, 0, true, false);
}
