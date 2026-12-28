/* Temporada: semana. */
#include "uvria_CSeason.h"
typedef struct { uint8_t desconhecido_0[0x20]; int32_t copa; uint8_t desconhecido_24[0x14]; } uvria_EdicaoCopa;
typedef struct { uvria_EdicaoCopa edicoes[4]; uint8_t desconhecido_e0[0x204]; } uvria_InfoCopas;
typedef struct { uint8_t desconhecido_0[0x10c]; int32_t pais; } uvria_AgenteClube;
typedef struct { uint32_t dados[256]; } uvria_OfertaEmprego;
typedef struct { bool do_usuario; int32_t origem,destino,jogador,preco; uint8_t semana,ano,janela; } uvria_TransacaoJogador;
typedef struct { uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam casa,fora; uint8_t desconhecido_4a30[0x4afc + UVRIA_PONTEIROS(67)]; } uvria_TGamePartida;
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoCopas uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(dado_0061d6a0) extern const int32_t uvria_copas[5];
UVRIA_JOGO(MC_tJobOfferInfo) extern uvria_OfertaEmprego uvria_oferta;
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(tGame) extern uvria_TGamePartida uvria_tGame;
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_Z21MCU_MatchTypeHasGames18EScheduleMatchType) extern bool uvria_MCU_MatchTypeHasGames(uint32_t jogos);
UVRIA_JOGO(_ZN15CSeasonSchedule12IncTurnBasicEv) extern void uvria_CSeasonSchedule_IncTurnBasic(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN12CCompFinance10GetBalanceEv) extern int32_t uvria_CCompFinance_GetBalance(const uvria_CCompFinance *financas);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament9GetWinnerEv) extern int32_t uvria_CTournament_GetWinner(void *torneio);
UVRIA_JOGO(_ZN9CDataBase16IsTeamManageableEib) extern bool uvria_CDataBase_IsTeamManageable(int32_t time,bool classicos);
UVRIA_JOGO(_ZN9CDataBase32IsTeamExcludedFromExhibitionModeEi) extern bool uvria_CDataBase_IsTeamExcludedFromExhibitionMode(int32_t time);
UVRIA_JOGO(_ZN11CCompAgents11GetCurAgentEv) extern uvria_AgenteClube *uvria_CCompAgents_GetCurAgent(void *agentes);
UVRIA_JOGO(_ZN10TAgentInfo9IsNeutralEv) extern bool uvria_TAgentInfo_IsNeutral(uvria_AgenteClube *agente);
UVRIA_JOGO(_Z26MCU_GetSeasonIDFromCountry8ECountry) extern int32_t uvria_MCU_GetSeasonIDFromCountry(int32_t pais);
UVRIA_JOGO(_ZN11CTournament15GetNumGamesLeftEiRiS0_) extern void uvria_CTournament_GetNumGamesLeft(void *torneio,int32_t time,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_ZN12CCompFinance21GetWeeklyRunningCostsEb) extern int32_t uvria_CCompFinance_GetWeeklyRunningCosts(uvria_CCompFinance *financas,bool obras);
UVRIA_JOGO(_ZN7CSeason11GetWageBillEv) extern int32_t uvria_CSeason_GetWageBill(void);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN11CTournament12GetCupFinishEi) extern int32_t uvria_CTournament_GetCupFinish(void *torneio,int32_t rodada);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida,const char *nome);
UVRIA_JOGO(_ZN7CSeason28JobOfferFindValidRatingRangeEiRiS0_) extern void uvria_CSeason_JobOfferFindValidRatingRange(uvria_CSeason *este,int32_t time,int32_t *minima,int32_t *maxima);
UVRIA_JOGO(_ZN7CSeason23JobOfferFindValidSeasonEiiiR9ESeasonIDRi) extern void uvria_CSeason_JobOfferFindValidSeason(uvria_CSeason *este,int32_t time,int32_t minima,int32_t maxima,int32_t *temporada,int32_t *liga);
UVRIA_JOGO(_ZN7CSeason21JobOfferFindValidTeamEi9ESeasonIDiiiR13TJobOfferInfo) extern void uvria_CSeason_JobOfferFindValidTeam(uvria_CSeason *este,int32_t time,int32_t temporada,int32_t liga,int32_t minima,int32_t maxima,uvria_OfertaEmprego *oferta);
UVRIA_JOGO(_ZN7CSeason21JobOfferFindExtraInfoER13TJobOfferInfo) extern void uvria_CSeason_JobOfferFindExtraInfo(uvria_OfertaEmprego *oferta);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(uint32_t jogos);
UVRIA_JOGO(_ZN11CTournament14GetTeamFixtureEiibRiS0_) extern bool uvria_CTournament_GetTeamFixture(void *torneio,int32_t rodada,int32_t time,bool volta,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_ZN16CTransferHistory11NewTransferEP25TSeasonPlayerTransferInfo) extern void uvria_CTransferHistory_NewTransfer(void *historico,uvria_TransacaoJogador *ficha);
UVRIA_JOGO(_ZN7CSeason23UpdateStatsRemovePlayerEiibb) extern void uvria_CSeason_UpdateStatsRemovePlayer(int32_t time,int32_t jogador,bool atualizar,bool transferencia);
UVRIA_JOGO(_ZN7CSeason20UpdateStatsAddPlayerEiibb) extern void uvria_CSeason_UpdateStatsAddPlayer(int32_t time,int32_t jogador,bool atualizar,bool transferencia);
UVRIA_JOGO(_Z17MCU_GetIsCupMatch18EScheduleMatchType) extern bool uvria_MCU_GetIsCupMatch(uint32_t jogos);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(uvria_CTeam *time);
UVRIA_JOGO(_ZN15CTeamManagement9GetTeamIDEv) extern int32_t uvria_CTeamManagement_GetTeamID(const uvria_CTeamManagement *gestao);
UVRIA_JOGO(_ZN5CTeam16ProcessPostMatchEv) extern void uvria_CTeam_ProcessPostMatch(uvria_CTeam *time);
UVRIA_JOGO(_ZN15CTeamManagement16CopyPlayerStatesEPS_) extern void uvria_CTeamManagement_CopyPlayerStates(uvria_CTeamManagement *destino,uvria_CTeamManagement *origem);
UVRIA_JOGO(_ZN11CTournament17GetCurTeamFixtureEiRiS0_) extern bool uvria_CTournament_GetCurTeamFixture(void *torneio,int32_t time,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);

/* _ZN7CSeason23GetDomCupIDFromSeasonIDE9ESeasonID @00330724 */
int32_t uvria_CSeason_GetDomCupIDFromSeasonID(int32_t temporada)
{
    if (temporada < 9) {
        uint32_t edicao = (uvria_temporada->temporadas + uvria_temporada->ano_inicial) & 3u;
        return uvria_MC_tSeasonInfo[temporada].edicoes[edicao].copa;
    }
    if (temporada >= 14) return -1;
    return uvria_copas[temporada-9];
}

/* _ZN7CSeason21GetPrevActiveUserTurnEv @00336018 */
int32_t uvria_CSeason_GetPrevActiveUserTurn(void)
{
    int32_t turno = uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    for (;;) {
        uint32_t jogos = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, --turno)->jogos;
        if (jogos && (uvria_temporada->competicoes_totais & jogos)) return turno;
    }
}

/* _ZN7CSeason17GetInitialBalanceEv @0032040c */
int32_t uvria_CSeason_GetInitialBalance(void)
{
    uint32_t jogos;
    do {
        uvria_CSeasonSchedule_IncTurnBasic(&uvria_temporada->calendario);
        jogos = uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos;
    } while (!(uvria_temporada->competicoes_atuais & jogos));
    if (!uvria_temporada || !uvria_temporada->modo_tecnico) return 0;
    uint32_t id = (uint32_t)uvria_temporada->temporada;
    if (id < 20 && ((0x7fe00u >> id) & 1u)) return 0;
    return uvria_CCompFinance_GetBalance(uvria_temporada->financas);
}

/* _ZN7CSeason34CalculateContSuperCupQualificationERbRi @0032d618 */
void uvria_CSeason_CalculateContSuperCupQualification(uvria_CSeason *este, bool *classificado, int32_t *adversario)
{
    *classificado = false;
    *adversario = -2;
    if (!este->torneios[4] && !este->torneios[5]) return;
    if (este->torneios[4] && uvria_CTournament_DidTeamWin(este->torneios[4],este->time_do_usuario)) {
        *classificado = true;
        *adversario = uvria_CTournament_GetWinner(este->torneios[5]);
    }
    if (este->torneios[5] && uvria_CTournament_DidTeamWin(este->torneios[5],este->time_do_usuario)) {
        *classificado = true;
        *adversario = uvria_CTournament_GetWinner(este->torneios[4]);
    }
}

/* _ZN7CSeason19JobOfferIsValidTeamEi9ESeasonIDi @00339f70 */
bool uvria_CSeason_JobOfferIsValidTeam(uvria_CSeason *este, int32_t atual, int32_t temporada, int32_t candidato)
{
    (void)este;
    if (!uvria_CDataBase_IsTeamManageable(candidato, false)) return false;
    bool excluido = uvria_CDataBase_IsTeamExcludedFromExhibitionMode(candidato);
    if (candidato == atual || excluido) return false;
    uvria_AgenteClube *agente = uvria_CCompAgents_GetCurAgent(uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->agentes : NULL);
    if (!agente || uvria_TAgentInfo_IsNeutral(agente)) return true;
    return uvria_MCU_GetSeasonIDFromCountry(agente->pais) == temporada;
}

/* _ZN7CSeason25GetSeasonRemainingExpenseE12EExpenseType @00334b28 */
int32_t uvria_CSeason_GetSeasonRemainingExpense(int32_t despesa)
{
    int32_t turno = uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    int32_t em_casa, fora;
    uvria_CTournament_GetNumGamesLeft(uvria_temporada->torneios[0], uvria_temporada->time_do_usuario, &em_casa, &fora);
    if (105u - (uint32_t)turno <= 2u) return 0;
    if (despesa == 4) {
        int32_t custo = uvria_CCompFinance_GetWeeklyRunningCosts(uvria_temporada->financas, true);
        return (int32_t)((uint32_t)custo * (uint32_t)em_casa) / 4;
    }
    if (!despesa) return (uint32_t)uvria_CSeason_GetWageBill() * ((104 - turno) / 2);
    return 0;
}

/* _ZN7CSeason24SetTournamentFinishRoundE18EScheduleMatchType @00331bdc */
void uvria_CSeason_SetTournamentFinishRound(int32_t jogos)
{
    void *torneio;
    if (jogos == 32) torneio = uvria_temporada->torneios[5];
    else if (jogos == 16) torneio = uvria_temporada->torneios[4];
    else if (jogos == 2) torneio = uvria_temporada->torneios[3];
    else return;
    int32_t rodada = uvria_CTournament_GetCurRound(torneio);
    int32_t fase = uvria_CTournament_GetCupFinish(torneio, rodada-1);
    if (jogos == 32) uvria_temporada->ultima_fase_continental_b = fase;
    else if (jogos == 16) uvria_temporada->ultima_fase_continental = fase;
    else uvria_temporada->ultima_fase_copa = fase;
}

/* _ZN7CSeason16GenerateJobOfferEv @003370e0 */
void uvria_CSeason_GenerateJobOffer(void)
{
    uvria_CSeason_Save(false, NULL);
    int32_t time = uvria_temporada->time_do_usuario;
    int32_t minima=-1, maxima=-1;
    uvria_CSeason_JobOfferFindValidRatingRange(uvria_temporada,time,&minima,&maxima);
    int32_t temporada=-1, liga=-1;
    uvria_CSeason_JobOfferFindValidSeason(uvria_temporada,time,minima,maxima,&temporada,&liga);
    uvria_CSeason_JobOfferFindValidTeam(uvria_temporada,time,temporada,liga,minima,maxima,&uvria_oferta);
    uvria_MC_bSearchJobs=true;
    uvria_CSeason_JobOfferFindExtraInfo(&uvria_oferta);
    uvria_MC_bSearchJobs=false;
}

/* _ZN7CSeason18GetTurnTeamFixtureEiiRiS0_S0_ @0032bb88 */
bool uvria_CSeason_GetTurnTeamFixture(int32_t time, int32_t turno, int32_t *rodada, int32_t *casa, int32_t *fora)
{
    *rodada = -1;
    uvria_TTurnInfo *info = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno);
    uint32_t tipo = info->jogos;
    int32_t fase = info->desconhecido_4;
    for (int32_t i=0; i<=turno; ++i) {
        info = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,i);
        if (tipo == info->jogos && info->desconhecido_4 != 2) ++*rodada;
    }
    void *torneio = uvria_CSeason_GetSpecificTournament_partida(tipo);
    return uvria_CTournament_GetTeamFixture(torneio,*rodada,time,fase == 2,casa,fora);
}

/* _ZN7CSeason11NewTransferEiiiib @00334008 */
void uvria_CSeason_NewTransfer(int32_t jogador, int32_t origem, int32_t destino, int32_t preco, bool atualizar)
{
    uvria_TransacaoJogador ficha; __builtin_memset(&ficha, 0, sizeof ficha);
    ficha.do_usuario = uvria_temporada->time_do_usuario == destino || uvria_temporada->time_do_usuario == origem;
    ficha.semana = (uint8_t)(uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario) / 2);
    ficha.ano = uvria_temporada->temporadas;
    ficha.janela = uvria_temporada->janela.indice;
    ficha.origem = origem; ficha.destino = destino; ficha.jogador = jogador; ficha.preco = preco;
    uvria_CTransferHistory_NewTransfer(uvria_temporada->historico_transferencias,&ficha);
    uvria_CSeason_UpdateStatsRemovePlayer(origem,jogador,atualizar,true);
    uvria_CSeason_UpdateStatsAddPlayer(destino,jogador,atualizar,true);
}

/* _ZN7CSeason18GetWeekHasCupMatchEiRb @003364e0 */
bool uvria_CSeason_GetWeekHasCupMatch(int32_t turno, bool *participa)
{
    uint32_t a = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno)->jogos;
    uint32_t b = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno ^ 1)->jogos;
    if (!uvria_MCU_GetIsCupMatch(a) && !uvria_MCU_GetIsCupMatch(b)) return false;
    uint32_t competicoes = uvria_temporada->competicoes_atuais;
    *participa = false;
    if (uvria_MCU_GetIsCupMatch(a) && (a & competicoes)) *participa = true;
    if (uvria_MCU_GetIsCupMatch(b) && (b & competicoes)) *participa = true;
    return true;
}

/* _ZN7CSeason23ProcessPostMatchTeamManEv @0032ace8 */
bool uvria_CSeason_ProcessPostMatchTeamMan(void)
{
    uvria_CTeam *casa=&uvria_tGame.casa, *fora=&uvria_tGame.fora, *atual=NULL;
    if (!uvria_CTeam_GetTeamMan(casa) || !uvria_CTeam_GetTeamMan(fora)) return false;
    if (casa->id == uvria_CTeamManagement_GetTeamID(&uvria_temporada->gestao)) atual=casa;
    if (fora->id == uvria_CTeamManagement_GetTeamID(&uvria_temporada->gestao)) atual=fora;
    if (!atual) return false;
    uvria_CTeam_ProcessPostMatch(atual);
    uvria_CTeamManagement_CopyPlayerStates(&uvria_temporada->gestao, uvria_CTeam_GetTeamMan(atual));
    return true;
}

/* _ZN7CSeason24CheckAboutToEnterNewWeekEv @00336f80 */
bool uvria_CSeason_CheckAboutToEnterNewWeek(void)
{
    int32_t turno = uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    if (!(turno & 1)) return true;
    uint32_t jogos = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno)->jogos;
    if (!uvria_MCU_MatchTypeHasGames(jogos) || !(jogos & uvria_temporada->competicoes_atuais)) return true;
    int32_t casa=-2, fora=-2, time=uvria_temporada->time_do_usuario;
    jogos = uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos;
    void *torneio=uvria_CSeason_GetSpecificTournament_partida(jogos);
    if (!uvria_CTournament_GetCurTeamFixture(torneio,time,&casa,&fora)) return true;
    return !uvria_CDataBase_IsTeamIDValid(casa) || !uvria_CDataBase_IsTeamIDValid(fora);
}
