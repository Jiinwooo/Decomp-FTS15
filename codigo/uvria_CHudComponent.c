/* Base das peças que aparecem por cima da partida: estado, tempo de entrada e saída, cor do texto. */
#include "uvria_CHudComponent.h"

typedef struct {
    uint32_t cor, texto, texto_reserva;
    uint8_t desconhecido_c[0x28 - 0xc];
} uvria_TUniforme_hud;
typedef struct {
    int32_t quadro;                                 /* conta os quadros do jogo */
    uint8_t desconhecido_4[0x2840 - 4 + UVRIA_PONTEIROS(35)];
    struct {
        uint8_t inicio_do_item[0x18];
        uvria_TUniforme_hud uniformes[4];
        uint8_t desconhecido_a0[0x1040 + UVRIA_PONTEIROS(3)];
    } times[2];
} uvria_TGame_hud;
UVRIA_LAYOUT32(uvria_TGame_hud, times, 0x2840);

UVRIA_JOGO(tGame) extern uvria_TGame_hud uvria_tGame;
UVRIA_JOGO(_ZTV13CHudComponent) extern const void *const uvria_vt_CHudComponent[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z13XMATH_RGBDiffjj) extern uint32_t uvria_XMATH_RGBDiff(uint32_t a, uint32_t b);

/* _ZN13CHudComponentC2Ev @0027d0a4 */
uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este)
{
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudComponent + 2);
    este->estado = UVRIA_HUD_ESCONDIDO;
    este->termina = -1;
    este->comecou = -1;
    return este;
}

/* _ZN13CHudComponentD1Ev @0027d0dc */
uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este)
{
    return este;
}

/* _ZN13CHudComponentD0Ev @0027d0e0 */
void uvria_CHudComponent_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_apaga(este);
}

/* _ZN13CHudComponent4InitEi @0027d0e4 */
void uvria_CHudComponent_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN13CHudComponent8SetStateE6EStatei @0027d0e8 : visível sem tempo dura 360 quadros
*/
void uvria_CHudComponent_SetState(uvria_CHudComponent *este, int32_t estado, int32_t quadros)
{
    este->estado = estado;
    switch (estado) {
    case UVRIA_HUD_ESCONDIDO:
        este->termina = -1;
        este->comecou = -1;
        return;
    case UVRIA_HUD_VISIVEL:
        if (quadros < 0) quadros = 360;
        break;
    case UVRIA_HUD_ENTRANDO:
    case UVRIA_HUD_SAINDO:
        break;
    default:
        return;
    }
    este->termina = uvria_tGame.quadro + quadros;
    este->comecou = uvria_tGame.quadro;
}

/* _ZN13CHudComponent11GetTimeLeftEv @0027d174 */
int uvria_CHudComponent_GetTimeLeft(const uvria_CHudComponent *este)
{
    return este->termina < 1 ? 0 : este->termina - uvria_tGame.quadro;
}

/* _ZN13CHudComponent23GetTransitionPercentageEv @0027d330 : 0 = fora da tela, 1 = inteira na tela
*/
float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este)
{
    float total = (float)(este->termina - este->comecou), passou = (float)(uvria_tGame.quadro - este->comecou);
    if (este->estado == UVRIA_HUD_ENTRANDO) return passou / total;
    if (este->estado == UVRIA_HUD_SAINDO) return 1.0f - passou / total;
    return este->estado == UVRIA_HUD_VISIVEL ? 1.0f : 0.0f;
}

/* _ZN13CHudComponent21GetBestTextTeamColourEii @0027d46c : se a cor do texto quase some no fundo, usa a reserva
*/
uint32_t uvria_CHudComponent_GetBestTextTeamColour(int32_t time, int32_t uniforme)
{
    const uvria_TUniforme_hud *u = &uvria_tGame.times[time].uniformes[uniforme];
    return uvria_XMATH_RGBDiff(u->cor, u->texto) / 2 > 164 ? u->texto : u->texto_reserva;
}
