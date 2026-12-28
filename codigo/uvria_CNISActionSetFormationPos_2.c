/* Leva um jogador até a posição de formação e volta-o ao centro. */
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
typedef struct {
    uint8_t inicio_do_item[0x4];
    uvria_TPoint posicoes[11];
    uint8_t desconhecido_58[0x5ac];
} uvria_Formacao_cena_2;
typedef struct {
    uint8_t desconhecido_0[0x7a2c + UVRIA_PONTEIROS(74)];
    uvria_Formacao_cena_2 equipes[2];
} uvria_TGame_formacao_2;
UVRIA_LAYOUT32(uvria_TGame_formacao_2, equipes[1], 0x8034);
UVRIA_JOGO(tGame) extern uvria_TGame_formacao_2 uvria_tGame;
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador, uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_CPlayer *jogador, int urgencia);
UVRIA_JOGO(_ZN6TPoint9MagnitudeEv) extern int uvria_TPoint_Magnitude(const uvria_TPoint *este);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_CPlayer *este, uvria_TPoint ponto);

/* _ZN25CNISActionSetFormationPos7ProcessEi @002e7258
*/
int uvria_CNISActionSetFormationPos_Process(uvria_CNISActionSetFormationPos *este, int delta)
{
    (void)delta;
    if (!este->acao.modo_inicial) return 1;
    uvria_CPlayer *j = este->acao.sequencia->jogador;
    uvria_TPoint alvo = uvria_tGame.equipes[j->desconhecido_2c].posicoes[j->desconhecido_2d];
    alvo.x = (int32_t)(0u - (uint32_t)alvo.x);
    alvo.y = (int32_t)(0u - (uint32_t)alvo.y);
    uvria_CPlayer_SetMoveDest_ponto(j, alvo);
    uvria_CPlayer_SetUrgency(j, 0);
    uvria_TPoint d = {(int32_t)((uint32_t)alvo.x - j->posicao.x), (int32_t)((uint32_t)alvo.y - j->posicao.y)};
    if (uvria_TPoint_Magnitude(&d) >= 0x400) return 0;
    uvria_CPlayer_SetFace_ponto(j, (uvria_TPoint){0, 0});
    return 1;
}
