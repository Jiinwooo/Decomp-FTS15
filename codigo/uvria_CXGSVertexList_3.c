/* Lista de vértices: manda desenhar o que foi escrito, um material de cada vez. */
#include "uvria_pontos.h"
typedef struct { uint8_t *inicio; int32_t material; } uvria_TrocaMaterial_3;
typedef struct {
    const void *vt;
    int32_t shader_vertice, shader_pixel, primitiva;
    uint32_t formato;
    void *textura;
    int32_t mistura, opcao;
    uint8_t ativo, desconhecido_21[3];
    int32_t modo_buffer;                                                /* 0x24: 4 = os vértices estão na placa */
    bool dono_dados, dono_material; uint8_t desconhecido_2a[2];
    int32_t material, total_trocas;
    uvria_TrocaMaterial_3 *lista_trocas;                                /* 0x34 */
    int32_t trocas;
    uint32_t buffer;
    bool travado; uint8_t desconhecido_41[3];
    int32_t bytes_usados;
    uint8_t deslocamentos[5], tipos[5], atributos, escritos;            /* 0x48 */
    int32_t capacidade, passo;
    uint8_t *dados, *cursor;
} uvria_ListaVertices_3;
UVRIA_LAYOUT32(uvria_ListaVertices_3, lista_trocas, 0x34);
UVRIA_LAYOUT32(uvria_ListaVertices_3, bytes_usados, 0x44);
UVRIA_LAYOUT32(uvria_ListaVertices_3, dados, 0x5c);
enum { UVRIA_VERTICES_NA_PLACA = 4, UVRIA_TODOS_INDICES = 0x10000000, UVRIA_COM_INDICES = 0x10010000 };
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN14CXGSVertexList17SetupRenderStatesEPK12CXGSMatrix32ib) extern bool uvria_CXGSVertexList_SetupRenderStates(uvria_ListaVertices_3 *este, const uvria_CXGSMatrix32 *matriz, int32_t material, bool troca_matriz);
UVRIA_JOGO(_Z29XGSGraphics_DrawVolatileArrayiiiPviS_ii) extern void uvria_XGSGraphics_DrawVolatileArray(int32_t primitiva, uint32_t formato, int32_t total_indices, uint16_t *indices, int32_t total_vertices, const uint8_t *vertices, int32_t passo, int32_t total);
UVRIA_JOGO(_ZN19CXGSMaterialManager21RestoreMaterialStatesEt) extern void uvria_CXGSMaterialManager_RestoreMaterialStates(void *este, uint16_t material);
UVRIA_JOGO(_ZN14CXGSVertexList28Platform_RestoreRenderStatesEv) extern void uvria_CXGSVertexList_Platform_RestoreRenderStates(uvria_ListaVertices_3 *este);

/* Com os vértices na placa, a lista fica sem ponteiro enquanto desenha. */
static inline void desenha(uvria_ListaVertices_3 *l, uint32_t marcas, int32_t total_indices, uint16_t *indices, int32_t total, const uint8_t *vertices)
{
    uint8_t *guardado = l->dados;
    if (l->modo_buffer == UVRIA_VERTICES_NA_PLACA) l->dados = NULL;
    uvria_XGSGraphics_DrawVolatileArray(l->primitiva, l->formato | marcas, total_indices, indices, total, vertices, l->passo, -1);
    if (l->modo_buffer == UVRIA_VERTICES_NA_PLACA) l->dados = guardado;
}

/* Um pedaço da lista com um material só. Falha se o material não puder ser usado. */
static inline bool desenha_pedaco(uvria_ListaVertices_3 *l, const uvria_CXGSMatrix32 *matriz, const uint8_t *comeco, const uint8_t *fim, int32_t material, bool *primeiro)
{
    const int32_t n = (int32_t)((uint32_t)(fim - comeco) / (uint32_t)l->passo);
    if (n < 1) return true;
    if (!uvria_CXGSVertexList_SetupRenderStates(l, matriz, material, *primeiro)) return false;
    *primeiro = false;
    desenha(l, UVRIA_TODOS_INDICES, n, NULL, n, comeco);
    uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_XGS_pMtlL, (uint16_t)material);
    return true;
}

/* _ZN14CXGSVertexList21InsertIntoDisplayListEPtiPK12CXGSMatrix32 @00385c70
 * : com troca de material, a lista de índices recebida não é usada.
*/
int32_t uvria_CXGSVertexList_InsertIntoDisplayList(uvria_ListaVertices_3 *este, uint16_t *indices, int32_t total_indices, const uvria_CXGSMatrix32 *matriz)
{
    const uint8_t *comeco = este->dados;
    const bool pela_conta = !comeco || este->modo_buffer == UVRIA_VERTICES_NA_PLACA;
    const uint32_t bytes = pela_conta ? (uint32_t)este->bytes_usados : (uint32_t)(este->cursor - comeco);
    const int32_t total = (int32_t)(bytes / (uint32_t)este->passo);
    if (!total) return 0;
    if (este->trocas > 0) {
        bool primeiro = true;
        int32_t material = este->material;
        for (int32_t i = 0; i < este->trocas; i++) {
            const uvria_TrocaMaterial_3 *t = &este->lista_trocas[i];
            if (!desenha_pedaco(este, matriz, comeco, t->inicio, material, &primeiro)) return 0;
            comeco = t->inicio;
            material = t->material;
        }
        if (!desenha_pedaco(este, matriz, comeco, este->cursor, material, &primeiro)) return 0;
    } else {
        if (!uvria_CXGSVertexList_SetupRenderStates(este, matriz, -1, true)) return 0;
        const uint8_t *vertices = este->modo_buffer == UVRIA_VERTICES_NA_PLACA ? NULL : este->dados;
        desenha(este, indices ? UVRIA_COM_INDICES : UVRIA_TODOS_INDICES, indices ? total_indices : total, indices, total, vertices);
        if (este->material != -1) uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_XGS_pMtlL, (uint16_t)este->material);
    }
    uvria_CXGSVertexList_Platform_RestoreRenderStates(este);
    return 1;
}
