/* CFETable com a própria tabela virtual (SetPosition em diante) e os campos que as telas da partida usam. */
#ifndef UVRIA_CFETABLE_14_H
#define UVRIA_CFETABLE_14_H
#include "uvria_CFEComponent.h"

typedef struct uvria_CFETable_14 uvria_CFETable_14;
typedef struct {
    void (*destroi)(uvria_CFETable_14 *);
    void (*destroi_e_apaga)(uvria_CFETable_14 *);
    bool (*Process)(uvria_CFETable_14 *);
    void (*Render)(uvria_CFETable_14 *);
    void (*SetW)(uvria_CFETable_14 *, float);
    void (*SetH)(uvria_CFETable_14 *, float);
    float (*GetXOffset)(uvria_CFETable_14 *);
    float (*GetYOffset)(uvria_CFETable_14 *);
    void (*SetPosition)(uvria_CFETable_14 *, float, float, int32_t);
} uvria_CFETable_vt_14;

struct uvria_CFETable_14 {
    const uvria_CFETable_vt_14 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;              /* 0x14 */
    uvria_CFEScroller *rolagem;
    bool visivel;                       /* 0x1c */
    uint8_t desconhecido_1d[3];
    uvria_CFEPanel *painel;             /* 0x20 */
    uint8_t desconhecido_24[0x68 - 0x24];
    int32_t ancora, desvio_x, desvio_y; /* 0x68 */
    uvria_TRect toque, desenho_inicial, toque_inicial;  /* 0x74 */
    void *brilho, *pulso;               /* 0xa4 */
    int32_t colunas, linhas, total;     /* 0xac */
    uvria_CFEComponent **celulas;       /* 0xb8 */
    uint8_t desconhecido_bc[4 + UVRIA_PONTEIROS(1)];
    int32_t tipo_selecao, tipo_destaque;    /* 0xc0 */
    int32_t coluna_selecionada, linha_selecionada;  /* 0xc8 */
    int32_t coluna_destaque, linha_destaque;        /* 0xd0 */
    uint8_t desconhecido_d8[0xe8 - 0xd8];
    bool interativa;                    /* 0xe8 */
    uint8_t desconhecido_e9[3];
    int32_t coluna_ordenada;            /* 0xec */
    uint8_t desconhecido_f0[8];
    bool crescente;                     /* 0xf8 */
    uint8_t desconhecido_f9[7 + UVRIA_PONTEIROS(1)];
    uvria_TRect titulo;                 /* 0x100 */
    uint8_t desconhecido_110[8];
};
UVRIA_LAYOUT32(uvria_CFETable_14, visivel, 0x1c);
UVRIA_LAYOUT32(uvria_CFETable_14, brilho, 0xa4);
UVRIA_LAYOUT32(uvria_CFETable_14, linhas, 0xb0);
UVRIA_LAYOUT32(uvria_CFETable_14, celulas, 0xb8);
UVRIA_LAYOUT32(uvria_CFETable_14, coluna_selecionada, 0xc8);
UVRIA_LAYOUT32(uvria_CFETable_14, interativa, 0xe8);
UVRIA_LAYOUT32(uvria_CFETable_14, titulo, 0x100);
UVRIA_TAMANHO32(uvria_CFETable_14, 0x118);
#endif
