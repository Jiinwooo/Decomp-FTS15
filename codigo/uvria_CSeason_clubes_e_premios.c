/* Carreira: clubes_e_premios. */
#include "uvria_CSeason.h"
#include "uvria_CMyProfile.h"
typedef struct uvria_CTournament uvria_CTournament;
typedef struct { int32_t liga, complementos[13]; } uvria_EdicaoCarreira;
typedef struct { uvria_EdicaoCarreira edicoes[4]; } uvria_DivisaoCarreira;
typedef struct { int32_t desconhecido_0, quantas, torneios_iniciais[3]; uvria_DivisaoCarreira divisoes[3]; uint8_t desconhecido_2b4[0x30]; } uvria_CopasCarreira;
typedef struct { int32_t desconhecido_0, quantos; uint8_t desconhecido_8[8]; uint16_t times[48]; uint8_t desconhecido_70[0xc0]; } uvria_EquipeTorneio;
typedef struct { uint8_t desconhecido_0[0x1d + UVRIA_PONTEIROS(2)]; bool liga; uint8_t desconhecido_1e[2]; } uvria_TorneioFixo;
UVRIA_TAMANHO_FIXO(uvria_CopasCarreira,0x2e4);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_CopasCarreira uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(dado_0061d680) extern const int32_t uvria_ligas_selecoes[5];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_EquipeTorneio uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo uvria_MC_tTournamentHardCodedInfo[64];
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN10CMyProfile14GetLeaguePosXPEi) extern int32_t uvria_CMyProfile_GetLeaguePosXP(uvria_CMyProfile *perfil,int32_t posicao);;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24GetCurUserMatchScoreInfoEv) extern uvria_TSeasonMatchScoreInfo *uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *turno);;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo * uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int32_t uvria_CTournament_GetNumRounds(void *torneio);;
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(void *torneio);;
UVRIA_JOGO(_Z18MCU_GetMatchResultP21TSeasonMatchScoreInfoRiS1_) extern int32_t uvria_MCU_GetMatchResult(uvria_TSeasonMatchScoreInfo *placar,int32_t *casa,int32_t *fora);;
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_Z23MCU_IsDomLeaguePlayable13ETournamentID) extern bool uvria_MCU_IsDomLeaguePlayable(int32_t torneio);;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t x,int32_t minimo,int32_t maximo);;

/* _ZN7CSeason21GetSeasonIDFromTeamIDEibb @003393f0
*/
int32_t uvria_CSeason_GetSeasonIDFromTeamID(int32_t time, bool original, bool gerada)
{
    for (int temporada=0;temporada<14;++temporada) {
        if (original || gerada) {
            const uvria_CopasCarreira *config=&uvria_MC_tSeasonInfo[temporada];
            for (int divisao=0;divisao<config->quantas;++divisao) {
                int torneio=temporada<9 ? config->divisoes[divisao].edicoes[(uvria_temporada->temporadas+uvria_temporada->ano_inicial)&3].liga : uvria_ligas_selecoes[temporada-9];
                if (uvria_MCU_IsDomLeaguePlayable(torneio)) {
                    const uvria_EquipeTorneio *liga=&uvria_MC_tTournamentGeneratedInfo[torneio];
                    for (int i=0;i<liga->quantos;++i) if (liga->times[i]==time) return temporada;
                }
            }
        } else {
            const uvria_ArvoreLigas *arvore=&uvria_temporada->arvores[temporada];
            for (unsigned i=0;i<arvore->quantas;++i)
                for (unsigned j=0;j<arvore->contagens[i];++j)
                    if (arvore->times[i][j]==time) return temporada;
        }
    }
    return -1;
}

/* _ZN7CSeason18GetTournamentWinXPERbS0_ @00335d64
*/
int32_t uvria_CSeason_GetTournamentWinXP(bool *liga, bool *campeao)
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
    int amistoso=uvria_temporada->amistoso_atual;
    int id=uvria_CTournament_GetID(torneio);
    *liga=uvria_MC_tTournamentHardCodedInfo[uvria_CTournament_GetID(torneio)].liga;
    if (amistoso==2 && id==9) {
        int casa,fora;
        uvria_TSeasonMatchScoreInfo *placar=uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo);
        *campeao=uvria_MCU_GetMatchResult(placar,&casa,&fora)==0;
        return *campeao ? uvria_CConfig_GetVar(81) : 0;
    }
    *campeao=uvria_CTournament_DidTeamWin(torneio,uvria_temporada->time_do_usuario);
    if (!uvria_CTournament_IsOver(torneio) || indice>=13) return 0;
    uint32_t bit=1u<<indice;
    if (bit&(0x338u|0x1040u)) {
        if (!uvria_CTournament_DidTeamWin(torneio,uvria_temporada->time_do_usuario)) return 0;
        return uvria_CConfig_GetVar((bit&0x338u) ? 80:82);
    }
    if (indice) return 0;
    int rodadas=uvria_CTournament_GetNumRounds(torneio);
    int lugar=uvria_CTournament_GetTeamLeaguePos(torneio,uvria_temporada->time_do_usuario);
    if (rodadas<20) lugar=(uint32_t)lugar+10;
    int faixa=uvria_XMATH_Clamp(lugar,0,23);
    return uvria_CMyProfile_GetLeaguePosXP(&uvria_MP_cMyProfile,faixa);
}
