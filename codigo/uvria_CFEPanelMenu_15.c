/* Menu em painéis: as três criações, ajuste de cada opção e desenho. */
#include "uvria_CFEPanelMenu_15.h"
#include "uvria_FTS2D.h"

typedef struct { void *base, *tipo; uvria_CFEComponent_vt vt; } uvria_Tabela_CFEPanelMenu_15;
enum { BOTAO, COM_ROTULO, SO_VALOR };
enum { CINZA = 0xff303030, PRETO = 0xff000000 };
UVRIA_JOGO(_ZTV12CFEPanelMenu) extern const uvria_Tabela_CFEPanelMenu_15 uvria_vt_CFEPanelMenu;
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern void *uvria_CFEComponent_cria(void *este);
UVRIA_JOGO(_ZN12CFEPanelMenu5SetupEii) extern void uvria_CFEPanelMenu_Setup(void *este, int32_t total, int32_t largura);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(void *este, float x, float y, int32_t ancora, void *painel);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a, uint32_t b, float t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int x, int a, int b);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z14FEBU_Highlightffffi) extern void uvria_FEBU_Highlight(float x, float y, float w, float h, int32_t cor);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_ZN8CFEPanel15RenderHighlightEf) extern void uvria_CFEPanel_RenderHighlight(void *este, float alfa);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_ZN8CFEPanel25RenderGetCreditsAnimationEv) extern void uvria_CFEPanel_RenderGetCreditsAnimation(void *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z13FTS2D_DrawBoxffffjf) extern void uvria_FTS2D_DrawBox(float x, float y, float w, float h, uint32_t cor, float esp);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float x, float y, float w, float h, uint32_t cor, bool plano, float raio, int32_t mascara, float alfa, bool extra, uint32_t contorno);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_ZN12CFEPanelMenu14GetOptionTextXEiRi) extern float uvria_CFEPanelMenu_GetOptionTextX(void *este, int32_t indice, int32_t *alinhamento);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor, bool para_libra, int32_t time);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_ZN12CFEPanelMenu17GetOptionSettingXEi) extern float uvria_CFEPanelMenu_GetOptionSettingX(void *este, int32_t indice);
UVRIA_JOGO(_Z12FEBU_VipLogoffff) extern void uvria_FEBU_VipLogo(float x, float y, float w, float h);

static void comeca(uvria_CFEPanelMenu_15 *este, uvria_CFEPanel_15 **paineis, int32_t total, int32_t largura, bool selecao_fixa)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = &uvria_vt_CFEPanelMenu.vt;
    este->opcoes = NULL;
    este->paineis = paineis;
    este->selecao_fixa = selecao_fixa;
    uvria_CFEPanelMenu_Setup(este, total, largura);
}

static void rotulos_por_numero(uvria_CFEPanelMenu_15 *este, const int32_t *textos, int32_t destacada)
{
    for (int32_t i = 0; i < este->total; ++i) {
        este->opcoes[i].alinhamento = -1;
        if (i == destacada) este->opcoes[i].destacada = true;
    }
    for (int32_t i = 0; i < este->total; ++i) {
        if (textos && !textos[i]) continue;                 /* 0 = fica como está */
        este->opcoes[i].rotulo = (void *)(intptr_t)(textos ? textos[i] : -1);
        este->tem_rotulos = textos != NULL;
    }
}

/* _ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi @001f8994
*/
uvria_CFEPanelMenu_15 *uvria_CFEPanelMenu_cria(uvria_CFEPanelMenu_15 *este, uvria_CFEPanel_15 **paineis, const int32_t *textos, int32_t total, int32_t largura, bool selecao_fixa, int32_t destacada)
{
    comeca(este, paineis, total, largura, selecao_fixa);
    rotulos_por_numero(este, textos, destacada);
    uvria_CFEComponent_SetPosition(&este->peca, 0.0f, 0.0f, 0, NULL);
    este->mostra_rotulo = textos != NULL;
    return este;
}

/* _ZN12CFEPanelMenuC2EPP8CFEPanelPPKwiibi @001f8e24 : os rótulos já vêm prontos
*/
uvria_CFEPanelMenu_15 *uvria_CFEPanelMenu_cria_textos(uvria_CFEPanelMenu_15 *este, uvria_CFEPanel_15 **paineis, void **textos, int32_t total, int32_t largura, bool selecao_fixa, int32_t destacada)
{
    comeca(este, paineis, total, largura, selecao_fixa);
    for (int32_t i = 0; i < este->total; ++i) {
        este->opcoes[i].alinhamento = -1;
        este->opcoes[i].rotulo = textos[i];
        if (i == destacada) este->opcoes[i].destacada = true;
    }
    este->tem_rotulos = false;
    uvria_CFEComponent_SetPosition(&este->peca, 0.0f, 0.0f, 0, NULL);
    este->mostra_rotulo = textos != NULL;
    return este;
}

/* _ZN12CFEPanelMenuC2EPP8CFEPanelPiPPKciibi @001f8c58
*/
uvria_CFEPanelMenu_15 *uvria_CFEPanelMenu_cria_imagens(uvria_CFEPanelMenu_15 *este, uvria_CFEPanel_15 **paineis, const int32_t *textos, const char **imagens, int32_t total, int32_t largura, bool selecao_fixa, int32_t destacada)
{
    comeca(este, paineis, total, largura, selecao_fixa);
    rotulos_por_numero(este, textos, destacada);
    for (int32_t i = 0; i < este->total; ++i) este->opcoes[i].imagem = imagens[i];
    uvria_CFEComponent_SetPosition(&este->peca, 0.0f, 0.0f, 0, NULL);
    este->mostra_rotulo = textos || imagens;
    return este;
}

/* _ZN12CFEPanelMenu9SetOptionEi12EButtonStylebPiiiS1_fPPKwbb @001f91a4
*/
void uvria_CFEPanelMenu_SetOption(uvria_CFEPanelMenu_15 *este, int32_t indice, int32_t tipo, bool bloqueada, const int32_t *valores, int32_t inicio, int32_t total, int32_t *valor, float escala, const uvria_letra *const *rotulos, bool dinheiro, bool com_unidade)
{
    uvria_Opcao_painel_15 *op = &este->opcoes[indice];
    op->com_unidade = com_unidade;
    op->dinheiro = dinheiro;
    op->tipo = tipo;
    op->bloqueada = bloqueada;
    este->paineis[indice]->bloqueado = bloqueada;
    op->alinhamento = -1;
    op->passo = 1;
    op->escala = escala != -1.0f ? escala : 1.0f;
    op->valores = valores;
    op->textos = NULL;
    if (rotulos) {
        const int32_t quantos = total - inicio;
        op->textos = uvria_novo_vetor((uint32_t)(quantos * sizeof *op->textos), 0, 0);
        __builtin_memset(op->textos, 0, quantos * sizeof *op->textos);
        for (int32_t i = 0; i < quantos; ++i) {
            op->textos[i] = uvria_novo_vetor(16 * sizeof(uvria_letra), 0, 0);
            __builtin_memset(op->textos[i], 0, 16 * sizeof(uvria_letra));
            uvria_xsnprintf(op->textos[i], 16, u"%s", rotulos[i]);
        }
    }
    op->inicio = inicio;
    op->total = total;
    op->valor = valor;
    if (dinheiro) op->passo = 1;
}

/* fundo do rótulo: mais forte com o dedo em cima, avermelhado quando destacado */
static uint32_t cor_do_fundo(bool apertada, bool destacada)
{
    if (apertada) return destacada ? uvria_XMixCol(0xffe6293b, CINZA, 0.3f) : (uint32_t)CINZA;
    return uvria_XGSColour_AddPercentileAlpha(destacada ? uvria_XMixCol(0xffff0000, CINZA, 0.5f) : (uint32_t)CINZA, 0.7f);
}

static void acende_painel(uvria_CFEPanelMenu_15 *este, int32_t indice, float x, float base, float largura)
{
    uvria_CFEPanel_15 *painel = este->paineis[indice];
    const int32_t tipo = este->opcoes[indice].tipo;
    if (este->apertada == indice) painel->destaque = uvria_XMATH_Clamp(painel->destaque + 1, 0, 6);
    else if (painel->destaque > 0) painel->destaque = uvria_XMATH_Clamp(painel->destaque - 1, 0, 6);
    else return;
    const float quanto = (float)painel->destaque / 6.0f;
    if (tipo == COM_ROTULO || tipo == SO_VALOR) {
        uvria_FTS2D_SetBlendAdditive();
        const uint32_t cor = uvria_XGSColour_AddPercentileAlpha(0xff202020, quanto);
        uvria_FEBU_Highlight(x, base - este->altura, largura, este->altura, cor);
        uvria_FTS2D_SetBlendModulate();
    } else uvria_CFEPanel_RenderHighlight(painel, quanto);
}

static uvria_TRect area(uvria_CFEPanel_15 *painel)
{
    uvria_TRect r;
    r.x = uvria_CFEComponent_GetDrawX(&painel->peca);
    r.y = uvria_CFEComponent_GetDrawY(&painel->peca);
    r.largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    r.altura = uvria_CFEComponent_GetDrawH(&painel->peca);
    return r;
}

/* _ZN12CFEPanelMenu12RenderOptionEif @001f99a8

 * este.opcoes.valor=0..6 este.opcoes.inicio=0..1 este.opcoes.valores=0,0,1 este.opcoes.valores=[8] este.opcoes.textos=[8] este.opcoes.textos=0,0,0,1 ret(uvria_FTSstring)=texto:Som|Nome uvria_CFEPanelMenu_GetOptionTextX.alinhamento=0..2 */
void uvria_CFEPanelMenu_RenderOption(uvria_CFEPanelMenu_15 *este, int32_t indice, float nao_usado)
{
    (void)nao_usado;
    const uvria_Opcao_painel_15 *op = &este->opcoes[indice];
    uvria_CFEPanel_15 *painel = este->paineis[indice];
    const float x = uvria_CFEComponent_GetDrawX(&painel->peca);
    float base = uvria_CFEComponent_GetDrawY(&este->peca);
    base += uvria_CFEComponent_GetDrawY(&painel->peca);
    base += uvria_CFEComponent_GetDrawH(&painel->peca);
    float largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    uvria_CFEPanel_RenderGetCreditsAnimation(painel);
    acende_painel(este, indice, x, base, largura);
    if (este->selecionada == indice && este->selecao_fixa) {
        uvria_TRect r = area(painel);
        uvria_FTS2D_DrawRectCol(r.x, r.y, r.largura, r.altura, 0xff1c619f);
        r = area(painel);
        uvria_FTS2D_DrawBox(r.x, r.y, r.largura, r.altura, UINT32_MAX, 1.0f);
    }

    if (este->mostra_rotulo) {
        const uint32_t cor = op->bloqueada ? 0xff808080 : UINT32_MAX;
        const int32_t numero = (int32_t)(intptr_t)op->rotulo;
        const bool com_valor = op->tipo == COM_ROTULO || op->tipo == SO_VALOR;
        float topo = base - este->altura;
        uvria_letra texto[128] = { 0 };
        const float x_caixa = uvria_CFEComponent_GetDrawX(&painel->peca), largura_caixa = uvria_CFEComponent_GetDrawW(&painel->peca);
        uvria_FEBU_RoundedBox_coordenadas(x_caixa + 1.0f, topo - 1.0f, largura_caixa - 2.0f, este->altura, cor_do_fundo(este->apertada == indice, op->destacada), 1, 0.0f, 15, 1.0f, 0, PRETO);

        if (numero != -1) {
            uvria_Imagem_2d imagem = { 0 };
            float lado = 0.0f;
            if (op->imagem) {
                uvria_FETU_GetImage(&imagem, op->imagem, 0, -1, 0, 0);
                lado = imagem.meia_largura > 0 ? 16.0f : (float)imagem.meia_largura;
            }
            if (este->tem_rotulos) uvria_xstrlcpy(texto, uvria_FTSstring(numero), 128);
            else if (op->rotulo) uvria_xstrlcpy(texto, op->rotulo, 128);
            uvria_FESU_Capitalize(texto, texto, 128);
            int32_t alinhamento;
            float tx = uvria_CFEPanelMenu_GetOptionTextX(este, indice, &alinhamento);
            uvria_FESU_SetFont(1);
            if (op->imagem) largura -= lado + 2.0f;
            largura -= 2.0f;
            uvria_FESU_SetFontScaleForWidth(texto, (int32_t)largura - 3, -1.0f);
            const uvria_CXGSVector32x2 medida = uvria_XGSFont_GetUnicodeTextDimensions(texto);
            topo -= 1.5f;
            if (op->imagem) {                               /* à esquerda do texto, com sombra */
                tx = (lado + 2.0f) * 0.5f + tx;
                float ix = tx - lado * 0.5f - 2.0f;
                if (alinhamento == 1) ix -= medida.x;
                else if (alinhamento == 2) ix += medida.x * -0.5f;
                ix = ix - lado * 0.5f - 1.0f;
                const float iy = topo + (este->altura - lado) * 0.5f;
                uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, ix, iy + 0.5f, lado, lado, 0);
                uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, ix, iy, lado, lado, cor);
            }
            const float ty = topo + este->altura * 0.5f - medida.y * 0.5f;
            uvria_XGS2D_EndBatch();
            uvria_XGS2D_BeginBatch();
            if (com_valor) tx += largura * -0.25f;
            uvria_XGSFont_SetAlign(2);
            uvria_XGSFont_SetColour(0, 0);
            uvria_XGSFont_PrintfUnicode(tx, ty + 0.5f, u"%s", texto);
            uvria_XGSFont_SetColour(cor, cor);
            uvria_XGSFont_PrintfUnicode(tx, ty, u"%s", texto);
        }

        if (com_valor) {
            uvria_Imagem_2d seta;
            const float ax = numero != -1 ? x + largura * 0.5f : x;
            uvria_FETU_GetImage(&seta, "arrow_Left.png", 0, -1, 0, 0);
            uvria_FTS2D_DrawTexScaleCol_imagem(&seta, ax + este->espaco, (este->altura - 16.0f) * 0.5f + topo, 16.0f, 16.0f, UINT32_MAX);
            uvria_FETU_GetImage(&seta, "arrow_right.png", 0, -1, 0, 0);
            uvria_FTS2D_DrawTexScaleCol_imagem(&seta, x + largura - este->espaco - 16.0f, (este->altura - 16.0f) * 0.5f + topo, 16.0f, 16.0f, UINT32_MAX);
            uvria_FESU_SetFont(2);
            uvria_XGSFont_SetAlign(op->alinhamento == -1 ? 2 : op->alinhamento);
            uvria_XGSFont_SetColour(UINT32_MAX, 0);
            const int32_t valor = *op->valor;
            if (op->valores && op->valores[valor] != -1) uvria_FESU_Capitalize(texto, uvria_FTSstring(op->valores[valor]), 128);
            else if (op->textos) uvria_xsnprintf(texto, 128, op->textos[valor - op->inicio], valor);
            else if (op->com_unidade) uvria_xsnprintf(texto, 128, u"%i %s", valor, uvria_FTSstring(0x758));
            else if (op->dinheiro) {
                const int32_t em_moeda = uvria_CCompFinance_GetConvertedMoneyValue(valor, 0, -1);
                uvria_xsprintf_c(texto, "%s", uvria_FESU_GetMoneyString(valor, -1, em_moeda > 1000000 && em_moeda < 10000000 ? 2 : 1, -1, true));
            } else uvria_xsnprintf(texto, 128, u"%i", valor);
            uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(largura * 0.3f), -1.0f);
            const uvria_CXGSVector32x2 medida = uvria_XGSFont_GetUnicodeTextDimensions(texto);
            uvria_XGSFont_PrintfUnicode(uvria_CFEPanelMenu_GetOptionSettingX(este, indice), este->altura * 0.5f + topo - medida.y * 0.5f, u"%s", texto);
        }
    }
    if (painel->vip) {
        const uvria_TRect r = area(painel);
        uvria_FEBU_VipLogo(r.x, r.y, r.largura, r.altura);
    }
}
