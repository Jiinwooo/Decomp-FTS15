/* Gestor de lotes: criação das três listas de vértices e entrada dos modelos nos lotes. */
#include "uvria_GFXAID.h"
typedef struct { uint16_t desconhecido_00, material; int32_t total; void *desenhos; } uvria_GrupoMalhaLote_3;
typedef struct { uint8_t desconhecido_00[0x3c + UVRIA_PONTEIROS(1)]; uvria_GrupoMalhaLote_3 *grupos; } uvria_MalhaHWLote_3;
typedef struct { uint8_t desconhecido_00[12]; uint16_t total_vertices, total_faces, total_partes, desconhecido_12; } uvria_MalhaLote_3;
typedef struct {
    uint8_t desconhecido_00[12 + UVRIA_PONTEIROS(1)];
    uvria_MalhaHWLote_3 **hw;
    uint8_t desconhecido_10[0x2c + UVRIA_PONTEIROS(1)];
    void *matrizes;
    uint8_t desconhecido_40[0x2c + UVRIA_PONTEIROS(3)];
    void *pesos;
    uint8_t desconhecido_70[16 + UVRIA_PONTEIROS(4)];
    uint16_t total, desconhecido_82[3];
    uvria_MalhaLote_3 **malhas;
} uvria_ModeloLote_3;
typedef struct {
    char nome[64];
    int32_t id;
    bool tem_uv;
    uint8_t desconhecido_45[0x17];
    uintptr_t texturas[5];
    uint8_t desconhecido_70[0x58 + UVRIA_PONTEIROS(8)];
    int32_t total_parametros;
    uintptr_t parametros[64];
} uvria_LoteMalha_3;
typedef struct { uvria_LoteMalha_3 *lote; } uvria_PonteiroLote_3;
typedef struct { char nome[64 + UVRIA_PONTEIROS(1)]; int32_t id; } uvria_MaterialLote_3;
typedef struct uvria_GestorLote_3 {
    bool tangentes;
    uint8_t desconhecido_01[3];
    uint32_t passo;
    uvria_PonteiroLote_3 *lotes;
    int32_t total, capacidade;
    uvria_CXGSMatrix32 matriz;
    int32_t max_vertices, total_vertices, total_indices, vertices_anteriores, indices_anteriores, pico_vertices, pico_indices, atual;
    bool ativo;
    uint8_t desconhecido_75[3];
    uvria_CXGSVertexList *listas[3];
    uint8_t *destinos[3];
    void *matriz_skin, *adiciona_peso, *skin_tan, *copia_tan, *skin, *copia;
} uvria_GestorLote_3;
UVRIA_LAYOUT32(uvria_MalhaHWLote_3, grupos, 0x3c);
UVRIA_LAYOUT32(uvria_MalhaLote_3, total_partes, 0x10);
UVRIA_LAYOUT32(uvria_ModeloLote_3, matrizes, 0x3c);
UVRIA_LAYOUT32(uvria_ModeloLote_3, pesos, 0x6c);
UVRIA_LAYOUT32(uvria_ModeloLote_3, total, 0x80);
UVRIA_LAYOUT32(uvria_ModeloLote_3, malhas, 0x88);
UVRIA_LAYOUT32(uvria_LoteMalha_3, texturas, 0x5c);
UVRIA_LAYOUT32(uvria_LoteMalha_3, parametros, 0xcc);
UVRIA_LAYOUT32(uvria_GestorLote_3, max_vertices, 0x54);
UVRIA_LAYOUT32(uvria_GestorLote_3, destinos, 0x84);
UVRIA_LAYOUT32(uvria_GestorLote_3, copia, 0xa4);
UVRIA_LAYOUT32(uvria_CXGSVertexList, dados, 0x5c);

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *este);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_ZN14CXGSVertexList12SetBlendModeE25EXGSVertexList_BlendModes) extern void uvria_CXGSVertexList_SetBlendMode(uvria_CXGSVertexList *este, int32_t modo);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *este);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_CXGSVertexList *este);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEi) extern void uvria_CXGSVertexList_Unlock(uvria_CXGSVertexList *este, int32_t total);
UVRIA_JOGO(_Z27AndroidApp_GetNEONAvailablev) extern bool uvria_AndroidApp_GetNEONAvailable(void);
UVRIA_JOGO(_ZN10CXGSDevice15GetCPUCoreCountEv) extern int32_t uvria_CXGSDevice_GetCPUCoreCount(void);
UVRIA_JOGO(func_0037a044) extern void uvria_matriz_skin_comum(const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(func_00379b50) extern void uvria_CXGSBatchModelManager_grava_matriz(const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_Z39VectorMatrixMultiply_4x3ScaleAccumulateP12CXGSVector32RKS_PKfRK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3ScaleAccumulate(void);
UVRIA_JOGO(_Z43VectorMatrixMultiply_4x3ScaleAccumulateNeonP12CXGSVector32RKS_PKfRK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3ScaleAccumulateNeon(void);
UVRIA_JOGO(_Z28ProcessRigidVertsPLBumpCountP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUVii) extern void uvria_ProcessRigidVertsPLBumpCount(void);
UVRIA_JOGO(_Z32ProcessRigidVertsPLBumpCountNeonP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUVii) extern void uvria_ProcessRigidVertsPLBumpCountNeon(void);
UVRIA_JOGO(_Z22ProcessRigidVertPLBumpP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUV) extern void uvria_ProcessRigidVertPLBump(void);
UVRIA_JOGO(_Z26ProcessRigidVertPLBumpNeonP19TXGSBatchVertexBumpPK12CXGSVector32S3_S3_PK3TUV) extern void uvria_ProcessRigidVertPLBumpNeon(void);
UVRIA_JOGO(_Z24ProcessRigidVertsPLCountP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUVii) extern void uvria_ProcessRigidVertsPLCount(void);
UVRIA_JOGO(_Z28ProcessRigidVertsPLCountNeonP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUVii) extern void uvria_ProcessRigidVertsPLCountNeon(void);
UVRIA_JOGO(_Z18ProcessRigidVertPLP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUV) extern void uvria_ProcessRigidVertPL(void);
UVRIA_JOGO(_Z22ProcessRigidVertPLNeonP15TXGSBatchVertexPK12CXGSVector32S3_PK3TUV) extern void uvria_ProcessRigidVertPLNeon(void);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(uvria_GestorLote_3 *este, int32_t grupo, bool final);
UVRIA_JOGO(_ZN21CXGSBatchModelManager14SkinVertsBlendEP9CXGSModeliPvP12CXGSMatrix32P3TUV) extern void uvria_CXGSBatchModelManager_SkinVertsBlend(uvria_GestorLote_3 *este, uvria_ModeloLote_3 *modelo, int32_t indice, uint8_t *saida, uvria_CXGSMatrix32 *matriz, uvria_CXGSVector32x2 *uv);
UVRIA_JOGO(_ZN21CXGSBatchModelManager9SkinVertsEP9CXGSModeliPvP12CXGSMatrix32P3TUV) extern void uvria_CXGSBatchModelManager_SkinVerts(uvria_GestorLote_3 *este, uvria_ModeloLote_3 *modelo, int32_t indice, uint8_t *saida, uvria_CXGSMatrix32 *matriz, uvria_CXGSVector32x2 *uv);
UVRIA_JOGO(_ZN21CXGSBatchModelManager9CopyVertsEP9CXGSModeliPvP12CXGSMatrix32P3TUV) extern void uvria_CXGSBatchModelManager_CopyVerts(uvria_GestorLote_3 *este, uvria_ModeloLote_3 *modelo, int32_t indice, uint8_t *saida, uvria_CXGSMatrix32 *matriz, uvria_CXGSVector32x2 *uv);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern const uvria_MaterialLote_3 *uvria_CXGSMaterialManager_GetMaterial(void *este, uint16_t indice);
UVRIA_JOGO(_ZN17CXGSBatchModelBin8AddModelEP9CXGSModeliiP12CXGSMatrix32P3TUVi) extern bool uvria_CXGSBatchModelBin_AddModel(uvria_LoteMalha_3 *este, uvria_ModeloLote_3 *modelo, int32_t malha, int32_t parte, uvria_CXGSMatrix32 *matriz, uvria_CXGSVector32x2 *uv, int32_t base);
int32_t uvria_CXGSBatchModelManager_AddModelVerts(uvria_GestorLote_3 *este, uvria_ModeloLote_3 *modelo, int32_t malha, int32_t parte, uvria_CXGSMatrix32 *matriz, uvria_CXGSVector32x2 *uv);

/* _ZN21CXGSBatchModelManagerC2Eibi @0037a824
*/
uvria_GestorLote_3 *uvria_CXGSBatchModelManager_cria(uvria_GestorLote_3 *este, int32_t capacidade, bool tangentes, int32_t max_vertices)
{
    uint32_t bytes = (uint32_t)capacidade * (uint32_t)sizeof *este->lotes;
    este->lotes = uvria_novo_vetor((uint32_t)capacidade > UINT32_MAX / sizeof *este->lotes ? UINT32_MAX : bytes, 0, 0);
    memset(este->lotes, 0, bytes);
    este->total = 0;
    este->capacidade = capacidade;
    este->tangentes = tangentes;
    este->matriz = uvria_matriz_identidade;
    este->total_vertices = este->total_indices = este->vertices_anteriores = este->indices_anteriores = 0;
    este->pico_vertices = este->pico_indices = 0;
    este->ativo = true;
    este->max_vertices = max_vertices;

    uvria_ConfigListaIndicador config = {.primitiva = 4, .formato = 3, .normal = 3, .modo_uv = 2, .escala = 1.0f, .capacidade = max_vertices};
    uvria_CXGSTexLoadOptions_cria(&config.tex);
    config.id_material = -1;
    config.total_auxiliares = 0;
    if (este->tangentes) config.opcoes = 1;
    este->passo = este->tangentes ? 44 : 32;
    for (int i = 0; i < 3; i++) {
        este->listas[i] = uvria_CXGSVertexList_cria(uvria_novo(sizeof(uvria_CXGSVertexList), 0, 0), &config);
        uvria_CXGSVertexList_SetBlendMode(este->listas[i], 6);
        uvria_CXGSVertexList_Lock(este->listas[i]);
        este->destinos[i] = este->listas[i]->vt->ReserveVertex(este->listas[i], este->max_vertices);
        uvria_CXGSVertexList_Unlock_todos(este->listas[i]);
    }
    este->atual = 0;
    bool neon = uvria_AndroidApp_GetNEONAvailable();
    uvria_CXGSDevice_GetCPUCoreCount();
    este->matriz_skin = neon ? (void *)uvria_CXGSBatchModelManager_grava_matriz : (void *)uvria_matriz_skin_comum;
    este->adiciona_peso = neon ? (void *)uvria_VectorMatrixMultiply_4x3ScaleAccumulateNeon : (void *)uvria_VectorMatrixMultiply_4x3ScaleAccumulate;
    este->skin_tan = neon ? (void *)uvria_ProcessRigidVertsPLBumpCountNeon : (void *)uvria_ProcessRigidVertsPLBumpCount;
    este->copia_tan = neon ? (void *)uvria_ProcessRigidVertPLBumpNeon : (void *)uvria_ProcessRigidVertPLBump;
    este->skin = neon ? (void *)uvria_ProcessRigidVertsPLCountNeon : (void *)uvria_ProcessRigidVertsPLCount;
    este->copia = neon ? (void *)uvria_ProcessRigidVertPLNeon : (void *)uvria_ProcessRigidVertPL;
    return este;
}

/* A lista encheu: envia tudo, recomeça na próxima lista e devolve a cada lote as texturas que ele tinha. */
static inline void recomeca(uvria_GestorLote_3 *este)
{
    uintptr_t texturas[16][5];
    for (int i = 0; i < este->total; i++) memcpy(texturas[i], este->lotes[i].lote->texturas, sizeof texturas[i]);
    uvria_CXGSVertexList_Unlock(este->listas[este->atual], este->total_vertices);
    uvria_CXGSBatchModelManager_Flush(este, -1, true);
    uvria_CXGSVertexList_Lock(este->listas[este->atual]);
    este->destinos[este->atual] = este->listas[este->atual]->dados;
    for (int i = 0; i < este->total; i++)
        for (uint32_t j = 0; j < 5; j++)
            if (texturas[i][j]) {
                uvria_LoteMalha_3 *lote = este->lotes[i].lote;
                lote->parametros[lote->total_parametros++] = 0x80000000u | j;
                lote->parametros[lote->total_parametros++] = texturas[i][j];
            }
}

/* _ZN21CXGSBatchModelManager13AddModelVertsEP9CXGSModeliiP12CXGSMatrix32P3TUV @0037b290
*/
int32_t uvria_CXGSBatchModelManager_AddModelVerts(uvria_GestorLote_3 *este, uvria_ModeloLote_3 *modelo, int32_t malha, int32_t parte, uvria_CXGSMatrix32 *matriz, uvria_CXGSVector32x2 *uv)
{
    (void)parte;
    int32_t n = modelo->malhas[malha]->total_vertices;
    if (n > este->max_vertices - este->total_vertices) {
        if (!este->ativo) return -1;
        recomeca(este);
    }
    uint8_t *saida = este->destinos[este->atual] + este->passo * (uint32_t)este->total_vertices;
    if (matriz && modelo->matrizes) {
        if (modelo->pesos) uvria_CXGSBatchModelManager_SkinVertsBlend(este, modelo, malha, saida, matriz, uv);
        else uvria_CXGSBatchModelManager_SkinVerts(este, modelo, malha, saida, matriz, uv);
    } else {
        uvria_CXGSBatchModelManager_CopyVerts(este, modelo, malha, saida, matriz, uv);
    }
    int32_t base = este->total_vertices;
    este->total_vertices = base + n;
    return base;
}

/* As coordenadas próprias só valem para o lote que as aceita; depois da malha, pulam os vértices dela. */
static inline uvria_CXGSVector32x2 *proximas_uv(const uvria_LoteMalha_3 *lote, const uvria_ModeloLote_3 *modelo, int malha, uvria_CXGSVector32x2 *uv)
{
    return uv && lote->tem_uv ? uv + modelo->malhas[malha]->total_vertices : uv;
}

/* _ZN21CXGSBatchModelManager8AddModelEP9CXGSModelP12CXGSMatrix32P3TUV @0037ba0c
 * : defeito da original: as coordenadas avançam a cada parte do material, não a cada malha.
 * : 0x37bba8 é morto: a lista de lotes nunca está vazia dentro do laço que a percorre.
*/
void uvria_CXGSBatchModelManager_AddModel(uvria_GestorLote_3 *este, uvria_ModeloLote_3 *modelo, uvria_CXGSMatrix32 *matriz, uvria_CXGSVector32x2 *uv_modelo)
{
    for (int i = 0; i < este->total; i++) {
        if (!modelo->total) continue;
        uvria_CXGSVector32x2 *uv = uv_modelo;
        int32_t id = este->lotes[i].lote->id;
        for (int j = 0; j < modelo->total; j++) {
            for (int k = 0; k < modelo->malhas[j]->total_partes; k++) {
                uint16_t indice = modelo->hw[j]->grupos[k].material;
                if (indice == 0xffff) continue;
                int32_t material = uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL, indice)->id;
                if (material != id) {
                    for (int n = 0; n < este->total; n++)
                        if (este->lotes[n].lote->id == material) {
                            uv = proximas_uv(este->lotes[n].lote, modelo, j, uv);
                            break;
                        }
                    continue;
                }
                int32_t base = uvria_CXGSBatchModelManager_AddModelVerts(este, modelo, j, k, matriz, este->lotes[i].lote->tem_uv ? uv : NULL);
                if (base == -1) continue;
                uvria_CXGSVector32x2 *uv_lote = este->lotes[i].lote->tem_uv ? uv : NULL;
                uv = proximas_uv(este->lotes[i].lote, modelo, j, uv);
                if (uvria_CXGSBatchModelBin_AddModel(este->lotes[i].lote, modelo, j, k, matriz, uv_lote, base) || !este->ativo) continue;

                recomeca(este);
                if (uv && este->lotes[i].lote->tem_uv) uv -= modelo->malhas[j]->total_vertices;
                uv_lote = este->lotes[i].lote->tem_uv ? uv : NULL;
                base = uvria_CXGSBatchModelManager_AddModelVerts(este, modelo, j, k, matriz, uv_lote);
                if (base == -1) continue;
                uv = proximas_uv(este->lotes[i].lote, modelo, j, uv);
                uvria_CXGSBatchModelBin_AddModel(este->lotes[i].lote, modelo, j, k, matriz, uv_lote, base);
            }
        }
    }
}
