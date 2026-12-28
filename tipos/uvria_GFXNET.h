/* Estruturas do gol, da rede física e do replay comprimido. */
#ifndef UVRIA_GFXNET_H
#define UVRIA_GFXNET_H
#include "uvria_CXGSPhys.h"
#include "uvria_CXGSTextureManager.h"
typedef struct { int16_t x,y,z; } uvria_DeslocRede;
typedef struct { uvria_CXGSVector32 posicao,velocidade; } uvria_ParticulaRede;
typedef struct { uvria_CXGSMatrix32 matriz; void *modelo; } uvria_SombraRede;
typedef struct { uvria_CXGSVector32 centro;float raio,raio2; } uvria_EsferaRede;
typedef struct {
    void *trave;uvria_CXGSVector32 *repouso;uvria_DeslocRede *atual,*proximo;
    float mistura;uint32_t reservado;void *modelo,*arvore;uvria_CXGSPhys *fisica[2];
} uvria_EstadoRede;
UVRIA_LAYOUT32(uvria_EstadoRede,atual,8);
UVRIA_LAYOUT32(uvria_EstadoRede,mistura,0x10);
UVRIA_LAYOUT32(uvria_EstadoRede,fisica,0x20);
UVRIA_TAMANHO_FIXO(uvria_DeslocRede,6);
UVRIA_TAMANHO32(uvria_SombraRede,0x44);
#endif
