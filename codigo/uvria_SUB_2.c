/* Substituições pendentes e sincronização dos jogadores da partida. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CGfxCharacter.h"
#include "uvria_CNISScene.h"

typedef struct {
    uint8_t desconhecido_0[0xf4];
    uint32_t capitao;
    uint8_t desconhecido_f8[0x10ec-0xf8];
    uvria_TPlayerInfo *jogadores;
    void *desconhecido_10f0;
    uvria_CTeamManagement *tecnico;
} uvria_CTeam_SUB_2;
UVRIA_LAYOUT32(uvria_CTeam_SUB_2,jogadores,0x10ec);
UVRIA_TAMANHO32(uvria_CTeam_SUB_2,0x10f8);
typedef struct {
    uint8_t desconhecido_0[7],equipe;
    uint8_t desconhecido_8[4];
    uvria_CPlayer *jogador;
    int8_t numero,desconhecido_11,origem,destino;
} uvria_TController_SUB_2;
UVRIA_LAYOUT32(uvria_TController_SUB_2,destino,0x13);
typedef struct {
    uint8_t desconhecido_0[4];
    uvria_TController_SUB_2 *lista[6]; int32_t individual;
} uvria_Controles_SUB_2;
UVRIA_TAMANHO32(uvria_Controles_SUB_2,32);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer *escalacao[2][11];
    uint8_t desconhecido_6c[0x2840-0x6c + UVRIA_PONTEIROS(10)];
    uvria_CTeam_SUB_2 times[2];
    uint8_t desconhecido_4a30[0x89bc-0x4a30 + UVRIA_PONTEIROS(40)];
    uvria_Controles_SUB_2 controles[2];
    uint8_t desconhecido_89fc[4];
    int32_t fase;
    uint8_t desconhecido_8a04[0x91d0-0x8a04 + UVRIA_PONTEIROS(12)];
    int32_t contador_sub;
} uvria_TGame_SUB_2;
UVRIA_LAYOUT32(uvria_TGame_SUB_2,times,0x2840);
UVRIA_LAYOUT32(uvria_TGame_SUB_2,controles,0x89bc);
UVRIA_LAYOUT32(uvria_TGame_SUB_2,contador_sub,0x91d0);
UVRIA_JOGO(tGame) extern uvria_TGame_SUB_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;

/* A lista de substituição da original só percorre 11 titulares e sete reservas. */
enum { UVRIA_SUB_TITULARES = 11, UVRIA_SUB_ESCALADOS = 18 };

static bool par_sub(uint8_t a,uint8_t b)
{
    return (b&UVRIA_SUB_PENDENTE) && !((a^b)&3);
}

/* _Z20SUB_PendingSubsCounti @002cdfec
*/
int uvria_SUB_PendingSubsCount(int time)
{
    const uvria_TPlayerInfo *p=uvria_tGame.times[time].jogadores;
    int total=0;
    for (int i=0;i<UVRIA_SUB_TITULARES;++i)
        if (p[i].substituicao&UVRIA_SUB_PENDENTE)
            for (int j=UVRIA_SUB_TITULARES;j<UVRIA_SUB_ESCALADOS;++j) if (par_sub(p[i].substituicao,p[j].substituicao)) ++total;
    return total;
}

/* _Z24SUB_GetSubPlayersByIndexiiRiS_ @002ce0f0
*/
bool uvria_SUB_GetSubPlayersByIndex(int time,int indice,int *titular,int *reserva)
{
    const uvria_TPlayerInfo *p=uvria_tGame.times[time].jogadores;
    int n=0;
    for (int i=0;i<UVRIA_SUB_TITULARES;++i) {
        uint8_t s=p[i].substituicao;
        if (!(s&UVRIA_SUB_PENDENTE)) continue;
        if (n==indice) {
            for (int j=UVRIA_SUB_TITULARES;j<UVRIA_SUB_ESCALADOS;++j) {
                if (par_sub(s,p[j].substituicao)) { *titular=i;*reserva=j;return true; }
            }
        }
        ++n;
    }
    return false;
}

/* _Z13SUB_CancelSubiiPi @002ce29c
*/
bool uvria_SUB_CancelSub(int time,int id,int *id_reserva)
{
    int n=uvria_SUB_PendingSubsCount(time);
    for (int k=0;k<n;++k) {
        int i,j;
        if (!uvria_SUB_GetSubPlayersByIndex(time,k,&i,&j)) continue;
        uvria_TPlayerInfo *p=uvria_tGame.times[time].jogadores;
        if (p[i].id!=id) continue;
        p[i].substituicao^=0x18;
        p[j].substituicao^=0x14;
        if (id_reserva) *id_reserva=p[j].id;
        return true;
    }
    return false;
}

typedef struct {
    uvria_CXGSModel *modelo;
    uint8_t desconhecido_4[0xa4-4 + UVRIA_PONTEIROS(31)];
    uint32_t flags;
} uvria_CGfxCharacter_SUB_2;
UVRIA_LAYOUT32(uvria_CGfxCharacter_SUB_2,flags,0xa4);
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_CGfxCharacter_SUB_2 *uvria_placar_jogadores[33];
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam_SUB_2 *este);
UVRIA_JOGO(_ZN15CTeamManagement6VerifyEv) extern void uvria_CTeamManagement_Verify(uvria_CTeamManagement *este);

/* _Z15SUB_UpdatePropsv @002ce838
*/
void uvria_SUB_UpdateProps(void)
{
    for (size_t time=0;time<sizeof uvria_tGame.times/sizeof *uvria_tGame.times;++time) {
        uvria_CTeam_SUB_2 *t=&uvria_tGame.times[time];
        uvria_CTeamManagement_Verify(uvria_CTeam_GetTeamMan(t));
        for (int i=0;i<UVRIA_SUB_TITULARES;++i) {
            uvria_CGfxCharacter_SUB_2 *g=uvria_placar_jogadores[time*11+i];
            if (t->jogadores[i].id==t->capitao) g->flags|=4u;
            else g->flags&=~4u;
        }
    }
}

UVRIA_JOGO(_ZN5CTeam11SwapPlayersEii) extern void uvria_CTeam_SwapPlayers(uvria_CTeam_SUB_2 *este,int a,int b);
UVRIA_JOGO(_ZN13CGfxCharacter11SetupPlayerEP11TPlayerInfobi) extern void uvria_CGfxCharacter_SetupPlayer(uvria_CGfxCharacter_SUB_2 *este,uvria_TPlayerInfo *jogador,bool b,int time);
UVRIA_JOGO(_ZN9CGameLoop19PlayerObjectsUpdateEv) extern void uvria_CGameLoop_PlayerObjectsUpdate(void);
UVRIA_JOGO(_Z23GL_BookingUpdateSentOffv) extern void uvria_GL_BookingUpdateSentOff(void);
UVRIA_JOGO(_ZN7CReplay5ResetEb) extern void uvria_CReplay_Reset(bool liga);

/* FUN_002de74c @002ce74c
*/
void uvria_SUB_TrocaJogadores(int time,int a,int b)
{
    uvria_CTeam_SUB_2 *t=&uvria_tGame.times[time];
    uvria_CTeam_SwapPlayers(t,a,b);
    if (a<11) uvria_CGfxCharacter_SetupPlayer(uvria_placar_jogadores[time*11+a],&t->jogadores[a],false,time);
    if (b<11) uvria_CGfxCharacter_SetupPlayer(uvria_placar_jogadores[time*11+b],&t->jogadores[b],false,time);
    uvria_CGameLoop_PlayerObjectsUpdate();
    uvria_GL_BookingUpdateSentOff();
    uvria_CReplay_Reset(true);
}

UVRIA_JOGO(_Z21SUB_SwapLineupPlayersbi) extern bool uvria_SUB_SwapLineupPlayers(bool imediata,int time);
UVRIA_JOGO(_Z13NIS_IsInQueue8ENISType) extern bool uvria_NIS_IsInQueue(int tipo);
UVRIA_JOGO(_Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb) extern void uvria_NIS_Start(int tipo,void (*inicio)(int),void (*processa)(uvria_CNISScene *,int),int indice,bool a,bool b);
UVRIA_JOGO(_Z21NISCallback_SubFinishi) extern void uvria_NISCallback_SubFinish(int fase);
UVRIA_JOGO(_Z22NISCallback_SubProcessP9CNISScenei) extern void uvria_NISCallback_SubProcess(uvria_CNISScene *cena,int fase);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int reacao);

static void troca_controle(uvria_TController_SUB_2 *c)
{
    if (c->origem<0 || c->destino<0) return;
    int i=c->destino;
    c->numero=c->origem=i;
    c->destino=-1;
    c->jogador=uvria_tGame.escalacao[c->equipe][i];
}

/* _Z20SUB_SubstitutionLoopv @002ce978
*/
void uvria_SUB_SubstitutionLoop(void)
{
    if (uvria_SUB_SwapLineupPlayers(false,-1)==1 && (uint32_t)uvria_tGame.fase-9u>=2) {
        uvria_tGame.contador_sub=0;
        if (!uvria_NIS_IsInQueue(6)) {
            uvria_NIS_Start(6,uvria_NISCallback_SubFinish,uvria_NISCallback_SubProcess,-1,false,false);
            if (uvria_CMatchSetup_ms_tInfo.modo!=7) uvria_SNDGAME_Crowd_PlayReaction(15);
        }
    }
    uvria_SUB_UpdateProps();
    troca_controle(uvria_tGame.controles[0].lista[0]);
    troca_controle(uvria_tGame.controles[1].lista[0]);
}
