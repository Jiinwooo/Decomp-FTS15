/* Programas de shader dos materiais: os textos ficam na biblioteca de materiais e só o endereço vem para cá. */
#ifndef UVRIA_SHADERUSUARIO_H
#define UVRIA_SHADERUSUARIO_H
#include "uvria_fts15_tipos.h"
typedef struct { const void *vertice, *pixel; const char *texto_vertice, *texto_pixel; } uvria_BinarioShader;
UVRIA_LAYOUT32(uvria_BinarioShader, texto_vertice, 8);
typedef struct {
    int32_t referencias;
    const char *texto_vertice, *texto_pixel;
    const void *descritor;
    uint32_t registros_vs[2], registros_ps[3];
} uvria_ShaderUsuario;
UVRIA_LAYOUT32(uvria_ShaderUsuario, registros_vs, 0x10);
UVRIA_TAMANHO32(uvria_ShaderUsuario, 0x24);
#endif
