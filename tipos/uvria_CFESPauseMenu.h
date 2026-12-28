/* Tela de pausa: painéis, estatísticas da partida e dados de retorno. */
#ifndef UVRIA_CFESPAUSEMENU_H
#define UVRIA_CFESPAUSEMENU_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CTeamManagement.h"
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *estatistica, *estatistica_aux;
    int32_t altura_anuncio, total_jogadores;
    uvria_CFEComponent *menu, *aviso, *opcoes;
    uint32_t reservado_108;
    const int32_t *ids; int32_t selecao;
    bool pronto[2]; uint8_t alinhamento[2];
    uint8_t dados_partida[0x2ff4 + UVRIA_PONTEIROS(33)];
    uint8_t dados_restantes[0x31f0-0x118-0x2ff4];
    uvria_CFEComponent **quadros;
} uvria_CFESPauseMenu;
UVRIA_LAYOUT32(uvria_CFESPauseMenu,menu,0xfc);
UVRIA_LAYOUT32(uvria_CFESPauseMenu,quadros,0x31f0);
typedef struct {
    void (*destroi)(uvria_CFESPauseMenu *); void (*destroi_e_apaga)(uvria_CFESPauseMenu *);
    void (*Init)(uvria_CFESPauseMenu *,void *,void *); void (*InitHelpText)(uvria_CFESPauseMenu *);
    void (*InitCompControl)(uvria_CFESPauseMenu *); bool (*IsFullscreen)(const uvria_CFESPauseMenu *);
    void (*Process)(uvria_CFESPauseMenu *); void (*Render)(uvria_CFESPauseMenu *);
    void (*RenderOver3D)(uvria_CFESPauseMenu *); void (*Render3D)(uvria_CFESPauseMenu *);
    void (*Exit)(uvria_CFESPauseMenu *); void (*RenderPaineis)(uvria_CFESPauseMenu *,bool,bool,void (*)(void *),void *);
} uvria_CFESPauseMenu_vt;
UVRIA_TAMANHO32(uvria_CFESPauseMenu_vt,0x30);
#endif
