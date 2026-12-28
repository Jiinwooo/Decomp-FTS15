#ifndef UVRIA_CANIMMANAGER_H
#define UVRIA_CANIMMANAGER_H
#include "uvria_CPlayer.h"
typedef struct { int16_t tipo, total; uint8_t desconhecido_4[4]; int16_t *animacoes; uint8_t desconhecido_c[4]; } uvria_EstadoAnim;
UVRIA_LAYOUT32(uvria_EstadoAnim, animacoes, 8);
UVRIA_TAMANHO32(uvria_EstadoAnim, 16);
#endif
