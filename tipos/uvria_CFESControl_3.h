#ifndef UVRIA_CFESCONTROL_3_H
#define UVRIA_CFESCONTROL_3_H
#include "uvria_CFESControl.h"
#include "uvria_CFEControl.h"
#include "uvria_CFETable.h"
#include "uvria_CFEPanelMenu.h"
#include "uvria_CFEPlayerContractDialog_3.h"
typedef struct {
    uvria_CFEPanelMenu base;
    int32_t selecionado;
    bool fixa;
    uint8_t desconhecido_d5[3];
} uvria_Menu_painel_controle_3;
UVRIA_TAMANHO32(uvria_Menu_painel_controle_3,0xd8);
typedef struct {uvria_CFEPanel *itens[3];} uvria_Paineis_controle_3;
typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t ajustes[5],anteriores[5];
    uint8_t desconhecido_f6[2];
    int32_t modo_controle;
    uvria_CFETable *descricao[2];
    int32_t selecoes[4];
    bool em_partida;
    uint8_t desconhecido_115[3];
    uvria_CFEControl *controles[2];
    uvria_Menu_contrato_3 *menu;
    int32_t aba;
    uvria_Menu_painel_controle_3 *menu_painel;
} uvria_CFESControl_3;
UVRIA_LAYOUT32(uvria_CFESControl_3,descricao,0xfc);
UVRIA_LAYOUT32(uvria_CFESControl_3,selecoes,0x104);
UVRIA_LAYOUT32(uvria_CFESControl_3,menu,0x120);
UVRIA_LAYOUT32(uvria_CFESControl_3,menu_painel,0x128);
typedef struct {uint8_t dados[0x8abe + UVRIA_PONTEIROS(93)];bool em_partida;} uvria_TGame_controle_3;
typedef struct {uint8_t dados[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_Contexto_controle_3;
typedef struct {uint8_t desconhecido[0x8c48 + UVRIA_PONTEIROS(6)];uint8_t ajustes[5];uint8_t restante[0x9294-0x8c4d];} uvria_Perfil_controle_3;
#endif
