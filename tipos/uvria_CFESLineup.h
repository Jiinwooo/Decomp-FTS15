/* Tela de escalação: animação de destaque do jogador selecionado. */
#ifndef UVRIA_CFESLINEUP_H
#define UVRIA_CFESLINEUP_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[0x108 - 0xec];
    uint8_t *animacao_destaque;
} uvria_CFESLineup;
UVRIA_LAYOUT32(uvria_CFESLineup, animacao_destaque, 0x108);

/* Ordem nativa da tabela da tela. A última entrada é a sobrecarga da classe-base. */
typedef struct {
    void (*destroi)(uvria_CFESLineup *);
    void (*destroi_e_apaga)(uvria_CFESLineup *);
    void (*Init)(uvria_CFESLineup *, void *, void *);
    void (*InitHelpText)(uvria_CFESLineup *);
    void (*InitCompControl)(uvria_CFESLineup *);
    bool (*IsFullscreen)(const uvria_CFESLineup *);
    void (*Process)(uvria_CFESLineup *);
    void (*Render)(uvria_CFESLineup *);
    void (*RenderOver3D)(uvria_CFESLineup *);
    void (*Render3D)(uvria_CFESLineup *);
    void (*Exit)(uvria_CFESLineup *);
    void (*RenderPaineis)(uvria_CFESLineup *, bool, bool, void (*)(void *), void *);
} uvria_CFESLineup_vt;
UVRIA_LAYOUT32(uvria_CFESLineup_vt, RenderPaineis, 0x2c);
UVRIA_TAMANHO32(uvria_CFESLineup_vt, 0x30);
#endif
