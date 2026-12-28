/* Célula de tabela com rótulo e opções de desenho. */
#include "uvria_CFETableCell.h"

UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZTV12CFETableCell) extern const void *const uvria_vt_CFETableCell[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);

static void libera_rotulo(uvria_CFETableCell *este)
{
    if (este->rotulo) {
        uvria_apaga_vetor(este->rotulo);
        este->rotulo = NULL;
    }
}

static void encerra_celula(uvria_CFETableCell *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFETableCell + 2);
    libera_rotulo(este);
    if (este->auxiliar) {
        uvria_apaga_vetor(este->auxiliar);
        este->auxiliar = NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
}

/* _ZN12CFETableCellD2Ev @00215604 */
uvria_CFETableCell *uvria_CFETableCell_destroi(uvria_CFETableCell *este)
{
    encerra_celula(este);
    return este;
}

/* _ZN12CFETableCellD0Ev @00215668 */
void uvria_CFETableCell_destroi_e_apaga(uvria_CFETableCell *este)
{
    encerra_celula(este);
    uvria_apaga(este);
}

/* _ZN12CFETableCell7IsEmptyEv @002156e0 */
bool uvria_CFETableCell_IsEmpty(uvria_CFETableCell *este)
{
    return este->conteudo == 0;
}

/* _ZN12CFETableCell8SetLabelEPKwbi @002174f4
*/
void uvria_CFETableCell_SetLabel(uvria_CFETableCell *este, const uvria_letra *texto, bool maiusculas, int32_t opcoes)
{
    este->conteudo = uvria_xstrlen(texto) != 0;
    libera_rotulo(este);
    if (texto) {
        int tamanho = uvria_xstrlen(texto);
        if (tamanho > 0) {
            uint32_t capacidade = (uint32_t)tamanho + 1;
            uint32_t bytes = capacidade * sizeof *este->rotulo;
            este->rotulo = uvria_novo_vetor(bytes < capacidade ? UINT32_MAX : bytes, 0, 0);
            if (maiusculas) uvria_FESU_Capitalize(este->rotulo, texto, capacidade);
            else uvria_xstrcpy(este->rotulo, texto);
        }
    }
    este->opcoes = opcoes;
}

/* _ZN12CFETableCell7ProcessEv @0021c41c */
void uvria_CFETableCell_Process(uvria_CFETableCell *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
}

/* _ZN12CFETableCell6RenderEv @0021c420 */
void uvria_CFETableCell_Render(uvria_CFETableCell *este)
{
    (void)este;
}
