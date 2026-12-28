#ifndef UVRIA_CBALL_H
#define UVRIA_CBALL_H
#include "uvria_pontos.h"
typedef struct {
    uvria_TPoint3D posicao, velocidade;
    int derivados_iniciais[3], rapidez_plana, rapidez;
    uint8_t desconhecido_2c[0xc];
    uvria_TPoint3D aceleracao;
    uvria_TPoint ponto_atual, ponto_anterior;
    uint8_t desconhecido_54[0x74];
    int espera_som_rede;
} uvria_CBall;
UVRIA_LAYOUT32(uvria_CBall, velocidade, 0xc);
UVRIA_LAYOUT32(uvria_CBall, rapidez_plana, 0x24);
UVRIA_LAYOUT32(uvria_CBall, ponto_atual, 0x44);
UVRIA_LAYOUT32(uvria_CBall, ponto_anterior, 0x4c);
UVRIA_LAYOUT32(uvria_CBall, espera_som_rede, 0xc8);
#endif
