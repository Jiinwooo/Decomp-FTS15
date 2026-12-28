/* Apresentação do time: escudo, formação e os onze no campo, com nome e nota. */
#include "uvria_CHudCompIntroOverlay.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

enum { UVRIA_ONZE = 11, UVRIA_TORNEIO_SELECOES = 10 };
typedef struct { uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam times[2]; } uvria_TGame_abertura_14;
UVRIA_LAYOUT32(uvria_TGame_abertura_14, times, 0x2840);
UVRIA_JOGO(tGame) extern uvria_TGame_abertura_14 uvria_tGame;
UVRIA_JOGO(FS_iFormationPlayerPos) extern const int32_t uvria_FS_iFormationPlayerPos[20][11];
UVRIA_JOGO(_Z24FESU_GetTeamNameForWidthiii) extern const uvria_letra *uvria_FESU_GetTeamNameForWidth(int32_t time, int32_t largura, int32_t lado);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool grande, int32_t a, int32_t b, int32_t c);
UVRIA_JOGO(_ZN12CTeamTactics16GetFormationNameEi) extern const uvria_letra *uvria_CTeamTactics_GetFormationName(int32_t formacao);
UVRIA_JOGO(_ZN9CDataBase19GetPlayerInfoSimpleER11TPlayerInfoib) extern bool uvria_CDataBase_GetPlayerInfoSimple(uvria_TPlayerInfo *saida, int32_t id, bool completo);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, uvria_TPlayerInfo *jogador, float largura);
UVRIA_JOGO(_Z14FEBU_DrawPitchffffjj) extern void uvria_FEBU_DrawPitch(float x, float y, float largura, float altura, uint32_t fundo, uint32_t linha);

typedef struct {
    uvria_TRect faixa, rodape, campo;
    uvria_CXGSVector32x2 nome;
    float alfa_nome, alfa_escudo, alfa_texto, alfa_campo, y_escudo;
    bool selecoes;                      /* a nota vem da ficha guardada no banco */
    uvria_letra nota[64];
} uvria_Abertura_14;

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static void arruma(uvria_Abertura_14 *a)
{
    float w = uvria_CContext_s_fViewportWidth, y = uvria_CContext_s_fViewportHeight * 0.5f + -118.0f;
    a->faixa = (uvria_TRect){ 0.0f, y, w, 22.0f };
    a->rodape = (uvria_TRect){ 98.0f, y + 22.0f, w + -196.0f, 22.0f };
    a->campo = (uvria_TRect){ (w + -256.0f) * 0.5f, a->rodape.y + 22.0f + 8.0f, 256.0f, 192.0f };
    a->nome = (uvria_CXGSVector32x2){ w * 0.5f, y + 4.0f };
    a->alfa_nome = a->alfa_escudo = a->alfa_texto = a->alfa_campo = 1.0f;
    a->y_escudo = y + 11.0f + -24.0f;
}

UVRIA_JOGO(_ZN13CHudComponent23GetTransitionPercentageEv) extern float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este);
static float andamento(const uvria_CHudCompIntroOverlay *este)
{
    return uvria_CHudComponent_GetTransitionPercentage(&este->peca);
}

UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_ZN15CHudTransitions18GetProgressPercentEfff) extern float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual);
static float alfa_entre(const uvria_CHudCompIntroOverlay *este, float inicio, float fim)
{
    return uvria_CHudTransitions_CubicOutAlpha(uvria_CHudTransitions_GetProgressPercent(inicio, fim, andamento(este)));
}

UVRIA_JOGO(_ZN15CHudTransitions16ExpandFromMiddleE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromMiddle(uvria_TRect destino,float inicio,float fim,float atual);
UVRIA_JOGO(_ZN15CHudTransitions13ExpandFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromTop(uvria_TRect destino, float inicio, float fim, float atual);
UVRIA_JOGO(_ZN15CHudTransitions13MoveInFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_MoveInFromTop(uvria_TRect destino, float inicio, float fim, float atual);
static void anima(const uvria_CHudCompIntroOverlay *este, uvria_Abertura_14 *a)
{
    a->faixa = uvria_CHudTransitions_ExpandFromMiddle(a->faixa, 0.0f, 0.5f, andamento(este));
    a->rodape = uvria_CHudTransitions_ExpandFromTop(a->rodape, 0.5f, 0.8f, andamento(este));
    uvria_TRect nome = { a->nome.x, a->nome.y, uvria_CContext_s_fViewportWidth, 22.0f };
    nome = uvria_CHudTransitions_MoveInFromTop(nome, 0.3f, 0.7f, andamento(este));
    a->nome = (uvria_CXGSVector32x2){ nome.x, nome.y };
    a->campo = uvria_CHudTransitions_ExpandFromTop(a->campo, 0.0f, 0.5f, andamento(este));
    a->alfa_nome = alfa_entre(este, 0.5f, 0.7f);
    a->alfa_escudo = alfa_entre(este, 0.3f, 0.7f);
    a->alfa_texto = alfa_entre(este, 0.6f, 0.8f);
    a->alfa_campo = alfa_entre(este, 0.5f, 0.7f);
}

UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
static void usa_cor(float alfa)
{
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xffffffff, alfa), 0);
}

UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z15FEBU_RoundedBoxP5TRectjbfifbj) extern void uvria_FEBU_RoundedBox(uvria_TRect *,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
static void desenha_cabecalho(uvria_Abertura_14 *a, const uvria_CTeam *time)
{
    uvria_Imagem_2d escudo;
    uvria_letra texto[256], tatica[256];
    const uvria_TRect *f = &a->faixa, *r = &a->rodape;
    uvria_FEBU_RoundedBox_coordenadas(f->x, f->y, f->largura, f->altura, 0xffe6293b, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox_coordenadas(f->x, f->y, f->largura, f->altura * 0.5f, 0xffe94353, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox(&a->rodape, 0xff303030, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FETU_GetTeamLogo(&escudo, time->id, false, -1, -2, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, 30.0f, a->y_escudo, 48.0f, 48.0f, uvria_XGSColour_AddPercentileAlpha(0xffffffff, a->alfa_escudo));
    uvria_FESU_Capitalize(texto, uvria_FESU_GetTeamNameForWidth(time->id, -1, 0), 256);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(2);
    usa_cor(a->alfa_nome);
    uvria_XGSFont_PrintfUnicode(a->nome.x, a->nome.y, u"%s", texto);
    usa_cor(a->alfa_texto);
    uvria_FESU_Capitalize(tatica, uvria_FTSstring(0x52), 256);
    uvria_xsnprintf(tatica, 256, u"%s  %s", tatica, uvria_CTeamTactics_GetFormationName(time->formacao));
    uvria_XGSFont_PrintfUnicode(r->x + r->largura * 0.5f, r->y + 3.0f, u"%s", tatica);
}

UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *j);
static void le_nota(uvria_Abertura_14 *a, uvria_TPlayerInfo *jogador)
{
    uvria_TPlayerInfo ficha;
    if (a->selecoes) {
        if (!uvria_CDataBase_GetPlayerInfoSimple(&ficha, jogador->id, false)) return;
        jogador = &ficha;
    }
    uvria_xsnprintf(a->nota, 64, u"%i", uvria_PU_GetPlayerRating_ficha(jogador));
}

UVRIA_JOGO(_ZN8CFEPitch18GetFormationTPointEiiffi) extern uvria_CXGSVector32x2 uvria_CFEPitch_GetFormationTPoint(int32_t formacao, int32_t indice, float largura, float altura, int32_t mentalidade);
UVRIA_JOGO(_ZN15CHudTransitions13MoveFromPointE5TRectfffff) extern uvria_TRect uvria_CHudTransitions_MoveFromPoint(uvria_TRect destino, float inicio, float fim, float atual, float x, float y);
static uvria_TRect lugar_do_atleta(const uvria_CHudCompIntroOverlay *este, const uvria_Abertura_14 *a, int32_t formacao, int32_t i)
{
    const uvria_TRect *c = &a->campo;
    uvria_CXGSVector32x2 p = uvria_CFEPitch_GetFormationTPoint(formacao, i, c->largura, c->altura, -1);
    uvria_TRect r = { (float)(int32_t)c->x + p.x, (float)(int32_t)c->y + p.y, 12.0f, 12.0f };
    if (i == 0) r.y = c->altura + c->y + -16.0f;
    if (este->peca.estado != UVRIA_HUD_ENTRANDO) return r;
    return uvria_CHudTransitions_MoveFromPoint(r, 0.5f, 0.7f, andamento(este), c->largura * 0.5f + c->x, c->altura * 0.5f + c->y);
}

UVRIA_JOGO(_ZN8CFEPitch25GetPlayerPosColourFromPosEh) extern uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t posicao);
UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int32_t uvria_PU_GetGeneralPosFromPos(int32_t posicao);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z14FEBU_RatingBoxffffj) extern void uvria_FEBU_RatingBox(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
static void desenha_atleta(const uvria_CHudCompIntroOverlay *este, uvria_Abertura_14 *a, const uvria_CTeam *time, int32_t i)
{
    uvria_letra nome[128];
    uvria_TPlayerInfo *jogador = &time->jogadores[i];
    int32_t formacao = time->formacao < 20 ? time->formacao : 0;
    uint32_t cor = uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)uvria_PU_GetGeneralPosFromPos(uvria_FS_iFormationPlayerPos[formacao][i]));
    cor = uvria_XGSColour_AddPercentileAlpha(cor, a->alfa_campo);
    uvria_TRect r = lugar_do_atleta(este, a, formacao, i);
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_GetPlayerName(nome, jogador, 60.0f);
    le_nota(a, jogador);
    uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensionsf(nome);
    uvria_FEBU_RatingBox(r.x - r.largura * 0.5f, r.y - r.altura + tamanho.y * 0.5f, r.largura, r.altura, cor);
    uvria_FESU_SetFontScaleForWidth(nome, (int32_t)(a->campo.largura * 0.18f + -2.0f), 1.0f);
    uvria_XGSFont_PrintfUnicode(r.x - tamanho.x * 0.5f, r.altura * 0.5f + r.y, u"%s", nome);
    tamanho = uvria_XGSFont_GetUnicodeTextDimensionsf(a->nota);
    uvria_XGSFont_PrintfUnicode(r.x - tamanho.x * 0.5f, r.y - r.altura * 0.5f, u"%s", a->nota);
}

UVRIA_JOGO(_ZN7CSeason13IsInitialisedEv) extern bool uvria_CSeason_IsInitialised(void);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);

void uvria_CHudCompIntroOverlay_Render(uvria_CHudCompIntroOverlay *este)
{
    if (este->peca.estado < UVRIA_HUD_ENTRANDO || este->peca.estado > UVRIA_HUD_SAINDO) return;
    if (este->etapa < 0 || este->etapa > 1) return;
    uvria_Abertura_14 a;
    const uvria_CTeam *time = &uvria_tGame.times[este->etapa];
    arruma(&a);
    if (este->peca.estado == UVRIA_HUD_ENTRANDO) anima(este, &a);
    desenha_cabecalho(&a, time);
    const uvria_TRect *c = &a.campo;
    uint32_t claro = uvria_XGSColour_AddPercentileAlpha(0xffffffff, 1.0f), cinza = uvria_XGSColour_AddPercentileAlpha(0xffa0a0a0, 1.0f);
    uvria_FEBU_DrawPitch(c->x, c->y, c->largura, c->altura, claro, cinza);
    uvria_FESU_SetFont(0);
    usa_cor(a.alfa_campo);
    a.selecoes = uvria_CSeason_IsInitialised() && uvria_CSeason_GetActiveTournamentIndex() == UVRIA_TORNEIO_SELECOES;
    a.nota[0] = 0;
    for (int32_t i = 0; i < UVRIA_ONZE; ++i) desenha_atleta(este, &a, time, i);
}
