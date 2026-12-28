/* Escolha do comportamento de espera do jogador durante uma cena. */
#include "uvria_CNISActionIdle.h"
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
    uint8_t desconhecido_0[0x1e7c + UVRIA_PONTEIROS(35)];
    int32_t distancias[25][25];
} uvria_TGame_idle_2;
UVRIA_LAYOUT32(uvria_TGame_idle_2, distancias, 0x1e7c);
UVRIA_JOGO(tGame) extern uvria_TGame_idle_2 uvria_tGame;
UVRIA_JOGO(_ZN14CNISActionIdle16ms_iIdleAnimListE) extern uint16_t uvria_CNISActionIdle_ms_iIdleAnimList[13];
UVRIA_JOGO(g_vZero) extern const uvria_TPoint uvria_g_vZero;
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZNK7CNISAct16GetTriggerPlayerEii) extern uvria_CPlayer *uvria_CNISAct_GetTriggerPlayer(const uvria_CNISAct *ato, int indice, int grupo);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);

static unsigned indice_distancia(const uvria_CPlayer *j)
{
    return j->desconhecido_2d + 2u * j->desconhecido_2c;
}

/* _ZN14CNISActionIdle4InitEP10CNISActionP13CNISPlayerSeq @002e4ab8
*/
void uvria_CNISActionIdle_Init(uvria_CNISActionIdle *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    uvria_CPlayer *j = este->acao.sequencia->jogador;
    int distancia = 0; /* o valor inicial não é usado no caminho do oficial */
    if (j->desconhecido_2c != 2) {
        uvria_CPlayer *alvo = uvria_CNISAct_GetTriggerPlayer(este->acao.sequencia->cena->ato, 0, 0);
        if (alvo) distancia = uvria_tGame.distancias[indice_distancia(j)][indice_distancia(alvo)];
        else {
            uvria_TPoint posicao = {j->posicao.x, j->posicao.y};
            distancia = uvria_XMATH_DistanceSq(&posicao, &uvria_g_vZero);
        }
    }
    if (j->desconhecido_2c == 2 || distancia < 0x6400) {
        este->acao.modo_inicial = 3; /* transitório, substituído abaixo pelo sorteio */
        este->acao.modo_inicial = uvria_XSYS_Random(2) ? 3 : 0;
    } else if (distancia <= 0x64000) {
        este->acao.modo_inicial = uvria_XSYS_Random(2) ? 3 : 0;
    } else if (j->rot_destino == -1) {
        if (uvria_XSYS_Random(2)) este->acao.modo_inicial = 3;
    } else {
        este->acao.modo_inicial = uvria_XSYS_Random(2) ? 2 : 1;
    }
    if (!uvria_XSYS_Random(5)) return;
    if (este->acao.modo_inicial == 0 || este->acao.modo_inicial == 3)
        este->animacao = uvria_CNISActionIdle_ms_iIdleAnimList[uvria_XSYS_Random(5)];
    else if (uvria_XSYS_Random(2))
        este->animacao = uvria_CNISActionIdle_ms_iIdleAnimList[uvria_XSYS_Random(13)];
    este->inicio_animacao = uvria_XSYS_Random(300);
}
