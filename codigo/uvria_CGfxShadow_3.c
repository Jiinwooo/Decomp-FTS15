/* Sombras: preparação, desenho de todas e as caixas de tela que elas ocupam. */
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSMaterial.h"
#include "uvria_CXGSMaterialManager.h"
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_MAX_CAIXAS 384
typedef struct { uint8_t desconhecido_00[0x20]; bool sombra_borrada, sombras_estadio; } uvria_EspecSombra_3;
typedef struct { int32_t x, y, x2, y2; } uvria_CaixaSombra_3;
typedef struct { int32_t x, y, largura, altura; } uvria_RetanguloSombra_3;
typedef struct { uint8_t desconhecido_00[0x3c + UVRIA_PONTEIROS(3)]; uvria_CXGSMatrix32 **matriz_externa; uint8_t desconhecido_40[0xe4 - 0x40 + UVRIA_PONTEIROS(20)]; uvria_CXGSVector32 minimo, maximo; } uvria_ModeloSombra_3;
UVRIA_LAYOUT32(uvria_ModeloSombra_3, minimo, 0xe4);
typedef struct { uvria_CXGSMatrix32 matriz; uvria_ModeloSombra_3 *modelo; } uvria_ObjetoSombra_3;
typedef struct { uvria_CXGSVector32 centro; float raio, raio_quadrado; } uvria_EsferaSombra_3;
typedef struct { uint8_t desconhecido_00[0xb4 + UVRIA_PONTEIROS(13)]; int32_t mistura; uint8_t desconhecido_b8[8]; bool escreve_profundidade; uint8_t desconhecido_c1[0x20c - 0xc1 + UVRIA_PONTEIROS(64)]; } uvria_LoteSombra_3;
UVRIA_LAYOUT32(uvria_LoteSombra_3, escreve_profundidade, 0xc0);
typedef struct { uint32_t desconhecido_00[0x2a + UVRIA_PONTEIROS(13) / 4]; } uvria_GestorSombra_3;
UVRIA_TAMANHO32(uvria_GestorSombra_3, 0xa8);
typedef struct { uint8_t parametros[0x11e]; char nome[64]; uint8_t fim[10]; } uvria_DadosShader_3;
UVRIA_TAMANHO32(uvria_DadosShader_3, 0x168);
typedef struct { uint32_t cabecalho; uvria_OpcoesTextura opcoes; uvria_PreparacaoMaterial preparacao; } uvria_OpcoesShader_3;
UVRIA_LAYOUT32(uvria_OpcoesShader_3, preparacao, 0x24);
typedef void (*uvria_SamplerSombra_3)(const void *, int, void **, void *);
typedef void (*uvria_ConstanteSombra_3)(const void *, const void *, void *, void *);
typedef void (*uvria_EstadoSombra_3)(const void *, int, unsigned *, void *);

UVRIA_JOGO(GFXSPEC_pSpecification) extern const uvria_EspecSombra_3 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(dado_007064d0) extern void *uvria_sombra_alvo;
UVRIA_JOGO(GFXSHADOW_iStencilMaterial) extern int uvria_GFXSHADOW_iStencilMaterial;
UVRIA_JOGO(GFXSHADOW_pBatch) extern uvria_GestorSombra_3 *uvria_GFXSHADOW_pBatch;
UVRIA_JOGO(GFXSHADOW_iLightCount) extern int uvria_GFXSHADOW_iLightCount;
UVRIA_JOGO(GFXSHADOW_vLightDir) extern uvria_CXGSVector32 uvria_GFXSHADOW_vLightDir[4];
UVRIA_JOGO(GFXSHADOW_iBoxCount) extern int uvria_GFXSHADOW_iBoxCount;
UVRIA_JOGO(GFXSHADOW_tBox) extern uvria_RetanguloSombra_3 uvria_GFXSHADOW_tBox[UVRIA_MAX_CAIXAS];
UVRIA_JOGO(sShadowMaterial) extern const char *uvria_sShadowMaterial;
UVRIA_JOGO(sShadowMaterialRTT) extern const char *uvria_sShadowMaterialRTT;
UVRIA_JOGO(iShadowMaterialHASH) extern uint32_t uvria_iShadowMaterialHASH;
UVRIA_JOGO(iShadowMaterialRTTHASH) extern uint32_t uvria_iShadowMaterialRTTHASH;
UVRIA_JOGO(g_pStaticObjectShadow) extern uvria_ObjetoSombra_3 *uvria_g_pStaticObjectShadow[24];
UVRIA_JOGO(GFXRENDER_bRenderPlayerShadows) extern bool uvria_GFXRENDER_bRenderPlayerShadows;
UVRIA_JOGO(GFXPLAYER_iNumCharacters) extern int uvria_GFXPLAYER_iNumCharacters;
UVRIA_JOGO(GFXPLAYER_bPlayerShadowVisible) extern bool uvria_GFXPLAYER_bPlayerShadowVisible[33];
UVRIA_JOGO(GFXPLAYER_pPlayer) extern void *uvria_placar_jogadores[33];
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesShader_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(XGS_pMtlL) extern uvria_CXGSMaterialManager *uvria_XGS_pMtlL;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(void **, int formato, int largura, int altura, unsigned quantas, int bits_profundidade, int modo);
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern void uvria_CXGSMaterial_cria_de(uvria_Material *destino, const uvria_DadosShader_3 *origem);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern uvria_Material *uvria_CXGSMaterial_destroi(uvria_Material *material);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(uvria_CXGSMaterialManager *gerente, const uvria_Material *material, bool copiar, const uvria_PreparacaoMaterial *preparo);
UVRIA_JOGO(_ZN21CXGSBatchModelManagerC2Eibi) extern uvria_GestorSombra_3 *uvria_CXGSBatchModelManager_cria(uvria_GestorSombra_3 *, int lotes, bool tangentes, int vertices);
UVRIA_JOGO(_ZN21CXGSBatchModelManager6AddBinEP17CXGSBatchModelBiniPKcS3_b) extern uvria_LoteSombra_3 *uvria_CXGSBatchModelManager_AddBin(uvria_GestorSombra_3 *, uvria_LoteSombra_3 *origem, int capacidade, const char *nome, const char *textura, bool opcao);
UVRIA_JOGO(_ZN21CXGSBatchModelManager9AddModelXEP9CXGSModeliP12CXGSMatrix32P3TUV) extern void uvria_CXGSBatchModelManager_AddModelX(uvria_GestorSombra_3 *, uvria_ModeloSombra_3 *, int tipo, uvria_CXGSMatrix32 *, uvria_CXGSVector32x2 *uv);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(uvria_GestorSombra_3 *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(uvria_GestorSombra_3 *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager9SetMatrixER12CXGSMatrix32) extern void uvria_CXGSBatchModelManager_SetMatrix(uvria_GestorSombra_3 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(uvria_GestorSombra_3 *, int32_t grupo, bool final);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(_Z16ShadowConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_ShadowConstantCB(const void *, const void *, void *, void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(uvria_SamplerSombra_3, uvria_ConstanteSombra_3, uvria_EstadoSombra_3, void *);
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaSombra_3 *, bool *);
UVRIA_JOGO(_ZN10CGfxShadow6BoxAddEP6TRectI) extern void uvria_CGfxShadow_BoxAdd(uvria_RetanguloSombra_3 *);
UVRIA_JOGO(_ZN7CGfxEnv23RenderObjDynamicShadowsEv) extern void uvria_CGfxEnv_RenderObjDynamicShadows(void);
UVRIA_JOGO(_ZN13CGfxCharacter12RenderShadowEP12CXGSMatrix32) extern void uvria_CGfxCharacter_RenderShadow(void *, uvria_CXGSMatrix32 *projecao);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *, const uvria_CXGSVector32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z23GFXCAMERA_WorldToScreenP6TPointP12CXGSVector32) extern void uvria_GFXCAMERA_WorldToScreen(uvria_TPoint *tela, uvria_CXGSVector32 *);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);

void uvria_CGfxShadow_RenderModelFakeShadow(uvria_ModeloSombra_3 *modelo, float altura, uvria_CXGSMatrix32 *matriz, uvria_CXGSMatrix32 *matriz_lote);

static int32_t cria_material_da_tela(void)
{
    uvria_OpcoesShader_3 *globais = &uvria_g_tGlobalTexLoadOptions;
    globais->preparacao.opcoes = globais->opcoes;
    globais->preparacao.desconhecido_10 = 0;
    uvria_PreparacaoMaterial preparo = globais->preparacao;
    uvria_DadosShader_3 dado = {0};
    strcpy(dado.nome, uvria_GFXSPEC_pSpecification->sombra_borrada ? "2d_shadowblur4" : "2d_shadow");
    uvria_Material material;
    uvria_CXGSMaterial_cria_de(&material, &dado);
    material.formato |= 0x1000111u;
    int32_t qual = uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL, &material, true, &preparo);
    uvria_CXGSMaterial_destroi(&material);
    return qual;
}

/* _ZN10CGfxShadow4InitEv @00176fb0
*/
void uvria_CGfxShadow_Init(void)
{
    if (uvria_GFXSPEC_pSpecification->sombra_borrada) {
        int32_t lado = uvria_CContext_s_fHardwareWidth < 512.0f ? 256 : 512;
        uvria_CResourceManager_CreateRenderToTexture(&uvria_sombra_alvo, 0x8033, lado, lado, 1, 16, 0);
    }
    if (uvria_GFXSHADOW_iStencilMaterial == -1) uvria_GFXSHADOW_iStencilMaterial = cria_material_da_tela();
    uvria_GFXSHADOW_pBatch = uvria_CXGSBatchModelManager_cria(uvria_novo(sizeof(uvria_GestorSombra_3), 0, 0), 1, false, 0x3000);
    const char *nome = uvria_GFXSPEC_pSpecification->sombra_borrada ? uvria_sShadowMaterialRTT : uvria_sShadowMaterial;
    uvria_LoteSombra_3 *lote = uvria_CXGSBatchModelManager_AddBin(uvria_GFXSHADOW_pBatch, NULL, 0x7000, nome, NULL, false);
    uvria_iShadowMaterialHASH = uvria_XGSHash(uvria_sShadowMaterial);
    uvria_iShadowMaterialRTTHASH = uvria_XGSHash(uvria_sShadowMaterialRTT);
    lote->mistura = 8;
    lote->escreve_profundidade = false;
}

/* Achata o modelo no chão, na direção da luz. */
static uvria_CXGSMatrix32 matriz_da_luz(int32_t qual)
{
    const uvria_CXGSVector32 *luz = &uvria_GFXSHADOW_vLightDir[qual];
    return (uvria_CXGSMatrix32){{{1.0f, 0.0f, 0.0f, 0.0f}, {-(luz->x / luz->y), 0.00999999978f, -(luz->z / luz->y), 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}};
}

static void sombra_do_objeto(uvria_ObjetoSombra_3 *objeto)
{
    uvria_EsferaSombra_3 esfera = {{objeto->matriz.m[3][0], objeto->matriz.m[3][1], objeto->matriz.m[3][2]}, 3.0f, 9.0f};
    if (uvria_CXGSCamera_IsSphereInFrustum(&esfera, NULL)) uvria_CGfxShadow_RenderModelFakeShadow(objeto->modelo, 0.0f, &objeto->matriz, NULL);
}

/* _ZN10CGfxShadow16RenderAllShadowsEv @00177884
 * : a original não passa a altura para RenderModelFakeShadow, que também não a usa.
*/
void uvria_CGfxShadow_RenderAllShadows(void)
{
    uvria_GFXSHADOW_iBoxCount = 0;
    uvria_CXGSMatLib_SetCallbacks(NULL, uvria_ShadowConstantCB, NULL, NULL);
    uvria_CXGSBatchModelManager_Begin(uvria_GFXSHADOW_pBatch);
    sombra_do_objeto(uvria_g_pStaticObjectShadow[14]);
    if (uvria_g_pStaticObjectShadow[12]) sombra_do_objeto(uvria_g_pStaticObjectShadow[12]);
    if (uvria_g_pStaticObjectShadow[13]) sombra_do_objeto(uvria_g_pStaticObjectShadow[13]);
    if (uvria_GFXSPEC_pSpecification->sombras_estadio) uvria_CGfxEnv_RenderObjDynamicShadows();
    if (uvria_GFXRENDER_bRenderPlayerShadows)
        for (int32_t i = 0; i < uvria_GFXPLAYER_iNumCharacters; i++) if (uvria_GFXPLAYER_bPlayerShadowVisible[i]) uvria_CGfxCharacter_RenderShadow(uvria_placar_jogadores[i], NULL);
    uvria_CXGSBatchModelManager_End(uvria_GFXSHADOW_pBatch);
    for (int32_t i = 0; i < uvria_GFXSHADOW_iLightCount; i++) {
        uvria_CXGSMatrix32 matriz = matriz_da_luz(i);
        uvria_CXGSBatchModelManager_SetMatrix(uvria_GFXSHADOW_pBatch, &matriz);
        uvria_CXGSBatchModelManager_Flush(uvria_GFXSHADOW_pBatch, -1, i == uvria_GFXSHADOW_iLightCount - 1);
    }
    uvria_glEnable(0xb71);
    uvria_glDepthFunc(0x203);
    uvria_glDepthMask(1);
    uvria_CXGSMatLib_SetCallbacks(NULL, NULL, NULL, NULL);
}

static int32_t menor(int32_t a, int32_t b) { return a > b ? b : a; }
static int32_t maior(int32_t a, int32_t b) { return a > b ? a : b; }

/* Retângulo da tela que cobre os oito cantos do modelo. */
static uvria_RetanguloSombra_3 cobre_na_tela(const uvria_ModeloSombra_3 *modelo, const uvria_CXGSMatrix32 *matriz)
{
    uvria_CXGSVector32 a = modelo->minimo, b = modelo->maximo;
    const uvria_CXGSVector32 cantos[8] = {a, b, {b.x, a.y, a.z}, {a.x, b.y, a.z}, {a.x, a.y, b.z}, {a.x, b.y, b.z}, {b.x, a.y, b.z}, {b.x, b.y, a.z}};
    uvria_CaixaSombra_3 caixa = {0, 0, 0, 0};
    for (int32_t i = 0; i < 8; i++) {
        uvria_CXGSVector32 ponto;
        uvria_TPoint tela;
        uvria_VectorMatrixMultiply(&ponto, &cantos[i], matriz);
        uvria_GFXCAMERA_WorldToScreen(&tela, &ponto);
        if (!i) caixa = (uvria_CaixaSombra_3){tela.x, tela.y, tela.x, tela.y};
        caixa.x = menor(caixa.x, tela.x);
        caixa.y = menor(caixa.y, tela.y);
        caixa.x2 = maior(caixa.x2, tela.x);
        caixa.y2 = maior(caixa.y2, tela.y);
    }
    return (uvria_RetanguloSombra_3){caixa.x, caixa.y, caixa.x2 - caixa.x, caixa.y2 - caixa.y};
}

/* _ZN10CGfxShadow21RenderModelFakeShadowEP9CXGSModelfP12CXGSMatrix32S3_ @00177ce8
*/
void uvria_CGfxShadow_RenderModelFakeShadow(uvria_ModeloSombra_3 *modelo, float altura, uvria_CXGSMatrix32 *matriz, uvria_CXGSMatrix32 *matriz_lote)
{
    (void)altura;
    uint32_t material = uvria_GFXSPEC_pSpecification->sombra_borrada ? uvria_iShadowMaterialRTTHASH : uvria_iShadowMaterialHASH;
    uvria_CXGSBatchModelManager_AddModelX(uvria_GFXSHADOW_pBatch, modelo, (int32_t)material, matriz_lote ? matriz_lote : matriz, NULL);
    for (int32_t i = 0; i < uvria_GFXSHADOW_iLightCount; i++) {
        uvria_CXGSMatrix32 luz = matriz_da_luz(i), final;
        if (matriz) uvria_MatrixMultiply32(&final, &luz, matriz);
        else final = luz;
        if (modelo->matriz_externa) uvria_MatrixMultiply32(&final, &final, *modelo->matriz_externa);
        uvria_RetanguloSombra_3 caixa = cobre_na_tela(modelo, &final);
        uvria_CGfxShadow_BoxAdd(&caixa);
    }
}
