/* Carreira: nova_e_estatisticas. */
#include "uvria_CSeason.h"
typedef struct uvria_CTournament uvria_CTournament;
typedef struct { int16_t id; uint8_t desconhecido_2[3],contagens[6],desconhecido_b; } uvria_EstatJogador;
typedef struct { uint16_t equipe; uint8_t desconhecido_2[6]; uvria_EstatJogador jogadores[32]; } uvria_EstatEquipe;
typedef struct { uint8_t desconhecido_0[0x2dc]; int32_t ano_base,desconhecido_2e0; } uvria_InfoAnoBase;
UVRIA_TAMANHO_FIXO(uvria_EstatEquipe,0x188);
static const uint8_t uvria_slots[14]={0,1,2,3,4,5,8,9,6,7,10,11,12,13};
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoAnoBase uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CCompFinanceC1Ev) extern uvria_CCompFinance *uvria_CCompFinance_cria(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN12CCompFinance9NewSeasonEv) extern void uvria_CCompFinance_NewSeason(uvria_CCompFinance *financas);;
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN15CSeasonSchedule4InitE9ESeasonIDii) extern void uvria_CSeasonSchedule_Init(uvria_CSeasonSchedule *calendario,int32_t temporada,int32_t divisao,int32_t ano);;
UVRIA_JOGO(_ZN7CSeason12FreePointersEv) extern void uvria_CSeason_FreePointers(void);;
UVRIA_JOGO(_ZN7CSeason16ResetStadiumInfoEv) extern void uvria_CSeason_ResetStadiumInfo(void);;
UVRIA_JOGO(_ZN7CSeason22SetupInitialLeagueTreeE9ESeasonID) extern void uvria_CSeason_SetupInitialLeagueTree(uvria_CSeason *este,int32_t temporada);;
UVRIA_JOGO(_ZN7CSeason25SetupNewSeasonTournamentsEv) extern void uvria_CSeason_SetupNewSeasonTournaments(uvria_CSeason *este);;
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *lista);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *gestao);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *gestao,int32_t time,int32_t tipo,uvria_CSeason *temporada,void *personalizado,uvria_TPlayerInfo *jogador);;
UVRIA_JOGO(_ZN11CTournament12DidUserEnterEv) extern bool uvria_CTournament_DidUserEnter(void *torneio);;
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(void *torneio);;
UVRIA_JOGO(_ZN11CTournament8GetStatsEv) extern const uvria_EstatEquipe *uvria_CTournament_GetStats(void *torneio);;
UVRIA_JOGO(_Z25MCU_UpdateTournamentStats13ETournamentID) extern bool uvria_MCU_UpdateTournamentStats(int32_t id);;

/* _ZN7CSeason14NewSeasonBasicEib9ESeasonIDiiib @00322e40
*/
void uvria_CSeason_NewSeasonBasic(int32_t semente, bool tecnico, int32_t temporada, int32_t ano, int32_t time, int32_t competicoes, bool reserva)
{
    (void)reserva;
    (void)uvria_CDataBase_IsTeamIDValid(time);
    uvria_temporada->modo_tecnico=tecnico;
    uvria_CSeason_FreePointers();
    uvria_temporada->temporada=temporada;
    uvria_temporada->competicoes_iniciais=(uint16_t)competicoes;
    uvria_temporada->competicoes_totais=uvria_temporada->competicoes_iniciais;
    uvria_temporada->competicoes_atuais=uvria_temporada->competicoes_iniciais;
    uvria_temporada->semente=(uint8_t)semente; uvria_temporada->formato=4; uvria_temporada->versao=2090;
    uvria_temporada->temporadas=(uint8_t)ano; uvria_temporada->temporadas_no_clube=0;
    uvria_temporada->popularidade=0.5f; uvria_temporada->time_do_usuario=(uint16_t)time;
    int ajuste=uvria_CConfig_GetVar(11);
    uvria_temporada->ano_inicial=(uint32_t)uvria_MC_tSeasonInfo[temporada].ano_base+(uint32_t)ajuste;
    uvria_temporada->simulando=1; uvria_CSeason_ResetStadiumInfo();
    for (int i=0;i<20;++i) uvria_CSeason_SetupInitialLeagueTree(uvria_temporada,i);
    uvria_temporada->premios_mensais=0; uvria_CSeason_SetupNewSeasonTournaments(uvria_temporada);
    int divisao=(uint16_t)uvria_temporada->arvore_avulsa;
    if (uvria_temporada->modo_tecnico) {
        divisao=-1;
        const uvria_ArvoreLigas *arvore=&uvria_temporada->arvores[uvria_temporada->temporada];
        for (int i=0;i<arvore->quantas && divisao<0;++i)
            for (int j=0;j<arvore->contagens[i];++j)
                if (arvore->times[i][j]==uvria_temporada->time_do_usuario) { divisao=i; break; }
    }
    uvria_CSeasonSchedule_Init(&uvria_temporada->calendario,uvria_temporada->temporada,divisao,uvria_temporada->temporadas);
    uvria_CTeamManagement_SetDefaults(&uvria_temporada->gestao,uvria_temporada->time_do_usuario,1,uvria_temporada,NULL,NULL);
    uvria_temporada->suspensoes.torneio=-1; uvria_temporada->limites_cartoes=0x201;
    uvria_temporada->financas=NULL;
    uint32_t id=uvria_temporada->temporada;
    if (uvria_temporada->modo_tecnico && (id>=20 || !(0x7fe00u&(1u<<id)))) {
        uvria_CCompFinance *financas=uvria_novo(sizeof(*financas),0,0);
        uvria_temporada->financas=uvria_CCompFinance_cria(financas);
    }
    if (uvria_temporada->financas) uvria_CCompFinance_NewSeason(uvria_temporada->financas);
}

/* _ZN7CSeason19GetOverallUserStatsEP19TTournamentTeamStat @0033a44c
*/
void uvria_CSeason_GetOverallUserStats(uvria_EstatEquipe *resultado)
{
    uvria_CTeamLineup *lista=uvria_CTeamManagement_GetLineup(&uvria_temporada->gestao);
    memset(resultado,0,sizeof(*resultado));
    resultado->equipe=uvria_temporada->time_do_usuario;
    if (uvria_CTeamLineup_GetNumPlayers(lista)>0) {
        int i=0;
        do {
            resultado->jogadores[i].id=uvria_CTeamLineup_GetID(lista,i); ++i;
        } while (i<uvria_CTeamLineup_GetNumPlayers(lista));
    }
    for (int indice=0;indice<14;++indice) {
        void *torneio=uvria_temporada->torneios[uvria_slots[indice]];
        if (!torneio) continue;
        int id=uvria_CTournament_GetID(torneio);
        if (!uvria_MCU_UpdateTournamentStats(id) || !uvria_CTournament_DidUserEnter(torneio)) continue;
        const uvria_EstatEquipe *times=uvria_CTournament_GetStats(torneio);
        int n=uvria_CTournament_GetNumStartingTeams(torneio);
        for (int i=0;i<n;++i) {
            if (times[i].equipe!=uvria_temporada->time_do_usuario) continue;
            for (int j=0;j<32;++j) {
                const uvria_EstatJogador *fonte=&times[i].jogadores[j];
                if (fonte->id==-1) continue;
                if (uvria_CTeamLineup_GetNumPlayers(lista)<=0) continue;
                int k=0;
                do {
                    uvria_EstatJogador *alvo=&resultado->jogadores[k];
                    if (alvo->id==fonte->id) {
                        for (int z=0;z<6;++z) alvo->contagens[z]+=fonte->contagens[z];
                        break;
                    }
                    ++k;
                } while (k<uvria_CTeamLineup_GetNumPlayers(lista));
            }
        }
    }
}
