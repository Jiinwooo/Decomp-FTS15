/* Desloca o jogador escondido sem mexer na altura atual. */
#include "uvria_CNISActionHide.h"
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
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao, int delta);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer *jogador, int x, int y, int z);

/* _ZN14CNISActionHideD1Ev @002e4a10 */
uvria_CNISActionHide *uvria_CNISActionHide_destroi(uvria_CNISActionHide *este)
{
    return (uvria_CNISActionHide *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN14CNISActionHideD0Ev @002e4a14 */
void uvria_CNISActionHide_destroi_e_apaga(uvria_CNISActionHide *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN14CNISActionHide4InitEP10CNISActionP13CNISPlayerSeq @002e4a24 */
void uvria_CNISActionHide_Init(uvria_CNISActionHide *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
}

/* _ZN14CNISActionHide7ProcessEi @002e4a28 */
int uvria_CNISActionHide_Process(uvria_CNISActionHide *este, int delta)
{
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    uvria_CPlayer_SetPos(jogador, este->destino.x, este->destino.y, jogador->posicao.z);
    return uvria_CNISAction_Process(&este->acao, delta);
}
