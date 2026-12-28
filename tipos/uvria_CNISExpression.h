/* Tipos de CNISExpression (FTS15): conta escrita no roteiro de uma cena, guardada em árvore. */
#ifndef UVRIA_CNISEXPRESSION_H
#define UVRIA_CNISEXPRESSION_H
#include "uvria_pontos.h"

typedef struct uvria_CNISScene uvria_CNISScene;
typedef struct uvria_CNISExpression uvria_CNISExpression;
typedef struct {                        /* tabela virtual */
    void (*destroi)(uvria_CNISExpression *);
    void (*destroi_e_apaga)(uvria_CNISExpression *);
    bool (*Add)(uvria_CNISExpression *, const char *);
    float (*GetFloat)(const uvria_CNISExpression *, const uvria_CNISScene *);
    uvria_CXGSVector32 (*GetVector)(const uvria_CNISExpression *, const uvria_CNISScene *);
} uvria_CNISExpression_vt;

struct uvria_CNISExpression {
    const uvria_CNISExpression_vt *vt;
    int32_t tipo;                       /* 0 = vetor */
    int32_t desconhecido_8;
    int32_t operador;                   /* 0x0c: 4 = nenhum */
    int8_t desconhecido_10;
    uint8_t total;                      /* 0x11 */
    uvria_CNISExpression *partes[2];    /* 0x14 */
};
UVRIA_LAYOUT32(uvria_CNISExpression, partes, 0x14);
UVRIA_TAMANHO32(uvria_CNISExpression, 0x1c);
#endif
