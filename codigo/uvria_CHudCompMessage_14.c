/* Aviso da partida na parte de baixo da tela: vantagem, cartão, impedimento, lesão. */
#include "uvria_CHudCompMessage.h"
#include "uvria_CTeam.h"
#include "uvria_pontos.h"
#include "uvria_FTS2D.h"

enum { UVRIA_LETRAS_AVISO = 256, UVRIA_ICONES = 6, UVRIA_CINZA = 0xff242424 };
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab */
} uvria_TGame_aviso_14;
UVRIA_LAYOUT32(uvria_TGame_aviso_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_aviso_14, lado, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGame_aviso_14 uvria_tGame;
static const char *const icones[UVRIA_ICONES] = { "injured.png", "hud_advantage.png", "red_card.png", "yellow_card.png", "HUD_offside.png", "hud_whistle.png" };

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

UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
/* Junta título e texto; se só houver um, vai ele sozinho.
 * defeito da original: sem nenhum dos dois, escrevia o que estivesse na memória. Aqui o aviso sai vazio. */
static void monta_aviso(uvria_letra aviso[UVRIA_LETRAS_AVISO], const uvria_CHudCompMessage *este, int32_t no_titulo, int32_t no_texto)
{
    aviso[0] = 0;
    if (no_titulo && no_texto) uvria_xsnprintf(aviso, UVRIA_LETRAS_AVISO, u"%s - %s", este->titulo, este->texto);
    else if (no_titulo) escreve(aviso, UVRIA_LETRAS_AVISO, este->titulo);
    else if (no_texto) escreve(aviso, UVRIA_LETRAS_AVISO, este->texto);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool grande, int32_t a, int32_t b, int32_t c);
/* Ícone do aviso, ou o escudo do time quando não há um próprio. Devolve se há o que desenhar. */
static bool pega_icone(uvria_Imagem_2d *imagem, const uvria_CHudCompMessage *este)
{
    int32_t time = uvria_tGame.times[este->lado ? uvria_tGame.lado ^ 1 : uvria_tGame.lado].id;
    if ((uint32_t)este->textura < UVRIA_ICONES) {
        uvria_FETU_GetImage(imagem, icones[este->textura], false, -1, false, false);
        return true;
    }
    if (este->lado == -1) return false;
    uvria_FETU_GetTeamLogo(imagem, time, false, este->lado, -2, 3);
    return true;
}

typedef struct { uvria_TRect faixa, texto; float alfa; } uvria_Lugar_aviso_14;

UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_ZN15CHudTransitions18GetProgressPercentEfff) extern float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual);
UVRIA_JOGO(_ZN13CHudComponent23GetTransitionPercentageEv) extern float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este);
static float aparece(const uvria_CHudComponent *este, float inicio, float fim)
{
    return uvria_CHudTransitions_CubicOutAlpha(uvria_CHudTransitions_GetProgressPercent(inicio, fim, uvria_CHudComponent_GetTransitionPercentage(este)));
}

UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
static void desenha_faixa(const uvria_TRect *faixa)
{
    uvria_FEBU_RoundedBox_coordenadas(faixa->x, faixa->y, faixa->largura, faixa->altura, 0xfff5f5f5, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox_coordenadas(faixa->x, faixa->y, faixa->largura, faixa->altura * 0.5f, 0xffffffff, true, 0.0f, 15, 1.0f, false, 0xff000000);
}

UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void desenha_texto(const uvria_Lugar_aviso_14 *lugar, const uvria_letra *aviso)
{
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UVRIA_CINZA, lugar->alfa), 0);
    uvria_XGSFont_PrintfUnicode(lugar->texto.largura * 0.5f + lugar->texto.x, lugar->texto.y, u"%s", aviso);
}

UVRIA_JOGO(_ZN15CHudTransitions16ExpandFromMiddleE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromMiddle(uvria_TRect destino,float inicio,float fim,float atual);
UVRIA_JOGO(_ZN15CHudTransitions13MoveInFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_MoveInFromTop(uvria_TRect destino, float inicio, float fim, float atual);
/* defeito da original: calcula uma segunda descida, a do texto no meio, e não usa. */
static void anima(uvria_Lugar_aviso_14 *l, const uvria_CHudComponent *este, float fim_faixa, float inicio, float fim)
{
    float y = l->faixa.y, largura = l->faixa.largura;
    uvria_TRect meio = { largura * 0.5f + 0.0f, y + 4.0f, largura, 22.0f };
    l->faixa = uvria_CHudTransitions_ExpandFromMiddle(l->faixa, 0.0f, fim_faixa, uvria_CHudComponent_GetTransitionPercentage(este));
    l->texto = uvria_CHudTransitions_MoveInFromTop(l->texto, inicio, fim, uvria_CHudComponent_GetTransitionPercentage(este));
    l->alfa = aparece(este, inicio, fim);
    (void)uvria_CHudTransitions_MoveInFromTop(meio, inicio, fim, uvria_CHudComponent_GetTransitionPercentage(este));
}

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN13CHudComponent11GetTimeLeftEv) extern int uvria_CHudComponent_GetTimeLeft(const uvria_CHudComponent *este);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
/* _ZN15CHudCompMessage6RenderEv @0027fd08
 * versão segura: o aviso tem limite de 256 letras e vai fora do formato.

 *        uvria_CContext_s_fViewportWidth=300.0..900.0 uvria_CContext_s_fViewportHeight=200.0..600.0 */
void uvria_CHudCompMessage_Render(uvria_CHudCompMessage *este)
{
    int32_t estado = este->peca.estado;
    if (estado < UVRIA_HUD_ENTRANDO || estado > UVRIA_HUD_SAINDO) return;
    float largura = uvria_CContext_s_fViewportWidth, y = uvria_CContext_s_fViewportHeight - 72.0f;
    float y_icone = y + 11.0f - 12.5f, tamanho = 25.0f;
    uvria_Lugar_aviso_14 lugar = { { 0.0f, y, largura, 22.0f }, { 0.0f, y + 3.5f, largura, 22.0f }, 1.0f };
    if (estado == UVRIA_HUD_SAINDO) anima(&lugar, &este->peca, 0.4f, 0.6f, 1.0f);
    else if (estado == UVRIA_HUD_ENTRANDO) anima(&lugar, &este->peca, 0.5f, 0.3f, 0.7f);
    else if (uvria_CHudComponent_GetTimeLeft(&este->peca) < 230) este->peca.vt->SetState(&este->peca, UVRIA_HUD_SAINDO, 30);
    if (este->textura == 0) {
        y_icone += 3.0f;
        tamanho = 20.0f;
    }
    uvria_letra aviso[UVRIA_LETRAS_AVISO];
    uvria_Imagem_2d icone;
    int32_t no_titulo = uvria_xstrlen(este->titulo), no_texto = uvria_xstrlen(este->texto);
    bool tem_icone = pega_icone(&icone, este);
    monta_aviso(aviso, este, no_titulo, no_texto);
    desenha_faixa(&lugar.faixa);
    if (tem_icone) uvria_FTS2D_DrawTexScaleCol_imagem(&icone, 30.0f, y_icone, tamanho, tamanho, uvria_XGSColour_AddPercentileAlpha(0xffffffff, lugar.alfa));
    desenha_texto(&lugar, aviso);
}
