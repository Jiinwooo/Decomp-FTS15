/* Troca de posições e entrada dos reservas. */
#include "uvria_CTeamManagement.h"
typedef struct {
    uint8_t d0[0xf4];uint32_t capitao;uint8_t df8[0x10ec-0xf8];uvria_TPlayerInfo *jogadores;void *reserva;uvria_CTeamManagement *tecnico;
} uvria_EquipeSUB_3;
typedef struct {uint8_t d0[0x2840 + UVRIA_PONTEIROS(35)];uvria_EquipeSUB_3 times[2];uint8_t d4a30[0x7a28-0x4a30 + UVRIA_PONTEIROS(33)], mudou, d7a29[0x91e0-0x7a29 + UVRIA_PONTEIROS(31)];int minuto;} uvria_PartidaSUB_3;
typedef struct {void *modelo;uint8_t d4[0xa4-4 + UVRIA_PONTEIROS(31)];uint32_t flags;} uvria_GfxSUB_3;
UVRIA_LAYOUT32(uvria_PartidaSUB_3,minuto,0x91e0);
UVRIA_JOGO(tGame) extern uvria_PartidaSUB_3 uvria_tGame;
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_GfxSUB_3 *uvria_placar_jogadores[33];
UVRIA_JOGO(dado_0076c138) extern int uvria_ultima_substituicao;
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_EquipeSUB_3 *e);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *e);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int uvria_CTeamLineup_GetID(const uvria_CTeamLineup *e,int n);
UVRIA_JOGO(_ZN15CTeamManagement6VerifyEv) extern void uvria_CTeamManagement_Verify(uvria_CTeamManagement *e);

UVRIA_JOGO(func_002ce74c) extern void uvria_SUB_TrocaJogadores(int t,int a,int b);
UVRIA_JOGO(_Z20SUB_PendingSubsCounti) extern int uvria_SUB_PendingSubsCount(int t);
static void uvria_sub_ajusta_titulares_3(int t){
    uvria_EquipeSUB_3 *e=&uvria_tGame.times[t];uvria_CTeamManagement *m=uvria_CTeam_GetTeamMan(e);
    for(int i=0;i<11;i++){
        int id=uvria_CTeamLineup_GetID(uvria_CTeamManagement_GetLineup(m),i);
        for(int j=0;j<11;j++)if(j!=i&&id==e->jogadores[j].id){uvria_SUB_TrocaJogadores(t,i,j);break;}
    }
}
static void uvria_sub_efetiva_trocas_3(int t){
    uvria_EquipeSUB_3 *e=&uvria_tGame.times[t];bool mudou=false;
    for(int i=0;i<11;i++){uint8_t s=e->jogadores[i].substituicao;if(!(s&16))continue;
        for(int k=11;k<18;k++){uint8_t r=e->jogadores[k].substituicao;
            if((r&16)&&!((r^s)&3)){uvria_SUB_TrocaJogadores(t,i,k);e->jogadores[i].substituicao&=~16u;e->jogadores[k].substituicao&=~16u;uvria_ultima_substituicao=uvria_tGame.minuto;mudou=true;}
        }
    }
    if(mudou){
        uvria_tGame.mudou=1;uvria_CTeamManagement_Verify(uvria_CTeam_GetTeamMan(e));
        for(int i=0;i<11;i++){uvria_GfxSUB_3 *g=uvria_placar_jogadores[t*11+i];if(e->jogadores[i].id==e->capitao)g->flags|=4u;else g->flags&=~4u;}
    }
}
/* _Z21SUB_SwapLineupPlayersbi @002ce394
*/
bool uvria_SUB_SwapLineupPlayers(bool imediata,int time){
    bool pendente=false;
    for(int t=0;t<2;t++)if(time==-1||time==t){uvria_sub_ajusta_titulares_3(t);if(imediata)uvria_sub_efetiva_trocas_3(t);else pendente|=uvria_SUB_PendingSubsCount(t)>0;}
    return pendente;
}
