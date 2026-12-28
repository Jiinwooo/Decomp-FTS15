/* Tipos de CFEComponent (FTS15). */
#ifndef UVRIA_CFECOMPONENT_H
#define UVRIA_CFECOMPONENT_H
#include "uvria_CFEScroller.h"

typedef struct uvria_CFEScreen uvria_CFEScreen;
typedef struct uvria_CFEPanel uvria_CFEPanel;
typedef struct uvria_CFEComponent uvria_CFEComponent;

typedef struct {                        /* tabela virtual: +0x00, +0x04, +0x08... */
    void (*destroi)(uvria_CFEComponent *);
    void (*destroi_e_apaga)(uvria_CFEComponent *);
    bool (*Process)(uvria_CFEComponent *);  /* diz se foi acionado */
    void (*Render)(uvria_CFEComponent *);
    void (*SetW)(uvria_CFEComponent *, float);
    void (*SetH)(uvria_CFEComponent *, float);
    float (*GetXOffset)(uvria_CFEComponent *);
    float (*GetYOffset)(uvria_CFEComponent *);
} uvria_CFEComponent_vt;

struct uvria_CFEComponent {
    const uvria_CFEComponent_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;              /* 0x14 */
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;             /* 0x20 */
    uint8_t desconhecido_24[0x68 - 0x24];
    int32_t ancora;                     /* 0x68, EOffset */
    int32_t desvio_x, desvio_y;
    uvria_TRect toque;                  /* 0x74 */
    uvria_TRect desenho_inicial;        /* 0x84: de onde as transições partem */
    uvria_TRect toque_inicial;          /* 0x94 */
};
UVRIA_LAYOUT32(uvria_CFEComponent, tela, 0x14);
UVRIA_LAYOUT32(uvria_CFEComponent, painel, 0x20);
UVRIA_LAYOUT32(uvria_CFEComponent, ancora, 0x68);
UVRIA_LAYOUT32(uvria_CFEComponent, toque, 0x74);
UVRIA_LAYOUT32(uvria_CFEComponent, toque_inicial, 0x94);
#endif
