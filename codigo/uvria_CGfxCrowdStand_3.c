/* Arquibancada: leitura das seções no modelo do estádio e desenho da torcida. */
#include "uvria_CGfxCrowdStand_3.h"
#include "uvria_GFXNET.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_INDICES_BLOCO 6
#define UVRIA_LUGAR 0.709999979f                                    /* largura de um lugar, em metros */
#define UVRIA_SEM_MATERIAL 0xffff
#define UVRIA_FLOAT_MAXIMO 3.40282347e+38f
#define UVRIA_GL_DEPTH_TEST 0xb71
#define UVRIA_GL_LEQUAL 0x203

typedef void (*uvria_ConstanteCrowd_3)(const void *, const void *, void *, void *);
typedef struct { uint8_t desconhecido_00[0x40 + UVRIA_PONTEIROS(1)]; uint32_t nome; } uvria_MaterialCrowd_3;
typedef struct { uint16_t desconhecido_0, material; uint8_t desconhecido_4[8 + UVRIA_PONTEIROS(1)]; } uvria_GrupoMaterial_3;
typedef struct { uint8_t desconhecido_00[0x3c + UVRIA_PONTEIROS(1)]; uvria_GrupoMaterial_3 *grupos; } uvria_MateriaisMalha_3;
typedef struct { uint8_t desconhecido_0[6 + UVRIA_PONTEIROS(1)]; uint16_t faces; uint8_t desconhecido_8[4]; } uvria_GrupoFaces_3;
typedef struct {
    uint8_t desconhecido_00[0xc]; uint16_t vertices, desconhecido_0e, grupos; uint8_t desconhecido_12[0x1c - 0x12];
    uvria_CXGSVector32 *posicao; uint8_t desconhecido_20[8 + UVRIA_PONTEIROS(2)];
    uvria_GrupoFaces_3 *grupo;
    uvria_UvSombra_3 *sombra;
} uvria_MalhaCrowd_3;
UVRIA_LAYOUT32(uvria_MalhaCrowd_3, sombra, 0x2c);
typedef struct {
    uint8_t desconhecido_00[0xc + UVRIA_PONTEIROS(1)]; uvria_MateriaisMalha_3 **materiais;
    uint8_t desconhecido_10[0x80 - 0x10 + UVRIA_PONTEIROS(10)]; uint16_t malhas; uint8_t desconhecido_82[6];
    uvria_MalhaCrowd_3 **malha;
} uvria_ModeloCrowd_3;
UVRIA_LAYOUT32(uvria_ModeloCrowd_3, malha, 0x88);
typedef struct { uint16_t vertice[3]; } uvria_FaceCrowd_3;
typedef struct { uvria_FaceCrowd_3 face[8]; } uvria_FacesCrowd_3;
typedef struct { uvria_CXGSVector32 ponto; int32_t vertice; } uvria_VerticeCrowd_3;

UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZN9CGfxCrowd23ms_pSharedQuadIndexListE) extern void *uvria_CGfxCrowd_ms_pSharedQuadIndexList;
UVRIA_JOGO(_ZN9CGfxCrowd12ms_tAnimInfoE) extern uvria_AnimTorcida_3 uvria_CGfxCrowd_ms_tAnimInfo[2];
UVRIA_JOGO(_ZN10CXGSCamera23IsAABBInFrustum_PreciseERK10CXGSAABB32Pb) extern bool uvria_CXGSCamera_IsAABBInFrustum_Precise(const uvria_CrowdStand_3 *caixa, bool *inteira);
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaRede *, bool *);
UVRIA_JOGO(_ZN14CGfxCrowdStand19CrowdAnimConstantCBEPK12CXGSMatLibIDS2_R15CShaderRegisterPv) extern void uvria_CGfxCrowdStand_CrowdAnimConstantCB(const void *, const void *, void *, void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void *, uvria_ConstanteCrowd_3, void *, uvria_AnimTorcida_3 *);
UVRIA_JOGO(_ZN14CXGSVertexList7PrepareEv) extern void uvria_CXGSVertexList_Prepare(uvria_CXGSVertexList *este);
UVRIA_JOGO(_ZN14CXGSVertexList11SetupMatrixEPK12CXGSMatrix32b) extern bool uvria_CXGSVertexList_SetupMatrix(uvria_CXGSVertexList *este, const uvria_CXGSMatrix32 *matriz, bool usar);
UVRIA_JOGO(_ZN14CXGSVertexList11SetMaterialEi) extern void uvria_CXGSVertexList_SetMaterial(uvria_CXGSVertexList *este, int material);
UVRIA_JOGO(_ZN14CXGSVertexList31InsertIntoDisplayListNoSettingsEP13CXGSIndexListii) extern bool uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_faixa(uvria_CXGSVertexList *este, void *lista, int primeiro, int quantidade);
UVRIA_JOGO(_ZN14CXGSVertexList6FinishEv) extern void uvria_CXGSVertexList_Finish(uvria_CXGSVertexList *este);
UVRIA_JOGO(_Z23XGSApplyShaderConstantsb) extern void uvria_XGSApplyShaderConstants(bool);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(_ZN13CXGSIndexList17SetUpRenderStatesEv) extern void uvria_CXGSIndexList_SetUpRenderStates(void *);
UVRIA_JOGO(_ZN13CXGSIndexList19RestoreRenderStatesEv) extern void uvria_CXGSIndexList_RestoreRenderStates(void *);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern const uvria_MaterialCrowd_3 *uvria_CXGSMaterialManager_GetMaterial(void *, uint16_t);
UVRIA_JOGO(_ZN14CGfxCrowdStand14SetNumSectionsEi) extern void uvria_CGfxCrowdStand_SetNumSections(uvria_CrowdStand_3 *, int32_t);
UVRIA_JOGO(_Z14QSortTVertPosYPKvS0_) extern int32_t uvria_QSortTVertPosY(const uvria_VerticeCrowd_3 *, const uvria_VerticeCrowd_3 *);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_VerticeCrowd_3 *lista, uint32_t quantos, uint32_t bytes, int32_t (*compara)(const uvria_VerticeCrowd_3 *, const uvria_VerticeCrowd_3 *));
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *, const uvria_CXGSVector32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z11GetFaceDataP9TXGSModelRPtRii) extern void uvria_GetFaceData(uvria_MalhaCrowd_3 *malha, uvria_FacesCrowd_3 **faces, int32_t *quantas, int32_t grupo);

static void prepara_malha(uvria_CXGSVertexList *malha, const uvria_CXGSMatrix32 *matriz)
{
    uvria_CXGSVertexList_Prepare(malha);
    uvria_CXGSVertexList_SetupMatrix(malha, matriz, true);
    uvria_CXGSVertexList_SetMaterial(malha, -1);
    uvria_XGSApplyShaderConstants(false);
}

/* Junta numa chamada só os blocos de seções visíveis que estão em sequência. */
static void desenha_lado(uvria_CrowdStand_3 *este, int32_t lado, void *indices)
{
    int32_t primeiro = 0, quantos = 0;
    for (int32_t i = 0; i < este->quantas; i++) {
        uvria_Secao_3 *secao = &este->secoes[i];
        uvria_EsferaRede esfera = { secao->centro, secao->raio, secao->raio * secao->raio };
        if (secao->lado != lado) continue;
        if (uvria_CXGSCamera_IsSphereInFrustum(&esfera, NULL) == 1) {
            if (!quantos) primeiro = secao->primeiro_bloco * UVRIA_INDICES_BLOCO;
            quantos += secao->blocos * UVRIA_INDICES_BLOCO;
            este->secoes[i].visivel = true;
        } else {
            este->secoes[i].visivel = false;
            if (quantos) uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_faixa(este->torcida[lado], indices, primeiro, quantos);
            quantos = 0;
        }
    }
    if (quantos) uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_faixa(este->torcida[lado], indices, primeiro, quantos);
}

/* _ZN14CGfxCrowdStand6RenderEv @0015f600
*/
void uvria_CGfxCrowdStand_Render(uvria_CrowdStand_3 *este)
{
    if (!este->quantas) return;
    if (!uvria_CXGSCamera_IsAABBInFrustum_Precise(este, NULL)) {
        for (int32_t i = 0; i < este->quantas; i++) este->secoes[i].visivel = false;
        return;
    }
    uvria_CXGSMatrix32 matriz = uvria_matriz_identidade;
    void *indices = uvria_CGfxCrowd_ms_pSharedQuadIndexList;
    for (int32_t lado = 0; lado < 2; lado++) {
        uvria_CXGSMatLib_SetCallbacks(NULL, uvria_CGfxCrowdStand_CrowdAnimConstantCB, NULL, &uvria_CGfxCrowd_ms_tAnimInfo[lado]);
        if (!este->torcida[lado]) continue;
        prepara_malha(este->torcida[lado], &matriz);
        uvria_glEnable(UVRIA_GL_DEPTH_TEST);
        uvria_glDepthFunc(UVRIA_GL_LEQUAL);
        uvria_glDepthMask(false);
        uvria_CXGSIndexList_SetUpRenderStates(indices);
        desenha_lado(este, lado, indices);
        uvria_CXGSVertexList_Finish(este->torcida[lado]);
    }
    if (este->vertices_fiscais) {
        prepara_malha(este->fiscais, &matriz);
        uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_faixa(este->fiscais, indices, 0, este->vertices_fiscais / 4 * UVRIA_INDICES_BLOCO);
        uvria_CXGSVertexList_Finish(este->fiscais);
    }
    uvria_CXGSIndexList_RestoreRenderStates(indices);
    uvria_glEnable(UVRIA_GL_DEPTH_TEST);
    uvria_glDepthFunc(UVRIA_GL_LEQUAL);
    uvria_glDepthMask(true);
}

static bool e_assento(const uvria_ModeloCrowd_3 *modelo, int32_t malha, int32_t grupo, uint32_t nome)
{
    uint16_t material = modelo->materiais[malha]->grupos[grupo].material;
    return material != UVRIA_SEM_MATERIAL && uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL, material)->nome == nome;
}

static uvria_FaceCrowd_3 em_ordem(uvria_FaceCrowd_3 f)
{
    uint16_t menor = f.vertice[0], meio = f.vertice[1], maior = f.vertice[2], troca;
    if (menor > meio) troca = menor, menor = meio, meio = troca;
    if (menor > maior) troca = menor, menor = maior, maior = troca;
    if (meio > maior) troca = meio, meio = maior, maior = troca;
    f.vertice[0] = menor, f.vertice[1] = meio, f.vertice[2] = maior;
    return f;
}

static float comprimento(float x, float y, float z) { return sqrtf(x * x + y * y + z * z); }
static float distancia(const uvria_CXGSVector32 *a, const uvria_CXGSVector32 *b) { return comprimento(a->x - b->x, a->y - b->y, a->z - b->z); }

/* O vértice que se afasta mais dos outros dois na altura. */
static int32_t ponta(const uvria_CXGSVector32 *pontos, uvria_FaceCrowd_3 f)
{
    float a = pontos[f.vertice[0]].y, b = pontos[f.vertice[1]].y, c = pontos[f.vertice[2]].y;
    float soma_a = __builtin_fabsf(a - b) + __builtin_fabsf(c - a), soma_b = __builtin_fabsf(b - c) + __builtin_fabsf(b - a), soma_c = __builtin_fabsf(c - a) + __builtin_fabsf(b - c), maior = 0.0f;
    int32_t qual = 0;
    if (soma_a > maior) maior = soma_a;
    if (soma_b > maior) maior = soma_b, qual = 1;
    if (soma_c > maior) qual = 2;
    return qual;
}

/* O terceiro vértice da face que usa a aresta (a, b), ou -1. */
static int32_t vertice_oposto(uvria_FaceCrowd_3 face, int32_t a, int32_t b)
{
    uvria_FaceCrowd_3 f = em_ordem(face);
    int32_t menor = f.vertice[0], meio = f.vertice[1], maior = f.vertice[2];
    if (a == menor && b == meio) return maior;
    if (a == meio && b == maior) return menor;
    if (a == menor && b == maior) return meio;
    if (b == menor && a == meio) return maior;
    if (b == meio && a == maior) return menor;
    if (b == menor && a == maior) return meio;
    return -1;
}

static uvria_VerticeCrowd_3 pega_vertice(const uvria_CXGSVector32 *pontos, int32_t qual)
{
    uvria_VerticeCrowd_3 vertice = { pontos[qual], qual };
    return vertice;
}

/* Deixa cada par na mesma ordem vista de cima. */
static void orienta(uvria_VerticeCrowd_3 *par)
{
    if (par[0].ponto.z * par[1].ponto.x - par[1].ponto.z * par[0].ponto.x < 0.0f) {
        uvria_VerticeCrowd_3 troca = par[0];
        par[0] = par[1];
        par[1] = troca;
    }
}

static void grava_secao(uvria_CrowdStand_3 *este, int32_t qual, uvria_VerticeCrowd_3 *v, uvria_UvSombra_3 *sombra)
{
    uvria_qsort(v, UVRIA_CANTOS, sizeof *v, uvria_QSortTVertPosY);
    orienta(&v[0]);
    orienta(&v[2]);
    /* defeito da original: a distância do par de cima soma o primeiro ponto duas vezes */
    float de_baixo = comprimento(v[0].ponto.x + v[1].ponto.x, v[0].ponto.y + v[1].ponto.y, v[0].ponto.z + v[1].ponto.z);
    float de_cima = comprimento(v[2].ponto.x + v[2].ponto.x, v[2].ponto.y + v[2].ponto.y, v[2].ponto.z + v[2].ponto.z);
    const uvria_VerticeCrowd_3 *perto = de_cima > de_baixo ? &v[2] : &v[0], *longe = de_cima > de_baixo ? &v[0] : &v[2];
    uvria_Secao_3 *secao = &este->secoes[qual];
    for (int32_t i = 0; i < 2; i++) {
        bool sobe = longe[i].ponto.y > perto[i].ponto.y;
        const uvria_VerticeCrowd_3 *alto = sobe ? &longe[i] : &perto[i], *baixo = sobe ? &perto[i] : &longe[i];
        secao->canto[UVRIA_ALTO_A + i] = alto->ponto;
        secao->canto[UVRIA_BAIXO_A + i] = baixo->ponto;
        secao->vertice_alto[i] = alto->vertice;
        secao->vertice_baixo[i] = baixo->vertice;
    }
    secao->sombra = sombra;
}

/* Cada seção são dois triângulos que dividem a aresta mais comprida; devolve quantas seções já foram gravadas. */
static int32_t le_grupo(uvria_CrowdStand_3 *este, uvria_MalhaCrowd_3 *malha, int32_t grupo, const uvria_CXGSVector32 *pontos, uvria_UvSombra_3 *sombra, int32_t gravadas)
{
    uvria_FacesCrowd_3 *faces;
    int32_t quantas;
    uvria_GetFaceData(malha, &faces, &quantas, grupo);
    uint8_t *usada = uvria_novo_vetor(quantas < 0 ? 0xffffffff : (uint32_t)quantas, 0, 0);
    memset(usada, 0, (uint32_t)quantas);
    for (int32_t i = 0; i < quantas; i++) {
        if (usada[i]) continue;
        usada[i] = 1;
        uvria_FaceCrowd_3 f = em_ordem(faces->face[i]);
        int32_t qual = ponta(pontos, f);
        int32_t a = f.vertice[qual], perto = f.vertice[(qual + 1) % 3], longe = f.vertice[(qual + 2) % 3];
        if (distancia(&pontos[a], &pontos[perto]) > distancia(&pontos[a], &pontos[longe])) {
            int32_t troca = perto;
            perto = longe;
            longe = troca;
        }
        for (int32_t j = 0; j < quantas; j++) {
            int32_t oposto = usada[j] ? -1 : vertice_oposto(faces->face[j], a, longe);
            if (oposto < 0) continue;
            uvria_VerticeCrowd_3 v[UVRIA_CANTOS] = {
                pega_vertice(pontos, a), pega_vertice(pontos, longe), pega_vertice(pontos, perto), pega_vertice(pontos, oposto)
            };
            usada[j] = 1;
            grava_secao(este, gravadas++, v, sombra);
            break;
        }
    }
    if (usada) uvria_apaga_vetor(usada);
    if (faces) uvria_apaga_vetor(faces);
    return gravadas;
}

static int32_t le_malha(uvria_CrowdStand_3 *este, const uvria_ModeloCrowd_3 *modelo, int32_t qual, const uvria_CXGSMatrix32 *matriz, uint32_t nome, int32_t gravadas)
{
    uvria_CXGSVector32 *pontos = uvria_novo_vetor(modelo->malha[qual]->vertices * sizeof *pontos, 0, 0x20);
    uvria_UvSombra_3 *sombra = modelo->malha[qual]->sombra;
    for (int32_t i = 0; i < modelo->malha[qual]->vertices; i++) {
        uvria_VectorMatrixMultiply(&pontos[i], &modelo->malha[qual]->posicao[i], matriz);
        sombra[i].u = sombra[i].v = UVRIA_FLOAT_MAXIMO;
    }
    for (int32_t i = 0; i < modelo->malha[qual]->grupos; i++)
        if (e_assento(modelo, qual, i, nome)) gravadas = le_grupo(este, modelo->malha[qual], i, pontos, sombra, gravadas);
    if (pontos) uvria_apaga_vetor(pontos);
    return gravadas;
}

static void mede_secao(uvria_CrowdStand_3 *este, int32_t qual)
{
    uvria_Secao_3 *secao = este->quantas ? &este->secoes[qual] : NULL;
    const uvria_CXGSVector32 *c = secao->canto;
    memset(secao->desconhecido_84, 0, sizeof secao->desconhecido_84);
    float largura = (distancia(&c[1], &c[0]) + distancia(&c[3], &c[2])) * 0.5f;
    float altura = (distancia(&c[0], &c[2]) + distancia(&c[1], &c[3])) * 0.5f;
    secao = &este->secoes[qual];
    secao->fileiras = (int32_t)((altura + 0.5f) / UVRIA_LUGAR);
    secao->lugares = (int32_t)((largura + 0.5f) / UVRIA_LUGAR);
    este->capacidade += secao->fileiras * secao->lugares;
}

/* _ZN14CGfxCrowdStand8AddModelEP9CXGSModel12CXGSMatrix32PK20TEnvModelDescription @001615fc
 * : os trechos mortos refazem o vetor de seções quando a contagem não é zero, logo depois de zerá-la.

 *        modelo.malha.vertices=8,8,8,0 modelo.malha.grupos=0,1,1,2 modelo.malha.grupo.faces=0,2,4,7 modelo.materiais.grupos.material=0,1,2,0xffff ret(uvria_CXGSMaterialManager_GetMaterial)=! ret(uvria_CXGSMaterialManager_GetMaterial.nome)=1,1,2 ret(uvria_XGSHash)=1
 *        uvria_GetFaceData.faces=! uvria_GetFaceData.faces.face.vertice=0..5 uvria_GetFaceData.quantas=0,2,4,6,8 trecho_morto=0x1622d8..0x162308,0x162320..0x16232c */
void uvria_CGfxCrowdStand_AddModel(uvria_CrowdStand_3 *este, uvria_ModeloCrowd_3 *modelo, uvria_CXGSMatrix32 matriz, const uvria_DescCrowd_3 *descricao)
{
    (void)descricao;
    uint32_t nome = uvria_XGSHash("stadium_seating");
    int32_t faces = 0, gravadas = 0;
    este->capacidade = 0;
    for (int32_t i = 0; i < modelo->malhas; i++)
        for (int32_t j = 0; j < modelo->malha[i]->grupos; j++)
            if (e_assento(modelo, i, j, nome)) faces += modelo->malha[i]->grupo[j].faces;
    if (!faces) {
        este->quantas = 0;
        if (este->secoes) uvria_apaga_vetor(UVRIA_DONO_DE(este->secoes, uvria_VetorSecoes_3, itens));
        return;
    }
    uvria_CGfxCrowdStand_SetNumSections(este, faces / 2);
    for (int32_t i = 0; i < modelo->malhas; i++) gravadas = le_malha(este, modelo, i, &matriz, nome, gravadas);
    for (int32_t i = 0; i < gravadas; i++) mede_secao(este, i);
}
