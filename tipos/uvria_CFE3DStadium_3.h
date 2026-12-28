#ifndef UVRIA_CFE3DSTADIUM_3_H
#define UVRIA_CFE3DSTADIUM_3_H
#include "uvria_CFEPanel.h"
#include "uvria_pontos.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_TRect area;
    uvria_CXGSVector32 visao_fixa;
    uvria_CXGSVector32 camera, foco;
    uint8_t desconhecido_d8[0x18];
    void (*mudou_secao)(void);
    uvria_CFEPanel *painel;
    int32_t modo, secao;
    bool arrastando, procura_secao, tocou;
    uint8_t desconhecido_103;
    uvria_TPoint ultimo, inicio;
    float velocidade, angulo;
} uvria_CFE3DStadium_3;
UVRIA_LAYOUT32(uvria_CFE3DStadium_3,area,0xa4);
UVRIA_LAYOUT32(uvria_CFE3DStadium_3,camera,0xc0);
UVRIA_LAYOUT32(uvria_CFE3DStadium_3,foco,0xcc);
UVRIA_LAYOUT32(uvria_CFE3DStadium_3,modo,0xf8);
UVRIA_LAYOUT32(uvria_CFE3DStadium_3,secao,0xfc);
UVRIA_LAYOUT32(uvria_CFE3DStadium_3,ultimo,0x104);
UVRIA_LAYOUT32(uvria_CFE3DStadium_3,velocidade,0x114);
typedef struct {
    uvria_CXGSVector32 limite_a,limite_b,centro,extensao;
    bool recalcula;
    uint8_t desconhecido_31[3];
    int32_t x,z,y,distancia;
} uvria_Secao_estadio_3;
UVRIA_TAMANHO_FIXO(uvria_Secao_estadio_3,0x44);
#endif
