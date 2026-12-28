#ifndef UVRIA_CFEPITCH_2_H
#define UVRIA_CFEPITCH_2_H
#include "uvria_CFEComponent.h"
#include "uvria_CTeam.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_CTeam *time;
    uvria_TPlayerInfo *jogadores;
    bool marca_ac,marca_ad,marca_ae,marca_af,vertical,marca_b1;
    uint8_t desconhecido_b2[2];
    int32_t lado,estatistica,escala;
    uint8_t desconhecido_c0;
    uint8_t estado[11];
    bool marca_cc,ajusta;
    uint8_t desconhecido_ce[2];
} uvria_CFEPitch_2;
UVRIA_LAYOUT32(uvria_CFEPitch_2,time,0xa4);
UVRIA_LAYOUT32(uvria_CFEPitch_2,vertical,0xb0);
UVRIA_LAYOUT32(uvria_CFEPitch_2,estatistica,0xb8);
UVRIA_LAYOUT32(uvria_CFEPitch_2,estado,0xc1);
UVRIA_LAYOUT32(uvria_CFEPitch_2,ajusta,0xcd);
UVRIA_TAMANHO32(uvria_CFEPitch_2,0xd0);
#endif
