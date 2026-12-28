#ifndef UVRIA_GFXAID_H
#define UVRIA_GFXAID_H
#include "uvria_CXGSVertexList.h"
typedef struct { uint8_t desconhecido_00[28]; uint16_t total_texturas; char caminho[256],shader[74]; } uvria_MaterialIndicador;
typedef struct { int formato, filtro; uintptr_t opcoes; int descartar; uint8_t ativada,reservar,opcao8,opcao4,marcas,opcao2; int minimo,maximo; } uvria_OpcaoTexIndicador;
typedef struct { int primitiva,formato,cor,normal,modo_uv,opcoes,modo_buffer;uintptr_t mistura;float escala;int capacidade;uintptr_t tipos;
    const uvria_MaterialIndicador *material;uintptr_t parametros[6];uvria_OpcaoTexIndicador tex;int id_material,total_auxiliares;
} uvria_ConfigListaIndicador;
typedef struct { float x,y,z,u,v; } uvria_VerticeIndicador;
UVRIA_TAMANHO_FIXO(uvria_MaterialIndicador,0x168);
UVRIA_LAYOUT32(uvria_ConfigListaIndicador,material,0x2c);
UVRIA_LAYOUT32(uvria_ConfigListaIndicador,tex,0x48);
UVRIA_LAYOUT32(uvria_ConfigListaIndicador,id_material,0x68);
UVRIA_TAMANHO32(uvria_CXGSVertexList,0x64);
#endif
