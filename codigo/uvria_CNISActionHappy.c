/* Comemoração individual de um jogador. */
#include "uvria_CNISActionHappy.h"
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

UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_CPlayer *jogador);
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador, int animacao);

/* _ZN15CNISActionHappyD1Ev @002e46b4 */
uvria_CNISActionHappy *uvria_CNISActionHappy_destroi(uvria_CNISActionHappy *este)
{
    return (uvria_CNISActionHappy *)uvria_CNISAction_destroi(&este->acao);
}
/* _ZN15CNISActionHappyD0Ev @002e46b8 */
void uvria_CNISActionHappy_destroi_e_apaga(uvria_CNISActionHappy *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}
/* _ZN15CNISActionHappy4InitEP10CNISActionP13CNISPlayerSeq @002e473c
*/
void uvria_CNISActionHappy_Init(uvria_CNISActionHappy *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    if (jogador->rot_destino == -1 && uvria_XSYS_Random(5)) {
        este->modo = 2;
    } else {
        switch (uvria_XSYS_Random(3)) {
        case 0: este->modo = 0; break;
        case 1: este->modo = 2; break;
        case 2: este->modo = 1; break;
        }
    }
    if (este->modo == 0) este->espera = (uint32_t)uvria_XSYS_Random(90) + 30;
    else if (este->modo == 1 || este->modo == 2) este->espera = uvria_XSYS_Random(60);
    uvria_CPlayer_ClearBlend(jogador);
}
/* _ZN15CNISActionHappy8PlayAnimEP7CPlayer @002e4914
 * PLY_ACT_OK devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
void uvria_CNISActionHappy_PlayAnim(uvria_CNISActionHappy *este, uvria_CPlayer *jogador)
{
    static const uint16_t curta[] = {786,787};
    static const uint16_t gestos[] = {803,807,809,804,808,810};
    static const uint16_t pulos[] = {586,587,508,1046,1047,585};
    if (uvria_PLY_ACT_OK(jogador) != 1) return;
    switch (este->modo) {
    case 0: este->animacao = curta[uvria_XSYS_Random(2)]; break;
    case 1: este->animacao = gestos[uvria_XSYS_Random(6)]; break;
    case 2: este->animacao = pulos[uvria_XSYS_Random(6)]; break;
    }
    uvria_CPlayer_SetAnim(jogador, este->animacao);
    jogador->estado = UVRIA_JOGADOR_CENA;
}
