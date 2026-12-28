/* Leitura de mensagens e exclusão de ofertas da temporada. */
#ifndef UVRIA_CFEEMAILREADER_H
#define UVRIA_CFEEMAILREADER_H
#include "uvria_CFEButton.h"

typedef struct {
    uint16_t jogador;
    uint8_t desconhecido_2[0x402];
    uint8_t assunto;                /* 0 estádio, 1 treinador, 2 finanças, 3 agente */
} uvria_Dados_leitor;
UVRIA_LAYOUT32(uvria_Dados_leitor, assunto, 0x404);

typedef struct {
    int32_t id;
    int32_t tipo;
    uint8_t desconhecido_8[0x24 + UVRIA_PONTEIROS(3)];
    uvria_Dados_leitor *dados;
} uvria_Email_leitor;
UVRIA_LAYOUT32(uvria_Email_leitor, tipo, 4);
UVRIA_LAYOUT32(uvria_Email_leitor, dados, 0x2c);

/* A versão do botão devolve o resultado de Process, que a base ignora. */
typedef struct uvria_Botao_leitor uvria_Botao_leitor;
typedef struct {
    void (*destroi)(uvria_Botao_leitor *);
    void (*destroi_e_apaga)(uvria_Botao_leitor *);
    int32_t (*Process)(uvria_Botao_leitor *);
    void (*Render)(uvria_Botao_leitor *);
    void (*SetW)(uvria_Botao_leitor *, float);
    void (*SetH)(uvria_Botao_leitor *, float);
    float (*GetXOffset)(uvria_Botao_leitor *);
    float (*GetYOffset)(uvria_Botao_leitor *);
} uvria_Botao_leitor_vt;
struct uvria_Botao_leitor {
    const uvria_Botao_leitor_vt *vt;
};


typedef struct {
    uvria_CFEComponent peca;
    float altura;
    uvria_TRect painel;
    uvria_Email_leitor *selecionado;
    void *retrato;
    uvria_Botao_leitor *excluir;
    uvria_CFEComponent *acao_a;
    uvria_CFEComponent *acao_b;
    uvria_CFEComponent *acao_c;
} uvria_CFEEmailReader;
UVRIA_LAYOUT32(uvria_CFEEmailReader, altura, 0xa4);
UVRIA_LAYOUT32(uvria_CFEEmailReader, painel, 0xa8);
UVRIA_LAYOUT32(uvria_CFEEmailReader, selecionado, 0xb8);
UVRIA_LAYOUT32(uvria_CFEEmailReader, retrato, 0xbc);
UVRIA_LAYOUT32(uvria_CFEEmailReader, excluir, 0xc0);
UVRIA_LAYOUT32(uvria_CFEEmailReader, acao_a, 0xc4);
UVRIA_LAYOUT32(uvria_CFEEmailReader, acao_b, 0xc8);
UVRIA_LAYOUT32(uvria_CFEEmailReader, acao_c, 0xcc);
#endif
