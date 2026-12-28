/* Carreira: receitas_e_feitos. */
#include "uvria_CSeason.h"
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"
typedef struct uvria_CTournament uvria_CTournament;
typedef struct { uint32_t dados[1015]; } uvria_ConfigCapacidade;
typedef struct { int32_t id; } uvria_IdentEquipe;
typedef struct { uint16_t times[24]; } uvria_Substitutos;
typedef struct { uint8_t desconhecido_0[0x100]; uvria_Substitutos substitutos; } uvria_TorneioGerado;
typedef struct { uint8_t desconhecido_0[0x1d + UVRIA_PONTEIROS(2)]; bool liga; uint8_t desconhecido_1e[2]; } uvria_TorneioFixo;
static const uint8_t uvria_slots[14]={0,1,2,3,4,5,8,9,6,7,10,11,12,13};
UVRIA_JOGO(MC_bGeneratedTournInfo) extern bool uvria_MC_bGeneratedTournInfo;
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGerado uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo uvria_MC_tTournamentHardCodedInfo[64];
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN12CCompFinance21CalculateGateReceiptsEi) extern int32_t uvria_CCompFinance_CalculateGateReceipts(uvria_CCompFinance *financas,int32_t publico);;
UVRIA_JOGO(_ZN12CCompFinance19GetContCup1WinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetContCup1Winnings(uvria_CCompFinance *financas,int32_t fase);;
UVRIA_JOGO(_ZN12CCompFinance19GetContCup2WinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetContCup2Winnings(uvria_CCompFinance *financas,int32_t fase);;
UVRIA_JOGO(_ZN12CCompFinance23GetContSuperCupWinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetContSuperCupWinnings(uvria_CCompFinance *financas,int32_t fase);;
UVRIA_JOGO(_ZN12CCompFinance17GetDomCupWinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetDomCupWinnings(uvria_CCompFinance *financas,int32_t fase);;
UVRIA_JOGO(_ZN12CCompFinance20GetDomLeagueWinningsE9ESeasonIDii) extern int32_t uvria_CCompFinance_GetDomLeagueWinnings(uvria_CCompFinance *financas,int32_t temporada,int32_t lugar,int32_t times);;
UVRIA_JOGO(_ZN12CCompFinance22GetDomSuperCupWinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetDomSuperCupWinnings(uvria_CCompFinance *financas,int32_t fase);;
UVRIA_JOGO(_ZN12CCompFinance26GetWeeklyMerchandiseIncomeEi) extern int32_t uvria_CCompFinance_GetWeeklyMerchandiseIncome(uvria_CCompFinance *financas,int32_t turno);;
UVRIA_JOGO(_ZN12CCompFinance24GetWeeklyTVRevenueIncomeEi) extern int32_t uvria_CCompFinance_GetWeeklyTVRevenueIncome(uvria_CCompFinance *financas,int32_t turno);;
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN8CCredits19GetTournamentRewardE13ETournamentID) extern int32_t uvria_CCredits_GetTournamentReward(int32_t id);;
UVRIA_JOGO(_ZN9CDataBase7GetTeamEi) extern uvria_CTeam *uvria_CDataBase_GetTeam(int32_t indice);;
UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int32_t uvria_CDataBase_GetTeamCount(void);;
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_ConfigCapacidade *config);
UVRIA_JOGO(_ZN12CLeagueTable11GetNumTeamsEv) extern uint8_t uvria_CLeagueTable_GetNumTeams(uvria_CLeagueTable *tabela);;
UVRIA_JOGO(_ZN17CManagerModeStats17IncTournamentWinsE13ETournamentIDi) extern void uvria_CManagerModeStats_IncTournamentWins(void *carreira,int32_t torneio,int32_t time);;
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(uvria_CProfileFeats *perfil,int32_t feito,bool completo,bool gravar);;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24GetCurUserMatchScoreInfoEv) extern uvria_TSeasonMatchScoreInfo *uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *turno);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule19GetPreviousTurnInfoEv) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetPreviousTurnInfo(uvria_CSeasonSchedule *calendario);;
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo * uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN7CSeason19CalculateAttendanceEv) extern int32_t uvria_CSeason_CalculateAttendance(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(void *torneio);
UVRIA_JOGO(_ZN11CTournament15GetNumGamesLeftEiRiS0_) extern void uvria_CTournament_GetNumGamesLeft(void *torneio,int32_t time,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(void *torneio);
UVRIA_JOGO(_Z18MCU_GetMatchResultP21TSeasonMatchScoreInfoRiS1_) extern int32_t uvria_MCU_GetMatchResult(uvria_TSeasonMatchScoreInfo *placar,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_Z27MCU_InsertionSortTeamRatingPiiPFiiE) extern void uvria_MCU_InsertionSortTeamRating(int32_t *times,int32_t quantos,int32_t (*nota)(int32_t));;
UVRIA_JOGO(_Z21MCU_MatchTypeHasGames18EScheduleMatchType) extern bool uvria_MCU_MatchTypeHasGames(uint32_t jogos);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb) extern void uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_EstadioTemporada *estadio, uvria_ConfigCapacidade *config, bool futuro);
UVRIA_JOGO(_ZN24TTournamentGeneratedInfo4InitE13ETournamentIDPi) extern void uvria_TTournamentGeneratedInfo_Init(uvria_TorneioGerado *torneio,int32_t id,int32_t *times);;
UVRIA_JOGO(_ZN24TTournamentGeneratedInfo21SetReplacementTeamIDsE13ETournamentIDPi) extern void uvria_TTournamentGeneratedInfo_SetReplacementTeamIDs(uvria_TorneioGerado *torneio,int32_t id,int32_t *times);;

/* _ZN7CSeason27InitGeneratedTournamentInfoEv @0031f8a4
 * Cobertura: o retorno sem delete[] em 0x31fbb8 requer new[] nulo e zero times.
 * O alocador simulado de novo= devolve um endereço também para tamanho zero.
*/
void uvria_CSeason_InitGeneratedTournamentInfo(void)
{
    if (uvria_MC_bGeneratedTournInfo) return;
    int32_t quantos=uvria_CDataBase_GetTeamCount();
    uint32_t n=(uint32_t)quantos;
    uvria_IdentEquipe *lista=uvria_novo_vetor(n>UINT32_MAX/sizeof(*lista)?UINT32_MAX:n*sizeof(*lista),0,0);
    for (int i=0;i<quantos;++i) lista[i].id=uvria_CDataBase_GetTeam(i)->id;
    uvria_MCU_InsertionSortTeamRating((int32_t *)(void *)lista,quantos,uvria_CDataBase_GetTeamRating);
    for (int i=0;i<64;++i) uvria_TTournamentGeneratedInfo_Init(&uvria_MC_tTournamentGeneratedInfo[i],i,(int32_t *)(void *)lista);
    for (int i=0;i<64;++i) uvria_TTournamentGeneratedInfo_SetReplacementTeamIDs(&uvria_MC_tTournamentGeneratedInfo[i],i,(int32_t *)(void *)lista);
    static const uint8_t copias[][2]={{3,2},{49,6},{48,47},{38,37},{55,40},{56,42},{57,44},{58,46}};
    for (unsigned i=0;i<sizeof(copias)/sizeof(copias[0]);++i)
        uvria_MC_tTournamentGeneratedInfo[copias[i][0]].substitutos=uvria_MC_tTournamentGeneratedInfo[copias[i][1]].substitutos;
    uvria_MC_bGeneratedTournInfo=true;
    if (lista) uvria_apaga_vetor(lista);
}

/* _ZN7CSeason23GetTournamentWinCreditsERbS0_ @003360a8
*/
int32_t uvria_CSeason_GetTournamentWinCredits(bool *liga, bool *campeao)
{
    int turno=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    uint32_t jogos;
    do { jogos=uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,--turno)->jogos; }
    while (!jogos || !(jogos&uvria_temporada->competicoes_totais));
    jogos=uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno)->jogos;
    void *torneio=uvria_CSeason_GetSpecificTournament_partida(jogos);
    if (!torneio) return 0;
    jogos=uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno)->jogos;
    uint32_t indice=uvria_MCU_GetTournamentIndex(jogos);
    int id=uvria_CTournament_GetID(torneio);
    int amistoso=uvria_temporada->amistoso_atual;
    int outro_id=uvria_CTournament_GetID(torneio);
    if (amistoso==2 && outro_id==9) {
        *liga=uvria_MC_tTournamentHardCodedInfo[id].liga;
        int casa,fora;
        uvria_TSeasonMatchScoreInfo *placar=uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo);
        *campeao=uvria_MCU_GetMatchResult(placar,&casa,&fora)==0;
        return *campeao ? uvria_CConfig_GetVar(52):0;
    }
    uvria_CSeasonSchedule_GetPreviousTurnInfo(&uvria_temporada->calendario);
    *liga=uvria_MC_tTournamentHardCodedInfo[id].liga;
    *campeao=uvria_CTournament_DidTeamWin(torneio,uvria_temporada->time_do_usuario);
    if (!uvria_CTournament_IsOver(torneio)) return 0;
    void *premiado=indice<14 ? uvria_temporada->torneios[uvria_slots[indice]] : NULL;
    return uvria_CCredits_GetTournamentReward(uvria_CTournament_GetID(premiado));
}

/* _ZN7CSeason24GetSeasonRemainingIncomeE11EIncomeTypei @0033472c
*/
int32_t uvria_CSeason_GetSeasonRemainingIncome(int32_t tipo, int32_t acrescimo)
{
    int casa,fora;
    uvria_CTournament_GetNumGamesLeft(uvria_temporada->torneios[0],uvria_temporada->time_do_usuario,&casa,&fora);
    uint32_t total=0;
    switch (tipo) {
    case 0: {
        int turno=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
        for (;turno<104;++turno) {
            uint32_t jogos=uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno)->jogos;
            if (uvria_MCU_MatchTypeHasGames(jogos) && (uvria_temporada->competicoes_atuais&jogos))
                total+=(uint32_t)uvria_CCompFinance_GetWeeklyTVRevenueIncome(uvria_temporada->financas,turno);
        }
        break;
    }
    case 2: {
        int publico=uvria_temporada->jogos_em_casa<1 ? uvria_CSeason_CalculateAttendance() : uvria_temporada->publico_acumulado/uvria_temporada->jogos_em_casa;
        if (!publico) {
            uvria_ConfigCapacidade config;
            uvria_TSeasonStadiumInfo_GetEnvConfig(&uvria_temporada->estadio,&config,false);
            publico=uvria_CGfxEnv_GetStadiumCapacity(&config);
        }
        total=(uint32_t)casa*(uint32_t)uvria_CCompFinance_CalculateGateReceipts(uvria_temporada->financas,(uint32_t)publico+(uint32_t)acrescimo);
        break;
    }
    case 3: {
        int turno=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
        total=(uint32_t)uvria_CCompFinance_GetWeeklyMerchandiseIncome(uvria_temporada->financas,turno)*((104-turno)/2);
        break;
    }
    case 4: {
        int lugar=uvria_CTournament_GetTeamLeaguePos(uvria_temporada->torneios[0],uvria_temporada->time_do_usuario);
        uvria_CLeagueTable *tabela=uvria_CTournament_GetLeagueTable(uvria_temporada->torneios[0]);
        int times=uvria_CLeagueTable_GetNumTeams(tabela);
        total=uvria_CCompFinance_GetDomLeagueWinnings(uvria_temporada->financas,uvria_temporada->temporada,lugar,times);
        uint32_t mascara=uvria_temporada->competicoes_atuais;
        if (mascara&0x14u) total+=(uint32_t)uvria_CCompFinance_GetContCup1Winnings(uvria_temporada->financas,0);
        if (mascara&0x28u) total+=(uint32_t)uvria_CCompFinance_GetContCup2Winnings(uvria_temporada->financas,0);
        if (mascara&2u) total+=(uint32_t)uvria_CCompFinance_GetDomCupWinnings(uvria_temporada->financas,0);
        if (mascara&0x40u) total+=(uint32_t)uvria_CCompFinance_GetDomSuperCupWinnings(uvria_temporada->financas,0);
        if (mascara&0x80u) total+=(uint32_t)uvria_CCompFinance_GetContSuperCupWinnings(uvria_temporada->financas,0);
    }
    }
    return (int32_t)total;
}

/* _ZN7CSeason18CheckFeatsCompleteEP21TSeasonMatchScoreInfo @00325d30
*/
void uvria_CSeason_CheckFeatsComplete(uvria_TSeasonMatchScoreInfo *placar)
{
    if (uvria_temporada->simulando) return;
    uint32_t tipo=uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos;
    uint32_t indice=uvria_MCU_GetTournamentIndex(tipo);
    void *torneio=indice<14 ? uvria_temporada->torneios[uvria_slots[indice]]:NULL;
    int id=uvria_CTournament_GetID(torneio);
    if (id==9 && uvria_CMatchSetup_ms_tInfo.tipo_jogo==3) {
        int casa,fora;
        if (!uvria_MCU_GetMatchResult(placar,&casa,&fora)) {
            int venceu=uvria_CTournament_GetID(torneio);
            uvria_CManagerModeStats_IncTournamentWins(&uvria_MP_cMyProfile.estatisticas.treinador,venceu,uvria_temporada->time_do_usuario);
        }
    }
    if (!uvria_CTournament_DidTeamWin(torneio,uvria_temporada->time_do_usuario)) return;
    if (indice==8 || indice==3 || !indice) {
        int feito=indice==8?23:indice==3?21:22;
        uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas,feito,true,true);
    }
    uint32_t temporada=uvria_temporada->temporada;
    if ((indice==4 || indice==5) && (temporada>=20 || !(0x7fe00u&(1u<<temporada))))
        uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas,24,true,true);
}
