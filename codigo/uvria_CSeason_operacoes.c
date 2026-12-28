/* Temporada: operacoes. */
#include "uvria_CSeason.h"
#include <stdarg.h>
typedef struct { uint32_t dados[1015]; } uvria_ConfigCapacidade;
typedef struct { uint8_t desconhecido_0[0x2c]; uint8_t contrato; uint8_t desconhecido_2d[3]; int32_t salario; uint8_t desconhecido_34, emprestado; uint8_t desconhecido_36[10]; } uvria_EstadoContrato;
UVRIA_LAYOUT_FIXO(uvria_EstadoContrato, salario, 0x30);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_Z21MCU_MatchTypeHasGames18EScheduleMatchType) extern bool uvria_MCU_MatchTypeHasGames(uint32_t jogos);
UVRIA_JOGO(_Z16MCU_GetMatchType16ETournamentIndex) extern uint32_t uvria_MCU_GetMatchType(int32_t torneio);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *gestao);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *lista);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_EstadoContrato *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *gestao, int32_t id);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb) extern void uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_EstadioTemporada *estadio, uvria_ConfigCapacidade *config, bool futuro);
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_ConfigCapacidade *config);
UVRIA_JOGO(_ZN11CCompEmails8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwSt9__va_list) extern void uvria_CCompEmails_NewEmail(uvria_CCompEmails *emails, int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, va_list argumentos);
UVRIA_JOGO(_ZN7CSeason12ProcessLoansEv) extern void uvria_CSeason_ProcessLoans(void);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *torneio);

/* _ZN7CSeason20GetHealPlayerCreditsEii @0033646c
*/
int32_t uvria_CSeason_GetHealPlayerCredits(int32_t lesao, int32_t energia)
{
    if (lesao > 0) return (uint32_t)lesao * (uint32_t)uvria_CConfig_GetVar(147);
    float falta = (37500.0f - (float)energia) / 37500.0f;
    float peso = uvria_XMATH_ClampFloat(falta + falta, 0.0f, 1.0f);
    return (int32_t)(peso * (float)uvria_CConfig_GetVar(147));
}

/* _ZN7CSeason19GetTurnHasUserMatchEiRb @0032b338
*/
bool uvria_CSeason_GetTurnHasUserMatch(int32_t turno, bool *oficial)
{
    uint32_t jogos = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, turno)->jogos;
    *oficial = !(jogos & 4096u);
    return uvria_MCU_MatchTypeHasGames(jogos) && (uvria_temporada->competicoes_atuais & jogos);
}

/* _ZN7CSeason11GetWageBillEv @00334660
*/
int32_t uvria_CSeason_GetWageBill(void)
{
    uvria_CTeamManagement *gestao = &uvria_temporada->gestao;
    int32_t n = uvria_CTeamLineup_GetNumPlayers(uvria_CTeamManagement_GetLineup(gestao));
    uint32_t total = 0;
    for (int32_t i=0; i<n; ++i) {
        int32_t id = uvria_CTeamLineup_GetID(uvria_CTeamManagement_GetLineup(gestao), i);
        uvria_EstadoContrato *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(gestao, id);
        if (estado) total += estado->salario;
    }
    return (int32_t)total;
}

/* _ZN7CSeason18GetStadiumCapacityEb @00333ad8 */
int32_t uvria_CSeason_GetStadiumCapacity(bool futuro)
{
    uvria_ConfigCapacidade config;
    uvria_TSeasonStadiumInfo_GetEnvConfig(&uvria_temporada->estadio, &config, futuro);
    return uvria_CGfxEnv_GetStadiumCapacity(&config);
}

/* _ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz @0032269c
*/
void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...)
{
    if (uvria_temporada && uvria_temporada->modo_tecnico && uvria_temporada->emails) {
        va_list argumentos;
        va_start(argumentos, texto);
        uvria_CCompEmails_NewEmail(uvria_temporada->emails, tipo, remetente, prioridade, texto, argumentos);
        va_end(argumentos);
    }
}

/* _ZN7CSeason38GetSpecificTournamentNextTurnMatchInfoE16ETournamentIndexR17TScheduleTurnInfoRi @0032b08c
*/
bool uvria_CSeason_GetSpecificTournamentNextTurnMatchInfo(int32_t torneio, uvria_TTurnInfo *partida, int32_t *encontrado)
{
    uint32_t tipo = uvria_MCU_GetMatchType(torneio);
    int32_t turno = uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    do {
        *partida = *uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, turno);
        if (partida->jogos == tipo) { *encontrado = turno; return true; }
    } while (++turno != UVRIA_TURNOS);
    return false;
}

/* _ZN7CSeason16ProcessContractsEv @0032bcd8
*/
void uvria_CSeason_ProcessContracts(void)
{
    uvria_CSeason_ProcessLoans();
    uvria_CTeamManagement *gestao = &uvria_temporada->gestao;
    uvria_CTeamLineup *lista = uvria_CTeamManagement_GetLineup(gestao);
    int32_t n = uvria_CTeamLineup_GetNumPlayers(lista);
    for (int32_t i=0; i<n; ++i) {
        int32_t id = uvria_CTeamLineup_GetID(lista, i);
        uvria_EstadoContrato *jogador = uvria_CTeamManagement_GetSeasonPlayerStateByID(gestao, id);
        if (!jogador->emprestado) {
            if (!jogador->contrato) jogador->contrato = 1;
            --jogador->contrato;
        }
    }
}

/* _ZN7CSeason24StadiumUnderConstructionEv @00336800
*/
bool uvria_CSeason_StadiumUnderConstruction(void)
{
    for (int32_t i=0; i<8; ++i)
        if (uvria_temporada->obras[i] > 0) return true;
    return false;
}

/* _ZN7CSeason38GetSpecificTournamentPrevTurnMatchInfoE16ETournamentIndexR17TScheduleTurnInfoRi @00336ecc
*/
bool uvria_CSeason_GetSpecificTournamentPrevTurnMatchInfo(int32_t torneio, uvria_TTurnInfo *partida, int32_t *encontrado)
{
    int32_t turno = uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    uint32_t tipo = uvria_MCU_GetMatchType(torneio);
    while (turno > 0) {
        --turno;
        if (uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, turno)->jogos == tipo) {
            *partida = *uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, turno);
            *encontrado = turno;
            return true;
        }
    }
    return false;
}

/* _ZN7CSeason25GetTurnCouldHaveUserMatchEi @0032b654
*/
bool uvria_CSeason_GetTurnCouldHaveUserMatch(int32_t turno)
{
    uint32_t jogos = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, turno)->jogos;
    if (!uvria_MCU_MatchTypeHasGames(jogos)) return false;
    uint32_t mascara = uvria_temporada->competicoes_atuais;
    mascara |= (mascara & 12u) << 2;
    if (uvria_temporada->torneios[0]) {
        int32_t id = uvria_CTournament_GetID(uvria_temporada->torneios[0]);
        if (id == 24) mascara |= 0xc00u;
        else if (id == 4) mascara |= 0x100u;
    }
    return (mascara & jogos) != 0;
}
