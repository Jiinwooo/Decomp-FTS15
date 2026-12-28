/* Estatísticas da temporada: quadros dos torneios e vetores de textos. */
#ifndef UVRIA_CFESSEASONSTATISTICS_H
#define UVRIA_CFESSEASONSTATISTICS_H
#include "uvria_CFEPanelScreen.h"
typedef struct { uvria_CFEPanelScreen tela; uvria_CFEComponent **quadros; int32_t total; uvria_letra **textos; } uvria_CFESSeasonStatistics;
UVRIA_LAYOUT32(uvria_CFESSeasonStatistics,quadros,0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonStatistics,total,0xf0);
UVRIA_LAYOUT32(uvria_CFESSeasonStatistics,textos,0xf4);
typedef struct {
    void (*destroi)(uvria_CFESSeasonStatistics *); void (*destroi_e_apaga)(uvria_CFESSeasonStatistics *);
    void (*Init)(uvria_CFESSeasonStatistics *,void *,void *); void (*InitHelpText)(uvria_CFESSeasonStatistics *);
    void (*InitCompControl)(uvria_CFESSeasonStatistics *); bool (*IsFullscreen)(const uvria_CFESSeasonStatistics *);
    void (*Process)(uvria_CFESSeasonStatistics *); void (*Render)(uvria_CFESSeasonStatistics *);
    void (*RenderOver3D)(uvria_CFESSeasonStatistics *); void (*Render3D)(uvria_CFESSeasonStatistics *);
    void (*Exit)(uvria_CFESSeasonStatistics *); void (*RenderPaineis)(uvria_CFESSeasonStatistics *,bool,bool,void (*)(void *),void *);
} uvria_CFESSeasonStatistics_vt;
UVRIA_TAMANHO32(uvria_CFESSeasonStatistics_vt,0x30);
#endif
