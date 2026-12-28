/* Carreira: avanco_e_placar. */
#include "uvria_CSeason.h"
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(srand48) extern void uvria_srand48(long semente);
UVRIA_JOGO(lrand48) extern long uvria_lrand48(void);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN9CDataBase17GetStarRatingByIDEi) extern float uvria_CDataBase_GetStarRatingByID(int32_t time);;
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo16GetFoundNextTurnEv) extern bool uvria_CSeasonPerTurnInfo_GetFoundNextTurn(uvria_CSeasonPerTurnInfo *turno);;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo16SetFoundNextTurnEb) extern void uvria_CSeasonPerTurnInfo_SetFoundNextTurn(uvria_CSeasonPerTurnInfo *turno,bool achou);;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *janela,int32_t *semanas);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_ZN7CSeason7IncTurnEv) extern void uvria_CSeason_IncTurn(void);;
UVRIA_JOGO(_ZN7CSeason12SetupContCupEv) extern void uvria_CSeason_SetupContCup(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason13SetupContCup2Ev) extern void uvria_CSeason_SetupContCup2(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason21SetupMLSPlayoffsPart1Ev) extern void uvria_CSeason_SetupMLSPlayoffsPart1(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason26SetupMLSPlayoffsPart1_2014Ev) extern void uvria_CSeason_SetupMLSPlayoffsPart1_2014(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason21SetupMLSPlayoffsPart2Ev) extern void uvria_CSeason_SetupMLSPlayoffsPart2(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason26SetupMLSPlayoffsPart2_2014Ev) extern void uvria_CSeason_SetupMLSPlayoffsPart2_2014(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason17SetupNextFriendlyEv) extern void uvria_CSeason_SetupNextFriendly(uvria_CSeason *este);;
UVRIA_JOGO(_ZN7CSeason19SetupPromPlayoffCupEv) extern void uvria_CSeason_SetupPromPlayoffCup(uvria_CSeason *este);;
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *gestao);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *gestao,int32_t jogador);;
UVRIA_JOGO(_ZN11CTournament12DidUserEnterEv) extern bool uvria_CTournament_DidUserEnter(void *torneio);;
UVRIA_JOGO(_ZN11CTournament17GetCurTeamFixtureEiRiS0_) extern bool uvria_CTournament_GetCurTeamFixture(void *torneio, int32_t time, int32_t *casa, int32_t *fora);
UVRIA_JOGO(_ZN11CTournament25SetupRemainingSPLFixturesEv) extern void uvria_CTournament_SetupRemainingSPLFixtures(void *torneio);;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t x,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_Z11XMATH_Powerii) extern int32_t uvria_XMATH_Power(int32_t x,int32_t potencia);;

/* _ZN7CSeason23AdvanceToNextActiveTurnEv @003279a0
*/
bool uvria_CSeason_AdvanceToNextActiveTurn(void)
{
    while (!uvria_CSeasonPerTurnInfo_GetFoundNextTurn(&uvria_MC_tPerTurnInfo)) {
        (void)uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
        (void)uvria_CSeasonSchedule_GetCurrentDate(&uvria_temporada->calendario);
        uvria_TTurnInfo *info=uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
        int evento=info->evento;
        uint32_t jogos=info->jogos;
        switch (evento) {
        case 1: if (uvria_temporada && uvria_temporada->modo_tecnico) uvria_CSeason_SetupNextFriendly(uvria_temporada); break;
        case 2: if (uvria_temporada->versao<2021) uvria_CSeason_SetupMLSPlayoffsPart2_2014(uvria_temporada); else uvria_CSeason_SetupMLSPlayoffsPart2(uvria_temporada); break;
        case 3: if (uvria_temporada->versao<2021) uvria_CSeason_SetupMLSPlayoffsPart1_2014(uvria_temporada); else uvria_CSeason_SetupMLSPlayoffsPart1(uvria_temporada); break;
        case 4: uvria_CTournament_SetupRemainingSPLFixtures(uvria_temporada->torneios[0]); break;
        case 5: uvria_CSeason_SetupContCup(uvria_temporada); break;
        case 6: if ((uvria_temporada && uvria_temporada->modo_tecnico) || uvria_CTournament_DidUserEnter(uvria_temporada->torneios[2])) uvria_CSeason_SetupContCup2(uvria_temporada); break;
        case 7: uvria_CSeason_SetupPromPlayoffCup(uvria_temporada); break;
        case 9: return false;
        }
        bool achou=false;
        if (jogos && (uvria_temporada->competicoes_atuais&jogos)) {
            int casa=-2,fora=-2,time=uvria_temporada->time_do_usuario;
            jogos=uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos;
            void *torneio=uvria_CSeason_GetSpecificTournament_partida(jogos);
            achou=uvria_CTournament_GetCurTeamFixture(torneio,time,&casa,&fora) && uvria_CDataBase_IsTeamIDValid(casa) && uvria_CDataBase_IsTeamIDValid(fora);
        } else if (uvria_temporada && uvria_temporada->temporadas && uvria_temporada->modo_tecnico) {
            int janela,semanas;
            if (!jogos) { janela=-1; semanas=-1; }
            achou=uvria_CSeason_GetInTransferWindow(&janela,&semanas);
        }
        if (achou) uvria_CSeasonPerTurnInfo_SetFoundNextTurn(&uvria_MC_tPerTurnInfo,true);
        else uvria_CSeason_IncTurn();
    }
    return true;
}

/* _ZN7CSeason13GenerateScoreEiiiRhS0_ @00331cdc
*/
void uvria_CSeason_GenerateScore(int32_t turno, int32_t casa, int32_t fora, uint8_t *gols_casa, uint8_t *gols_fora)
{
    uint32_t semente=(uint32_t)fora*19 + (uint32_t)turno*17 + (uint32_t)casa*2 + uvria_temporada->semente;
    uvria_srand48((int32_t)semente);
    int sorteio=(int32_t)uvria_lrand48()%20;
    float total=sorteio==0?1:sorteio<4?2:sorteio<9?3:sorteio<13?4:sorteio<17?5:sorteio<19?6:7;
    float forca_casa=uvria_CDataBase_GetStarRatingByID(casa);
    float forca_fora=uvria_CDataBase_GetStarRatingByID(fora);
    if (!uvria_temporada->simulando) {
        int time=uvria_temporada->time_do_usuario;
        float base=0, cansaco=0;
        if (time==casa || time==fora) {
            uvria_CTeamManagement *gestao=&uvria_temporada->gestao;
            uvria_CTeamLineup *lista=uvria_CTeamManagement_GetLineup(gestao);
            float energia=0.0f;
            for (int i=0;i<11;++i) {
                int jogador=uvria_CTeamLineup_GetID(lista,i);
                const uvria_TSeasonPlayerState *estado=uvria_CTeamManagement_GetSeasonPlayerStateByID(gestao,jogador);
                energia+=(float)estado->energia/37500.0f;
            }
            energia/=11.0f;
            base=(time==casa?forca_casa:forca_fora)==5.0f?1.0f:0.5f;
            cansaco=energia<0.6f?1.0f:energia<0.75f?0.5f:0.0f;
        }
        if (time==casa) forca_casa=uvria_XMATH_ClampFloat(forca_casa-base-cansaco,0.0f,5.0f);
        if (time==fora) forca_fora=uvria_XMATH_ClampFloat(forca_fora-base-cansaco,0.0f,5.0f);
    }
    int peso_casa=uvria_XMATH_Power((int32_t)forca_casa+1,5);
    int peso_fora=uvria_XMATH_Power((int32_t)forca_fora+1,5);
    int n_casa=(int32_t)uvria_lrand48()%peso_casa;
    int n_fora=(int32_t)uvria_lrand48()%peso_fora;
    float soma=(float)((uint32_t)n_casa+(uint32_t)n_fora);
    *gols_casa=soma==0?0:(uint8_t)(int32_t)(total*((float)n_casa/soma));
    *gols_fora=soma==0?0:(uint8_t)(int32_t)(total*((float)n_fora/soma));
    *gols_casa=(uint8_t)uvria_XMATH_Clamp(*gols_casa,0,30);
    *gols_fora=(uint8_t)uvria_XMATH_Clamp(*gols_fora,0,30);
}
