/* Temporada: os objetivos do ano e do mês, as metas, o andamento e a conferência do que se cumpriu. */
#include "uvria_CSeason_16.h"

UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason16GetHasQualifiersEv) extern bool uvria_CSeason_GetHasQualifiers(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_CTournament *este);
UVRIA_JOGO(_Z25MCU_IsTournamentDomLeague13ETournamentID) extern bool uvria_MCU_IsTournamentDomLeague(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament20GetNumStartingGroupsEv) extern int32_t uvria_CTournament_GetNumStartingGroups(const uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament12GetTeamGroupEi) extern int32_t uvria_CTournament_GetTeamGroup(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(const uvria_CTournament *este);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(const uvria_CLeagueTable *este, int32_t grupo);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int32_t uvria_CTournament_GetNumRounds(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament26GetTeamExpectedFinishIndexEi) extern int32_t uvria_CTournament_GetTeamExpectedFinishIndex(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegrasDaLiga_16 *uvria_CTournament_GetRules(const uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float, float, float, float, float);
UVRIA_JOGO(_Z20XMATH_RoundToNearestii) extern int32_t uvria_XMATH_RoundToNearest(int32_t valor, int32_t passo);
UVRIA_JOGO(_ZN7CSeason21GetCurClubSeasonCountEv) extern int32_t uvria_CSeason_GetCurClubSeasonCount(void);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament_partida(uint32_t jogos);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason19GetTeamLeagueInTreeE9ESeasonIDi) extern int32_t uvria_CSeason_GetTeamLeagueInTree(int32_t temporada, int32_t time);
UVRIA_JOGO(_ZN11CTournament18IsTeamInTournamentEi) extern bool uvria_CTournament_IsTeamInTournament(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern uvria_CSeasonMonthlyInfo *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *, const char *, ...);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN15CTeamManagement13GetBestPlayerER11TPlayerInfo10EPlayerPos) extern bool uvria_CTeamManagement_GetBestPlayer_setor(uvria_CTeamManagement *este, uvria_Ficha_16 *sai, int32_t setor);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(const uvria_Ficha_16 *jogador);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t moeda, int32_t precisao, bool sinal);
UVRIA_JOGO(_ZN7CSeason27GetSpecificTournamentExistsE16ETournamentIndex) extern bool uvria_CSeason_GetSpecificTournamentExists(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament23GetTeamLeagueTableEntryEi) extern const uvria_LinhaDaTabela_16 *uvria_CTournament_GetTeamLeagueTableEntry(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament17HasTeamAlreadyWonEi) extern bool uvria_CTournament_HasTeamAlreadyWon(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason11GetScheduleEv) extern uvria_CSeasonSchedule *uvria_CSeason_GetSchedule(void);
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern const uvria_TTurnInfo *uvria_CSeasonSchedule_GetTurnInfo(const uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament23GetRoundStringFromRoundEib) extern const uvria_letra *uvria_CTournament_GetRoundStringFromRound(const uvria_CTournament *este, int32_t rodada, bool curto);
UVRIA_JOGO(_ZN7CSeason23GetCurMonthHasGamesLeftEb) extern bool uvria_CSeason_GetCurMonthHasGamesLeft(bool inclui_atual);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(MC_bChangeJobs) extern bool uvria_MC_bChangeJobs;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog4InitEP11CMessageBox) extern void uvria_CFEPostMatchRewardDialog_Init(void *caixa);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog8ShutdownEv) extern void uvria_CFEPostMatchRewardDialog_Shutdown(void);
UVRIA_JOGO(FE_bRewardDialogFromFrontend) extern bool uvria_FE_bRewardDialogFromFrontend;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_bAllowAdvertsE) extern bool uvria_CFEPostMatchRewardDialog_ms_bAllowAdverts;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog6RenderEPv) extern void uvria_CFEPostMatchRewardDialog_Render(void *dados);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog7ProcessEv) extern int32_t uvria_CFEPostMatchRewardDialog_Process(void);
UVRIA_JOGO(sMonthlyObjectiveFlurryStrings) extern const uvria_letra *const uvria_sMonthlyObjectiveFlurryStrings[18];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_ZN7CSeason21GetMonthlyCleanSheetsEv) extern int32_t uvria_CSeason_GetMonthlyCleanSheets(void);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo20IncCreditsObjectivesEi) extern void uvria_CSeasonPerTurnInfo_IncCreditsObjectives(uvria_CSeasonPerTurnInfo *este, int32_t creditos);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo15IncXPObjectivesEi) extern void uvria_CSeasonPerTurnInfo_IncXPObjectives(uvria_CSeasonPerTurnInfo *este, int32_t xp);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern int32_t uvria_CSeason_GetSimmingSeason(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern bool uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN11CTournament35IsTeamGuaranteedAtLeastThisPositionEii) extern bool uvria_CTournament_IsTeamGuaranteedAtLeastThisPosition(const uvria_CTournament *este, int32_t time, int32_t lugar);
UVRIA_JOGO(_ZN11CTournament31IsTeamUnableToReachThisPositionEii) extern bool uvria_CTournament_IsTeamUnableToReachThisPosition(const uvria_CTournament *este, int32_t time, int32_t lugar);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(const uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason30GetAwardedEndOfSeasonCreditsXPEv) extern int32_t uvria_CSeason_GetAwardedEndOfSeasonCreditsXP(void);
UVRIA_JOGO(_ZN7CSeason30SetAwardedEndOfSeasonCreditsXPEb) extern void uvria_CSeason_SetAwardedEndOfSeasonCreditsXP(bool valor);
UVRIA_JOGO(sSeasonObjectiveFlurryStrings) extern const uvria_letra *const uvria_sSeasonObjectiveFlurryStrings[14];
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);

#define T uvria_temporada
#define UVRIA_FRASE(...) uvria_xsnprintf(texto, 256, __VA_ARGS__)
enum { UVRIA_ABERTO, UVRIA_CUMPRIU, UVRIA_PERDEU, UVRIA_SELECAO_FINAIS = 1, UVRIA_SELECAO_ELIMINATORIAS = 13 };
/* ESeasonObjective */
enum { UVRIA_CLASSIFICAR_CONTINENTAL, UVRIA_FASE_CONTINENTAL, UVRIA_CLASSIFICAR_CONTINENTAL_B, UVRIA_FASE_CONTINENTAL_B, UVRIA_VENCER_LIGA, UVRIA_LUGAR_NA_LIGA,
       UVRIA_SUBIR, UVRIA_NAO_CAIR, UVRIA_VENCER_COPA, UVRIA_FASE_COPA, UVRIA_VITORIAS, UVRIA_DERROTAS, UVRIA_GOLS_PRO, UVRIA_GOLS_CONTRA };

/* os 2 primeiros têm de chegar à final, os 4 à semifinal… -1 = passou do limite */
static int32_t uvria_fase_esperada(int32_t lugar, int32_t rodadas, int32_t limite, int32_t *faltam)
{
    for (int i = 1; i <= limite; i++)
        if (lugar < 1 << i) {
            *faltam = i;
            return rodadas - i;
        }
    *faltam = 7;
    return -1;
}

/* _ZN7CSeason25GetDataForSeasonObjectiveE16ESeasonObjective @003449c8 : a meta do objetivo, pelo lugar em que o time deve terminar. Defeito da original: as duas competições continentais olham a última fase da primeira
*/
int32_t uvria_CSeason_GetDataForSeasonObjective(int32_t tipo)
{
    int32_t faltam;
    if (tipo == UVRIA_FASE_CONTINENTAL || tipo == UVRIA_FASE_CONTINENTAL_B) {
        bool b = tipo == UVRIA_FASE_CONTINENTAL_B;
        const uvria_CTournament *t = uvria_CSeason_GetSpecificTournament(b ? UVRIA_TORNEIO_2_16 : UVRIA_SUPERCOPA_16);
        int32_t lugar = uvria_CTournament_GetTeamExpectedFinishIndex(t, uvria_CSeason_GetUserTeamID());
        int32_t rodadas = uvria_CTournament_GetNumRounds(T->torneios[b ? UVRIA_CONTINENTAL_B_16 : UVRIA_CONTINENTAL_16]);
        int32_t alvo = uvria_fase_esperada(lugar, rodadas, b ? 5 : 4, &faltam);
        if (b ? T->venceu_continental_b : T->venceu_continental) alvo++;
        else if (uvria_CSeason_GetCurClubSeasonCount() > 0) alvo += T->ultima_fase_continental != 7 && T->ultima_fase_continental < faltam;
        return uvria_XMATH_Clamp(alvo, 0, rodadas - 1);
    }
    if (tipo == UVRIA_FASE_COPA) {
        const uvria_CTournament *t = uvria_CSeason_GetSpecificTournament(UVRIA_COPA_16);
        int32_t lugar = uvria_CTournament_GetTeamExpectedFinishIndex(t, uvria_CSeason_GetUserTeamID());
        int32_t alvo = uvria_fase_esperada(lugar, uvria_CTournament_GetNumRounds(T->torneios[UVRIA_COPA_16]), 4, &faltam);
        return alvo < 1 ? 1 : alvo;
    }
    if (tipo != UVRIA_LUGAR_NA_LIGA && (tipo < UVRIA_VITORIAS || tipo > UVRIA_GOLS_CONTRA))
        return tipo == -1 ? 0 : -1;

    int32_t qual = UVRIA_LIGA_16, times;
    if (uvria_CSeason_GetIsInternational()) qual = uvria_CSeason_GetHasQualifiers() ? UVRIA_SELECAO_ELIMINATORIAS : UVRIA_SELECAO_FINAIS;
    const uvria_CTournament *t = uvria_CSeason_GetSpecificTournament(qual);
    if (uvria_MCU_IsTournamentDomLeague(uvria_CTournament_GetID(t)) && uvria_CTournament_GetNumStartingGroups(t) > 1) {
        int32_t grupo = uvria_CTournament_GetTeamGroup(t, uvria_CSeason_GetUserTeamID());
        times = uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_CTournament_GetLeagueTable(t), grupo);
    } else times = uvria_CTournament_GetNumStartingTeams(t);
    int32_t jogos = uvria_CTournament_GetNumRounds(t);
    const uvria_CTournament *de_novo = uvria_CSeason_GetSpecificTournament(qual);
    int32_t lugar = uvria_CTournament_GetTeamExpectedFinishIndex(de_novo, uvria_CSeason_GetUserTeamID());
    if (tipo == UVRIA_LUGAR_NA_LIGA) {
        int32_t rebaixam = uvria_CTournament_GetRules(t)->rebaixam;
        return uvria_XMATH_Clamp(lugar, 1, times - (rebaixam ? rebaixam : 1) - 1);
    }
    /* por jogo: o que se espera do primeiro e do último colocado */
    static const float uvria_metas[4][2] = {{0.5f, 0.2f}, {0.15f, 0.5f}, {2.0f, 1.0f}, {1.0f, 2.0f}};
    const float *meta = uvria_metas[tipo - UVRIA_VITORIAS];
    int32_t total = (int32_t)((float)jogos * uvria_XMATH_InterpolateClampFloat((float)lugar, 0.0f, (float)times, meta[0], meta[1]));
    if (tipo <= UVRIA_DERROTAS) return total ? total : 1;
    total = uvria_XMATH_RoundToNearest(total, 5);
    return total ? total : 5;
}

typedef struct { int32_t lugar, quarto; } uvria_Expectativa;    /* onde o time deve terminar e quantos são um quarto dos times */
static uvria_Expectativa uvria_expectativa(uint32_t jogos)
{
    uvria_Expectativa e = {-1, 0};
    const uvria_CTournament *t = uvria_CSeason_GetSpecificTournament_partida(jogos);
    if (!t) return e;
    e.lugar = uvria_CTournament_GetTeamExpectedFinishIndex(t, uvria_CSeason_GetUserTeamID());
    e.quarto = uvria_CTournament_GetNumStartingTeams(t) / 4;
    return e;
}
/* os objetivos parecidos não saem juntos */
static bool uvria_ja_tem_da_familia(int32_t total, int32_t primeiro, int32_t ultimo)
{
    for (int i = 0; i < total; i++)
        if (T->objetivos.itens[i].tipo >= primeiro && T->objetivos.itens[i].tipo <= ultimo) return true;
    return false;
}
static bool uvria_usuario_no_torneio(uint32_t jogos)
{
    const uvria_CTournament *t = uvria_CSeason_GetSpecificTournament_partida(jogos);
    return t && uvria_CTournament_IsTeamInTournament(t, uvria_CSeason_GetUserTeamID());
}
static int32_t uvria_divisao_do_tecnico(void)
{
    int32_t temporada = uvria_CSeason_GetSeasonID();
    return uvria_CSeason_GetTeamLeagueInTree(temporada, uvria_CSeason_GetUserTeamID());
}

/* _ZN7CSeason22IsSeasonObjectiveValidE16ESeasonObjectivei @003443c0 : se o objetivo serve para o time e não repete os lugares já preenchidos
*/
bool uvria_CSeason_IsSeasonObjectiveValid(int32_t tipo, int32_t lugar)
{
    if (T->torneios[UVRIA_LIGA_16]) (void)uvria_CTournament_GetRules(T->torneios[UVRIA_LIGA_16]);
    uvria_Expectativa liga = {-1, -1};
    int32_t times = -1;
    const uvria_CTournament *t = uvria_CSeason_GetSpecificTournament_partida(1);
    if (t) {
        liga.lugar = uvria_CTournament_GetTeamExpectedFinishIndex(t, uvria_CSeason_GetUserTeamID());
        if (uvria_CTournament_GetNumStartingGroups(t) == 1) times = uvria_CTournament_GetNumStartingTeams(t);
        else {
            int32_t grupo = uvria_CTournament_GetTeamGroup(t, uvria_CSeason_GetUserTeamID());
            times = uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_CTournament_GetLeagueTable(t), grupo);
        }
    }
    uvria_Expectativa copa = uvria_expectativa(2), continental = uvria_expectativa(4), continental_b = uvria_expectativa(8);
    if (tipo == -1 || uvria_ja_tem_da_familia(lugar, tipo, tipo)) return false;

    switch (tipo) {
    case UVRIA_CLASSIFICAR_CONTINENTAL: case UVRIA_FASE_CONTINENTAL:
        if (uvria_ja_tem_da_familia(lugar, 0, 1) || !uvria_usuario_no_torneio(4) || !uvria_CSeason_GetSpecificTournament_partida(0x10)) return false;
        return tipo == UVRIA_FASE_CONTINENTAL ? continental.lugar != 0 : continental.lugar <= continental.quarto;
    case UVRIA_CLASSIFICAR_CONTINENTAL_B: case UVRIA_FASE_CONTINENTAL_B:
        if (uvria_CSeason_GetIsInternational() || uvria_ja_tem_da_familia(lugar, 2, 3) || !uvria_usuario_no_torneio(8)) return false;
        return tipo == UVRIA_FASE_CONTINENTAL_B ? continental_b.lugar != 0 : continental_b.lugar <= continental_b.quarto;
    case UVRIA_VENCER_LIGA: case UVRIA_LUGAR_NA_LIGA: case UVRIA_SUBIR: case UVRIA_NAO_CAIR: {
        if (uvria_CSeason_GetIsInternational() || uvria_ja_tem_da_familia(lugar, 4, 7)) return false;
        int32_t temporada = uvria_CSeason_GetSeasonID();
        if (tipo == UVRIA_VENCER_LIGA) return liga.lugar <= times / 8;
        if (tipo == UVRIA_LUGAR_NA_LIGA) return liga.lugar != 0;
        if (tipo == UVRIA_SUBIR) return uvria_divisao_do_tecnico() != 0 && liga.lugar <= times / 2;
        int32_t ultima = T->arvores[temporada].quantas - 1;
        return uvria_divisao_do_tecnico() != ultima && liga.lugar >= times * 3 / 4;
    }
    case UVRIA_VENCER_COPA: case UVRIA_FASE_COPA:
        if (uvria_CSeason_GetIsInternational() || uvria_ja_tem_da_familia(lugar, 8, 9)) return false;
        return tipo == UVRIA_FASE_COPA || copa.lugar <= copa.quarto;
    case UVRIA_VITORIAS: case UVRIA_DERROTAS:
        return !uvria_ja_tem_da_familia(lugar, 10, 11);
    case UVRIA_GOLS_PRO: case UVRIA_GOLS_CONTRA:
        return !uvria_ja_tem_da_familia(lugar, 12, 13);
    }
    return true;
}

static void uvria_diz_o_melhor_do_setor(uvria_letra *texto, bool contratou, int32_t setor)
{
    if (contratou) {
        UVRIA_FRASE(u"%s", uvria_FTSstring(0x237));
        return;
    }
    uvria_Ficha_16 melhor;
    if (uvria_CTeamManagement_GetBestPlayer_setor(uvria_CSeason_GetTeamManagement(), &melhor, setor)) {
        int32_t nota = uvria_PU_GetPlayerRating_ficha(&melhor);
        const uvria_letra *atual = uvria_FTSstring(0x8b0);
        UVRIA_FRASE(u"%s %s: %s (%i)", atual, uvria_FTSstring(0x532), melhor.nomes[1], nota);
    } else {
        const uvria_letra *atual = uvria_FTSstring(0x8b0), *do_time = uvria_FTSstring(0x532);
        UVRIA_FRASE(u"%s %s: %s", atual, do_time, uvria_FTSstring(0x717));
    }
}

/* _ZN7CSeason27GetMonthlyObjectiveProgressEPwP17TMonthlyObjective @00346a08 : o andamento do objetivo do mês, para a tela. O tipo 11 não escreve nada
*/
void uvria_CSeason_GetMonthlyObjectiveProgress(uvria_letra *texto, const uvria_TObjetivoCarreira *objetivo)
{
    const uvria_CSeasonMonthlyInfo *mes = uvria_CSeason_GetMonthlyInfo();
    int32_t frase, valor;
    switch (objetivo->tipo) {
    case 0: frase = 0x26d; valor = mes->gols_feitos; break;
    case 1: frase = 0x39e; valor = mes->amarelos; break;
    case 2: case 7: frase = 0x26e; valor = mes->gols_sofridos; break;
    case 3: case 4: {
        const uvria_letra *treinos = uvria_FTSstring(0x229);
        UVRIA_FRASE(u"%s %s: %i", treinos, uvria_FTSstring(0x237), objetivo->tipo == 3 ? mes->treinos_time : mes->treinos_individuais);
        return;
    }
    case 5: frase = 0x68d; valor = mes->contratacoes; break;
    case 6:
        if (mes->treinadores >= objetivo->alvo) {
            UVRIA_FRASE(u"%s", uvria_FTSstring(0x237));
            return;
        }
        frase = 0xa51; valor = mes->treinadores; break;
    case 8: frase = 0x26a; valor = mes->vitorias; break;
    case 9: uvria_diz_o_melhor_do_setor(texto, mes->contratou_goleiro, 0); return;
    case 10: uvria_diz_o_melhor_do_setor(texto, mes->contratou_zagueiro, 1); return;
    case 12:
        if (mes->renovou_contrato) UVRIA_FRASE(u"%s", uvria_FTSstring(0x237));
        else UVRIA_FRASE(u"");
        return;
    case 13: frase = 0x39d; valor = mes->vermelhos; break;
    case 14: frase = 0x26c; valor = mes->derrotas; break;
    case 15: uvria_diz_o_melhor_do_setor(texto, mes->contratou_meia, 2); return;
    case 16: uvria_diz_o_melhor_do_setor(texto, mes->contratou_atacante, 3); return;
    case 17:
        if (mes->investiu_no_clube) UVRIA_FRASE(u"%s", uvria_FTSstring(0x237));
        else {
            const uvria_letra *investido = uvria_FTSstring(0x89e);
            UVRIA_FRASE(u"%s: %s", investido, uvria_FESU_GetMoneyString(0, -1, -1, -1, true));
        }
        return;
    default: return;
    }
    UVRIA_FRASE(u"%s: %i", uvria_FTSstring(frase), valor);
}

/* a liga ou, na carreira de seleção, as eliminatórias ou a fase final; -1 = nada neste ano */
static int32_t uvria_torneio_principal(void)
{
    if (!uvria_CSeason_GetIsInternational()) return UVRIA_LIGA_16;
    if (!uvria_CSeason_GetSpecificTournamentExists(UVRIA_SELECAO_ELIMINATORIAS) && !uvria_CSeason_GetSpecificTournamentExists(UVRIA_SELECAO_FINAIS)) return -1;
    return uvria_CSeason_GetHasQualifiers() ? UVRIA_SELECAO_ELIMINATORIAS : UVRIA_SELECAO_FINAIS;
}
/* se o turno do evento (o sorteio do mata-mata, por exemplo) já chegou; também vale quando ele não está no calendário */
static bool uvria_ja_passou_o_evento(int32_t evento)
{
    int32_t atual = uvria_CSeason_GetCurrentTurn();
    const uvria_CSeasonSchedule *calendario = uvria_CSeason_GetSchedule();
    for (int i = 0; i < UVRIA_TURNOS; i++)
        if (uvria_CSeasonSchedule_GetTurnInfo(calendario, i)->evento == evento) return i <= atual;
    return atual >= -1;
}
static void uvria_diz_a_fase(uvria_letra *texto, const uvria_CTournament *t)
{
    const uvria_letra *fase = uvria_FTSstring(0x83b);
    UVRIA_FRASE(u"%s: %s", fase, uvria_CTournament_GetRoundStringFromRound(t, uvria_CTournament_GetCurRound(t), false));
}
static void uvria_diz_a_situacao(uvria_letra *texto, const uvria_CTournament *t)
{
    bool joga = uvria_CTournament_IsTeamInTournament(t, uvria_CSeason_GetUserTeamID());
    if (joga && !uvria_CTournament_DidTeamWin(t, uvria_CSeason_GetUserTeamID())) {
        uvria_diz_a_fase(texto, t);
        return;
    }
    const uvria_letra *formato = uvria_FTSstring(joga ? 0x129 : 0x12e);
    UVRIA_FRASE(formato, uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(t), false));
}

/* _ZN7CSeason26GetSeasonObjectiveProgressEPwP16TSeasonObjective @00345db4 : o andamento do objetivo da temporada, para a tela. Guarda: time fora da tabela
*/
void uvria_CSeason_GetSeasonObjectiveProgress(uvria_letra *texto, const uvria_TObjetivoCarreira *objetivo)
{
    int32_t qual = uvria_torneio_principal();
    if (qual < 0) {
        UVRIA_FRASE(u"%s", uvria_FTSstring(0x548));
        return;
    }
    const uvria_CTournament *liga = uvria_CSeason_GetSpecificTournament(qual);
    (void)uvria_CTournament_GetRules(liga);
    (void)uvria_CTournament_IsOver(liga);
    int32_t lugar = uvria_CTournament_GetTeamLeaguePos(liga, uvria_CSeason_GetUserTeamID());
    (void)uvria_CTournament_GetNumStartingTeams(liga);
    const uvria_LinhaDaTabela_16 *linha = uvria_CTournament_GetTeamLeagueTableEntry(liga, uvria_CSeason_GetUserTeamID());
    const uvria_CTournament *copa = uvria_CSeason_GetSpecificTournament_partida(2);
    const uvria_CTournament *grupos = uvria_CSeason_GetSpecificTournament_partida(4), *grupos_b = uvria_CSeason_GetSpecificTournament_partida(8);
    const uvria_CTournament *mata = uvria_CSeason_GetSpecificTournament_partida(0x10), *mata_b = uvria_CSeason_GetSpecificTournament_partida(0x20);
    (void)uvria_CSeason_GetSpecificTournament_partida(0x2000);
    int32_t frase, valor;
    switch (objetivo->tipo) {
    case UVRIA_CLASSIFICAR_CONTINENTAL: case UVRIA_FASE_CONTINENTAL:
        if (uvria_ja_passou_o_evento(5)) uvria_diz_a_situacao(texto, mata);
        else uvria_diz_a_fase(texto, grupos);
        return;
    case UVRIA_CLASSIFICAR_CONTINENTAL_B: case UVRIA_FASE_CONTINENTAL_B:
        if (uvria_ja_passou_o_evento(6)) uvria_diz_a_situacao(texto, mata_b);
        else uvria_diz_a_fase(texto, grupos_b);
        return;
    case UVRIA_VENCER_LIGA: case UVRIA_LUGAR_NA_LIGA: case UVRIA_SUBIR: case UVRIA_NAO_CAIR: {
        if (uvria_CTournament_HasTeamAlreadyWon(liga, uvria_CSeason_GetUserTeamID())) {
            const uvria_letra *formato = uvria_FTSstring(0x129);
            UVRIA_FRASE(formato, uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(liga), false));
            return;
        }
        const uvria_letra *posicao = uvria_FTSstring(0x66f);
        UVRIA_FRASE(u"%s %s: %i", posicao, uvria_FTSstring(0x19b), lugar + 1);
        return;
    }
    case UVRIA_VENCER_COPA: case UVRIA_FASE_COPA: uvria_diz_a_situacao(texto, copa); return;
    case UVRIA_VITORIAS: frase = 0x26a; valor = linha ? linha->vitorias : 0; break;
    case UVRIA_DERROTAS: frase = 0x26c; valor = linha ? linha->derrotas : 0; break;
    case UVRIA_GOLS_PRO: frase = 0x26d; valor = linha ? linha->gols_pro : 0; break;
    case UVRIA_GOLS_CONTRA: frase = 0x26e; valor = linha ? linha->gols_contra : 0; break;
    default: return;
    }
    UVRIA_FRASE(u"%s: %i", uvria_FTSstring(frase), valor);
}

static void uvria_mostra_o_premio(void)
{
    uvria_FE_bRewardDialogFromFrontend = true;
    uvria_CFEPostMatchRewardDialog_ms_bAllowAdverts = true;
    uvria_CMessageBoxHandler_NewCustomMessageBox(NULL, NULL, uvria_CFEPostMatchRewardDialog_Init, uvria_CFEPostMatchRewardDialog_Shutdown,
        uvria_CFEPostMatchRewardDialog_Render, uvria_CFEPostMatchRewardDialog_Process, NULL, 1, true);
}
static int32_t uvria_se(bool cumpriu, bool perdeu) { return cumpriu ? UVRIA_CUMPRIU : perdeu ? UVRIA_PERDEU : UVRIA_ABERTO; }
/* o que tem limite só se cumpre no fim do mês; o que tem meta só se perde no fim do mês */
static int32_t uvria_situacao_do_mes(const uvria_TObjetivoCarreira *o, const uvria_CSeasonMonthlyInfo *m, bool tem_jogos, bool fim)
{
    int32_t alvo = o->alvo;
    switch (o->tipo) {
    case 0: return uvria_se(m->gols_feitos >= alvo, !tem_jogos);
    case 1: return m->amarelos > alvo ? UVRIA_PERDEU : uvria_se(!tem_jogos, false);
    case 2: return m->gols_sofridos > alvo ? UVRIA_PERDEU : uvria_se(!tem_jogos, false);
    case 3: return uvria_se(m->treinos_time >= alvo, fim);
    case 4: return uvria_se(m->treinos_individuais >= alvo, fim);
    case 5: return uvria_se(m->contratacoes >= alvo, fim);
    case 6: return uvria_se(m->treinadores >= alvo, fim);
    case 7:
        if (uvria_CSeason_GetMonthlyCleanSheets()) return UVRIA_CUMPRIU;
        return uvria_se(false, !tem_jogos && !uvria_CSeason_GetMonthlyCleanSheets());
    case 8: return uvria_se(m->vitorias, !tem_jogos);
    case 9: return uvria_se(m->contratou_goleiro, fim);
    case 10: return uvria_se(m->contratou_zagueiro, fim);
    case 11: return uvria_se(m->ampliou_estadio, fim);
    case 12: return uvria_se(m->renovou_contrato, fim);
    case 13: return tem_jogos ? UVRIA_ABERTO : m->vermelhos ? UVRIA_PERDEU : UVRIA_CUMPRIU;
    case 14: return m->derrotas ? UVRIA_PERDEU : uvria_se(!tem_jogos, false);
    case 15: return uvria_se(m->contratou_meia, fim);
    case 16: return uvria_se(m->contratou_atacante, fim);
    case 17: return uvria_se(m->investiu_no_clube, fim);
    }
    return UVRIA_ABERTO;
}

/* _ZN7CSeason30CheckMonthlyObjectivesCompleteEbbb @00343a00 : vê o que se cumpriu e o que se perdeu, e dá o prêmio
*/
void uvria_CSeason_CheckMonthlyObjectivesComplete(bool fim_do_mes, bool avisar, bool salvar)
{
    const uvria_CSeasonMonthlyInfo *mes = uvria_CSeason_GetMonthlyInfo();
    bool tem_jogos = uvria_CSeason_GetCurMonthHasGamesLeft(avisar);
    for (int i = 0; i < T->objetivos_mensais.quantos; i++) {
        uvria_TObjetivoCarreira *o = &T->objetivos_mensais.itens[i];
        if (o->situacao) continue;
        o->situacao = uvria_situacao_do_mes(o, mes, tem_jogos, fim_do_mes);
        const uvria_letra *nome = uvria_sMonthlyObjectiveFlurryStrings[o->tipo];
        if (o->situacao == UVRIA_CUMPRIU) {
            uvria_CSeasonPerTurnInfo_IncCreditsObjectives(&uvria_MC_tPerTurnInfo, uvria_CConfig_GetVar(0x18 + i));
            uvria_CSeasonPerTurnInfo_IncXPObjectives(&uvria_MC_tPerTurnInfo, uvria_CConfig_GetVar(0x54 + i));
            if (avisar && !uvria_CSeason_GetSimmingSeason() && !uvria_MC_bChangeJobs && !uvria_MC_bSearchJobs) uvria_mostra_o_premio();
            uvria_FootballAnalytics_LogEvent_valor(0x55, false, nome, uvria_aEvents[0x55]);
        } else if (fim_do_mes) uvria_FootballAnalytics_LogEvent_valor(0x56, false, nome, uvria_aEvents[0x56]);
    }
    if (salvar) uvria_CSeason_Save(false, NULL);
}

/* o que a conferência da temporada precisa saber da liga */
typedef struct {
    const uvria_CTournament *torneio;
    const uvria_RegrasDaLiga_16 *regras;
    const uvria_LinhaDaTabela_16 *linha;
    bool acabou;
    int32_t lugar, times;
} uvria_Campanha;
static bool uvria_garantiu(const uvria_Campanha *c, int32_t lugar)
{
    return uvria_CTournament_IsTeamGuaranteedAtLeastThisPosition(c->torneio, uvria_CSeason_GetUserTeamID(), lugar);
}
static bool uvria_nao_alcanca(const uvria_Campanha *c, int32_t lugar)
{
    return uvria_CTournament_IsTeamUnableToReachThisPosition(c->torneio, uvria_CSeason_GetUserTeamID(), lugar);
}
static bool uvria_usuario_joga(const uvria_CTournament *t) { return uvria_CTournament_IsTeamInTournament(t, uvria_CSeason_GetUserTeamID()); }
static bool uvria_usuario_venceu(const uvria_CTournament *t) { return uvria_CTournament_DidTeamWin(t, uvria_CSeason_GetUserTeamID()); }
/* chegar ao lugar pedido: na tabela final ou, antes dela, quando já é certo ou já é impossível */
static int32_t uvria_situacao_do_lugar(const uvria_Campanha *c, int32_t lugar)
{
    if (c->acabou) return c->lugar <= lugar ? UVRIA_CUMPRIU : UVRIA_PERDEU;
    if (uvria_garantiu(c, lugar)) return UVRIA_CUMPRIU;
    return uvria_nao_alcanca(c, lugar) ? UVRIA_PERDEU : UVRIA_ABERTO;
}
static int32_t uvria_situacao_do_acesso(const uvria_Campanha *c)
{
    int32_t ultimo = c->regras->vagas - 1, situacao = uvria_situacao_do_lugar(c, ultimo);
    if (situacao != UVRIA_PERDEU) return situacao;
    const uvria_CTournament *playoff = uvria_CSeason_GetSpecificTournament(UVRIA_PLAYOFF_16);
    if (!playoff) return UVRIA_PERDEU;
    if (!c->acabou) return uvria_nao_alcanca(c, ultimo + c->regras->repescagem) ? UVRIA_PERDEU : UVRIA_ABERTO;
    bool perdeu = c->lugar > ultimo + c->regras->repescagem;
    if (uvria_CTournament_HasStarted(playoff) && !uvria_usuario_joga(playoff)) perdeu = true;
    return uvria_se(uvria_CTournament_IsOver(playoff) && uvria_usuario_venceu(playoff), perdeu);
}
static int32_t uvria_situacao_na_temporada(const uvria_TObjetivoCarreira *o, const uvria_Campanha *c, bool acabou_continental, bool acabou_continental_b, bool acabou_copa)
{
    const uvria_CTournament *copa = T->torneios[UVRIA_COPA_16];
    const uvria_LinhaDaTabela_16 *l = c->linha;
    switch (o->tipo) {
    case UVRIA_CLASSIFICAR_CONTINENTAL: case UVRIA_CLASSIFICAR_CONTINENTAL_B: {
        bool b = o->tipo == UVRIA_CLASSIFICAR_CONTINENTAL_B;
        const uvria_CTournament *mata = T->torneios[b ? UVRIA_CONTINENTAL_B_16 : UVRIA_CONTINENTAL_16];
        bool venceu = (b ? acabou_continental_b : acabou_continental) && uvria_usuario_venceu(mata);
        if (uvria_ja_passou_o_evento(b ? 6 : 5) && !uvria_usuario_joga(mata)) return UVRIA_PERDEU;
        return venceu ? UVRIA_CUMPRIU : UVRIA_ABERTO;
    }
    case UVRIA_FASE_CONTINENTAL: case UVRIA_FASE_CONTINENTAL_B: {
        bool b = o->tipo == UVRIA_FASE_CONTINENTAL_B;
        const uvria_CTournament *mata = T->torneios[b ? UVRIA_CONTINENTAL_B_16 : UVRIA_CONTINENTAL_16];
        if (!uvria_CTournament_IsOver(T->torneios[b ? UVRIA_TORNEIO_2_16 : UVRIA_SUPERCOPA_16]) || !uvria_ja_passou_o_evento(b ? 6 : 5)) return UVRIA_ABERTO;
        if (!uvria_usuario_joga(mata)) return UVRIA_PERDEU;
        return uvria_CTournament_GetCurRound(mata) >= o->alvo ? UVRIA_CUMPRIU : UVRIA_ABERTO;
    }
    case UVRIA_VENCER_LIGA: return c->acabou ? uvria_se(c->lugar == 0, true) : UVRIA_ABERTO;
    case UVRIA_LUGAR_NA_LIGA: return uvria_situacao_do_lugar(c, o->alvo);
    case UVRIA_SUBIR: return uvria_situacao_do_acesso(c);
    case UVRIA_NAO_CAIR: return uvria_situacao_do_lugar(c, (c->acabou ? c->times : uvria_CTournament_GetNumStartingTeams(c->torneio)) - c->regras->rebaixam - 1);
    case UVRIA_VENCER_COPA: {
        bool venceu = acabou_copa && uvria_usuario_venceu(copa);
        return uvria_usuario_joga(copa) ? uvria_se(venceu, false) : UVRIA_PERDEU;
    }
    case UVRIA_FASE_COPA:
        if (uvria_CTournament_IsOver(copa)) return UVRIA_ABERTO;
        if (!uvria_usuario_joga(copa)) return UVRIA_PERDEU;
        return uvria_CTournament_GetCurRound(copa) >= o->alvo ? UVRIA_CUMPRIU : UVRIA_ABERTO;
    }
    if (!l) return UVRIA_ABERTO;
    switch (o->tipo) {
    case UVRIA_VITORIAS: return uvria_se(l->vitorias >= o->alvo, c->acabou);
    case UVRIA_DERROTAS: return l->derrotas > o->alvo + 1 ? UVRIA_PERDEU : uvria_se(c->acabou && l->derrotas <= o->alvo, false);
    case UVRIA_GOLS_PRO: return uvria_se(l->gols_pro > o->alvo, c->acabou && l->gols_pro < o->alvo);
    case UVRIA_GOLS_CONTRA: return l->gols_contra > o->alvo ? UVRIA_PERDEU : uvria_se(c->acabou, false);
    }
    return UVRIA_ABERTO;
}

/* _ZN7CSeason29CheckSeasonObjectivesCompleteEbb @00345160 : defeitos da original: o de gols só se cumpre passando da meta, e o de derrotas perdoa uma a mais e fica em aberto nela. Guarda: time fora da tabela
*/
void uvria_CSeason_CheckSeasonObjectivesComplete(bool premiar, bool salvar)
{
    int32_t qual = uvria_torneio_principal();
    if (qual < 0) return;
    uvria_Campanha c;
    c.torneio = uvria_CSeason_GetSpecificTournament(qual);
    c.regras = uvria_CTournament_GetRules(c.torneio);
    c.acabou = uvria_CTournament_IsOver(c.torneio);
    c.lugar = uvria_CTournament_GetTeamLeaguePos(c.torneio, uvria_CSeason_GetUserTeamID());
    c.times = uvria_CTournament_GetNumStartingTeams(c.torneio);
    c.linha = uvria_CTournament_GetTeamLeagueTableEntry(c.torneio, uvria_CSeason_GetUserTeamID());
    static const uint8_t uvria_ordem[6] = {UVRIA_COPA_16, UVRIA_SUPERCOPA_16, UVRIA_TORNEIO_2_16, UVRIA_CONTINENTAL_16, UVRIA_CONTINENTAL_B_16, UVRIA_ELIMINATORIAS_16};
    bool acabou[UVRIA_TIPOS_DE_TORNEIO_16] = {false};
    for (int i = 0; i < 6; i++) {
        const uvria_CTournament *t = T->torneios[uvria_ordem[i]];
        if (t) acabou[uvria_ordem[i]] = uvria_CTournament_IsOver(t);
    }
    for (int i = 0; i < T->objetivos.quantos; i++) {
        uvria_TObjetivoCarreira *o = &T->objetivos.itens[i];
        if (!o->situacao) o->situacao = uvria_situacao_na_temporada(o, &c, acabou[UVRIA_CONTINENTAL_16], acabou[UVRIA_CONTINENTAL_B_16], acabou[UVRIA_COPA_16]);
    }
    if (premiar && !uvria_CSeason_GetAwardedEndOfSeasonCreditsXP()) {
        uvria_CSeason_SetAwardedEndOfSeasonCreditsXP(true);
        uvria_CSeason_Save(false, NULL);
        bool ganhou = false;
        for (int i = 0; i < T->objetivos.quantos; i++) {
            const uvria_TObjetivoCarreira *o = &T->objetivos.itens[i];
            bool cumpriu = o->situacao == UVRIA_CUMPRIU;
            if (cumpriu) {
                uvria_CSeasonPerTurnInfo_IncCreditsObjectives(&uvria_MC_tPerTurnInfo, uvria_CConfig_GetVar(0x17));
                uvria_CSeasonPerTurnInfo_IncXPObjectives(&uvria_MC_tPerTurnInfo, uvria_CConfig_GetVar(0x53));
                ganhou = true;
            }
            int32_t evento = cumpriu ? 0x57 : 0x58;
            uvria_FootballAnalytics_LogEvent_valor(evento, false, uvria_sSeasonObjectiveFlurryStrings[o->tipo], uvria_aEvents[evento]);
        }
        if (ganhou) uvria_mostra_o_premio();
    }
    if (salvar) uvria_CSeason_Save(false, NULL);
}
