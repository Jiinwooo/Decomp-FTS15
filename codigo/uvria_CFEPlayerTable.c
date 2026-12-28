/* Apresentação das linhas e segunda seleção da tabela de jogadores. */
#include "uvria_CFEPlayerTable.h"

typedef struct {
    uint8_t desconhecido_0[0x55];
    uint8_t numero;
} uvria_TPlayerInfo_linha;
UVRIA_LAYOUT32(uvria_TPlayerInfo_linha, numero, 0x55);

typedef struct uvria_Tabela_selecao uvria_Tabela_selecao;
typedef struct {
    uvria_CFEComponent_vt base;
    void (*SetPosition)(uvria_Tabela_selecao *, float, float, int32_t);
    void (*Swap)(uvria_Tabela_selecao *, int32_t, int32_t, int32_t, int32_t, int32_t);
    void (*SetFirstSelectionIsGoalkeeper)(uvria_Tabela_selecao *, bool);
    uvria_TPoint (*GetSecondarySelection)(uvria_Tabela_selecao *);
    void (*SetSecondarySelection)(uvria_Tabela_selecao *, int32_t, int32_t);
} uvria_Tabela_selecao_vt;
UVRIA_LAYOUT32(uvria_Tabela_selecao_vt, SetSecondarySelection, 0x30);
struct uvria_Tabela_selecao { const uvria_Tabela_selecao_vt *vt; };

UVRIA_JOGO(_ZTV14CFEPlayerTable) extern const void *const uvria_vt_CFEPlayerTable[];
UVRIA_JOGO(_ZN8CFETableD1Ev) extern uvria_CFETable *uvria_CFETable_destroi(uvria_CFETable *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo_linha *jogador);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern void uvria_FESU_GetPlayerName(uvria_letra *nome, uvria_TPlayerInfo_linha *jogador, float largura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable *tabela, int32_t coluna, int32_t linha, const char *formato, ...);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *tabela, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN14CFEPlayerTable20RefreshCellPositionsEv) extern void uvria_CFEPlayerTable_RefreshCellPositions(uvria_CFEPlayerTable *este);

static void finaliza(uvria_CFEPlayerTable *este)
{
    este->tabela.peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEPlayerTable + 2);
    if (este->dados_linhas) {
        uvria_apaga_vetor(este->dados_linhas);
        este->dados_linhas = NULL;
    }
    uvria_CFETable_destroi(&este->tabela);
}

/* _ZN14CFEPlayerTableD1Ev @00201d24 */
uvria_CFEPlayerTable *uvria_CFEPlayerTable_destroi(uvria_CFEPlayerTable *este)
{
    finaliza(este);
    return este;
}

/* _ZN14CFEPlayerTableD0Ev @00201d70 */
void uvria_CFEPlayerTable_destroi_e_apaga(uvria_CFEPlayerTable *este)
{
    finaliza(este);
    uvria_apaga(este);
}

/* _ZN14CFEPlayerTable13UpdateRowInfoEiP11TPlayerInfo @00203c9c
*/
void uvria_CFEPlayerTable_UpdateRowInfo(uvria_CFEPlayerTable *este, int32_t linha, uvria_TPlayerInfo_linha *jogador)
{
    uvria_letra nome[128];
    uvria_PU_GetPlayerRating_ficha(jogador);
    uvria_FESU_GetPlayerName(nome, jogador, 500.0f);
    uvria_CFETable_SetCellLabel_formato(&este->tabela, 1, linha, "%d", jogador->numero);
    uvria_CFETable_SetCellLabel_formato(&este->tabela, 3, linha, "%s", nome);
}

/* _ZN14CFEPlayerTable12SetSelectionEiii @00203d28
*/
void uvria_CFEPlayerTable_SetSelection(uvria_Tabela_selecao *este, int32_t tipo, int32_t linha, int32_t coluna)
{
    if (tipo == 1) este->vt->SetSecondarySelection(este, coluna, linha);
    else if (tipo == 0) uvria_CFETable_SetSelection((uvria_CFETable *)este, coluna, linha);
}

/* _ZN14CFEPlayerTable11SetPositionEff7EOffset @00203d50 */
void uvria_CFEPlayerTable_SetPosition(uvria_CFEPlayerTable *este, float x, float y, int32_t ancora)
{
    uvria_CFEComponent_SetPosition(&este->tabela.peca, x, y, ancora, NULL);
    uvria_CFEPlayerTable_RefreshCellPositions(este);
    este->y_inicial = y;
}

/* _ZN14CFEPlayerTable21GetSecondarySelectionEv @00203d84 */
uvria_TPoint uvria_CFEPlayerTable_GetSecondarySelection(uvria_CFEPlayerTable *este)
{
    return este->secundaria;
}

/* _ZN14CFEPlayerTable21SetSecondarySelectionEii @00203d98 */
void uvria_CFEPlayerTable_SetSecondarySelection(uvria_CFEPlayerTable *este, int32_t coluna, int32_t linha)
{
    este->secundaria.x = coluna;
    este->secundaria.y = linha;
}
