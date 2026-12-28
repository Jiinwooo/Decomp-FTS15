/* Aplica uma rotação relativa da cabeça e acompanha o tempo da ação. */
#include "uvria_CNISPlayerSeq.h"
UVRIA_JOGO(_ZN7CPlayer22CancelHeadInputControlEv) extern void uvria_CPlayer_CancelHeadInputControl(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer13SetHeadRotRelEib) extern void uvria_CPlayer_SetHeadRotRel(uvria_CPlayer *jogador, int rotacao, bool imediato);
/* _ZN14CNISHeadAction7ProcessEi @002ed5bc
*/
int uvria_CNISHeadAction_Process(uvria_CNISHeadAction *este, int delta)
{
    uvria_CPlayer *jogador = este->sequencia->jogador;
    if (este->tipo == 3) {
        uvria_CPlayer_CancelHeadInputControl(jogador);
        return 1;
    }
    if (este->tipo < 3) {
        int angulo = ((jogador->cabeca_rot + 8192) & 16383) - 8192;
        if (este->tipo == 2) {
            uvria_CPlayer_SetHeadRotRel(jogador, angulo, false);
            if (este->rotacao <= este->tempo) return 1;
        } else {
            int diferenca = angulo - este->rotacao;
            if (diferenca > -4 && diferenca < 4) return 1;
            uvria_CPlayer_SetHeadRotRel(jogador, este->rotacao, false);
        }
    }
    este->tempo += (uint16_t)delta;
    return 0;
}
