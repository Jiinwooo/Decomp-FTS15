/* TFormationInfo (FTS15): a formação do time na partida, como a IA a usa. */
#ifndef UVRIA_TFORMATIONINFO_H
#define UVRIA_TFORMATIONINFO_H
#include "uvria_fts15_tipos.h"
#include "uvria_pontos.h"

typedef struct { uvria_TPoint ponto; int32_t desconhecido_8[4]; uint8_t desconhecido_18; } uvria_LugarFormacao;
typedef struct { uvria_TPoint ponto; int32_t desconhecido_8, desconhecido_c; } uvria_LinhaFormacao;
typedef struct { uvria_TPoint ponto; int32_t desconhecido_8; } uvria_ZonaFormacao;
typedef struct {
    uvria_TPoint centro;                    /* nome provável */
    int32_t desconhecido_8[9];
    uvria_LugarFormacao lugares[11];        /* 0x2c, um por jogador */
    uint8_t desconhecido_160[0x2b];
    uvria_LinhaFormacao linhas[10];         /* 0x18c, nome provável */
    int32_t desconhecido_22c[12];
    uint8_t desconhecido_25c[3];
    uvria_ZonaFormacao zonas[3];            /* 0x260, nome provável */
    uvria_TPoint desconhecido_284;
    int32_t desconhecido_28c;
    uint8_t desconhecido_290[0x50];
} uvria_TFormationInfo;
UVRIA_LAYOUT_FIXO(uvria_TFormationInfo, lugares, 0x2c);
UVRIA_LAYOUT_FIXO(uvria_TFormationInfo, linhas, 0x18c);
UVRIA_LAYOUT_FIXO(uvria_TFormationInfo, zonas, 0x260);
UVRIA_LAYOUT_FIXO(uvria_TFormationInfo, desconhecido_290, 0x290);
UVRIA_TAMANHO_FIXO(uvria_TFormationInfo, 0x2e0);
#endif
