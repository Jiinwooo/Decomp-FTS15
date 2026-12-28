/* Tela dos cobradores de pênalti: a ficha dos dois atletas marcados na lista. */
#include "uvria_CFESShootoutTakerSelect.h"
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"

enum { UVRIA_COBRADORES = 11, UVRIA_ATRIBUTOS = 4, UVRIA_LETRAS_ATRIBUTO = 128, UVRIA_LETRAS_VALOR = 8, UVRIA_ELENCO = 32 };
typedef struct {
    uint8_t desconhecido_0[0x94 + UVRIA_PONTEIROS(35)];
    uvria_TPlayerInfo elencos[2][UVRIA_ELENCO]; /* 0x94 */
} uvria_TGame_penaltis_14;
UVRIA_LAYOUT32(uvria_TGame_penaltis_14, elencos, 0x94);
UVRIA_JOGO(tGame) extern uvria_TGame_penaltis_14 uvria_tGame;
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);

/* Texto que não couber é cortado; o que cabe vai pela função da original. */
static void escreve(uvria_letra *destino, int32_t limite, const uvria_letra *texto)
{
    int32_t n = 0;
    while (n < limite && texto[n]) ++n;
    if (n < limite) {
        uvria_xsprintf_c(destino, "%s", texto);
        return;
    }
    memcpy(destino, texto, (size_t)(limite - 1) * sizeof *destino);
    destino[limite - 1] = 0;
}

/* Quem está na linha marcada, ou nulo quando não há linha marcada. */
static uvria_TPlayerInfo *atleta_marcado(const uvria_CFESShootoutTakerSelect *este, int32_t lado, int32_t qual)
{
    int32_t linha = qual == 0 ? este->tabela->primeira : este->tabela->segunda;
    if (linha < 0 || linha >= UVRIA_COBRADORES) return NULL;
    return &uvria_tGame.elencos[lado][este->cobradores[linha]];
}

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void desenha_nome(const uvria_CFEComponent *painel, const uvria_TPlayerInfo *atleta, int32_t qual, float y)
{
    uvria_letra texto[UVRIA_LETRAS_ATRIBUTO];
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    if (atleta) escreve(texto, UVRIA_LETRAS_ATRIBUTO, atleta->nomes[1]);
    else uvria_xsnprintf(texto, UVRIA_LETRAS_ATRIBUTO, uvria_FTSstring(0x2a2), qual + 1);
    float x = uvria_CFEComponent_GetDrawX(painel), largura = uvria_CFEComponent_GetDrawW(painel);
    uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    uvria_XGSFont_PrintfUnicode(x + largura * 0.5f, y + 10.0f - tamanho.y * 0.5f, u"%s", texto);
}

UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *j);
UVRIA_JOGO(_Z18PU_GetSetPieceStatP11TPlayerInfo) extern int uvria_PU_GetSetPieceStat(const uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_Z17PU_GetPassingStatP11TPlayerInfo) extern int uvria_PU_GetPassingStat(const uvria_TPlayerInfo *jogador);
static int32_t valor_do_atributo(uvria_TPlayerInfo *atleta, int32_t qual)
{
    if (qual == 0) return uvria_PU_GetPlayerRating_ficha(atleta);
    if (qual == 1) return atleta->chute;
    return qual == 2 ? uvria_PU_GetSetPieceStat(atleta) : uvria_PU_GetPassingStat(atleta);
}

UVRIA_JOGO(_Z14FEBU_RatingBoxffffj) extern void uvria_FEBU_RatingBox(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
static void desenha_valor(const uvria_CFEComponent *painel, const uvria_letra *valor, float y, float altura)
{
    (void)uvria_XGSFont_GetUnicodeTextDimensionsf(valor);
    float x = uvria_CFEComponent_GetDrawX(painel);
    x = x + uvria_CFEComponent_GetDrawW(painel) - 1.0f - 4.0f - 18.0f;
    uvria_FEBU_RatingBox(x, y + (altura - 18.0f) * 0.5f, 18.0f, 18.0f, 0xffffffff);
    uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensionsf(valor);
    uvria_XGSFont_SetColour(0xff242424, 0);
    uvria_XGSFont_PrintUnicode(x + (18.0f - tamanho.x) * 0.5f, y + (altura - tamanho.y) * 0.5f, valor);
}

UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
static void desenha_atributo(const uvria_CFEComponent *painel, uvria_TPlayerInfo *atleta, int32_t qual, float y, float altura, int32_t largura)
{
    static const int32_t nomes[UVRIA_ATRIBUTOS] = { 0x1a5, 0x19d, 0x8eb, 0x19e };
    uvria_letra texto[UVRIA_LETRAS_ATRIBUTO], valor[UVRIA_LETRAS_VALOR];
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_FESU_SetFont(1);
    escreve(texto, UVRIA_LETRAS_ATRIBUTO, uvria_FTSstring(nomes[qual]));
    if (atleta) uvria_xsnprintf(valor, UVRIA_LETRAS_VALOR, u"%i", valor_do_atributo(atleta, qual));
    uvria_FESU_SetFontScaleForWidth(texto, largura, -1.0f);
    uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    uvria_XGSFont_PrintfUnicode(uvria_CFEComponent_GetDrawX(painel) + 7.0f, altura * 0.5f + y + tamanho.y * -0.5f, u"%s", texto);
    if (atleta) desenha_valor(painel, valor, y, altura);
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
static void desenha_ficha(const uvria_CFEComponent *painel, uvria_TPlayerInfo *atleta, int32_t qual, float altura)
{
    float y = uvria_CFEComponent_GetDrawY(painel) + 1.0f;
    float largura = uvria_CFEComponent_GetDrawW(painel) - 2.0f, x = uvria_CFEComponent_GetDrawX(painel) + 1.0f;
    uvria_FTS2D_DrawRectCol(x, y, largura, 20.0f, 0xffe6293b);
    desenha_nome(painel, atleta, qual, y);
    y += 20.0f;
    uvria_FTS2D_DrawRectCol(x, y, largura, altura * 4.0f, 0xff242424);
    float terco = (uvria_CFEComponent_GetDrawW(painel) - 2.0f) / 3.0f;
    (void)uvria_CFEComponent_GetDrawX(painel);
    for (int32_t i = 0; i < UVRIA_ATRIBUTOS; ++i) {
        desenha_atributo(painel, atleta, i, y, altura, (int32_t)(terco + terco));
        y += altura;
    }
}

UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t jogador);
/* _ZN23CFESShootoutTakerSelect6RenderEv @0024169c
 * guarda: a lista e os dois painéis existem enquanto a tela está aberta.
 * versão segura: os textos têm limite de 128 letras, e os números, de 8.

 *        ret(uvria_CFEPanelScreen_GetPanel)=! */
void uvria_CFESShootoutTakerSelect_Render(uvria_CFESShootoutTakerSelect *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    const uvria_CFEComponent *painel = &uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 0)->peca;
    float altura = (uvria_CFEComponent_GetDrawH(painel) - 2.0f - 20.0f) * 0.25f;
    int32_t lado = uvria_CMatchSetup_GetUserSide(0);
    for (int32_t i = 0; i < 2; ++i) {
        uvria_TPlayerInfo *atleta = atleta_marcado(este, lado, i);
        if (i == 1) painel = &uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 1)->peca;
        desenha_ficha(painel, atleta, i, altura);
    }
}
