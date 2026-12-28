#ifndef UVRIA_CFESSEASONSTATISTICS_3_H
#define UVRIA_CFESSEASONSTATISTICS_3_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEStatsBox.h"
typedef struct {uvria_CFEStatsBox *caixa;} uvria_Ref_quadro_estat_3;
UVRIA_TAMANHO32(uvria_Ref_quadro_estat_3,4);
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_Ref_quadro_estat_3 *quadros;
    int32_t total;
    uvria_letra **textos;
} uvria_CFESSeasonStatistics_3;
UVRIA_LAYOUT32(uvria_CFESSeasonStatistics_3,quadros,0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonStatistics_3,total,0xf0);
UVRIA_LAYOUT32(uvria_CFESSeasonStatistics_3,textos,0xf4);
#endif
