extern float uvria_rodape_ios;
/* Botão de ajuda do rodapé: criação e desenho, com os casos especiais (redes, nível, créditos e finanças). */
#include "uvria_CFEHelpText_15.h"
#include "uvria_FTS2D.h"

typedef struct {
    int32_t lugar;              /* 0..3 = coluna no alto; 4..7 = coluna no rodapé */
    bool tem_imagem;
    char imagem[64], imagem_acesa[64];
    int32_t texto;
} uvria_TButtonDefaultInfo_15;
UVRIA_LAYOUT_FIXO(uvria_TButtonDefaultInfo_15, imagem_acesa, 0x45);
UVRIA_TAMANHO_FIXO(uvria_TButtonDefaultInfo_15, 0x8c);
typedef struct { uint8_t desconhecido_0[0x8a8d + UVRIA_PONTEIROS(6)]; bool premio_facebook, premio_twitter; uint8_t desconhecido_8a8f[5]; int32_t xp; } uvria_Perfil_ajuda_15;
UVRIA_LAYOUT32(uvria_Perfil_ajuda_15, xp, 0x8a94);
enum { COM_IMAGEM = 0x74b7ff, SEMPRE_VISIVEL = 1 << AJUDA_CREDITOS | 1 << AJUDA_INGRESSO | 1 << AJUDA_NIVEL };    /* um bit por botão */
enum { MOSTRA_CREDITOS, ENTRAM_FINANCAS, MOSTRA_FINANCAS, ENTRAM_CREDITOS };

UVRIA_JOGO(HT_tButtonDefaultInfo) extern const uvria_TButtonDefaultInfo_15 uvria_HT_tButtonDefaultInfo[TOTAL_AJUDAS];
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN8CCredits13ms_eAnimStateE) extern int32_t uvria_CCredits_ms_eAnimState;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_ajuda_15 uvria_MP_cMyProfile;
UVRIA_JOGO(dado_007307bc) extern int32_t uvria_quadros_do_rodape;
UVRIA_JOGO(dado_007307c0) extern int32_t uvria_fase_do_rodape;
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_ZN8CFEPanel10GetColumnXEi) extern int32_t uvria_CFEPanel_GetColumnX(int32_t coluna);
UVRIA_JOGO(_ZN8CFEPanel10GetColumnWEi) extern int32_t uvria_CFEPanel_GetColumnW(int32_t coluna);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(void *este, float x, float y, int32_t ancora, void *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(void *este, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(void *este, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent15GetDrawPositionERfS0_) extern void uvria_CFEComponent_GetDrawPosition(void *este, float *x, float *y);
UVRIA_JOGO(_ZN12CFEComponent17GetDrawDimensionsERfS0_) extern void uvria_CFEComponent_GetDrawDimensions(const void *este, float *largura, float *altura);
UVRIA_JOGO(_ZN12CFEComponent16SetTouchPositionEff) extern void uvria_CFEComponent_SetTouchPosition(void *este, float x, float y);
UVRIA_JOGO(_Z14FEBU_Highlightffffi) extern void uvria_FEBU_Highlight(float x, float y, float w, float h, int32_t cor);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN8CCredits13RenderCreditsEffbf) extern void uvria_CCredits_RenderCredits(float x, float y, bool a, float alfa);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float v, float a, float b, float c, float d);
UVRIA_JOGO(_ZN7CSeason10GetFinanceEv) extern void * uvria_CSeason_GetFinance(void);
UVRIA_JOGO(_ZN7CSeason13RenderFinanceEffbf) extern void uvria_CSeason_RenderFinance(float x, float y, bool visivel, float escala);
UVRIA_JOGO(_Z14FEBU_ButtonBoxffffj) extern void uvria_FEBU_ButtonBox(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int uvria_CConfig_GetVar(int variavel);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float x, float y, const uvria_letra *texto);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(void *imagem, float x, float y, float w, float h);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float, float, float, float, uvria_letra *, uint32_t, bool, bool);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN20CXGSSocialNetworking8LoggedInEi) extern bool uvria_CXGSSocialNetworking_LoggedIn(int32_t rede);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(void *este);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_ZN10CMyProfile23GetCurXPLevelBoundariesERiS0_) extern void uvria_CMyProfile_GetCurXPLevelBoundaries(void *este, int32_t *minimo, int32_t *maximo);
UVRIA_JOGO(_ZN10CMyProfile13GetCurXPLevelEv) extern int32_t uvria_CMyProfile_GetCurXPLevel(void *este);
UVRIA_JOGO(_Z10FEBU_XPBarffffiRi22ECreditRewardAnimStateji) extern bool uvria_FEBU_XPBar(float x, float y, float w, float h, int32_t xp, int32_t *quadro, int32_t estado, uint32_t cor, int32_t nivel);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket17TimerGetRemainingEv) extern uint32_t uvria_CXSyncPacket_TimerGetRemaining(void);
UVRIA_JOGO(_Z14XGSFont_PrintfffPKcz) extern void uvria_XGSFont_Printf(float x, float y, const char *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);

/* _ZN11CFEHelpText4InitE15EHelpTextButtonPKwiii @001e8150 : 0x1e8298 seria um lugar maior que 7, que a tabela não tem. */
void uvria_CFEHelpText_Init(uvria_CFEHelpText_15 *este, int32_t tipo, const uvria_letra *texto, int32_t indice, int32_t nao_usado, int32_t linha)
{
    (void)nao_usado;
    este->tipo = tipo;
    este->indice = indice;
    este->quadro_xp = 0;
    uvria_xsnprintf(este->texto, 256, u"%s", texto ? texto : uvria_FTSstring(uvria_HT_tButtonDefaultInfo[tipo].texto));
    uvria_FESU_Capitalize(este->texto, este->texto, 256);
    este->inativo = false;
    const uvria_TButtonDefaultInfo_15 *padrao = &uvria_HT_tButtonDefaultInfo[tipo];
    if (COM_IMAGEM >> tipo & 1) {                           /* só para deixar carregada */
        uvria_Imagem_2d imagem;
        uvria_FETU_GetImage(&imagem, padrao->imagem, 0, -1, 0, 0);
    }
    float x = -1.0f, y = -1.0f, largura = 0.0f;
    const bool inferior = padrao->lugar>=4 && padrao->lugar<=7;
    if (inferior) y = uvria_CContext_s_fViewportHeight - 22.0f - uvria_rodape_ios;
    else if ((uint32_t)padrao->lugar < 4) y = linha > 0 ? (float)(linha + 1) : 1.5f;
    if ((uint32_t)padrao->lugar <= 7) {
        x = (float)uvria_CFEPanel_GetColumnX(padrao->lugar % 4);
        largura = (float)uvria_CFEPanel_GetColumnW(padrao->lugar % 4);
    }
    uvria_CFEComponent_SetPosition(&este->peca, x, y, 0, NULL);
    if (tipo == AJUDA_SO_TEXTO) {                           /* ocupa as duas primeiras colunas */
        const int32_t inicio = uvria_CFEPanel_GetColumnX(1);
        const int32_t fim = uvria_CFEPanel_GetColumnW(1) + inicio;
        largura = (float)(fim - uvria_CFEPanel_GetColumnX(0));
    }
    uvria_CFEComponent_SetDrawDimensions(&este->peca, largura, 20.0f);
    uvria_CFEComponent_SetTouchDimensions(&este->peca, largura, 20.0f);
    float altura;
    uvria_CFEComponent_GetDrawPosition(&este->peca, &x, &y);
    uvria_CFEComponent_GetDrawDimensions(&este->peca, &largura, &altura);
    if(inferior){
        // A área de cada botão alcança a borda, incluindo o espaço sob seu rótulo.
        uvria_CFEComponent_SetTouchPosition(&este->peca, x-1.0f, y-2.0f);
        uvria_CFEComponent_SetTouchDimensions(&este->peca, largura+2.0f, altura+6.0f+uvria_rodape_ios);
        return;
    }
    uvria_CFEComponent_SetTouchPosition(&este->peca, x, y - 1.0f);
    uvria_CFEComponent_SetTouchDimensions(&este->peca, largura, altura + 1.0f + 5.0f);
}

/* largura da imagem nessa altura, sem deformar */
static int32_t largura_na_altura(const uvria_Imagem_2d *i, float altura)
{
    return i->meia_altura ? (int32_t)(altura / (float)i->meia_altura * (float)i->meia_largura) : 0;
}

static void acende(float x, float y, float largura)
{
    uvria_FEBU_Highlight(x, y, largura, 20.0f, 0xff202020);
    uvria_FTS2D_SetBlendModulate();
}

/* créditos e finanças se revezam no mesmo lugar, com troca gradual */
static void desenha_creditos(float x, float y, bool apertado)
{
    const float desce = apertado ? 2.0f : 0.0f;
    if (!uvria_CSeason_GetActive() || !uvria_CSeason_GetIsManagerMode()) {
        uvria_CCredits_RenderCredits(x - 3.0f, y + desce, apertado, 1.0f);
        return;
    }
    if (uvria_CCredits_ms_eAnimState == 1) {                /* o saldo está mudando: mostra os créditos já */
        uvria_fase_do_rodape = MOSTRA_CREDITOS;
        uvria_quadros_do_rodape = 1;
    } else if (uvria_fase_do_rodape == ENTRAM_FINANCAS || uvria_fase_do_rodape == ENTRAM_CREDITOS) {
        const bool some = uvria_fase_do_rodape == ENTRAM_FINANCAS;
        const float quadro = (float)uvria_quadros_do_rodape;
        const float dos_creditos = uvria_XMATH_InterpolateClampFloat(quadro, 0.0f, 60.0f, some ? 1.0f : 0.0f, some ? 0.0f : 1.0f);
        const float das_financas = uvria_XMATH_InterpolateClampFloat(quadro, 0.0f, 60.0f, some ? 0.0f : 1.0f, some ? 1.0f : 0.0f);
        uvria_CCredits_RenderCredits(x, y + desce, apertado, dos_creditos);
        if (uvria_CSeason_GetFinance()) uvria_CSeason_RenderFinance(x, y + desce, apertado, das_financas);
        if (uvria_quadros_do_rodape++ >= 59) uvria_fase_do_rodape = uvria_fase_do_rodape == ENTRAM_FINANCAS ? MOSTRA_FINANCAS : MOSTRA_CREDITOS;
        return;
    } else if ((uint32_t)uvria_fase_do_rodape > ENTRAM_CREDITOS) return;
    else ++uvria_quadros_do_rodape;

    if (uvria_fase_do_rodape == MOSTRA_CREDITOS) uvria_CCredits_RenderCredits(x, y + desce, apertado, 1.0f);
    else uvria_CSeason_RenderFinance(x, y + desce, apertado, 1.0f);
    if (uvria_quadros_do_rodape < 200) return;
    if (uvria_fase_do_rodape != MOSTRA_CREDITOS) uvria_fase_do_rodape = ENTRAM_CREDITOS;
    else if (!uvria_CCredits_ms_eAnimState) uvria_fase_do_rodape = ENTRAM_FINANCAS;
    else return;
    uvria_quadros_do_rodape = 0;
}

/* botão de rede social, com os créditos que ela ainda paga */
static void desenha_rede(uvria_CFEHelpText_15 *este, float x, float y, uvria_Imagem_2d *imagem, int32_t icone, uint32_t cor)
{
    uvria_CFEComponent *peca = &este->peca;
    uvria_FEBU_ButtonBox(x, y, uvria_CFEComponent_GetDrawW(peca), 20.0f, cor);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UINT32_MAX, 0);
    uvria_FESU_SetFontScaleForWidth(este->texto, (int32_t)(uvria_CFEComponent_GetDrawW(peca) - (float)icone - 6.0f), -1.0f);
    int32_t premio = 0;
    if (este->tipo == AJUDA_FACEBOOK && !uvria_MP_cMyProfile.premio_facebook && uvria_CConfig_GetVar(0xad) > 0) premio = uvria_CConfig_GetVar(0xad);
    if (este->tipo == AJUDA_TWITTER && !uvria_MP_cMyProfile.premio_twitter && uvria_CConfig_GetVar(0xae) > 0) premio = uvria_CConfig_GetVar(0xae);
    uvria_letra ganho[8];
    uvria_xsnprintf(ganho, 8, u"+%i", premio);
    uvria_FESU_SetFont(0);
    const uvria_CXGSVector32x2 do_ganho = uvria_XGSFont_GetUnicodeTextDimensions(ganho);
    uvria_FESU_SetFont(1);
    const uvria_CXGSVector32x2 do_texto = uvria_XGSFont_GetUnicodeTextDimensions(este->texto);
    const int32_t altura = imagem->meia_altura > 20 ? icone : imagem->meia_altura, largura = largura_na_altura(imagem, (float)altura);
    const int32_t meio = (int32_t)(x + (uvria_CFEComponent_GetDrawW(peca) - (float)largura - do_texto.x) * 0.5f - 2.0f);
    const int32_t px = (int32_t)((float)meio - (premio ? do_ganho.x + do_ganho.y : 0.0f));
    uvria_FTS2D_DrawTexScaleCol_imagem(imagem, (float)px, (float)(int32_t)(y + (float)((20 - altura) / 2)), (float)largura, (float)altura, UINT32_MAX);
    uvria_XGSFont_PrintUnicode((float)(icone + 2 + px), y + (20.0f - do_texto.y) * 0.5f, este->texto);
    if (!premio) return;
    uvria_FESU_SetFont(1);
    const uvria_CXGSVector32x2 medida = uvria_XGSFont_GetUnicodeTextDimensions(ganho);
    uvria_XGSFont_PrintUnicode((float)largura + ((float)px + do_texto.x) + 5.0f, y + (20.0f - medida.y) * 0.5f, ganho);
    uvria_Imagem_2d moeda;
    uvria_FETU_GetImage(&moeda, "fe_credit.png", 0, -1, 0, 0);
    const int32_t lado = (int32_t)(do_ganho.y - 1.0f);
    uvria_FTS2D_DrawTexScale_imagem(&moeda, medida.x + ((float)(px + largura) + do_texto.x + 5.0f) + 1.0f, y + (float)((20 - lado) / 2) + 0.5f, (float)lado, (float)lado);
}

/* o botão comum: imagem ao lado do texto, os dois no meio */
static void desenha_comum(uvria_CFEHelpText_15 *este, float x, float y, uvria_Imagem_2d *imagem, int32_t icone, uint32_t cor_texto, uint32_t cor_imagem)
{
    uvria_CFEComponent *peca = &este->peca;
    const float em_cima = y;
    uvria_FEBU_Button(x, y + 1.0f, uvria_CFEComponent_GetDrawW(peca), 18.0f, NULL, 0xffefefef, este->apertado, 0);
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(1);
    y = em_cima + (este->apertado ? 2.0f : 0.0f);
    if (este->tipo == AJUDA_GOOGLE) {
        uvria_letra texto[256];
        uvria_xstrlcpy(texto, uvria_CXGSSocialNetworking_LoggedIn(8) ? u"SIGNED IN" : u"SIGN IN", 256);
        uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(uvria_CFEComponent_GetDrawW(peca) - (float)icone - 6.0f), -1.0f);
        const uvria_CXGSVector32x2 medida = uvria_XGSFont_GetUnicodeTextDimensions(texto);
        const int32_t largura = largura_na_altura(imagem, 22.0f);
        const int32_t px = (int32_t)(x + (uvria_CFEComponent_GetDrawW(peca) - (float)largura - medida.x) * 0.5f - 4.0f);
        uvria_FTS2D_DrawTexScaleCol_imagem(imagem, (float)px, (float)(int32_t)(y - 1.0f), (float)largura, 22.0f, cor_imagem);
        uvria_XGSFont_SetColour(cor_texto, 0);
        uvria_XGSFont_PrintUnicode((float)(largura + px + 2), y + (20.0f - medida.y) * 0.5f, texto);
        return;
    }
    uvria_FESU_SetFontScaleForWidth(este->texto, (int32_t)(uvria_CFEComponent_GetDrawW(peca) - (float)icone - 6.0f), -1.0f);
    const uvria_CXGSVector32x2 medida = uvria_XGSFont_GetUnicodeTextDimensions(este->texto);
    const int32_t altura = imagem->meia_altura > 20 ? icone : imagem->meia_altura, largura = largura_na_altura(imagem, (float)altura);
    float largura_total = uvria_CFEComponent_GetDrawW(peca), tx;
    const float iy = (float)(int32_t)((float)((20 - altura) / 2) + y);
    if (este->tipo == AJUDA_MOEDAS) cor_imagem = UINT32_MAX;
    if (este->tipo == AJUDA_AVANCAR) {                      /* a seta fica depois do texto */
        largura_total = uvria_CFEComponent_GetDrawW(peca);
        const int32_t px = (int32_t)(x + (largura_total - (float)largura + medida.x) * 0.5f + 2.0f);
        uvria_FTS2D_DrawTexScaleCol_imagem(imagem, (float)px, iy, (float)largura, (float)altura, cor_imagem);
        tx = (float)px - medida.x - 2.0f;
    } else {
        const int32_t px = (int32_t)(x + (largura_total - (float)largura - medida.x) * 0.5f - 2.0f);
        if (COM_IMAGEM >> este->tipo & 1) uvria_FTS2D_DrawTexScaleCol_imagem(imagem, (float)px, iy, (float)largura, (float)altura, cor_imagem);
        tx = (float)(icone + 2 + px);
    }
    uvria_XGSFont_SetColour(cor_texto, 0);
    uvria_XGSFont_PrintUnicode(tx, y + (20.0f - medida.y) * 0.5f, este->texto);
}

/* _ZN11CFEHelpText6RenderEbb @001e846c */
void uvria_CFEHelpText_Render_botao(uvria_CFEHelpText_15 *este, bool aceso, bool completo)
{
    if (!completo && (este->tipo == AJUDA_CREDITOS || este->tipo == AJUDA_NIVEL)) return;
    if (!uvria_CFEComponent_IsOnScreen(&este->peca) || este->inativo) return;
    if (uvria_XNET_bAreLinked && este->tipo == AJUDA_INTERROGACAO) return;
    const float alfa = (uint32_t)este->tipo <= AJUDA_NIVEL && SEMPRE_VISIVEL >> este->tipo & 1 ? 1.0f : uvria_CFEComponent_s_fAlpha_General;
    const uint32_t cor = uvria_XGSColour_AddPercentileAlpha(0xff242424, alfa), sombra = uvria_XGSColour_AddPercentileAlpha(0xff242424, alfa);
    uvria_XGSColour_AddPercentileAlpha(UINT32_MAX, alfa);   /* a original calcula e não usa, como a interpolação e o primeiro GetDrawY */
    const uint32_t cor_imagem = uvria_XGSColour_AddPercentileAlpha(0xff242424, alfa);
    uvria_Imagem_2d imagem = { 0 };
    int32_t icone = 0;
    if (COM_IMAGEM >> este->tipo & 1) {
        uvria_FETU_GetImage(&imagem, uvria_HT_tButtonDefaultInfo[este->tipo].imagem_acesa, 0, -1, 0, 0);
        icone = 16;
    }
    float x = uvria_CFEComponent_GetDrawX(&este->peca);
    x -= este->peca.vt->GetXOffset(&este->peca);
    uvria_XMATH_InterpolateClampFloat(alfa, 1.0f, 0.0f, uvria_CContext_s_fViewportHeight - 22.0f, uvria_CContext_s_fViewportHeight + 15.0f);
    uvria_CFEComponent_GetDrawY(&este->peca);
    const float y = uvria_CFEComponent_GetDrawY(&este->peca);

    switch (este->tipo) {
    case AJUDA_FACEBOOK: case AJUDA_TWITTER:
        desenha_rede(este, x, y, &imagem, icone, cor_imagem);
        if (este->apertado || aceso) {
            uvria_FTS2D_SetBlendAdditive();
            acende(x, y, uvria_CFEComponent_GetDrawW(&este->peca));
        }
        break;
    case AJUDA_CREDITOS:
        uvria_FEBU_Button(x, y + 1.0f, uvria_CFEComponent_GetDrawW(&este->peca), 18.0f, NULL, 0xffefefef, este->apertado, 0);
        uvria_FEBU_ButtonBox(x, y, uvria_CFEComponent_GetDrawW(&este->peca), 20.0f, cor_imagem);
        desenha_creditos(x, y, este->apertado);
        break;
    case AJUDA_INGRESSO: case AJUDA_RELOGIO:
        break;
    case AJUDA_NIVEL: {
        uvria_FEBU_ButtonBox(x, y, uvria_CFEComponent_GetDrawW(&este->peca), 20.0f, cor_imagem);
        int32_t minimo, maximo;                             /* pede os dois e não usa */
        uvria_CMyProfile_GetCurXPLevelBoundaries(&uvria_MP_cMyProfile, &minimo, &maximo);
        uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile);
        uvria_FEBU_XPBar(x, y, uvria_CFEComponent_GetDrawW(&este->peca), 20.0f, uvria_MP_cMyProfile.xp, &este->quadro_xp, 0, 0xff000000, -1);
        if (este->apertado || aceso) {
            uvria_FTS2D_SetBlendAdditive();
            const float inicio = uvria_CFEComponent_GetDrawX(&este->peca);
            acende(inicio, y, uvria_CFEComponent_GetDrawW(&este->peca));
        }
        break;
    }
    case AJUDA_SO_TEXTO:
        if (alfa == 1.0f) {
            const float largura = uvria_CFEComponent_GetDrawW(&este->peca);
            uvria_FEBU_Button(x, y + 1.0f, uvria_CFEComponent_GetDrawW(&este->peca), 18.0f, NULL, 0xffefefef, este->apertado, 0);
            uvria_XGSFont_SetAlign(2);
            uvria_FESU_SetFont(2);
            uvria_FESU_SetFontScaleForWidth(este->texto, (int32_t)(largura - 6.0f), -1.0f);
            const uvria_CXGSVector32x2 medida = uvria_XGSFont_GetUnicodeTextDimensions(este->texto);
            uvria_XGSFont_SetColour(cor, sombra);
            uvria_XGSFont_PrintUnicode(x + largura * 0.5f, y + (este->apertado ? 2.0f : 0.0f) + (20.0f - medida.y) * 0.5f, este->texto);
        }
        break;
    case AJUDA_SEM_TEXTO:
        uvria_FEBU_Button(x, y + 1.0f, uvria_CFEComponent_GetDrawW(&este->peca), 18.0f, NULL, 0xffefefef, 0, 0);
        break;
    default:
        desenha_comum(este, x, y, &imagem, icone, cor, cor_imagem);
    }

    if (uvria_XNET_bAreLinked && este->tipo == AJUDA_RELOGIO) {
        char tempo[16];
        snprintf(tempo, sizeof tempo, "%i", uvria_CXSyncPacket_TimerGetRemaining());
        uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_SetColour(0xff000000, 0);
        uvria_FESU_SetFont(3);
        uvria_XGSFont_Printf(uvria_CContext_s_fViewportWidth * 0.357f, uvria_CContext_s_fViewportHeight - 28.0f, "%s", tempo);
    }
}
