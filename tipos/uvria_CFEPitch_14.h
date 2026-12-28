/* Campo tático com todos os campos que o desenho usa. */
#ifndef UVRIA_CFEPITCH_14_H
#define UVRIA_CFEPITCH_14_H
#include "uvria_CFEComponent.h"
#include "uvria_CTeam.h"

typedef struct {
    uvria_CFEComponent peca;
    uvria_CTeam *time;                  /* 0xa4 */
    uint8_t desconhecido_a8[4 + UVRIA_PONTEIROS(1)];
    bool mostrar_nome;                  /* 0xac */
    bool mostrar_nota;
    bool substituicoes;                 /* 0xae: mostra quem sai e quem entra */
    bool mostrar_extra;
    bool deitado;                       /* 0xb0 */
    bool mostrar_estatisticas;
    int32_t lado;                       /* 0xb4 */
    int32_t estatistica;
    int32_t estatistica_secundaria;     /* 0xbc: 23 = nenhuma */
    bool mostrar_destaques;             /* 0xc0 */
    bool destaques[11];
    bool esconde_expulsos;              /* 0xcc */
    bool compacto;                      /* 0xcd */
} uvria_CFEPitch_14;
UVRIA_LAYOUT32(uvria_CFEPitch_14, time, 0xa4);
UVRIA_LAYOUT32(uvria_CFEPitch_14, mostrar_nome, 0xac);
UVRIA_LAYOUT32(uvria_CFEPitch_14, lado, 0xb4);
UVRIA_LAYOUT32(uvria_CFEPitch_14, mostrar_destaques, 0xc0);
UVRIA_LAYOUT32(uvria_CFEPitch_14, compacto, 0xcd);
UVRIA_TAMANHO32(uvria_CFEPitch_14, 0xd0);
#endif
