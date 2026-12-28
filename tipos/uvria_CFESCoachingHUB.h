/* Central de técnicos: menu de dois painéis e tabelas de profissionais. */
#ifndef UVRIA_CFESCOACHINGHUB_H
#define UVRIA_CFESCOACHINGHUB_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
typedef struct { uvria_CFEPanelMenu base; int32_t atual; uint32_t reservado; } uvria_Menu_tecnicos;
UVRIA_TAMANHO32(uvria_Menu_tecnicos,0xd8);
typedef struct { uvria_CFEPanel *itens[2]; } uvria_Paineis_tecnicos;
typedef struct {
    uvria_CFEPanelScreen tela; uvria_Menu_tecnicos *menu;
} uvria_CFESCoachingHUB;
UVRIA_LAYOUT32(uvria_CFESCoachingHUB, menu,0xec);
UVRIA_TAMANHO32(uvria_CFESCoachingHUB,0xf0);
typedef struct {
    void (*destroi)(uvria_CFESCoachingHUB *); void (*destroi_e_apaga)(uvria_CFESCoachingHUB *);
    void (*Init)(uvria_CFESCoachingHUB *,void *,void *); void (*InitHelpText)(uvria_CFESCoachingHUB *);
    void (*InitCompControl)(uvria_CFESCoachingHUB *); bool (*IsFullscreen)(const uvria_CFESCoachingHUB *);
    void (*Process)(uvria_CFESCoachingHUB *); void (*Render)(uvria_CFESCoachingHUB *);
    void (*RenderOver3D)(uvria_CFESCoachingHUB *); void (*Render3D)(uvria_CFESCoachingHUB *);
    void (*Exit)(uvria_CFESCoachingHUB *); void (*RenderPaineis)(uvria_CFESCoachingHUB *,bool,bool,void (*)(void *),void *);
} uvria_CFESCoachingHUB_vt;
UVRIA_TAMANHO32(uvria_CFESCoachingHUB_vt,0x30);
#endif
