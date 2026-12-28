/* Título da tela, indicado por texto ou por chave de tradução. */
#include "uvria_CFETitle.h"

UVRIA_JOGO(_ZTV8CFETitle) extern const void *const uvria_vt_CFETitle[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);

/* _ZN8CFETitleC2Ev @002233a0 */
uvria_CFETitle *uvria_CFETitle_cria(uvria_CFETitle *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFETitle + 2);
    este->modo = 0;
    este->id_texto = -1;
    este->texto_proprio = true;
    este->ligado = true;
    memset(este->texto, 0, sizeof este->texto);
    este->desvio_anuncio = 0;
    uvria_CFEComponent_SetPosition(&este->peca, 0.0f, 0.0f, 0, NULL);
    float largura = uvria_CContext_s_fViewportWidth;
    uvria_CFEComponent_SetDrawDimensions(&este->peca, largura, 32.0f);
    uvria_CFEComponent_SetTouchDimensions(&este->peca, largura, 32.0f);
    return este;
}

/* _ZN8CFETitle5SetupEPKwi @00223454 : defeito da original: copia sem verificar se o texto cabe.
*/
void uvria_CFETitle_Setup_texto(uvria_CFETitle *este, const uvria_letra *texto, int32_t opcao)
{
    (void)opcao;
    uvria_xstrcpy(este->texto, texto);
    este->id_texto = -1;
    este->modo = 0;
    este->texto_proprio = true;
    este->estilo = 11;
}

/* _ZN8CFETitle5SetupEii @00223488 */
void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao)
{
    (void)opcao;
    este->modo = 0;
    este->id_texto = id;
    memset(este->texto, 0, sizeof este->texto);
    este->estilo = 11;
}

/* _ZN8CFETitle6EnableEb @002234b8 */
void uvria_CFETitle_Enable(uvria_CFETitle *este, bool liga)
{
    este->ligado = liga;
}

/* _ZN8CFETitle11SetAdOffsetEi @002238e8 */
void uvria_CFETitle_SetAdOffset(uvria_CFETitle *este, int32_t desvio)
{
    este->desvio_anuncio = desvio;
}

/* _ZN8CFETitleD0Ev @002238f0 */
void uvria_CFETitle_destroi_e_apaga(uvria_CFETitle *este)
{
    uvria_CFEComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN8CFETitle7ProcessEv @00223900 */
void uvria_CFETitle_Process(uvria_CFETitle *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
}
