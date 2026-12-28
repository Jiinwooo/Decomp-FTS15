/* Controlador 2D: reserva espaço para vértices na caixa do tipo pedido e mantém a ordem de envio. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_CaixaBatch_3 uvria_CaixaBatch_3;
typedef struct {
    uvria_CaixaBatch_3 *(*destroi)(uvria_CaixaBatch_3 *);
    void (*apaga)(uvria_CaixaBatch_3 *);
    void (*enviar)(uvria_CaixaBatch_3 *);
    void (*limpar)(uvria_CaixaBatch_3 *, bool);
} uvria_VTCaixaBatch_3;
struct uvria_CaixaBatch_3 {
    const uvria_VTCaixaBatch_3 *vt;
    int tipo;
    bool em_uso, fechado;
    uint8_t desconhecido_0a[2];
    char *dados;
    uint32_t capacidade, offset, usados, reservados, passo, formato;
    int mistura;
};
typedef struct { uvria_CaixaBatch_3 *item; } uvria_PtrCaixaBatch_3;
typedef struct { uint32_t indice; } uvria_OrdemBatch_3;
typedef struct {
    char *memoria;
    uvria_PtrCaixaBatch_3 *caixas;
    uvria_OrdemBatch_3 *ordem;
    uint16_t na_ordem, linhas, triangulos;
    uint8_t desconhecido_12[2];
    void *textura;
    int mistura;
    bool com_textura;
    uint8_t desconhecido_1d;
    uint16_t caixa_textura, proxima, total;
    uint32_t capacidade, passo;
    bool ativo;
    uint8_t desconhecido_2d[3];
    uint32_t trocas, cheias, estouros, envios;
} uvria_ControladorBatch_3;
UVRIA_LAYOUT32(uvria_CaixaBatch_3, dados, 0xc);
UVRIA_LAYOUT32(uvria_CaixaBatch_3, usados, 0x18);
UVRIA_LAYOUT32(uvria_CaixaBatch_3, passo, 0x20);
UVRIA_TAMANHO32(uvria_CaixaBatch_3, 0x2c);
UVRIA_LAYOUT32(uvria_ControladorBatch_3, na_ordem, 0xc);
UVRIA_LAYOUT32(uvria_ControladorBatch_3, caixa_textura, 0x1e);
UVRIA_LAYOUT32(uvria_ControladorBatch_3, ativo, 0x2c);
UVRIA_LAYOUT32(uvria_ControladorBatch_3, envios, 0x3c);
UVRIA_JOGO(_ZN22CXGS2D_BatchController14SetBatchParamsEP11CXGSTexturei) extern uint32_t uvria_CXGS2D_BatchController_SetBatchParams(uvria_ControladorBatch_3 *este, void *textura, int mistura);

static inline void envia_ordem(uvria_ControladorBatch_3 *este)
{
    for (int i = 0; i < este->na_ordem; i++) {
        uvria_CaixaBatch_3 *b = este->caixas[este->ordem[i].indice].item;
        b->vt->enviar(b);
    }
    memset(este->ordem, 0xff, este->total * sizeof(*este->ordem));
    este->na_ordem = 0;
    este->envios++;
}

/* Põe a caixa no fim da ordem. Se ela já estava lá, em outra posição, devolve true. */
static inline bool anota_ordem(uvria_ControladorBatch_3 *este, uint32_t caixa)
{
    uint32_t n = este->na_ordem;
    if (n) {
        if (este->ordem[n - 1].indice == caixa) return false;
        for (uint32_t i = 0; i < n; i++)
            if (este->ordem[i].indice == caixa) return true;
    }
    este->na_ordem = (uint16_t)(n + 1);
    este->ordem[n].indice = caixa;
    return false;
}

/* _ZN22CXGS2D_BatchController13AddBatchData2Ejjj @00373e28
 * : defeito da original: tipo diferente de 1 e 4 usa a caixa -1 (lida como 255), por isso a prova só passa 1 e 4.
 * : 0x3740d8 é morto: na segunda anotação a caixa já está na ordem ou a ordem está vazia.
*/
char *uvria_CXGS2D_BatchController_AddBatchData2(uvria_ControladorBatch_3 *este, uint32_t tipo, uint32_t quantidade, uint32_t vertices)
{
    uint32_t caixa = UINT32_MAX;
    if (tipo == 4) caixa = este->com_textura ? este->caixa_textura : este->triangulos;
    else if (tipo == 1) caixa = este->linhas;

    uvria_CaixaBatch_3 *b = este->caixas[(uint8_t)caixa].item;
    if ((b->usados + b->reservados) * b->passo + vertices * quantidade >= b->capacidade) {
        void *textura = este->textura;
        int mistura = este->mistura;
        bool com_textura = este->com_textura;
        este->cheias++;
        envia_ordem(este);
        for (uint32_t i = 0; i < este->total; i++) {
            uvria_CaixaBatch_3 *outra = este->caixas[i].item;
            outra->vt->limpar(outra, false);
        }
        este->proxima = 2;
        este->com_textura = false;
        este->textura = NULL;
        este->caixa_textura = 0;
        if (tipo == 4 && com_textura) caixa = uvria_CXGS2D_BatchController_SetBatchParams(este, textura, mistura);
    }

    if (anota_ordem(este, caixa) && este->caixas[caixa].item->em_uso && este->ativo) {
        este->trocas++;
        envia_ordem(este);
    }

    b = este->caixas[caixa].item;
    uint32_t usados = b->usados, reservados = b->reservados, passo = b->passo;
    b->reservados = reservados + vertices;
    b->em_uso = true;
    char *destino = b->dados + (usados + reservados) * passo;
    anota_ordem(este, caixa);
    return destino;
}
