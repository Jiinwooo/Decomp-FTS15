/* Texto progressivo da interface, com atraso entre letras. */
#ifndef UVRIA_CFETYPEWRITER_H
#define UVRIA_CFETYPEWRITER_H
#include "uvria_CFEComponent.h"
typedef struct {
    uvria_CFEComponent peca;uvria_letra texto[64];uint16_t atraso,reservado_126;
    int32_t x,y,largura;float escala;uint16_t letras,espera;bool ativo,terminou;
} uvria_CFETypeWriter;
UVRIA_LAYOUT32(uvria_CFETypeWriter,texto,0xa4);
UVRIA_LAYOUT32(uvria_CFETypeWriter,atraso,0x124);
UVRIA_LAYOUT32(uvria_CFETypeWriter,letras,0x138);
UVRIA_LAYOUT32(uvria_CFETypeWriter,ativo,0x13c);
#endif
