/* Partida: ocupação das zonas antes e depois de um reinício. */
#include "uvria_AIGAME_3.h"
UVRIA_JOGO(cBall) extern uvria_TPoint3D uvria_cBall;
UVRIA_JOGO(tGame) extern uvria_PartidaZona_3 uvria_tGame;
UVRIA_JOGO(_Z17GM_CalcPlayerDistv) extern void uvria_GM_CalcPlayerDist(void);
UVRIA_JOGO(_Z19AITEAM_MarkingReseti) extern void uvria_AITEAM_MarkingReset(int lado);
UVRIA_JOGO(_Z23AITEAM_ProcessBehaviourb) extern void uvria_AITEAM_ProcessBehaviour(bool inicio);
UVRIA_JOGO(_Z17GAI_GKGetPositionP7CPlayer) extern uvria_TPoint uvria_GAI_GKGetPosition(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v,int minimo,int maximo);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer_3 *j,int x,int y,int z);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_3 *j,uvria_TPoint p);
static void uvria_estende_zona_3(unsigned lado,int alvo)
{
    unsigned sinal=lado?0u-1:1;int linha=uvria_tGame.linha[lado];
    if((int32_t)(sinal*alvo+0xa0000)>(int32_t)(sinal*linha))
        uvria_tGame.linha[lado]=(uint32_t)alvo+sinal*0xa0000;
}
static bool uvria_posiciona_goleiro_3(int lado,uvria_CPlayer_3 *j,uvria_TPoint *p)
{
    if(uvria_tGame.fase==4 && (uvria_tGame.flag_reinicio || uvria_tGame.distancia[1-uvria_tGame.lado]<0x258000)){
        uvria_tGame.espera=0;p->x=uvria_tGame.reinicio.x>0?-0xaaaa:0xaaaa;p->y=lado?0x1b8000:-0x1b8000;
    }else *p=uvria_GAI_GKGetPosition(j);
    if(uvria_tGame.lado==lado && (lado?uvria_tGame.reserva_b:uvria_tGame.reserva_a)<0){
        if(uvria_tGame.tempo>=10 || uvria_tGame.subfase!=1)return false;
        *p=(uvria_TPoint){0,lado?-0x108000:0x108000};
    }
    return true;
}
/* _Z24AIGAME_SetPlayersToZonesb @0029cb50
*/
void uvria_AIGAME_SetPlayersToZones(bool imediato)
{
    uvria_GM_CalcPlayerDist();
    if(imediato)for(int lado=0;lado<2;++lado){
        uvria_estende_zona_3(lado,uvria_cBall.y);
        for(int i=1;i<11;++i)uvria_estende_zona_3(lado,uvria_tGame.elenco[lado][i]->destino.y);
    }
    uvria_AITEAM_MarkingReset(0);uvria_AITEAM_MarkingReset(1);uvria_AITEAM_ProcessBehaviour(false);
    for(int lado=0;lado<2;++lado)for(int i=0;i<11;++i){
        uvria_CPlayer_3 *j=uvria_tGame.elenco[lado][i];uvria_TPoint p;
        if(i)p=j->destino;else if(!uvria_posiciona_goleiro_3(lado,j,&p))continue;
        p.x=uvria_XMATH_Clamp(p.x,-0x120000,0x120000);p.y=uvria_XMATH_Clamp(p.y,-0x1b4000,0x1b4000);
        if(imediato)uvria_CPlayer_SetPos(j,p.x,p.y,j->posicao.z);else uvria_CPlayer_SetMoveDest_ponto(j,p);
    }
}
