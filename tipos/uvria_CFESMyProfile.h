/* Perfil do jogador e seis quadros de navegação. */
#ifndef UVRIA_CFESMYPROFILE_H
#define UVRIA_CFESMYPROFILE_H
#include "uvria_CFEPanelScreen.h"
typedef struct { uvria_CFEComponent *itens[6]; } uvria_Quadros_perfil;
typedef struct { uvria_CFEPanelScreen tela; uint32_t reservado; uvria_Quadros_perfil *quadros; } uvria_CFESMyProfile;
UVRIA_LAYOUT32(uvria_CFESMyProfile,quadros,0xf0);
typedef struct {
    void (*destroi)(uvria_CFESMyProfile *); void (*destroi_e_apaga)(uvria_CFESMyProfile *);
    void (*Init)(uvria_CFESMyProfile *,void *,void *); void (*InitHelpText)(uvria_CFESMyProfile *);
    void (*InitCompControl)(uvria_CFESMyProfile *); bool (*IsFullscreen)(const uvria_CFESMyProfile *);
    void (*Process)(uvria_CFESMyProfile *); void (*Render)(uvria_CFESMyProfile *);
    void (*RenderOver3D)(uvria_CFESMyProfile *); void (*Render3D)(uvria_CFESMyProfile *);
    void (*Exit)(uvria_CFESMyProfile *); void (*RenderPaineis)(uvria_CFESMyProfile *,bool,bool,void (*)(void *),void *);
} uvria_CFESMyProfile_vt;
UVRIA_TAMANHO32(uvria_CFESMyProfile_vt,0x30);
#endif
