/* Atualização da comemoração do jogador. */
#include "uvria_CNISActionHappy.h"
#include "uvria_CPlayer.h"
#include "uvria_CNISScene.h"
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao, *acao_atual;
    void *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao, int distancia);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN15CNISActionHappy8PlayAnimEP7CPlayer) extern void uvria_CNISActionHappy_PlayAnim(uvria_CNISActionHappy *este, uvria_CPlayer *jogador);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao, int delta);

/* _ZN15CNISActionHappy7ProcessEi @002e4820
*/
int uvria_CNISActionHappy_Process(uvria_CNISActionHappy *este, int delta)
{
    uvria_CPlayer *j = este->acao.sequencia->jogador;
    if (este->modo == 0) {
        uvria_CPlayer_SetMoveDest_ponto(j, uvria_XMATH_Project(j->rot, 0x28000));
    } else if (este->modo > 2) {
        return uvria_CNISAction_Process(&este->acao, delta);
    }
    if ((int16_t)este->acao.tempo >= este->espera && este->animacao != (uint32_t)j->animacao) {
        uvria_CNISActionHappy_PlayAnim(este, j);
        if (este->modo == 0) este->modo = uvria_XSYS_Random(2) ? 0 : 2;
        else if (este->modo == 1) este->modo = 0;
        if (este->modo == 2) este->espera = uvria_XSYS_Random(60);
        else if (este->modo == 0) este->espera = (uint32_t)uvria_XSYS_Random(90) + 30;
    }
    return uvria_CNISAction_Process(&este->acao, delta);
}
