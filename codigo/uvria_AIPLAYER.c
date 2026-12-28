/* Decisões da IA do jogador e entradas do controle. */
#include "uvria_CPlayer.h"
#include "uvria_CBallProj.h"
typedef struct { uint8_t dados[12];uvria_CPlayer *jogador;uint8_t desc_10[0x4d - 0x10],carrinho,desc_4e[4],finta,desc_53;int tipo_finta;uint8_t desc_58[0x74 - 0x58];int direcao; } uvria_Controle_ia;
UVRIA_LAYOUT32(uvria_Controle_ia,direcao,0x74);
typedef struct { uint8_t inicio[0x8e3c + UVRIA_PONTEIROS(101)];int pressao[2]; } uvria_TGame_ia;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(tGame) extern uvria_TGame_ia uvria_tGame;
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_CBallProj *b,uvria_TPoint *pos,int tempo);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_CPlayer *j,uvria_TPoint p);
UVRIA_JOGO(_Z27ACT_PressureDribblerProcessP7CPlayerii) extern void uvria_ACT_PressureDribblerProcess(uvria_CPlayer *j,int time,int camisa);
UVRIA_JOGO(_Z27AIPLAYER_DribbleTowardsGoalP11TControllerb) extern void uvria_AIPLAYER_DribbleTowardsGoal(uvria_Controle_ia *c,bool rapido);
/* _Z34AIPLAYER_EvaluateDefensivePressureP7CPlayer @002abed0 */
int uvria_AIPLAYER_EvaluateDefensivePressure(uvria_CPlayer *jogador)
{
    (void)jogador; return 0xc00;
}
/* _Z29AIPLAYER_DefensiveSlideTackleP11TController @002ac6a8 */
int uvria_AIPLAYER_DefensiveSlideTackle(uvria_Controle_ia *controle)
{
    uvria_TPoint alvo;uvria_CBallProj_GetTimePos(&uvria_cBallProj,&alvo,12);
    controle->carrinho=1;controle->direcao=(int16_t)uvria_CPlayer_GetRotPoint(controle->jogador,alvo);return 1;
}
/* _Z24AIPLAYER_DefensiveTackleP7CPlayer @002ac894 */
int uvria_AIPLAYER_DefensiveTackle(uvria_CPlayer *jogador)
{
    uvria_ACT_PressureDribblerProcess(jogador,jogador->desconhecido_2c,jogador->desconhecido_2d);return 1;
}
/* _Z22AIPLAYER_OffensiveDeekP7CPlayerP11TController @002acd70 */
int uvria_AIPLAYER_OffensiveDeek(uvria_CPlayer *jogador,uvria_Controle_ia *controle)
{
    (void)jogador;controle->finta=30;controle->tipo_finta=6;return 1;
}
/* _Z34AIPLAYER_OffensiveDribbleGoalwardsP7CPlayerP11TController @002ad950
*/
int uvria_AIPLAYER_OffensiveDribbleGoalwards(uvria_CPlayer *jogador,uvria_Controle_ia *controle)
{
    uvria_AIPLAYER_DribbleTowardsGoal(controle,uvria_tGame.pressao[jogador->desconhecido_2c]>0x800);return 1;
}
/* _Z29AIPLAYER_OffensiveDribbleStopP7CPlayerP11TController @002ada00 */
int uvria_AIPLAYER_OffensiveDribbleStop(uvria_CPlayer *jogador,uvria_Controle_ia *controle)
{
    (void)jogador;controle->direcao=-1;return 1;
}
