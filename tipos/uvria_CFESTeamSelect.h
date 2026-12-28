/* Escolha de times por painel e por jogador. */
#ifndef UVRIA_CFESTEAMSELECT_H
#define UVRIA_CFESTEAMSELECT_H
#include "uvria_CFEPanelScreen.h"
typedef struct { uvria_CFEPanelScreen tela; } uvria_CFESTeamSelect;
typedef struct {
    void (*destroi)(uvria_CFESTeamSelect *); void (*destroi_e_apaga)(uvria_CFESTeamSelect *);
    void (*Init)(uvria_CFESTeamSelect *,void *,void *); void (*InitHelpText)(uvria_CFESTeamSelect *);
    void (*InitCompControl)(uvria_CFESTeamSelect *); bool (*IsFullscreen)(const uvria_CFESTeamSelect *);
    void (*Process)(uvria_CFESTeamSelect *); void (*Render)(uvria_CFESTeamSelect *);
    void (*RenderOver3D)(uvria_CFESTeamSelect *); void (*Render3D)(uvria_CFESTeamSelect *);
    void (*Exit)(uvria_CFESTeamSelect *); void (*RenderPaineis)(uvria_CFESTeamSelect *,bool,bool,void (*)(void *),void *);
} uvria_CFESTeamSelect_vt;
UVRIA_TAMANHO32(uvria_CFESTeamSelect_vt,0x30);
#endif
