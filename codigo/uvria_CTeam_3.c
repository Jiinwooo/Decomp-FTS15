/* Escalação, disciplina e substituições. O FTS15 tem fichas de 0x74 bytes. */
#include "uvria_CTeam_3.h"
typedef struct {uint8_t opaco;} uvria_SuspensaoTime_3;
UVRIA_JOGO(_ZN15CTeamManagement7GetTypeEv) extern int uvria_CTeamManagement_GetType(const uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int uvria_CTeamLineup_GetID(const uvria_CTeamLineup *este,int lugar);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este,int id);
UVRIA_JOGO(_ZN7CSeason17GetSuspensionInfoEv) extern uvria_SuspensaoTime_3 *uvria_CSeason_GetSuspensionInfo(void);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo13GetTournIndexEv) extern int uvria_CSeasonSuspensionInfo_GetTournIndex(const uvria_SuspensaoTime_3 *este);

/* _ZN5CTeam14CanSwapPlayersEii @00317568
*/
int uvria_CTeam_CanSwapPlayers(const uvria_CTeam_3 *este,int primeiro,int segundo)
{
    const uvria_FichaTime_3 *f=este->jogadores;
    bool a=primeiro<11,b=segundo<11;
    if(a!=b && f[a?primeiro:segundo].cartao==2) return 1;
    int n=este->total_jogadores,usados=0;if(n>18)n=18;
    for(int i=11;i<n;i++) if(f[i].substituicao) ++usados;
    if(usados>2) return a!=b?3:0;
    return (a||b) && ((f[primeiro].substituicao^f[segundo].substituicao)&8)?2:0;
}
static const uvria_TSeasonPlayerState *uvria_situacao_time_3(uvria_CTeam_3 *t,int lugar)
{ return uvria_CTeamManagement_GetSeasonPlayerStateByID(t->tecnico,t->jogadores[lugar].id); }
static uint8_t uvria_suspenso_time_3(const uvria_TSeasonPlayerState *e,int torneio)
{ /* GetTournIndex também devolve -1: o byte precedente no FTS15 é a moral. */return torneio==-1?e->moral:e->suspenso[torneio]; }
/* _ZN5CTeam15GetLineupStatusEv @003181c0
 * Caso dirigido adicional: elenco de 19, só o reserva 12 suspenso e o jogador 18 com energia 37500. Resultado 2; trocar o OR 2 por 3 falha.
*/
unsigned uvria_CTeam_GetLineupStatus(uvria_CTeam_3 *este)
{
    if(uvria_CTeamManagement_GetType(este->tecnico)!=1) return 0;
    uvria_CTeamLineup *linha=uvria_CTeamManagement_GetLineup(este->tecnico);
    int n=uvria_CTeamLineup_GetNumPlayers(linha);
    int torneio=uvria_CSeasonSuspensionInfo_GetTournIndex(uvria_CSeason_GetSuspensionInfo());
    unsigned bits=0;
    for(int i=0;i<11;i++){const uvria_TSeasonPlayerState *e=uvria_situacao_time_3(este,i);if(uvria_suspenso_time_3(e,torneio))bits|=1;if(e->lesao)bits|=4;}
    if(n<=18)return bits;
    for(int i=0;i<18;i++){const uvria_TSeasonPlayerState *e=uvria_situacao_time_3(este,i);if(uvria_suspenso_time_3(e,torneio))bits|=2;if(e->lesao)bits|=8;}
    if(bits&10) {
        for(int i=18;i<n;i++){const uvria_TSeasonPlayerState *e=uvria_situacao_time_3(este,i);if(!uvria_suspenso_time_3(e,torneio)&&e->energia>18375)return bits;}
        bits&=~10u;
    }
    return bits;
}
/* _ZN5CTeam18SetPendingSubFlagsEv @003176a0
 * Os mutantes que somam 1 aos XORs 16, 4 e 8 são equivalentes: só afetam o bit 0, que a máscara final 0xfc sempre limpa.
*/
void uvria_CTeam_SetPendingSubFlags(uvria_CTeam_3 *este)
{
    uvria_CTeamLineup *l=uvria_CTeamManagement_GetLineup(este->tecnico);int i=0;
    while(i<uvria_CTeamLineup_GetNumPlayers(l)) {
        if(este->jogadores[i].substituicao&16) {
            este->jogadores[i].substituicao^=16;
            if(este->jogadores[i].substituicao&4) este->jogadores[i].substituicao^=4;
            else if(este->jogadores[i].substituicao&8) este->jogadores[i].substituicao^=8;
            este->jogadores[i].substituicao&=0xfc;
        }
        ++i;
    }
    unsigned entram=0,saem=0;
    for(i=0;i<11;i++) {
        int titular=uvria_CTeamLineup_GetID(l,i);
        for(int k=11;k<uvria_CTeamLineup_GetNumPlayers(l);k++) {
            int reserva=uvria_CTeamLineup_GetID(l,k);
            if(entram<3 && titular==este->jogadores[k].id) este->jogadores[k].substituicao|=20|entram++;
            if(saem<3 && reserva==este->jogadores[i].id) este->jogadores[i].substituicao|=24|saem++;
        }
    }
    for(int k=0;k<uvria_CTeamLineup_GetNumPlayers(l);k++) {}
}

typedef struct {uint8_t opaco[0x114];} uvria_TurnoTime_3;
typedef struct {uint8_t opaco;} uvria_PlacarTime_3;
typedef struct {uint8_t d0[5],especial;} uvria_ExtraPartida_3;
typedef struct {uint8_t opaco;} uvria_TorneioTime_3;
typedef struct {uint8_t opaco;} uvria_MesTime_3;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_TurnoTime_3 uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24GetCurUserMatchScoreInfoEv) extern uvria_PlacarTime_3 *uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(uvria_TurnoTime_3 *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24GetCurUserMatchOtherInfoEv) extern uvria_ExtraPartida_3 *uvria_CSeasonPerTurnInfo_GetCurUserMatchOtherInfo(uvria_TurnoTime_3 *este);
UVRIA_JOGO(_Z18MCU_GetMatchResultP21TSeasonMatchScoreInfoRiS1_) extern int uvria_MCU_GetMatchResult(uvria_PlacarTime_3 *placar,int *pro,int *contra);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason17GetUserPopularityEv) extern float uvria_CSeason_GetUserPopularity(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_TorneioTime_3 *uvria_CSeason_GetSpecificTournament(int indice);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament26GetTeamExpectedFinishIndexEi) extern int uvria_CTournament_GetTeamExpectedFinishIndex(uvria_TorneioTime_3 *este,int id);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int uvria_CTournament_GetNumStartingTeams(uvria_TorneioTime_3 *este);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float v,float de,float ate,float a,float b);
UVRIA_JOGO(_ZN7CSeason20AdjustUserPopularityEf) extern void uvria_CSeason_AdjustUserPopularity(float valor);
UVRIA_JOGO(_ZN7CSeason24CheckAboutToEnterNewWeekEv) extern bool uvria_CSeason_CheckAboutToEnterNewWeek(void);
UVRIA_JOGO(_ZN15CTeamManagement14ReduceInjuriesEv) extern void uvria_CTeamManagement_ReduceInjuries(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement17ReduceSuspensionsEv) extern void uvria_CTeamManagement_ReduceSuspensions(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern uvria_MesTime_3 *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo11IncGoalsForEi) extern void uvria_CSeasonMonthlyInfo_IncGoalsFor(uvria_MesTime_3 *este,int gols);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo15IncGoalsAgainstEi) extern void uvria_CSeasonMonthlyInfo_IncGoalsAgainst(uvria_MesTime_3 *este,int gols);
UVRIA_JOGO(_ZN7CSeason21IncMonthlyCleanSheetsEv) extern void uvria_CSeason_IncMonthlyCleanSheets(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo10SetWonGameEv) extern void uvria_CSeasonMonthlyInfo_SetWonGame(uvria_MesTime_3 *este);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo9SetBeatenEv) extern void uvria_CSeasonMonthlyInfo_SetBeaten(uvria_MesTime_3 *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18GetSimmedLastMatchEv) extern bool uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(uvria_TurnoTime_3 *este);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN15CTeamManagement16GetFixedPlayerIDEv) extern int uvria_CTeamManagement_GetFixedPlayerID(const uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo14IncYellowCardsEv) extern void uvria_CSeasonMonthlyInfo_IncYellowCards(uvria_MesTime_3 *este);
UVRIA_JOGO(_ZN15CTeamManagement16CanSuspendPlayerEv) extern bool uvria_CTeamManagement_CanSuspendPlayer(const uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CMatchSetup17GetOpponentTeamIDEi) extern int uvria_CMatchSetup_GetOpponentTeamID(int lado);
UVRIA_JOGO(_ZN7CSeason13SuspendPlayerEP11TPlayerInfoP18TSeasonPlayerStatebi) extern void uvria_CSeason_SuspendPlayer(uvria_FichaTime_3 *f,uvria_TSeasonPlayerState *e,bool vermelho,int adversario);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo11IncRedCardsEv) extern void uvria_CSeasonMonthlyInfo_IncRedCards(uvria_MesTime_3 *este);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo25GetYellowsUntilSuspensionEv) extern int uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(uvria_SuspensaoTime_3 *este);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v,int de,int ate);
UVRIA_JOGO(_ZN7CSeason12InjurePlayerEP11TPlayerInfoP18TSeasonPlayerState) extern void uvria_CSeason_InjurePlayer(uvria_FichaTime_3 *f,uvria_TSeasonPlayerState *e);
UVRIA_JOGO(_Z16GL_IsEnergyValidi) extern bool uvria_GL_IsEnergyValid(int energia);

typedef struct {int indice,resultado,alvo_lesao;bool simulado,sorteio;uvria_SuspensaoTime_3 *regras;uvria_MesTime_3 *mes;uvria_ExtraPartida_3 *extra;} uvria_DepoisJogo_3;
static void uvria_popularidade_3(int resultado,const uvria_ExtraPartida_3 *extra)
{
    float atual=uvria_CSeason_GetUserPopularity();uvria_TorneioTime_3 *t=uvria_CSeason_GetSpecificTournament(0);
    int id=uvria_CSeason_GetUserTeamID(),pos=uvria_CTournament_GetTeamExpectedFinishIndex(t,id),times=uvria_CTournament_GetNumStartingTeams(t);
    float peso=(float)pos/(float)times+1.0f,ajuste=0.0f;
    if(resultado==1) ajuste=-uvria_XMATH_InterpolateClampFloat(atual,0.1f,1.0f,0.0005f,0.025f)/peso;
    else if(!resultado) {
        ajuste=uvria_XMATH_InterpolateClampFloat(atual,0.0f,0.9f,0.025f,0.0005f);
        if(extra->especial) ajuste+=0.05f;ajuste*=peso;
    }
    uvria_CSeason_AdjustUserPopularity(ajuste);
}
static void uvria_disciplina_time_3(uvria_CTeam_3 *t,uvria_FichaTime_3 *f,uvria_TSeasonPlayerState *e,const uvria_DepoisJogo_3 *d)
{
    if(f->cartao==1) {
        int n=uvria_CSeason_GetActiveTournamentIndex();
        if(n!=10) {if(n==-1) ++e->suspenso[13];else ++e->amarelos[n];}
        uvria_CSeasonMonthlyInfo_IncYellowCards(d->mes);
    }
    if(f->cartao==2) {
        if(uvria_CTeamManagement_CanSuspendPlayer(t->tecnico))
            uvria_CSeason_SuspendPlayer(f,e,true,uvria_CMatchSetup_GetOpponentTeamID(0));
        uvria_CSeasonMonthlyInfo_IncRedCards(d->mes);
    }
    unsigned amarelos=d->indice==-1?e->suspenso[13]:e->amarelos[d->indice];
    if((int)amarelos>=uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(d->regras) && uvria_CTeamManagement_CanSuspendPlayer(t->tecnico))
        uvria_CSeason_SuspendPlayer(f,e,false,uvria_CMatchSetup_GetOpponentTeamID(0));
}
static bool uvria_carga_time_3(uvria_FichaTime_3 *f,const uvria_DepoisJogo_3 *d,bool sorteado)
{
    if(!d->simulado && f->condicao<18375) {
        int sorteio=uvria_XSYS_Random(2);if(sorteado || !sorteio)return true;
    } else if(sorteado) return true;
    int setor=f->setor;
    if(!setor) {f->condicao=37500;return false;}
    if(d->simulado) {
        float perda=setor==1?750.0f:setor==2||setor==3?1500.0f:0.0f;
        f->condicao=(int)((float)f->condicao-perda);
    } else {
        float taxa=setor==1?0.11f:setor==2?0.23f:setor==3?0.3f:0.0f;
        float ganho=uvria_XMATH_InterpolateClampFloat((float)f->folego,0.0f,100.0f,0.0f,taxa);
        f->condicao=(int)(ganho*37500.0f+(float)f->condicao);
    }
    f->condicao=uvria_XMATH_Clamp(f->condicao,18375,37500);return false;
}
static void uvria_moral_time_3(uvria_TSeasonPlayerState *e,const uvria_DepoisJogo_3 *d,bool titular,bool entrou,bool saiu)
{
    if(titular&&!entrou)e->moral+=2;
    if(entrou)++e->moral;
    if(saiu && e->moral)--e->moral;
    if(!titular&&!entrou)e->moral=e->moral>=2?e->moral-2:0;
    if(titular||entrou||saiu) {
        if(!d->resultado)e->moral+=d->extra->especial?10:2;
        else if(d->resultado==1)e->moral=e->moral>=3?e->moral-3:0;
        else ++e->moral;
    }
    e->moral=uvria_XMATH_Clamp(e->moral,0,100);
}
static bool uvria_pos_jogador_3(uvria_CTeam_3 *t,int i,const uvria_DepoisJogo_3 *d)
{
    uvria_FichaTime_3 *f=&t->jogadores[i];uvria_TSeasonPlayerState *e=uvria_CTeamManagement_GetSeasonPlayerStateByID(t->tecnico,f->id);
    bool entrou=false,saiu=false;
    if(!d->simulado){entrou=(f->substituicao&4)!=0;saiu=(f->substituicao&8)!=0;}
    if(!f || !e)return true;
    if(d->simulado){int r=uvria_XSYS_Random(1000);if(!r) f->cartao=2;else if(r<10) f->cartao=1;}
    if(uvria_CTeamManagement_GetFixedPlayerID(t->tecnico)==f->id) {
        f->condicao=37500;e->energia=37500;
        if(d->indice==-1)e->moral=0;else e->suspenso[d->indice]=0;
        return true;
    }
    bool lesionado=d->sorteio&&i==d->alvo_lesao;
    if(i>=11&&!entrou&&!saiu) {
        if(f->condicao!=18374 || !e->lesao) {f->condicao=(int)((float)f->condicao+7500.0f);f->condicao=uvria_XMATH_Clamp(f->condicao,18375,37500);}
    } else {uvria_disciplina_time_3(t,f,e,d);lesionado=uvria_carga_time_3(f,d,lesionado);}
    uvria_moral_time_3(e,d,i<11,entrou,saiu);
    if(lesionado) uvria_CSeason_InjurePlayer(f,e);
    else if(f->condicao!=18374 || !e->lesao) f->condicao=uvria_XMATH_Clamp(f->condicao,18375,37500);
    int energia=f->condicao;e->energia=energia;
    return f->condicao==energia && uvria_GL_IsEnergyValid(energia);
}
/* _ZN5CTeam16ProcessPostMatchEv @003179b4
*/
bool uvria_CTeam_ProcessPostMatch(uvria_CTeam_3 *este)
{
    uvria_DepoisJogo_3 d;d.regras=uvria_CSeason_GetSuspensionInfo();d.indice=uvria_CSeasonSuspensionInfo_GetTournIndex(d.regras);
    int n=este->total_jogadores;uvria_PlacarTime_3 *placar=uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo);
    d.extra=uvria_CSeasonPerTurnInfo_GetCurUserMatchOtherInfo(&uvria_MC_tPerTurnInfo);int pro=-1,contra=-1;
    d.resultado=uvria_MCU_GetMatchResult(placar,&pro,&contra);
    if(uvria_CSeason_GetIsManagerMode())uvria_popularidade_3(d.resultado,d.extra);
    if(uvria_CSeason_CheckAboutToEnterNewWeek())uvria_CTeamManagement_ReduceInjuries(este->tecnico);
    uvria_CTeamManagement_ReduceSuspensions(este->tecnico);
    d.mes=uvria_CSeason_GetMonthlyInfo();uvria_CSeasonMonthlyInfo_IncGoalsFor(d.mes,pro);uvria_CSeasonMonthlyInfo_IncGoalsAgainst(d.mes,contra);
    if(!contra)uvria_CSeason_IncMonthlyCleanSheets();
    if(!d.resultado)uvria_CSeasonMonthlyInfo_SetWonGame(d.mes);else if(d.resultado==1)uvria_CSeasonMonthlyInfo_SetBeaten(d.mes);
    d.simulado=uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo);
    d.sorteio=uvria_XSYS_Random(4)==0;d.alvo_lesao=(int32_t)(1u+uvria_XSYS_Random(10));
    for(int i=0;i<n;i++) if(!uvria_pos_jogador_3(este,i,&d))return false;
    return true;
}

typedef struct {uint8_t d0[0x8abe + UVRIA_PONTEIROS(93)], partida_independente;} uvria_GameEstadoTime_3;
UVRIA_JOGO(tGame) extern uvria_GameEstadoTime_3 uvria_tGame;

