/* Quadro da proposta de emprego: clube, colocação, verba, competições, destaques e os dois botões. */
#include "uvria_CFEEmailReader_13.h"
#include "uvria_TPlayerInfo.h"
#include "uvria_FTS2D.h"

enum { TEXTO = 256, DESTAQUES = 4 };
#define UVRIA_CINZA 0xff242424u
typedef struct { uint8_t desconhecido_0[0x14]; int32_t torneios[3][4][14]; uint8_t desconhecido_2b4[0x2e4 - 0x2b4]; } uvria_TemporadaEmprego_13;

UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo,float largura,const uvria_letra *texto,...);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int32_t tipo,float largura,float altura,const uvria_letra *texto,...);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem,int32_t time,bool a,int32_t b,int32_t c,int32_t d);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem,float x,float y,float w,float h);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern void uvria_FESU_GetTeamPositionText(uint16_t,uvria_letra *);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_Z17FTS2D_DrawLineColffffjb) extern void uvria_FTS2D_DrawLineCol(float x,float y,float w,float h,uint32_t cor,bool opcao);
UVRIA_JOGO(_Z23MCU_IsDomLeaguePlayable13ETournamentID) extern bool uvria_MCU_IsDomLeaguePlayable(int32_t torneio);
UVRIA_JOGO(_ZN8CFEPitch25GetPlayerPosColourFromPosEh) extern uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t posicao);
UVRIA_JOGO(_Z13FEBU_PanelBoxffffjbjb) extern void uvria_FEBU_PanelBox_coordenadas(float x,float y,float w,float h,uint32_t cor,bool gradiente,uint32_t borda,bool extra);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
UVRIA_JOGO(_ZN17CFEJobOfferDialog8ms_tRectE) extern uvria_TRect uvria_CFEJobOfferDialog_ms_tRect;
UVRIA_JOGO(_ZN17CFEJobOfferDialog14ms_pMessageBoxE) extern uvria_CFEComponent *uvria_CFEJobOfferDialog_ms_pMessageBox;
UVRIA_JOGO(_ZN17CFEJobOfferDialog16ms_pAcceptButtonE) extern uvria_CFEComponent *uvria_CFEJobOfferDialog_ms_pAcceptButton;
UVRIA_JOGO(_ZN17CFEJobOfferDialog17ms_pDeclineButtonE) extern uvria_CFEComponent *uvria_CFEJobOfferDialog_ms_pDeclineButton;
UVRIA_JOGO(_ZN17CFEJobOfferDialog15m_tJobOfferInfoE) extern uvria_AnexoEmprego_13 uvria_CFEJobOfferDialog_oferta;
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_TemporadaEmprego_13 uvria_MC_tSeasonInfo[20];

typedef struct { int32_t x, y; float largura; } uvria_Coluna_13;

static float altura_de(float largura, const uvria_letra *texto)
{
    return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura, texto).y;
}

static void desce(uvria_Coluna_13 *c, float altura) { c->y = (int32_t)((float)c->y + (altura + 1.0f)); }

/* O escudo com o nome do clube, a colocação (ou o torneio) e a verba. Devolve a linha onde o quadro continua. */
static int32_t mostra_clube(const uvria_AnexoEmprego_13 *oferta, const uvria_TRect *quadro, float desvio)
{
    uvria_letra texto[TEXTO], colocacao[TEXTO];
    uvria_Imagem_2d escudo;
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(UVRIA_CINZA, 0);
    uvria_XGSFont_SetAlign(2);
    const uvria_letra *formato = uvria_FTSstring(0x9ba);
    uvria_xsnprintf(texto, TEXTO, formato, uvria_CDataBase_GetTeamName(oferta->time, 2, true, -1));
    uvria_XGSFont_PrintWrapfUnicode(quadro->x + quadro->largura * 0.5f, desvio + (quadro->y + quadro->altura - 56.0f), 2, quadro->largura - 10.0f, 48.0f, u"%s", texto);
    uvria_XGSFont_SetAlign(0);
    uvria_Coluna_13 c = { (int32_t)(quadro->x + 5.0f), (int32_t)(desvio + (quadro->y + 27.0f)), (float)(int32_t)(quadro->largura - 40.0f - 5.0f) };
    uvria_FETU_GetTeamLogo(&escudo, oferta->time, false, -1, -2, 3);
    uvria_FTS2D_DrawTexScale_imagem(&escudo, (float)c.x, (float)c.y, 40.0f, 40.0f);
    c.x += 42;
    const uvria_letra *nome = uvria_CDataBase_GetTeamName(oferta->time, 2, true, -1);
    uvria_XGSFont_PrintWrapfUnicode((float)c.x, (float)c.y, 2, c.largura, 48.0f, u"%s", nome);
    desce(&c, altura_de(c.largura, nome));
    uvria_FESU_SetFont(1);
    if (oferta->colocacao >= 0) {
        uvria_FESU_GetTeamPositionText((uint16_t)(oferta->colocacao + 1), colocacao);
        uvria_xsnprintf(texto, TEXTO, u"%s: %s", uvria_FTSstring(0x19b), colocacao);
    } else {
        formato = uvria_FTSstring(0x991);
        uvria_xsnprintf(texto, TEXTO, formato, uvria_FESU_GetTournamentName_id(oferta->torneio, false));
    }
    uvria_XGSFont_PrintWrapfUnicode((float)c.x, (float)c.y, 2, c.largura, 48.0f, u"%s", texto);
    desce(&c, altura_de(c.largura, texto));
    uvria_xsnprintf(texto, TEXTO, u"%s: %s", uvria_FTSstring(0x245), oferta->dinheiro);
    uvria_XGSFont_PrintWrapfUnicode((float)c.x, (float)c.y, 2, quadro->largura - 10.0f, 48.0f, u"%s", texto);
    desce(&c, altura_de(c.largura, texto));
    uvria_FTS2D_DrawLineCol(quadro->x + 5.0f, (float)(c.y + 6), quadro->largura - 10.0f, 0.0f, 0xffe6293bu, false);
    return c.y + 10;
}

static void mostra_torneio(uvria_Coluna_13 *c, int32_t torneio)
{
    uvria_XGSFont_PrintWrapfUnicode((float)c->x, (float)c->y, 2, c->largura, 48.0f, u"%s", uvria_FESU_GetTournamentName_id(torneio, false));
    desce(c, altura_de(c->largura, uvria_FESU_GetTournamentName_id(torneio, false)));
}

static void mostra_torneios(const uvria_AnexoEmprego_13 *oferta, uvria_Coluna_13 c)
{
    static const struct { uint32_t tipos; int32_t indice; } copas[6] = { {0x2, 3}, {0x14, 1}, {0x28, 2}, {0x40, 8}, {0x80, 9}, {0x2000, 13} };
    const uvria_TemporadaEmprego_13 *temporada = &uvria_MC_tSeasonInfo[oferta->temporada];
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_PrintWrapfUnicode((float)c.x, (float)c.y, 2, c.largura, 48.0f, u"%s", uvria_FTSstring(0x56));
    desce(&c, altura_de(c.largura, uvria_FTSstring(0x56)));
    uvria_FESU_SetFont(1);
    if (oferta->torneios & 1) {
        int32_t liga = temporada->torneios[oferta->pais][0][0];
        if (!uvria_MCU_IsDomLeaguePlayable(liga)) liga = temporada->torneios[0][0][0];
        mostra_torneio(&c, liga);
    }
    for (int32_t i = 0; i < 6; ++i) if (oferta->torneios & copas[i].tipos) mostra_torneio(&c, temporada->torneios[0][0][copas[i].indice]);
}

static void mostra_destaque(uvria_Coluna_13 *c, const uvria_TPlayerInfo *jogador)
{
    uvria_TPlayerInfo ficha = *jogador;
    uvria_letra texto[TEXTO], nome[TEXTO];
    int32_t largura = (int32_t)c->largura, direita = c->x + largura;
    float y = (float)c->y;
    uint32_t cor = uvria_CFEPitch_GetPlayerPosColourFromPos(ficha.setor);
    uvria_FEBU_PanelBox_coordenadas((float)c->x, y, c->largura, 12.0f, uvria_XGSColour_AddPercentileAlpha(UINT32_MAX, 0.5f), false, 15, true);
    uvria_FEBU_PanelBox_coordenadas((float)c->x, y, 27.0f, 12.0f, cor, false, 15, true);
    uvria_FESU_GetPlayerName(nome, &ficha, 256.0f);
    uvria_xsprintf_c(texto, "%s", uvria_FESU_GetPlayerPosString(ficha.posicao));
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(UINT32_MAX, 0);
    uvria_XGSFont_PrintWrapfUnicode((float)(c->x + 13), y, 2, c->largura, 48.0f, u"%s", texto);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_CINZA, 0);
    uvria_XGSFont_PrintWrapfUnicode((float)(c->x + 29), y, 2, (float)(largura - 41), 48.0f, u"%s", nome);
    uvria_xsnprintf(texto, TEXTO, u"%i", uvria_PU_GetPlayerRating_id(ficha.id));
    uvria_XGSFont_SetAlign(2);
    uvria_FEBU_PanelBox_coordenadas((float)(direita - 10), y, 14.0f, 12.0f, UINT32_MAX, false, 15, true);
    uvria_XGSFont_PrintWrapfUnicode((float)(direita - 3), y, 2, 30.0f, 30.0f, u"%s", texto);
    c->y = (int32_t)(y + (altura_de((float)(largura - 29), nome) + 3.0f));
}

static void mostra_botao(uvria_CFEComponent *const *botao, float desvio)
{
    uvria_CFEComponent_SetManualOffset(*botao, 0.0f, desvio);
    (*botao)->vt->Render(*botao);
}

/* _ZN17CFEJobOfferDialog6RenderEPv @001eb3b4

 * ret(uvria_FTSstring)@0x9ba,0x991=texto:%s */
void uvria_CFEJobOfferDialog_Render(void *dados)
{
    (void)dados;
    const uvria_AnexoEmprego_13 *oferta = &uvria_CFEJobOfferDialog_oferta;
    const uvria_TRect *quadro = &uvria_CFEJobOfferDialog_ms_tRect;
    float desvio = uvria_CFEJobOfferDialog_ms_pMessageBox->vt->GetYOffset(uvria_CFEJobOfferDialog_ms_pMessageBox);
    int32_t topo = mostra_clube(oferta, quadro, desvio);
    float metade = (float)(int32_t)(quadro->largura * 0.5f - 10.0f);
    mostra_torneios(oferta, (uvria_Coluna_13){ (int32_t)(quadro->x + 5.0f), topo, metade });

    uvria_letra texto[TEXTO];
    uvria_FESU_SetFont(2);
    uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FTSstring(0x399));
    uvria_Coluna_13 c = { (int32_t)(quadro->x + quadro->largura * 0.5f + 2.0f), topo, metade };
    float largura = (float)(int32_t)(quadro->largura * 0.5f - 5.0f);
    uvria_XGSFont_PrintWrapfUnicode((float)c.x, (float)c.y, 2, largura, 48.0f, u"%s", texto);
    desce(&c, altura_de(largura, texto));
    uvria_FESU_SetFont(1);
    for (int32_t i = 0; i < DESTAQUES; ++i) mostra_destaque(&c, &oferta->destaques[i]);
    mostra_botao(&uvria_CFEJobOfferDialog_ms_pAcceptButton, desvio);
    mostra_botao(&uvria_CFEJobOfferDialog_ms_pDeclineButton, desvio);
}
