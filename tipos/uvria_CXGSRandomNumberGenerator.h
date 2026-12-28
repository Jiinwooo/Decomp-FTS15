/* Estado de 624 palavras do gerador usado na simulação do jogo. */
#ifndef UVRIA_CXGSRANDOMNUMBERGENERATOR_H
#define UVRIA_CXGSRANDOMNUMBERGENERATOR_H
#include "uvria_fts15_tipos.h"
typedef struct { uint32_t estado[624]; uint32_t *cursor; } uvria_SorteioJogo;
UVRIA_LAYOUT32(uvria_SorteioJogo,cursor,0x9c0);
#endif
