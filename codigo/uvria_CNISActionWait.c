/* Enquanto espera, o jogador mantém a orientação atual. */
#include "uvria_CNISActionWait.h"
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
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer *jogador, int rotacao);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao, int delta);

/* _ZN14CNISActionWaitD1Ev @002e79d8 */
uvria_CNISActionWait *uvria_CNISActionWait_destroi(uvria_CNISActionWait *este)
{
    return (uvria_CNISActionWait *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN14CNISActionWaitD0Ev @002e79dc */
void uvria_CNISActionWait_destroi_e_apaga(uvria_CNISActionWait *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN14CNISActionWait4InitEP10CNISActionP13CNISPlayerSeq @002e79ec */
void uvria_CNISActionWait_Init(uvria_CNISActionWait *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
}

/* _ZN14CNISActionWait7ProcessEi @002e79f0
*/
int uvria_CNISActionWait_Process(uvria_CNISActionWait *este, int delta)
{
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    uvria_CPlayer_SetFace(jogador, jogador->rot);
    if ((int16_t)este->acao.tempo > este->espera) return 1;
    return uvria_CNISAction_Process(&este->acao, delta);
}
