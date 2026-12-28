/* Organização e transição dos painéis: segunda frente. */
#include "uvria_CFEPanel.h"

UVRIA_JOGO(_ZN12CFEComponent16s_eTransitionDirE) extern int32_t uvria_CFEComponent_s_eTransitionDir;
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float t, float inicio, float fim, float a, float b);
UVRIA_JOGO(_ZN12CFEComponent10GetXOffsetEv) extern float uvria_CFEComponent_GetXOffset(uvria_CFEComponent *este);

/* _ZN8CFEPanel10GetXOffsetEv @001f88bc
*/
float uvria_CFEPanel_GetXOffset(uvria_CFEPanel *este)
{
    float deslocamento = 0.0f;
    int32_t direcao = uvria_CFEComponent_s_eTransitionDir;
    if (direcao == 1 || direcao == 2) {
        float largura = uvria_CContext_s_fViewportWidth;
        if (direcao == 1) largura = -largura;
        deslocamento = uvria_XMATH_InterpolateClampFloat(uvria_CFEComponent_s_fTransitionTime, 0.0f, 1.0f, 0.0f, largura);
    }
    return deslocamento + uvria_CFEComponent_GetXOffset(&este->peca);
}

typedef struct {
    uvria_CFEComponent peca;
    uint32_t opcoes;
    int32_t mascara_inicial;
    uvria_CFEComponent *itens[32];
    int32_t total;
    int32_t numero_colunas, primeira_coluna;
    int32_t ordem_primeira_coluna, aberto[3], mascara_colunas;
    float peso_altura;
    uvria_letra *titulo;
    bool vip, flag_155;
    uint8_t desconhecido_156[2];
    int32_t contador;
    uint32_t quadro;
    uint32_t desconhecido_160;
    void *contorno;
    uvria_Particula_painel *particulas[2];
    void *brilhos[2];
} uvria_CFEPanel_2;
UVRIA_LAYOUT32(uvria_CFEPanel_2, itens, 0xac);
UVRIA_LAYOUT32(uvria_CFEPanel_2, numero_colunas, 0x130);
UVRIA_LAYOUT32(uvria_CFEPanel_2, contador, 0x158);
UVRIA_LAYOUT32(uvria_CFEPanel_2, contorno, 0x164);
UVRIA_JOGO(_ZTV8CFEPanel) extern const void *const uvria_vt_CFEPanel[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int32_t uvria_XSYS_RandomNoSync(int32_t limite);

/* _ZN8CFEPanelC2Ev @001f7b14 */
uvria_CFEPanel_2 *uvria_CFEPanel_cria(uvria_CFEPanel_2 *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEPanel + 2);
    este->titulo = NULL;
    este->opcoes = 0;
    este->vip = false;
    este->flag_155 = false;
    for (int i=0; i<32; i++) este->itens[i] = NULL;
    este->total = 0;
    este->numero_colunas = 0;
    este->desconhecido_160 = 0;
    este->contorno = NULL;
    este->particulas[0] = este->particulas[1] = NULL;
    uvria_CFEComponent_SetPosition(&este->peca, 0, 0, 0, NULL);
    uvria_CFEComponent_SetDrawDimensions(&este->peca, 10, 10);
    uvria_CFEComponent_SetTouchDimensions(&este->peca, 10, 10);
    este->aberto[0] = este->aberto[1] = este->aberto[2] = este->ordem_primeira_coluna = -1;
    este->mascara_inicial = 15;
    este->quadro = 0;
    este->contador = uvria_XSYS_RandomNoSync(500) + 100;
    return este;
}

UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);

/* _ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb @001f80e4
*/
void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_CFEComponent *componente, float x, float y, int32_t ancora, bool largura, bool altura)
{
    uvria_TRect desenho = uvria_CFEComponent_GetDrawRect(&este->peca);
    este->itens[este->total] = (uvria_CFEComponent_painel *)componente;
    uvria_CFEComponent_SetPosition(componente, x == 0 ? 1 : x, y == 0 ? 1 : y, ancora, este);
    if (largura) componente->vt->SetW(componente, desenho.largura - 2.0f);
    if (altura) componente->vt->SetH(componente, desenho.altura - 2.0f);
    este->total++;
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);

/* _ZN8CFEPanel5SetupEiib @001f7e24
*/
int32_t uvria_CFEPanel_Setup(uvria_CFEPanel_2 *este, int32_t y, int32_t altura, bool refazer)
{
    if ((float)altura > uvria_CFEComponent_GetDrawH(&este->peca) && este->numero_colunas > 0 && !refazer) {
        altura = (int32_t)uvria_CFEComponent_GetDrawH(&este->peca);
        y = (int32_t)uvria_CFEComponent_GetDrawY(&este->peca);
    }
    este->numero_colunas = 0;
    for (int i=0; i<4; ++i) {
        if ((este->mascara_colunas & (1 << i)) == 0) continue;
        if (este->numero_colunas == 0) este->primeira_coluna = i;
        este->numero_colunas++;
    }
    float vp = uvria_CContext_s_fViewportWidth;
    int32_t coluna = este->primeira_coluna;
    int32_t passo = (int32_t)((vp - 10.0f)*0.25f);
    float espaco = (float)(coluna + 1);
    int32_t x = (int32_t)(espaco + espaco + (float)(passo * coluna));
    uvria_CFEComponent_SetPosition(&este->peca, (float)x, (float)y, 0, NULL);
    int32_t larg = passo * este->numero_colunas;
    if (este->numero_colunas + coluna >= 4) larg += (int32_t)(vp - ((float)(4 * passo) + 10.0f));
    float meio = (float)(este->numero_colunas - 1);
    float w = (float)(int32_t)(meio+meio+(float)larg);
    uvria_CFEComponent_SetDrawDimensions(&este->peca, w, (float)altura);
    uvria_CFEComponent_SetTouchDimensions(&este->peca, w, (float)altura);
    return 0;
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float escala);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *formato,...);

