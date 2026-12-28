#ifndef UVRIA_CFESSELECTPLAYER_3_H
#define UVRIA_CFESSELECTPLAYER_3_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CGfxKits.h"
#include "uvria_CCustomData.h"
typedef struct {uint16_t id;uvria_letra nome[17],sobrenome[17];uint8_t outros[0x71-0x46];uint8_t botas;uint8_t fim[2];} uvria_Info_selecao_3;
UVRIA_LAYOUT_FIXO(uvria_Info_selecao_3,sobrenome,0x24);
UVRIA_TAMANHO_FIXO(uvria_Info_selecao_3,0x74);
typedef struct {uvria_CFEPanel *itens[3];} uvria_Paineis_selecao_3;
typedef struct uvria_Peca_selecao_3 uvria_Peca_selecao_3;
typedef struct {
    void (*destroi)(uvria_Peca_selecao_3 *);
    void (*destroi_e_apaga)(uvria_Peca_selecao_3 *);
    bool (*Process)(uvria_Peca_selecao_3 *);
    void (*Render)(uvria_Peca_selecao_3 *);
} uvria_Peca_selecao_vt_3;
struct uvria_Peca_selecao_3 {
    const uvria_Peca_selecao_vt_3 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
};
typedef struct {
    uvria_Peca_selecao_3 peca;int32_t total;
    uint8_t desconhecido_a8[0xb4-0xa8];int32_t selecao;
    uint8_t desconhecido_b8[4];uint8_t *alteradas;
    uint8_t desconhecido_c0[8];uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;uint8_t restante[8];
} uvria_Menu_selecao_3;
UVRIA_LAYOUT32(uvria_Menu_selecao_3,selecao,0xb4);
UVRIA_TAMANHO32(uvria_Paineis_selecao_3,0xc);
UVRIA_TAMANHO32(uvria_Menu_selecao_3,0xd8);
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CTeam *time;
    uvria_CFEComponent *campo;
    uvria_Menu_selecao_3 *menu;
} uvria_CFESSelectPlayer_3;
UVRIA_LAYOUT32(uvria_CFESSelectPlayer_3,time,0xec);
UVRIA_LAYOUT32(uvria_CFESSelectPlayer_3,campo,0xf0);
UVRIA_LAYOUT32(uvria_CFESSelectPlayer_3,menu,0xf4);
#endif
