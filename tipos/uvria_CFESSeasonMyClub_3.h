#ifndef UVRIA_CFESSEASONMYCLUB_3_H
#define UVRIA_CFESSEASONMYCLUB_3_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEStatsBox.h"
typedef struct {uvria_CFEStatsBox *itens[6];} uvria_Quadros_clube_3;
UVRIA_TAMANHO32(uvria_Quadros_clube_3,0x18);
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_Quadros_clube_3 *quadros;
} uvria_CFESSeasonMyClub_3;
UVRIA_LAYOUT32(uvria_CFESSeasonMyClub_3,quadros,0xec);
#endif
