/* Acrescenta rotação à bola de acordo com os dados da animação de chute. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desconhecido_0[0xc + UVRIA_PONTEIROS(2)], flags, desconhecido_d[0x66-0xd + UVRIA_PONTEIROS(2)]; int16_t giro; } uvria_Animacao_gpa;
typedef struct { uint8_t desc[0x30];int estado; } uvria_Jogador_gpa;
typedef struct { uint8_t desc[0x20];int giro; } uvria_Bola_gpa;
UVRIA_JOGO(cBall) extern uvria_Bola_gpa uvria_cBall;
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Animacao_gpa *uvria_CPlayer_GetAnimData(uvria_Jogador_gpa *j);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int maximo);
UVRIA_JOGO(_ZN5CBall16CounterBallSpinZEi) extern void uvria_CBall_CounterBallSpinZ(uvria_Bola_gpa *bola,int quantidade);
/* _Z21GPA_KickAnimApplySpinP7CPlayer @00296ce0
*/
void uvria_GPA_KickAnimApplySpin(uvria_Jogador_gpa *j)
{
    const uvria_Animacao_gpa *a=uvria_CPlayer_GetAnimData(j);if(a->flags&1)return;
    int giro=a->giro;uvria_cBall.giro=(uint32_t)uvria_cBall.giro+giro*1024u+(uint32_t)uvria_XSYS_Random(512)-256u;
    if(j->estado!=14)uvria_CBall_CounterBallSpinZ(&uvria_cBall,96);
}
