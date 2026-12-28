/* Desenho e organização dos componentes de um painel de menu. */
#include "uvria_CFEPanel.h"

/* Parte do componente até a flag de visibilidade, ainda sem nome na base. */
struct uvria_CFEComponent_painel {
    const uvria_CFEComponent_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    bool visivel;
};
UVRIA_LAYOUT32(uvria_CFEComponent_painel, visivel, 0x1c);

UVRIA_JOGO(_ZTV8CFEPanel) extern const void *const uvria_vt_CFEPanel[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN10CFEEffects20StopTwinkleAnimationEP18TStaticTwinkleAnim) extern void uvria_CFEEffects_StopTwinkleAnimation(void *brilho);
UVRIA_JOGO(_ZN10CFEEffects23StopRectTracerAnimationEP19TRectangleTraceAnim) extern void uvria_CFEEffects_StopRectTracerAnimation(void *contorno);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_ZN12CFEComponent15GetDrawPositionERfS0_) extern void uvria_CFEComponent_GetDrawPosition(uvria_CFEComponent *este, float *x, float *y);
UVRIA_JOGO(_ZN12CFEComponent17GetDrawDimensionsERfS0_) extern void uvria_CFEComponent_GetDrawDimensions(const uvria_CFEComponent *este, float *largura, float *altura);
UVRIA_JOGO(_Z22FEBU_BlurredBackgroundffffffjj) extern void uvria_FEBU_BlurredBackground(float x, float y, float largura, float altura, float alfa, float desfoque, uint32_t cor1, uint32_t cor2);
UVRIA_JOGO(_Z13FTS2D_DrawBoxffffjf) extern void uvria_FTS2D_DrawBox(float x, float y, float largura, float altura, uint32_t cor, float espessura);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float largura, float altura, uint32_t cor);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;

/* _ZN8CFEPanel19FreeCreditParticlesEv @001f7ca0 : defeito da original: interrompe duas vezes o mesmo contorno. */
void uvria_CFEPanel_FreeCreditParticles(uvria_CFEPanel *este)
{
    for (int i = 0; i < 2; ++i) {
        if (este->particulas[i]) {
            este->particulas[i]->ativo = 0;
            este->particulas[i] = NULL;
        }
        if (este->brilhos[i]) uvria_CFEEffects_StopTwinkleAnimation(este->brilhos[i]);
        if (este->contorno) uvria_CFEEffects_StopRectTracerAnimation(este->contorno);
    }
}

static void libera_titulo(uvria_CFEPanel *este)
{
    if (este->titulo) {
        uvria_apaga_vetor(este->titulo);
        este->titulo = NULL;
    }
}

static void encerra_painel(uvria_CFEPanel *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEPanel + 2);
    for (int i = 0; i < este->total; ++i)
        if (este->itens[i]) este->itens[i] = NULL;
    este->total = 0;
    libera_titulo(este);
    uvria_CFEPanel_FreeCreditParticles(este);
    uvria_CFEComponent_destroi(&este->peca);
}

/* _ZN8CFEPanelD1Ev @001f7c14
*/
uvria_CFEPanel *uvria_CFEPanel_destroi(uvria_CFEPanel *este)
{
    encerra_painel(este);
    return este;
}

/* _ZN8CFEPanelD0Ev @001f7d14
*/
void uvria_CFEPanel_destroi_e_apaga(uvria_CFEPanel *este)
{
    encerra_painel(este);
    uvria_apaga(este);
}

/* _ZN8CFEPanel9SetIntialEiiif @001f7da8
*/
void uvria_CFEPanel_SetIntial(uvria_CFEPanel *este, int32_t mascara, int32_t coluna, int32_t ordem, float altura)
{
    este->mascara_colunas = mascara;
    if (coluna == 0) este->ordem_primeira_coluna = ordem;
    else este->aberto[coluna - 1] = ordem;
    este->peso_altura = altura;
}

/* _ZN8CFEPanel8SetTitleEPKw @001f7dc0
*/
void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este, const uvria_letra *texto)
{
    libera_titulo(este);
    if (!texto) return;
    uint32_t capacidade = (uint32_t)uvria_xstrlen(texto) + 1;
    uint32_t bytes = capacidade * sizeof *este->titulo;
    este->titulo = uvria_novo_vetor(bytes < capacidade ? UINT32_MAX : bytes, 0, 0);
    uvria_FESU_Capitalize(este->titulo, texto, capacidade);
}

/* _ZN8CFEPanel13NullComponentEP12CFEComponent @001f803c : defeito da original: limpa itens[total], atingindo o contador no painel cheio.
*/
void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este, uvria_CFEComponent_painel *item)
{
    for (int i = 0; i < este->total; ++i) {
        if (este->itens[i] != item) continue;
        for (; i < este->total - 1; ++i) este->itens[i] = este->itens[i + 1];
        if (este->total == 32) este->total = 0;
        else este->itens[este->total] = NULL;
        --este->total;
        return;
    }
}

/* _ZN8CFEPanel17NullAllComponentsEv @001f80ac
*/
void uvria_CFEPanel_NullAllComponents(uvria_CFEPanel *este)
{
    if (este->total > 0) memset(este->itens, 0, este->total * sizeof este->itens[0]);
    este->total = 0;
}

/* _ZN8CFEPanel9DrawPanelEv @001f81c0 */
void uvria_CFEPanel_DrawPanel(uvria_CFEPanel *este)
{
    if (este->opcoes & 1) return;
    float x, y, largura, altura;
    uvria_CFEComponent_GetDrawPosition(&este->peca, &x, &y);
    uvria_CFEComponent_GetDrawDimensions(&este->peca, &largura, &altura);
    uvria_FEBU_BlurredBackground(x, y, largura, altura, 1.0f, 0.2f, UINT32_MAX, UINT32_MAX);
    uvria_FTS2D_DrawBox(x, y, largura, altura, 0x78ffffffu, 1.0f);
}

/* _ZN8CFEPanel6RenderEv @001f81bc */
void uvria_CFEPanel_Render(uvria_CFEPanel *este)
{
    uvria_CFEPanel_DrawPanel(este);
}

/* _ZN8CFEPanel15RenderHighlightEf @001f854c */
void uvria_CFEPanel_RenderHighlight(uvria_CFEPanel *este, float alfa)
{
    float x, y, largura, altura;
    uvria_CFEComponent_GetDrawPosition(&este->peca, &x, &y);
    uvria_CFEComponent_GetDrawDimensions(&este->peca, &largura, &altura);
    uint32_t fundo = uvria_XGSColour_AddPercentileAlpha(UINT32_MAX, alfa * 0.2f);
    uvria_FTS2D_DrawRectCol(x, y, largura, altura, fundo);
    uint32_t borda = uvria_XGSColour_AddPercentileAlpha(UINT32_MAX, alfa);
    uvria_FTS2D_DrawBox(x, y, largura, altura, borda, 1.0f);
}

/* _ZN8CFEPanel16RenderComponentsEv @001f85f0
*/
void uvria_CFEPanel_RenderComponents(uvria_CFEPanel *este)
{
    for (int i = 0; i < este->total; ++i) {
        uvria_CFEComponent_painel *item = este->itens[i];
        if (item && item->visivel) item->vt->Render((uvria_CFEComponent *)item);
    }
}

/* _ZN8CFEPanel7ProcessEv @001f87b8 */
int32_t uvria_CFEPanel_Process(uvria_CFEPanel *este)
{
    if (!uvria_CMessageBoxHandler_GetActive()) ++este->quadro;
    return 0;
}

/* _ZN8CFEPanel6SetVipEv @001f87dc */
void uvria_CFEPanel_SetVip(uvria_CFEPanel *este)
{
    este->vip = true;
}

static int32_t largura_coluna(void)
{
    return (int32_t)((uvria_CContext_s_fViewportWidth - 10.0f) * 0.25f);
}

/* _ZN8CFEPanel10GetColumnXEi @001f87e8
*/
int32_t uvria_CFEPanel_GetColumnX(int32_t coluna)
{
    return (int32_t)(2.0f * (coluna + 1) + (float)(largura_coluna() * coluna));
}

/* _ZN8CFEPanel10GetColumnWEi @001f8848
*/
int32_t uvria_CFEPanel_GetColumnW(int32_t coluna)
{
    int32_t largura = largura_coluna();
    if (coluna + 1 >= 4)
        largura += (int32_t)(uvria_CContext_s_fViewportWidth - (largura * 4 + 10.0f));
    return (int32_t)(float)largura;
}
