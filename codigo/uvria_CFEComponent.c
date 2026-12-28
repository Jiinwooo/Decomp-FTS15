/* Peça de menu: posição, tamanho desenhado e área de toque. Todas as telas herdam daqui. */
#include "uvria_CFEComponent.h"

UVRIA_JOGO(_ZTV12CFEComponent) extern const void *const uvria_vt_CFEComponent[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN11CFEScroller12WasScrollingEv) extern bool uvria_CFEScroller_WasScrolling(uvria_CFEScroller *este);
UVRIA_JOGO(_ZN11CFEScroller11IsScrollingEv) extern bool uvria_CFEScroller_IsScrolling(uvria_CFEScroller *este);
UVRIA_JOGO(_ZN12CFEComponent26s_fTransitionTime_InternalE) extern float uvria_CFEComponent_s_fTransitionTime_Internal;
UVRIA_JOGO(_ZN12CFEComponent22s_fTransitionTime_DiffE) extern float uvria_CFEComponent_s_fTransitionTime_Diff;

/* _ZN12CFEComponent8SetDrawXEf @001ddd2c */
void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este, float x)
{
    este->desenho.x = este->desenho_inicial.x = x;
}

/* _ZN12CFEComponent8SetDrawYEf @001ddd38 */
void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este, float y)
{
    este->desenho.y = este->desenho_inicial.y = y;
}

/* _ZN12CFEComponent8SetDrawWEf @001ddd44 */
void uvria_CFEComponent_SetDrawW(uvria_CFEComponent *este, float largura)
{
    este->desenho.largura = este->desenho_inicial.largura = largura;
}

/* _ZN12CFEComponent8SetDrawHEf @001ddd50 */
void uvria_CFEComponent_SetDrawH(uvria_CFEComponent *este, float altura)
{
    este->desenho.altura = este->desenho_inicial.altura = altura;
}

/* _ZN12CFEComponent9SetTouchXEf @001dde48 */
void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este, float x)
{
    este->toque.x = este->toque_inicial.x = x;
}

/* _ZN12CFEComponent9SetTouchYEf @001dde54 */
void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este, float y)
{
    este->toque.y = este->toque_inicial.y = y;
}

/* _ZN12CFEComponent9SetTouchWEf @001dde60 */
void uvria_CFEComponent_SetTouchW(uvria_CFEComponent *este, float largura)
{
    este->toque.largura = este->toque_inicial.largura = largura;
}

/* _ZN12CFEComponent9SetTouchHEf @001dde6c */
void uvria_CFEComponent_SetTouchH(uvria_CFEComponent *este, float altura)
{
    este->toque.altura = este->toque_inicial.altura = altura;
}

/* _ZN12CFEComponent4SetWEf @001da81c */
void uvria_CFEComponent_SetW(uvria_CFEComponent *este, float largura)
{
    uvria_CFEComponent_SetDrawW(este, largura);
    uvria_CFEComponent_SetTouchW(este, largura);
}

/* _ZN12CFEComponent4SetHEf @001da83c */
void uvria_CFEComponent_SetH(uvria_CFEComponent *este, float altura)
{
    uvria_CFEComponent_SetDrawH(este, altura);
    uvria_CFEComponent_SetTouchH(este, altura);
}

/* _ZN12CFEComponentD2Ev @001dd9a4 */
uvria_CFEComponent *uvria_CFEComponent_destroi(uvria_CFEComponent *este)
{
    este->vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEComponent + 2);
    este->painel = NULL;
    este->tela = NULL;
    este->rolagem = NULL;
    return este;
}

/* _ZN12CFEComponentD0Ev @001dd9d8 */
void uvria_CFEComponent_destroi_e_apaga(uvria_CFEComponent *este)
{
    uvria_apaga(este);
}

/* _ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel @001dd9dc */
void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel)
{
    este->desenho.x = este->desenho_inicial.x = este->toque.x = este->toque_inicial.x = x;
    este->desenho.y = este->desenho_inicial.y = este->toque.y = este->toque_inicial.y = y;
    este->ancora = ancora;
    este->painel = painel;
}

/* _ZN12CFEComponent16SetTouchPositionEff @001dda1c */
void uvria_CFEComponent_SetTouchPosition(uvria_CFEComponent *este, float x, float y)
{
    este->toque.x = este->toque_inicial.x = x;
    este->toque.y = este->toque_inicial.y = y;
}

/* _ZN12CFEComponent11GetDrawRectEv @001ddb6c */
uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este)
{
    uvria_TRect r;
    r.x = este->desenho.x + este->vt->GetXOffset(este);
    r.y = este->desenho.y + este->vt->GetYOffset(este);
    r.largura = este->desenho.largura;
    r.altura = este->desenho.altura;
    return r;
}

/* _ZN12CFEComponent15SetManualOffsetEff @001ddcfc */
void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este, float x, float y)
{
    este->desvio_x = (int32_t)x;
    este->desvio_y = (int32_t)y;
}

/* _ZN12CFEComponent17SetDrawDimensionsEff @001ddd18 */
void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este, float largura, float altura)
{
    este->desenho.largura = este->desenho_inicial.largura = largura;
    este->desenho.altura = este->desenho_inicial.altura = altura;
}

/* _ZN12CFEComponent15GetDrawPositionERfS0_ @001ddd5c */
void uvria_CFEComponent_GetDrawPosition(uvria_CFEComponent *este, float *x, float *y)
{
    *x = este->desenho.x + este->vt->GetXOffset(este);
    *y = este->desenho.y + este->vt->GetYOffset(este);
}

/* _ZN12CFEComponent17GetDrawDimensionsERfS0_ @001dddb8 */
void uvria_CFEComponent_GetDrawDimensions(const uvria_CFEComponent *este, float *largura, float *altura)
{
    *largura = este->desenho.largura;
    *altura = este->desenho.altura;
}

/* _ZN12CFEComponent8GetDrawXEv @001dddcc */
float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este)
{
    return este->desenho.x + este->vt->GetXOffset(este);
}

/* _ZN12CFEComponent8GetDrawYEv @001dddf8 */
float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este)
{
    return este->desenho.y + este->vt->GetYOffset(este);
}

/* _ZN12CFEComponent8GetDrawWEv @001dde24 */
float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este)
{
    return este->desenho.largura;
}

/* _ZN12CFEComponent8GetDrawHEv @001dde2c */
float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este)
{
    return este->desenho.altura;
}

/* _ZN12CFEComponent18SetTouchDimensionsEff @001dde34 */
void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este, float largura, float altura)
{
    este->toque.largura = este->toque_inicial.largura = largura;
    este->toque.altura = este->toque_inicial.altura = altura;
}

/* _ZN12CFEComponent16GetTouchPositionERfS0_ @001dde78 */
void uvria_CFEComponent_GetTouchPosition(uvria_CFEComponent *este, float *x, float *y)
{
    *x = este->toque.x + este->vt->GetXOffset(este);
    *y = este->toque.y + este->vt->GetYOffset(este);
}

/* _ZN12CFEComponent9GetTouchWEv @001ddf40 */
float uvria_CFEComponent_GetTouchW(const uvria_CFEComponent *este)
{
    return este->toque.largura;
}

/* _ZN12CFEComponent9GetTouchHEv @001ddf48 */
float uvria_CFEComponent_GetTouchH(const uvria_CFEComponent *este)
{
    return este->toque.altura;
}

/* _ZN12CFEComponent12WasScrollingEv @001de21c */
bool uvria_CFEComponent_WasScrolling(const uvria_CFEComponent *este)
{
    return este->rolagem && uvria_CFEScroller_WasScrolling(este->rolagem);
}

/* _ZN12CFEComponent11IsScrollingEv @001de23c */
bool uvria_CFEComponent_IsScrolling(const uvria_CFEComponent *este)
{
    return este->rolagem && uvria_CFEScroller_IsScrolling(este->rolagem);
}

/* _ZN12CFEComponent23RestartTransitionTimersEb @001de4dc : entrando vai de 0 a 1, saindo volta */
void uvria_CFEComponent_RestartTransitionTimers(bool entrando)
{
    uvria_CFEComponent_s_fTransitionTime_Internal = entrando ? 0.0f : 1.0f;
    uvria_CFEComponent_s_fTransitionTime_Diff = entrando ? 1.0f : -1.0f;
}

/* _ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen @001de634 */
void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este, uvria_CFEScroller *rolagem, uvria_CFEScreen *tela)
{
    este->rolagem = rolagem;
    este->tela = tela;
}

/* _ZN12CFEComponent17Scroller_IsMovingEv @001de640
*/
bool uvria_CFEComponent_Scroller_IsMoving(const uvria_CFEComponent *este)
{
    const uvria_CFEScroller *r = este->rolagem;
    return r && (__builtin_fabsf(r->velocidade_x) > 0.2f || __builtin_fabsf(r->velocidade_y) > 0.2f);
}
