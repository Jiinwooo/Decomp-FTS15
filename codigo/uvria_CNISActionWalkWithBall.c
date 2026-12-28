/* Jogador caminha com a posse na cena; devolve a bola ao fim da ação. */
#include "uvria_CNISActionWalkWithBall.h"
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
typedef struct { uint8_t desconhecido_0[37204 + UVRIA_PONTEIROS(104)]; int em_posse; uvria_CPlayer *dono; } uvria_TGame_caminhada;
UVRIA_LAYOUT32(uvria_TGame_caminhada, dono, 37208);
typedef struct { uvria_TPoint3D posicao; } uvria_CBall_caminhada;
UVRIA_JOGO(cBall) extern uvria_CBall_caminhada uvria_cBall;
UVRIA_JOGO(tGame) extern uvria_TGame_caminhada uvria_tGame;
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador, int animacao);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer *jogador, int rotacao, bool ja);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao, int delta);

/* _ZN22CNISActionWalkWithBallD1Ev @002e7af8 */
uvria_CNISActionWalkWithBall *uvria_CNISActionWalkWithBall_destroi(uvria_CNISActionWalkWithBall *este)
{
    return (uvria_CNISActionWalkWithBall *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN22CNISActionWalkWithBallD0Ev @002e7afc */
void uvria_CNISActionWalkWithBall_destroi_e_apaga(uvria_CNISActionWalkWithBall *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN22CNISActionWalkWithBall4InitEP10CNISActionP13CNISPlayerSeq @002e7b0c */
void uvria_CNISActionWalkWithBall_Init(uvria_CNISActionWalkWithBall *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    uvria_CPlayer_SetAnim(jogador, 788);
    uvria_CPlayer_ClearBlend(jogador);
    jogador->estado = UVRIA_JOGADOR_CENA;
    uvria_CPlayer_SetRot(jogador, jogador->rot, false);
}

/* _ZN22CNISActionWalkWithBall7ProcessEi @002e7b88
*/
int uvria_CNISActionWalkWithBall_Process(uvria_CNISActionWalkWithBall *este, int delta)
{
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    if ((int16_t)este->acao.tempo < este->duracao) {
        uvria_tGame.em_posse = 1;
        uvria_tGame.dono = jogador;
        uvria_CPlayer_SetRot(jogador, jogador->rot, false);
        return uvria_CNISAction_Process(&este->acao, delta);
    }
    uvria_tGame.dono = NULL;
    uvria_tGame.em_posse = 0;
    uvria_cBall.posicao = (uvria_TPoint3D){0,0,4096};
    uvria_CPlayer_Reset(jogador);
    return 1;
}
