/* Para o jogador e aplica a direção especificada na cena. */
#include "uvria_CNISActionStop.h"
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
UVRIA_JOGO(_ZTV14CNISActionStop) extern const void *const uvria_vt_CNISActionStop[];
UVRIA_JOGO(_ZN13CNISDirectionD1Ev) extern uvria_CNISDirection *uvria_CNISDirection_destroi(uvria_CNISDirection *direcao);
UVRIA_JOGO(_ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint) extern int uvria_CNISDirection_GetRotation(uvria_CNISDirection *direcao, const uvria_CNISScene *cena, uvria_TPoint *ponto);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer *jogador, int rotacao, bool ja);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer *jogador, int face);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer *jogador);
static uvria_CNISAction *limpa_parada(uvria_CNISActionStop *este)
{
    este->acao.vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISActionStop + 2);
    uvria_CNISDirection_destroi(&este->direcao);
    return uvria_CNISAction_destroi(&este->acao);
}

/* _ZN14CNISActionStopD2Ev @002e77a0 */
uvria_CNISActionStop *uvria_CNISActionStop_destroi(uvria_CNISActionStop *este)
{
    return (uvria_CNISActionStop *)limpa_parada(este);
}

/* _ZN14CNISActionStopD0Ev @002e77dc */
void uvria_CNISActionStop_destroi_e_apaga(uvria_CNISActionStop *este)
{
    limpa_parada(este);
    uvria_apaga(este);
}

/* _ZN14CNISActionStop4InitEP10CNISActionP13CNISPlayerSeq @002e7820
*/
void uvria_CNISActionStop_Init(uvria_CNISActionStop *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    if (este->acao.atualiza_ao_iniciar && este->direcao.variavel && este->direcao.variavel->tipo != 2) {
        uvria_CPlayer *jogador = este->acao.sequencia->jogador;
        uvria_TPoint posicao = {jogador->posicao.x, jogador->posicao.y};
        este->rotacao = uvria_CNISDirection_GetRotation(&este->direcao, este->acao.sequencia->cena, &posicao);
        if (!este->suaviza) uvria_CPlayer_ClearBlend(jogador);
    }
    este->acao.tempo = 0;
}

/* _ZN14CNISActionStop7ProcessEi @002e7898
 * PLY_ACT_OK devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
int uvria_CNISActionStop_Process(uvria_CNISActionStop *este, int delta)
{
    (void)delta;
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    if (uvria_PLY_ACT_OK(jogador) != 1) return 0;
    uvria_CPlayer_Stop(jogador, este->rotacao);
    if (este->rotacao != -1 && !este->suaviza) uvria_CPlayer_SetRot(jogador, este->rotacao, true);
    return 1;
}
