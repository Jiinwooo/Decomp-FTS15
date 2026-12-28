/* Carreira: simulacao. */
#include "uvria_CSeason.h"
typedef struct { uint32_t dados[1015]; } uvria_ConfigCapacidade;
typedef struct { int32_t id; uint8_t desconhecido_4[0xec]; uint8_t estrelas; uint8_t desconhecido_f1[0x1f]; uvria_ConfigCapacidade config; } uvria_TimeEstadio;
typedef struct { int32_t id; uvria_EstadioTemporada estadio; } uvria_ClubeHistorico;
typedef struct { bool do_usuario; int32_t origem,destino,jogador,preco; uint8_t semana,ano,janela; } uvria_TransacaoJogador;
typedef struct { int32_t quantas; uvria_TransacaoJogador fichas[32]; } uvria_ResumoTransferencias;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN12CClubHistory11GetClubInfoEi) extern uvria_ClubeHistorico *uvria_CClubHistory_GetClubInfo(void *historico,int32_t time);;
UVRIA_JOGO(_ZN12CCompFinance10GetBalanceEv) extern int32_t uvria_CCompFinance_GetBalance(const uvria_CCompFinance *financas);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_TimeEstadio *uvria_CDataBase_GetTeamByID(int32_t time);;
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_ConfigCapacidade *config);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb) extern void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *este,bool simulado);;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule7GetDateEi) extern uvria_CDateInfo uvria_CSeasonSchedule_GetDate(const uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN15CSeasonSchedule24GetTransferWindowEndTurnEPi) extern void uvria_CSeasonSchedule_GetTransferWindowEndTurn(const uvria_CSeasonSchedule *este,int32_t *finais);;
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo * uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN15CSeasonSchedule16InTransferWindowEi) extern bool uvria_CSeasonSchedule_InTransferWindow(const uvria_CSeasonSchedule *este,int32_t turno);;
UVRIA_JOGO(_ZN15CSeasonSchedule7IncTurnEb) extern void uvria_CSeasonSchedule_IncTurn(uvria_CSeasonSchedule *calendario,bool simular);;
UVRIA_JOGO(_ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_GenerateCurrentTurnScores(uvria_TSeasonMatchScoreInfo *placar);;
UVRIA_JOGO(_ZN7CSeason25GetSeasonRemainingExpenseE12EExpenseType) extern int32_t uvria_CSeason_GetSeasonRemainingExpense(int32_t tipo);;
UVRIA_JOGO(_ZN7CSeason24GetSeasonRemainingIncomeE11EIncomeTypei) extern int32_t uvria_CSeason_GetSeasonRemainingIncome(int32_t tipo,int32_t partida);;
UVRIA_JOGO(_ZN7CSeason8PlayTurnER21TSeasonMatchOtherInfob) extern void uvria_CSeason_PlayTurn(uvria_TSeasonMatchOtherInfo *outros,bool simular);;
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN16CTransferHistory16GetTransferCountEv) extern int32_t uvria_CTransferHistory_GetTransferCount(void *historico);;
UVRIA_JOGO(_ZN16CTransferHistory15GetTransferInfoEv) extern uvria_TransacaoJogador *uvria_CTransferHistory_GetTransferInfo(void *historico);;
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_Z21MCU_MatchTypeHasGames18EScheduleMatchType) extern bool uvria_MCU_MatchTypeHasGames(uint32_t jogos);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb) extern void uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_EstadioTemporada *estadio, uvria_ConfigCapacidade *config, bool futuro);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12SetEnvConfigERK10TEnvConfig) extern void uvria_TSeasonStadiumInfo_SetEnvConfig(uvria_EstadioTemporada *estadio,const uvria_ConfigCapacidade *config);;
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);;
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);;

static void *uvria_busca_torneio(int32_t torneio)
{
    static const uint8_t slot[14]={0,1,2,3,4,5,8,9,6,7,10,11,12,13};
    return (uint32_t)torneio<14 ? uvria_temporada->torneios[slot[torneio]] : NULL;
}

/* _ZN7CSeason7IncTurnEv @0032aa48
*/
void uvria_CSeason_IncTurn(void)
{
    uint32_t tipo = uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos;
    if (tipo == 4096 && (!uvria_temporada || !uvria_temporada->modo_tecnico)) {
        uvria_CSeasonSchedule_IncTurn(&uvria_temporada->calendario,false);
        return;
    }
    if (uvria_MCU_MatchTypeHasGames(tipo)) {
        uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo,true);
        uvria_CSeason_GenerateCurrentTurnScores(NULL);
        tipo = uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos;
        uvria_temporada->suspensoes.torneio = uvria_MCU_GetTournamentIndex(tipo);
        uvria_CSeason_Save(false,NULL);
        uvria_TSeasonMatchOtherInfo outros;
        uvria_CSeason_PlayTurn(&outros,false);
    } else uvria_CSeasonSchedule_IncTurn(&uvria_temporada->calendario,false);
    uvria_CSeason_Save(false,NULL);
}

/* _ZN7CSeason14GetWeekHasGameEi @0032b508
*/
bool uvria_CSeason_GetWeekHasGame(int32_t turno)
{
    uint32_t tipo = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno)->jogos;
    if (uvria_MCU_MatchTypeHasGames(tipo) && (uvria_temporada->competicoes_atuais & tipo)) return true;
    tipo = uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno ^ 1)->jogos;
    return uvria_MCU_MatchTypeHasGames(tipo) && (uvria_temporada->competicoes_atuais & tipo);
}

/* _ZN7CSeason25GetSeasonProjectedBalanceEv @00334bf4
*/
int32_t uvria_CSeason_GetSeasonProjectedBalance(void)
{
    int32_t saldo=0;
    if (uvria_temporada && uvria_temporada->modo_tecnico) {
        uint32_t temporada=uvria_temporada->temporada;
        if (temporada >= 20 || !((0x7fe00u >> temporada)&1u)) saldo=uvria_CCompFinance_GetBalance(uvria_temporada->financas);
    }
    uint32_t receitas=0, despesas=0;
    for (int i=0; i<=6; ++i)
        if (i!=4) receitas += (uint32_t)uvria_CSeason_GetSeasonRemainingIncome(i,0);
    int32_t teto=saldo>0 ? INT32_MAX-saldo : INT32_MAX;
    int32_t total=(int32_t)receitas < teto ? (int32_t)receitas : teto;
    for (int i=0; i<=5; ++i) despesas += (uint32_t)uvria_CSeason_GetSeasonRemainingExpense(i);
    return (uint32_t)total + (uint32_t)saldo - despesas;
}

/* _ZN7CSeason15NullAllPointersEv @003231c0 */
void uvria_CSeason_NullAllPointers(void)
{
    for (unsigned i=0;i<14;++i) uvria_temporada->torneios[i]=NULL;
    for (unsigned i=0;i<20;++i) {
        uvria_temporada->arvores[i].ligas=NULL;
        uvria_temporada->arvores[i].contagens=NULL;
        uvria_temporada->arvores[i].times=NULL;
    }
    uvria_temporada->emails=NULL; uvria_temporada->financas=NULL; uvria_temporada->treinadores=NULL; uvria_temporada->agentes=NULL;
    uvria_temporada->historico_clubes=NULL; uvria_temporada->historico_transferencias=NULL;
    uvria_temporada->slot=-1;
}

/* _ZN7CSeason26GetDataForMonthlyObjectiveE17EMonthlyObjective21EMonthlyObjectiveType @00344f1c
*/
int32_t uvria_CSeason_GetDataForMonthlyObjective(uint32_t objetivo, uint32_t nivel)
{
    static const int32_t minimos[2][3]={{1,2,11},{7,3,0}};
    static const int32_t maximos[2][3]={{1,6,15},{10,6,0}};
    static const int32_t minimos_cinco[3]={1,2,4};
    int32_t minimo=-1, maximo=-1;
    switch (objetivo) {
    case 0: case 2:
        if (nivel<3) { minimo=minimos[objetivo/2][nivel]; maximo=maximos[objetivo/2][nivel]; }
        break;
    case 1: if (nivel<3) minimo=maximo=4-2*(int32_t)nivel; break;
    case 3: case 4: if (nivel<3) { minimo=3*nivel+2; maximo=minimo+2; } break;
    case 5: if (nivel<3) { minimo=minimos_cinco[nivel]; maximo=2*nivel+1; } break;
    case 6: if (nivel<2) minimo=maximo=nivel+1; break;
    case 8: if (!nivel) minimo=maximo=1; break;
    default: return -1;
    }
    return (uint32_t)uvria_XSYS_Random(maximo-minimo)+(uint32_t)minimo;
}

/* _ZN7CSeason16ResetStadiumInfoEv @00320eb4
*/
void uvria_CSeason_ResetStadiumInfo(void)
{
    uvria_TimeEstadio *time=uvria_CDataBase_GetTeamByID(uvria_temporada->time_do_usuario);
    uvria_temporada->publico_acumulado=0; uvria_temporada->jogos_em_casa=0;
    for (int i=0; i<8; ++i) uvria_temporada->obras[i]=-1;
    uvria_TSeasonStadiumInfo_SetEnvConfig(&uvria_temporada->estadio,&time->config);
    if (uvria_temporada->historico_clubes) {
        uvria_ClubeHistorico *clube=uvria_CClubHistory_GetClubInfo(uvria_temporada->historico_clubes,time->id);
        if (clube) {
            uvria_ConfigCapacidade config;
            uvria_TSeasonStadiumInfo_GetEnvConfig(&clube->estadio,&config,false);
            uvria_TSeasonStadiumInfo_SetEnvConfig(&uvria_temporada->estadio,&config);
        }
    }
}

/* _ZN7CSeason19CalculateAttendanceEv @0033398c
*/
int32_t uvria_CSeason_CalculateAttendance(void)
{
    float popularidade=uvria_temporada->popularidade;
    uvria_TimeEstadio *time=uvria_CDataBase_GetTeamByID(uvria_temporada->time_do_usuario);
    uint8_t estrelas=time->estrelas;
    int32_t turno=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    uvria_XSYS_RandomSetSeed((uint32_t)turno*100u + uvria_temporada->time_do_usuario);
    int32_t menos=uvria_XSYS_Random(4);
    int32_t mais=uvria_XSYS_Random(8);
    float procura=popularidade + (float)estrelas * 0.05f;
    float ocupacao=uvria_XMATH_ClampFloat(procura + (float)(int32_t)((uint32_t)mais-(uint32_t)menos)/100.0f,0.0f,1.0f);
    uvria_ConfigCapacidade config;
    uvria_TSeasonStadiumInfo_GetEnvConfig(&uvria_temporada->estadio,&config,false);
    int32_t publico=(int32_t)(ocupacao*(float)uvria_CGfxEnv_GetStadiumCapacity(&config));
    return publico<0?0:publico;
}

/* _ZN7CSeason23GetCurMonthHasGamesLeftEb @0032b3bc
*/
bool uvria_CSeason_GetCurMonthHasGamesLeft(bool inclui_atual)
{
    int32_t atual=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    int32_t mes=uvria_CSeasonSchedule_GetDate(&uvria_temporada->calendario,atual).mes;
    int32_t inicio=inclui_atual?atual:atual+1;
    if (mes!=uvria_CSeasonSchedule_GetDate(&uvria_temporada->calendario,inicio).mes) return false;
    int32_t fim=atual;
    do {
        if (uvria_CSeasonSchedule_GetDate(&uvria_temporada->calendario,fim).mes!=mes) break;
    } while (++fim<104);
    if (fim>103) fim=103;
    for (int i=inicio;i<fim;++i) {
        uint32_t tipo=uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,i)->jogos;
        if (uvria_MCU_MatchTypeHasGames(tipo) && (uvria_temporada->competicoes_atuais & tipo)) return true;
    }
    return false;
}

/* Bordas: só atinge as duas saídas de 104 turnos quando a janela nunca muda.
 * As provas adicionais com retorno constante 0 e 1 atingem separadamente as duas,
 * além dos caminhos da prova mista. */
/* _ZN7CSeason19GetInTransferWindowERiS0_ @0032a8d4
*/
bool uvria_CSeason_GetInTransferWindow(int32_t *janela, int32_t *semanas)
{
    *semanas=-1; *janela=-1;
    bool dentro=uvria_CSeasonSchedule_InTransferWindow(&uvria_temporada->calendario,-1);
    int32_t finais[2];
    uvria_CSeasonSchedule_GetTransferWindowEndTurn(&uvria_temporada->calendario,finais);
    int32_t turno=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    if (turno < finais[0]) *janela=0;
    else if (turno < finais[1]) *janela=1;
    turno=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    int32_t quantidade=0;
    while (quantidade<104) {
        turno = turno>102 ? 0 : turno+1;
        if (uvria_CSeasonSchedule_InTransferWindow(&uvria_temporada->calendario,turno)!=dentro) break;
        ++quantidade;
    }
    *semanas=quantidade/2+1; return dentro;
}

/* _ZN7CSeason22GetTransferSummaryInfoER26TSeasonTransferSummaryInfobb @003358d8
*/
bool uvria_CSeason_GetTransferSummaryInfo(uvria_ResumoTransferencias *resumo, bool semana, bool janela)
{
    resumo->quantas=0;
    uvria_CSeason *inicial=uvria_temporada;
    uvria_TransacaoJogador *fichas=uvria_CTransferHistory_GetTransferInfo(uvria_temporada && uvria_temporada->modo_tecnico?uvria_temporada->historico_transferencias:NULL);
    if (!fichas) return false;
    int32_t n=uvria_CTransferHistory_GetTransferCount(uvria_temporada && uvria_temporada->modo_tecnico?uvria_temporada->historico_transferencias:NULL);
    for (int32_t i=0; i<n; ++i) {
        const uvria_TransacaoJogador *ficha=&fichas[i];
        bool filtra=semana ? ficha->semana==uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario)/2 : janela && ficha->janela==inicial->janela.indice;
        if (filtra && ficha->ano==uvria_temporada->temporadas && resumo->quantas<32)
            resumo->fichas[resumo->quantas++]=*ficha;
    }
    return true;
}

/* _ZN7CSeason21GetSpecificTournamentE16ETournamentIndex @0031f47c
*/
void * uvria_CSeason_GetSpecificTournament(int32_t torneio)
{
    return uvria_busca_torneio(torneio);
}

/* _ZN7CSeason27GetSpecificTournamentExistsE16ETournamentIndex @00338d00
*/
bool uvria_CSeason_GetSpecificTournamentExists(int32_t torneio)
{
    return uvria_busca_torneio(torneio)!=NULL;
}

/* _ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType @00326384
*/
void * uvria_CSeason_GetSpecificTournament_partida(uint32_t jogos)
{
    return uvria_busca_torneio(uvria_MCU_GetTournamentIndex(jogos));
}
