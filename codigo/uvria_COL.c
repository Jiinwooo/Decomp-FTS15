/* Colisão da bola com os ossos animados e limites junto às bandeiras. */
#include "uvria_COL.h"
UVRIA_JOGO(cBall) extern uvria_BolaCOL uvria_cBall;
UVRIA_JOGO(tGame) extern uvria_PartidaCOL uvria_tGame;
UVRIA_JOGO(COL_tBoneInfo) extern uvria_OssoCOL uvria_COL_tBoneInfo[14];
UVRIA_JOGO(COL_tBoneNodeInfo) extern uvria_NoCOL uvria_COL_tBoneNodeInfo[36];
UVRIA_JOGO(_ZN12CAnimManager18ApplyBoneAnimationEP7CPlayer) extern void uvria_CAnimManager_ApplyBoneAnimation(uvria_JogadorCOL *);
UVRIA_JOGO(_ZN12CAnimManager20GetBoneWorldPositionEiP8TPoint3Di) extern void uvria_CAnimManager_GetBoneWorldPosition(int,uvria_TPoint3D *,int);
UVRIA_JOGO(_Z27UTILCOL_CapsuleCapsuleCheck8TPoint3DS_S_S_iiii) extern int uvria_UTILCOL_CapsuleCapsuleCheck(uvria_TPoint3D,uvria_TPoint3D,uvria_TPoint3D,uvria_TPoint3D,int,int,int,int);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *,int);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_JogadorCOL *,int,int,int);
static int soma(int a,int b){return (int32_t)((uint32_t)a+(uint32_t)b);}
static int dif(int a,int b){return (int32_t)((uint32_t)a-(uint32_t)b);}
static int absoluto(int a){return a<0?dif(0,a):a;}
static int sinal(int a){return a<0?-1:1;}

/* _Z23COL_PlayerBallCollisionP7CPlayer @002fae48
*/
int uvria_COL_PlayerBallCollision(uvria_JogadorCOL *j)
{
    if(j->distancia_bola>0x2400u || !uvria_tGame.colisao_ativa)return -1;
    uvria_CAnimManager_ApplyBoneAnimation(j);uvria_TPoint3D p=uvria_cBall.posicao,v=uvria_cBall.velocidade;
    uvria_TPoint3D fim={soma(p.x,v.x),soma(p.y,v.y),soma(p.z,v.z)};int alcance=uvria_cBall.alcance;
    for(int i=0;i<14;i++){
        const uvria_OssoCOL *osso=&uvria_COL_tBoneInfo[i];uvria_TPoint3D a,b;
        uvria_CAnimManager_GetBoneWorldPosition(osso->a,&a,j->rotacao);uvria_CAnimManager_GetBoneWorldPosition(osso->b,&b,j->rotacao);
        int ra=uvria_COL_tBoneNodeInfo[osso->a].raio,rb=uvria_COL_tBoneNodeInfo[osso->b].raio;
        if(uvria_UTILCOL_CapsuleCapsuleCheck(a,b,p,fim,ra>rb?ra:rb,0x1000,osso->tamanho,alcance))return i;
    }
    return -1;
}

/* _Z29COL_PlayerCornerFlagCollisionv @002fce5c
*/
void uvria_COL_PlayerCornerFlagCollision(void)
{
    for(unsigned i=0;i<22;i++){
        uvria_JogadorCOL *j=uvria_tGame.jogadores[i];int y=absoluto(j->posicao.y);
        if(y<=0x1b6000)continue;
        int x=absoluto(j->posicao.x);uvria_TPoint delta={dif(x,0x128000),dif(y,0x1b8000)};
        if(absoluto(delta.x)<0x2000 && absoluto(delta.y)<0x2000 && delta.x*delta.x+delta.y*delta.y<0x10000000){
            uvria_XMATH_Normalize(&delta,0x2000);
            uvria_CPlayer_SetPos(j,(int32_t)((uint32_t)sinal(j->posicao.x)*(uint32_t)soma(delta.x,0x128000)),(int32_t)((uint32_t)sinal(j->posicao.y)*(uint32_t)soma(delta.y,0x1b8000)),j->posicao.z);
        }
        x=absoluto(j->posicao.x);int faixa=dif(x,0x20000),fundo=delta.y,sy=sinal(j->posicao.y);
        if(faixa>=0x2000)continue;
        if(faixa< -0x1fff){
            int d=dif(fundo,0x15555);if(absoluto(d)<0x2000)j->posicao.y=sy*(d<0?0x1cb555:0x1cf555);
        }else if(fundo<0 && absoluto(faixa)<dif(0,fundo))j->posicao.y=sy*0x1b6000;
        else if(fundo<=0x15555 && x<=0x20000){
            j->posicao.x=sinal(j->posicao.x)*0x1e000;if(fundo>0x13555)j->posicao.y=sy*0x1cb555;
        }else if(fundo>dif(x,0xaaab)){
            if(fundo<0x17555)j->posicao.y=sy*0x1cf555;
        }else j->posicao.x=sinal(j->posicao.x)*0x22000;
    }
}
