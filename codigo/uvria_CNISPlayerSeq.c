/* Encadeia as ações do corpo e da cabeça do jogador no roteiro. */
#include "uvria_CNISPlayerSeq.h"
UVRIA_JOGO(_ZN14CNISHeadAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISHeadAction_Init(uvria_CNISHeadAction *acao, uvria_CNISHeadAction *anterior, uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZN14CNISHeadAction7ProcessEi) extern int uvria_CNISHeadAction_Process(uvria_CNISHeadAction *acao, int delta);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer *jogador, int rotacao);
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_CNISScene *uvria_NIS_GetCurrentScene(void);
int uvria_CNISPlayerSeq_Process(uvria_CNISPlayerSeq *este, int delta);
int uvria_CNISPlayerSeq_ProcessAction(uvria_CNISPlayerSeq *este, int delta);

/* _ZN13CNISPlayerSeq4InitEP7CPlayer @002dfa3c */
int uvria_CNISPlayerSeq_Init(uvria_CNISPlayerSeq *este, uvria_CPlayer *jogador)
{
    este->tempo = 0;
    este->jogador = jogador;
    este->atual = este->primeira;
    este->cabeca_atual = este->cabeca;
    este->atual->vt->Init(este->atual, NULL, este);
    if (este->cabeca_atual) uvria_CNISHeadAction_Init(este->cabeca_atual, NULL, este);
    return uvria_CNISPlayerSeq_Process(este, 0);
}
/* _ZN13CNISPlayerSeq7ProcessEi @002dfa9c
*/
int uvria_CNISPlayerSeq_Process(uvria_CNISPlayerSeq *este, int delta)
{
    if (este->cabeca_atual && uvria_CNISHeadAction_Process(este->cabeca_atual, delta) == 1) {
        do {
            uvria_CNISHeadAction *anterior = este->cabeca_atual;
            este->cabeca_atual = anterior->proxima;
            if (!este->cabeca_atual) break;
            uvria_CNISHeadAction_Init(este->cabeca_atual, anterior, este);
        } while (este->cabeca_atual && uvria_CNISHeadAction_Process(este->cabeca_atual, delta));
    }
    if (uvria_CNISPlayerSeq_ProcessAction(este, delta) != 1) return 1;
    este->tempo += (uint16_t)delta;
    return 0;
}
/* _ZN13CNISPlayerSeq13ProcessActionEi @002dfb98
*/
int uvria_CNISPlayerSeq_ProcessAction(uvria_CNISPlayerSeq *este, int delta)
{
    uvria_CNISAction *acao = este->atual;
    if (!acao) {
        if (este->jogador) uvria_CPlayer_SetFace(este->jogador, este->jogador->rot);
    } else if (acao->vt->Process(acao, delta) == 1) {
        do {
            uvria_CNISAction *anterior = este->atual;
            este->atual = anterior->proxima;
            if (!este->atual) break;
            este->atual->vt->Init(este->atual, anterior, este);
        } while (este->atual && este->atual->vt->Process(este->atual, delta));
    }
    if ((uvria_NIS_GetCurrentScene()->opcoes & 8u) && este->jogador && este->jogador->posicao.z > 0) {
        uvria_TPoint3D *v = &este->jogador->velocidade;
        v->x /= 2;
        v->y /= 2;
        if (v->z < 0) v->z += 98;
    }
    return este->atual != NULL;
}
