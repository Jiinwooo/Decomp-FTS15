/* Listas de objetos de física, tecido, molas e materiais. */
#ifndef UVRIA_CXGSPHYS_H
#define UVRIA_CXGSPHYS_H
#include "uvria_pontos.h"
typedef struct { float coeficiente,atrito; uint32_t marca; } uvria_MatFisico;
typedef struct uvria_CXGSPhys uvria_CXGSPhys;
typedef struct { void *mundo; float passo; void *indices,*malha; uint8_t desconhecido_10[4];
    void *textura; uint8_t desconhecido_18[12]; void *vertices,*faces; uint8_t desconhecido_2c[92];
    void *particulas; uint8_t desconhecido_8c[4]; void *molas; uint8_t desconhecido_94[12 + UVRIA_PONTEIROS(2)]; } uvria_Tecido;
typedef struct { void *ponta_a,*ponta_b; float comprimento,rigidez,amortecimento,rigidez_passo,amortecimento_passo,passo; uint8_t ativa,reservado[3]; } uvria_Mola;
struct uvria_CXGSPhys {
    uint8_t desconhecido_00[16 + UVRIA_PONTEIROS(1)]; float passo; uint8_t desconhecido_14[20]; uvria_MatFisico *materiais; int n_mat;
    void **corpos,**corpos_render; int n_corpos,n_corpos_render; uint8_t desconhecido_40[4];
    void **particulas; uint8_t desconhecido_48[4 + UVRIA_PONTEIROS(1)]; int n_particulas; uint8_t desconhecido_50[16 + UVRIA_PONTEIROS(1)];
    uvria_Mola **molas,**molas_ativas; int n_molas,n_molas_ativas,max_molas;
    uvria_Tecido **tecidos,**tecidos_render; int n_tecidos,n_tecidos_render,max_tecidos;
};
UVRIA_TAMANHO32(uvria_Tecido,160);
UVRIA_TAMANHO32(uvria_Mola,36);
UVRIA_LAYOUT32(uvria_CXGSPhys,max_tecidos,0x84);
#endif
