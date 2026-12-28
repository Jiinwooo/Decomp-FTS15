/* Menu de opções: criação, ajuste de cada opção, toque nas setas e desenho da linha. */
#include "uvria_CFEMenu_15.h"
#include "uvria_FTS2D.h"

typedef struct { uint8_t desconhecido_0[0x20 + UVRIA_PONTEIROS(5)]; int32_t qual; } uvria_Tela_do_menu_15;
typedef struct { uint8_t desconhecido_0[4]; const uvria_Tela_do_menu_15 *telas[16]; int32_t ids[16], sentido, destino, total_telas; } uvria_Contexto_do_menu_15;
UVRIA_LAYOUT32(uvria_Contexto_do_menu_15, total_telas, 0x8c);
typedef struct { void *base, *tipo; uvria_CFEComponent_vt vt; } uvria_Tabela_CFEMenu_15;
enum { BOTAO, COM_ROTULO, SO_VALOR };
enum { COR_DESLIGADA = 0x4b0a0a0a, COR_SETA_APERTADA = 0xff2171bb };

UVRIA_JOGO(_ZTV7CFEMenu) extern const uvria_Tabela_CFEMenu_15 uvria_vt_CFEMenu;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_do_menu_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern void *uvria_CFEComponent_cria(void *este);
UVRIA_JOGO(_ZN7CFEMenu5SetupEiii) extern void uvria_CFEMenu_Setup(void *este, int32_t total, int32_t colunas, int32_t inteiras);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern bool uvria_CFEComponent_Scroller_Process_Component(void *este);
UVRIA_JOGO(_ZN12CFEComponent17Scroller_IsMovingEv) extern bool uvria_CFEComponent_Scroller_IsMoving(const void *este);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x, float *y);
UVRIA_JOGO(_ZN7CFEMenu13GetOptionRectEi) extern uvria_TRect uvria_CFEMenu_GetOptionRect(void *este, int32_t indice);
UVRIA_JOGO(_Z15XMATH_WrapLimitiii) extern int32_t uvria_XMATH_WrapLimit(int32_t v, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(void *este, int32_t item);
UVRIA_JOGO(MP_cMyProfile) extern uint8_t uvria_MP_cMyProfile[1];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN8CContext22PurchaseVIPPassMessageEPKw) extern void uvria_CContext_PurchaseVIPPassMessage(const uvria_letra *);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor, bool para_libra, int32_t time);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z14FEBU_Highlightffffi) extern void uvria_FEBU_Highlight(float x, float y, float w, float h, int32_t cor);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z12FEBU_VipLogoffff) extern void uvria_FEBU_VipLogo(float x, float y, float w, float h);

/* _ZN7CFEMenuC1EiPiii10EMenuStyle @001f16a0
*/
uvria_CFEMenu_15 *uvria_CFEMenu_cria(uvria_CFEMenu_15 *este, int32_t total, const int32_t *itens, int32_t colunas, int32_t linhas_inteiras, int32_t estilo)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = &uvria_vt_CFEMenu.vt;
    este->opcoes = NULL;
    este->estilo = estilo;
    uvria_CFEMenu_Setup(este, total, colunas, linhas_inteiras);
    for (int32_t i = 0; i < este->total; ++i) {
        if (itens && !itens[i]) continue;                   /* 0 = linha sem texto definido */
        este->opcoes[i].rotulo = itens ? itens[i] : -1;
        este->tem_rotulos = true;
    }
    este->quadros = 0;
    este->como_esta = false;
    este->fonte = 2;
    return este;
}

/* _ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi @001f1ea8
*/
void uvria_CFEMenu_SetOption(uvria_CFEMenu_15 *este, int32_t indice, int32_t tipo, bool bloqueada, const int32_t *valores, int32_t inicio, int32_t total, int32_t *valor, float escala, const uvria_letra *const *rotulos, int32_t formato)
{
    uvria_Opcao_menu_15 *op = &este->opcoes[indice];
    op->formato = formato;
    op->tipo = tipo;
    if (tipo == COM_ROTULO || tipo == SO_VALOR) este->quadros = 0;
    op->bloqueada = bloqueada;
    op->alinhamento = -1;
    op->passo = 1;
    op->linha_inteira = indice < este->linhas_inteiras;
    if (escala != -1.0f) op->escala = escala;
    else if ((este->colunas != 1 && indice >= este->linhas_inteiras) || tipo == COM_ROTULO || tipo == SO_VALOR) op->escala = 1.0f;
    else op->escala = 1.4f;
    op->valores = valores;
    op->textos = NULL;
    if (rotulos) {
        op->textos = uvria_novo_vetor((uint32_t)(total * sizeof *op->textos), 0, 0);
        __builtin_memset(op->textos, 0, total * sizeof *op->textos);
        for (int32_t i = 0; i < total; ++i) {
            op->textos[i] = uvria_novo_vetor(64 * sizeof(uvria_letra), 0, 0);
            __builtin_memset(op->textos[i], 0, 64 * sizeof(uvria_letra));
            uvria_xsnprintf(op->textos[i], 64, u"%s", rotulos[i]);
        }
    }
    op->inicio = inicio;
    op->total = total;
    op->valor = valor;
    if (formato & (MENU_DINHEIRO_OU_NADA | MENU_DINHEIRO)) op->passo = 1;
}

static bool dentro(uvria_TRect r, float x, float y)
{
    return x >= r.x && x <= r.x + r.largura && y >= r.y && y <= r.y + r.altura;
}

/* faixa da seta esquerda: começa na metade direita quando a linha tem rótulo */
static bool na_seta_esquerda(const uvria_Opcao_menu_15 *op, uvria_TRect r, float x, float y)
{
    if (op->tipo == COM_ROTULO && op->rotulo != -1) r.x += r.largura * 0.5f;
    r.largura *= 0.125f;
    return dentro(r, x, y);
}

static bool na_seta_direita(uvria_TRect r, float x, float y)
{
    r.x += r.largura * 7.0f * 0.125f;
    r.largura *= 0.125f;
    return dentro(r, x, y);
}

static void muda(uvria_CFEMenu_15 *este, int32_t i, int32_t lado)
{
    este->mudancas[i].alterada = true;
    este->mudancas[i].valor = lado;
}

/* _ZN7CFEMenu7ProcessEv @001f2084

 * ret(uvria_CFEMenu_GetOptionRect.x)=0..3 ret(uvria_CFEMenu_GetOptionRect.y)=0..3 ret(uvria_CFEMenu_GetOptionRect.largura)=16..24 ret(uvria_CFEMenu_GetOptionRect.altura)=16..24
 * uvria_CFETouchPointer_GetPosition_SoftwareViewport.x=0..28 uvria_CFETouchPointer_GetPosition_SoftwareViewport.y=0..26 */
bool uvria_CFEMenu_Process(uvria_CFEMenu_15 *este)
{
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    __builtin_memset(este->mudancas, 0, este->total * sizeof *este->mudancas);
    if (!este->peca.desconhecido_1c[0]) return false;         /* peça ligada */
    if (uvria_CFEComponent_Scroller_IsMoving(&este->peca)) {
        este->selecao = -1;
        return false;
    }
    bool soltou = uvria_CFETouchPointer_Released(), repete = false;
    float x, y, vezes = 1.0f;
    if (uvria_CFETouchPointer_HeldDown()) {
        este->apertada = -1;
        uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
        for (int32_t i = 0; i < este->total; ++i) {
            const uvria_Opcao_menu_15 *op = &este->opcoes[i];
            uvria_TRect r = uvria_CFEMenu_GetOptionRect(este, i);
            if (op->tipo != COM_ROTULO && op->tipo != SO_VALOR) {
                if (dentro(r, x, y)) este->apertada = i;
                continue;
            }
            bool na_seta = false;
            uvria_TRect esquerda = r;
            if (op->rotulo != -1) esquerda.x += r.largura * 0.5f;
            esquerda.largura = r.largura * 0.125f;
            if (dentro(esquerda, x, y)) {
                este->apertada = i;
                este->seta_esquerda = na_seta = true;
            }
            if (na_seta_direita(r, x, y)) {
                este->apertada = i;
                este->seta_esquerda = false;
                na_seta = true;
            }
            if (op->repetir && na_seta) {
                if (vezes == 1.0f && este->quadros > 69) vezes = 5.0f;     /* segurou bastante: de 5 em 5 */
                if (este->quadros > 8) repete = true;
                ++este->quadros;
            }
        }
    }
    if (soltou) {
        este->apertada = -1;
        este->quadros = 0;
    } else if (!repete) {
        if (uvria_CFETouchPointer_HeldDown()) {
            uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
            for (int32_t i = 0; i < este->total; ++i) {
                const uvria_Opcao_menu_15 *op = &este->opcoes[i];
                if (op->bloqueada) continue;
                uvria_TRect r = uvria_CFEMenu_GetOptionRect(este, i);
                if (op->tipo == COM_ROTULO && op->rotulo != -1) {
                    r.largura *= 0.5f;
                    r.x += r.largura;
                }
                if (dentro(r, x, y)) return false;
            }
        }
        este->selecao = -1;
        return false;
    }

    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
    for (int32_t i = 0; i < este->total; ++i) {
        const uvria_Opcao_menu_15 *op = &este->opcoes[i];
        if (op->bloqueada) continue;
        uvria_TRect r = uvria_CFEMenu_GetOptionRect(este, i);
        if (!dentro(r, x, y)) continue;
        if (op->tipo == SO_VALOR) {
            if (x <= r.x + r.largura * 0.125f) {
                if (op->total != -1) *op->valor = uvria_XMATH_WrapLimit((int32_t)((float)*op->valor - vezes * (float)op->passo), op->inicio, op->total - 1);
                else if (*op->valor > 0) --*op->valor;
                muda(este, i, -1);
            }
            if (na_seta_direita(r, x, y)) {
                if (op->total != -1) *op->valor = uvria_XMATH_WrapLimit((int32_t)((float)*op->valor + vezes * (float)op->passo), op->inicio, op->total - 1);
                else ++*op->valor;
                muda(este, i, 1);
            }
        } else if (op->tipo == COM_ROTULO) {
            if (op->vip && !uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile, 0)) {
                uvria_letra texto[256];
                uvria_xsnprintf(texto, 256, u"%s\n\n%s", uvria_FTSstring(i == 1 ? 0x9c2 : 0x9c3), uvria_FTSstring(0x994));
                if (i == 1 || i == 6) {
                    uvria_UNLOCKABLES_eVIPUnlockTrigger = i == 1 ? 5 : 6;
                    uvria_CREDITS_ePurchaseTrigger = 1;
                }
                uvria_CContext_PurchaseVIPPassMessage(texto);
            } else {
                if (na_seta_esquerda(op, r, x, y)) {
                    if ((op->formato & MENU_DINHEIRO_OU_NADA) && !*op->valor) *op->valor = -1;
                    else *op->valor = uvria_XMATH_WrapLimit((int32_t)((float)*op->valor - vezes * (float)op->passo), op->inicio, op->total - 1);
                    muda(este, i, -1);
                }
                if (na_seta_direita(r, x, y)) {
                    if ((op->formato & (MENU_DINHEIRO_OU_NADA | MENU_DINHEIRO)) && *op->valor == -1) *op->valor = 0;
                    else *op->valor = uvria_XMATH_WrapLimit((int32_t)((float)*op->valor + vezes * (float)op->passo), op->inicio, op->total - 1);
                    muda(este, i, 1);
                }
            }
        } else if (!repete) {
            uvria_SNDFE_PlaySFX(0, 1.0f);
            este->selecao = i;
            este->apertada = -1;
            return true;
        }
        if (este->mudancas[i].alterada) {
            uvria_SNDFE_PlaySFX(1, 1.0f);
            este->selecao = i;
        }
    }
    return false;
}

static void escreve(int32_t fonte, const uvria_Opcao_menu_15 *op)
{
    uvria_FESU_SetFont(fonte);
    uvria_FESU_SetFontScale(op->escala == 0.0f ? 1.0f : op->escala, -1.0f);
}

/* _ZN7CFEMenu12RenderOptionEif @001f2a44 : tem_rotulos é sempre verdadeiro no jogo. Só o construtor que recebia textos prontos o desligava, e ninguém o chama:
 * por isso o rótulo aqui é sempre número, e a leitura dele como texto fica de fora. Em 0x1f30b8 o tipo teria de ser
 * outro que não 1 nem 2, e só esses dois chegam ali.

 * trecho_morto=0x1f2a9c..0x1f2aac,0x1f2db8..0x1f2dc0,0x1f30b8 ret(uvria_FTSstring)=texto:Som|Vibrar */
void uvria_CFEMenu_RenderOption(uvria_CFEMenu_15 *este, int32_t indice, float nao_usado)
{
    (void)nao_usado;
    const uvria_Opcao_menu_15 *op = &este->opcoes[indice];
    const uvria_TRect r = uvria_CFEMenu_GetOptionRect(este, indice);
    const bool com_rotulo = op->rotulo >= 0;
    uvria_Imagem_2d seta = { 0 };
    uvria_letra texto[128];

    uvria_FTS2D_DrawRectCol(r.x, r.y, r.largura, r.altura, op->cor_fundo);
    if (op->passo && (op->total - op->inicio) / op->passo > 1 && (op->tipo == COM_ROTULO || op->tipo == SO_VALOR)) {
        const uint32_t cor = op->bloqueada ? COR_DESLIGADA : op->cor_seta;
        const bool apertada = este->apertada == indice;
        const float y = r.y + (r.altura - 16.0f) * 0.5f;
        float esquerda, direita = r.x + r.largura - 16.0f;
        if (op->tipo == SO_VALOR) {
            esquerda = r.x + 1.0f;
            direita -= 1.0f;
        } else {
            esquerda = (com_rotulo ? r.x + r.largura * 0.5f : r.x) + este->espaco - 8.0f;
            direita -= este->espaco;
        }
        uvria_FETU_GetImage(&seta, "arrow_left.png", 0, -1, 0, 0);
        uvria_FTS2D_DrawTexScaleCol_imagem(&seta, esquerda, y, 16.0f, 16.0f, apertada && este->seta_esquerda ? COR_SETA_APERTADA : cor);
        uvria_FETU_GetImage(&seta, "arrow_right.png", 0, -1, 0, 0);
        uvria_FTS2D_DrawTexScaleCol_imagem(&seta, direita, y, 16.0f, 16.0f, apertada && !este->seta_esquerda ? COR_SETA_APERTADA : cor);
    }

    const uint32_t cor_texto = op->bloqueada ? UINT32_MAX : op->cor_texto;
    if (com_rotulo) {
        uvria_xsnprintf(texto, 128, u"%s", uvria_FTSstring(op->rotulo));
        if (!este->como_esta) uvria_FESU_Capitalize(texto, texto, 128);
        escreve(este->fonte, op);
        const uvria_TRect lugar = uvria_CFEMenu_GetOptionRect(este, indice);
        static const int32_t alinhamentos[3] = { 2, 0, 2 };
        int32_t lado = op->alinhamento;
        if (lado == -1) lado = (uint32_t)op->tipo < 3 ? alinhamentos[op->tipo] : 0;
        const float x = lado == 2 ? lugar.x + lugar.largura * 0.5f : lado ? lugar.x + lugar.largura - 10.0f : lugar.x + 10.0f;
        if (op->tipo == BOTAO) uvria_FESU_SetFontScaleForWidth(texto, (int32_t)r.largura - 10, -1.0f);
        else if (op->tipo == COM_ROTULO)       /* até a seta da esquerda */
            uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(este->espaco + (r.x + r.largura * 0.5f) - (float)(seta.meia_largura / 2) - (x + 1.0f)), -1.0f);
        const uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensions(texto);
        uvria_XGS2D_EndBatch();
        uvria_XGS2D_BeginBatch();
        uvria_XGSFont_SetAlign(lado);
        uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor_texto, uvria_CFEComponent_s_fAlpha_General), 0);
        uvria_XGSFont_PrintfUnicode(x, r.y + (r.altura - tamanho.y) * 0.5f, u"%s", texto);
    }

    if (op->valor && (op->tipo == COM_ROTULO || op->tipo == SO_VALOR)) {
        escreve(este->fonte, op);
        uvria_XGSFont_SetAlign(op->alinhamento == -1 ? 2 : op->alinhamento);
        const int32_t valor = *op->valor;
        if (op->valores && op->valores[valor] != -1) uvria_xstrlcpy(texto, uvria_FTSstring(op->valores[valor]), 128);
        else if (op->textos) uvria_xstrlcpy(texto, op->textos[valor], 128);
        else if (op->formato & MENU_COM_UNIDADE) uvria_xsnprintf(texto, 128, u"%i %s", valor, uvria_FTSstring(0x758));
        else if (op->formato & (MENU_DINHEIRO_OU_NADA | MENU_DINHEIRO)) {
            const int32_t em_moeda = uvria_CCompFinance_GetConvertedMoneyValue(valor, 0, -1);
            if (valor == -1) uvria_xsnprintf(texto, 128, u"%s", uvria_FTSstring(0x67d));
            else if (!valor && (op->formato & MENU_DINHEIRO_OU_NADA)) uvria_xsnprintf(texto, 128, u"%s", uvria_FTSstring(0x8dc));
            else uvria_xsprintf_c(texto, "%s", uvria_FESU_GetMoneyString(valor, -1, em_moeda > 1000000 && em_moeda < 10000000 ? 2 : 1, -1, true));
        } else uvria_xsnprintf(texto, 128, u"%i", valor);
        if (!este->como_esta) uvria_FESU_Capitalize(texto, texto, 128);
        if (op->tipo == COM_ROTULO) uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(r.largura * 6.0f * 0.125f), -1.0f);
        else uvria_FESU_SetFontScaleForWidth(texto, 128, -1.0f);
        const uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensions(texto);
        const uvria_TRect lugar = uvria_CFEMenu_GetOptionRect(este, indice);
        float x = lugar.x + lugar.largura * 0.5f;
        if (op->tipo != COM_ROTULO) x += 1.0f;
        else if (op->rotulo != -1) x = lugar.x + lugar.largura * 3.0f * 0.25f - 2.0f;
        const uvria_Contexto_do_menu_15 *jogo = uvria_CContext_ms_pThis;
        const uvria_Tela_do_menu_15 *tela = jogo->total_telas > 0 ? jogo->telas[jogo->total_telas - 1] : NULL;
        if (!(tela && indice == 6 && tela->qual == 2 && uvria_CMessageBoxHandler_GetActive())) {
            uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor_texto, uvria_CFEComponent_s_fAlpha_General), 0);
            uvria_XGSFont_PrintfUnicode(x, r.y + r.altura * 0.5f - tamanho.y * 0.5f, u"%s", texto);
        }
    }

    if (!op->bloqueada && este->apertada == indice && (uint32_t)op->tipo > SO_VALOR) {
        uvria_FTS2D_SetBlendAdditive();
        uvria_FEBU_Highlight(r.x, r.y, r.largura, r.altura, 0xff202020);
        uvria_FTS2D_SetBlendModulate();
    }
    if (op->vip) uvria_FEBU_VipLogo(r.x, r.y, r.largura, r.altura);
}

/* _ZN7CFEMenu16SetBackgroundColEj @001f1d54
*/
void uvria_CFEMenu_SetBackgroundCol(uvria_CFEMenu_15 *este, uint32_t cor)
{
    for (int32_t i = 0; i < este->total; ++i) este->opcoes[i].cor_fundo = cor;
}
