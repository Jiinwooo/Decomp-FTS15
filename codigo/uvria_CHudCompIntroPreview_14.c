/* Prévia da partida: faixa com os dois times, clima, temperatura e público, com entrada e saída animadas. */
#include "uvria_CHudComponent.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

typedef struct { uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam times[2]; } uvria_TGame_previa_14;
UVRIA_LAYOUT32(uvria_TGame_previa_14, times, 0x2840);
UVRIA_JOGO(tGame) extern uvria_TGame_previa_14 uvria_tGame;
UVRIA_JOGO(_Z24FESU_GetTeamNameForWidthiii) extern const uvria_letra *uvria_FESU_GetTeamNameForWidth(int32_t time, int32_t largura, int32_t lado);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool grande, int32_t a, int32_t b, int32_t c);

typedef struct {
    uvria_TRect titulo, faixa, rodape;  /* as três caixas */
    uvria_CXGSVector32x2 nomes[2], texto;
    float alfa_nomes, alfa_escudos, alfa_titulo;
} uvria_Previa_14;

static uvria_TRect caixa(float x, float y, float largura, float altura)
{
    return (uvria_TRect){ x, y, largura, altura };
}

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static void arruma(uvria_Previa_14 *p)
{
    float w = uvria_CContext_s_fViewportWidth, h = uvria_CContext_s_fViewportHeight;
    p->titulo = caixa(0.0f, h + -120.0f, w, 14.0f);
    p->faixa = caixa(0.0f, h + -96.0f, w, 22.0f);
    p->rodape = caixa(98.0f, h + -74.0f, w + -196.0f, 22.0f);
    p->nomes[0] = (uvria_CXGSVector32x2){ 88.0f, p->faixa.y + 4.0f };
    p->nomes[1] = (uvria_CXGSVector32x2){ w + -30.0f + -48.0f + -8.0f, p->faixa.y + 4.0f };
    p->texto = (uvria_CXGSVector32x2){ w * 0.5f, p->titulo.y + 1.0f };
    p->alfa_nomes = p->alfa_escudos = p->alfa_titulo = 1.0f;
}

UVRIA_JOGO(_ZN15CHudTransitions13MoveInFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_MoveInFromTop(uvria_TRect destino, float inicio, float fim, float atual);
UVRIA_JOGO(_ZN13CHudComponent23GetTransitionPercentageEv) extern float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este);
static uvria_CXGSVector32x2 desce(const uvria_CHudComponent *este, uvria_CXGSVector32x2 lugar, float altura)
{
    float andamento = uvria_CHudComponent_GetTransitionPercentage(este);
    uvria_TRect r = uvria_CHudTransitions_MoveInFromTop(caixa(lugar.x, lugar.y, uvria_CContext_s_fViewportWidth, altura), 0.3f, 0.7f, andamento);
    return (uvria_CXGSVector32x2){ r.x, r.y };
}

UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_ZN15CHudTransitions18GetProgressPercentEfff) extern float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual);
static float alfa_entre(const uvria_CHudComponent *este, float inicio, float fim)
{
    return uvria_CHudTransitions_CubicOutAlpha(uvria_CHudTransitions_GetProgressPercent(inicio, fim, uvria_CHudComponent_GetTransitionPercentage(este)));
}

UVRIA_JOGO(_ZN15CHudTransitions16ExpandFromMiddleE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromMiddle(uvria_TRect destino,float inicio,float fim,float atual);
UVRIA_JOGO(_ZN15CHudTransitions13ExpandFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromTop(uvria_TRect destino, float inicio, float fim, float atual);
static void anima(const uvria_CHudComponent *este, uvria_Previa_14 *p)
{
    p->titulo = uvria_CHudTransitions_ExpandFromMiddle(p->titulo, 0.0f, 0.5f, uvria_CHudComponent_GetTransitionPercentage(este));
    p->faixa = uvria_CHudTransitions_ExpandFromMiddle(p->faixa, 0.0f, 0.5f, uvria_CHudComponent_GetTransitionPercentage(este));
    p->rodape = uvria_CHudTransitions_ExpandFromTop(p->rodape, 0.5f, 0.8f, uvria_CHudComponent_GetTransitionPercentage(este));
    p->nomes[0] = desce(este, p->nomes[0], 22.0f);
    p->nomes[1] = desce(este, p->nomes[1], 22.0f);
    p->texto = desce(este, p->texto, 14.0f);
    p->alfa_nomes = alfa_entre(este, 0.5f, 0.7f);
    p->alfa_escudos = alfa_entre(este, 0.3f, 0.7f);
    p->alfa_titulo = alfa_entre(este, 0.7f, 0.9f);
}

UVRIA_JOGO(_Z15FEBU_RoundedBoxP5TRectjbfifbj) extern void uvria_FEBU_RoundedBox(uvria_TRect *,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
static void desenha_caixas(uvria_Previa_14 *p)
{
    const uvria_TRect *f = &p->faixa;
    uvria_FEBU_RoundedBox(&p->titulo, 0xffffffff, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox_coordenadas(f->x, f->y, f->largura, f->altura, 0xffe6293b, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox_coordenadas(f->x, f->y, f->largura, f->altura * 0.5f, 0xffe94353, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox(&p->rodape, 0xff303030, true, 0.0f, 15, 1.0f, false, 0xff000000);
}

UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
static void desenha_escudos(const uvria_Previa_14 *p)
{
    uvria_Imagem_2d escudo;
    float y = uvria_CContext_s_fViewportHeight + -96.0f + 11.0f + -24.0f, direita = uvria_CContext_s_fViewportWidth + -30.0f + -48.0f;
    uvria_FETU_GetTeamLogo(&escudo, uvria_tGame.times[0].id, false, -1, -2, 3);
    uint32_t cor = uvria_XGSColour_AddPercentileAlpha(0xffffffff, p->alfa_escudos);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, 30.0f, y, 48.0f, 48.0f, cor);
    uvria_FETU_GetTeamLogo(&escudo, uvria_tGame.times[1].id, false, -1, -2, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, direita, y, 48.0f, 48.0f, cor);
}

UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_Z19FESU_GetMatchStringPwi) extern void uvria_FESU_GetMatchString(uvria_letra *texto,int32_t limite);
static void escreve_nomes(const uvria_Previa_14 *p)
{
    uvria_letra nomes[2][256], partida[256];
    for (int32_t i = 0; i < 2; ++i) uvria_FESU_Capitalize(nomes[i], uvria_FESU_GetTeamNameForWidth(uvria_tGame.times[i].id, -1, i), 256);
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xffffffff, p->alfa_nomes), 0);
    uvria_XGSFont_PrintfUnicode(p->nomes[0].x, p->nomes[0].y, u"%s", nomes[0]);
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_PrintfUnicode(p->nomes[1].x, p->nomes[1].y, u"%s", nomes[1]);

    uvria_FESU_GetMatchString(partida, 256);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xff242424, p->alfa_titulo), 0);
    uvria_FESU_Capitalize(partida, partida, 256);
    uvria_XGSFont_PrintfUnicode(p->texto.x, p->texto.y, u"%s", partida);
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
static void escreve_tempo(uvria_letra texto[64])
{
    uvria_letra temperatura[16];
    int32_t clima = uvria_CMatchSetup_ms_tInfo.clima, graus = uvria_CMatchSetup_ms_tInfo.temperatura;
    texto[0] = 0;
    if (clima >= UVRIA_CLIMA_SOL && clima <= UVRIA_CLIMA_NEVE) {
        const uvria_letra *nome = uvria_FTSstring(0x148);
        uvria_xsnprintf(texto, 64, u"%s: %s", nome, uvria_FTSstring(0x6e + clima));
    }
    uvria_xsnprintf(temperatura, 16, uvria_FTSstring(0x970), graus);
    uvria_xsnprintf(texto, 64, u"%s  %s", texto, temperatura);
}

UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
static void escreve_rodape(const uvria_Previa_14 *p)
{
    uvria_letra tempo[64], publico[32];
    const uvria_TRect *r = &p->rodape;
    float y = r->y + -22.0f + r->altura + 4.0f;
    escreve_tempo(tempo);
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(1);
    uvria_FESU_SetFontScaleForWidth(tempo, (int32_t)(r->largura * 0.5f + -16.0f), -1.0f);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xffffffff, p->alfa_nomes), 0);
    uvria_XGSFont_PrintfUnicode(r->x + 13.0f, y, u"%s", tempo);
    int32_t pessoas = uvria_CMatchSetup_ms_tInfo.publico;
    uvria_xsnprintf(publico, 32, u"%s: %i", uvria_FTSstring(0x80e), pessoas);
    uvria_FESU_SetFontScaleForWidth(publico, (int32_t)(r->largura * 0.5f + -16.0f), -1.0f);
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_PrintfUnicode(r->x + r->largura + -13.0f, y, u"%s", publico);
}

UVRIA_JOGO(_ZN13CHudComponent11GetTimeLeftEv) extern int uvria_CHudComponent_GetTimeLeft(const uvria_CHudComponent *este);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN20CHudCompIntroPreview6RenderEv @0027f104
 * versão segura: textos com limite, nomes fora do formato; sem clima conhecido o texto começa vazio (a original lê a pilha).
 * trecho morto 0x27fa80: só com clima fora de 0 a 2; o sorteado (3) já foi trocado por um deles antes da partida.

 *        uvria_FESU_GetMatchString.texto=texto:Final|Liga ret(uvria_FESU_GetTeamNameForWidth)=texto:Real|Ajax uvria_FESU_Capitalize.destino=texto:Real|Ajax */
void uvria_CHudCompIntroPreview_Render(uvria_CHudComponent *este)
{
    if (este->estado < UVRIA_HUD_ENTRANDO || este->estado > UVRIA_HUD_SAINDO) return;
    uvria_Previa_14 p;
    arruma(&p);
    if (este->estado != UVRIA_HUD_VISIVEL) anima(este, &p);
    else if (uvria_CHudComponent_GetTimeLeft(este) <= 89) este->vt->SetState(este, UVRIA_HUD_SAINDO, 90);
    desenha_caixas(&p);
    desenha_escudos(&p);
    escreve_nomes(&p);
    escreve_rodape(&p);
}
