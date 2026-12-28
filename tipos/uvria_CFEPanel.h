/* Painel com até 32 componentes e quatro colunas de navegação. */
#ifndef UVRIA_CFEPANEL_H
#define UVRIA_CFEPANEL_H
#include "uvria_CFEComponent.h"

typedef struct uvria_CFEComponent_painel uvria_CFEComponent_painel;
typedef struct {
    uint8_t desconhecido_0[0x40];
    int32_t ativo;
} uvria_Particula_painel;
UVRIA_LAYOUT32(uvria_Particula_painel, ativo, 0x40);

struct uvria_CFEPanel {
    uvria_CFEComponent peca;
    uint32_t opcoes;
    uint8_t desconhecido_a8[4];
    uvria_CFEComponent_painel *itens[32];
    int32_t total;
    uint8_t desconhecido_130[8];
    int32_t ordem_primeira_coluna;
    int32_t aberto[3];                  /* painel aberto na coluna seguinte, -1 = nenhum */
    int32_t mascara_colunas;
    float peso_altura;
    uvria_letra *titulo;
    bool vip;
    uint8_t desconhecido_155[7];
    uint32_t quadro;
    uint8_t desconhecido_160[4];
    void *contorno;
    uvria_Particula_painel *particulas[2];
    void *brilhos[2];
};
UVRIA_LAYOUT32(uvria_CFEPanel, opcoes, 0xa4);
UVRIA_LAYOUT32(uvria_CFEPanel, itens, 0xac);
UVRIA_LAYOUT32(uvria_CFEPanel, total, 0x12c);
UVRIA_LAYOUT32(uvria_CFEPanel, ordem_primeira_coluna, 0x138);
UVRIA_LAYOUT32(uvria_CFEPanel, aberto, 0x13c);
UVRIA_LAYOUT32(uvria_CFEPanel, mascara_colunas, 0x148);
UVRIA_LAYOUT32(uvria_CFEPanel, peso_altura, 0x14c);
UVRIA_LAYOUT32(uvria_CFEPanel, titulo, 0x150);
UVRIA_LAYOUT32(uvria_CFEPanel, vip, 0x154);
UVRIA_LAYOUT32(uvria_CFEPanel, quadro, 0x15c);
UVRIA_LAYOUT32(uvria_CFEPanel, contorno, 0x164);
UVRIA_LAYOUT32(uvria_CFEPanel, particulas, 0x168);
UVRIA_LAYOUT32(uvria_CFEPanel, brilhos, 0x170);
#endif
