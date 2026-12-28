/* Resumo financeiro da temporada: a tela reutiliza integralmente os painéis da base. */
#ifndef UVRIA_CFESSEASONFINANCESUMMARY_H
#define UVRIA_CFESSEASONFINANCESUMMARY_H
#include "uvria_CFEPanelScreen.h"
typedef struct { uvria_CFEPanelScreen tela; } uvria_CFESSeasonFinanceSummary;
typedef struct {
    void (*destroi)(uvria_CFESSeasonFinanceSummary *); void (*destroi_e_apaga)(uvria_CFESSeasonFinanceSummary *);
    void (*Init)(uvria_CFESSeasonFinanceSummary *,void *,void *); void (*InitHelpText)(uvria_CFESSeasonFinanceSummary *);
    void (*InitCompControl)(uvria_CFESSeasonFinanceSummary *); bool (*IsFullscreen)(const uvria_CFESSeasonFinanceSummary *);
    void (*Process)(uvria_CFESSeasonFinanceSummary *); void (*Render)(uvria_CFESSeasonFinanceSummary *);
    void (*RenderOver3D)(uvria_CFESSeasonFinanceSummary *); void (*Render3D)(uvria_CFESSeasonFinanceSummary *);
    void (*Exit)(uvria_CFESSeasonFinanceSummary *); void (*RenderPaineis)(uvria_CFESSeasonFinanceSummary *,bool,bool,void (*)(void *),void *);
} uvria_CFESSeasonFinanceSummary_vt;
UVRIA_TAMANHO32(uvria_CFESSeasonFinanceSummary_vt,0x30);
#endif
