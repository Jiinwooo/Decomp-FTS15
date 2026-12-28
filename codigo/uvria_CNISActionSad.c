/* Escolhe a animação e o atraso da reação de desapontamento. */
#include "uvria_CNISActionSad.h"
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
UVRIA_JOGO(_ZN7CPlayer7SetAnimEi) extern void uvria_CPlayer_SetAnim(uvria_CPlayer *jogador, int animacao);
void uvria_CNISActionSad_PlayAnim(uvria_CNISActionSad *este, uvria_CPlayer *jogador);
static const uint16_t uvria_desanimo[] = {484,785,784};
static const uint16_t uvria_lamentos[] = {512,694,482,694};
static const uint16_t uvria_reacoes[] = {700,791,793,795,797,799,801,792,794,796,798,800,802,1037,701};

/* _ZN13CNISActionSadD1Ev @002e6df0 */
uvria_CNISActionSad *uvria_CNISActionSad_destroi(uvria_CNISActionSad *este)
{
    return (uvria_CNISActionSad *)uvria_CNISAction_destroi(&este->acao);
}

/* _ZN13CNISActionSadD0Ev @002e6df4 */
void uvria_CNISActionSad_destroi_e_apaga(uvria_CNISActionSad *este)
{
    uvria_apaga(uvria_CNISAction_destroi(&este->acao));
}

/* _ZN13CNISActionSad4InitEP10CNISActionP13CNISPlayerSeq @002e6e04
*/
void uvria_CNISActionSad_Init(uvria_CNISActionSad *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    if (jogador->rot_destino == -1 && uvria_XSYS_Random(5)) este->modo = 1;
    else {
        switch (uvria_XSYS_Random(3)) {
        case 0: este->modo = 0; break;
        case 1: este->modo = 1; break;
        case 2: este->modo = 2; break;
        }
    }
    este->espera = 0;
    if (este->modo == 0) este->espera = (uint32_t)uvria_XSYS_Random(90) + 30;
    uvria_CNISActionSad_PlayAnim(este, jogador);
}

/* _ZN13CNISActionSad8PlayAnimEP7CPlayer @002e6ec0
 * PLY_ACT_OK devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
void uvria_CNISActionSad_PlayAnim(uvria_CNISActionSad *este, uvria_CPlayer *jogador)
{
    if (uvria_PLY_ACT_OK(jogador) != 1) return;
    switch (este->modo) {
    case 0: este->animacao = uvria_desanimo[uvria_XSYS_Random(3)]; break;
    case 1: este->animacao = uvria_lamentos[uvria_XSYS_Random(4)]; break;
    case 2: este->animacao = uvria_reacoes[uvria_XSYS_Random(15)]; break;
    }
    uvria_CPlayer_SetAnim(jogador, este->animacao);
    jogador->estado = UVRIA_JOGADOR_CENA;
}
