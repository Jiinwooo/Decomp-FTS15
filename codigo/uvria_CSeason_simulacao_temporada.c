#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb) extern void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *este,bool simulado);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_Z21MCU_MatchTypeHasGames18EScheduleMatchType) extern bool uvria_MCU_MatchTypeHasGames(uint32_t jogos);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_ZN11CTournament17GetCurTeamFixtureEiRiS0_) extern bool uvria_CTournament_GetCurTeamFixture(void *torneio,int32_t time,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(srand48) extern void uvria_srand48(long semente);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_GenerateCurrentTurnScores(uvria_TSeasonMatchScoreInfo *placar);
UVRIA_JOGO(_ZN7CSeason7IncTurnEv) extern void uvria_CSeason_IncTurn(void);

UVRIA_JOGO(_ZN18CSeasonPerTurnInfo5ResetEv) extern void uvria_CSeasonPerTurnInfo_Reset(uvria_CSeasonPerTurnInfo *info);
UVRIA_JOGO(_ZN7CSeason23AdvanceToNextActiveTurnEv) extern bool uvria_CSeason_AdvanceToNextActiveTurn(void);
UVRIA_JOGO(_ZN9CDateInfo7IsAfterEPKS_) extern bool uvria_CDateInfo_IsAfter(const uvria_CDateInfo *data,const uvria_CDateInfo *outra);
UVRIA_JOGO(_ZN9CDateInfo7IsEqualEPKS_) extern bool uvria_CDateInfo_IsEqual(const uvria_CDateInfo *data,const uvria_CDateInfo *outra);
UVRIA_JOGO(_ZN7CSeason13GenerateScoreEiiiRhS0_) extern void uvria_CSeason_GenerateScore(int32_t turno,int32_t casa,int32_t fora,uint8_t *gols_casa,uint8_t *gols_fora);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24SetCurUserMatchScoreInfoE21TSeasonMatchScoreInfo) extern void uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *info,uvria_TSeasonMatchScoreInfo placar);
UVRIA_JOGO(_Z24MCU_SetupTournamentMatchiib) extern void uvria_MCU_SetupTournamentMatch(int32_t casa,int32_t fora,bool amistoso);
UVRIA_JOGO(_ZN11CMatchSetup8MatchEndEhh) extern void uvria_CMatchSetup_MatchEnd(uint8_t casa,uint8_t fora);

typedef struct { uint8_t valido,reservado; int16_t casa,fora; uint8_t gols_casa,gols_fora,resultado_casa,resultado_fora; } uvria_PlacarSimulado;

/* Quando o tipo de turno vale 2 o caso aleatório fixa o placar em 5 a 0, mas não
 * preenche os resultados de cada equipe. */
static void uvria_simular_resultado(uvria_PlacarSimulado *p,int escolha,int usuario,int casa,int fora)
{
    bool mandante=(uint32_t)usuario==(uint32_t)casa;
    if (escolha==3) {
        uvria_TTurnInfo *info=uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
        void *torneio=uvria_CSeason_GetSpecificTournament_partida(info->jogos);
        int rodada=uvria_CTournament_GetCurRound(torneio);
        uint32_t semente=(uint32_t)fora*19u+(uint32_t)rodada*17u+(uint32_t)casa*2u+uvria_temporada->semente;
        uvria_srand48((int32_t)semente);
        info=uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
        if (info->desconhecido_4==2) { p->gols_casa=5; return; }
        uvria_CSeason_GenerateScore(rodada,(uint16_t)p->casa,(uint16_t)p->fora,&p->gols_casa,&p->gols_fora);
    } else if (escolha==1) {
        if (mandante) { p->gols_fora=1; p->resultado_fora=2; return; }
        p->gols_casa=1; p->resultado_casa=2; return;
    } else if (escolha==0) {
        if (mandante) p->gols_casa=5; else p->gols_fora=5;
    } else return;
    if (mandante) p->resultado_casa=2; else p->resultado_fora=2;
}

static bool uvria_turno_com_jogo(void)
{
    (void)uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
    int turno=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    uint32_t jogos=uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,turno)->jogos;
    return uvria_MCU_MatchTypeHasGames(jogos) && (uvria_temporada->competicoes_atuais&jogos);
}

/* _ZN7CSeason9SimSeasonE12EMatchResult9CDateInfo @00338f24
*/
void uvria_CSeason_SimSeason(int32_t escolha,uvria_CDateInfo limite)
{
    uvria_temporada->simulando=1;
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);
    (void)uvria_CSeason_AdvanceToNextActiveTurn();
    (void)uvria_CSeasonSchedule_GetCurrentDate(&uvria_temporada->calendario);
    for (;;) {
        (void)uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
        uvria_CDateInfo data=uvria_CSeasonSchedule_GetCurrentDate(&uvria_temporada->calendario);
        bool chegou=uvria_CDateInfo_IsAfter(&data,&limite)||uvria_CDateInfo_IsEqual(&data,&limite);
        uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);
        bool avancou=uvria_CSeason_AdvanceToNextActiveTurn();
        if (chegou||!avancou) break;
        int casa=-2,fora=-2;
        uvria_PlacarSimulado placar={0};
        uvria_TSeasonMatchScoreInfo completo={0};
        if (uvria_turno_com_jogo()) {
            int usuario=uvria_temporada->time_do_usuario;
            uvria_TTurnInfo *info=uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
            void *torneio=uvria_CSeason_GetSpecificTournament_partida(info->jogos);
            bool tem=uvria_CTournament_GetCurTeamFixture(torneio,usuario,&casa,&fora);
            usuario=uvria_temporada->time_do_usuario;
            placar.casa=(int16_t)casa; placar.fora=(int16_t)fora;
            if (tem) {
                placar.valido=1;
                uvria_simular_resultado(&placar,escolha,usuario,casa,fora);
                uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo,true);
                __builtin_memcpy(&completo,&placar,sizeof(placar));
                uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo,completo);
                info=uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
                uvria_temporada->suspensoes.torneio=uvria_MCU_GetTournamentIndex(info->jogos);
                uvria_CSeason_Save(false,NULL);
                uvria_CSeason_GenerateCurrentTurnScores(&completo);
                uvria_MCU_SetupTournamentMatch(casa,fora,false);
                __builtin_memcpy(&placar,&completo,sizeof(placar));
                uvria_CMatchSetup_MatchEnd(placar.gols_casa,placar.gols_fora);
                continue;
            }
        }
        uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo,true);
        uvria_CSeason_IncTurn();
    }
    uvria_temporada->simulando=0;
}
