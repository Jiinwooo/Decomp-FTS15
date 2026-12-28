/* Base gráfica da placa, parte comum também usada durante o carregamento. */
#ifndef UVRIA_CGFXSUBBOARD_H
#define UVRIA_CGFXSUBBOARD_H
#include "uvria_pontos.h"
#include "uvria_CGfxCharacter.h"
#include "uvria_CTeam.h"
typedef struct uvria_GfxPropPlacar uvria_GfxPropPlacar;
typedef struct {
    void (*destroi)(uvria_GfxPropPlacar *);
    void (*apaga)(uvria_GfxPropPlacar *);
    void (*render)(uvria_GfxPropPlacar *,bool);
} uvria_GfxPropPlacarVT;
struct uvria_GfxPropPlacar {
    const uvria_GfxPropPlacarVT *vt; uvria_CXGSModel *modelo; uvria_CGfxCharacter *jogador; uvria_CXGSMatrix32 matriz;
};
typedef struct { uvria_GfxPropPlacar base; } uvria_CGfxSubBoard;
typedef struct { uint8_t desconhecido_00[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam times[2]; } uvria_JogoPlacar;
typedef struct { void *jogadores[33]; } uvria_JogadoresPlacar;
UVRIA_LAYOUT32(uvria_GfxPropPlacar,matriz,12);
UVRIA_LAYOUT32(uvria_JogoPlacar,times,0x2840);
#endif

