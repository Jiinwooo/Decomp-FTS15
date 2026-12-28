/* Painel da interface, com os campos que o desenho e os menus usam. */
#ifndef UVRIA_CFEPANEL_15_H
#define UVRIA_CFEPANEL_15_H
#include "uvria_CFEComponent.h"
#include "uvria_Particula_15.h"

typedef struct { uint8_t desconhecido_0[0x28]; uvria_Particula_15 *primeira, *segunda; } uvria_Contorno_do_painel_15;
UVRIA_LAYOUT_FIXO(uvria_Contorno_do_painel_15, primeira, 0x28);

typedef struct uvria_CFEPanel_15 {
    uvria_CFEComponent peca;
    uint32_t opcoes;
    uint8_t desconhecido_a8[4];
    uvria_CFEComponent *itens[32];
    int32_t total;
    uint8_t desconhecido_130[8];
    int32_t ordem_primeira_coluna;
    int32_t aberto[3];
    int32_t mascara_colunas;
    float peso_altura;
    uvria_letra *titulo;
    bool vip, bloqueado;                /* 0x154 */
    int32_t espera;                     /* quadros até o próximo brilho do botão de créditos */
    int32_t quadro;
    int32_t destaque;                   /* 0x160: 0..6, sobe com o dedo em cima */
    uvria_Contorno_do_painel_15 *contorno;
    uvria_Particula_15 *cantos[2];
    void *brilhos[2];
} uvria_CFEPanel_15;
UVRIA_LAYOUT32(uvria_CFEPanel_15, itens, 0xac);
UVRIA_LAYOUT32(uvria_CFEPanel_15, titulo, 0x150);
UVRIA_LAYOUT32(uvria_CFEPanel_15, vip, 0x154);
UVRIA_LAYOUT32(uvria_CFEPanel_15, espera, 0x158);
UVRIA_LAYOUT32(uvria_CFEPanel_15, destaque, 0x160);
UVRIA_LAYOUT32(uvria_CFEPanel_15, brilhos, 0x170);
#endif
