#ifndef UVRIA_CFETABLE_15_H
#define UVRIA_CFETABLE_15_H
#include "uvria_CFEComponent.h"

typedef struct uvria_CFETable_15 uvria_CFETable_15;
typedef struct uvria_CFETableCell_15 uvria_CFETableCell_15;

typedef struct {
    void (*destroi)(uvria_CFETable_15 *);
    void (*destroi_e_apaga)(uvria_CFETable_15 *);
    int32_t (*Process)(uvria_CFETable_15 *);
    void (*Render)(uvria_CFETable_15 *);
    void (*SetW)(uvria_CFETable_15 *, float);
    void (*SetH)(uvria_CFETable_15 *, float);
    float (*GetXOffset)(uvria_CFETable_15 *);
    float (*GetYOffset)(uvria_CFETable_15 *);
    void (*SetPosition)(uvria_CFETable_15 *, float, float, int32_t);
    void (*Swap)(uvria_CFETable_15 *, int32_t, int32_t, int32_t, int32_t, int32_t);
    void (*SetFirstSelectionIsGoalkeeper)(uvria_CFETable_15 *, bool);
    uvria_TPoint (*GetSecondarySelection)(uvria_CFETable_15 *);
    void (*SetSecondarySelection)(uvria_CFETable_15 *, int32_t, int32_t);
} uvria_CFETable_vt_15;

struct uvria_CFETableCell_15 {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)];
    void *dados;                        /* o que a célula mostra quando tem_dados diz o tipo */
    uint32_t tem_dados;                 /* 1 busca de jogador, 2 e-mail, 4 últimos resultados, 8 treinador, 0x10 treino */
    uvria_letra *rotulo;
    uvria_CFETable_15 *tabela;
    int32_t conteudo;                   /* 0xb8: 1 texto, 2 escudo, 3 imagem, 4 time com estrelas */
    uint32_t opcoes;
    int32_t fonte;
    float escala_fonte;
    float desvio_texto_x, desvio_texto_y;
    uint32_t cor_texto;                 /* 0xd0 */
    uint8_t desconhecido_d4[4];
    int32_t realce;                     /* -1 = nenhum */
    int32_t alinhamento;                /* 0 esquerda, 1 direita, 2 centro */
    bool tem_cor;
    float largura_texto;                /* 0xe4: -1 = a da célula */
    const char *imagem;
    float imagem_largura, imagem_altura;/* -1 = a do arquivo */
    uint32_t cor_imagem;
    int32_t time;
};
UVRIA_LAYOUT32(uvria_CFETableCell_15, dados, 0xa8);
UVRIA_LAYOUT32(uvria_CFETableCell_15, rotulo, 0xb0);
UVRIA_LAYOUT32(uvria_CFETableCell_15, fonte, 0xc0);
UVRIA_LAYOUT32(uvria_CFETableCell_15, desvio_texto_y, 0xcc);
UVRIA_LAYOUT32(uvria_CFETableCell_15, realce, 0xd8);
UVRIA_LAYOUT32(uvria_CFETableCell_15, tem_cor, 0xe0);
UVRIA_LAYOUT32(uvria_CFETableCell_15, largura_texto, 0xe4);
UVRIA_LAYOUT32(uvria_CFETableCell_15, time, 0xf8);

struct uvria_CFETable_15 {
    const uvria_CFETable_vt_15 *vt;     /* daqui até 0xa4 é a CFEComponent, com a tabela virtual maior */
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68 - 0x24];
    int32_t ancora;
    int32_t desvio_x, desvio_y;
    uvria_TRect toque;
    uvria_TRect desenho_inicial;
    uvria_TRect toque_inicial;
    void *brilho, *pulso;               /* 0xa4 */
    int32_t colunas, linhas, total;
    uvria_CFETableCell_15 **celulas;
    int32_t *setas;                     /* por coluna: 1 crescente, 2 decrescente, 0 sem seta */
    int32_t tipo_selecao, tipo_destaque;
    uvria_TPoint selecao, destaque;     /* x = coluna, y = linha */
    uint8_t desconhecido_d8[0xe8 - 0xd8];
    bool interativa;                    /* 0xe8 */
    int32_t coluna_ordenada;
    uint8_t desconhecido_f0[8];
    bool crescente;
    uint8_t desconhecido_f9[7 + UVRIA_PONTEIROS(1)];
    uvria_TRect titulo;
};
UVRIA_LAYOUT32(uvria_CFETable_15, rolagem, 0x18);
UVRIA_LAYOUT32(uvria_CFETable_15, brilho, 0xa4);
UVRIA_LAYOUT32(uvria_CFETable_15, colunas, 0xac);
UVRIA_LAYOUT32(uvria_CFETable_15, celulas, 0xb8);
UVRIA_LAYOUT32(uvria_CFETable_15, tipo_destaque, 0xc4);
UVRIA_LAYOUT32(uvria_CFETable_15, selecao, 0xc8);
UVRIA_LAYOUT32(uvria_CFETable_15, coluna_ordenada, 0xec);
UVRIA_LAYOUT32(uvria_CFETable_15, crescente, 0xf8);
UVRIA_LAYOUT32(uvria_CFETable_15, titulo, 0x100);
UVRIA_LAYOUT32(uvria_CFETable_15, interativa, 0xe8);
UVRIA_TAMANHO32(uvria_CFETable_15, 0x110);

typedef struct {                        /* a tabela simples como o new a pede */
    uvria_CFETable_15 base;
    int32_t tempo_toque;
    uint32_t cor_selecao;
} uvria_Tabela_simples_15;
UVRIA_TAMANHO32(uvria_Tabela_simples_15, 0x118);
#endif
