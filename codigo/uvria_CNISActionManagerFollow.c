/* Acompanha a posição do técnico dentro da área técnica. */
#include "uvria_CNISActionManagerFollow.h"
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
UVRIA_JOGO(_ZN18CNISRelativeConsts8GetIndexEPKc) extern int uvria_CNISRelativeConsts_GetIndex(const char *nome);
UVRIA_JOGO(_ZN23CNISActionManagerFollow14SetNewPositionEb) extern void uvria_CNISActionManagerFollow_SetNewPosition(uvria_CNISActionManagerFollow *este, bool inicia);

/* _ZN23CNISActionManagerFollowD2Ev @002e4e14 */
uvria_CNISActionManagerFollow *uvria_CNISActionManagerFollow_destroi(uvria_CNISActionManagerFollow *este)
{
    return (uvria_CNISActionManagerFollow *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN23CNISActionManagerFollowD0Ev @002e4e18 */
void uvria_CNISActionManagerFollow_destroi_e_apaga(uvria_CNISActionManagerFollow *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN23CNISActionManagerFollow4InitEP10CNISActionP13CNISPlayerSeq @002e4e28 */
void uvria_CNISActionManagerFollow_Init(uvria_CNISActionManagerFollow *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    este->canto_longe = uvria_CNISRelativeConsts_GetIndex("REL_VEC_TECHAREA_CORNER_FAR0");
    este->canto_perto = uvria_CNISRelativeConsts_GetIndex("REL_VEC_TECHAREA_CORNER_CLOSE0");
    uvria_CNISActionManagerFollow_SetNewPosition(este, true);
}
