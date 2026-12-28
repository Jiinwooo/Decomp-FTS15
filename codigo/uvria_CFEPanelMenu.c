/* Opções de menu distribuídas pelos painéis. */
#include "uvria_CFEPanelMenu.h"

UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEPanelMenuD1Ev) extern void uvria_CFEPanelMenu_destroi(uvria_CFEPanelMenu *este);
/* A chamada ARM só prepara o menu e o índice. O float do símbolo não é usado. */
UVRIA_JOGO(_ZN12CFEPanelMenu12RenderOptionEif) extern void uvria_CFEPanelMenu_RenderOption(uvria_CFEPanelMenu *este, int32_t indice);

static void define_texto(uvria_CFEPanelMenu *este, int32_t indice, int32_t id)
{
    este->opcoes[indice].id_texto = id;
}

/* _ZN12CFEPanelMenu9SetImagesEPPKc @001f8de0
*/
void uvria_CFEPanelMenu_SetImages(uvria_CFEPanelMenu *este, const char **imagens)
{
    for (uint16_t i = 0; i < este->total; ++i) este->opcoes[i].imagem = imagens[i];
}

/* _ZN12CFEPanelMenuD0Ev @001f9050 */
void uvria_CFEPanelMenu_destroi_e_apaga(uvria_CFEPanelMenu *este)
{
    uvria_CFEPanelMenu_destroi(este);
    uvria_apaga(este);
}

/* _ZN12CFEPanelMenu9SetTextIDEii @001f9084
*/
void uvria_CFEPanelMenu_SetTextID(uvria_CFEPanelMenu *este, int32_t indice, int32_t id)
{
    define_texto(este, indice, id);
}

/* _ZN12CFEPanelMenu6RenderEv @001f996c
*/
void uvria_CFEPanelMenu_Render(uvria_CFEPanelMenu *este)
{
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    for (int i = 0; i < este->total; ++i) uvria_CFEPanelMenu_RenderOption(este, i);
}

/* _ZN12CFEPanelMenu14GetOptionTextXEiRi @001fa4c4
*/
float uvria_CFEPanelMenu_GetOptionTextX(uvria_CFEPanelMenu *este, int32_t indice, int32_t *alinhamento)
{
    float x = uvria_CFEComponent_GetDrawX(este->paineis[indice]);
    uvria_CFEComponent_GetDrawY(&este->peca);
    uvria_CFEComponent_GetDrawY(este->paineis[indice]);
    uvria_CFEComponent_GetDrawH(este->paineis[indice]);
    float largura = uvria_CFEComponent_GetDrawW(este->paineis[indice]);
    int32_t modo = este->opcoes[indice].alinhamento;
    if (modo == -1) modo = 2;
    *alinhamento = modo;
    if (modo == 0) return x;
    return x + (modo == 2 ? largura * 0.5f : largura);
}

/* _ZN12CFEPanelMenu13OptionChangedEi @001fa570
*/
bool uvria_CFEPanelMenu_OptionChanged(uvria_CFEPanelMenu *este, int32_t indice)
{
    if (indice != -1) return este->alteradas[indice] != 0;
    for (int i = 0; i < este->total; ++i)
        if (este->alteradas[i]) return true;
    return false;
}

/* _ZN12CFEPanelMenu15SetOptionTextIDEii @001fa5d0
*/
void uvria_CFEPanelMenu_SetOptionTextID(uvria_CFEPanelMenu *este, int32_t indice, int32_t id)
{
    define_texto(este, indice, id);
}
