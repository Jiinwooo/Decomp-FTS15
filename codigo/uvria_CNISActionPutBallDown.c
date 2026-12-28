/* Ação de colocar a bola no chão. */
#include "uvria_CNISActionPutBallDown.h"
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
UVRIA_JOGO(_ZTV21CNISActionPutBallDown) extern const void *const uvria_vt_CNISActionPutBallDown[];
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *valor);
static uvria_CNISAction *limpa_posicao(uvria_CNISActionPutBallDown *este)
{
    este->acao.vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISActionPutBallDown + 2);
    uvria_CNISRelVariable_destroi(&este->posicao);
    return uvria_CNISAction_destroi(&este->acao);
}

/* _ZN21CNISActionPutBallDownD2Ev @002e6988 */
uvria_CNISActionPutBallDown *uvria_CNISActionPutBallDown_destroi(uvria_CNISActionPutBallDown *este)
{
    return (uvria_CNISActionPutBallDown *)limpa_posicao(este);
}

/* _ZN21CNISActionPutBallDownD0Ev @002e69c4 */
void uvria_CNISActionPutBallDown_destroi_e_apaga(uvria_CNISActionPutBallDown *este)
{
    limpa_posicao(este);
    uvria_apaga(este);
}
