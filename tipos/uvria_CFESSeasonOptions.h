/* Componentes das cinco páginas de opções da temporada. */
#ifndef UVRIA_CFESSEASONOPTIONS_H
#define UVRIA_CFESSEASONOPTIONS_H
#include "uvria_CFEPanelScreen.h"
typedef struct {
    uvria_CFEPanelScreen tela; int32_t selecao;
    uvria_CFEComponent *calendario,*resultados,*classificacao,*estatisticas_time,*estatisticas_torneio;
} uvria_CFESSeasonOptions;
UVRIA_LAYOUT32(uvria_CFESSeasonOptions,selecao,0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions,calendario,0xf0);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions,resultados,0xf4);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions,classificacao,0xf8);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions,estatisticas_time,0xfc);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions,estatisticas_torneio,0x100);
typedef struct {
    void (*destroi)(uvria_CFESSeasonOptions *); void (*destroi_e_apaga)(uvria_CFESSeasonOptions *);
    void (*Init)(uvria_CFESSeasonOptions *,void *,void *); void (*InitHelpText)(uvria_CFESSeasonOptions *);
    void (*InitCompControl)(uvria_CFESSeasonOptions *); bool (*IsFullscreen)(const uvria_CFESSeasonOptions *);
    void (*Process)(uvria_CFESSeasonOptions *); void (*Render)(uvria_CFESSeasonOptions *);
    void (*RenderOver3D)(uvria_CFESSeasonOptions *); void (*Render3D)(uvria_CFESSeasonOptions *);
    void (*Exit)(uvria_CFESSeasonOptions *); void (*RenderPaineis)(uvria_CFESSeasonOptions *,bool,bool,void (*)(void *),void *);
} uvria_CFESSeasonOptions_vt;
UVRIA_TAMANHO32(uvria_CFESSeasonOptions_vt,0x30);
#endif
