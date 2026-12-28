/* Pós-processamento: criação dos alvos e dos filtros pedidos na preparação. */
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSMaterial.h"
#include "uvria_CXGSMaterialManager.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_COR_RGB8 0x8363
#define UVRIA_COR_RGBA4 0x8033
typedef struct { uintptr_t desconhecido_0; } uvria_AlvoTextura_3;
typedef struct { uvria_AlvoTextura_3 *rtt; void *textura; int32_t largura, altura; bool externo; uint8_t desconhecido_11[3]; } uvria_PassePost_3;
UVRIA_TAMANHO32(uvria_PassePost_3, 0x14);
typedef struct {                    /* CGfxPostProcessSetup */
    float escala_x, escala_y;
    bool profundidade_principal, bloom; uint8_t desconhecido_0a[2];
    float passo_bloom, escala_bloom;
    bool foco; uint8_t desconhecido_15[3];
    float escala_profundidade, escala_foco, passo_foco;                                     /* 0x18 */
    bool nevoa; uint8_t desconhecido_25[3];
} uvria_PreparoPost_3;
UVRIA_TAMANHO_FIXO(uvria_PreparoPost_3, 0x28);
typedef struct {
    uvria_PreparoPost_3 preparo;
    uvria_PassePost_3 principal, linear, foco_a, foco_b, bloom_a, bloom_b;                  /* 0x28 */
    int32_t material_profundidade, filtro_depuracao;                                        /* 0xa0 */
    float perto, longe;
    int32_t filtro_borra, filtro_foco, filtro_brilho, filtro_bloom, filtro_foco_bloom, filtro_nevoa;
    float bloom_ganho, bloom_limiar;                                                        /* 0xc8 */
    bool habilita_foco; uint8_t desconhecido_d1[3];
    float foco_inicio, foco_fim, foco_intensidade;
    bool habilita_nevoa; uint8_t desconhecido_e1[3];
    float nevoa_inicio, nevoa_fim, nevoa_densidade; uint32_t nevoa_cor;                     /* 0xe4 */
    float constantes[3][4]; void *texturas[4];
} uvria_Post_3;
UVRIA_LAYOUT32(uvria_Post_3, material_profundidade, 0xa0);
UVRIA_LAYOUT32(uvria_Post_3, filtro_borra, 0xb0);
UVRIA_LAYOUT32(uvria_Post_3, nevoa_inicio, 0xe4);
UVRIA_TAMANHO32(uvria_Post_3, 0x134);
typedef struct { uint8_t parametros[0x11e]; char nome[64]; uint8_t fim[10]; } uvria_DadosShader_3;
UVRIA_TAMANHO32(uvria_DadosShader_3, 0x168);
typedef struct { uint32_t cabecalho; uvria_OpcoesTextura opcoes; uvria_PreparacaoMaterial preparacao; } uvria_OpcoesShader_3;
UVRIA_LAYOUT32(uvria_OpcoesShader_3, preparacao, 0x24);

UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesShader_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(XGS_pMtlL) extern uvria_CXGSMaterialManager *uvria_XGS_pMtlL;
UVRIA_JOGO(_Z18FTS2D_CreateShaderPKc) extern int32_t uvria_FTS2D_CreateShader(const char *nome);
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(uvria_AlvoTextura_3 **alvo, int formato, int largura, int altura, unsigned quantas, int bits_profundidade, int modo);
UVRIA_JOGO(_ZN12CXGSMaterialC2EPK9TMaterial) extern void uvria_CXGSMaterial_cria_de(uvria_Material *destino, const uvria_DadosShader_3 *origem);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern uvria_Material *uvria_CXGSMaterial_destroi(uvria_Material *material);
UVRIA_JOGO(_ZN19CXGSMaterialManager11AddMaterialEPK12CXGSMaterialbRK16CXGSMatSetupData) extern uint16_t uvria_CXGSMaterialManager_AddMaterial(uvria_CXGSMaterialManager *gerente, const uvria_Material *material, bool copiar, const uvria_PreparacaoMaterial *preparo);
UVRIA_JOGO(_ZN19CXGSRenderToTexture10GetTextureEv) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_GetTexture(uvria_AlvoTextura_3 *);
UVRIA_JOGO(_ZN11CXGSTexture8AddFlagsEi) extern void uvria_CXGSTexture_AddFlags(uvria_CXGSTexture *, int novas);

/* O tamanho sobe para um múltiplo de 32. */
static void mede_passe(uvria_PassePost_3 *passe, float escala_x, float escala_y)
{
    passe->largura = (int32_t)(escala_x * uvria_CContext_s_fHardwareWidth + 31.0f) & ~31;
    passe->altura = (int32_t)(escala_y * uvria_CContext_s_fHardwareHeight + 31.0f) & ~31;
}

static void cria_alvo(uvria_PassePost_3 *passe, int32_t formato, int32_t bits_profundidade, int32_t modo)
{
    uvria_CResourceManager_CreateRenderToTexture(&passe->rtt, formato, passe->largura, passe->altura, 1, bits_profundidade, modo);
}

static void cria_reduzido(uvria_PassePost_3 *passe, const uvria_PreparoPost_3 *preparo, float escala)
{
    mede_passe(passe, escala * preparo->escala_x, escala * preparo->escala_y);
    cria_alvo(passe, UVRIA_COR_RGB8, 0, 0);
}

static int32_t cria_material_profundidade(uvria_Post_3 *este)
{
    uvria_DadosShader_3 dado = {0};
    strcpy(dado.nome, "linear_depth_pass");
    uvria_Material material;
    uvria_CXGSMaterial_cria_de(&material, &dado);
    material.formato |= 1;
    uvria_OpcoesShader_3 *globais = &uvria_g_tGlobalTexLoadOptions;
    globais->preparacao.opcoes = globais->opcoes;
    globais->preparacao.desconhecido_10 = 0;
    int32_t qual = uvria_CXGSMaterialManager_AddMaterial(uvria_XGS_pMtlL, &material, true, &globais->preparacao);
    este->filtro_depuracao = uvria_FTS2D_CreateShader("2d_debugdepth");
    uvria_CXGSMaterial_destroi(&material);
    return qual;
}

static void cria_bloom(uvria_Post_3 *este)
{
    cria_reduzido(&este->bloom_a, &este->preparo, este->preparo.escala_bloom);
    if (este->preparo.foco && este->bloom_a.largura == este->foco_b.largura && este->bloom_a.altura == este->foco_b.altura) {
        este->bloom_b = este->foco_b;
        este->bloom_b.externo = true;
    } else {
        este->bloom_b.largura = este->bloom_a.largura;
        este->bloom_b.altura = este->bloom_a.altura;
        cria_alvo(&este->bloom_b, UVRIA_COR_RGB8, 0, 0);
    }
    este->filtro_brilho = uvria_FTS2D_CreateShader("2d_bloomthreshold");
    este->filtro_bloom = uvria_FTS2D_CreateShader("2d_bloom");
}

static void valores_iniciais(uvria_Post_3 *este)
{
    memset(&este->principal, 0, 6 * sizeof este->principal);
    este->material_profundidade = -1;
    este->bloom_ganho = 0.0f;
    este->bloom_limiar = 1.0f;
    este->habilita_foco = false;
    este->foco_inicio = este->foco_fim = este->foco_intensidade = 0.0f;
    este->habilita_nevoa = false;
    este->nevoa_inicio = 0.0f;
    este->nevoa_fim = 100.0f;
    este->nevoa_densidade = 1.0f;
    este->nevoa_cor = 0xff808080u;
    memset(este->constantes, 0, sizeof este->constantes);
    memset(este->texturas, 0, sizeof este->texturas);
}

static void prende_bordas(const uvria_PassePost_3 *passe)
{
    if (passe->rtt && !passe->externo && uvria_CXGSRenderToTexture_GetTexture(passe->rtt)) uvria_CXGSTexture_AddFlags(uvria_CXGSRenderToTexture_GetTexture(passe->rtt), 3);
}

/* _ZN15CGfxPostProcessC1ERK20CGfxPostProcessSetup @001888d0
*/
uvria_Post_3 *uvria_CGfxPostProcess_cria(uvria_Post_3 *este, const uvria_PreparoPost_3 *preparo)
{
    este->preparo = *preparo;
    valores_iniciais(este);
    const uvria_PreparoPost_3 *p = &este->preparo;
    bool linear = p->foco || p->nevoa;
    if (p->escala_x != 1.0f || p->escala_y != 1.0f || p->bloom || p->foco || (linear && p->profundidade_principal)) {
        int32_t modo = 0;
        if (linear && p->profundidade_principal) {
            este->filtro_depuracao = uvria_FTS2D_CreateShader("2d_debugzbuffer");
            modo = 2;
        }
        mede_passe(&este->principal, p->escala_x, p->escala_y);
        cria_alvo(&este->principal, UVRIA_COR_RGB8, 32, modo);
    }
    if (linear && !p->profundidade_principal) {
        mede_passe(&este->linear, p->escala_profundidade * p->escala_x, p->escala_profundidade * p->escala_y);
        cria_alvo(&este->linear, UVRIA_COR_RGBA4, 32, 0);
        este->material_profundidade = cria_material_profundidade(este);
    }
    if (p->foco) {
        cria_reduzido(&este->foco_a, p, p->escala_foco);
        este->foco_b.largura = este->foco_a.largura;
        este->foco_b.altura = este->foco_a.altura;
        cria_alvo(&este->foco_b, UVRIA_COR_RGB8, 0, 0);
        este->filtro_foco = uvria_FTS2D_CreateShader(p->profundidade_principal ? "2d_dofz" : "2d_dof");
    }
    if (p->bloom) cria_bloom(este);
    if (p->bloom || p->foco) este->filtro_borra = uvria_FTS2D_CreateShader("2d_gaussian");
    if (p->bloom && p->foco) este->filtro_foco_bloom = uvria_FTS2D_CreateShader(p->profundidade_principal ? "2d_dofbloomz" : "2d_dofbloom");
    if (p->nevoa) este->filtro_nevoa = uvria_FTS2D_CreateShader(p->profundidade_principal ? "2d_depthfogz" : "2d_depthfog");
    prende_bordas(&este->principal);
    prende_bordas(&este->linear);
    prende_bordas(&este->foco_a);
    prende_bordas(&este->foco_b);
    prende_bordas(&este->bloom_a);
    prende_bordas(&este->bloom_b);
    return este;
}
