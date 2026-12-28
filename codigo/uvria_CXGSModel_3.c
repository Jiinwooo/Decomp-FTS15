/* Modelo: montagem para a placa de vídeo, desenho de um material só e lista de materiais. */
#include "uvria_CXGSModel_inteiro_3.h"
#include "uvria_CXGSMaterial_3.h"
typedef struct { int32_t formato, filtro; uint32_t *erro; int32_t resto[5]; } uvria_CargaTextura_3;
typedef struct { void *avisos[4]; uintptr_t desconhecido_10; const uint32_t *pasta; uvria_CargaTextura_3 carga; } uvria_DadosModelo_3;
UVRIA_LAYOUT32(uvria_DadosModelo_3, pasta, 0x14);
UVRIA_LAYOUT32(uvria_DadosModelo_3, carga, 0x18);
UVRIA_TAMANHO32(uvria_DadosModelo_3, 0x38);
/* Lista de malhas com uma, duas e três vagas, para a prova. */
typedef struct { uvria_MalhaDesenho_3 *malhas[1]; } uvria_Placas1_3;
typedef struct { uvria_MalhaDesenho_3 *malhas[2]; } uvria_Placas2_3;
typedef struct { uvria_MalhaDesenho_3 *malhas[3]; } uvria_Placas3_3;
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(XGSInternalIdentity) extern uvria_CXGSMatrix32 uvria_XGSInternalIdentity;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN9CXGSModel12PrebuildSkinEfi) extern void uvria_CXGSModel_PrebuildSkin(uvria_ModeloInteiro_3 *este, float tempo, int32_t reserva);
UVRIA_JOGO(_ZN9CXGSModel13SetVertexTypeEv) extern void uvria_CXGSModel_SetVertexType(uvria_ModeloInteiro_3 *este);
UVRIA_JOGO(_ZN9CXGSModel17SetupRenderStatesEitt) extern bool uvria_CXGSModel_SetupRenderStates(uvria_ModeloInteiro_3 *este, int32_t passe, uint16_t transparente, uint16_t material);
UVRIA_JOGO(_ZN9CXGSModel19RestoreRenderStatesEt) extern void uvria_CXGSModel_RestoreRenderStates(uvria_ModeloInteiro_3 *este, uint16_t material);
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern uvria_CXGSMaterial_3 *uvria_CXGSMaterialManager_GetMaterial(void *este, uint16_t qual);
UVRIA_JOGO(_ZN19CXGSMaterialManager15CreateResourcesEtRK16CXGSMatSetupDatab) extern void uvria_CXGSMaterialManager_CreateResources(void *este, uint16_t qual, const uvria_DadosModelo_3 *dados, bool carregar);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_CargaTextura_3 *uvria_CXGSTexLoadOptions_cria(uvria_CargaTextura_3 *este);
UVRIA_JOGO(_Z17PlatformMesh_FreeP16CXGSPlatformMesh) extern void uvria_PlatformMesh_Free(uvria_MalhaDesenho_3 *malha);
UVRIA_JOGO(_Z25PlatformMesh_FreeInstanceP16CXGSPlatformMesh) extern void uvria_PlatformMesh_FreeInstance(uvria_MalhaDesenho_3 *malha);
UVRIA_JOGO(_Z28PlatformMesh_CreateFromModelP9CXGSModeliP16CXGSPlatformMeshjj) extern void uvria_PlatformMesh_CreateFromModel(uvria_ModeloInteiro_3 *modelo, int32_t qual, uvria_MalhaDesenho_3 *malha, uint32_t formato, uint32_t passo);
UVRIA_JOGO(_Z25PlatformMesh_PerMeshSetupPK16CXGSPlatformMeshj) extern void uvria_PlatformMesh_PerMeshSetup(const uvria_MalhaDesenho_3 *malha, uint32_t formato);
UVRIA_JOGO(_Z27PlatformMesh_PerMeshRestorePK16CXGSPlatformMesh) extern void uvria_PlatformMesh_PerMeshRestore(const uvria_MalhaDesenho_3 *malha);
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *saida, const uvria_CXGSMatrix32 *a, const uvria_CXGSMatrix32 *b);
UVRIA_JOGO(_Z23XGSApplyShaderConstantsb) extern void uvria_XGSApplyShaderConstants(bool tudo);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t qual);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t qual);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t grava);
UVRIA_JOGO(glDrawElements) extern void uvria_glDrawElements(uint32_t forma, int32_t quantos, uint32_t tipo, const void *inicio);

enum { UVRIA_GL_MISTURA = 0xbe2, UVRIA_GL_CORTE = 0xb44, UVRIA_GL_U16 = 0x1403, UVRIA_SEM_MATERIAL = 0xffff };
enum { UVRIA_ANDA_COM_OSSO = 1, UVRIA_TEM_PELE = 8 };

/* Matriz do mundo da malha. Devolve se continua valendo a matriz do modelo inteiro. */
static inline bool poe_matriz(const uvria_ModeloInteiro_3 *este, int32_t i, const uvria_CXGSMatrix32 *modelo, bool na_base)
{
    const uvria_MalhaDesenho_3 *m = este->placa[i];
    const bool osso = !(m->marcas & UVRIA_TEM_PELE) && m->marcas & UVRIA_ANDA_COM_OSSO;
    uvria_CXGSMatrix32 local, mundo;
    if (osso && m->tem_matriz & 1) {
        uvria_MatrixMultiply32(&local, este->matrizes[i], &m->matriz);
        uvria_MatrixMultiply32(&mundo, modelo, &local);
        uvria_XGSMatrix_SetWorldMatrix(&mundo);
        return false;
    }
    if (osso) {
        uvria_XGSMatrix_SetWorldMatrix(este->matrizes[i]);
        return false;
    }
    if (m->tem_matriz & 1) {
        uvria_MatrixMultiply32(&local, modelo, &m->matriz);
        uvria_XGSMatrix_SetWorldMatrix(&local);
        return false;
    }
    if (!na_base) uvria_XGSMatrix_SetWorldMatrix(modelo);
    return true;
}

static inline void desenha_grupo(uvria_ModeloInteiro_3 *este, int32_t passe, const uvria_GrupoPlaca_3 *g)
{
    if (!uvria_CXGSModel_SetupRenderStates(este, passe, g->transparente, g->material)) return;
    uvria_XGSApplyShaderConstants(false);
    const uvria_TrechoIndices_3 *t = g->lista;
    for (int32_t n = g->desenhos; n > 0; n--, t++)
        uvria_glDrawElements(t->forma, (int32_t)t->quantos, UVRIA_GL_U16, (const void *)(uintptr_t)t->inicio);
    uvria_CXGSModel_RestoreRenderStates(este, g->material);
}

/* passe 0: partes opacas; passe 1: partes transparentes. */
static inline void prepara_passe(const uvria_ModeloInteiro_3 *este, int32_t passe)
{
    if (!(este->passes_ligados & 4)) return;
    if (passe) {
        uvria_glEnable(UVRIA_GL_MISTURA);
        uvria_glDisable(UVRIA_GL_CORTE);
    } else {
        uvria_glDisable(UVRIA_GL_MISTURA);
    }
    if (!este->modo) uvria_glDepthMask(!passe);
}

/* _ZN9CXGSModel14RenderMaterialEP12CXGSMatrix32fi @0038a1e0
 * : igual ao desenho do modelo, mas só os grupos do material pedido (0 = todos).
*/
void uvria_CXGSModel_RenderMaterial(uvria_ModeloInteiro_3 *este, const uvria_CXGSMatrix32 *matriz, float tempo, int32_t chave)
{
    if (!este->total) return;
    uvria_CXGSModel_PrebuildSkin(este, tempo, 0);
    if (!matriz) matriz = &uvria_XGSInternalIdentity;
    uvria_XGSMatrix_SetWorldMatrix(matriz);
    for (int32_t passe = 0; passe < 2; passe++) {
        if (!(este->passes_ligados & este->passes & (passe ? 1u : 2u))) continue;
        prepara_passe(este, passe);
        bool na_base = true;
        for (int32_t i = 0; i < este->total; i++) {
            const uvria_MalhaDesenho_3 *m = este->placa[i];
            if (!m->n_grupos) continue;
            na_base = poe_matriz(este, i, matriz, na_base);
            uvria_PlatformMesh_PerMeshSetup(m, este->formato);
            for (int32_t j = 0; j < m->n_grupos; j++) {
                const uvria_GrupoPlaca_3 *g = &m->grupos[j];
                if (chave && uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL, g->material)->chave != (uint32_t)chave) continue;
                desenha_grupo(este, passe, g);
            }
            uvria_PlatformMesh_PerMeshRestore(m);
        }
    }
}

/* Acrescenta o material se ele ainda não está na lista e se ainda cabe. */
static inline int32_t junta(int32_t *lista, int32_t maximo, int32_t n, int32_t material)
{
    if (n >= maximo) return n;
    for (int32_t i = 0; i < n; i++)
        if (lista[i] == material) return n;
    lista[n] = material;
    return n + 1;
}

/* _ZN9CXGSModel14GetMaterialIDsEPiii @00384a58
 * : continua a lista a partir de n e devolve o tamanho novo.
*/
int32_t uvria_CXGSModel_GetMaterialIDs(const uvria_ModeloInteiro_3 *este, int32_t *lista, int32_t maximo, int32_t n)
{
    for (int32_t i = 0; i < este->total; i++) {
        const uvria_MalhaModelo_3 *m = este->malhas ? este->malhas[i] : NULL;
        if (m) {
            const int32_t materiais = m->tiras ? m->tiras : m->reserva_0e;
            for (int32_t j = 0; j < materiais; j++) n = junta(lista, maximo, n, m->grupos[j]);
        }
        const uvria_MalhaDesenho_3 *p = este->placa ? este->placa[i] : NULL;
        if (!p) continue;
        for (int32_t j = 0; j < p->n_grupos; j++) n = junta(lista, maximo, n, p->grupos[j].material);
    }
    return n;
}

static inline void prepara_material(uvria_ModeloInteiro_3 *este, uint16_t qual, uint32_t marcas, const uvria_DadosModelo_3 **dados, uvria_DadosModelo_3 *padrao)
{
    uvria_CXGSMaterial_3 *material = uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL, qual);
    if (!material) return;
    material->formato = este->formato;
    material->cor = este->cor;
    material->normal = este->marcas >> 3 & 1;
    if (marcas & 4) material->opcoes |= 1;
    memset(padrao->avisos, 0, sizeof padrao->avisos);
    padrao->desconhecido_10 = 0;
    padrao->pasta = NULL;
    uvria_CXGSTexLoadOptions_cria(&padrao->carga);
    padrao->pasta = &este->estado;
    if (!*dados) *dados = padrao;
    uvria_CXGSMaterialManager_CreateResources(uvria_XGS_pMtlL, qual, *dados, (marcas & 0x40) != 0);
}

static inline uint32_t passe_do_grupo(uint32_t transparente) { return 2 - (transparente & 1); }

void uvria_CXGSModel_BuildRenderData(uvria_ModeloInteiro_3 *este, uint32_t marcas, const uvria_DadosModelo_3 *dados)
{
    if (este->placa) {
        for (int32_t i = 0; i < este->total; i++) {
            uvria_MalhaDesenho_3 *m = este->placa[i];
            if (!m || m->copia) continue;
            if (este->copia) uvria_PlatformMesh_FreeInstance(m);
            else uvria_PlatformMesh_Free(m);
            este->placa[i] = NULL;
        }
    }
    if (!este->total) return;
    const struct { uvria_Placas1_3 a; uvria_Placas2_3 b; uvria_Placas3_3 c; } *vagas_da_prova = NULL;
    (void)vagas_da_prova;
    if (!este->placa) {
        este->placa = uvria_novo_vetor((uint32_t)este->total * (uint32_t)sizeof *este->placa, 0, 0);
        /* defeito da original: limpa 160 bytes por malha numa lista de 4 bytes por malha */
        memset(este->placa, 0, (uint32_t)este->total * 160);
    }
    este->passes = 0;
    uvria_CXGSModel_SetVertexType(este);
    uvria_DadosModelo_3 padrao;
    for (int32_t i = 0; i < este->total; i++) {
        uvria_MalhaDesenho_3 *p = este->placa ? este->placa[i] : NULL;
        if (p) {
            for (int32_t j = 0; j < este->placa[i]->n_grupos; j++) {
                uvria_GrupoPlaca_3 *g = &este->placa[i]->grupos[j];
                if (g->material != UVRIA_SEM_MATERIAL && uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL, g->material)->opcoes & 4) g->transparente |= 1;
                este->passes |= passe_do_grupo(g->transparente);
                prepara_material(este, g->material, marcas, &dados, &padrao);
            }
            continue;
        }
        uvria_MalhaModelo_3 *m = este->malhas ? este->malhas[i] : NULL;
        if (!m || !m->vertices) continue;
        for (int32_t j = 0; j < este->malhas[i]->tiras; j++) {
            m = este->malhas[i];
            este->passes |= passe_do_grupo(m->lista_tiras[j].material);
            prepara_material(este, m->grupos[j], marcas, &dados, &padrao);
        }
        este->placa[i] = uvria_novo_vetor(sizeof(uvria_MalhaDesenho_3), 0, 0x10);
        uvria_PlatformMesh_CreateFromModel(este, i, este->placa[i], este->formato, (uint32_t)este->passo);
        memset(este->malhas[i]->grupos, 0xff, este->malhas[i]->tiras * sizeof(uint16_t));
    }
}
