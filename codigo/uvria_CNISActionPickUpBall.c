/* Ação de pegar a bola na cena. */
#include "uvria_CNISActionPickUpBall.h"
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
UVRIA_JOGO(_ZTV20CNISActionPickUpBall) extern const void *const uvria_vt_CNISActionPickUpBall[];
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *valor);
static uvria_CNISAction *limpa_posicao(uvria_CNISActionPickUpBall *este)
{
    este->acao.vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISActionPickUpBall + 2);
    uvria_CNISRelVariable_destroi(&este->posicao);
    return uvria_CNISAction_destroi(&este->acao);
}

/* _ZN20CNISActionPickUpBallD1Ev @002e5d1c */
uvria_CNISActionPickUpBall *uvria_CNISActionPickUpBall_destroi(uvria_CNISActionPickUpBall *este)
{
    return (uvria_CNISActionPickUpBall *)limpa_posicao(este);
}

/* _ZN20CNISActionPickUpBallD0Ev @002e5d58 */
void uvria_CNISActionPickUpBall_destroi_e_apaga(uvria_CNISActionPickUpBall *este)
{
    limpa_posicao(este);
    uvria_apaga(este);
}
