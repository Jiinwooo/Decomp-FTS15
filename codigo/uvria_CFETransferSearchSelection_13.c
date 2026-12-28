/* Seletor de opções da busca de jogadores: cria e alinha os botões e marca o que já estava escolhido. */
#include "uvria_CFETransferSearchSelection.h"

enum { ESPACO = 2 };                    /* entre os botões */
enum { UVRIA_TAMANHO_GRAVADO = 0x4c4 }; /* o compilador da original grava o tamanho do botão em 32 bits; ninguém lê, só a quantidade */
typedef struct { uint32_t tamanho_do_item, quantos; uvria_OpcaoDaBusca opcoes[]; } uvria_ListaDeOpcoes_13;
UVRIA_LAYOUT_FIXO(uvria_ListaDeOpcoes_13, opcoes, 8);

typedef struct { uint32_t tamanho_do_item, quantos; uvria_OpcaoDaBusca opcoes[1]; } uvria_ListaDe1Opcao_13;
typedef struct { uint32_t tamanho_do_item, quantos; uvria_OpcaoDaBusca opcoes[2]; } uvria_ListaDe2Opcoes_13;
typedef struct { uint32_t tamanho_do_item, quantos; uvria_OpcaoDaBusca opcoes[3]; } uvria_ListaDe3Opcoes_13;
typedef struct { uint32_t tamanho_do_item, quantos; uvria_OpcaoDaBusca opcoes[4]; } uvria_ListaDe4Opcoes_13;
typedef struct { uvria_ListaDe1Opcao_13 *um; uvria_ListaDe2Opcoes_13 *dois; uvria_ListaDe3Opcoes_13 *tres; uvria_ListaDe4Opcoes_13 *quatro; } uvria_TamanhosDaLista_13;

UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este,float largura,float altura);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZTV23CFETransferToggleButton) extern const void *const uvria_vt_CFETransferToggleButton[];
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern uvria_OpcaoDaBusca *uvria_CFEButton_cria(uvria_OpcaoDaBusca *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_OpcaoDaBusca *este, const uvria_letra *texto, float x, float y, float largura, float altura, uint32_t cor, bool a, bool b);

/* Ocupa o painel inteiro, menos um ponto de cada lado e a faixa do título. */
static void ocupa_painel(uvria_CFEComponent *peca)
{
    uvria_CFEComponent_SetDrawX(peca, 1.0f);
    uvria_CFEComponent_SetTouchX(peca, 1.0f);
    uvria_CFEComponent_SetDrawY(peca, 20.0f);
    uvria_CFEComponent_SetTouchY(peca, 20.0f);
    float largura = uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)peca->painel) - 2.0f;
    float altura = uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)peca->painel) - 2.0f;
    uvria_CFEComponent_SetDrawDimensions(peca, largura, altura);
    uvria_CFEComponent_SetTouchDimensions(peca, largura, altura);
}

static uvria_OpcaoDaBusca *cria_opcoes(int32_t total)
{
    uint64_t bytes = (uint64_t)(uint32_t)total * sizeof(uvria_OpcaoDaBusca) + sizeof(uvria_ListaDeOpcoes_13);
    uvria_ListaDeOpcoes_13 *lista = uvria_novo_vetor(bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes, 0, 0);
    (void)(const uvria_TamanhosDaLista_13 *)(const void *)lista;
    lista->tamanho_do_item = UVRIA_TAMANHO_GRAVADO;
    lista->quantos = (uint32_t)total;
    for (int32_t i = 0; i < total; ++i) {
        uvria_CFEButton_cria(&lista->opcoes[i]);
        lista->opcoes[i].peca.vt = (const uvria_CFEComponent_vt *)(const void *)(uvria_vt_CFETransferToggleButton + 2);
    }
    return lista->opcoes;
}

/* _ZN26CFETransferSearchSelection4InitEbiiffPi @00223a48
*/
void uvria_CFETransferSearchSelection_Init(uvria_CFETransferSearchSelection *este, bool multipla, int32_t total, int32_t inicial, float largura, float altura, const int32_t *textos)
{
    uvria_CFEComponent *peca = &este->peca;
    este->multipla = multipla;
    este->total = total;
    ocupa_painel(peca);
    float cabe = uvria_CFEComponent_GetDrawW(peca) / (float)este->total + (float)este->total * -2.0f;
    if (cabe < largura) largura = cabe;
    if (largura < altura) altura = largura;
    float livre = uvria_CFEComponent_GetDrawH(peca);
    float sobra = uvria_CFEComponent_GetDrawW(peca);
    este->opcoes = cria_opcoes(total);
    sobra = (sobra - ((float)((total - 1) * ESPACO) + (float)total * largura)) * 0.5f;
    livre = (livre - altura - 20.0f) * 0.5f;
    for (int32_t i = 0; i < total; ++i) {
        float x = largura * (float)i + uvria_CFEComponent_GetDrawX(peca);
        x = (float)(i * ESPACO) + (sobra + x);
        float y = livre + uvria_CFEComponent_GetDrawY(peca);
        uvria_CFEButton_Setup(&este->opcoes[i], uvria_FTSstring(textos[i]), x, y, largura, altura, 0xff2171bbu, false, true);
    }
    if (este->multipla) {               /* começa com todas marcadas */
        este->mascara = (este->total < 32 ? 1u << este->total : 0u) - 1u;
        for (int32_t i = 0; i < este->total; ++i) este->opcoes[i].marcada = i < 32 && (este->mascara >> i & 1);
        este->indice = 0;
    } else {
        este->indice = inicial;
        este->mascara = 0;
        for (int32_t i = 0; i < este->total; ++i) este->opcoes[i].marcada = i == inicial;
    }
}
