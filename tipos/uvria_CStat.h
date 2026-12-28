#ifndef UVRIA_CSTAT_H
#define UVRIA_CSTAT_H
#include "uvria_fts15_tipos.h"
/* O conteúdo assume formatos distintos conforme o tipo; o construtor padrão zera as palavras de armazenamento. */
typedef struct { uint32_t armazenamento[0x7c04 / sizeof(uint32_t)]; uint8_t desconhecido_7c04[8]; int tipo; } uvria_CStat;
UVRIA_LAYOUT32(uvria_CStat, tipo, 0x7c0c);
#endif
