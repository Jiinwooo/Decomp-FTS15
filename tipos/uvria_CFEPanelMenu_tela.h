/* O menu de painéis visto pelas telas: a tabela virtual com o retorno do Process, a opção escolhida e o tamanho inteiro. */
#ifndef UVRIA_CFEPANELMENU_TELA_H
#define UVRIA_CFEPANELMENU_TELA_H
#include "uvria_CFEPanelMenu.h"

typedef struct uvria_Menu_da_tela uvria_Menu_da_tela;
typedef struct {
    void (*destroi)(uvria_Menu_da_tela *);
    void (*destroi_e_apaga)(uvria_Menu_da_tela *);
    bool (*Process)(uvria_Menu_da_tela *);      /* diz se uma opção foi escolhida */
    void (*Render)(uvria_Menu_da_tela *);
} uvria_Menu_da_tela_vt;
struct uvria_Menu_da_tela {
    const uvria_Menu_da_tela_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0xa4 - 0x24];
    int32_t total;                      /* 0xa4 */
    uint8_t desconhecido_a8[0xb4 - 0xa8];
    int32_t selecao;                    /* 0xb4 */
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;                 /* 0xbc */
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;         /* 0xc8 */
    uvria_CFEPanel **paineis;
    int32_t atual, reservado;
};
UVRIA_LAYOUT32(uvria_Menu_da_tela, total, 0xa4);
UVRIA_LAYOUT32(uvria_Menu_da_tela, selecao, 0xb4);
UVRIA_LAYOUT32(uvria_Menu_da_tela, opcoes, 0xc8);
UVRIA_TAMANHO32(uvria_Menu_da_tela, 0xd8);
#endif
