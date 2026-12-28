#ifndef UVRIA_CFEKITSELECTOR_2_H
#define UVRIA_CFEKITSELECTOR_2_H
#include "uvria_CFEComponent.h"
typedef struct {
    uvria_CFEComponent peca;
    bool modo;
    uint8_t desconhecido_a5[3];
    int32_t times[2];
    float rotacao,velocidade;
    uvria_CFEComponent *botoes[2];
    float luz[3],angulo_luz;
    int32_t estado[2],mescla[2],texturas[4];
    void *modelo;
    int32_t kits[2];
    void *renders[2];
    int32_t selecao;
} uvria_KitSelector_2;
UVRIA_LAYOUT32(uvria_KitSelector_2,kits,0xf4);
UVRIA_LAYOUT32(uvria_KitSelector_2,renders,0xfc);
UVRIA_TAMANHO32(uvria_KitSelector_2,0x108);
#endif
