/* Ajuda dos pênaltis: a caixa do tutorial, a luva do goleiro e o botão de ajuda. */
#include "uvria_CHudComponent.h"
#include "uvria_CMyProfile.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

enum { UVRIA_AJUDA_NENHUMA = -1, UVRIA_BOTAO_AJUDA = 6, UVRIA_AJUDA_GOLEIRO = 1 };
typedef struct { uvria_CHudComponent peca; float x, y; } uvria_CHudCompPenaltyHelp_14;
typedef struct { uint8_t desconhecido_0[7], time, desconhecido_8[8 + UVRIA_PONTEIROS(1)], numero; } uvria_JogadorPenalti_14;
typedef struct {
    uint8_t desconhecido_0[0x8640 + UVRIA_PONTEIROS(74)];
    uvria_JogadorPenalti_14 *controlado;
    uint8_t desconhecido_8644[0x8a40 - 0x8644 + UVRIA_PONTEIROS(18)];
    int32_t time_cobrador;
    uint8_t desconhecido_8a44[0x945c - 0x8a44 + UVRIA_PONTEIROS(12)];
    int32_t luva_x, luva_y;             /* 0x945c, na tela de 480 x 320 */
} uvria_TGame_ajuda_14;
UVRIA_LAYOUT32(uvria_TGame_ajuda_14, time_cobrador, 0x8a40);
UVRIA_LAYOUT32(uvria_TGame_ajuda_14, luva_x, 0x945c);
UVRIA_JOGO(tGame) extern uvria_TGame_ajuda_14 uvria_tGame;
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN21CHudCompTutorialPopup15DrawTutorialBoxEbiiPwfS0_ff) extern void uvria_CHudCompTutorialPopup_DrawTutorialBox(uvria_CHudComponent *este, bool a, int32_t x, int32_t y, uvria_letra *titulo, float escala_titulo, uvria_letra *corpo, float escala_corpo, float altura);

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
/* O texto e a altura dependem do papel; os do goleiro, também do idioma. */
static void desenha_caixa(uvria_CHudCompPenaltyHelp_14 *este, bool goleiro, int32_t idioma)
{
    uvria_letra titulo[256], corpo[256];
    uvria_TRect r;
    float largura = uvria_CContext_s_fViewportWidth + -128.0f, sobra = -200.0f;
    if (goleiro && idioma == 2) sobra = -180.0f;
    else if (goleiro && idioma == 3) sobra = -160.0f;
    float altura = uvria_CContext_s_fViewportHeight + sobra;
    uvria_XMATH_SetupRect(&r, (uvria_CContext_s_fViewportWidth - largura) * 0.5f, (uvria_CContext_s_fViewportHeight - altura) * 0.5f, largura, altura);
    uvria_xsnprintf(titulo, 256, uvria_FTSstring(goleiro ? 0x319 : 0x318));
    uvria_xsnprintf(corpo, 256, uvria_FTSstring(goleiro ? 0x265 : 0x264));
    uvria_CHudCompTutorialPopup_DrawTutorialBox(&este->peca, false, (int32_t)r.x, (int32_t)r.y, titulo, 1.20000005f, corpo, 1.0f, goleiro ? 30.0f : 0.0f);
}

UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
static void desenha_luva_do_tutorial(const uvria_Imagem_2d *luva, float w, float h, int32_t idioma)
{
    float desce = idioma == 2 ? 42.0f : idioma == 3 ? 51.0f : 34.0f;
    float x = uvria_CContext_s_fViewportWidth * 0.5f - w * 0.5f, y = (uvria_CContext_s_fViewportHeight - h) * 0.5f + desce;
    uvria_FTS2D_DrawTexScaleCol_imagem(luva, x, y, w, h, 0xbeffffff);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z19XCTRL_GetButtonDowni7EButton) extern bool uvria_XCTRL_GetButtonDown(int32_t,int32_t);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float,float,float,float,uvria_letra *,uint32_t,bool,bool);
static void desenha_botao(const uvria_CHudCompPenaltyHelp_14 *este)
{
    uvria_Imagem_2d icone;
    uvria_FETU_GetImage(&icone, "penalty_help_button.png", false, -1, false, false);
    bool apertado = uvria_XCTRL_GetButtonDown(0, UVRIA_BOTAO_AJUDA);
    uvria_FEBU_Button(este->x, este->y, 20.0f, 20.0f, NULL, 0xffffffff, apertado, false);
    uvria_FTS2D_DrawTexScale_imagem(&icone, este->x + 10.0f + -9.0f, (apertado ? 2.0f : 0.0f) + (este->y + 10.0f + -9.0f), 18.0f, 18.0f);
}

UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN19CHudCompPenaltyHelp6RenderEv @00280b98
 * versão segura: textos com limite.

 *        uvria_XNET_bAreLinked=0,0,1 uvria_MP_cMyProfile.opcoes.idioma=0..4 ret(uvria_FTSstring)=texto:Chute|Defenda uvria_tGame.luva_x=0..480 uvria_tGame.luva_y=0..320 */
void uvria_CHudCompPenaltyHelp_Render(uvria_CHudCompPenaltyHelp_14 *este)
{
    if (uvria_CGameLoop_s_eDisplayHelp == 0) uvria_CGameLoop_s_eDisplayHelp = UVRIA_AJUDA_NENHUMA;
    if (este->peca.estado != UVRIA_HUD_VISIVEL) return;
    uvria_Imagem_2d luva;
    uvria_FETU_GetImage(&luva, "goalie_gloves.png", false, -1, false, false);
    float w = (float)luva.meia_largura, h = (float)luva.meia_altura;
    const uvria_JogadorPenalti_14 *controlado = uvria_tGame.controlado;
    bool goleiro = controlado->time != uvria_tGame.time_cobrador && controlado->numero == 0;
    if (!uvria_XNET_bAreLinked && uvria_CGameLoop_s_eDisplayHelp != UVRIA_AJUDA_NENHUMA) {
        uvria_XGSColour_AddPercentileAlpha(0xff000000, 0.400000006f);
        uvria_XGSColour_AddPercentileAlpha(0xffffffff, 0.800000012f);
        int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
        desenha_caixa(este, goleiro, idioma);
        if (goleiro) desenha_luva_do_tutorial(&luva, w, h, idioma);
        return;
    }
    if (goleiro) {
        float x = (float)uvria_tGame.luva_x * uvria_CContext_s_fViewportWidth / 480.0f - w * 0.5f;
        float y = (float)uvria_tGame.luva_y * uvria_CContext_s_fViewportHeight / 320.0f - h * 0.5f;
        uvria_FTS2D_DrawTexScaleCol_imagem(&luva, x, y, w, h, 0x80ffffff);
    }
    if (!uvria_XNET_bAreLinked) desenha_botao(este);
}
