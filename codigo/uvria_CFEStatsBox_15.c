/* Quadro de estatísticas: desenho de cada tipo de item. */
#include "uvria_CFEStatsBox_15.h"
#include "uvria_CFEStars.h"
#include "uvria_FTS2D.h"

typedef struct { uint8_t desconhecido_0[2]; uvria_letra nome[131]; int32_t classe, nacionalidade; } uvria_Agente_15;
UVRIA_LAYOUT_FIXO(uvria_Agente_15, classe, 0x108);
typedef struct { uint8_t desconhecido_0[2]; uvria_letra nome[131]; } uvria_Treinador_15;
enum { QUADRO_LISTA = 0, QUADRO_ROLAGEM = 1 };
static const uint32_t CINZA = 0xff383838, BRANCO = 0xffffffff, FAIXA_CLARA = 0x50ffffff, FAIXA_ESCURA = 0x46000000;

UVRIA_JOGO(FS_iFormationPlayerPos) extern const int32_t uvria_FS_iFormationPlayerPos[20][11];
UVRIA_JOGO(_Z17FESU_DrawTextBoldPKwffj) extern void uvria_FESU_DrawTextBold(const uvria_letra *texto, float x, float y, uint32_t cor);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *nome, const uvria_Titular_15 *jogador, float largura);
UVRIA_JOGO(sTestString) extern const uvria_letra *uvria_sTestString;
UVRIA_JOGO(_ZN8CFEStarsC2Eiffif) extern uvria_CFEStars *uvria_CFEStars_cria(uvria_CFEStars *este, int32_t time, float x, float y, int32_t estilo, float altura);
UVRIA_JOGO(_ZN11CCompAgents21GetAvailableAgentInfoEi) extern uvria_Agente_15 *uvria_CCompAgents_GetAvailableAgentInfo(void *este, int32_t indice);
UVRIA_JOGO(_ZN12CCompCoaches21GetAvailableCoachInfoEi) extern uvria_Treinador_15 *uvria_CCompCoaches_GetAvailableCoachInfo(void *este, int32_t indice);
UVRIA_JOGO(_ZN12CCompCoaches16GetBestAttributeEP10TCoachInfo) extern uint8_t uvria_CCompCoaches_GetBestAttribute(void *treinador);
UVRIA_JOGO(_ZN12CCompCoaches20GetCoachPriceCreditsEP10TCoachInfo) extern int32_t uvria_CCompCoaches_GetCoachPriceCredits(void *treinador);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto, ...);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z21FETU_GetTeamLogoThumbP6TImageii) extern void uvria_FETU_GetTeamLogoThumb(void *imagem, int32_t equipe, int32_t modo);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_ZN11CFEStatsBox11GetStatPosXEP5CStat) extern float uvria_CFEStatsBox_GetStatPosX(const void *este, const void *item);
UVRIA_JOGO(_ZN11CFEStatsBox8GetAlphaEfff) extern float uvria_CFEStatsBox_GetAlpha(const void *este, float x, float y, float escala);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo, float largura, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x, float y, int modo, float largura, float altura, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *saida, const uvria_letra *origem);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int seed);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason9GetAgentsEv) extern void *uvria_CSeason_GetAgents(void);
UVRIA_JOGO(_ZN11CCompAgents21GetNumAvailableAgentsEv) extern int32_t uvria_CCompAgents_GetNumAvailableAgents(void *este);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int n);
UVRIA_JOGO(_ZN11CFEStatsBox19GetAlphaFromTextPosEfff) extern float uvria_CFEStatsBox_GetAlphaFromTextPos(const void *este, float x, float y, float escala);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z25FESU_GetNationalityString8ECountry) extern const uvria_letra *uvria_FESU_GetNationalityString(int32_t pais);
UVRIA_JOGO(_Z24FESU_GetAgentClassString11EAgentClassb) extern const uvria_letra *uvria_FESU_GetAgentClassString(int32_t classe, bool extensa);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN11CCompAgents20GetAgentPriceCreditsEP10TAgentInfo) extern int32_t uvria_CCompAgents_GetAgentPriceCredits(void *info);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(void *este);
UVRIA_JOGO(_Z26FESU_GetTrainingTypeString22EPlayerDevTrainingType) extern const uvria_letra *uvria_FESU_GetTrainingTypeString(int32_t tipo);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float x, float y, float w, float h, uint32_t cor, bool plano, float raio, int32_t mascara, float alfa, bool extra, uint32_t contorno);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(void *imagem, int32_t time, bool a, int32_t b, int32_t c, int32_t d);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(void *imagem, float x, float y, float w, float h);
UVRIA_JOGO(_ZN8CFEStars6RenderEv) extern void uvria_CFEStars_Render(void *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void *uvria_CFEComponent_destroi(void *este);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_Z18FETU_GetLeagueLogoP6TImageiiPc) extern void uvria_FETU_GetLeagueLogo(void *imagem, int32_t liga, int32_t modo, char *nome);
UVRIA_JOGO(_ZN8CFEPanel10GetColumnWEi) extern int32_t uvria_CFEPanel_GetColumnW(int32_t coluna);
UVRIA_JOGO(_ZN12CTeamTactics16GetFormationNameEi) extern const char *uvria_CTeamTactics_GetFormationName(int32_t formacao);
UVRIA_JOGO(_ZN12CTeamTactics31GetPhilosophyNameFromPhilosophyEi) extern const uvria_letra *uvria_CTeamTactics_GetPhilosophyNameFromPhilosophy(int32_t estilo);
UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int uvria_PU_GetGeneralPosFromPos(int32_t posicao);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z18FESU_GetDateStringPwPK9CDateInfob) extern uvria_letra *uvria_FESU_GetDateString(uvria_letra *destino, const void *data, bool regional);
UVRIA_JOGO(_Z22FETU_GetTeamPrimaryColib) extern uint32_t uvria_FETU_GetTeamPrimaryCol(int32_t time, bool casa);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;

/* altura em que o item aparece; na rolagem, o que já passou por cima volta embaixo */
static float posicao_y(const void *quadro, const void *item, bool repetido)
{
    const uvria_CFEStatsBox *este = quadro;
    const uvria_Estatistica_caixa *p = este->itens, *alvo = item;
    float y = este->y;
    if (este->tipo == QUADRO_LISTA) {
        for (; p != alvo; ++p) y = y + p->altura + 14.0f;
    } else if (este->tipo == QUADRO_ROLAGEM && este->direcao == 0 && este->total > 0) {
        float volta = 0.0f;
        bool chegou = false;
        for (int32_t i = 0; i < este->total; ++i, ++p) {
            volta += p->altura;
            if (p == alvo) chegou = true;
            if (!chegou) y = y + p->altura + 14.0f;
            volta += 14.0f;
        }
        if (repetido) y = volta + y;
        if (y + alvo->altura < este->area.y) y = volta + y;
    }
    return y;
}

static void muda_cor(uint32_t cor, float alfa)
{
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor, alfa), 0);
}

/* faixa com o título em negrito, sempre em ponto inteiro */
static void faixa_de_titulo(uvria_letra *titulo, float x, float y, float largura, float alfa, uint32_t fundo, uint32_t cor)
{
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFontScaleForWidth(titulo, (int32_t)largura - 5, -1.0f);
    const float h = uvria_XGSFont_GetUnicodeTextDimensionsf(titulo).y;
    const float xi = (float)(int32_t)x, yi = (float)(int32_t)y - 2.0f;
    uvria_FTS2D_DrawRectCol(xi - 4.0f, (float)(int32_t)yi, (float)(int32_t)largura, h + 2.0f, uvria_XGSColour_AddPercentileAlpha(fundo, alfa - 0.1f));
    uvria_FESU_DrawTextBold(titulo, xi, (float)((int32_t)yi + 1), uvria_XGSColour_AddPercentileAlpha(cor, alfa));
}

static void desenha_escudo(int32_t time, float x, float y, float lado, uint32_t cor)
{
    uvria_Imagem_2d escudo;
    uvria_FETU_GetTeamLogoThumb(&escudo, time, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, x, y, lado, lado, cor);
}

/* _ZN11CFEStatsBox15RenderBasicTextEP5CStatb @00210ac8
*/
void uvria_CFEStatsBox_RenderBasicText(uvria_Quadro_textos_15 *este, uvria_Item_texto_15 *item, bool repetido)
{
    uvria_FESU_SetFont(0);
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y + item->altura * 0.5f, item->altura);
    uvria_XGSFont_SetAlign(0);
    for (int32_t i = 0; i < item->total; ++i) {
        uvria_letra *texto = item->textos[i];
        uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, texto);
        if (i == 0 && texto[0]) {
            uvria_FESU_Capitalize(texto, texto, 512);
            faixa_de_titulo(texto, x, y, este->area.largura, alfa, FAIXA_CLARA, CINZA);
            uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, texto);
            y += 10.0f;
            continue;
        }
        uvria_FESU_SetFontScale(1.0f, -1.0f);
        muda_cor(CINZA, alfa);
        if (este->direcao == 1) uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(este->area.largura - 1.0f), -1.0f);
        uvria_XGSFont_PrintWrapfUnicode(x, y, 2, este->area.largura - 4.0f - 2.0f, item->altura, u"%s", texto);
        const float h = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura - 4.0f - 2.0f, texto).y;
        if (este->direcao != 1) y = y + 2.0f + h;
    }
}

/* título das listas de contratação; devolve a altura da linha */
static float titulo_da_lista(int32_t rotulo, float x, float y, float largura, float alfa)
{
    uvria_letra titulo[256];
    uvria_xstrcpy(titulo, uvria_FTSstring(rotulo));
    uvria_FESU_Capitalize(titulo, titulo, 256);
    const float h = uvria_XGSFont_GetUnicodeTextDimensions(titulo).y;
    faixa_de_titulo(titulo, x, y, largura, alfa, FAIXA_CLARA, CINZA);
    muda_cor(CINZA, alfa);
    return h;
}

/* _ZN11CFEStatsBox15RenderAgentListEP5CStatb @002143f4 : mostra dois agentes sorteados pelo turno

 * ignora=uvria_CFEStatsBox_GetAlphaFromTextPos.x,uvria_CFEStatsBox_GetAlphaFromTextPos.escala */
void uvria_CFEStatsBox_RenderAgentList(uvria_Quadro_textos_15 *este, uvria_Item_texto_15 *item, bool repetido)
{
    uvria_XSYS_RandomSetSeed(uvria_CSeason_GetCurrentTurn());
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    uvria_FESU_SetFont(0);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y, item->altura);
    void *agentes = uvria_CSeason_GetAgents();
    const int32_t total = uvria_CCompAgents_GetNumAvailableAgents(agentes);
    const float h = titulo_da_lista(0x8ab, x, y, item->largura, alfa);
    bool usados[5] = { false };
    for (int32_t i = 0; i < (total < 2 ? total : 2); ++i) {
        int32_t qual;
        do qual = uvria_XSYS_Random(total); while (usados[qual]);
        usados[qual] = true;
        y = h + y + 2.0f;
        uvria_XGSFont_SetAlign(0);
        const float xl = uvria_CFEStatsBox_GetStatPosX(este, item);
        const float alfa_linha = uvria_CFEStatsBox_GetAlphaFromTextPos(este, 0.0f, y, 0.0f);
        uvria_Agente_15 *agente = uvria_CCompAgents_GetAvailableAgentInfo(agentes, qual);
        muda_cor(CINZA, alfa_linha);
        uvria_letra texto[256];
        uvria_xsprintf_c(texto, "%s", agente->nome);
        uvria_XGSFont_PrintfUnicode(xl, y, u"%s", texto);
        uvria_xsprintf_c(texto, "%s", uvria_FESU_GetNationalityString(agente->nacionalidade));
        uvria_XGSFont_PrintfUnicode(xl + 85.0f, y, u"%s", texto);
        uvria_xsprintf_c(texto, "%s", uvria_FESU_GetAgentClassString(agente->classe, 0));
        uvria_XGSFont_PrintfUnicode(xl + 85.0f + 90.0f, y, u"%s", texto);
        uvria_XGSFont_SetAlign(1);
        const uvria_letra *formato = uvria_FTSstring(0x759);
        uvria_xsnprintf(texto, 256, formato, uvria_CCompAgents_GetAgentPriceCredits(agente));
        const float xd = uvria_CFEStatsBox_GetStatPosX(este, item) + item->largura - 10.0f;
        uvria_XGSFont_PrintfUnicode(xd, y, u"%s", texto);
    }
}

/* _ZN11CFEStatsBox15RenderCoachListEP5CStatb @002148ac : dois treinadores sorteados pelo turno

 * ignora=uvria_CFEStatsBox_GetAlphaFromTextPos.x,uvria_CFEStatsBox_GetAlphaFromTextPos.escala */
void uvria_CFEStatsBox_RenderCoachList(uvria_Quadro_textos_15 *este, uvria_Item_texto_15 *item, bool repetido)
{
    uvria_XSYS_RandomSetSeed(uvria_CSeason_GetCurrentTurn());
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    uvria_FESU_SetFont(0);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y, item->altura);
    void *treinadores = uvria_CSeason_GetCoaches();
    uvria_CCompCoaches_GetNumAvailableCoaches(treinadores);
    const float h = titulo_da_lista(0x8e0, x, y, item->largura, alfa);
    const int32_t total = uvria_CCompCoaches_GetNumAvailableCoaches(treinadores);
    bool usados[5] = { false };
    for (int32_t i = 0; i < (total < 2 ? total : 2); ++i) {
        int32_t qual;
        do qual = uvria_XSYS_Random(uvria_CCompCoaches_GetNumAvailableCoaches(treinadores)); while (usados[qual]);
        usados[qual] = true;
        y = h + y + 2.0f;
        uvria_XGSFont_SetAlign(0);
        const float xl = uvria_CFEStatsBox_GetStatPosX(este, item);
        const float alfa_linha = uvria_CFEStatsBox_GetAlphaFromTextPos(este, 0.0f, y, 0.0f);
        uvria_Treinador_15 *treinador = uvria_CCompCoaches_GetAvailableCoachInfo(treinadores, qual);
        muda_cor(CINZA, alfa_linha);
        uvria_XGSFont_SetAlign(0);
        uvria_letra texto[256];
        uvria_xsprintf_c(texto, "%s", treinador->nome);
        uvria_XGSFont_PrintfUnicode(xl, y, u"%s", texto);
        uvria_xsprintf_c(texto, "%s", uvria_FESU_GetTrainingTypeString(uvria_CCompCoaches_GetBestAttribute(treinador)));
        uvria_XGSFont_PrintfUnicode(xl + 110.0f, y, u"%s", texto);
        uvria_XGSFont_SetAlign(1);
        const float xd = uvria_CFEStatsBox_GetStatPosX(este, item) + item->largura - 10.0f;
        const uvria_letra *formato = uvria_FTSstring(0x759);
        uvria_xsnprintf(texto, 256, formato, uvria_CCompCoaches_GetCoachPriceCredits(treinador));
        uvria_XGSFont_PrintfUnicode(xd, y, u"%s", texto);
    }
}

static void linha_ajustada(uvria_letra *texto, float x, float y, float largura)
{
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)largura, 1.0f);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
}

/* _ZN11CFEStatsBox17RenderManagerInfoEP5CStatb @00213eb8 : este tipo não aparece repetido na rolagem
*/
void uvria_CFEStatsBox_RenderManagerInfo(uvria_Quadro_treinador_15 *este, uvria_Item_treinador_15 *item, bool repetido)
{
    (void)repetido;
    uvria_FESU_SetFont(0);
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item), y = posicao_y(este, item, false);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y + item->altura * 0.5f, item->altura);
    uvria_CFEPanel *painel = este->peca.painel;
    const float w = este->area.largura, x_caixa = este->area.x + painel->peca.vt->GetXOffset(&painel->peca);
    const uint32_t fundo = uvria_XGSColour_AddPercentileAlpha(uvria_XGSColour_AddPercentileAlpha(0xff303030, 0.5f), alfa);
    uvria_FEBU_RoundedBox_coordenadas((float)(int32_t)x_caixa, (float)(int32_t)y - 2.0f, (float)(int32_t)(w + 2.0f), (float)(int32_t)item->altura + 4.0f, fundo, 0, 0.0f, 15, 1.0f, 0, 0xff000000);
    faixa_de_titulo(item->nome, x, y, w + 2.0f, alfa, 0xff303030, BRANCO);
    const float h = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, item->nome).y;
    float yl = y + 2.0f + (h - 1.0f);
    uvria_Imagem_2d escudo;
    uvria_FETU_GetTeamLogo(&escudo, item->time, 0, -1, -2, 3);
    uvria_FTS2D_DrawTexScale_imagem(&escudo, x + este->area.largura - 32.0f - 2.0f, yl, 32.0f, 32.0f);
    painel = este->peca.painel;
    uvria_CFEStars estrelas;
    uvria_CFEStars_cria(&estrelas, item->time, este->area.x + 3.0f + painel->peca.vt->GetXOffset(&painel->peca), yl + 10.0f, 1, 10.0f);
    uvria_CFEStars_Render(&estrelas);

    muda_cor(BRANCO, alfa);
    yl += 11.0f;
    linha_ajustada(item->frase, x, yl, (float)(int32_t)este->area.largura - 37.0f);
    yl = yl + 2.0f + h;
    linha_ajustada(item->cargo, x, yl, este->area.largura - 2.0f - 32.0f);
    yl = yl + 2.0f + h;
    linha_ajustada(item->linha_a, x, yl, este->area.largura - 2.0f - 3.0f);
    yl = yl + 2.0f + h;
    linha_ajustada(item->linha_b, x, yl, este->area.largura - 2.0f - 3.0f);
    yl = yl + 2.0f + h;
    linha_ajustada(item->linha_c, x, yl, este->area.largura - 2.0f - 3.0f);
    uvria_CFEComponent_destroi(&estrelas);
}

/* nome do time numa ponta da linha; o da pessoa vai em negrito */
static void nome_na_linha(int32_t time, bool dela, float x, float y, float largura, float alfa)
{
    uvria_FESU_SetFontScaleForWidth(uvria_CDataBase_GetTeamName(time, 2, 1, -1), (int32_t)largura, 1.0f);
    const uvria_letra *nome = uvria_CDataBase_GetTeamName(time, 2, 1, -1);
    if (dela) uvria_FESU_DrawTextBold(nome, x, y, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa));
    else uvria_XGSFont_PrintfUnicode(x, y, u"%s", nome);
}

/* _ZN11CFEStatsBox17RenderFixtureListEP5CStatb @002125a0

 * ignora=uvria_CFEStatsBox_GetAlphaFromTextPos.x,uvria_CFEStatsBox_GetAlphaFromTextPos.escala */
void uvria_CFEStatsBox_RenderFixtureList(uvria_Quadro_jogos_15 *este, uvria_Item_jogos_15 *item, bool repetido)
{
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    uvria_FESU_SetFont(0);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y, item->altura);
    uvria_FESU_Capitalize(item->titulo, item->titulo, 256);
    const float h = uvria_XGSFont_GetUnicodeTextDimensions(item->titulo).y;
    faixa_de_titulo(item->titulo, x, y, item->largura, alfa, FAIXA_CLARA, CINZA);
    uvria_XGSFont_SetAlign(0);
    muda_cor(CINZA, alfa);
    y = y + h + 2.0f;
    uvria_CFEStatsBox_GetAlphaFromTextPos(este, 0.0f, y, 0.0f);
    const float meia = este->area.largura * 0.5f, recuo = meia - 10.0f, centro = uvria_CFEComponent_GetDrawX(&este->peca) + meia;
    const int32_t jogos = item->total_times / 2;
    for (int32_t i = 0; i < jogos; ++i) {
        const float alfa_linha = uvria_CFEStatsBox_GetAlphaFromTextPos(este, 0.0f, y, 0.0f);
        const uvria_Jogo_do_quadro_15 jogo = item->jogos[i];
        uvria_XGSFont_SetAlign(0);
        if (jogo.mandante == item->time || jogo.visitante == item->time)
            uvria_FTS2D_DrawRectCol(uvria_CFEStatsBox_GetStatPosX(este, item) - 4.0f, y - 1.0f, este->area.largura, h + 2.0f, FAIXA_ESCURA);
        muda_cor(jogo.mandante == item->time || jogo.visitante == item->time ? BRANCO : CINZA, alfa_linha);
        nome_na_linha(jogo.mandante, jogo.mandante == item->time, centro - recuo, y, recuo - 4.0f, alfa_linha);
        uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_PrintfUnicode(centro, y, u"%s", uvria_FTSstring(0x12));
        uvria_XGSFont_SetAlign(1);
        muda_cor(jogo.mandante == item->time || jogo.visitante == item->time ? BRANCO : CINZA, alfa_linha);
        nome_na_linha(jogo.visitante, jogo.visitante == item->time, recuo + centro, y, recuo - 4.0f, alfa_linha);
        y = y + uvria_XGSFont_GetUnicodeTextDimensionsf(uvria_CDataBase_GetTeamName(jogo.visitante, 2, 1, -1)).y + 2.0f;
    }
}

/* _ZN11CFEStatsBox17RenderLeagueTableEP5CStatb @00211f2c : mostra as linhas em volta do time da pessoa

 * ignora=uvria_CFEStatsBox_GetAlphaFromTextPos.x,uvria_CFEStatsBox_GetAlphaFromTextPos.escala */
void uvria_CFEStatsBox_RenderLeagueTable(uvria_Quadro_liga_15 *este, uvria_Item_liga_15 *item, bool repetido)
{
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    uvria_FESU_SetFont(0);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y, item->altura);
    uvria_FESU_Capitalize(item->titulo, item->titulo, 256);
    const float h = uvria_XGSFont_GetUnicodeTextDimensions(item->titulo).y;
    faixa_de_titulo(item->titulo, x, y, item->largura, alfa, FAIXA_CLARA, CINZA);
    uvria_XGSFont_SetAlign(0);
    muda_cor(CINZA, alfa);

    int32_t da_pessoa = -1;
    for (int32_t i = 0; i < item->total; ++i) if (item->linhas[i].time == item->time) da_pessoa = i;
    const int32_t quantas = item->total < item->mostra ? item->total : item->mostra;
    int32_t primeira = da_pessoa - quantas / 2;
    if (primeira < 0) primeira = 0;
    else if (primeira + quantas > item->total - 1) primeira = item->total - quantas;

    const float x_topo = uvria_CFEStatsBox_GetStatPosX(este, item) + 12.0f, x_nome = x_topo + 8.0f, x_saldo = h + 4.0f + x_nome + 37.0f;
    y = y + h + 2.0f;
    uvria_CFEStatsBox_GetAlphaFromTextPos(este, 0.0f, y, 0.0f);
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_PrintfUnicode(x_topo, y, u"%s", uvria_FTSstring(0x85));
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_PrintfUnicode(x_nome, y, u"%s", uvria_FTSstring(0x887));
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_PrintfUnicode(x_saldo, y, u"%s", uvria_FTSstring(0x856));
    uvria_XGSFont_PrintfUnicode(x_saldo + 24.0f, y, u"%s", uvria_FTSstring(0x21d));

    for (int32_t i = primeira; i < primeira + quantas; ++i) {
        const uvria_Linha_da_liga_15 *linha = &item->linhas[i];
        y = h + y + 2.0f;
        const float xl = uvria_CFEStatsBox_GetStatPosX(este, item) + 8.0f;
        const float alfa_linha = uvria_CFEStatsBox_GetAlphaFromTextPos(este, 0.0f, y, 0.0f);
        const bool dela = linha->time == item->time;
        if (dela) uvria_FTS2D_DrawRectCol(uvria_CFEStatsBox_GetStatPosX(este, item) - 4.0f, y - 1.0f, este->area.largura, h + 2.0f, FAIXA_ESCURA);
        muda_cor(dela ? BRANCO : CINZA, alfa_linha);
        uvria_XGSFont_SetAlign(0);
        uvria_letra texto[256];
        uvria_xsprintf_c(texto, "%i", i + 1);
        uvria_XGSFont_PrintfUnicode(xl, y, u"%s", texto);
        const float x_escudo = xl + 12.0f, xn = h + 4.0f + x_escudo;
        uvria_Imagem_2d escudo;
        uvria_FETU_GetTeamLogoThumb(&escudo, linha->time, 3);
        uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, x_escudo, y, h, h, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa_linha));
        uvria_XGSFont_SetAlign(0);
        uvria_xsprintf_c(texto, "%s", uvria_CDataBase_GetTeamName(linha->time, 0, 1, -1));
        if (linha->time == item->time) uvria_FESU_DrawTextBold(texto, xn, y, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa_linha));
        else uvria_XGSFont_PrintfUnicode(xn, y, u"%s", texto);
        uvria_XGSFont_SetAlign(1);
        uvria_xsprintf_c(texto, linha->saldo > 0 ? "+%i" : "%i", linha->saldo);
        uvria_XGSFont_PrintfUnicode(xn + 37.0f, y, u"%s", texto);
        uvria_xsprintf_c(texto, "%i", linha->pontos);
        uvria_XGSFont_PrintfUnicode(xn + 37.0f + 24.0f, y, u"%s", texto);
    }
}

/* _ZN11CFEStatsBox14RenderTeamInfoEP5CStatb @00212ad8
*/
void uvria_CFEStatsBox_RenderTeamInfo(uvria_Quadro_time_15 *este, uvria_Item_time_15 *item, bool repetido)
{
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y + item->altura * 0.5f, item->altura);
    float alfa_escudos = 1.0f;
    uvria_FESU_SetFont(0);
    if (uvria_xstrlen(item->titulo)) {
        const float h = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, item->titulo).y;
        faixa_de_titulo(item->titulo, x, y, item->largura, alfa, FAIXA_CLARA, CINZA);
        muda_cor(CINZA, alfa);
        y = y + h + 2.0f;
        alfa_escudos = 0.6f;
    } else muda_cor(CINZA, alfa);

    const float linha = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, uvria_sTestString).y;
    uvria_letra torneio[256];
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_Capitalize(torneio, uvria_FESU_GetTournamentName_id(item->torneio, 0), 256);
    uvria_FESU_SetFontScaleForWidth(torneio, (int32_t)(este->area.largura - linha - 10.0f), 1.0f);
    if (uvria_xstrlen(item->titulo)) uvria_XGSFont_PrintfUnicode(x, y, u"%s", torneio);
    else faixa_de_titulo(torneio, x, y, item->largura, alfa, FAIXA_CLARA, CINZA);

    uvria_Imagem_2d escudo_liga, escudo;
    uvria_FETU_GetLeagueLogo(&escudo_liga, item->liga, 3, 0);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo_liga, x + item->largura - linha - 6.0f, y - 1.0f, linha, linha, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa * alfa_escudos));
    y = y + linha + 4.0f;
    uvria_FESU_SetFont(2);
    uvria_FETU_GetTeamLogoThumb(&escudo, item->time, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, x, y, 26.0f, 26.0f, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa * alfa_escudos));
    const uvria_letra *nome = uvria_CDataBase_GetTeamName(item->time, 2, 1, -1);
    uvria_FESU_SetFontScaleForWidth(nome, (int32_t)(este->area.largura - 26.0f), 1.0f);
    const float x_nome = x + 26.0f + 1.0f;
    uvria_XGSFont_PrintfUnicode(x_nome, y, u"%s", nome);
    uvria_CFEStars estrelas;
    uvria_CFEStars_cria(&estrelas, item->time, x_nome, y + uvria_XGSFont_GetUnicodeTextDimensionsf(nome).y + 2.0f + 10.0f, 1, -1.0f);
    uvria_CFEStars_Render(&estrelas);
    uvria_CFEComponent_destroi(&estrelas);
}

/* _ZN11CFEStatsBox11RenderSquadEP5CStatb @002137b8 : escalação em duas colunas de seis, ou uma só quando o quadro é estreito
*/
void uvria_CFEStatsBox_RenderSquad(uvria_Quadro_escalacao_15 *este, uvria_Item_escalacao_15 *item, bool repetido)
{
    static const uint32_t cor_da_posicao[4] = { 0xff3264ff, 0xff10c864, 0xffffc832, 0xffff323c };
    uvria_FESU_SetFont(0);
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item), y = posicao_y(este, item, repetido);
    const int32_t coluna = uvria_CFEPanel_GetColumnW(0);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x, y, item->altura);
    muda_cor(CINZA, alfa);
    uvria_letra titulo[256];
    const uvria_letra *rotulo = uvria_FTSstring(0x349);
    const char *formacao = uvria_CTeamTactics_GetFormationName(item->formacao);
    uvria_xsprintf_c(titulo, "%s: %s (%s)", rotulo, formacao, uvria_CTeamTactics_GetPhilosophyNameFromPhilosophy(item->filosofia));
    uvria_FESU_Capitalize(titulo, titulo, 256);
    const float h = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(0, item->largura, titulo).y;
    faixa_de_titulo(titulo, x, y, item->largura, alfa, FAIXA_CLARA, CINZA);
    uvria_XGSFont_SetAlign(0);
    muda_cor(CINZA, alfa);

    const bool duas = este->area.largura > (float)(coluna + 10);
    const float espaco = (duas ? item->largura * 0.5f : item->largura) - 30.0f, topo = y + h + 2.0f;
    float xl = x, yl = topo;
    for (int32_t i = 0; i < 11; ++i) {
        const uvria_Titular_15 *jogador = &item->titulares[i];
        if (duas) {
            xl = x + (float)(i / 6) * (este->area.largura * 0.5f);
            yl = topo + (float)(i % 6 * 11);
        }
        const uint32_t posicao = (uint32_t)uvria_PU_GetGeneralPosFromPos(uvria_FS_iFormationPlayerPos[item->formacao][i]);
        const uint32_t cor = posicao < 4 ? cor_da_posicao[posicao] : cor_da_posicao[0];
        const float alfa_linha = uvria_CFEStatsBox_GetAlpha(este, xl, yl, 20.0f);
        const uint32_t cor_barra = uvria_XGSColour_AddPercentileAlpha(cor, alfa_linha);
        uvria_XGSFont_SetAlign(0);
        uvria_FESU_SetFontScale(1.0f, -1.0f);
        muda_cor(CINZA, alfa_linha);
        uvria_letra texto[256];
        uvria_FESU_GetPlayerName(texto, jogador, 128.0f);
        const float hl = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, texto).y;
        uvria_FESU_SetFontScaleForWidth(texto, (int32_t)espaco, 1.0f);
        float recuo = 14.0f;
        if (item->emprestado[i] || item->contratado[i]) {
            uvria_Imagem_2d icone;
            uvria_FETU_GetImage(&icone, item->emprestado[i] ? "loan_icon.png" : "contract_icon.png", 0, -1, 0, 0);
            uvria_FTS2D_DrawTexScale_imagem(&icone, xl + 13.0f, yl + 1.0f, hl - 2.0f, hl - 2.0f);
            recuo = 20.0f;
        }
        uvria_XGSFont_PrintfUnicode(xl + recuo, yl, u"%s", texto);
        if (item->machucado[i]) uvria_XGSFont_PrintfUnicode((float)(int32_t)espaco + xl + 5.0f, yl, u"(%s)", uvria_FTSstring(0x10e));
        else if (item->suspenso[i]) uvria_XGSFont_PrintfUnicode((float)(int32_t)espaco + xl + 5.0f, yl, u"(%s)", uvria_FTSstring(0x10f));
        const float altura = uvria_XGSFont_GetUnicodeTextDimensionsf(texto).y;
        uvria_FTS2D_DrawRectCol(xl + 9.0f, yl, 2.0f, altura, cor_barra);
        uvria_XGSFont_SetAlign(2);
        uvria_xsprintf_c(texto, "%i", jogador->camisa);
        uvria_XGSFont_PrintfUnicode(xl + 2.0f, yl, u"%s", texto);
        yl = yl + altura + 2.0f;
    }
}

/* nome do clube de uma ponta do negócio; sem clube, "jogador livre" */
static uvria_CXGSVector32x2 clube_do_negocio(int32_t time, float x, float y)
{
    uvria_letra texto[256];
    uvria_xsprintf_c(texto, "%s", time != -1 ? uvria_CDataBase_GetTeamName(time, 0, 1, -1) : uvria_FTSstring(0x8dc));
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
    return uvria_XGSFont_GetUnicodeTextDimensions(texto);
}

/* _ZN11CFEStatsBox19RenderTransfersInfoEP5CStatb @00213090
*/
void uvria_CFEStatsBox_RenderTransfersInfo(uvria_Quadro_transferencias_15 *este, uvria_Item_transferencias_15 *item, bool repetido)
{
    if (uvria_CSeason_GetActive() != 1) return;
    uvria_FESU_SetFont(0);
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y, item->altura);
    uvria_letra texto[256];
    uvria_xsnprintf(texto, 256, u"%s", uvria_FTSstring(0x93a));
    uvria_FESU_Capitalize(texto, texto, 256);
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)este->area.largura, -1.0f);
    faixa_de_titulo(texto, x, y, este->area.largura, alfa, FAIXA_CLARA, CINZA);
    y = y + (uvria_XGSFont_GetUnicodeTextDimensions(texto).y + 5.0f);
    for (int32_t i = 0; i < item->total; ++i) {
        const uvria_Negocio_15 *negocio = &item->negocios[i];
        uvria_Imagem_2d seta, escudo;
        uvria_FETU_GetImage(&seta, "arrow_right.png", 0, -1, 0, 0);
        const float xl = uvria_CFEStatsBox_GetStatPosX(este, item);
        const float alfa_nome = uvria_CFEStatsBox_GetAlpha(este, item->largura * 0.5f + xl, y, item->altura);
        uvria_XGSFont_SetAlign(0);
        muda_cor(CINZA, alfa_nome);
        uvria_letra nome[256];
        uvria_xsnprintf(nome, 256, u"%s", item->nomes[i]);
        uvria_xsprintf_c(texto, "%s (%s)", nome,
            negocio->valor == -1 ? uvria_FTSstring(0x852) : negocio->para == -1 ? uvria_FTSstring(0x9d9) : uvria_FESU_GetMoneyString(negocio->valor, -1, 1, -1, 1));
        const float h = uvria_XGSFont_GetUnicodeTextDimensions(texto).y;
        uvria_XGSFont_PrintfUnicode(xl, y, u"%s", texto);

        const float y_clubes = y + h, alfa_clubes = uvria_CFEStatsBox_GetAlpha(este, item->largura * 0.5f + xl, y_clubes, item->altura);
        uvria_CXGSVector32x2 dim = clube_do_negocio(negocio->de, xl, y_clubes);
        const uint32_t branco = uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa_clubes);
        float xc = xl + dim.x;
        if (negocio->de != -1) {
            uvria_FETU_GetTeamLogoThumb(&escudo, negocio->de, 3);
            uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, xc + 2.0f, y_clubes, dim.y, dim.y, branco);
            xc = dim.x + xc;      /* a original soma a largura do texto outra vez, e não a do escudo */
        }
        uvria_FTS2D_DrawTexScaleCol_imagem(&seta, xc, y_clubes + 1.0f, 7.0f, 7.0f, uvria_XGSColour_AddPercentileAlpha(CINZA, alfa_clubes));
        xc += 14.0f;
        dim = clube_do_negocio(negocio->para, xc, y_clubes);
        xc += dim.x;
        if (negocio->para != -1) {
            uvria_FETU_GetTeamLogoThumb(&escudo, negocio->para, 3);
            uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, xc + 2.0f, y_clubes, dim.y, dim.y, branco);
        }
        uvria_CFEStatsBox_GetAlpha(este, item->largura * 0.5f + xc, y_clubes + dim.y, item->altura);
        y = y_clubes + dim.y + 8.0f;
    }
}

/* o time que a pessoa dirige no modo carreira, ou o jogo marcado como dela */
static bool em_destaque(const uvria_Item_partida_15 *item, int32_t time)
{
    if (uvria_CSeason_GetActive() == 1 && uvria_CSeason_GetIsManagerMode() == 1) return time == uvria_CSeason_GetUserTeamID();
    return item->jogo.da_pessoa;
}

static void time_da_partida(const uvria_Item_partida_15 *item, int32_t time, uvria_letra *nome, float x, float y, float alfa)
{
    uvria_FESU_SetFontScaleForWidth(nome, (int32_t)(item->largura - 13.0f), 1.0f);
    if (em_destaque(item, time)) uvria_FESU_DrawTextBold(nome, x + 6.0f, y + 2.0f, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa));
    else uvria_XGSFont_PrintfUnicode(x + 6.0f, y + 2.0f, u"%s", nome);
}

/* _ZN11CFEStatsBox13RenderFixtureEP5CStatb @00210e8c : próximo jogo; em quadro largo os dois times ficam na mesma linha
*/
void uvria_CFEStatsBox_RenderFixture(uvria_Quadro_partida_15 *este, uvria_Item_partida_15 *item, bool repetido)
{
    uvria_FESU_SetFont(0);
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    const int32_t coluna = uvria_CFEPanel_GetColumnW(0);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y + item->altura * 0.5f, item->altura);
    uvria_FESU_Capitalize(item->jogo.titulo, item->jogo.titulo, 256);
    const float h = uvria_XGSFont_GetUnicodeTextDimensionsf(item->jogo.titulo).y;
    if (uvria_xstrlen(item->jogo.titulo)) faixa_de_titulo(item->jogo.titulo, x, y, item->largura, alfa, FAIXA_CLARA, CINZA);
    uvria_XGSFont_SetAlign(0);
    muda_cor(CINZA, alfa);
    y = y + h + 2.0f;

    uvria_letra texto[256], nome[256];
    if (item->jogo.data.ano) {
        uvria_FESU_GetDateString(nome, &item->jogo.data, 1);
        uvria_xsnprintf(texto, 256, u"%s", nome);
        uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
        y = y + uvria_XGSFont_GetUnicodeTextDimensionsf(texto).y + 2.0f;
    }
    if (uvria_xstrlen(item->jogo.competicao)) {
        uvria_xsnprintf(texto, 256, u"%s", item->jogo.competicao);
        uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(este->area.x + este->area.largura - x - 2.0f), -1.0f);
        uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
        y = y + uvria_XGSFont_GetUnicodeTextDimensionsf(texto).y + 2.0f;
    }
    if (uvria_xstrlen(item->jogo.local)) {
        uvria_FESU_SetFontScaleForWidth(item->jogo.local, (int32_t)este->area.largura, 1.0f);
        const float hl = uvria_XGSFont_GetUnicodeTextDimensionsf(item->jogo.local).y;
        uvria_XGSFont_PrintWrapfUnicode(x, y, 2, item->largura, item->altura, u"%s", item->jogo.local);
        y = y + hl + 2.0f;
    }

    muda_cor(BRANCO, alfa);
    uvria_FTS2D_DrawRectCol(x - 4.0f, y, este->area.largura, 13.0f, FAIXA_ESCURA);
    uvria_FTS2D_DrawRectCol(x, y, 3.0f, 13.0f, uvria_XGSColour_AddPercentileAlpha(uvria_FETU_GetTeamPrimaryCol(item->jogo.mandante, 1), alfa));
    uvria_xsnprintf(nome, 256, u"%s", uvria_CDataBase_GetTeamName(item->jogo.mandante, 2, 1, -1));
    time_da_partida(item, item->jogo.mandante, nome, x, y, alfa);
    const float w = uvria_XGSFont_GetUnicodeTextDimensionsf(nome).x;
    const bool numa_linha = este->area.largura > (float)(coluna + 10);
    float x_nome = x, x_barra = x;
    if (numa_linha) {
        const float xv = x + (w + 14.0f);
        uvria_XGSFont_PrintfUnicode(xv, y + 2.0f, u"%s", uvria_FTSstring(0x12));
        uvria_XGSFont_SetAlign(1);
        x_nome = xv + 7.0f;
    } else {
        y += 13.0f;
        uvria_FTS2D_DrawRectCol(x - 4.0f, y, este->area.largura, 13.0f, 0x32323232);
    }
    muda_cor(BRANCO, alfa);
    uvria_xsnprintf(nome, 256, u"%s", uvria_CDataBase_GetTeamName(item->jogo.visitante, 2, 1, -1));
    const float w_visitante = uvria_XGSFont_GetUnicodeTextDimensionsf(nome).x;
    if (este->area.largura > (float)(coluna + 10)) {
        x_nome = x_nome + w_visitante;
        x_barra = x_nome + 9.0f;
    }
    uvria_FTS2D_DrawRectCol(x_barra, y, 3.0f, 13.0f, uvria_XGSColour_AddPercentileAlpha(uvria_FETU_GetTeamPrimaryCol(item->jogo.visitante, 1), alfa));
    time_da_partida(item, item->jogo.visitante, nome, x_nome, y, alfa);
    if (!item->jogo.da_pessoa) return;

    y = y + 13.0f + 3.0f;
    const float xc = uvria_CFEStatsBox_GetStatPosX(este, item);
    uvria_XGSFont_SetAlign(0);
    muda_cor(0xff303030, alfa);
    uvria_Imagem_2d credito;
    uvria_FETU_GetImage(&credito, "fe_credit.png", 0, -1, 0, 0);
    uvria_FTS2D_DrawTexScale_imagem(&credito, xc - 2.0f, y - 1.0f, 11.0f, 11.0f);
    uvria_xsnprintf(texto, 256, u"%s", uvria_FTSstring(0x23a));
    uvria_XGSFont_PrintfUnicode(xc + 11.0f, y, u"%s", texto);
}

/* placar de um time, com a marca de quem passou nos pênaltis; devolve a altura */
static float gols_do_time(uvria_letra *texto, int32_t gols, uint8_t marca, float largura)
{
    if (marca & 2) uvria_xsprintf_c(texto, "%i (%s)", gols, uvria_FTSstring(0x390));
    else uvria_xsprintf_c(texto, "%i", gols);
    return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura, texto).y;
}

/* _ZN11CFEStatsBox12RenderResultEP5CStatb @002116c0
*/
void uvria_CFEStatsBox_RenderResult(uvria_Quadro_resultado_15 *este, uvria_Item_resultado_15 *item, bool repetido)
{
    uvria_FESU_SetFont(0);
    const float x = uvria_CFEStatsBox_GetStatPosX(este, item);
    float y = posicao_y(este, item, repetido);
    const float alfa = uvria_CFEStatsBox_GetAlpha(este, x + item->largura * 0.5f, y + item->altura * 0.5f, item->altura);
    const bool penaltis = (item->marca_mandante & 2) || (item->marca_visitante & 2);
    if (uvria_xstrlen(item->titulo)) {
        uvria_FESU_Capitalize(item->titulo, item->titulo, 256);
        const float h = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, item->titulo).y;
        faixa_de_titulo(item->titulo, x, y, item->largura, alfa, FAIXA_CLARA, CINZA);
        y = y + h + 2.0f;
    }
    muda_cor(CINZA, alfa);
    uvria_XGSFont_SetAlign(0);
    uvria_Imagem_2d escudo;
    if (item->numa_linha) {
        uvria_letra mandante[64], visitante[64], placar[16];
        muda_cor(CINZA, alfa);
        uvria_xsprintf_c(mandante, "%s", uvria_CDataBase_GetTeamName(item->mandante, 2, 1, -1));
        uvria_xsprintf_c(visitante, "%s", uvria_CDataBase_GetTeamName(item->visitante, 2, 1, -1));
        if (!penaltis) uvria_xsprintf_c(placar, "%i - %i", item->gols_mandante, item->gols_visitante);
        /* a original troca a ordem aqui: o "(%s)" recebe os gols do mandante */
        else if (item->marca_mandante) uvria_xsprintf_c(placar, "(%s)%i - %i", item->gols_mandante, uvria_FTSstring(0x390), item->gols_visitante);
        else uvria_xsprintf_c(placar, "%i - %i(%s)", item->gols_mandante, item->gols_visitante, uvria_FTSstring(0x390));
        uvria_FESU_SetFontScaleForWidth(placar, (int32_t)(item->largura - 15.0f), -1.0f);
        const uvria_CXGSVector32x2 dim = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, mandante);
        uvria_XGSFont_PrintWrapfUnicode(x, y, 2, item->largura, item->altura, u"%s", mandante);
        float xl = x + (dim.x + 1.0f);
        uvria_FETU_GetTeamLogoThumb(&escudo, item->mandante, 3);
        uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, xl, y, dim.y, dim.y, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa));
        xl = xl + (dim.y + 1.0f);
        uvria_XGSFont_PrintWrapfUnicode(xl, y, 2, item->largura, item->altura, u"%s", placar);
        xl = xl + (uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, placar).x + 1.0f);
        uvria_FETU_GetTeamLogoThumb(&escudo, item->visitante, 3);
        uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, xl, y, dim.y, dim.y, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa));
        uvria_XGSFont_PrintWrapfUnicode((dim.y + 1.0f) + xl, y, 2, item->largura, item->altura, u"%s", visitante);
        return;
    }
    float x_gols = x + item->largura - 13.0f;
    if ((item->marca_mandante & 2) || (item->marca_visitante & 2)) x_gols -= 8.0f;
    uvria_letra texto[256];
    uvria_xstrcpy(texto, uvria_CDataBase_GetTeamName(item->mandante, 2, 1, -1));
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(item->largura - 15.0f), -1.0f);
    const float lado = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, texto).y, x_nome = x + lado + 2.0f;
    uvria_FETU_GetTeamLogoThumb(&escudo, item->mandante, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, x, y, lado, lado, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa));
    uvria_XGSFont_PrintWrapfUnicode(x_nome, y, 2, item->largura, item->altura, u"%s", texto);
    uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, texto);
    const float h = gols_do_time(texto, item->gols_mandante, item->marca_mandante, item->largura);
    uvria_XGSFont_PrintWrapfUnicode(x_gols, y, 2, item->largura, item->altura, u"%s", texto);
    y = y + h + 2.0f;
    uvria_FETU_GetTeamLogoThumb(&escudo, item->visitante, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, x, y, lado, lado, uvria_XGSColour_AddPercentileAlpha(BRANCO, alfa));
    uvria_xstrcpy(texto, uvria_CDataBase_GetTeamName(item->visitante, 2, 1, -1));
    uvria_FESU_SetFont(0);
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(item->largura - 15.0f), -1.0f);
    uvria_XGSFont_PrintWrapfUnicode(x_nome, y, 2, item->largura, item->altura, u"%s", texto);
    uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, item->largura, texto);
    gols_do_time(texto, item->gols_visitante, item->marca_visitante, item->largura);
    uvria_XGSFont_PrintWrapfUnicode(x_gols, y, 2, item->largura, item->altura, u"%s", texto);
}

enum { ITEM_TEXTO, ITEM_PARTIDA, ITEM_RESULTADO, ITEM_LIGA, ITEM_JOGOS, ITEM_TIME, ITEM_ESCALACAO, ITEM_TRANSFERENCIAS, ITEM_TREINADOR, ITEM_AGENTES, ITEM_TREINADORES };
typedef struct { float largura, altura; } uvria_Medida_15;

/* na horizontal o item fica da largura do maior texto; na vertical, da largura do quadro */
static void alarga(const uvria_CFEStatsBox *este, uvria_Medida_15 *m, float largura)
{
    if (este->direcao == 1) m->largura = m->largura < largura ? largura : m->largura;
    else m->largura = este->area.largura;
}

static float mede(const uvria_CFEStatsBox *este, uvria_Medida_15 *m, const uvria_letra *texto)
{
    const uvria_CXGSVector32x2 dim = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura - 4.0f - 2.0f, texto);
    alarga(este, m, dim.x);
    return dim.y;
}

static float mede_na_tela(const uvria_CFEStatsBox *este, uvria_Medida_15 *m, const uvria_letra *texto)
{
    const uvria_CXGSVector32x2 dim = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, uvria_CContext_s_fViewportWidth, texto);
    alarga(este, m, dim.x);
    return dim.y;
}

static uvria_Medida_15 mede_textos(const uvria_CFEStatsBox *este, const uvria_Item_texto_15 *item)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    uvria_FESU_SetFont(0);
    if (este->direcao == 1) {
        uvria_CXGSVector32x2 dim = uvria_XGSFont_GetUnicodeTextDimensionsf(item->textos[0]);
        if (dim.y == 0.0f && uvria_xstrlen(item->textos[1])) dim = uvria_XGSFont_GetUnicodeTextDimensionsf(item->textos[1]);
        m.largura = dim.x;
        m.altura = dim.y + 2.0f;
        return m;
    }
    for (int32_t i = 0; i < item->total; ++i) {
        if (i == 0) uvria_FESU_SetFontScaleForWidth(item->textos[0], (int32_t)(este->area.largura - 2.0f), -1.0f);
        else uvria_FESU_SetFont(0);
        m.altura = m.altura + mede(este, &m, item->textos[i]);
        if (i) m.altura += 2.0f;
    }
    return m;
}

static uvria_Medida_15 mede_partida(const uvria_CFEStatsBox *este, const uvria_Item_partida_15 *item, int32_t coluna)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    uvria_letra texto[512], data[64];
    uvria_FESU_SetFont(0);
    m.altura = mede(este, &m, item->jogo.titulo) + 2.0f;
    if (item->jogo.data.ano) {
        uvria_FESU_GetDateString(data, &item->jogo.data, 1);
        uvria_xsprintf_c(texto, "%s: %s", uvria_FTSstring(0x1e4), data);
        m.altura = m.altura + mede_na_tela(este, &m, texto) + 2.0f;
    }
    if (uvria_xstrlen(item->jogo.competicao)) {
        uvria_xsnprintf(texto, 512, u"%s", item->jogo.competicao);
        m.altura = m.altura + mede_na_tela(este, &m, texto) + 2.0f;
    }
    if (uvria_xstrlen(item->jogo.local)) m.altura = m.altura + mede_na_tela(este, &m, item->jogo.local) + 2.0f;
    uvria_xsprintf_c(texto, "%s", uvria_CDataBase_GetTeamName(item->jogo.mandante, 2, 1, -1));
    uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, texto);
    m.altura = m.altura + 2.0f + 13.0f;
    if (!(este->area.largura > (float)(coluna + 10))) {
        uvria_xsprintf_c(texto, "%s", uvria_CDataBase_GetTeamName(item->jogo.visitante, 2, 1, -1));
        m.altura += 13.0f;
    }
    m.altura += 2.0f;
    if (item->jogo.da_pessoa) m.altura = m.altura + mede_na_tela(este, &m, uvria_FTSstring(0x23a)) + 2.0f;
    uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, texto);
    return m;
}

static void time_e_gols(uvria_letra *texto, int32_t time, int32_t gols, bool penaltis)
{
    const uvria_letra *nome = uvria_CDataBase_GetTeamName(time, 2, 1, -1);
    if (penaltis) uvria_xsprintf_c(texto, "%s %i (%s)", nome, gols, uvria_FTSstring(0x390));
    else uvria_xsprintf_c(texto, "%s %i", nome, gols);
}

static uvria_Medida_15 mede_resultado(const uvria_CFEStatsBox *este, const uvria_Item_resultado_15 *item)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    uvria_letra texto[512];
    const bool do_mandante = item->marca_mandante & 2, penaltis = do_mandante || (item->marca_visitante & 2);
    if (item->numa_linha) {
        const uvria_letra *mandante = uvria_CDataBase_GetTeamName(item->mandante, 2, 1, -1);
        /* defeito da original: a sigla dos pênaltis entra num "%i", só para medir a largura */
        const uvria_letra *sigla = penaltis ? uvria_FTSstring(0x390) : 0;
        const uvria_letra *visitante = uvria_CDataBase_GetTeamName(item->visitante, 2, 1, -1);
        if (!penaltis) uvria_xsprintf_c(texto, "%s %i - %i %s", mandante, item->gols_mandante, item->gols_visitante, visitante);
        else if (do_mandante) uvria_xsprintf_c(texto, "%s (%i)%i - %i %s", mandante, item->gols_mandante, sigla, item->gols_visitante, visitante);
        else uvria_xsprintf_c(texto, "%s %i - %i(%i) %s", mandante, item->gols_mandante, item->gols_visitante, sigla, visitante);
        m.altura = mede(este, &m, texto);
        m.largura = m.altura + m.altura + m.largura + 5.0f;
        return m;
    }
    if (uvria_xstrlen(item->titulo)) {
        uvria_xsnprintf(texto, 512, u"%s", item->titulo);
        m.altura = mede(este, &m, texto) + 2.0f;
    }
    time_e_gols(texto, item->mandante, item->gols_mandante, penaltis);
    m.altura = m.altura + mede(este, &m, texto) + 2.0f;
    uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, texto);
    time_e_gols(texto, item->visitante, item->gols_visitante, penaltis);
    m.altura = m.altura + mede(este, &m, texto);
    return m;
}

/* título, cabeçalho e as linhas mostradas, todos da mesma altura */
static uvria_Medida_15 mede_liga(const uvria_CFEStatsBox *este, const uvria_Item_liga_15 *item)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    uvria_FESU_SetFont(0);
    const float h = mede(este, &m, item->titulo);
    const int32_t linhas = item->total < item->mostra ? item->total : item->mostra;
    m.altura = h;
    int32_t i = -1;
    do m.altura = h + m.altura + 2.0f; while (++i < linhas);
    return m;
}

static uvria_Medida_15 mede_jogos(const uvria_CFEStatsBox *este, const uvria_Item_jogos_15 *item)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    uvria_letra nome[64];
    uvria_FESU_SetFont(0);
    m.altura = mede(este, &m, uvria_FTSstring(0xaf));
    for (int32_t i = 0; i < item->total_times / 2; ++i) {
        uvria_xstrcpy(nome, uvria_CDataBase_GetTeamName(item->jogos[i].mandante, 2, 1, -1));
        m.altura = m.altura + mede(este, &m, nome) + 2.0f;
    }
    return m;
}

static uvria_Medida_15 mede_time(const uvria_CFEStatsBox *este, const uvria_Item_time_15 *item)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    if (uvria_xstrlen(item->titulo)) {
        uvria_FESU_SetFont(0);
        uvria_XGSFont_GetUnicodeTextDimensionsf(item->titulo);
        m.altura = mede(este, &m, item->titulo) + 2.0f;
    }
    uvria_FESU_SetFont(2);
    uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, este->area.largura, uvria_sTestString);
    m.altura = m.altura + mede(este, &m, uvria_sTestString) + 2.0f;
    m.altura = m.altura + mede(este, &m, uvria_sTestString) + 2.0f;
    uvria_Imagem_2d estrela;
    uvria_FETU_GetImage(&estrela, "icon_star.png", 0, -1, 0, 0);
    m.altura = m.altura + (float)estrela.meia_altura + 2.0f;
    return m;
}

static uvria_Medida_15 mede_escalacao(const uvria_CFEStatsBox *este, const uvria_Item_escalacao_15 *item, int32_t coluna)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    uvria_letra texto[512];
    m.altura = mede(este, &m, uvria_FTSstring(0x255)) + 2.0f;
    int32_t i = 0;
    do {
        uvria_xsprintf_c(texto, "%i", item->titulares[i].camisa);
        uvria_FESU_GetPlayerName(texto, &item->titulares[i], 128.0f);
        m.altura = m.altura + mede(este, &m, texto) + 2.0f;
    } while (++i < (este->area.largura > (float)(coluna + 10) ? 6 : 11));
    return m;
}

static uvria_Medida_15 mede_transferencias(const uvria_CFEStatsBox *este, const uvria_Item_transferencias_15 *item)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    uvria_letra texto[512];
    uvria_xsnprintf(texto, 512, u"%s", uvria_FTSstring(0x93a));
    uvria_FESU_Capitalize(texto, texto, 512);
    m.altura = mede(este, &m, texto);
    for (int32_t i = 0; i < item->total; ++i) {
        const int32_t time = item->negocios[i].para;
        uvria_xsnprintf(texto, 512, u"%s", item->nomes[i]);
        m.altura = m.altura + mede(este, &m, texto);
        uvria_xsprintf_c(texto, "%s", time != -1 ? uvria_CDataBase_GetTeamName(time, 0, 1, -1) : uvria_FTSstring(0x8dc));
        m.altura = m.altura + mede(este, &m, texto) + 8.0f;
    }
    return m;
}

static uvria_Medida_15 mede_treinador(const uvria_CFEStatsBox *este, const uvria_Item_treinador_15 *item)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    m.altura = mede(este, &m, item->nome) + 7.0f + 2.0f;
    const float h = uvria_XGSFont_GetUnicodeTextDimensionsf(item->frase).y;
    for (int32_t i = 0; i < 5; ++i) m.altura = h + m.altura + 2.0f;
    m.altura += 2.0f;
    return m;
}

static uvria_Medida_15 mede_agentes(const uvria_CFEStatsBox *este)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    const int32_t total = uvria_CCompAgents_GetNumAvailableAgents(uvria_CSeason_GetAgents());
    m.altura = mede(este, &m, uvria_FTSstring(0x8ab)) + 2.0f;
    for (int32_t i = 0; i < (total < 2 ? total : 2); ++i)
        m.altura = m.altura + mede(este, &m, uvria_CCompAgents_GetAvailableAgentInfo(uvria_CSeason_GetAgents(), i)->nome) + 2.0f;
    return m;
}

static uvria_Medida_15 mede_treinadores(const uvria_CFEStatsBox *este)
{
    uvria_Medida_15 m = { 0.0f, 0.0f };
    const int32_t total = uvria_CCompCoaches_GetNumAvailableCoaches(uvria_CSeason_GetCoaches());
    m.altura = mede(este, &m, uvria_FTSstring(0x8e0)) + 2.0f;
    for (int32_t i = 0; i < (total < 2 ? total : 2); ++i)
        m.altura = m.altura + mede(este, &m, uvria_CCompCoaches_GetAvailableCoachInfo(uvria_CSeason_GetCoaches(), i)->nome) + 2.0f;
    return m;
}

/* _ZN11CFEStatsBox23CalculateStatDimensionsEP5CStati @0020e784 : altura e largura de cada item, conforme o tipo
*/
void uvria_CFEStatsBox_CalculateStatDimensions(uvria_CFEStatsBox *este, uvria_Estatistica_caixa *itens, int32_t total)
{
    uvria_FESU_SetFont(0);
    for (int32_t i = 0; i < total; ++i) {
        const void *item = &itens[i];
        const int32_t coluna = uvria_CFEPanel_GetColumnW(0);
        uvria_Medida_15 m = { 0.0f, 0.0f };
        switch (itens[i].tipo) {
        case ITEM_TEXTO: m = mede_textos(este, item); break;
        case ITEM_PARTIDA: m = mede_partida(este, item, coluna); break;
        case ITEM_RESULTADO: m = mede_resultado(este, item); break;
        case ITEM_LIGA: m = mede_liga(este, item); break;
        case ITEM_JOGOS: m = mede_jogos(este, item); break;
        case ITEM_TIME: m = mede_time(este, item); break;
        case ITEM_ESCALACAO: m = mede_escalacao(este, item, coluna); break;
        case ITEM_TRANSFERENCIAS: m = mede_transferencias(este, item); break;
        case ITEM_TREINADOR: m = mede_treinador(este, item); break;
        case ITEM_AGENTES: m = mede_agentes(este); break;
        case ITEM_TREINADORES: m = mede_treinadores(este); break;
        }
        itens[i].largura = m.largura;
        itens[i].altura = m.altura;
    }
}
