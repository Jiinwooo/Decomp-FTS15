/* Visualização do estádio e edição de setores. */
#ifndef UVRIA_CFE3DSTADIUM_H
#define UVRIA_CFE3DSTADIUM_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[16];
    uvria_CXGSVector32 alvo;
    float posicao_x;
    uint8_t desconhecido_c4[0x24];
    bool editado[8];
    void (*ao_mudar)(void);
    uint8_t desconhecido_f4[4 + UVRIA_PONTEIROS(1)];
    int32_t modo;
    int32_t setor;
    bool toque;
    bool arrasto;
    uint8_t desconhecido_102[18];
    float velocidade;
    float giro;
    uint32_t cor;
} uvria_CFE3DStadium;
UVRIA_LAYOUT32(uvria_CFE3DStadium, alvo, 0xb4);
UVRIA_LAYOUT32(uvria_CFE3DStadium, posicao_x, 0xc0);
UVRIA_LAYOUT32(uvria_CFE3DStadium, editado, 0xe8);
UVRIA_LAYOUT32(uvria_CFE3DStadium, ao_mudar, 0xf0);
UVRIA_LAYOUT32(uvria_CFE3DStadium, modo, 0xf8);
UVRIA_LAYOUT32(uvria_CFE3DStadium, setor, 0xfc);
UVRIA_LAYOUT32(uvria_CFE3DStadium, toque, 0x100);
UVRIA_LAYOUT32(uvria_CFE3DStadium, arrasto, 0x101);
UVRIA_LAYOUT32(uvria_CFE3DStadium, velocidade, 0x114);
UVRIA_LAYOUT32(uvria_CFE3DStadium, giro, 0x118);
UVRIA_LAYOUT32(uvria_CFE3DStadium, cor, 0x11c);
#endif
