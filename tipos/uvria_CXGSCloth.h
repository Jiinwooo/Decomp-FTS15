/* Buffers e ligações do tecido com o mundo de física. */
#ifndef UVRIA_CXGSCLOTH_H
#define UVRIA_CXGSCLOTH_H
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSTriangle.h"
typedef struct uvria_CXGSPhys_cloth uvria_CXGSPhys_cloth;
typedef struct uvria_Particula_cloth uvria_Particula_cloth;
typedef struct uvria_Mola_cloth uvria_Mola_cloth;
typedef struct {
    uvria_CXGSPhys_cloth *mundo;
    uint32_t desconhecido_04;
    uint16_t *indices;
    void *vertices;
    int32_t quantidade_indices;
    uvria_CXGSTexture *textura;
    int32_t shader;
    uint8_t desconhecido_1c[8];
    uvria_CXGSTriangle *triangulos;
    uvria_CXGSTriangle **lista_triangulos;
    uint8_t desconhecido_2c, usa_vento, desconhecido_2e[0x88-0x2e];
    uvria_Particula_cloth **particulas;
    int32_t quantidade_particulas;
    uvria_Mola_cloth **molas;
    int32_t quantidade_molas;
} uvria_CXGSCloth;
UVRIA_LAYOUT32(uvria_CXGSCloth, triangulos, 0x24);
UVRIA_LAYOUT32(uvria_CXGSCloth, usa_vento, 0x2d);
UVRIA_LAYOUT32(uvria_CXGSCloth, particulas, 0x88);
UVRIA_LAYOUT32(uvria_CXGSCloth, quantidade_molas, 0x94);
#endif
