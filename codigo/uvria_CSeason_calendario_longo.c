/* Carreira: calendario_longo. */
#include "uvria_CSeason.h"
typedef struct { uint8_t desconhecido_0[0x4d], suplemento; } uvria_DadosEstadioObra;
typedef struct { uint8_t desconhecido_0[0x24]; uvria_DadosEstadioObra *estadio; } uvria_ModeloObra;
typedef struct { uint8_t desconhecido_0[0x2c88 + UVRIA_PONTEIROS(128)]; int32_t menor,maior; } uvria_TipoSetor;
static const uint8_t uvria_ordem_torneios[14]={0,1,2,3,4,5,8,9,6,7,10,11,12,13};
UVRIA_JOGO(g_iProcessWeekCounter) extern uint32_t uvria_g_iProcessWeekCounter;
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN11CCompAgents11ProcessWeekEb) extern void uvria_CCompAgents_ProcessWeek(void *agentes,bool especial);;
UVRIA_JOGO(_ZN12CCompCoaches11ProcessWeekEb) extern void uvria_CCompCoaches_ProcessWeek(void *treinadores,bool especial);;
UVRIA_JOGO(_ZN11CCompEmails11ProcessWeekE9CDateInfo) extern void uvria_CCompEmails_ProcessWeek(uvria_CCompEmails *emails,uvria_CDateInfo data);;
UVRIA_JOGO(_ZN12CCompFinance11ProcessWeekEv) extern void uvria_CCompFinance_ProcessWeek(uvria_CCompFinance *financas);;
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN7CGfxEnv25GetSectionTypeFromSectionE15EStadiumSection) extern int32_t uvria_CGfxEnv_GetSectionTypeFromSection(uint32_t setor);;
UVRIA_JOGO(_ZN7CGfxEnv18GetSectionTypeInfoE19EStadiumSectionType) extern const uvria_TipoSetor *uvria_CGfxEnv_GetSectionTypeInfo(int32_t tipo);;
UVRIA_JOGO(_ZN7CGfxEnv19GetStadiumModelInfoE15EStadiumSectionPKc) extern const uvria_ModeloObra *uvria_CGfxEnv_GetStadiumModelInfo(uint32_t setor,const char *nome);;
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern const uvria_TLeagueTableEntry *uvria_CLeagueTable_GetLeagueTableEntryByIndex(uvria_CLeagueTable *tabela,int32_t indice);;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN7CSeason23CalculateClubOfTheMonthEv) extern void uvria_CSeason_CalculateClubOfTheMonth(void);;
UVRIA_JOGO(_ZN7CSeason25CalculatePlayerOfTheMonthEv) extern void uvria_CSeason_CalculatePlayerOfTheMonth(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason23CalculateTeamOfTheMonthEv) extern void uvria_CSeason_CalculateTeamOfTheMonth(void);;
UVRIA_JOGO(_ZN7CSeason18GetCurMonthHasGameERiRb) extern bool uvria_CSeason_GetCurMonthHasGame(int32_t *quantos,bool *oficial);
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *janela,int32_t *semanas);
UVRIA_JOGO(_ZN7CSeason20ProcessChairmanLogicEv) extern void uvria_CSeason_ProcessChairmanLogic(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason20SetMonthlyObjectivesEbbb) extern void uvria_CSeason_SetMonthlyObjectives(bool avancar,bool avisar,bool inicial);;
UVRIA_JOGO(_ZN7CSeason27StadiumConstructionCompleteEv) extern void uvria_CSeason_StadiumConstructionComplete(void);;
UVRIA_JOGO(_ZN15CTeamManagement11ProcessWeekEv) extern void uvria_CTeamManagement_ProcessWeek(uvria_CTeamManagement *gestao);;
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(void *torneio);;
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int32_t uvria_CTournament_GetNumRounds(void *torneio);;
UVRIA_JOGO(_ZN11CTournament26GetTeamExpectedFinishIndexEi) extern int32_t uvria_CTournament_GetTeamExpectedFinishIndex(void *torneio,int32_t time);;
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(void *torneio);;
UVRIA_JOGO(_ZN11CTournament18IsTeamInTournamentEi) extern bool uvria_CTournament_IsTeamInTournament(void *torneio,int32_t equipe);;
UVRIA_JOGO(_ZN11CTournament17ResetMonthlyStatsEv) extern void uvria_CTournament_ResetMonthlyStats(void *torneio);;
UVRIA_JOGO(_ZN11CTournament20UpdateStatsAddPlayerEiibb) extern void uvria_CTournament_UpdateStatsAddPlayer(void *torneio,int32_t time,int32_t jogador,bool transferencia,bool atualiza);;
UVRIA_JOGO(_ZN11CTournament23UpdateStatsRemovePlayerEiibb) extern void uvria_CTournament_UpdateStatsRemovePlayer(void *torneio,int32_t time,int32_t jogador,bool transferencia,bool atualiza);;
UVRIA_JOGO(_ZN10CTransfers11ProcessWeekEbii) extern void uvria_CTransfers_ProcessWeek(bool janela,int32_t qual,int32_t semanas);;
UVRIA_JOGO(_ZN24TStadiumConstructionInfo23ProcessConstructionWeekEv) extern bool uvria_TStadiumConstructionInfo_ProcessConstructionWeek(int32_t *obras);;
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t x,int32_t a,int32_t b,int32_t c,int32_t d);;

/* _ZN7CSeason6IsOverEv @00326110 */
bool uvria_CSeason_IsOver(void)
{
    static const uint8_t slots[13]={0,1,2,3,4,5,8,9,6,7,11,12,13};
    for (unsigned i=0;i<13;++i) {
        void *torneio=uvria_temporada->torneios[slots[i]];
        if (torneio && !uvria_CTournament_IsOver(torneio) && uvria_CTournament_IsTeamInTournament(torneio,uvria_temporada->time_do_usuario)) return false;
    }
    return true;
}

/* _ZN7CSeason15JobCanBeOfferedEv @00339d54
*/
bool uvria_CSeason_JobCanBeOffered(void)
{
    if (!uvria_temporada || !uvria_temporada->modo_tecnico) return false;
    uint32_t id=uvria_temporada->temporada;
    uint8_t anos=uvria_temporada->temporadas_no_clube;
    if (id>=20 || !(0x7fe00u & (1u<<id))) {
        void *torneio=uvria_temporada->torneios[0];
        if (!torneio) return false;
        int rodada=uvria_CTournament_GetCurRound(torneio);
        int quarto=uvria_CTournament_GetNumRounds(torneio)/4;
        int marco=3;
        while (marco>=0 && (rodada!=(int32_t)((uint32_t)quarto*marco) || uvria_temporada->recebeu_oferta[marco])) --marco;
        if (marco<0) return false;
        uvria_temporada->recebeu_oferta[marco]=true;
        (void)uvria_CTournament_GetTeamExpectedFinishIndex(torneio,uvria_temporada->time_do_usuario);
        if (!rodada && !anos) return false;
        if (rodada) (void)uvria_CTournament_GetTeamLeaguePos(torneio,uvria_temporada->time_do_usuario);
    } else {
        uint16_t ano=uvria_temporada->ano_inicial+uvria_temporada->temporadas;
        int fase;
        if (!(ano&(id==11?3u:1u))) fase=uvria_CTournament_GetCurRound(uvria_temporada->torneios[13]);
        else if (uvria_temporada->competicoes_totais&4) fase=uvria_CTournament_GetCurRound(uvria_temporada->torneios[1]);
        else fase=uvria_temporada->amistoso_atual;
        if (!anos || fase || (ano&1u)) return false;
    }
    uvria_CSeason_Save(false,NULL);
    return true;
}

/* _ZN7CSeason11ProcessWeekEv @003335ec
*/
void uvria_CSeason_ProcessWeek(void)
{
    (void)uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    if (uvria_temporada->financas) uvria_CCompFinance_ProcessWeek(uvria_temporada->financas);
    uvria_CTeamManagement_ProcessWeek(&uvria_temporada->gestao);
    ++uvria_g_iProcessWeekCounter;
    if (!uvria_temporada || !uvria_temporada->modo_tecnico) return;
    if (uvria_temporada->agentes) uvria_CCompAgents_ProcessWeek(uvria_temporada->agentes,false);
    uint32_t id=uvria_temporada->temporada;
    if (id<20 && (0x7fe00u&(1u<<id))) return;
    int32_t qual, semanas;
    bool janela=uvria_CSeason_GetInTransferWindow(&qual,&semanas);
    uvria_CTransfers_ProcessWeek(janela,qual,semanas);
    if (uvria_temporada->treinadores) uvria_CCompCoaches_ProcessWeek(uvria_temporada->treinadores,false);
    uvria_CSeason_ProcessChairmanLogic(uvria_temporada);
    for (int i=0;i<8;++i) if (uvria_temporada->obras[i]>0) {
        if (uvria_TStadiumConstructionInfo_ProcessConstructionWeek(uvria_temporada->obras)) uvria_CSeason_StadiumConstructionComplete();
        break;
    }
    uvria_CCompEmails *emails=uvria_temporada->emails;
    if (emails) uvria_CCompEmails_ProcessWeek(emails,uvria_CSeasonSchedule_GetCurrentDate(&uvria_temporada->calendario));
}

/* _ZN7CSeason23UpdateStatsRemovePlayerEiibb @003307b0 */
void uvria_CSeason_UpdateStatsRemovePlayer(int32_t time, int32_t jogador, bool salvar, bool transferencia)
{
    for (unsigned indice=0;indice<14;++indice) {
        void *torneio=uvria_temporada->torneios[uvria_ordem_torneios[indice]];
        if (torneio) uvria_CTournament_UpdateStatsRemovePlayer(torneio,time,jogador,transferencia,true);
    }
    if (salvar) uvria_CSeason_Save(false,NULL);
}

/* _ZN7CSeason20UpdateStatsAddPlayerEiibb @00330a5c */
void uvria_CSeason_UpdateStatsAddPlayer(int32_t time, int32_t jogador, bool salvar, bool transferencia)
{
    for (unsigned indice=0;indice<14;++indice) {
        void *torneio=uvria_temporada->torneios[uvria_ordem_torneios[indice]];
        if (torneio) uvria_CTournament_UpdateStatsAddPlayer(torneio,time,jogador,transferencia,true);
    }
    if (salvar) uvria_CSeason_Save(false,NULL);
}

/* _ZN7CSeason12ProcessMonthEb @003332e0
*/
void uvria_CSeason_ProcessMonth(bool primeira_vez)
{
    if (!uvria_temporada || !uvria_temporada->modo_tecnico) return;
    uvria_CSeason_SetMonthlyObjectives(true,!primeira_vez,false);
    int quantos; bool oficial;
    if (!uvria_CSeason_GetCurMonthHasGame(&quantos,&oficial) || !oficial) return;
    uvria_CLeagueTable *tabela=uvria_CTournament_GetLeagueTable(uvria_temporada->torneios[0]);
    const uvria_TLeagueTableEntry *lider=uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela,0);
    if (!lider->jogos || !uvria_temporada->premios_mensais) return;
    uvria_CSeason_CalculateTeamOfTheMonth();
    uvria_CSeason_CalculateClubOfTheMonth();
    uvria_CSeason_CalculatePlayerOfTheMonth(uvria_temporada);
    for (unsigned i=0;i<14;++i) {
        void *torneio=uvria_temporada->torneios[uvria_ordem_torneios[i]];
        if (torneio) uvria_CTournament_ResetMonthlyStats(torneio);
    }
}

/* _ZN7CSeason33GetStadiumSectionConstructionCostE15EStadiumSectioniRiS1_S1_ @00336af4
*/
void uvria_CSeason_GetStadiumSectionConstructionCost(uint32_t setor, int32_t nivel, int32_t *custo, int32_t *duracao, int32_t *restante)
{
    int obra=setor<8 ? uvria_temporada->obras[setor] : 0;
    int tipo=uvria_CGfxEnv_GetSectionTypeFromSection(setor);
    const uvria_ModeloObra *modelo=uvria_CGfxEnv_GetStadiumModelInfo(setor,NULL);
    int inicio=uvria_CConfig_GetVar(186), fim=uvria_CConfig_GetVar(187);
    int d1=-1,d2=-1,c1=-1,c2=-1;
    if ((uint32_t)tipo<3) {
        int base=193+4*tipo;
        d1=uvria_CConfig_GetVar(base); d2=uvria_CConfig_GetVar(base+1);
        c1=uvria_CConfig_GetVar(base+2); c2=uvria_CConfig_GetVar(base+3);
        if (!nivel) c1=c2=uvria_CConfig_GetVar(190+tipo);
    }
    const uvria_TipoSetor *limites=uvria_CGfxEnv_GetSectionTypeInfo(tipo);
    *custo=uvria_XMATH_InterpolateClamp(nivel,limites->menor,limites->maior,c1,c2);
    *duracao=uvria_XMATH_InterpolateClamp(nivel,limites->menor,limites->maior,d1,d2);
    *restante=obra>0 ? (uint32_t)obra*(uint32_t)uvria_XMATH_InterpolateClamp(nivel,limites->menor,limites->maior,inicio,fim) : 0;
    if (modelo->estadio->suplemento) {
        int acrescimo=uvria_CConfig_GetVar(188);
        *duracao=(uint32_t)*duracao + (int32_t)((uint32_t)*duracao*(uint32_t)acrescimo)/100;
        if (modelo->estadio->suplemento) *custo=(uint32_t)*custo+(uint32_t)uvria_CConfig_GetVar(189);
    }
}
