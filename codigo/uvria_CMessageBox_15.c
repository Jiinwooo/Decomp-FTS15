/* Abertura da caixa de diálogo: guarda cópias dos textos, monta as opções padrão e centraliza na tela. */
#include "uvria_CFEComponent.h"

typedef struct uvria_CMessageBox_15 uvria_CMessageBox_15;
struct uvria_CMessageBox_15 {
    uvria_CFEComponent peca;
    void *dados;
    int32_t tipo;
    uvria_letra *titulo, *corpo;
    float corpo_w, corpo_h;
    int32_t marcas;
    bool render3d;
    uvria_letra *opcoes[8];
    int32_t total, selecao;
    float alfa;
    int32_t estado, reservado_f4;
    bool som_emitido;
    int32_t quadro;
    void *pulso, *contorno, *brilhos[4];
    int32_t atraso;
    bool (*resposta)(int32_t, void *);
    void *personalizado[4];
};
UVRIA_LAYOUT32(uvria_CMessageBox_15, marcas, 0xbc);
UVRIA_LAYOUT32(uvria_CMessageBox_15, opcoes, 0xc4);
UVRIA_LAYOUT32(uvria_CMessageBox_15, quadro, 0xfc);
UVRIA_LAYOUT32(uvria_CMessageBox_15, resposta, 0x11c);
UVRIA_TAMANHO32(uvria_CMessageBox_15, 0x130);
enum { CAIXA_AVISO, CAIXA_SIM_NAO, CAIXA_LISTA, CAIXA_SIM_DEPOIS, CAIXA_COMPRAR };

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *saida, const uvria_letra *origem);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int v, int a, int b);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(void *este, void *rolagem, void *tela);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(void *este, float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(void *este, float x);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_Z36XGSFont_GetUnicodeTextDimensionsWrap13EFontWrapTypefPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrap(int32_t modo, float largura, const uvria_letra *texto);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(void *este, float y);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(void *este, float y);

static uvria_letra *reserva_para(const uvria_letra *texto)
{
    return uvria_novo_vetor(((uint32_t)uvria_xstrlen(texto) + 1) * (uint32_t)sizeof(uvria_letra), 0, 0);
}

static uvria_letra *copia_de(const uvria_letra *texto)
{
    uvria_letra *copia = reserva_para(texto);
    uvria_xstrcpy(copia, texto);
    return copia;
}

static void duas_opcoes(uvria_CMessageBox_15 *este, int32_t primeira, int32_t segunda)
{
    este->total = 2;
    este->opcoes[0] = reserva_para(uvria_FTSstring(primeira));
    este->opcoes[1] = reserva_para(uvria_FTSstring(segunda));
    uvria_xstrcpy(este->opcoes[0], uvria_FTSstring(primeira));
    uvria_xstrcpy(este->opcoes[1], uvria_FTSstring(segunda));
}

static int32_t largura_da_caixa(void)
{
    const float w = uvria_CContext_s_fViewportWidth;
    return uvria_XMATH_Clamp((int32_t)(w - 160.0f), (int32_t)(w * 0.5f), (int32_t)uvria_CContext_s_fViewportHeight);
}

/* _ZN11CMessageBox4InitEPFbiPvES0_15EMessageBoxTypePKwS5_iPwii @001f38cc
*/
void uvria_CMessageBox_Init_padrao(uvria_CMessageBox_15 *este, bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *corpo, int32_t marcas, uvria_letra *opcoes, int32_t total, int32_t letras)
{
    este->marcas = marcas;
    este->resposta = resposta;
    este->dados = dados;
    este->titulo = copia_de(titulo);
    este->pulso = este->contorno = NULL;
    for (int32_t i = 0; i < 4; ++i) este->brilhos[i] = NULL;
    este->atraso = este->quadro = 0;
    este->corpo = corpo ? copia_de(corpo) : NULL;
    este->tipo = tipo;
    este->selecao = -1;
    if (tipo == CAIXA_AVISO || tipo == CAIXA_SIM_NAO) este->marcas |= 1;
    uvria_CFEComponent_SetScroller(&este->peca, NULL, NULL);
    for (int32_t i = 0; i < 8; ++i) este->opcoes[i] = NULL;
    este->alfa = 1.0f;
    este->estado = 1;
    uvria_FESU_SetFont(2);

    switch (este->tipo) {
    case CAIXA_AVISO:
        este->total = 1;
        este->opcoes[0] = reserva_para(uvria_FTSstring(0xe6));
        uvria_xstrcpy(este->opcoes[0], uvria_FTSstring(0xe6));
        break;
    case CAIXA_SIM_NAO: duas_opcoes(este, 0x1a6, 0x1a7); break;
    case CAIXA_SIM_DEPOIS: duas_opcoes(este, 0x1a6, 0x574); break;
    case CAIXA_COMPRAR: duas_opcoes(este, 0x641, 0xe6); break;
    default:
        este->total = total;
        for (int32_t i = 0; i < este->total; ++i) este->opcoes[i] = copia_de(&opcoes[i * letras]);
    }

    este->peca.vt->SetW(&este->peca, (float)largura_da_caixa());
    const float x = uvria_CContext_s_fViewportWidth * 0.5f - (float)(largura_da_caixa() / 2);
    uvria_CFEComponent_SetDrawX(&este->peca, x);
    uvria_CFEComponent_SetTouchX(&este->peca, x);
    este->corpo_w = este->corpo_h = 0.0f;
    if (este->corpo) {
        const float x1 = uvria_CFEComponent_GetDrawX(&este->peca), w1 = uvria_CFEComponent_GetDrawW(&este->peca);
        const float x2 = uvria_CFEComponent_GetDrawX(&este->peca), w2 = uvria_CFEComponent_GetDrawW(&este->peca);
        const uvria_CXGSVector32x2 area = uvria_XGSFont_GetUnicodeTextDimensionsWrap(2, w2 + (x2 - 155.0f - (x1 + w1 * -0.5f)) * -2.0f, este->corpo);
        este->corpo_w = area.x;
        este->corpo_h = area.y;
    }
    /* duas opções por linha; a sobra de uma quantidade ímpar cabe na última */
    const int32_t linhas = este->total < 3 ? 1 : (este->total - (este->total & 1 ? 3 : 2)) / 2 + 1;
    const float h_corpo = este->corpo_h;
    const float h = h_corpo > 0.0f ? (float)(linhas * 35) + (h_corpo < 26.0f ? 61.0f : h_corpo + 35.0f) : (float)(linhas * 35 + 35);
    este->peca.vt->SetH(&este->peca, h);
    const float y = uvria_CContext_s_fViewportHeight * 0.5f - uvria_CFEComponent_GetDrawH(&este->peca) * 0.5f;
    uvria_CFEComponent_SetDrawY(&este->peca, y);
    uvria_CFEComponent_SetTouchY(&este->peca, y);
    este->som_emitido = false;
}
