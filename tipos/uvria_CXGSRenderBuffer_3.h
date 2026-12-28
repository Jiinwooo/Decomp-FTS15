/* Área de desenho e a textura dela por inteiro. */
#ifndef UVRIA_CXGSRENDERBUFFER_3_H
#define UVRIA_CXGSRENDERBUFFER_3_H
#include "uvria_fts15_tipos.h"
typedef struct {
    uint16_t largura, largura_original, altura, altura_original;
    float largura_real, altura_real;
    int32_t niveis, formato, formato_paleta, bytes_paleta;              /* 0x10 */
    uint8_t estado;
    void *dados, *paleta;                                               /* 0x24 */
    uint32_t id, desconhecido_30, desconhecido_34, marcas;
    int32_t minimo, maximo;
} uvria_TexturaBuffer_3;
UVRIA_LAYOUT32(uvria_TexturaBuffer_3, dados, 0x24);
UVRIA_TAMANHO32(uvria_TexturaBuffer_3, 0x44);
typedef struct {
    int32_t largura, altura, formato;
    uint32_t id_textura, id_buffer;                                     /* 0xc */
    bool so_buffer;
    uvria_TexturaBuffer_3 *textura;                                     /* 0x18 */
} uvria_BufferRender_3;
UVRIA_LAYOUT32(uvria_BufferRender_3, textura, 0x18);
#endif
