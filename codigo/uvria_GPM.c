/* Rejeita o drible se a bola saiu do semiplano à frente do jogador. */
#include "uvria_CPlayer.h"
UVRIA_JOGO(cBall) extern uvria_TPoint3D uvria_cBall;
extern float sinf(float);extern float cosf(float);
/* _Z18GPM_DribbleIsValidP7CPlayer @002db6e8
*/
bool uvria_GPM_DribbleIsValid(uvria_CPlayer *p)
{
    if(p->bola_distancia>0x3000u || (!p->cabeca_presa && p->bola_distancia>0x1000u) || uvria_cBall.z>0x4000){
        if(p->estado!=6){
            float r=(float)(2u*p->rot)*3.1415927f*0.00006103515625f;
            int sx=(int)((double)sinf(r)*16384.0)/16,cy=(int)((double)cosf(r)*16384.0)/16;
            uint32_t dx=(uint32_t)uvria_cBall.x-(uint32_t)p->posicao.x,dy=(uint32_t)uvria_cBall.y-(uint32_t)p->posicao.y;
            if((int32_t)(dx*(uint32_t)sx-dy*(uint32_t)cy)<0){p->cabeca_presa=false;return false;}
        }
    }
    return true;
}
