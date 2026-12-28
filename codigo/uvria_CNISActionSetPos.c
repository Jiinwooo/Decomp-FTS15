/* Posicionamento do jogador na cena. */
#include "uvria_CNISActionSetPos.h"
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
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer *jogador, int x, int y, int z);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer *jogador, int face);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_CPlayer *jogador, int rot);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_CPlayer *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer *jogador, int rot, bool ja);
UVRIA_JOGO(_ZTV16CNISActionSetPos) extern const void *const uvria_vt_CNISActionSetPos[];
UVRIA_JOGO(_ZN13CNISDirectionD1Ev) extern uvria_CNISDirection *uvria_CNISDirection_destroi(uvria_CNISDirection *este);
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este);
static uvria_CNISAction *limpa_componentes(uvria_CNISActionSetPos *este)
{
    este->acao.vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISActionSetPos + 2);
    uvria_CNISDirection_destroi(&este->direcao);
    uvria_CNISRelVariable_destroi(&este->coordenadas);
    return uvria_CNISAction_destroi(&este->acao);
}

/* _ZN16CNISActionSetPosD1Ev @002e74b0 */
uvria_CNISActionSetPos *uvria_CNISActionSetPos_destroi(uvria_CNISActionSetPos *este)
{
    return (uvria_CNISActionSetPos *)limpa_componentes(este);
}

/* _ZN16CNISActionSetPosD0Ev @002e74f8 */
void uvria_CNISActionSetPos_destroi_e_apaga(uvria_CNISActionSetPos *este)
{
    limpa_componentes(este);
    uvria_apaga(este);
}

/* _ZN16CNISActionSetPos7ProcessEi @002e7624
*/
int uvria_CNISActionSetPos_Process(uvria_CNISActionSetPos *este, int delta)
{
    (void)delta;
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    uvria_CPlayer_SetPos(jogador, este->posicao.x, este->posicao.y, este->posicao.z);
    uvria_CPlayer_Stop(jogador, este->rotacao);
    uvria_CPlayer_ClearBlend(jogador);
    if (este->rotacao != -1) {
        uvria_CPlayer_SetFace(jogador, este->rotacao);
        uvria_CPlayer_SetRot(jogador, este->rotacao, true);
    } else uvria_CPlayer_SetFace_ponto(jogador, jogador->destino);
    return 1;
}
