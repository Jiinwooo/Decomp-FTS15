/* Registro de som de uma cena do FTS15. */
#ifndef UVRIA_CNISSOUND_H
#define UVRIA_CNISSOUND_H
#include "uvria_fts15_tipos.h"

typedef struct {
    int32_t tipo;
    int32_t quadro;
    int32_t comentario;
    int32_t indice;
    uint8_t disparado;
} uvria_CNISSound;
UVRIA_LAYOUT32(uvria_CNISSound, tipo, 0);
UVRIA_LAYOUT32(uvria_CNISSound, quadro, 4);
UVRIA_LAYOUT32(uvria_CNISSound, comentario, 8);
UVRIA_LAYOUT32(uvria_CNISSound, indice, 12);
UVRIA_LAYOUT32(uvria_CNISSound, disparado, 16);
#endif
