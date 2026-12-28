/* Seleção dos grupos da copa. */
#ifndef UVRIA_CFESGROUPSELECT_H
#define UVRIA_CFESGROUPSELECT_H
#include "uvria_CFEPanelScreen.h"
typedef struct { uvria_CFEPanelScreen tela; } uvria_CFESGroupSelect;
typedef struct {
    void (*destroi)(uvria_CFESGroupSelect *); void (*destroi_e_apaga)(uvria_CFESGroupSelect *);
    void (*Init)(uvria_CFESGroupSelect *,void *,void *); void (*InitHelpText)(uvria_CFESGroupSelect *);
    void (*InitCompControl)(uvria_CFESGroupSelect *); bool (*IsFullscreen)(const uvria_CFESGroupSelect *);
    void (*Process)(uvria_CFESGroupSelect *); void (*Render)(uvria_CFESGroupSelect *);
    void (*RenderOver3D)(uvria_CFESGroupSelect *); void (*Render3D)(uvria_CFESGroupSelect *);
    void (*Exit)(uvria_CFESGroupSelect *); void (*RenderPaineis)(uvria_CFESGroupSelect *,bool,bool,void (*)(void *),void *);
} uvria_CFESGroupSelect_vt;
UVRIA_TAMANHO32(uvria_CFESGroupSelect_vt,0x30);
#endif
