/* Tipos do mercado de jogadores (CTransfers). */
#ifndef UVRIA_CTRANSFERS_H
#define UVRIA_CTRANSFERS_H
#include "uvria_fts15_tipos.h"

typedef struct {
    int32_t id, time;                   /* time -1 = sem clube */
    uvria_letra nome[18];               /* 8 */
    uint8_t posicao, nota;              /* 0x2c */
    int32_t valor;                      /* 0x30 */
} uvria_TPlayerSearchInfo;
UVRIA_LAYOUT_FIXO(uvria_TPlayerSearchInfo, valor, 0x30);
UVRIA_TAMANHO_FIXO(uvria_TPlayerSearchInfo, 0x34);
enum { UVRIA_BUSCA_NOS_CLUBES, UVRIA_BUSCA_SEM_CLUBE, UVRIA_BUSCA_EMPRESTIMOS };
enum { UVRIA_ORDEM_NOME = 1, UVRIA_ORDEM_TIME, UVRIA_ORDEM_POSICAO, UVRIA_ORDEM_NOTA, UVRIA_ORDEM_VALOR };     /* ESortType */
typedef struct {
    int32_t tipo;
    uint32_t setores;                   /* 4: um bit por setor; 0 = todos */
    int32_t posicao;                    /* 8 */
    int32_t nota_minima, nota_maxima;   /* 0xc */
    int32_t valor_minimo, valor_maximo; /* 0x14 */
    int32_t interesse;                  /* 0x1c: 0 = só quem não caberia, 1 = só quem viria, 2 = todos (nomes prováveis) */
    int32_t time;                       /* 0x20: menor que zero = qualquer um */
    uvria_letra nome[18];               /* 0x24 */
    int32_t desconhecido_48;
} uvria_TSearchCriteria;
UVRIA_LAYOUT_FIXO(uvria_TSearchCriteria, nome, 0x24);
UVRIA_TAMANHO_FIXO(uvria_TSearchCriteria, 0x4c);
typedef struct { int32_t ordem, ordem_antes, sentido, sentido_antes; } uvria_TSortInfo;
enum { UVRIA_BUSCANDO = 1, UVRIA_BUSCA_TERMINADA = 2, UVRIA_MAXIMO_NA_BUSCA = 500 };
typedef struct {
    uvria_TPlayerSearchInfo *lista;
    int32_t estado, total;
    bool vazia;
    int32_t progresso;                  /* de 0 a 100 */
} uvria_TAsyncPlayerSearchInfo;
UVRIA_LAYOUT32(uvria_TAsyncPlayerSearchInfo, progresso, 0x10);

typedef struct { bool do_usuario; int32_t origem, destino, jogador, preco; uint8_t semana, ano, janela; } uvria_TTransferInfo;
UVRIA_TAMANHO_FIXO(uvria_TTransferInfo, 0x18);
typedef struct { int32_t total; uvria_TTransferInfo itens[32]; } uvria_TSeasonTransferSummaryInfo;
typedef struct { bool aberta; uint8_t qual, semana, desconhecido_3; } uvria_TSeasonTransferWindowInfo;
typedef struct { int32_t time, jogador, valor, desconhecido_c; } uvria_TTransferOfferInfo;
/* CanAddPlayer e AddPlayer. Nomes prováveis */
enum { UVRIA_CONTRATA_OK, UVRIA_CONTRATA_NAO_QUER, UVRIA_CONTRATA_JA_SAIU, UVRIA_CONTRATA_CHEIO, UVRIA_CONTRATA_JA_E_DELE, UVRIA_CONTRATA_SOBRA };
/* CanRemovePlayer */
enum { UVRIA_LIBERA_POUCOS, UVRIA_LIBERA_UNICO_GOLEIRO, UVRIA_LIBERA_SIM };
#endif
