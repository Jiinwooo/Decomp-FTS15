/* Quadro de estatísticas: o que cada tipo de item guarda. Todos ocupam o mesmo espaço e terminam com altura, largura e tipo. */
#ifndef UVRIA_CFESTATSBOX_15_H
#define UVRIA_CFESTATSBOX_15_H
#include "uvria_CFEStatsBox.h"
#include "uvria_CSeasonSchedule.h"

/* o quadro visto com a lista de um tipo só */
#define UVRIA_QUADRO_DE_15(Quadro, Item) \
    typedef struct { \
        uvria_CFEComponent peca; int32_t tipo; Item *itens; int32_t total; uvria_TRect area; \
        int32_t direcao, pausa; uint8_t flag_a, flag_b; int32_t atual, quadro, fase; float x, y; \
    } Quadro; \
    UVRIA_LAYOUT32(Quadro, y, 0xdc); \
    UVRIA_TAMANHO_FIXO(Item, 0x7c10)

typedef struct {
    int32_t total;
    uvria_letra textos[31][512];
    float altura, largura; int32_t tipo;
} uvria_Item_texto_15;
UVRIA_QUADRO_DE_15(uvria_Quadro_textos_15, uvria_Item_texto_15);

typedef struct {
    uvria_letra nome[68], cargo[64], frase[32], linha_a[32], linha_c[64], linha_b[64];
    int32_t time;
    uint8_t desconhecido_28c[0x7978];
    float altura, largura; int32_t tipo;
} uvria_Item_treinador_15;
UVRIA_LAYOUT_FIXO(uvria_Item_treinador_15, linha_b, 0x208);
UVRIA_QUADRO_DE_15(uvria_Quadro_treinador_15, uvria_Item_treinador_15);

typedef struct { int32_t mandante, visitante; } uvria_Jogo_do_quadro_15;
typedef struct {
    uvria_letra titulo[256];
    int32_t time, total_times;
    uvria_Jogo_do_quadro_15 jogos[72];
    int32_t mostra;
    uint8_t desconhecido_44c[0x77b8];
    float altura, largura; int32_t tipo;
} uvria_Item_jogos_15;
UVRIA_LAYOUT_FIXO(uvria_Item_jogos_15, mostra, 0x448);
UVRIA_QUADRO_DE_15(uvria_Quadro_jogos_15, uvria_Item_jogos_15);

typedef struct { int32_t time, saldo, pontos; } uvria_Linha_da_liga_15;
typedef struct {
    uvria_letra titulo[256];
    int32_t time, total;
    uvria_Linha_da_liga_15 linhas[48];
    int32_t mostra;
    uint8_t desconhecido_44c[0x77b8];
    float altura, largura; int32_t tipo;
} uvria_Item_liga_15;
UVRIA_LAYOUT_FIXO(uvria_Item_liga_15, mostra, 0x448);
UVRIA_QUADRO_DE_15(uvria_Quadro_liga_15, uvria_Item_liga_15);

typedef struct {
    uvria_letra titulo[256];
    int32_t liga, torneio, time;
    uint8_t desconhecido_20c[0x79f8];
    float altura, largura; int32_t tipo;
} uvria_Item_time_15;
UVRIA_QUADRO_DE_15(uvria_Quadro_time_15, uvria_Item_time_15);

typedef struct { uint8_t desconhecido_0[0x55], camisa, desconhecido_56[0x1e]; } uvria_Titular_15;
UVRIA_TAMANHO_FIXO(uvria_Titular_15, 0x74);
typedef struct {
    uvria_Titular_15 titulares[11];
    uint8_t machucado[11], suspenso[11], contratado[11], emprestado[11];
    int32_t formacao, filosofia;
    uint8_t desconhecido_530[0x76d4];
    float altura, largura; int32_t tipo;
} uvria_Item_escalacao_15;
UVRIA_LAYOUT_FIXO(uvria_Item_escalacao_15, emprestado, 0x51d);
UVRIA_LAYOUT_FIXO(uvria_Item_escalacao_15, formacao, 0x528);
UVRIA_QUADRO_DE_15(uvria_Quadro_escalacao_15, uvria_Item_escalacao_15);

typedef struct { int32_t desconhecido_0, de, para, desconhecido_c, valor, desconhecido_14; } uvria_Negocio_15;
typedef struct {
    int32_t total;
    uvria_Negocio_15 negocios[6];
    uvria_letra nomes[6][256];
    uint8_t desconhecido_c94[0x6f70];
    float altura, largura; int32_t tipo;
} uvria_Item_transferencias_15;
UVRIA_LAYOUT_FIXO(uvria_Item_transferencias_15, nomes, 0x94);
UVRIA_QUADRO_DE_15(uvria_Quadro_transferencias_15, uvria_Item_transferencias_15);

typedef struct {
    uvria_letra titulo[256], competicao[256], local[256];
    int32_t mandante, visitante, turno;
    uvria_CDateInfo data;
    bool da_pessoa;                     /* 0x61c: jogo da pessoa, com o prêmio em créditos embaixo */
    uint8_t desconhecido_61d[3];
} uvria_Partida_do_quadro_15;
UVRIA_LAYOUT_FIXO(uvria_Partida_do_quadro_15, data, 0x60c);
UVRIA_TAMANHO_FIXO(uvria_Partida_do_quadro_15, 0x620);
typedef struct {
    uvria_Partida_do_quadro_15 jogo;
    uint8_t desconhecido_620[0x75e4];
    float altura, largura; int32_t tipo;
} uvria_Item_partida_15;
UVRIA_QUADRO_DE_15(uvria_Quadro_partida_15, uvria_Item_partida_15);

typedef struct {
    uvria_letra titulo[256];
    int32_t mandante, visitante, gols_mandante, gols_visitante;
    uint8_t marca_mandante, marca_visitante;    /* 0x210: bit 1 = passou nos pênaltis */
    bool numa_linha;
    uint8_t desconhecido_213[0x79f1];
    float altura, largura; int32_t tipo;
} uvria_Item_resultado_15;
UVRIA_LAYOUT_FIXO(uvria_Item_resultado_15, numa_linha, 0x212);
UVRIA_QUADRO_DE_15(uvria_Quadro_resultado_15, uvria_Item_resultado_15);
#endif
