/* Posiciona o jogador segundo as coordenadas da formação da equipe. */
#include "uvria_CNISActionSetFormationPos.h"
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
typedef struct { uint8_t inicio_do_item[0x4]; uvria_TPoint posicoes[11]; uint8_t desconhecido_58[0x5ac]; } uvria_Formacao_cena;
typedef struct { uint8_t desconhecido_0[0x7a2c + UVRIA_PONTEIROS(74)]; uvria_Formacao_cena equipes[2]; } uvria_TGame_formacao;
UVRIA_LAYOUT32(uvria_TGame_formacao, equipes[1], 0x8034);
UVRIA_JOGO(tGame) extern uvria_TGame_formacao uvria_tGame;
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer *jogador, int x, int y, int z);
UVRIA_JOGO(_ZN7CPlayer6SetRotE6TPointb) extern void uvria_CPlayer_SetRot_ponto(uvria_CPlayer *jogador, uvria_TPoint ponto, bool ja);

/* _ZN25CNISActionSetFormationPosD1Ev @002e71b4 */
uvria_CNISActionSetFormationPos *uvria_CNISActionSetFormationPos_destroi(uvria_CNISActionSetFormationPos *este)
{
    return (uvria_CNISActionSetFormationPos *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN25CNISActionSetFormationPosD0Ev @002e71b8 */
void uvria_CNISActionSetFormationPos_destroi_e_apaga(uvria_CNISActionSetFormationPos *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN25CNISActionSetFormationPos4InitEP10CNISActionP13CNISPlayerSeq @002e71c8
*/
void uvria_CNISActionSetFormationPos_Init(uvria_CNISActionSetFormationPos *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    if (este->acao.modo_inicial) return;
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    uvria_TPoint posicao = uvria_tGame.equipes[jogador->desconhecido_2c].posicoes[jogador->desconhecido_2d];
    uvria_CPlayer_ClearBlend(jogador);
    uvria_CPlayer_SetPos(jogador, 0u - (uint32_t)posicao.x, 0u - (uint32_t)posicao.y, jogador->posicao.z);
    uvria_CPlayer_SetRot_ponto(jogador, (uvria_TPoint){0,0}, true);
}
