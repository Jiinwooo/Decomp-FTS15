/* Tela de situação do elenco: animação de destaque do jogador selecionado. */
#ifndef UVRIA_CFESTRANSFERSSQUADSTATUS_H
#define UVRIA_CFESTRANSFERSSQUADSTATUS_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t *animacao_destaque;
} uvria_CFESTransfersSquadStatus;
UVRIA_LAYOUT32(uvria_CFESTransfersSquadStatus, animacao_destaque, 0xec);

/* Ordem nativa da tabela da tela. A última entrada é a sobrecarga da classe-base. */
typedef struct {
    void (*destroi)(uvria_CFESTransfersSquadStatus *);
    void (*destroi_e_apaga)(uvria_CFESTransfersSquadStatus *);
    void (*Init)(uvria_CFESTransfersSquadStatus *, void *, void *);
    void (*InitHelpText)(uvria_CFESTransfersSquadStatus *);
    void (*InitCompControl)(uvria_CFESTransfersSquadStatus *);
    bool (*IsFullscreen)(const uvria_CFESTransfersSquadStatus *);
    void (*Process)(uvria_CFESTransfersSquadStatus *);
    void (*Render)(uvria_CFESTransfersSquadStatus *);
    void (*RenderOver3D)(uvria_CFESTransfersSquadStatus *);
    void (*Render3D)(uvria_CFESTransfersSquadStatus *);
    void (*Exit)(uvria_CFESTransfersSquadStatus *);
    void (*RenderPaineis)(uvria_CFESTransfersSquadStatus *, bool, bool, void (*)(void *), void *);
} uvria_CFESTransfersSquadStatus_vt;
UVRIA_LAYOUT32(uvria_CFESTransfersSquadStatus_vt, RenderPaineis, 0x2c);
UVRIA_TAMANHO32(uvria_CFESTransfersSquadStatus_vt, 0x30);
#endif
