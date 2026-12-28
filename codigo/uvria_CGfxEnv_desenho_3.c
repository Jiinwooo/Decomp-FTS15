/* Estádio: desenho de uma seção. */
#include "uvria_CGfxEnv_3.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_SECOES_CAMPO 8
#define UVRIA_LONGE 1e+10f

typedef struct { float x, y, z, w; } uvria_Constante4_3;
typedef struct { int32_t fase, tipo; float altura, deslocamento, velocidade, aceleracao, angulo, amplitude; void (*meio)(int), (*fim)(int); } uvria_AnimacaoSecao_3;
UVRIA_TAMANHO32(uvria_AnimacaoSecao_3, 0x28);
typedef struct { uvria_CXGSVector32 minimo, maximo; float desconhecido_18[6]; bool pronta; } uvria_CaixaSecao_3;
typedef struct { uint8_t desconhecido_00[0x38]; int32_t dividida; } uvria_ArquibancadaSecao_3;
typedef struct { float angulo, escala_x; } uvria_TransformaSecao_3;
enum { UVRIA_CONSTANTE_AMBIENTE = 0x18, UVRIA_CONSTANTE_DIFUSA, UVRIA_CONSTANTE_BRILHO };

UVRIA_JOGO(_ZN7CGfxEnv11ms_tStadiumE) extern uvria_EstadioEnv_3 uvria_CGfxEnv_estadio;
UVRIA_JOGO(_ZN7CGfxEnv9ms_tModelE) extern uvria_ModeloEnv_3 uvria_CGfxEnv_modelos[UVRIA_MAX_MODELOS];
UVRIA_JOGO(_ZN7CGfxEnv26ms_tSectionUpgradeAnimInfoE) extern uvria_AnimacaoSecao_3 uvria_CGfxEnv_animacoes[UVRIA_SECOES_CAMPO];
UVRIA_JOGO(_ZN7CGfxEnv26ms_pStadiumDressingTextureE) extern uvria_CXGSTexture *uvria_CGfxEnv_ms_pStadiumDressingTexture[4];
UVRIA_JOGO(_ZN9CGfxCrowd8m_pStandE) extern uvria_ArquibancadaSecao_3 *uvria_CGfxCrowd_m_pStand[UVRIA_SECOES_CAMPO];
UVRIA_JOGO(g_vMaterialAmbient) extern uvria_Constante4_3 uvria_g_vMaterialAmbient;
UVRIA_JOGO(g_iXGS3DVertexShaderIndex) extern int uvria_g_iXGS3DVertexShaderIndex;
UVRIA_JOGO(_ZN9TEnvModel9GetBoundsE15EStadiumSectionR12CXGSVector32S2_b) extern void uvria_TEnvModel_GetBounds(const uvria_ModeloEnv_3 *este, int secao, uvria_CXGSVector32 *minimo, uvria_CXGSVector32 *maximo, bool animar);
UVRIA_JOGO(_ZN10CXGSCamera23IsAABBInFrustum_PreciseERK10CXGSAABB32Pb) extern bool uvria_CXGSCamera_IsAABBInFrustum_Precise(const uvria_CaixaSecao_3 *caixa, bool *inteira);
UVRIA_JOGO(_ZN10CXGSCamera11GetPositionER12CXGSVector32) extern void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float, float, float);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN7CGfxEnv10MaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_CGfxEnv_MaterialCB(const void *, int, void **, void *);
UVRIA_JOGO(_ZN7CGfxEnv10ConstantCBEPK12CXGSMatLibIDS2_R15CShaderRegisterPv) extern void uvria_CGfxEnv_ConstantCB(const void *, const void *, void *, void *);
UVRIA_JOGO(_ZN7CGfxEnv13RenderStateCBEPK12CXGSMatLibID18EMatLibRenderStateRjPv) extern void uvria_CGfxEnv_RenderStateCB(const void *, int, uint32_t *, void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *, int, void **, void *), void (*)(const void *, const void *, void *, void *), void (*)(const void *, int, uint32_t *, void *), uvria_TexturasSecao_3 *);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Constante4_3 *valor, uint32_t quantos);
UVRIA_JOGO(_ZN9CXGSModel17SetOverrideShaderEi) extern void uvria_CXGSModel_SetOverrideShader(uvria_MalhasEnv_3 *este, int shader);
UVRIA_JOGO(_ZN9CXGSModel14RenderMaterialEP12CXGSMatrix32fi) extern void uvria_CXGSModel_RenderMaterial(uvria_MalhasEnv_3 *este, const uvria_CXGSMatrix32 *matriz, float lod, int32_t material);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);

static void junta_ponto(uvria_CaixaSecao_3 *caixa, const uvria_CXGSVector32 *p)
{
    if (p->x < caixa->minimo.x) caixa->minimo.x = p->x;
    if (p->y < caixa->minimo.y) caixa->minimo.y = p->y;
    if (p->z < caixa->minimo.z) caixa->minimo.z = p->z;
    if (p->x > caixa->maximo.x) caixa->maximo.x = p->x;
    if (p->y > caixa->maximo.y) caixa->maximo.y = p->y;
    if (p->z > caixa->maximo.z) caixa->maximo.z = p->z;
}

/* Fora da vista, ou com a câmera dentro dela, a seção não aparece. */
static bool secao_visivel(const uvria_ModeloEnv_3 *modelo, int32_t secao)
{
    uvria_CXGSVector32 minimo, maximo, olho;
    uvria_CaixaSecao_3 caixa;
    uvria_TEnvModel_GetBounds(modelo, secao, &minimo, &maximo, true);
    caixa.pronta = true;
    caixa.minimo = (uvria_CXGSVector32){ UVRIA_LONGE, UVRIA_LONGE, UVRIA_LONGE };
    caixa.maximo = (uvria_CXGSVector32){ -UVRIA_LONGE, -UVRIA_LONGE, -UVRIA_LONGE };
    junta_ponto(&caixa, &minimo);
    junta_ponto(&caixa, &maximo);
    if (uvria_CXGSCamera_IsAABBInFrustum_Precise(&caixa, NULL) != 1) return false;
    uvria_CXGSCamera_GetPosition(&olho);
    return olho.x < minimo.x || olho.x > maximo.x || olho.z < minimo.z || olho.z > maximo.z;
}

static uvria_CXGSMatrix32 matriz_da_secao(int32_t secao)
{
    static const uvria_TransformaSecao_3 SECOES[UVRIA_SECOES] = {
        {0, 1}, {0, 1}, {0, -1}, {3.1415927410125732f, 1}, {3.1415927410125732f, 1}, {3.1415927410125732f, 1}, {3.1415927410125732f, -1}, {0, 1}, {0, 1}, {0, 1},
    };
    uvria_CXGSMatrix32 matriz = uvria_MakeScaleMatrix32_eixos(SECOES[secao].escala_x, 1.0f, 1.0f);
    uvria_CXGSMatrix32 giro = uvria_MakeYRotationMatrix32(SECOES[secao].angulo);
    uvria_MatrixMultiply32(&matriz, &giro, &matriz);
    if (secao < UVRIA_SECOES_CAMPO) matriz.m[3][1] = uvria_CGfxEnv_animacoes[secao].deslocamento;
    return matriz;
}

static void escolhe_decoracao(uvria_TexturasSecao_3 *texturas, int32_t secao)
{
    uvria_CXGSTexture **disponiveis = uvria_CGfxEnv_ms_pStadiumDressingTexture;
    int32_t qual = uvria_CGfxEnv_estadio.torcida_visitante[secao];
    if ((secao & ~4) == 2) qual += 2;                               /* seções espelhadas usam a textura invertida */
    texturas->decoracao = texturas->decoracao_1 = disponiveis[qual];
    if (secao >= UVRIA_SECOES_CAMPO || !uvria_CGfxCrowd_m_pStand[secao] || uvria_CGfxCrowd_m_pStand[secao]->dividida != 1) return;
    if (secao == 7) texturas->decoracao = disponiveis[qual ^ 1];
    else texturas->decoracao_1 = disponiveis[qual ^ 1];
}

static void desenha_material(const uvria_ModeloEnv_3 *modelo, const uvria_CXGSMatrix32 *matriz, const char *nome)
{
    uvria_MalhasEnv_3 *malhas = modelo->modelo;
    uvria_CXGSModel_RenderMaterial(malhas, matriz, -1.0f, (int32_t)uvria_XGSHash(nome));
}

static void desenha_de_uma_cor(const uvria_ModeloEnv_3 *modelo, const uvria_CXGSMatrix32 *matriz, uint32_t cor)
{
    static const char *const MATERIAIS[3] = { "Stadium_default", "stadium_seating", "stadium_dressing" };
    uvria_Constante4_3 tinta = { (float)(cor >> 16 & 0xff) / 255.0f, (float)(cor >> 8 & 0xff) / 255.0f, (float)(cor & 0xff) / 255.0f, (float)(cor >> 24) / 255.0f };
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_DIFUSA, &tinta, 1);
    uvria_g_vMaterialAmbient.x = tinta.x, uvria_g_vMaterialAmbient.y = tinta.y, uvria_g_vMaterialAmbient.z = tinta.z;
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_AMBIENTE, &uvria_g_vMaterialAmbient, 1);
    uvria_XGSSetShaderConstant(UVRIA_CONSTANTE_BRILHO, &tinta, 1);
    for (int32_t i = 0; i < 3; i++) {
        uvria_CXGSModel_SetOverrideShader(modelo->modelo, uvria_g_iXGS3DVertexShaderIndex);
        desenha_material(modelo, matriz, MATERIAIS[i]);
    }
}

static void desenha_normal(const uvria_ModeloEnv_3 *modelo, const uvria_CXGSMatrix32 *matriz)
{
    static const char *const DECORACOES[2] = { "Stadium_dressing", "Stadium_dressing_1" };
    desenha_material(modelo, matriz, "Stadium_default");
    desenha_material(modelo, matriz, "stadium_seating");
    for (int32_t i = 0; i < modelo->materiais_decorados; i++) desenha_material(modelo, matriz, DECORACOES[i]);
    desenha_material(modelo, matriz, "stadium_alpha");
}

/* _ZN7CGfxEnv20StadiumElementRenderEibj @00168c68

 *        uvria_TEnvModel_GetBounds.minimo.x=-60.0..0.0 uvria_TEnvModel_GetBounds.maximo.x=0.0..60.0 uvria_TEnvModel_GetBounds.minimo.z=-60.0..0.0 uvria_TEnvModel_GetBounds.maximo.z=0.0..60.0 uvria_CXGSCamera_GetPosition.posicao.x=-70.0..70.0 uvria_CXGSCamera_GetPosition.posicao.z=-70.0..70.0 */
void uvria_CGfxEnv_StadiumElementRender(int32_t secao, bool uma_cor, uint32_t cor)
{
    int32_t qual = uvria_CGfxEnv_estadio.modelo[secao];
    if (qual < 0) return;
    uvria_ModeloEnv_3 *modelo = &uvria_CGfxEnv_modelos[qual];
    if (secao < UVRIA_SECOES_CAMPO && !secao_visivel(modelo, secao)) return;
    uvria_CXGSMatrix32 matriz = matriz_da_secao(secao);
    modelo->cor = (secao | 4) == 6 ? 1 : 2;                         /* a face que some: a seção espelhada inverte */
    escolhe_decoracao(&modelo->texturas, secao);
    modelo->secao = (uint8_t)secao;
    uvria_CXGSMatLib_SetCallbacks(uvria_CGfxEnv_MaterialCB, uvria_CGfxEnv_ConstantCB, uvria_CGfxEnv_RenderStateCB, &modelo->texturas);
    if (uma_cor) desenha_de_uma_cor(modelo, &matriz, cor);
    else desenha_normal(modelo, &matriz);
}
