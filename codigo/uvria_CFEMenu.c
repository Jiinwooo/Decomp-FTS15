/* Menu de opções com ajuste de valor e indicação de mudanças. */
#include "uvria_CFEMenu.h"

UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CFEMenuD1Ev) extern uvria_CFEMenu *uvria_CFEMenu_destroi(uvria_CFEMenu *este);
UVRIA_JOGO(_ZN7CFEMenu11RenderTableEv) extern void uvria_CFEMenu_RenderTable(uvria_CFEMenu *este);
/* O float do símbolo não é passado pelo chamador. RenderOption sobrescreve r2 antes de ler. */
UVRIA_JOGO(_ZN7CFEMenu12RenderOptionEif) extern void uvria_CFEMenu_RenderOption(uvria_CFEMenu *este, int32_t indice);

/* _ZN7CFEMenuD0Ev @001f1cc4 */
void uvria_CFEMenu_destroi_e_apaga(uvria_CFEMenu *este)
{
    uvria_CFEMenu_destroi(este);
    uvria_apaga(este);
}

/* _ZN7CFEMenu10SetTextColEj @001f1cd4
*/
void uvria_CFEMenu_SetTextCol(uvria_CFEMenu *este, uint32_t cor)
{
    for (int i = 0; i < este->total; ++i) este->opcoes[i].cor_texto = cor;
}

/* _ZN7CFEMenu11SetArrowColEj @001f1d14
*/
void uvria_CFEMenu_SetArrowCol(uvria_CFEMenu *este, uint32_t cor)
{
    for (int i = 0; i < este->total; ++i) este->opcoes[i].cor_seta = cor;
}

/* _ZN7CFEMenu19SetOptionIncrementsEii @001f1e88
*/
void uvria_CFEMenu_SetOptionIncrements(uvria_CFEMenu *este, int32_t indice, int32_t passo)
{
    este->opcoes[indice].passo = passo;
}

/* _ZN7CFEMenu20SetOptionProcessHoldEib @001f1e98
*/
void uvria_CFEMenu_SetOptionProcessHold(uvria_CFEMenu *este, int32_t indice, bool repetir)
{
    este->opcoes[indice].repetir = repetir;
}

/* _ZN7CFEMenu6RenderEv @001f2938
*/
void uvria_CFEMenu_Render(uvria_CFEMenu *este)
{
    if (!uvria_CFEComponent_IsOnScreen(&este->peca)) return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    if (este->estilo == 1) uvria_CFEMenu_RenderTable(este);
    for (int i = 0; i < este->total; ++i) uvria_CFEMenu_RenderOption(este, i);
}

/* _ZN7CFEMenu13OptionChangedERii @001f3764
*/
bool uvria_CFEMenu_OptionChanged(uvria_CFEMenu *este, int32_t *valor, int32_t indice)
{
    if (indice != -1) {
        *valor = este->mudancas[indice].valor;
        return este->mudancas[indice].alterada;
    }
    for (int i = 0; i < este->total; ++i) {
        if (este->mudancas[i].alterada) {
            *valor = este->mudancas[i].valor;
            return true;
        }
    }
    return false;
}
