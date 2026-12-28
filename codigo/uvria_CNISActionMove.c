/* Posicionamento do jogador na cena. */
#include "uvria_CNISActionMove.h"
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

UVRIA_JOGO(_ZTV14CNISActionMove) extern const void *const uvria_vt_CNISActionMove[];
UVRIA_JOGO(_ZN13CNISDirectionD1Ev) extern uvria_CNISDirection *uvria_CNISDirection_destroi(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISAction *limpa_componentes(uvria_CNISActionMove *este)
{
    este->acao.vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISActionMove + 2);
    uvria_CNISDirection_destroi(&este->direcao_final);
    uvria_CNISDirection_destroi(&este->direcao);
    uvria_CNISRelVariable_destroi(&este->alvo);
    return uvria_CNISAction_destroi(&este->acao);
}

/* _ZN14CNISActionMoveD1Ev @002e5808 */
uvria_CNISActionMove *uvria_CNISActionMove_destroi(uvria_CNISActionMove *este)
{
    return (uvria_CNISActionMove *)limpa_componentes(este);
}

/* _ZN14CNISActionMoveD0Ev @002e5858 */
void uvria_CNISActionMove_destroi_e_apaga(uvria_CNISActionMove *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}
