/* Escolha do número da camisa: atleta, camisa com o número, setas e quem já usa esse número. */
#include "uvria_CMessageBox.h"
#include "uvria_CFEButton.h"
#include "uvria_TPlayerInfo.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

UVRIA_JOGO(_ZN20CFESelectShirtNumber14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFESelectShirtNumber_ms_pMessageBox;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pPlayerE) extern uvria_TPlayerInfo *uvria_CFESelectShirtNumber_jogador;
UVRIA_JOGO(_ZN20CFESelectShirtNumber15ms_pOtherPlayerE) extern uvria_TPlayerInfo *uvria_CFESelectShirtNumber_ms_pOtherPlayer;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pAcceptE) extern uvria_CFEButton *uvria_CFESelectShirtNumber_ms_pAccept;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pCancelE) extern uvria_CFEButton *uvria_CFESelectShirtNumber_ms_pCancel;
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, uvria_TPlayerInfo *jogador, float largura);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);

UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
/* "posição - nome", em maiúsculas. */
static void descreve(uvria_letra *texto, uint32_t limite, uvria_TPlayerInfo *jogador)
{
    uvria_letra nome[256];
    const uvria_letra *posicao = uvria_FESU_GetPlayerPosString(jogador->desconhecido_54[0]);
    uvria_xsnprintf(texto, limite, u"%s - %s", posicao, uvria_FESU_GetPlayerName(nome, jogador, 300.0f));
    uvria_FESU_Capitalize(texto, texto, (int32_t)limite);
}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void escreve_camisa(float x, float y, int32_t numero)
{
    uvria_letra texto[256];
    uvria_xsnprintf(texto, 256, u"%s: %i", uvria_FTSstring(0x1d2), numero);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
}

UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
static void desenha_titulo(const uvria_TRect *r)
{
    uvria_letra texto[256];
    uvria_FESU_Capitalize(texto, uvria_FTSstring(0x816), 256);
    uvria_XGSFont_SetAlign(2);
    float altura = uvria_XGSFont_GetUnicodeTextDimensionsf(texto).y;
    uvria_XGSFont_PrintfUnicode(r->x + r->largura * 0.5f, r->y + 10.0f - altura * 0.5f, u"%s", texto);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
static void desenha_camisa(const uvria_TRect *r, int32_t numero)
{
    uvria_Imagem_2d camisa;
    uvria_letra texto[4];
    uvria_FETU_GetImage(&camisa, "fe_shirt.png", false, -1, false, false);
    float x = r->x + (r->largura + -150.0f) * 0.5f, y = r->y + (r->altura + -28.0f + -150.0f) * 0.5f + 20.0f;
    uvria_FTS2D_DrawTexScale_imagem(&camisa, x, y, 150.0f, 150.0f);
    uvria_xsnprintf(texto, 4, u"%i", numero);
    uvria_FESU_SetFont(4);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFontScale(1.79999995f, -1.0f);
    uvria_XGSFont_PrintfUnicode(r->x + r->largura * 0.5f + -2.0f, r->y + r->altura * 0.5f + -30.0f, u"%s", texto);
}

UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP6TImageffffjfff) extern void uvria_FTS2D_DrawTexScaleColRot_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py);
static void desenha_seta(const uvria_Imagem_2d *seta, const uvria_TRect *r, float desvio)
{
    uvria_FTS2D_DrawTexScaleColRot_imagem(seta, r->x, desvio + r->y, r->largura, r->altura, 0xff1c619f, 1.54999995f, -999999.0f, -999999.0f);
}

UVRIA_JOGO(_ZN20CFESelectShirtNumber13ms_tArrowRectE) extern uvria_TRect uvria_CFESelectShirtNumber_ms_tArrowRect[4];
static void desenha_setas(float desvio)
{
    static const char *const nomes[] = { "arrow_left.png", "arrow_right.png" };
    uvria_Imagem_2d seta;
    for (int32_t i = 0; i < 2; ++i) {
        uvria_FETU_GetImage(&seta, nomes[i], false, -1, false, false);
        desenha_seta(&seta, &uvria_CFESelectShirtNumber_ms_tArrowRect[i * 2], desvio);
        desenha_seta(&seta, &uvria_CFESelectShirtNumber_ms_tArrowRect[i * 2 + 1], desvio);
    }
}

UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float,float,int32_t,float,float,const uvria_letra *,...);
/* Quem já veste o número escolhido vai trocar com o atleta. */
static void desenha_outro(const uvria_TRect *r, int32_t numero)
{
    uvria_letra texto[128];
    float x = r->x + r->largura + -8.0f, y = r->y + 20.0f;
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(1);
    uvria_xsnprintf(texto, 128, uvria_FTSstring(0x679));
    uvria_XGSFont_PrintWrapfUnicode(x, y + 46.0f, 2, r->largura * 0.5f + -75.0f + -8.0f, r->altura, u"%s", texto);
    uvria_FESU_SetFont(2);
    descreve(texto, 128, uvria_CFESelectShirtNumber_ms_pOtherPlayer);
    uvria_XGSFont_PrintfUnicode(x, y + 6.0f, u"%s", texto);
    escreve_camisa(x, y + 20.0f, numero);
}

UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
static void desenha_botao(uvria_CFEButton *const *lugar, float desvio)
{
    uvria_CFEComponent *botao = (uvria_CFEComponent *)*lugar;
    if (!botao) return;
    uvria_CFEComponent_SetManualOffset(botao, 0.0f, desvio);
    botao = (uvria_CFEComponent *)*lugar;
    botao->vt->Render(botao);
}

UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN20CFESelectShirtNumber23ms_iSelectedShirtNumberE) extern int32_t uvria_CFESelectShirtNumber_numero;

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN20CFESelectShirtNumber6RenderEPv @0020d3c8
 * versão segura: textos com limite; nomes fora do formato, menos na medida do título, que é texto fixo do jogo.

 *        ret(uvria_FESU_GetPlayerPosString)=texto:ATA|GOL ret(uvria_FESU_GetPlayerName)=texto:Bola|Real */
void uvria_CFESelectShirtNumber_Render(void *dados)
{
    (void)dados;
    uvria_letra texto[256];
    uvria_CFEComponent *caixa = &uvria_CFESelectShirtNumber_ms_pMessageBox->peca;
    float desvio = caixa->vt->GetYOffset(caixa);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFESelectShirtNumber_ms_pMessageBox->peca);
    desenha_titulo(&r);
    uvria_XGSFont_SetColour(0xff242424, 0);
    descreve(texto, 256, uvria_CFESelectShirtNumber_jogador);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_PrintfUnicode(r.x + 8.0f, r.y + 20.0f + 6.0f, u"%s", texto);
    int32_t numero = uvria_CFESelectShirtNumber_jogador->desconhecido_54[1];
    escreve_camisa(r.x + 8.0f, r.y + 20.0f + 20.0f, numero);
    if (uvria_CFESelectShirtNumber_numero >= 0) numero = uvria_CFESelectShirtNumber_numero;
    desenha_camisa(&r, numero);
    desenha_setas(desvio);
    const uvria_TPlayerInfo *outro = uvria_CFESelectShirtNumber_ms_pOtherPlayer;
    if (outro && outro->id != uvria_CFESelectShirtNumber_jogador->id) desenha_outro(&r, numero);
    desenha_botao(&uvria_CFESelectShirtNumber_ms_pCancel, desvio);
    desenha_botao(&uvria_CFESelectShirtNumber_ms_pAccept, desvio);
}
