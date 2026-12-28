/* Textura com a paleta à vista (a versão compartilhada só mostra o começo). */
#ifndef UVRIA_CXGSTEXTURE_3_H
#define UVRIA_CXGSTEXTURE_3_H
#include "uvria_fts15_tipos.h"
typedef struct {
    uint16_t largura, largura_original, altura, altura_original; uint8_t desconhecido_08[12];
    int32_t formato, formato_paleta, bytes_paleta; uint8_t estado;      /* 0x14 */
    void *dados, *paleta; uint8_t desconhecido_2c[12];                  /* 0x24 */
    uint32_t marcas; int32_t minimo, maximo;
} uvria_Textura_3;
UVRIA_LAYOUT32(uvria_Textura_3, dados, 0x24);
UVRIA_LAYOUT32(uvria_Textura_3, marcas, 0x38);
UVRIA_TAMANHO32(uvria_Textura_3, 0x44);

static inline int32_t uvria_bits_por_ponto_3(int32_t formato)
{
    switch (formato) {
    case 0: case 1: case 2: case 6: case 13: case 22: return 16;
    case 4: case 8: case 16: case 17: case 23: case 24: case 0xfc: return 4;
    case 5: case 9: case 10: case 12: case 25: case 26: case 0xfd: return 8;
    case 11: return 24;
    case 14: case 15: return 2;
    default: return 32;
    }
}
#endif
