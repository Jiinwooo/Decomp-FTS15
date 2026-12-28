/* Dados da tela de opções, que mantém uma cópia das configurações do perfil. */
#ifndef UVRIA_CFESOPTIONS_H
#define UVRIA_CFESOPTIONS_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEMenu.h"
typedef struct {
    uint8_t desconhecido_0[0x0c]; int32_t idioma; uint8_t desconhecido_10[0x8c-0x10];
    int32_t social; uint8_t desconhecido_90[0x698-0x90]; int32_t opcao_avancada;
    uint8_t desconhecido_69c[0x6bc-0x69c];
} uvria_Ajustes_opcoes;
typedef struct { uint8_t desconhecido_0[9 + UVRIA_PONTEIROS(1)]; bool bloqueada; uint8_t resto[0x30-10 + UVRIA_PONTEIROS(3)]; const char *imagem; uint8_t fim[4]; } uvria_Opcao_painel_opcoes;
typedef struct {
    uvria_CFEComponent peca; uint8_t desconhecido_a4[0xb4-0xa4]; int32_t selecao;
    uint8_t desconhecido_b8[4]; uint8_t *alteradas; uint8_t desconhecido_c0[8];
    uvria_Opcao_painel_opcoes *opcoes; uvria_CFEPanel **paineis;
    int32_t atual; uint8_t desconhecido_d4[4];
} uvria_PainelMenu_opcoes;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_PainelMenu_opcoes *painel;
    uvria_CFEMenu *menu;
    int32_t selecionado;
    bool em_partida;
    uvria_Ajustes_opcoes ajustes;
    uint8_t desconhecido_7b8[4];
    int32_t estado;
} uvria_CFESOptions;
UVRIA_TAMANHO32(uvria_Ajustes_opcoes,0x6bc);
UVRIA_LAYOUT32(uvria_CFESOptions, ajustes,0xfc);
UVRIA_LAYOUT32(uvria_CFESOptions, estado,0x7bc);
UVRIA_LAYOUT32(uvria_PainelMenu_opcoes, selecao,0xb4);
UVRIA_LAYOUT32(uvria_PainelMenu_opcoes, atual,0xd0);
UVRIA_TAMANHO32(uvria_PainelMenu_opcoes,0xd8);
UVRIA_TAMANHO32(uvria_CFEMenu,0xf0);
typedef struct {
 void (*destroi)(uvria_CFESOptions *); void (*destroi_e_apaga)(uvria_CFESOptions *);
 void (*Init)(uvria_CFESOptions *,void *,void *); void (*InitHelpText)(uvria_CFESOptions *);
 void (*InitCompControl)(uvria_CFESOptions *); bool (*IsFullscreen)(const uvria_CFESOptions *);
 void (*Process)(uvria_CFESOptions *); void (*Render)(uvria_CFESOptions *);
 void (*RenderOver3D)(uvria_CFESOptions *); void (*Render3D)(uvria_CFESOptions *);
 void (*Exit)(uvria_CFESOptions *); void (*RenderPaineis)(uvria_CFESOptions *,bool,bool,void (*)(void *),void *);
} uvria_CFESOptions_vt;
UVRIA_TAMANHO32(uvria_CFESOptions_vt,0x30);
#endif
