/* Faixa do atleta: escudo, nome do time e, embaixo, atleta e informação. */
#include "uvria_CHudCompPlayer.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab */
} uvria_TGame_faixa_14;
UVRIA_LAYOUT32(uvria_TGame_faixa_14, lado, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGame_faixa_14 uvria_tGame;

typedef struct { uvria_TRect faixa, rodape, nome, texto; float alfa, y_escudo; } uvria_FaixaAtleta_14;

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static void arruma(uvria_FaixaAtleta_14 *f)
{
    float w = uvria_CContext_s_fViewportWidth, y = uvria_CContext_s_fViewportHeight + -72.0f;
    f->faixa = (uvria_TRect){ 0.0f, y, w, 22.0f };
    f->rodape = (uvria_TRect){ 0.0f, y + 22.0f, w, 17.0f };
    f->nome = (uvria_TRect){ w * 0.5f, y + 4.0f, w, 22.0f };
    f->texto = (uvria_TRect){ 0.0f, y + 22.0f + 1.0f, w, 17.0f };
    f->alfa = 1.0f;
    f->y_escudo = y + 11.0f - 24.0f;
}

UVRIA_JOGO(_ZN13CHudComponent23GetTransitionPercentageEv) extern float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este);
static float andamento(const uvria_CHudCompPlayer *este)
{
    return uvria_CHudComponent_GetTransitionPercentage(&este->peca);
}

UVRIA_JOGO(_ZN15CHudTransitions16ExpandFromMiddleE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromMiddle(uvria_TRect destino,float inicio,float fim,float atual);
UVRIA_JOGO(_ZN15CHudTransitions13MoveInFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_MoveInFromTop(uvria_TRect destino, float inicio, float fim, float atual);
UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_ZN15CHudTransitions18GetProgressPercentEfff) extern float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual);
UVRIA_JOGO(_ZN15CHudTransitions13ExpandFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromTop(uvria_TRect destino, float inicio, float fim, float atual);
static void anima(const uvria_CHudCompPlayer *este, uvria_FaixaAtleta_14 *f)
{
    f->faixa = uvria_CHudTransitions_ExpandFromMiddle(f->faixa, 0.0f, 0.3f, andamento(este));
    f->texto = uvria_CHudTransitions_MoveInFromTop(f->texto, 0.2f, 0.35f, andamento(este));
    f->alfa = uvria_CHudTransitions_CubicOutAlpha(uvria_CHudTransitions_GetProgressPercent(0.3f, 0.4f, andamento(este)));
    f->nome = uvria_CHudTransitions_MoveInFromTop(f->nome, 0.2f, 0.35f, andamento(este));
    f->rodape = uvria_CHudTransitions_ExpandFromMiddle(f->rodape, 0.0f, 0.3f, andamento(este));
    f->rodape = uvria_CHudTransitions_ExpandFromTop(f->rodape, 0.3f, 0.4f, andamento(este));
}

UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
static void desenha_caixa(const uvria_TRect *r, float altura, uint32_t cor)
{
    uvria_FEBU_RoundedBox_coordenadas(r->x, r->y, r->largura, altura, cor, true, 0.0f, 15, 1.0f, false, 0xff000000);
}

UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
static void usa_cor(uint32_t cor, float alfa)
{
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor, alfa), 0);
}

UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool grande, int32_t a, int32_t b, int32_t c);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_ZN13CHudComponent13GetTeamColourEi) extern uint32_t uvria_CHudComponent_GetTeamColour(int32_t lado);
UVRIA_JOGO(_ZN13CHudComponent23GetBestTextTeamColourBWEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColourBW(int32_t time,int32_t uniforme);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z24FESU_GetTeamNameForWidthiii) extern const uvria_letra *uvria_FESU_GetTeamNameForWidth(int32_t time, int32_t largura, int32_t lado);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN14CHudCompPlayer6RenderEv @00281a34
 * versão segura: textos com limite e fora do formato; sem atleta ou sem informação a linha de baixo sai vazia (a original imprime o que estiver na pilha, por isso o teste só usa textos com tamanho).
*/
void uvria_CHudCompPlayer_Render(uvria_CHudCompPlayer *este)
{
    if (este->peca.estado < UVRIA_HUD_ENTRANDO || este->peca.estado > UVRIA_HUD_SAINDO) return;
    uvria_FaixaAtleta_14 f;
    uvria_Imagem_2d escudo;
    uvria_letra nome[256], texto[256];
    arruma(&f);
    if (este->peca.estado == UVRIA_HUD_ENTRANDO) anima(este, &f);
    int32_t time = uvria_tGame.times[(este->lado ? uvria_tGame.lado ^ 1 : uvria_tGame.lado) & 1].id;
    bool completo = uvria_xstrlen(este->titulo) != 0;
    completo = uvria_xstrlen(este->texto) != 0 && completo;
    uvria_FETU_GetTeamLogo(&escudo, time, false, este->lado, -2, 3);
    if (este->lado == -1) return;

    uint32_t escura = uvria_XMixCol(uvria_CHudComponent_GetTeamColour(este->lado), 0xff000000, 0.2f);
    uint32_t clara = uvria_XMixCol(escura, 0xffffffff, 0.18f);
    uint32_t cor_nome = uvria_CHudComponent_GetBestTextTeamColourBW(este->lado, -1);
    uint32_t cor_escudo = uvria_XGSColour_AddPercentileAlpha(0xffffffff, f.alfa);
    desenha_caixa(&f.rodape, f.rodape.altura, uvria_XGSColour_AddPercentileAlpha(0xffffffff, 0.5f));
    desenha_caixa(&f.faixa, f.faixa.altura, escura);
    desenha_caixa(&f.faixa, f.faixa.altura * 0.5f, clara);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, 30.0f, f.y_escudo, 48.0f, 48.0f, cor_escudo);
    uvria_FESU_Capitalize(nome, uvria_FESU_GetTeamNameForWidth(time, -1, 0), 256);
    usa_cor(cor_nome, f.alfa);
    uvria_XGSFont_PrintfUnicode(f.nome.x, f.nome.y, u"%s", nome);
    texto[0] = 0;
    if (completo) uvria_xsnprintf(texto, 256, u"%s - %s", este->titulo, este->texto);
    usa_cor(0xff242424, f.alfa);
    uvria_XGSFont_PrintfUnicode(f.texto.x + f.texto.largura * 0.5f, f.texto.y, u"%s", texto);
}
