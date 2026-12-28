#ifndef UVRIA_XCTRL_H
#define UVRIA_XCTRL_H
#include "uvria_pontos.h"
typedef struct uvria_TKeyshareControle uvria_TKeyshareControle;
typedef struct {
    int16_t rotacao, forca;
    uint8_t desconhecido_4[8];
    uint32_t gatilhos[4];
    uvria_TPoint toque, inicio;
    uint8_t tocando, solto, pressionado, desconhecido_2f;
    int drible;
    uint8_t desconhecido_34[4];
} uvria_TControlInput;
UVRIA_LAYOUT_FIXO(uvria_TControlInput, gatilhos, 0xc);
UVRIA_LAYOUT_FIXO(uvria_TControlInput, toque, 0x1c);
UVRIA_LAYOUT_FIXO(uvria_TControlInput, drible, 0x30);
UVRIA_TAMANHO_FIXO(uvria_TControlInput, 0x38);
#endif
