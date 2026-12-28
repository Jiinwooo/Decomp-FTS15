/* Carreira: premiacoes. */
#include "uvria_CSeason.h"
typedef struct { uint8_t desconhecido_0[0x10c]; int32_t pais; } uvria_AgenteClube;
typedef struct { uint8_t desconhecido_0[6], diretas,repescagem; } uvria_RegraContinental;
typedef struct { uint8_t desconhecido_0[0x8a80 + UVRIA_PONTEIROS(6)], registrou_investimento, desconhecido_8a81[0x813]; } uvria_PerfilCarreira;
typedef struct { uint32_t tipo; uint8_t possivel[3], desconhecido_7; } uvria_DadoObjetivoMes;
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento,bool cronometra,const uvria_letra *valor,const uvria_letra *nome);
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilCarreira uvria_MP_cMyProfile;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(MC_tMonthlyObjectiveData) extern const uvria_DadoObjetivoMes uvria_dados_mensais[18];
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN12CClubHistory11SetClubInfoEiP18TSeasonStadiumInfo) extern void uvria_CClubHistory_SetClubInfo(void *historico,int32_t time,uvria_EstadioTemporada *estadio);;
UVRIA_JOGO(_ZN11CCompAgents11GetCurAgentEv) extern void *uvria_CCompAgents_GetCurAgent(void *agentes);
UVRIA_JOGO(_ZN12CCompFinance8AddMoneyE11EIncomeTypeib) extern void uvria_CCompFinance_AddMoney(uvria_CCompFinance *financas,int32_t tipo,int32_t valor,bool salvar);;
UVRIA_JOGO(_ZN9CDataBase17GetStarRatingByIDEi) extern float uvria_CDataBase_GetStarRatingByID(int32_t time);;
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);;
UVRIA_JOGO(_ZN10CFEEffects20InitParticleFountainEff11EFEParticlei) extern void uvria_CFEEffects_InitParticleFountain(float x,float y,int32_t efeito,int32_t quantas);;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule7GetDateEi) extern uvria_CDateInfo uvria_CSeasonSchedule_GetDate(const uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo * uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN7CSeason30GetAllSeasonObjectivesCompleteEv) extern bool uvria_CSeason_GetAllSeasonObjectivesComplete(void);;
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *janela,int32_t *semanas);;
UVRIA_JOGO(_ZN7CSeason6IsOverEv) extern bool uvria_CSeason_IsOver(void);;
UVRIA_JOGO(_ZN7CSeason19JobOfferIsValidTeamEi9ESeasonIDi) extern bool uvria_CSeason_JobOfferIsValidTeam(uvria_CSeason *este,int32_t atual,int32_t temporada,int32_t candidato);;
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegraContinental *uvria_CTournament_GetRules(void *torneio);;
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(void *torneio,int32_t time);;
UVRIA_JOGO(_Z26MCU_GetSeasonIDFromCountry8ECountry) extern int32_t uvria_MCU_GetSeasonIDFromCountry(int32_t pais);
UVRIA_JOGO(_Z21MCU_MatchTypeHasGames18EScheduleMatchType) extern bool uvria_MCU_MatchTypeHasGames(uint32_t jogos);
UVRIA_JOGO(_ZN10TAgentInfo9IsNeutralEv) extern bool uvria_TAgentInfo_IsNeutral(uvria_AgenteClube *agente);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);;

/* _ZN7CSeason4SackEv @00335c40
*/
bool uvria_CSeason_Sack(void)
{
    uint32_t temporada=uvria_temporada->temporada;
    if (temporada < 20 && (0x7fe00u & (1u<<temporada)))
        return uvria_CSeason_IsOver() && !uvria_CSeason_GetAllSeasonObjectivesComplete();
    const uvria_ArvoreLigas *arvore=&uvria_temporada->arvores[temporada];
    int32_t pos=-1;
    if (!uvria_temporada->modo_tecnico) pos=(uint16_t)uvria_temporada->arvore_avulsa;
    else {
        for (unsigned i=0;i<arvore->quantas && pos<0;++i)
            for (unsigned j=0;j<arvore->contagens[i];++j)
                if (arvore->times[i][j]==uvria_temporada->time_do_usuario) {pos=i; break;}
    }
    return uvria_temporada->rebaixamentos && pos+uvria_temporada->rebaixamentos>=(int32_t)arvore->quantas-1;
}

/* _ZN7CSeason23JobOfferFindValidSeasonEiiiR9ESeasonIDRi @00337738
*/
void uvria_CSeason_JobOfferFindValidSeason(uvria_CSeason *este, int32_t atual, int32_t minima, int32_t maxima, int32_t *temporada, int32_t *divisao)
{
    (void)uvria_CDataBase_GetStarRatingByID(atual);
    for (;;) {
        uvria_AgenteClube *agente=uvria_CCompAgents_GetCurAgent(uvria_temporada && uvria_temporada->modo_tecnico?uvria_temporada->agentes:NULL);
        int32_t pais=(!agente || uvria_TAgentInfo_IsNeutral(agente)) ? uvria_XSYS_Random(9) : uvria_MCU_GetSeasonIDFromCountry(agente->pais);
        const uvria_ArvoreLigas *arvore=&este->arvores[pais];
        for (unsigned i=0;i<arvore->quantas;++i) {
            for (unsigned j=0;j<arvore->contagens[i];++j) {
                int32_t time=arvore->times[i][j];
                if (uvria_CSeason_JobOfferIsValidTeam(este,atual,pais,time)) {
                    int32_t nota=uvria_CDataBase_GetTeamRating(time);
                    if (nota>=minima && nota<=maxima) { *temporada=pais; *divisao=i; return; }
                }
            }
        }
    }
}

/* _ZN7CSeason8AddMoneyE11EIncomeTypeibbb @00333e6c
*/
void uvria_CSeason_AddMoney(int32_t tipo, int32_t valor, bool salvar, bool efeito, bool so_dinheiro)
{
    if (!valor) return;
    uvria_CCompFinance_AddMoney(uvria_temporada->financas,tipo,valor,salvar);
    if (tipo==6) {
        if (!so_dinheiro) uvria_CClubHistory_SetClubInfo(uvria_temporada->historico_clubes,uvria_temporada->time_do_usuario,&uvria_temporada->estadio);
        if (!uvria_MP_cMyProfile.registrou_investimento) {
            int32_t ano=uvria_temporada->temporadas+1;
            int32_t rodada=uvria_CTournament_GetCurRound(uvria_temporada->torneios[0]);
            uvria_letra texto[128];
            uvria_xsprintf_c(texto,"Season %i, Domestic Week %i",ano,rodada);
            uvria_FootballAnalytics_LogEvent_valor(94,false,texto,uvria_aEvents[94]);
            uvria_MP_cMyProfile.registrou_investimento=true;
        }
    }
    if (((uint32_t)tipo-5u)<2 && efeito) uvria_CFEEffects_InitParticleFountain((float)uvria_temporada->financas->saldo_na_tela[0],(float)uvria_temporada->financas->saldo_na_tela[1],5,valor);
    if (salvar) uvria_CSeason_Save(false,NULL);
}

/* _ZN7CSeason18GetCurMonthHasGameERiRb @0032b154
*/
bool uvria_CSeason_GetCurMonthHasGame(int32_t *quantos, bool *oficial)
{
    int atual=uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
    int mes=uvria_CSeasonSchedule_GetCurrentDate(&uvria_temporada->calendario).mes;
    int inicio=atual;
    do {
        --inicio;
        if (uvria_CSeasonSchedule_GetDate(&uvria_temporada->calendario,inicio).mes!=mes) break;
        if (inicio<1) { --inicio; break; }
    } while (true);
    if (inicio<0) inicio=0;
    int fim=atual;
    do {
        ++fim;
        if (uvria_CSeasonSchedule_GetDate(&uvria_temporada->calendario,fim).mes!=mes) break;
        if (fim>=103) { ++fim; break; }
    } while (true);
    if (fim>103) fim=103;
    *quantos=0; *oficial=false;
    for (int i=inicio;i<fim;++i) {
        uint32_t jogos=uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario,i)->jogos;
        if (uvria_MCU_MatchTypeHasGames(jogos) && (jogos & uvria_temporada->competicoes_atuais)) {
            if (!(jogos&4096)) *oficial=true;
            ++*quantos;
        }
    }
    return *quantos!=0;
}

/* _ZN7CSeason32CalculateContLeagueQualificationERbS0_ @0032d15c
*/
void uvria_CSeason_CalculateContLeagueQualification(uvria_CSeason *este, bool *primeira, bool *segunda)
{
    *segunda=false; *primeira=false;
    uint32_t temporada=uvria_temporada->temporada;
    if (temporada<20 && (0x7fe00u & (1u<<temporada))) {
        void *torneio=este->torneios[13];
        if (!torneio) return;
        const uvria_RegraContinental *regra=uvria_CTournament_GetRules(torneio);
        if (!regra->diretas && !regra->repescagem) return;
        int32_t lugar=uvria_CTournament_GetTeamLeaguePos(torneio,este->time_do_usuario);
        if (lugar<regra->diretas) *primeira=true;
        else if (lugar<regra->diretas+regra->repescagem) *segunda=true;
        return;
    }
    bool a=este->torneios[1] && uvria_CTournament_DidTeamWin(este->torneios[4],uvria_temporada->time_do_usuario);
    bool b=este->torneios[2] && uvria_CTournament_DidTeamWin(este->torneios[5],uvria_temporada->time_do_usuario);
    bool c=este->torneios[3] && uvria_CTournament_DidTeamWin(este->torneios[3],uvria_temporada->time_do_usuario);
    const uvria_RegraContinental *regra=uvria_CTournament_GetRules(este->torneios[0]);
    int32_t lugar=uvria_CTournament_GetTeamLeaguePos(este->torneios[0],este->time_do_usuario);
    if (a || lugar<regra->diretas) *primeira=true;
    else if (b || c || lugar<regra->diretas+regra->repescagem) *segunda=true;
}

