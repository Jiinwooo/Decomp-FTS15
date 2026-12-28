/* Placar da disputa de pênaltis: gols de cada time e o resultado das últimas cobranças. */
#include "uvria_CHudComponent.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

enum { UVRIA_COBRANCA_PERDIDA = 0, UVRIA_COBRANCA_GOL = 1 };
typedef struct { uvria_CHudComponent peca; uint32_t cores[2]; } uvria_CHudCompPenaltyScore_14;
UVRIA_LAYOUT32(uvria_CHudCompPenaltyScore_14, cores, 0x14);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab */
    uint8_t desconhecido_8aac[0x9350 - 0x8aac + UVRIA_PONTEIROS(12)];
    uint8_t gols[2];                    /* 0x9350 */
    uint8_t cobrancas[2][8];            /* 0x9352 */
    int8_t alternadas, feitas;          /* 0x9362 */
} uvria_TGame_penaltis_14;
UVRIA_LAYOUT32(uvria_TGame_penaltis_14, lado, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_penaltis_14, cobrancas, 0x9352);
UVRIA_LAYOUT32(uvria_TGame_penaltis_14, alternadas, 0x9362);
UVRIA_JOGO(tGame) extern uvria_TGame_penaltis_14 uvria_tGame;
UVRIA_JOGO(_Z21FETU_GetTeamLogoThumbP6TImageii) extern void uvria_FETU_GetTeamLogoThumb(uvria_Imagem_2d *imagem, int32_t time, int32_t modo);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);

UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
static void caixa(float x, float largura, uint32_t cor)
{
    uvria_FEBU_RoundedBox_coordenadas(x, 7.0f, largura, 18.0f, cor, true, 0.0f, 15, 1.0f, false, 0xff000000);
}

UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
static void desenha_fundo(const uvria_CHudCompPenaltyScore_14 *este, float esquerda, float direita)
{
    caixa(esquerda, 128.0f, uvria_XGSColour_AddPercentileAlpha(0xff000000, 0.6f));
    caixa(esquerda + 50.0f, 2.0f, este->cores[0]);
    caixa(esquerda + 128.0f, 23.0f, 0xffffffff);
    caixa(direita + 23.0f, 128.0f, uvria_XGSColour_AddPercentileAlpha(0xff000000, 0.6f));
    caixa(direita + 151.0f + -48.0f + -2.0f, 2.0f, este->cores[1]);
    caixa(direita, 23.0f, 0xffffffff);
}

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void desenha_times(float esquerda, float fim)
{
    uvria_Imagem_2d escudos[2];
    uvria_letra nomes[2][128];
    int32_t times[2] = { uvria_tGame.times[uvria_tGame.lado & 1].id, uvria_tGame.times[(uvria_tGame.lado & 1) ^ 1].id };
    for (int32_t i = 0; i < 2; ++i) uvria_FETU_GetTeamLogoThumb(&escudos[i], times[i], 3);
    uvria_FTS2D_DrawTexScale_imagem(&escudos[0], esquerda + 5.0f, 8.0f, 15.0f, 15.0f);
    uvria_FTS2D_DrawTexScale_imagem(&escudos[1], fim + -15.0f + -5.0f, 8.0f, 15.0f, 15.0f);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    for (int32_t i = 0; i < 2; ++i) uvria_xstrlcpy(nomes[i], uvria_CDataBase_GetTeamName(times[i], 0, true, 0), 128);
    for (int32_t i = 0; i < 2; ++i) uvria_FESU_Capitalize(nomes[i], nomes[i], 128);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_XGSFont_PrintfUnicode(esquerda + 34.0f, 9.0f, u"%s", nomes[0]);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_XGSFont_PrintfUnicode(fim + -34.0f, 9.0f, u"%s", nomes[1]);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
static void pega_icone(uvria_Imagem_2d *imagem, const char *nome)
{
    uvria_FETU_GetImage(imagem, nome, false, -1, false, false);
}

/* Depois das cinco de cada um, nas alternadas, a lista anda uma casa e mostra quatro. */
static void desenha_cobrancas(float esquerda, float direita)
{
    int32_t pula = uvria_tGame.alternadas > 0 && uvria_tGame.feitas > 9 ? 1 : 0;
    float inicio[2] = { esquerda + 58.0f, direita + 29.0f };
    for (int32_t i = 0; i < 5 - pula; ++i) {
        uvria_Imagem_2d errou, acertou, falta;
        pega_icone(&errou, "fe_cross.png");
        pega_icone(&acertou, "fe_tick.png");
        pega_icone(&falta, "fe_incomplete.png");
        for (int32_t time = 0; time < 2; ++time) {
            uint8_t cobranca = uvria_tGame.cobrancas[time][i + pula];
            float x = inicio[time] + (float)(i * 13);
            if (cobranca == UVRIA_COBRANCA_PERDIDA) uvria_FTS2D_DrawTexScale_imagem(&errou, x, 10.0f, 11.0f, 11.0f);
            else if (cobranca == UVRIA_COBRANCA_GOL) uvria_FTS2D_DrawTexScale_imagem(&acertou, x, 10.0f, 11.0f, 11.0f);
        }
    }
}

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN20CHudCompPenaltyScore6RenderEv @002811f4
 * versão segura: nomes com limite de 128 letras e fora do formato.
*/
void uvria_CHudCompPenaltyScore_Render(uvria_CHudCompPenaltyScore_14 *este)
{
    if (este->peca.estado != UVRIA_HUD_VISIVEL) return;
    float meio = uvria_CContext_s_fViewportWidth * 0.5f, esquerda = meio + -151.0f + -2.0f, direita = meio + 2.0f;
    desenha_fundo(este, esquerda, direita);
    desenha_times(esquerda, direita + 151.0f);
    uvria_XGSFont_SetAlign(2);
    desenha_cobrancas(esquerda, direita);

    uvria_letra texto[8];
    int32_t lado = uvria_tGame.lado & 1, gols = uvria_tGame.gols[lado], gols_outro = uvria_tGame.gols[lado ^ 1];
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(0xff242424, 0);
    uvria_xsnprintf(texto, 8, u"%i", gols);
    uvria_XGSFont_PrintfUnicode(esquerda + 151.0f + -12.0f, 9.0f, u"%s", texto);
    uvria_xsnprintf(texto, 8, u"%i", gols_outro);
    uvria_XGSFont_PrintfUnicode(direita + 11.0f, 9.0f, u"%s", texto);
}
