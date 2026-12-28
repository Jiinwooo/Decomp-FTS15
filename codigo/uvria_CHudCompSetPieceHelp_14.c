/* Ajuda da bola parada: o botão pequeno, ou a explicação aberta no meio da tela. */
#include "uvria_CHudCompSetPieceHelp.h"
#include "uvria_CMyProfile.h"
#include "uvria_FTS2D.h"

enum { UVRIA_AJUDA_FECHADA = -1, UVRIA_LETRAS_AJUDA = 256 };

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);
static void desenha_botao(const uvria_CHudCompSetPieceHelp *este)
{
    uvria_Imagem_2d botao;
    uvria_FETU_GetImage(&botao, "penalty_help_button.png", false, -1, false, false);
    float x = este->ajuda.area.x, y = este->ajuda.area.y, largura = (float)botao.meia_largura, altura = (float)botao.meia_altura;
    uvria_FEBU_RoundedBox_coordenadas(x, y, largura, altura, 0xffffffff, false, 4.0f, 15, 1.0f, false, 0xff000000);
    uvria_FTS2D_DrawTexScale_imagem(&botao, x, y - 1.0f, largura, altura);
}

UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN21CHudCompTutorialPopup15DrawTutorialBoxEbiiPwfS0_ff) extern void uvria_CHudCompTutorialPopup_DrawTutorialBox(uvria_CHudComponent *este, bool a, int32_t x, int32_t y, uvria_letra *titulo, float escala_titulo, uvria_letra *corpo, float escala_corpo, float altura);
/* A caixa muda de altura com o idioma, para o texto caber.
 * defeito da original: calcula duas cores com transparência e não usa. */
static void desenha_explicacao(uvria_CHudCompSetPieceHelp *este)
{
    uvria_letra titulo[UVRIA_LETRAS_AJUDA], corpo[UVRIA_LETRAS_AJUDA];
    uvria_TRect caixa;
    (void)uvria_XGSColour_AddPercentileAlpha(0xff000000, 0.4f);
    (void)uvria_XGSColour_AddPercentileAlpha(0xffffffff, 0.8f);
    float margem = uvria_MP_cMyProfile.opcoes.idioma == 2 ? 180.0f : uvria_MP_cMyProfile.opcoes.idioma == 3 ? 160.0f : 200.0f;
    float largura = uvria_CContext_s_fViewportWidth - 128.0f, altura = uvria_CContext_s_fViewportHeight - margem;
    uvria_XMATH_SetupRect(&caixa, (uvria_CContext_s_fViewportWidth - largura) * 0.5f, (uvria_CContext_s_fViewportHeight - altura) * 0.5f, largura, altura);
    uvria_xsnprintf(titulo, UVRIA_LETRAS_AJUDA, u"%s", uvria_FTSstring(0xa37));
    uvria_xsnprintf(corpo, UVRIA_LETRAS_AJUDA, u"%s", uvria_FTSstring(0xa38));
    uvria_CHudCompTutorialPopup_DrawTutorialBox(&este->ajuda.peca, false, (int32_t)caixa.x, (int32_t)caixa.y, titulo, 1.2f, corpo, 1.0f, 30.0f);
}

UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN20CHudCompSetPieceHelp6RenderEv @00286108
 * versão segura: os textos têm limite de 256 letras e vão fora do formato.

 *        ret(uvria_FTSstring)=texto:Ajuda|Mire~e~chute uvria_XMATH_SetupRect.r.x=0.0..300.0 uvria_XMATH_SetupRect.r.y=0.0..300.0 */
void uvria_CHudCompSetPieceHelp_Render(uvria_CHudCompSetPieceHelp *este)
{
    if (uvria_CGameLoop_s_eDisplayHelp == 0) uvria_CGameLoop_s_eDisplayHelp = UVRIA_AJUDA_FECHADA;
    if (este->ajuda.peca.estado != UVRIA_HUD_VISIVEL || uvria_XNET_bAreLinked) return;
    if (uvria_CGameLoop_s_eDisplayHelp == UVRIA_AJUDA_FECHADA) desenha_botao(este);
    else desenha_explicacao(este);
}
