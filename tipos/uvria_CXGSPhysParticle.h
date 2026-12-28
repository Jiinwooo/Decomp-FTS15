/* Partícula, geometria de colisão e parâmetros do corpo rígido usados por estas rotinas. */
#ifndef UVRIA_CXGSPHYSPARTICLE_H
#define UVRIA_CXGSPHYSPARTICLE_H
#include "uvria_CXGSPhys.h"
typedef struct { uint8_t dados[0x108 + UVRIA_PONTEIROS(14)]; } uvria_CascoFisico;
typedef struct { uint8_t desconhecido_00[0x50]; float inercia; uint8_t desconhecido_54[4]; float arrasto;
    uint8_t desconhecido_5c[4]; float passo; uint8_t desconhecido_64[12]; uvria_CascoFisico casco;
    bool dormindo; uint8_t desconhecido_179[96]; bool recalcular; uint8_t desconhecido_1da[30]; float arrasto_passo;
} uvria_CorpoRigid;
typedef struct { uvria_CXGSVector32 posicao; uint8_t desconhecido_0c[40 + UVRIA_PONTEIROS(1)]; float massa,arrasto,passo,raio;
    uint8_t desconhecido_44[8]; bool recalcular; uint8_t desconhecido_4d[15]; float arrasto_passo;
} uvria_Particula;
typedef struct { uvria_CXGSVector32 ponto,normal; uint32_t complemento; uintptr_t triangulo; uint32_t material; } uvria_ContatoParticula;
UVRIA_LAYOUT32(uvria_Particula,arrasto_passo,0x5c);
UVRIA_LAYOUT32(uvria_CorpoRigid,casco,0x70);
UVRIA_LAYOUT32(uvria_CorpoRigid,arrasto_passo,0x1f8);
#endif
