/* Partículas dos menus: preparo, passo de cada quadro e fogos de artifício. */
#include "uvria_GFXAID.h"
#include "uvria_Particula_15.h"

typedef struct { bool ativa, iniciando; uint8_t desconhecido_2[0x1a]; } uvria_Compra_VIP_15;
typedef struct { uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)]; bool comecou; } uvria_Jogo_das_particulas_15;
enum { PARTICULAS = 256, PARTICULAS_POR_FOGO = 48, TIPO_EMPURRADO = 8 };

UVRIA_JOGO(_ZN10CFEEffects13ms_tParticlesE) extern uvria_Particula_15 uvria_CFEEffects_ms_tParticles[PARTICULAS];
UVRIA_JOGO(_ZN10CFEEffects19ms_tVIPPurchaseAnimE) extern uvria_Compra_VIP_15 uvria_CFEEffects_ms_tVIPPurchaseAnim;
UVRIA_JOGO(tGame) extern uvria_Jogo_das_particulas_15 uvria_tGame;
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *este, const uvria_ConfigListaIndicador *config);
UVRIA_JOGO(_Z16SNDGAME_Shutdownb) extern void uvria_SNDGAME_Shutdown(bool narracao);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int n);
UVRIA_JOGO(_Z16SYS_RandomMinMaxii) extern int uvria_SYS_RandomMinMax(int minimo, int maximo);
UVRIA_JOGO(_Z17SYS_RandomMinMaxfff) extern float uvria_SYS_RandomMinMaxf(float minimo, float maximo);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern void *uvria_CXGSTexLoadOptions_cria(void *este);

/* _ZN10CFEEffects15ParticleProcessEv @001c48b8 : a lista de zeros é para sair, às vezes, com as 256 apagadas
*/
void uvria_CFEEffects_ParticleProcess(void)
{
    static const float gravidade[] = { 0.06f, 0.0f, 0.0f, 0.18f, 0.0f, 0.06f, 0.1f, 0.0f, 0.0f };
    bool alguma = false;
    for (int32_t i = 0; i < PARTICULAS; ++i) {
        uvria_Particula_15 *p = &uvria_CFEEffects_ms_tParticles[i];
        if (!p->ativo) continue;
        if (p->ativo > 0) --p->ativo;
        p->posicao.x += p->velocidade.x;
        p->posicao.y += p->velocidade.y;
        p->posicao.z += p->velocidade.z;
        if (p->tipo == TIPO_EMPURRADO) {
            p->posicao.x += p->empurrao.x;
            p->posicao.y += p->empurrao.y;
            p->posicao.z += p->empurrao.z;
        }
        p->angulo += p->giro;
        const float giro = p->giro + p->aceleracao_giro, largura = p->largura - p->encolhe, altura = p->altura - p->encolhe;
        p->giro = giro > 0.0f ? giro : 0.0f;
        p->largura = largura > 0.0f ? largura : 0.0f;
        p->altura = altura > 0.0f ? altura : 0.0f;
        if (p->largura == 0.0f && p->altura == 0.0f) p->ativo = 0;
        p->velocidade.y += gravidade[p->tipo];
        alguma = true;
    }
    if (!uvria_CFEEffects_ms_tVIPPurchaseAnim.iniciando || alguma || uvria_tGame.comecou) return;
    uvria_CFEEffects_ms_tVIPPurchaseAnim.iniciando = false;     /* a última partícula da compra sumiu */
    uvria_SNDGAME_Shutdown(1);
}

/* clareia um canal da cor na direção do branco */
static uint32_t clareia(uint32_t canal, uint32_t quanto)
{
    return canal + quanto * ((canal & 0xff) ^ 0xff) / 255;
}

/* _ZN10CFEEffects21InitFireworkAnimationEffj @001c69dc
*/
void uvria_CFEEffects_InitFireworkAnimation(float x, float y, uint32_t cor)
{
    uvria_SNDFE_PlaySFX(uvria_XSYS_RandomNoSync(2) ? 11 : 21, 1.0f);
    for (int32_t n = 0; n < PARTICULAS_POR_FOGO; ++n) {
        const float dx = (float)uvria_SYS_RandomMinMax(-80, 80), dy = (float)uvria_SYS_RandomMinMax(-80, 80);
        const float inverso = 1.0f / __builtin_sqrtf(dx * dx + dy * dy + 0.0f);
        const float velocidade = uvria_SYS_RandomMinMaxf(1.2f, 2.5f);
        const uint32_t brilho = (uint32_t)uvria_SYS_RandomMinMax(0, 255);
        const float giro = uvria_SYS_RandomMinMaxf(-0.2f, 0.2f), tamanho = uvria_SYS_RandomMinMaxf(1.0f, 1.8f);
        const int32_t vida = uvria_SYS_RandomMinMax(32, 48);
        uvria_Particula_15 *p = uvria_CFEEffects_ms_tParticles, *fim = p + PARTICULAS;
        while (p < fim && p->ativo) ++p;
        if (p == fim) continue;
        p->tipo = (uint32_t)(n / 2 % 2 + 1);
        p->posicao = (uvria_CXGSVector32){ x, y, 0.0f };
        p->velocidade = (uvria_CXGSVector32){ dx * inverso * velocidade, dy * inverso * velocidade, inverso * 0.0f * velocidade };
        p->aceleracao = (uvria_CXGSVector32){ 0.0f, 0.0f, 1.0f };
        p->rotacao = (uvria_CXGSVector32){ 0.0f, 0.0f, 0.0f };
        p->ativo = p->vida = vida;
        p->tamanho = p->largura = p->altura = tamanho;
        p->encolhe = 1.0f / (float)vida;
        p->giro = giro;
        p->aceleracao_giro = p->angulo = 0.0f;
        p->cor = clareia(cor >> 16, brilho) << 16 | clareia(cor >> 8 & 0xff, brilho) << 8 | clareia(cor & 0xff, brilho) | 0xff000000;
    }
}

UVRIA_JOGO(_ZN10CFEEffects14ms_pVertexListE) extern uvria_CXGSVertexList *uvria_CFEEffects_ms_pVertexList;
UVRIA_JOGO(_ZN10CFEEffects22ms_pVertexListAdvancedE) extern uvria_CXGSVertexList *uvria_CFEEffects_ms_pVertexListAdvanced;
UVRIA_JOGO(_ZN10CFEEffects18ms_tRectTraceAnimsE) extern uint8_t uvria_CFEEffects_ms_tRectTraceAnims[0x300];
UVRIA_JOGO(_ZN10CFEEffects22ms_tStaticTwinkleAnimsE) extern uint8_t uvria_CFEEffects_ms_tStaticTwinkleAnims[0x160];
UVRIA_JOGO(_ZN10CFEEffects24ms_tHorizontalPulseAnimsE) extern uint8_t uvria_CFEEffects_ms_tHorizontalPulseAnims[0x140];
UVRIA_JOGO(_ZN10CFEEffects16ms_fXScaleAdjustE) extern float uvria_CFEEffects_ms_fXScaleAdjust;
UVRIA_JOGO(_ZN10CFEEffects16ms_fYScaleAdjustE) extern float uvria_CFEEffects_ms_fYScaleAdjust;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;

static uvria_CXGSVertexList *cria_lista(const uvria_ConfigListaIndicador *config)
{
    uvria_CXGSVertexList *lista = uvria_novo(sizeof *lista, 0, 0);
    return uvria_CXGSVertexList_cria(lista, config);
}

/* _ZN10CFEEffects4InitEv @001c4590
*/
void uvria_CFEEffects_Init(void)
{
    uvria_ConfigListaIndicador config;
    config.primitiva = config.cor = 4;
    config.formato = config.modo_buffer = 3;
    config.modo_uv = 2;
    config.normal = config.opcoes = config.mistura = config.tipos = config.total_auxiliares = 0;
    config.escala = 1.0f;
    config.capacidade = 0x600;
    memset(config.parametros, 0, sizeof config.parametros);
    config.parametros[4] = 0; config.parametros[5] = 0;
    uvria_CXGSTexLoadOptions_cria(&config.tex);
    config.id_material = -1;
    uvria_MaterialIndicador material = { .shader = "basic_additive_advanced_col_cb_nocull" };
    config.material = &material;
    uvria_CFEEffects_ms_pVertexListAdvanced = cria_lista(&config);
    strcpy(material.shader, "basic_col_cb_nobfc");
    uvria_CFEEffects_ms_pVertexList = cria_lista(&config);
    memset(uvria_CFEEffects_ms_tParticles, 0, sizeof uvria_CFEEffects_ms_tParticles);
    memset(uvria_CFEEffects_ms_tRectTraceAnims, 0, sizeof uvria_CFEEffects_ms_tRectTraceAnims);
    memset(uvria_CFEEffects_ms_tStaticTwinkleAnims, 0, sizeof uvria_CFEEffects_ms_tStaticTwinkleAnims);
    memset(uvria_CFEEffects_ms_tHorizontalPulseAnims, 0, sizeof uvria_CFEEffects_ms_tHorizontalPulseAnims);
    uvria_CFEEffects_ms_fXScaleAdjust = uvria_CContext_s_fHardwareWidth / uvria_CContext_s_fViewportWidth;
    uvria_CFEEffects_ms_fYScaleAdjust = uvria_CContext_s_fHardwareHeight / uvria_CContext_s_fViewportHeight;
}
