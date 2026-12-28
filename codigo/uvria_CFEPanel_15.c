/* Painel: faixa do título por cima do conteúdo e brilho do botão de ganhar créditos. */
#include "uvria_CFEPanel_15.h"

enum { PAINEL_CREDITOS = 2, PARTICULA_DE_CANTO = 4 };
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern void *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN10CFEEffects11ParticleAddE11EFEParticleP12CXGSVector32S2_S2_iffjfffS2_f) extern uvria_Particula_15 *uvria_CFEEffects_ParticleAdd(uint32_t tipo, const uvria_CXGSVector32 *posicao, const uvria_CXGSVector32 *velocidade, const uvria_CXGSVector32 *aceleracao, int32_t vida, float tamanho, float variacao, uint32_t cor, float angulo, float giro, float encolhe, const uvria_CXGSVector32 *rotacao, float aceleracao_giro);
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern uvria_Contorno_do_painel_15 *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *area, bool horizontal, bool inverter, float passo, int32_t intervalo, bool repetir);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator8GetFloatEff) extern float uvria_CXGSRandomNumberGenerator_GetFloat(void *este, float minimo, float maximo);
UVRIA_JOGO(_ZN10CFEEffects17InitStaticTwinkleEffffiii) extern void *uvria_CFEEffects_InitStaticTwinkle(float x, float y, float a, float b, int32_t c, int32_t d, int32_t e);
UVRIA_JOGO(_ZN8CFEPanel19FreeCreditParticlesEv) extern void uvria_CFEPanel_FreeCreditParticles(void *este);
UVRIA_JOGO(_ZN12CFEComponent15GetDrawPositionERfS0_) extern void uvria_CFEComponent_GetDrawPosition(void *este, float *x, float *y);
UVRIA_JOGO(_ZN12CFEComponent17GetDrawDimensionsERfS0_) extern void uvria_CFEComponent_GetDrawDimensions(const void *este, float *largura, float *altura);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int n);

/* _ZN8CFEPanel16RenderForegroundEv @001f8640
*/
void uvria_CFEPanel_RenderForeground(uvria_CFEPanel_15 *este)
{
    const float x = uvria_CFEComponent_GetDrawX(&este->peca), w = uvria_CFEComponent_GetDrawW(&este->peca);
    const float y = uvria_CFEComponent_GetDrawY(&este->peca), h = uvria_CFEComponent_GetDrawH(&este->peca);
    if (este->bloqueado) uvria_FTS2D_DrawRectCol(x + 1.0f, y + 1.0f, w - 2.0f, h - 2.0f, 0x66000000);
    if (!este->titulo) return;
    uvria_FESU_SetFont(2);
    if (uvria_XGSFont_GetUnicodeTextDimensions(este->titulo).x > w) uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_FTS2D_DrawRectCol(x + 1.0f, y + 1.0f, w - 2.0f, 19.0f, 0xffe6293b);
    uvria_FESU_SetFontScaleForWidth(este->titulo, (int32_t)(w - 6.0f), -1.0f);
    const float h_texto = uvria_XGSFont_GetUnicodeTextDimensions(este->titulo).y;
    uvria_XGSFont_PrintfUnicode(x + w * 0.5f, y + (20.0f - h_texto) * 0.5f, u"%s", este->titulo);
}

static uvria_Particula_15 *particula_de_canto(float x, float y)
{
    const uvria_CXGSVector32 posicao = { x, y, 10.0f }, parada = { 0.0f, 0.0f, 0.0f };
    return uvria_CFEEffects_ParticleAdd(PARTICULA_DE_CANTO, &posicao, &parada, NULL, -1, 1.0f, 1.0f, 0xffffffff, 0.0f, 0.0f, 0.0f, NULL, 0.0f);
}

/* o canto gira depressa, vai parando, e ganha um brilho em cima */
static void *acende_canto(uvria_Particula_15 *canto)
{
    canto->aceleracao = (uvria_CXGSVector32){ 0.0f, 1.0f, 0.0f };
    canto->giro = 0.7f;
    canto->aceleracao_giro = -0.007f;
    const float altura = uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG, -0.2f, 0.2f);
    return uvria_CFEEffects_InitStaticTwinkle(canto->posicao.x, canto->posicao.y, 6.0f, altura, 48, -1, -1);
}

static bool contorno_andando(const uvria_CFEPanel_15 *este)
{
    return este->contorno && este->contorno->primeira;
}

/* _ZN8CFEPanel25RenderGetCreditsAnimationEv @001f824c
*/
void uvria_CFEPanel_RenderGetCreditsAnimation(uvria_CFEPanel_15 *este)
{
    if (!(este->opcoes & PAINEL_CREDITOS)) {
        uvria_CFEPanel_FreeCreditParticles(este);
        return;
    }
    uvria_TRect area;
    uvria_CFEComponent_GetDrawPosition(&este->peca, &area.x, &area.y);
    uvria_CFEComponent_GetDrawDimensions(&este->peca, &area.largura, &area.altura);
    if (!este->cantos[0] && !este->cantos[1]) {
        const float y = area.y + area.altura - 11.0f;
        este->cantos[0] = particula_de_canto(area.x + 6.0f, y);
        este->cantos[1] = particula_de_canto(area.x + area.largura - 6.0f, y);
    }
    if (este->quadro++ >= este->espera) {
        este->quadro = 0;
        este->espera = uvria_XSYS_RandomNoSync(500) + 100;
        if (!contorno_andando(este)) {
            este->contorno = uvria_CFEEffects_InitRectTracerAnim(&area, 1, 0, 8.0f, 64, 1);
            for (int32_t i = 0; i < 2; ++i) este->brilhos[i] = acende_canto(este->cantos[i]);
        }
    }
    if (contorno_andando(este)) return;
    este->cantos[0]->angulo = 0.0f;
    este->cantos[1]->angulo = 0.0f;
}
