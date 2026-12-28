/* Tabela com cabeçalhos, seleção e destaque de células. */
#include "uvria_CFETable.h"


struct uvria_CFETableCell_tabela {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)];
    void *dados;
    int32_t parametro;
    uvria_letra *rotulo;
    uvria_CFETable *tabela;
    uint8_t desconhecido_b8[0xcc - 0xb8];
    float desvio_texto_y;
    uint8_t desconhecido_d0[12];
    int32_t alinhamento;
};
UVRIA_LAYOUT32(uvria_CFETableCell_tabela, dados, 0xa8);
UVRIA_LAYOUT32(uvria_CFETableCell_tabela, parametro, 0xac);
UVRIA_LAYOUT32(uvria_CFETableCell_tabela, rotulo, 0xb0);
UVRIA_LAYOUT32(uvria_CFETableCell_tabela, tabela, 0xb4);
UVRIA_LAYOUT32(uvria_CFETableCell_tabela, desvio_texto_y, 0xcc);
UVRIA_LAYOUT32(uvria_CFETableCell_tabela, alinhamento, 0xdc);

UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN8CFETableD1Ev) extern uvria_CFETable *uvria_CFETable_destroi(uvria_CFETable *este);
UVRIA_JOGO(_ZN8CFETable20RefreshCellPositionsEv) extern void uvria_CFETable_RefreshCellPositions(uvria_CFETable *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN10CFEEffects20StopTwinkleAnimationEP18TStaticTwinkleAnim) extern void uvria_CFEEffects_StopTwinkleAnimation(void *brilho);
UVRIA_JOGO(_ZN10CFEEffects28StopHorizontalPulseAnimationEP20THorizontalPulseAnim) extern void uvria_CFEEffects_StopHorizontalPulseAnimation(void *pulso);

/* Os cabeçalhos (-1) ficam depois das células comuns em cada eixo. */
static int32_t indice_celula(const uvria_CFETable *este, int32_t coluna, int32_t linha)
{
    if (coluna == -1) coluna = este->colunas;
    if (linha == -1) linha = este->linhas;
    int32_t indice = (este->colunas + 1) * linha + coluna;
    return indice >= 0 && indice < este->total ? indice : 0;
}

static uvria_CFETableCell_tabela *celula(uvria_CFETable *este, int32_t coluna, int32_t linha)
{
    return este->celulas[indice_celula(este, coluna, linha)];
}

/* _ZN8CFETable29SetFirstSelectionIsGoalkeeperEb @001dc364 */
void uvria_CFETable_SetFirstSelectionIsGoalkeeper(uvria_CFETable *este, bool goleiro)
{
    (void)este;
    (void)goleiro;
}

/* _ZN8CFETable21GetSecondarySelectionEv @001dc368 */
uvria_TPoint uvria_CFETable_GetSecondarySelection(uvria_CFETable *este)
{
    return este->selecao;
}

/* _ZN8CFETable21SetSecondarySelectionEii @001dc37c */
void uvria_CFETable_SetSecondarySelection(uvria_CFETable *este, int32_t coluna, int32_t linha)
{
    (void)este;
    (void)coluna;
    (void)linha;
}

/* _ZN8CFETable13GetTableWidthEv @00217470 : 0x2174b0 é inalcançável. O laço exige colunas >= 0 e troca o índice -1 pelo número de colunas.
*/
float uvria_CFETable_GetTableWidth(uvria_CFETable *este)
{
    float largura = 0.0f;
    for (int coluna = -1; coluna < este->colunas; ++coluna)
        largura += uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)celula(este, coluna, 0));
    return largura;
}

/* _ZN8CFETableD0Ev @002182c4 */
void uvria_CFETable_destroi_e_apaga(uvria_CFETable *este)
{
    uvria_CFETable_destroi(este);
    uvria_apaga(este);
}

/* _ZN8CFETable11SetPositionEff7EOffset @002182d4 */
void uvria_CFETable_SetPosition(uvria_CFETable *este, float x, float y, int32_t ancora)
{
    uvria_CFEComponent_SetPosition(&este->peca, x, y, ancora, NULL);
    uvria_CFETable_RefreshCellPositions(este);
}

/* _ZN8CFETable12GetCellIndexEii @002188ac
*/
int32_t uvria_CFETable_GetCellIndex(uvria_CFETable *este, int32_t coluna, int32_t linha)
{
    return indice_celula(este, coluna, linha);
}

/* _ZN8CFETable14HasColumnTitleEv @00218adc
*/
bool uvria_CFETable_HasColumnTitle(uvria_CFETable *este)
{
    for (int coluna = -1; coluna < este->colunas; ++coluna)
        if (celula(este, coluna, -1)->rotulo) return true;
    return false;
}

/* _ZN8CFETable12SetHighlightEii @00219574 */
void uvria_CFETable_SetHighlight(uvria_CFETable *este, int32_t coluna, int32_t linha)
{
    este->destaque = (uvria_TPoint){coluna, linha};
}

/* _ZN8CFETable12SetSelectionEii @00219580 */
void uvria_CFETable_SetSelection(uvria_CFETable *este, int32_t coluna, int32_t linha)
{
    este->selecao = (uvria_TPoint){coluna, linha};
}

/* _ZN8CFETable16SetHighlightTypeE10EGroupType @0021a364 */
void uvria_CFETable_SetHighlightType(uvria_CFETable *este, int32_t tipo)
{
    este->tipo_destaque = tipo;
}

/* _ZN8CFETable16SetSelectionTypeE10EGroupType @0021a36c */
void uvria_CFETable_SetSelectionType(uvria_CFETable *este, int32_t tipo)
{
    este->tipo_selecao = tipo;
}

/* _ZN8CFETable17SetColTextYOffsetEif @0021a470
*/
void uvria_CFETable_SetColTextYOffset(uvria_CFETable *este, int32_t coluna, float y)
{
    for (int linha = 0; linha < este->linhas; ++linha)
        celula(este, coluna, linha)->desvio_texto_y = y;
}

/* _ZN8CFETable18SetCellTextYOffsetEiif @0021a4d8
*/
void uvria_CFETable_SetCellTextYOffset(uvria_CFETable *este, int32_t coluna, int32_t linha, float y)
{
    celula(este, coluna, linha)->desvio_texto_y = y;
}

/* _ZN8CFETable15SetColTextAlignEi10EFontAlign @0021a524
*/
void uvria_CFETable_SetColTextAlign(uvria_CFETable *este, int32_t coluna, int32_t alinhamento)
{
    for (int linha = 0; linha < este->linhas; ++linha)
        celula(este, coluna, linha)->alinhamento = alinhamento;
    celula(este, coluna, -1)->alinhamento = alinhamento;
}

/* _ZN8CFETable15SetSortedColumnEib @0021a5c8 */
void uvria_CFETable_SetSortedColumn(uvria_CFETable *este, int32_t coluna, bool crescente)
{
    este->coluna_ordenada = coluna;
    este->crescente = crescente;
}

/* _ZN8CFETable12SetTitleRectEffff @0021a5ec */
void uvria_CFETable_SetTitleRect(uvria_CFETable *este, float x, float y, float largura, float altura)
{
    este->titulo = (uvria_TRect){x, y, largura, altura};
}

/* _ZN8CFETable14GetTableHeightEv @0021b36c
*/
float uvria_CFETable_GetTableHeight(uvria_CFETable *este)
{
    float altura = 0.0f;
    for (int linha = -1; linha < este->linhas; ++linha)
        altura += uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)celula(este, 0, linha));
    return altura;
}

/* _ZN8CFETable22SetCustomRowRenderDataEiPvi @0021b3f0
*/
void uvria_CFETable_SetCustomRowRenderData(uvria_CFETable *este, int32_t linha, void *dados, int32_t parametro)
{
    for (int coluna = -1; coluna < este->colunas; ++coluna) {
        uvria_CFETableCell_tabela *item = celula(este, coluna, linha);
        item->dados = dados;
        item->parametro = parametro;
    }
}

/* _ZN8CFETable16SetRenderEffectsEb @0021c3ac */
void uvria_CFETable_SetRenderEffects(uvria_CFETable *este, bool mostrar)
{
    if (mostrar) {
        if (este->brilho) este->brilho->ativo = true;
        if (este->pulso) este->pulso->ativo = true;
        return;
    }
    if (este->brilho) {
        uvria_CFEEffects_StopTwinkleAnimation(este->brilho);
        este->brilho = NULL;
    }
    if (este->pulso) {
        uvria_CFEEffects_StopHorizontalPulseAnimation(este->pulso);
        este->pulso = NULL;
    }
}

/* _ZN8CFETable21SetEffectsInitialisedEb @0021c414 */
void uvria_CFETable_SetEffectsInitialised(uvria_CFETable *este, bool iniciados)
{
    este->efeitos_iniciados = iniciados;
}
