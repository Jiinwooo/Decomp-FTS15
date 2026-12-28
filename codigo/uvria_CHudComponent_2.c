/* Transições e cores dos componentes do HUD. */
#include "uvria_CHudComponent.h"

typedef struct {
    uint32_t cor, texto, texto_reserva;
    uint8_t desconhecido_c[0x28 - 0xc];
} uvria_Uniforme_hud_2;
typedef struct {
    uint8_t inicio_do_item[0x18];
    uvria_Uniforme_hud_2 uniformes[4];
    uint8_t desconhecido_a0[0x1040 + UVRIA_PONTEIROS(3)];
} uvria_Time_hud_2;
typedef struct {
    int32_t quadro;
    uint8_t desconhecido_4[0x2840 - 4 + UVRIA_PONTEIROS(35)];
    uvria_Time_hud_2 times[2];
    uint8_t desconhecido_4a30[0x407b + UVRIA_PONTEIROS(52)];
    uint8_t lado;
} uvria_TGame_hud_2;
UVRIA_LAYOUT32(uvria_TGame_hud_2, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_hud_2, lado, 0x8aab);
typedef struct {
    uint8_t desconhecido_0[0x10c8 + UVRIA_PONTEIROS(4)];
    int32_t uniforme[2];
} uvria_TMatchSetupInfo_hud_2;
UVRIA_JOGO(tGame) extern uvria_TGame_hud_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo_hud_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z17XGetContrastBWColj) extern uint32_t uvria_XGetContrastBWCol(uint32_t cor);

static void atualiza_estado(uvria_CHudComponent *este)
{
    switch (este->estado) {
    case UVRIA_HUD_ENTRANDO:
        if (uvria_tGame.quadro > este->termina)
            este->vt->SetState(este, UVRIA_HUD_VISIVEL, -1);
        break;
    case UVRIA_HUD_VISIVEL:
        if (este->termina < 0) break;
        /* queda intencional para o mesmo encerramento da saída. */
    case UVRIA_HUD_SAINDO:
        if (uvria_tGame.quadro > este->termina)
            este->vt->SetState(este, UVRIA_HUD_ESCONDIDO, -1);
        break;
    default: break;
    }
}

/* _ZN13CHudComponent7ProcessEi @0027d1a8
*/
void uvria_CHudComponent_Process(uvria_CHudComponent *este, int32_t ignorado)
{
    (void)ignorado;
    atualiza_estado(este);
}

/* _ZN13CHudComponent21UpdateTransitionStateEv @0027d26c
*/
void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *este)
{
    atualiza_estado(este);
}

static uint32_t cor_lado(int32_t lado)
{
    int32_t time = lado == 0 ? uvria_tGame.lado : uvria_tGame.lado ^ 1;
    int32_t uniforme = uvria_CMatchSetup_ms_tInfo.uniforme[lado != 0] != 0;
    return uvria_tGame.times[time].uniformes[uniforme].cor;
}

/* _ZN13CHudComponent13GetTeamColourEi @0027d5f8
*/
uint32_t uvria_CHudComponent_GetTeamColour(int32_t lado)
{
    return cor_lado(lado);
}

/* _ZN13CHudComponent23GetBestTextTeamColourBWEii @0027d4e0
*/
uint32_t uvria_CHudComponent_GetBestTextTeamColourBW(int32_t time, int32_t uniforme)
{
    uint32_t cor = uniforme == -1 ? cor_lado(time) : uvria_tGame.times[time].uniformes[uniforme].cor;
    return uvria_XGetContrastBWCol(cor);
}
