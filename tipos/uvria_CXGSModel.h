/* Campos do modelo acessados pelas funções pequenas. */
#ifndef UVRIA_CXGSMODEL_H
#define UVRIA_CXGSMODEL_H
#include "uvria_fts15_tipos.h"
#include "uvria_pontos.h"
typedef struct { void *dados; uint16_t total; uint8_t desconhecido_06[2]; } uvria_GrupoOssos;
typedef struct uvria_CXGSModel uvria_CXGSModel;
typedef struct { uvria_CXGSModel *(*destroi)(uvria_CXGSModel *); void (*apaga)(uvria_CXGSModel *); } uvria_ModeloVT;
struct uvria_CXGSModel {
 const uvria_ModeloVT *vt; uint8_t desconhecido_04[20 + UVRIA_PONTEIROS(1)]; uint8_t estado; uint8_t desconhecido_19[7];
 int shader; uint8_t desconhecido_24[8]; uint32_t material_padrao;
 uint8_t desconhecido_30[12 + UVRIA_PONTEIROS(1)]; uvria_CXGSMatrix32 **matriz_externa; uint8_t desconhecido_40[12];
 float escala_animacao; uint8_t desconhecido_50[4]; int quadros; float quadro; uvria_GrupoOssos *grupos;
};
#include "uvria_CXGSMaterialManager.h"
UVRIA_LAYOUT32(uvria_CXGSModel,material_padrao,0x2c);
UVRIA_LAYOUT32(uvria_CXGSModel,grupos,0x5c);
UVRIA_LAYOUT32(uvria_PreparacaoMaterial,material,0x14);
UVRIA_TAMANHO32(uvria_PreparacaoMaterial,0x38);
#endif



