/* Mensagens da carreira: o que cada tipo guarda e o leitor que as mostra. */
#ifndef UVRIA_CFEEMAILREADER_13_H
#define UVRIA_CFEEMAILREADER_13_H
#include "uvria_CFEComponent.h"
#include "uvria_TPlayerInfo.h"
#include "uvria_CSeasonSchedule.h"

enum {                              /* EEmailType, os que têm tratamento próprio */
    UVRIA_EMAIL_OFERTA = 5,         /* alguém quer comprar um jogador nosso */
    UVRIA_EMAIL_EMPREGO = 9,
    UVRIA_EMAIL_SERVICO = 13,       /* treinador, investimento ou agente disponível */
    UVRIA_EMAIL_ESCALACAO = 17,
    UVRIA_EMAIL_BUSCA = 18
};
/* O que vem no anexo muda com o tipo da mensagem. Este é o desenho mais geral, com os campos que decidem alguma coisa;
 * o leitor olha o mesmo bloco pelos tipos abaixo. Oferta: time, jogador, valor, salário. */
typedef struct {
    int32_t time, jogador, valor, salario;
    int32_t colocacao;                                      /* 0x10: no emprego, -1 = sem colocação */
    int32_t extra_14, extra_18, extra_1c, extra_20, extra_24;
    uint8_t quantos_a, desconhecido_29[0x33 - 0x29], recado_33;     /* 0x28: objetivos da temporada */
    int32_t itens_b[7];
    uint8_t quantos_b, desconhecido_51[3];
    int32_t itens_c[9];
    uint8_t quantos_c, desconhecido_79[0x7c - 0x79];        /* do mês */
    uint8_t renovou, desconhecido_7d[3];
    int32_t itens_d[8];
    uint8_t quantos_d, desconhecido_a1[0x200 - 0xa1];
    int32_t torneio_200;
    uint32_t desconhecido_204[(0x3f4 - 0x204) / 4];
    uint32_t torneios;                                      /* 0x3f4: máscara dos que o clube disputa */
    int32_t pais, nivel;
    int32_t treinador;                                      /* 0x400: índice do treinador ou do agente, ou o investimento */
    uint8_t servico;                                        /* 0x404 */
    uint8_t desconhecido_405[3];
    uint32_t desconhecido_408[(0x480 - 0x408) / 4];
    int32_t torneio_480, time_484;
    uint64_t desconhecido_488[(0x1180 - 0x488) / 8];
} uvria_DadosEmail_13;
UVRIA_LAYOUT_FIXO(uvria_DadosEmail_13, quantos_b, 0x50);
UVRIA_LAYOUT_FIXO(uvria_DadosEmail_13, quantos_d, 0xa0);
UVRIA_LAYOUT_FIXO(uvria_DadosEmail_13, torneios, 0x3f4);
UVRIA_LAYOUT_FIXO(uvria_DadosEmail_13, servico, 0x404);
UVRIA_LAYOUT_FIXO(uvria_DadosEmail_13, time_484, 0x484);

typedef struct {                                                                                    /* tipo 9 */
    int32_t desconhecido_0, time, temporada, torneio, colocacao;
    uvria_CDateInfo data;
    uvria_letra dinheiro[256]; uvria_TPlayerInfo destaques[4];
    uint32_t torneios; int32_t pais, nivel;
} uvria_AnexoEmprego_13;
UVRIA_LAYOUT_FIXO(uvria_AnexoEmprego_13, dinheiro, 0x24);
UVRIA_LAYOUT_FIXO(uvria_AnexoEmprego_13, destaques, 0x224);
UVRIA_LAYOUT_FIXO(uvria_AnexoEmprego_13, nivel, 0x3fc);
typedef struct {                                                                                    /* tipo 12 */
    int32_t time, jogador, valor, desconhecido_c; uint8_t desconhecido_10, saiu, de_volta, dispensado;
} uvria_AnexoSaida_13;
UVRIA_LAYOUT_FIXO(uvria_AnexoSaida_13, saiu, 0x11);
typedef struct { uvria_letra texto[256], titulo[256]; int32_t indice; uint8_t servico; } uvria_AnexoServico_13;          /* tipo 13 */

typedef struct {
    int32_t id, tipo;
    uint8_t desconhecido_8[8];
    uvria_CDateInfo data;           /* 0x10 */
    const uvria_letra *assunto, *remetente, *texto;
    uvria_DadosEmail_13 *dados;     /* 0x2c */
} uvria_Email_13;
UVRIA_LAYOUT32(uvria_Email_13, dados, 0x2c);

typedef struct {                    /* CFEButton, com os quatro estados do toque */
    uvria_CFEComponent peca;
    uvria_TRect clique;
    bool ativo, habilitado, selecionado, pressionado;       /* 0xb4 */
    uvria_letra texto[256];
    char imagem[257], imagem_interna[256];
    bool tem_texto, alternancia, repetir;
    uint32_t quadros, cor;
} uvria_CFEButton_13;
UVRIA_LAYOUT32(uvria_CFEButton_13, habilitado, 0xb5);
UVRIA_TAMANHO32(uvria_CFEButton_13, 0x4c4);

typedef struct {
    uvria_CFEComponent peca;
    float altura;
    uvria_TRect painel;             /* 0xa8 */
    uvria_Email_13 *email;          /* 0xb8 */
    void *retrato;
    uvria_CFEButton_13 *excluir, *aceitar, *recusar, *extra;
} uvria_CFEEmailReader_13;
UVRIA_LAYOUT32(uvria_CFEEmailReader_13, painel, 0xa8);
UVRIA_LAYOUT32(uvria_CFEEmailReader_13, email, 0xb8);
UVRIA_LAYOUT32(uvria_CFEEmailReader_13, extra, 0xcc);
UVRIA_TAMANHO32(uvria_CFEEmailReader_13, 0xd0);
#endif
