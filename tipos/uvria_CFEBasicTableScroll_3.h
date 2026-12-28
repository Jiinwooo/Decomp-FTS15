#ifndef UVRIA_CFEBASICTABLESCROLL_3_H
#define UVRIA_CFEBASICTABLESCROLL_3_H
#include "uvria_CFETable.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_Efeito_tabela *brilho, *pulso;
    int32_t colunas,linhas,total;
    uvria_CFETableCell_tabela **celulas;
    uint8_t desconhecido_bc[4 + UVRIA_PONTEIROS(1)];
    int32_t tipo_selecao,tipo_destaque;
    uvria_TPoint selecao,destaque;
    uint8_t desconhecido_d8[4];
    int32_t linha_pulso;
    uint8_t desconhecido_e0[8];
    bool interativo;
    uint8_t desconhecido_e9[3];
    int32_t coluna_ordenada;
    uint8_t desconhecido_f0[8];
    bool crescente,destaque_ativo,efeitos_iniciados;
    uint8_t desconhecido_fb[5 + UVRIA_PONTEIROS(1)];
    uvria_TRect titulo;
} uvria_TabelaRolavelBase_3;
UVRIA_LAYOUT32(uvria_TabelaRolavelBase_3,celulas,0xb8);
UVRIA_LAYOUT32(uvria_TabelaRolavelBase_3,linha_pulso,0xdc);
UVRIA_LAYOUT32(uvria_TabelaRolavelBase_3,interativo,0xe8);
UVRIA_LAYOUT32(uvria_TabelaRolavelBase_3,destaque_ativo,0xf9);
UVRIA_TAMANHO32(uvria_TabelaRolavelBase_3,0x110);

struct uvria_CFETableCell_tabela {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)];
    void *dados;
    int32_t parametro;
    uvria_letra *rotulo;
    uvria_TabelaRolavelBase_3 *tabela;
    int32_t conteudo,opcoes;
    uint8_t desconhecido_c0[12];
    float desvio_texto_y;
    uint8_t desconhecido_d0[8];
    uint32_t cor;
    int32_t alinhamento;
    bool ativa;
    uint8_t desconhecido_e1[7];
    void *auxiliar;
};
UVRIA_LAYOUT32(uvria_CFETableCell_tabela,cor,0xd8);
UVRIA_LAYOUT32(uvria_CFETableCell_tabela,ativa,0xe0);
typedef struct {
    uvria_TabelaRolavelBase_3 tabela;
    uint8_t desconhecido_110[8];
    bool toque_ativo;
    uint8_t desconhecido_119[7];
    float velocidade, deslocamento, toque_x, toque_y;
    bool arrastando;
    uint8_t desconhecido_131[3];
    int32_t centro,linha;
    bool selecionou,pressionado;
    uint8_t desconhecido_13e[2];
    int32_t quadros;
} uvria_CFEBasicTableScroll_3;
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll_3,velocidade,0x120);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll_3,centro,0x134);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll_3,linha,0x138);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll_3,quadros,0x140);
#endif
