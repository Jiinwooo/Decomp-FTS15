/* Lista ordenável de onze cobradores da disputa de pênaltis. */
#ifndef UVRIA_CFESSHOOTOUTTAKERSELECT_H
#define UVRIA_CFESSHOOTOUTTAKERSELECT_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
#include "uvria_CTeam.h"
typedef struct {uvria_CFETable tabela;uint8_t extensao[12];int32_t primeira;uint8_t reserva_120[4];int32_t segunda;uint8_t reserva_128[8];} uvria_Tabela_cobradores;
UVRIA_LAYOUT32(uvria_Tabela_cobradores,extensao,0x110);
UVRIA_LAYOUT32(uvria_Tabela_cobradores,primeira,0x11c);
UVRIA_LAYOUT32(uvria_Tabela_cobradores,segunda,0x124);
UVRIA_TAMANHO32(uvria_Tabela_cobradores,0x130);
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_Tabela_cobradores *tabela; uint8_t estado[15],reserva;
    int32_t cobradores[11];uvria_CTeam *time;bool definidos;
} uvria_CFESShootoutTakerSelect;
UVRIA_LAYOUT32(uvria_CFESShootoutTakerSelect,tabela,0xec);
UVRIA_LAYOUT32(uvria_CFESShootoutTakerSelect,estado,0xf0);
UVRIA_LAYOUT32(uvria_CFESShootoutTakerSelect,cobradores,0x100);
UVRIA_LAYOUT32(uvria_CFESShootoutTakerSelect,time,0x12c);
UVRIA_LAYOUT32(uvria_CFESShootoutTakerSelect,definidos,0x130);
#endif
