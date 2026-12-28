/* Partícula de efeito e relógio das fontes de faíscas. */
#ifndef UVRIA_CGFXFX_3_H
#define UVRIA_CGFXFX_3_H
#include "uvria_pontos.h"
typedef struct {
    int32_t tipo;                               /* 2 faísca, 3 brilho, 4 confete */
    uvria_CXGSVector32 posicao, velocidade, normal, eixo;
    float angulo, tamanho, tamanho_fim;
    uint32_t cor, cor_fim;                      /* ARGB */
    float giro, passo_giro;
    int32_t vida, vida_total;                   /* em quadros */
} uvria_ParticulaFx_3;
UVRIA_LAYOUT32(uvria_ParticulaFx_3,angulo,0x34);
UVRIA_LAYOUT32(uvria_ParticulaFx_3,cor,0x40);
UVRIA_LAYOUT32(uvria_ParticulaFx_3,vida_total,0x54);
typedef struct { uint32_t inicio; } uvria_InfoFontes_3;      /* instante em ms; 0 = ainda não começou */
#endif
