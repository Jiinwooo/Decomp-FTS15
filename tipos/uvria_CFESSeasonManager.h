/* Leitura do resumo das oito temporadas salvas. */
#ifndef UVRIA_CFESSEASONMANAGER_H
#define UVRIA_CFESSEASONMANAGER_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    int32_t vaga, time, temporada, ano, torneio;
} uvria_ResumoTemporada;
UVRIA_LAYOUT32(uvria_ResumoTemporada, vaga, 0);
UVRIA_LAYOUT32(uvria_ResumoTemporada, time, 4);
UVRIA_LAYOUT32(uvria_ResumoTemporada, temporada, 8);
UVRIA_LAYOUT32(uvria_ResumoTemporada, ano, 12);
UVRIA_LAYOUT32(uvria_ResumoTemporada, torneio, 16);
UVRIA_TAMANHO32(uvria_ResumoTemporada, 20);

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_ResumoTemporada salvas[8];
    int32_t total;
    int32_t primeira_livre;
    uint8_t desconhecido_194[4 + UVRIA_PONTEIROS(1)];
    uvria_CFEComponent *menu;
} uvria_CFESSeasonManager;
UVRIA_LAYOUT32(uvria_CFESSeasonManager, salvas, 0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonManager, total, 0x18c);
UVRIA_LAYOUT32(uvria_CFESSeasonManager, primeira_livre, 0x190);
UVRIA_LAYOUT32(uvria_CFESSeasonManager, menu, 0x198);
#endif
