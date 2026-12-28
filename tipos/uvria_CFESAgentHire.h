/* Contratação de agentes e informações da oferta. */
#ifndef UVRIA_CFESAGENTHIRE_H
#define UVRIA_CFESAGENTHIRE_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
typedef struct { uvria_CFEPanelScreen tela; uvria_CFETable *informacoes; } uvria_CFESAgentHire;
UVRIA_LAYOUT32(uvria_CFESAgentHire,informacoes,0xec);
typedef struct {
    void (*destroi)(uvria_CFESAgentHire *); void (*destroi_e_apaga)(uvria_CFESAgentHire *);
    void (*Init)(uvria_CFESAgentHire *,void *,void *); void (*InitHelpText)(uvria_CFESAgentHire *);
    void (*InitCompControl)(uvria_CFESAgentHire *); bool (*IsFullscreen)(const uvria_CFESAgentHire *);
    void (*Process)(uvria_CFESAgentHire *); void (*Render)(uvria_CFESAgentHire *);
    void (*RenderOver3D)(uvria_CFESAgentHire *); void (*Render3D)(uvria_CFESAgentHire *);
    void (*Exit)(uvria_CFESAgentHire *); void (*RenderPaineis)(uvria_CFESAgentHire *,bool,bool,void (*)(void *),void *);
} uvria_CFESAgentHire_vt;
UVRIA_TAMANHO32(uvria_CFESAgentHire_vt,0x30);
#endif
