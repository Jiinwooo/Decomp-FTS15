/* Tabela e critério de ordenação das estatísticas do próprio clube. */
#ifndef UVRIA_CFESEASONMYTEAMSTATS_H
#define UVRIA_CFESEASONMYTEAMSTATS_H
#include "uvria_CFETable.h"
#include "uvria_CFEPanel.h"
#include "uvria_CFEPanelMenu.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_CFETable *tabela;
    int32_t coluna;
    bool inverter;
} uvria_CFESeasonMyTeamStats;
UVRIA_LAYOUT32(uvria_CFESeasonMyTeamStats,tabela,0xa4);
UVRIA_LAYOUT32(uvria_CFESeasonMyTeamStats,coluna,0xa8);
UVRIA_LAYOUT32(uvria_CFESeasonMyTeamStats,inverter,0xac);
typedef struct {
    void (*destroi)(uvria_CFETable *);void (*destroi_e_apaga)(uvria_CFETable *);
    bool (*Process)(uvria_CFETable *);void (*Render)(uvria_CFETable *);
    void (*SetW)(uvria_CFETable *,float);void (*SetH)(uvria_CFETable *,float);
    float (*GetXOffset)(uvria_CFETable *);float (*GetYOffset)(uvria_CFETable *);
    void (*SetPosition)(uvria_CFETable *,float,float,int32_t);void (*Swap)(uvria_CFETable *,int32_t,int32_t,int32_t,int32_t,int32_t);
    void (*SetFirstSelectionIsGoalkeeper)(uvria_CFETable *,bool);uvria_TPoint (*GetSecondarySelection)(uvria_CFETable *);void (*SetSecondarySelection)(uvria_CFETable *,int32_t,int32_t);
} uvria_Tabela_time_vt;
#endif
