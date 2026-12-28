/* Resultados do treino e janela com detalhes do jogador. */
#ifndef UVRIA_CFESCOACHINGRESULTS_H
#define UVRIA_CFESCOACHINGRESULTS_H
#include "uvria_CFEPanelScreen.h"
typedef struct {
    uvria_CFEPanelScreen tela; uint8_t desconhecido_ec[8]; void *resultados;
    uint8_t desconhecido_f8[4 + UVRIA_PONTEIROS(1)]; uvria_CFEComponent *dialogo; bool sem_resultados;
    uvria_CFEComponent *painel;
} uvria_CFESCoachingResults;
UVRIA_LAYOUT32(uvria_CFESCoachingResults,resultados,0xf4);
UVRIA_LAYOUT32(uvria_CFESCoachingResults,dialogo,0xfc);
UVRIA_LAYOUT32(uvria_CFESCoachingResults,sem_resultados,0x100);
UVRIA_LAYOUT32(uvria_CFESCoachingResults,painel,0x104);
typedef struct {
    void (*destroi)(uvria_CFESCoachingResults *); void (*destroi_e_apaga)(uvria_CFESCoachingResults *);
    void (*Init)(uvria_CFESCoachingResults *,void *,void *); void (*InitHelpText)(uvria_CFESCoachingResults *);
    void (*InitCompControl)(uvria_CFESCoachingResults *); bool (*IsFullscreen)(const uvria_CFESCoachingResults *);
    void (*Process)(uvria_CFESCoachingResults *); void (*Render)(uvria_CFESCoachingResults *);
    void (*RenderOver3D)(uvria_CFESCoachingResults *); void (*Render3D)(uvria_CFESCoachingResults *);
    void (*Exit)(uvria_CFESCoachingResults *); void (*RenderPaineis)(uvria_CFESCoachingResults *,bool,bool,void (*)(void *),void *);
} uvria_CFESCoachingResults_vt;
UVRIA_TAMANHO32(uvria_CFESCoachingResults_vt,0x30);
#endif
