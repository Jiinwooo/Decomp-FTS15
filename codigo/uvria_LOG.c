/* Marcador e registro das bolas paradas. */
#include "uvria_CBall.h"
typedef struct { uint8_t inicio[0x8a3c + UVRIA_PONTEIROS(93)];int time_anterior,time;uint8_t desc_8a44[0x8a7c - 0x8a44];int time_salvo;
 uint8_t desc_8a80[0x1e], flag_a, flag_b, desc_8aa0[0x5d + UVRIA_PONTEIROS(2)], finalizado, ultimo, atual;int rotacao;} uvria_Partida_log;
UVRIA_LAYOUT32(uvria_Partida_log,rotacao,0x8b00);
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(tGame) extern uvria_Partida_log uvria_tGame;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z26LOG_SetPieceMarkerValidatev) extern void uvria_LOG_SetPieceMarkerValidate(void);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *v,int escala);
/* _Z18LOG_SetPieceFinishv @002c9dfc */
void uvria_LOG_SetPieceFinish(void)
{
    uvria_tGame.finalizado=1;uvria_tGame.atual=uvria_tGame.time;uvria_tGame.ultimo=uvria_tGame.time_anterior;uvria_tGame.time_salvo=uvria_tGame.time;
    uvria_tGame.flag_a=uvria_tGame.flag_b=0;
}
/* _Z22LOG_SetPieceMarkerInitv @002cb4d4
*/
void uvria_LOG_SetPieceMarkerInit(void)
{
    int lado=uvria_tGame.time;int extremo=lado ? -0x170000:0x170000;
    uvria_tGame.rotacao=uvria_XMATH_ArcTan((uint32_t)uvria_cBall.posicao.y-extremo,(uint32_t)uvria_G_vGoalPos[1-lado].x-uvria_cBall.posicao.x);uvria_LOG_SetPieceMarkerValidate();
}
/* _Z31LOG_SetPieceMarkerSetRotFromPos6TPoint @002cc1c0 */
void uvria_LOG_SetPieceMarkerSetRotFromPos(uvria_TPoint pos)
{
    uvria_TPoint d={(uint32_t)pos.x-uvria_cBall.posicao.x,(uint32_t)pos.y-uvria_cBall.posicao.y};uvria_XMATH_Normalize(&d,0x28000);
    uvria_tGame.rotacao=uvria_XMATH_ArcTan(0u-(uint32_t)d.y,d.x)&0x3fff;
}
