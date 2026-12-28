#ifndef UVRIA_XGSINPUT_H
#define UVRIA_XGSINPUT_H
#include "uvria_fts15_tipos.h"
typedef struct { int tipo; float x,y; int contatos,reservado_10,reservado_14,acao,reservado_1c; } uvria_EventoToque;
typedef struct { uint16_t origem,destino; } uvria_ParTeclas;
typedef struct { uint32_t quantidade; uvria_ParTeclas *pares; uint8_t anterior[343]; } uvria_EstadoTeclas;
UVRIA_TAMANHO_FIXO(uvria_EventoToque,32);
UVRIA_LAYOUT32(uvria_EstadoTeclas,anterior,8);
typedef void (*uvria_AoToque)(uvria_EventoToque *);
typedef void (*uvria_AoControle)(uint8_t *,uint8_t *,uint8_t *,float *);
#endif
