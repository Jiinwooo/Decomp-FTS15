/* Placar da partida: siglas, gols, relógio, acréscimos e cartões vermelhos. */
#include "uvria_CHudCompScore.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

enum { UVRIA_SIGLA = 5 };
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab: o time que aparece à esquerda */
    uint8_t desconhecido_8aac[8];
    uint8_t gols[2];                    /* 0x8ab4 */
    uint8_t desconhecido_8ab6[0x91dc - 0x8ab6 + UVRIA_PONTEIROS(12)];
    int32_t tempo_restante;             /* 0x91dc */
    uint8_t desconhecido_91e0[0x10];
    int32_t acrescimos;                 /* 0x91f0 */
    char relogio[12];                   /* 0x91f4: "00:00" ou "000:00" */
} uvria_TGame_placar_14;
UVRIA_LAYOUT32(uvria_TGame_placar_14, lado, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_placar_14, gols, 0x8ab4);
UVRIA_LAYOUT32(uvria_TGame_placar_14, tempo_restante, 0x91dc);
UVRIA_LAYOUT32(uvria_TGame_placar_14, relogio, 0x91f4);
typedef struct { uint8_t esquerda, direita; } uvria_Agregado_14;
typedef struct { int32_t desconhecido_0[15], vermelhos, desconhecido_40[9]; } uvria_EstatTime_placar_14;
UVRIA_LAYOUT_FIXO(uvria_EstatTime_placar_14, vermelhos, 0x3c);
UVRIA_TAMANHO_FIXO(uvria_EstatTime_placar_14, 0x64);

UVRIA_JOGO(tGame) extern uvria_TGame_placar_14 uvria_tGame;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_EstatTime_placar_14 uvria_STAT_tTeamStats[2];
UVRIA_JOGO(_Z20GL_CalculateAggScorePh) extern void uvria_GL_CalculateAggScore(uvria_Agregado_14 *soma);
UVRIA_JOGO(_Z21FETU_GetTeamLogoThumbP6TImageii) extern void uvria_FETU_GetTeamLogoThumb(uvria_Imagem_2d *imagem, int32_t time, int32_t modo);
UVRIA_JOGO(strlen) extern size_t uvria_strlen(const char *texto);

typedef struct { int32_t largura; float y, alfa; int32_t vermelhos[2]; uint8_t lados[2]; } uvria_Placar_14;

UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
static uint32_t cor_com(uint32_t cor, float alfa)
{
    return uvria_XGSColour_AddPercentileAlpha(cor, alfa);
}

UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
static void cor_do_texto(uint32_t cor, float alfa)
{
    uvria_XGSFont_SetColour(cor_com(cor, alfa), 0);
}

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
static void monta_gols(const uvria_Placar_14 *p, uvria_letra texto[16])
{
    const uint8_t *gols = uvria_tGame.gols;
    if (uvria_CMatchSetup_ms_tInfo.desconhecido_20) {
        uvria_Agregado_14 soma = { 0, 0 };
        uvria_GL_CalculateAggScore(&soma);
        uvria_xsnprintf(texto, 16, u"(%i) %i - %i (%i)", soma.esquerda, gols[p->lados[0]], gols[p->lados[1]], soma.direita);
    } else {
        uvria_xsnprintf(texto, 16, u"%i - %i", gols[p->lados[0]], gols[p->lados[1]]);
    }
}

UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
static void desenha_fundo(const uvria_Placar_14 *p)
{
    float claro = p->alfa * 0.4f;
    uvria_FTS2D_DrawRectCol(24.0f, p->y, 60.0f, 18.0f, cor_com(0xff000000, claro));
    uvria_FTS2D_DrawRectCol((float)(p->largura - 86), p->y, 60.0f, 18.0f, cor_com(0xff000000, claro));
    uvria_FTS2D_DrawRectCol(84.0f, p->y, (float)(p->largura - 170), 18.0f, cor_com(0xff303030, p->alfa));
}

UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);
UVRIA_JOGO(_Z14XGSFont_PrintfffPKcz) extern void uvria_XGSFont_Printf(float,float,const char *,...);
static void escreve_letra(int32_t qual, float x, float y)
{
    char letra[2];
    if (qual < 0 || qual >= 12) return;
    uvria_strlcpy(letra, &uvria_tGame.relogio[qual], 2);
    uvria_XGSFont_Printf(x, y, letra);      /* só algarismos e dois-pontos, montados pelo próprio jogo */
}

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
/* Cada algarismo tem lugar fixo em volta dos dois-pontos, para o relógio não tremer. */
static void desenha_relogio(const uvria_Placar_14 *p)
{
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    cor_do_texto(0xff000000, p->alfa);
    bool curto = uvria_strlen(uvria_tGame.relogio) == 5;
    uvria_FTS2D_DrawRectCol((float)(p->largura - 26), p->y, 50.0f, 18.0f, cor_com(0xffffffff, p->alfa * 0.8f));
    int32_t meio = curto ? 2 : 3;
    float x = (float)(p->largura - 1), y = p->y + 2.0f;
    if (!curto) x += 3.0f;
    escreve_letra(meio, x, y);
    float antes = x + -5.5f, depois = x + 5.5f;
    escreve_letra(meio - 1, antes, y);
    escreve_letra(meio - 2, antes + -7.5f, y);
    escreve_letra(meio - 3, antes + -15.0f, y);
    escreve_letra(meio + 1, depois, y);
    escreve_letra(meio + 2, depois + 7.5f, y);
}

UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void desenha_times(const uvria_Placar_14 *p)
{
    uvria_Imagem_2d escudo;
    uvria_letra siglas[2][8] = { { 0 }, { 0 } };
    int32_t time[2] = { uvria_tGame.times[p->lados[0]].id, uvria_tGame.times[p->lados[1]].id };
    uint32_t cor = cor_com(0xffffffff, p->alfa);
    float y = p->y + 1.79999971f;
    uvria_FETU_GetTeamLogoThumb(&escudo, time[0], 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, 31.0f, y, 14.4000006f, 14.4000006f, cor);
    uvria_FETU_GetTeamLogoThumb(&escudo, time[1], 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, (float)(p->largura - 31) + -14.4000006f + -2.0f, y, 14.4000006f, 14.4000006f, cor);
    for (int32_t i = 0; i < 2; ++i) uvria_xstrlcpy(siglas[i], uvria_CDataBase_GetTeamName(time[i], 0, true, i), UVRIA_SIGLA);
    for (int32_t i = 0; i < 2; ++i) uvria_FESU_Capitalize(siglas[i], siglas[i], UVRIA_SIGLA);
    cor_do_texto(0xffffffff, p->alfa);
    uvria_XGSFont_PrintfUnicode(61.2000008f, p->y + 2.0f, u"%s", siglas[0]);
    cor_do_texto(0xffffffff, p->alfa);
    uvria_XGSFont_PrintfUnicode((float)(p->largura - 59) + -5.20000029f, p->y + 2.0f, u"%s", siglas[1]);
}

UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
static void desenha_acrescimos(const uvria_Placar_14 *p)
{
    uvria_letra texto[32];
    if (uvria_tGame.tempo_restante > 0 || uvria_tGame.acrescimos < 1) return;
    uvria_xsnprintf(texto, 32, u"+%d", uvria_tGame.acrescimos);
    cor_do_texto(0xffffffff, p->alfa);
    uvria_XGSFont_SetAlign(0);
    uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensions(texto);
    uvria_FTS2D_DrawRectCol((float)(p->largura + 24), p->y, tamanho.x + 7.0f, 18.0f, cor_com(0xff2171bb, p->alfa * 0.8f));
    uvria_XGSFont_PrintfUnicode((float)(p->largura + 26), p->y + (18.0f - tamanho.y) * 0.5f, u"%s", texto);
}

UVRIA_JOGO(_Z25FTS2D_DrawTexScaleColCropP6TImageffffjffff) extern void uvria_FTS2D_DrawTexScaleColCrop(uvria_Imagem_2d *,float,float,float,float,uint32_t,float,float,float,float);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
static void desenha_vermelhos(const uvria_Placar_14 *p, uvria_Imagem_2d *cartao, int32_t quantos, float x)
{
    if (quantos < 1) return;
    float y = p->y + -7.5f;
    uint32_t cor = cor_com(0xffffffff, p->alfa);
    uvria_FTS2D_DrawTexScaleColCrop(cartao, x, y, 12.0f, 7.5f, cor, 0.0f, 0.0f, (float)(cartao->meia_largura * 2), (float)cartao->meia_altura * 1.6f);
    if (quantos < 2) return;
    uvria_FESU_SetFont(0);
    uvria_FESU_SetFontScale(0.8f, -1.0f);
    uvria_XGSFont_SetAlign(2);
    cor_do_texto(0xff000000, p->alfa);
    uvria_XGSFont_Printf(x + 6.0f, y + 0.5f, "%i", quantos);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN13CHudCompScore6RenderEv @002853d4
 * versão segura: textos com limite, siglas fora do formato.

 *        ret(uvria_CDataBase_GetTeamName)=texto:REA|AJX uvria_CMatchSetup_ms_tInfo.desconhecido_20=0,1 */
void uvria_CHudCompScore_Render(uvria_CHudCompScore *este)
{
    if (este->peca.estado != UVRIA_HUD_VISIVEL) return;
    uvria_Placar_14 p;
    uvria_letra gols[16];
    p.lados[0] = uvria_tGame.lado & 1;
    p.lados[1] = p.lados[0] ^ 1;
    p.vermelhos[0] = uvria_STAT_tTeamStats[p.lados[0]].vermelhos;
    p.vermelhos[1] = uvria_STAT_tTeamStats[p.lados[1]].vermelhos;
    p.largura = uvria_CMatchSetup_ms_tInfo.desconhecido_20 ? 241 : 208;
    p.alfa = este->alfa;
    bool expulsou = p.vermelhos[0] > 0 || p.vermelhos[1] > 0;
    p.y = expulsou ? 9.0f : 4.0f;
    monta_gols(&p, gols);
    desenha_fundo(&p);
    desenha_relogio(&p);
    uvria_FESU_SetFont(2);
    cor_do_texto(0xffffffff, p.alfa);
    uvria_XGSFont_PrintfUnicode((float)(84 + (p.largura - 170) / 2), p.y + 2.0f, u"%s", gols);
    uvria_FTS2D_DrawRectCol(82.0f, p.y, 2.0f, 18.0f, cor_com(este->fundos[0], p.alfa));
    uvria_FTS2D_DrawRectCol((float)(p.largura - 86), p.y, 2.0f, 18.0f, cor_com(este->fundos[1], p.alfa));
    desenha_times(&p);
    desenha_acrescimos(&p);
    if (!expulsou) return;
    uvria_Imagem_2d cartao;
    uvria_FETU_GetImage(&cartao, "red_card.png", false, -1, false, false);
    desenha_vermelhos(&p, &cartao, p.vermelhos[0], 42.0f);
    desenha_vermelhos(&p, &cartao, p.vermelhos[1], (float)(p.largura - 58));
}
