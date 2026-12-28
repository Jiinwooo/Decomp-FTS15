/* XGM: cabeçalhos serializados têm largura fixa nas duas arquiteturas. */
#ifndef UVRIA_CXGS_XGM_LOADER_H
#define UVRIA_CXGS_XGM_LOADER_H
#include "uvria_CXGSFile.h"
typedef struct { unsigned versao; uvria_CXGSFile *arquivo; } uvria_CXGS_XGMLoader;
typedef struct { uint8_t dados[44]; uintptr_t trilhas[2]; uint32_t extensao; } uvria_XGM_Camera;
typedef struct { uint8_t dados[72]; uintptr_t trilhas[3]; uint32_t extensao; } uvria_XGM_Helper;
typedef struct { uint8_t dados[40]; uintptr_t trilhas[2]; uint32_t extensao; } uvria_XGM_Luz;
typedef struct { uint8_t referencia[8]; uint8_t dados[12]; } uvria_XGM_PVS;
typedef struct { uint8_t referencia[8]; uint8_t dados[84]; } uvria_XGM_Marcador;
typedef struct { uint8_t referencia[8]; uint8_t cabecalho[20 + UVRIA_PONTEIROS(2)]; uint8_t detalhes[60]; } uvria_XGM_Colisao;
typedef struct { uint32_t tipo; int bytes; } uvria_XGM_Hull;
UVRIA_TAMANHO32(uvria_XGM_Camera,56);
UVRIA_TAMANHO32(uvria_XGM_Helper,88);
UVRIA_TAMANHO32(uvria_XGM_Luz,52);
UVRIA_LAYOUT32(uvria_XGM_Colisao,detalhes,28);
UVRIA_LAYOUT32(uvria_CXGS_XGMLoader,arquivo,4);
/* CanLoadXGS instala 20 métodos diretos por versão. Cada descritor original
 * contém o endereço do método e um ajuste do receptor; todos os 160 ajustes
 * das oito versões valem zero, inclusive os herdados por cópia de tabela. */
typedef struct {
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,int modelo,void **saida); int32_t ajuste; } LoadModel;
    struct { uint32_t (*executar)(uvria_CXGS_XGMLoader *,uint16_t *material,const void *preparo); int32_t ajuste; } LoadMaterial;
    struct { int (*executar)(uvria_CXGS_XGMLoader *,void **cabecalho); int32_t ajuste; } LoadAnimHeader;
    struct { int (*executar)(uvria_CXGS_XGMLoader *,void *animacao,int bloco); int32_t ajuste; } LoadAnimBlock;
    struct { int (*executar)(uvria_CXGS_XGMLoader *,void **animacao,int total,void **ossos,int indice,int versao); int32_t ajuste; } LoadPhysiqueHeader;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,void *animacao,int bloco,int indice); int32_t ajuste; } LoadPhysiqueBlock;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Camera *camera); int32_t ajuste; } LoadCameraHeader;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Camera *camera); int32_t ajuste; } LoadCameraBlock;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Helper *helper); int32_t ajuste; } LoadHelperHeader;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Helper *helper); int32_t ajuste; } LoadHelperBlock;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,void *pesos,int total); int32_t ajuste; } LoadBlendWeights;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,void **hierarquia); int32_t ajuste; } LoadHierarchy;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,void *curva); int32_t ajuste; } LoadSplineHeader;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uint16_t **indices,int quantidade); int32_t ajuste; } LoadStaticStripData;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Luz *luz); int32_t ajuste; } LoadLightHeader;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Luz *luz); int32_t ajuste; } LoadLightBlock;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Colisao *colisao); int32_t ajuste; } LoadCollisionBlock_Normal;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Colisao *colisao); int32_t ajuste; } LoadCollisionBlock_Hull;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_PVS *pvs); int32_t ajuste; } LoadPVSBlock;
    struct { bool (*executar)(uvria_CXGS_XGMLoader *,uvria_XGM_Marcador *marcador); int32_t ajuste; } LoadMarkupBlock;
} uvria_XGM_Leitores;
UVRIA_TAMANHO32(uvria_XGM_Leitores,160);
/* Antes da fixação, os slots de destino contêm índices little-endian de 32 bits. */
typedef struct { uint16_t tipo; uint8_t desconhecido_02[10]; float *vertices; uint16_t *faces; } uvria_XGM_ColisaoViva;
UVRIA_LAYOUT32(uvria_XGM_ColisaoViva,vertices,12);
UVRIA_LAYOUT32(uvria_XGM_ColisaoViva,faces,16);
#endif

