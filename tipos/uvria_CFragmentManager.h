/* Biblioteca de fragmentos do shader; a chave identifica a combinação no cache gráfico. */
#ifndef UVRIA_CFRAGMENTMANAGER_H
#define UVRIA_CFRAGMENTMANAGER_H
#include "uvria_fts15_tipos.h"
/* Parâmetro que o trecho pede ao shader: nome, tipo e apelido no HLSL. */
typedef struct { const char *nome, *tipo, *semantica; int32_t quantos; } uvria_ParametroShader;
typedef struct { char nome[32],entradas[32],saidas[32]; uint32_t chave; const char *fonte[4]; const uvria_ParametroShader *parametros; } uvria_FragmentoShader;
typedef struct { uvria_FragmentoShader fragmentos[128]; int total; uint32_t chave; bool alterado; } uvria_GestorFragmentos;
UVRIA_TAMANHO32(uvria_FragmentoShader,0x78);
UVRIA_LAYOUT32(uvria_GestorFragmentos,total,0x3c00);
#endif
