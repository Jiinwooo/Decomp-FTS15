/* Escolha do modo de jogo: menu de quatro painéis e quadros de estatísticas. */
#ifndef UVRIA_CFESGAMEMODESELECT_H
#define UVRIA_CFESGAMEMODESELECT_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
#include "uvria_CFEStatsBox.h"
typedef struct { uvria_CFEPanelMenu base; int32_t atual; uint32_t reservado; } uvria_Menu_modos;
UVRIA_TAMANHO32(uvria_Menu_modos,0xd8);
typedef struct { uvria_CFEPanel *itens[4]; } uvria_Paineis_modos;
typedef struct {
    uvria_CFEPanelScreen tela; uvria_Menu_modos *menu;
    void *reservado; uvria_CFEStatsBox **quadros;
} uvria_CFESGameModeSelect;
UVRIA_LAYOUT32(uvria_CFESGameModeSelect, menu,0xec);
UVRIA_LAYOUT32(uvria_CFESGameModeSelect, quadros,0xf4);
UVRIA_TAMANHO32(uvria_CFESGameModeSelect,0xf8);
typedef struct {
    void (*destroi)(uvria_CFESGameModeSelect *); void (*destroi_e_apaga)(uvria_CFESGameModeSelect *);
    void (*Init)(uvria_CFESGameModeSelect *,void *,void *); void (*InitHelpText)(uvria_CFESGameModeSelect *);
    void (*InitCompControl)(uvria_CFESGameModeSelect *); bool (*IsFullscreen)(const uvria_CFESGameModeSelect *);
    void (*Process)(uvria_CFESGameModeSelect *); void (*Render)(uvria_CFESGameModeSelect *);
    void (*RenderOver3D)(uvria_CFESGameModeSelect *); void (*Render3D)(uvria_CFESGameModeSelect *);
    void (*Exit)(uvria_CFESGameModeSelect *); void (*RenderPaineis)(uvria_CFESGameModeSelect *,bool,bool,void (*)(void *),void *);
} uvria_CFESGameModeSelect_vt;
UVRIA_TAMANHO32(uvria_CFESGameModeSelect_vt,0x30);
#endif
