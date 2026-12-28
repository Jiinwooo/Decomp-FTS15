/* Tabela rolável: leva a linha escolhida até o centro, aos poucos ou de uma vez. */
#include "uvria_CFETable_15.h"

typedef struct {
    uvria_CFETable_15 tabela;
    uint8_t desconhecido_110[8];
    bool toque_ativo;
    float desconhecido_11c, velocidade, deslocamento, toque_x, toque_y;
    bool arrastando;
    int32_t centro, linha;
    bool selecionou, pressionado;
    int32_t quadros;
} uvria_CFEBasicTableScroll_15;
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll_15, velocidade, 0x120);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll_15, centro, 0x134);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll_15, pressionado, 0x13d);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(void *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(void *tab, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN19CFEBasicTableScroll20RefreshCellPositionsEv) extern void uvria_CFEBasicTableScroll_RefreshCellPositions(void *este);

static float altura_da_linha(uvria_CFEBasicTableScroll_15 *este, int32_t linha)
{
    return uvria_CFEComponent_GetDrawY((void *)este->tabela.celulas[uvria_CFETable_GetCellIndex(este, 0, linha)]);
}

/* parada: a linha anda sozinha até o centro, ou pula direto quando é para já ou falta pouco */
static void leva_ao_centro(uvria_CFEBasicTableScroll_15 *este, int32_t linha, bool ja)
{
    if (linha < 0 || linha >= este->tabela.linhas) return;
    const float centro = (float)este->centro;
    const bool abaixo = altura_da_linha(este, linha) > centro;
    const float y = altura_da_linha(este, linha);
    if (abaixo) {
        if (y - centro > 2.1f && !ja) {
            este->velocidade = 2.1f;
            return;
        }
        este->deslocamento -= altura_da_linha(este, linha) - centro;
    } else if (y < centro) {
        altura_da_linha(este, linha);
        if (centro - altura_da_linha(este, linha) > 2.1f && !ja) {
            este->velocidade = -2.1f;
            return;
        }
        este->deslocamento += centro - altura_da_linha(este, linha);
    } else if (este->selecionou) return;
    este->selecionou = true;
}

/* perdendo força: escolhe para que lado andar até a linha parar no centro */
static void acerta_parada(uvria_CFEBasicTableScroll_15 *este, int32_t linha, float passo)
{
    if (linha < 0 || linha >= este->tabela.linhas) return;
    const float centro = (float)este->centro;
    if (altura_da_linha(este, linha) > centro) {
        if (este->velocidade > 0.0f) {
            altura_da_linha(este, linha);
            if (altura_da_linha(este, linha) - este->velocidade - centro > este->velocidade) este->velocidade = passo;
            else {
                este->velocidade = 0.0f;
                este->pressionado = false;
            }
        } else este->velocidade = -passo;
    } else if (altura_da_linha(este, linha) < centro) {
        if (este->velocidade > 0.0f) este->velocidade = passo;
        else if (altura_da_linha(este, linha) - este->velocidade - centro < este->velocidade) este->velocidade = -passo;
        else {
            este->velocidade = 0.0f;
            este->pressionado = false;
        }
    } else if (altura_da_linha(este, linha) == centro) {
        este->velocidade = 0.0f;
        este->selecionou = true;
        este->pressionado = false;
    }
}

/* _ZN19CFEBasicTableScroll17ScrollToSelectionEib @001dae1c
*/
void uvria_CFEBasicTableScroll_ScrollToSelection(uvria_CFEBasicTableScroll_15 *este, int32_t linha, bool ja)
{
    if ((ja || abs((int32_t)este->velocidade) == 0) && !este->pressionado) leva_ao_centro(este, linha, ja);
    else {
        if (este->velocidade > 50.0f) este->velocidade = 50.0f;
        else if (este->velocidade < -50.0f) este->velocidade = -50.0f;
        este->deslocamento -= este->velocidade;
        este->velocidade *= 0.875f;
        float passo = 2.1f;
        if (este->pressionado) {
            este->velocidade = altura_da_linha(este, linha) > (float)este->centro ? 3.0f : -3.0f;
            passo = 4.0f;
        }
        if ((float)abs((int32_t)este->velocidade) < passo) {
            if (!este->pressionado) {
                uvria_CFETable_SetSelection(este, 0, este->linha);
                if (este->velocidade == 0.0f) este->selecionou = true;
                linha = este->tabela.selecao.y;
            }
            acerta_parada(este, linha, passo);
        }
    }
    uvria_CFEBasicTableScroll_RefreshCellPositions(este);
}
