/* Preparação da partida, carregamento e sincronização dos dois lados. */
#ifndef UVRIA_CFESPREGAME_H
#define UVRIA_CFESPREGAME_H
#include "uvria_CFEScreen.h"

typedef struct {
    uvria_CFEScreen tela;
    uvria_CFEComponent *componentes[3];
    bool encerrar_carga;
    void *dados;
} uvria_CFESPreGame;
UVRIA_LAYOUT32(uvria_CFESPreGame, componentes, 0x2c);
UVRIA_LAYOUT32(uvria_CFESPreGame, encerrar_carga, 0x38);
UVRIA_LAYOUT32(uvria_CFESPreGame, dados, 0x3c);
#endif
