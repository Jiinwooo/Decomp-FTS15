#ifndef UVRIA_CFESSEASONOPTIONS_3_H
#define UVRIA_CFESSEASONOPTIONS_3_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFESeasonResults.h"
#include "uvria_CFESeasonFixtures.h"
typedef struct {uvria_CFEPanel *itens[5];} uvria_Paineis_temporada_3;
typedef struct uvria_Menu_temporada_3 uvria_Menu_temporada_3;
typedef struct {
    void (*destroi)(uvria_Menu_temporada_3 *);
    void (*destroi_e_apaga)(uvria_Menu_temporada_3 *);
    bool (*Process)(uvria_Menu_temporada_3 *);
    void (*Render)(uvria_Menu_temporada_3 *);
} uvria_Menu_temporada_vt_3;
struct uvria_Menu_temporada_3 {
    const uvria_Menu_temporada_vt_3 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
    int32_t total;
    uint8_t desconhecido_a8[0xb4-0xa8];int32_t selecao;
    uint8_t desconhecido_b8[4];uint8_t *alteradas;
    uint8_t desconhecido_c0[8];uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;uint8_t restante[8];
};
UVRIA_LAYOUT32(uvria_Menu_temporada_3,selecao,0xb4);
UVRIA_LAYOUT32(uvria_Menu_temporada_3,opcoes,0xc8);
UVRIA_LAYOUT32(uvria_Menu_temporada_3,paineis,0xcc);
typedef struct {
    uvria_CFEPanelScreen tela;int32_t selecao;
    uvria_CFESeasonFixtures *calendario;uvria_CFESeasonResults *resultados;
    uvria_CFEComponent *classificacao,*estatisticas_time,*estatisticas_torneio;
} uvria_CFESSeasonOptions_3;
UVRIA_TAMANHO32(uvria_Paineis_temporada_3,0x14);
UVRIA_TAMANHO32(uvria_Menu_temporada_3,0xd8);
UVRIA_TAMANHO32(uvria_CFESeasonResults,0x118);
UVRIA_TAMANHO32(uvria_CFESeasonFixtures,0xe8);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions_3,selecao,0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions_3,calendario,0xf0);
UVRIA_LAYOUT32(uvria_CFESSeasonOptions_3,resultados,0xf4);
#endif
