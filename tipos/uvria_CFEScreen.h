/* Tipos de CFEScreen (FTS15): a base de todas as telas. Quem herda começa com `uvria_CFEScreen tela;`. */
#ifndef UVRIA_CFESCREEN_H
#define UVRIA_CFESCREEN_H
#include "uvria_CFETitle.h"
#include "uvria_CFEHelpTextManager.h"

typedef struct {                        /* tabela virtual */
    void (*destroi)(uvria_CFEScreen *);
    void (*destroi_e_apaga)(uvria_CFEScreen *);
    void (*Init)(uvria_CFEScreen *);
    void (*InitHelpText)(uvria_CFEScreen *);
    void (*InitCompControl)(uvria_CFEScreen *);
    void (*posicao_5)(uvria_CFEScreen *);
    void (*Process)(uvria_CFEScreen *);
    void (*Render)(uvria_CFEScreen *);
    void (*RenderOver3D)(uvria_CFEScreen *);
    void (*Render3D)(uvria_CFEScreen *);
    void (*Exit)(uvria_CFEScreen *);
} uvria_CFEScreen_vt;

struct uvria_CFEScreen {
    const uvria_CFEScreen_vt *vt;
    uvria_CFETitle *titulo;             /* 0x04 */
    uvria_CFEHelpTextManager *ajuda;    /* 0x08 */
    int32_t desconhecido_c, desconhecido_10;
    uvria_CFEScroller *rolagens;        /* 0x14 */
    intptr_t desconhecido_18;
    int32_t total_rolagens;             /* 0x1c */
    int32_t id;                         /* 0x20 */
    bool rolagem_ligada;                /* 0x24 */
    int32_t desconhecido_28;
};
UVRIA_LAYOUT32(uvria_CFEScreen, rolagens, 0x14);
UVRIA_LAYOUT32(uvria_CFEScreen, rolagem_ligada, 0x24);
UVRIA_LAYOUT32(uvria_CFEScreen, desconhecido_28, 0x28);
#endif
