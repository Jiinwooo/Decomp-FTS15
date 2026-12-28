#ifndef UVRIA_CHUDCORES_2_H
#define UVRIA_CHUDCORES_2_H
#include "uvria_CHudComponent.h"
typedef struct { uint32_t cor; uint8_t desconhecido_4[0x24]; } uvria_UniformeHud_2;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    struct { uint8_t inicio_do_item[0x18]; uvria_UniformeHud_2 uniformes[4]; uint8_t desconhecido_a0[0x1040 + UVRIA_PONTEIROS(3)]; } times[2];
    uint8_t desconhecido_4a30[0x8a1c - 0x4a30 + UVRIA_PONTEIROS(52)];
    int32_t fase_penaltis;
    uint8_t desconhecido_8a20[0x8aab-0x8a20];
    bool lados_invertidos;
    bool penaltis;
    uint8_t desconhecido_8aad[0x947c-0x8aad + UVRIA_PONTEIROS(12)];
    int32_t transicao, bloqueio;
} uvria_TGameCores_2;
UVRIA_LAYOUT32(uvria_TGameCores_2,times,0x2840);
UVRIA_LAYOUT32(uvria_TGameCores_2,lados_invertidos,0x8aab);
typedef struct { uint8_t desconhecido_0[0x10c8 + UVRIA_PONTEIROS(4)]; int32_t uniformes[2]; } uvria_MatchSetupCores_2;
#endif
