/* Gerência dos materiais do renderizador e lista de posições livres. */
#ifndef UVRIA_CXGSMATERIALMANAGER_H
#define UVRIA_CXGSMATERIALMANAGER_H
#include "uvria_CXGSTexture.h"
typedef struct uvria_MaterialGfx uvria_MaterialGfx;
struct uvria_MaterialGfx { uvria_MaterialGfx *proximo; uint8_t desconhecido_04[60]; uint32_t ativo; uint8_t desconhecido_44[372 + UVRIA_PONTEIROS(3)]; };
typedef unsigned (*uvria_MatPreparar)(uint16_t,uvria_MaterialGfx *,void *);
typedef void (*uvria_MatNotificar)(uint16_t,uvria_MaterialGfx *,void *);
typedef uint16_t (*uvria_MatTrocar)(uint16_t,uvria_MaterialGfx *,void *);
typedef struct { uvria_MatNotificar antes; void *ctx_antes; uvria_MatNotificar depois; void *ctx_depois;
    uintptr_t desconhecido_10; uint32_t *material; uvria_OpcoesTextura opcoes; } uvria_PreparacaoMaterial;
typedef struct { void *memoria; uvria_MaterialGfx *livre; uint8_t desconhecido_08[8]; int ocupados; bool proprio; } uvria_PoolMat;
typedef struct { uint16_t capacidade, usados; uvria_PoolMat *pool; uvria_MaterialGfx *materiais;
    uvria_MatPreparar preparar; void *ctx_preparar; uvria_MatNotificar restaurar; void *ctx_restaurar;
    uvria_MatTrocar trocar; void *ctx_trocar; uint8_t mutex[36 + UVRIA_PONTEIROS(9)]; int atual; } uvria_CXGSMaterialManager;
UVRIA_LAYOUT32(uvria_CXGSMaterialManager,atual,0x48);
UVRIA_LAYOUT32(uvria_PreparacaoMaterial,material,0x14);
UVRIA_TAMANHO32(uvria_PreparacaoMaterial,0x38);
UVRIA_TAMANHO32(uvria_MaterialGfx,0x1b8);
#endif
