/* Mantém o jogador em espera e dispara sua animação no instante configurado. */
#include "uvria_CNISActionIdle.h"
#include "uvria_CPlayer.h"
#include "uvria_CNISScene.h"
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao, *acao_atual;
    void *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq, cena, 0x18);

UVRIA_JOGO(_ZN10CNISActionD2Ev) extern uvria_CNISAction *uvria_CNISAction_destroi(uvria_CNISAction *acao);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZNK7CNISAct16GetTriggerPlayerEii) extern uvria_CPlayer *uvria_CNISAct_GetTriggerPlayer(const uvria_CNISAct *ato, int indice, int grupo);
UVRIA_JOGO(g_vZero) extern const uvria_TPoint uvria_g_vZero;
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer *jogador, int face);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer *jogador, int urgencia);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador, int animacao);

/* _ZN14CNISActionIdleD2Ev @002e4aa4 */
uvria_CNISActionIdle *uvria_CNISActionIdle_destroi(uvria_CNISActionIdle *este)
{
    return (uvria_CNISActionIdle *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN14CNISActionIdleD0Ev @002e4aa8 */
void uvria_CNISActionIdle_destroi_e_apaga(uvria_CNISActionIdle *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN14CNISActionIdle7ProcessEi @002e4c68
*/
int uvria_CNISActionIdle_Process(uvria_CNISActionIdle *este, int delta)
{
    (void)delta;
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    switch (este->acao.modo_inicial) {
    case 0: uvria_CPlayer_Stop(jogador, -1); break;
    case 1:
    case 2: {
        uvria_CPlayer *alvo = NULL;
        if (este->acao.modo_inicial == 1)
            alvo = uvria_CNISAct_GetTriggerPlayer(este->acao.sequencia->cena->ato, 0, 0);
        uvria_TPoint destino = alvo ? (uvria_TPoint){alvo->posicao.x, alvo->posicao.y} : uvria_g_vZero;
        uvria_CPlayer_SetMoveDest_ponto(jogador, destino);
        uvria_CPlayer_SetUrgency(jogador, 0);
        break;
    }
    }
    if (este->inicio_animacao != -1 && (int16_t)este->acao.tempo > este->inicio_animacao) {
        uvria_CPlayer_SetAnim(jogador, este->animacao);
        este->inicio_animacao = -1;
    }
    return 1;
}
