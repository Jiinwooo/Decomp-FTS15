/* Desenho das células de tabela: texto, escudo, imagem, time com estrelas e as listas especiais. */
#include "uvria_CFETable_15.h"
#include "uvria_CFEStars.h"
#include "uvria_TPlayerInfo.h"

typedef struct {                /* jogador achado na busca de transferências */
    uint8_t desconhecido_0[4];
    int32_t time;               /* -1 = sem clube */
    uvria_letra nome[18];
    uint8_t posicao, nota;
    int32_t preco;
} uvria_LinhaBusca_15;
UVRIA_LAYOUT_FIXO(uvria_LinhaBusca_15, posicao, 0x2c);
UVRIA_LAYOUT_FIXO(uvria_LinhaBusca_15, preco, 0x30);
typedef struct { uvria_CFEComponent peca; uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)]; const uvria_LinhaBusca_15 *dados; uint8_t desconhecido_ac[0xc8 - 0xac + UVRIA_PONTEIROS(2)]; float desvio_texto_x; } uvria_CelulaBusca_15;      /* a célula, só até aqui */
UVRIA_LAYOUT32(uvria_CelulaBusca_15, dados, 0xa8);
UVRIA_LAYOUT32(uvria_CelulaBusca_15, desvio_texto_x, 0xc8);

typedef struct { uint16_t jogador; uint8_t minuto; bool contra; } uvria_Gol_15;
typedef struct {                /* os dois lados de um resultado, um depois do outro */
    uint8_t desconhecido_0[4];
    uint16_t *times;
    uint8_t *gols;
    uint8_t *marcas, *por_grupo;
    const uvria_Gol_15 (**autores)[30];
} uvria_UltimoResultado_15;
UVRIA_LAYOUT32(uvria_UltimoResultado_15, autores, 0x14);
typedef struct { uvria_CFEComponent peca; uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)]; const uvria_UltimoResultado_15 *dados; } uvria_CelulaResultado_15;     /* a mesma célula, só até aqui */
UVRIA_LAYOUT32(uvria_CelulaResultado_15, dados, 0xa8);

typedef struct { uint8_t desconhecido_0[0x106]; uint8_t niveis[6]; } uvria_LinhaTreinador_15;
typedef struct { uint8_t desconhecido_0[4]; int32_t total; uint8_t desconhecido_8[0x80]; int32_t ids[32]; } uvria_TTeamPlayerLink_15;
UVRIA_LAYOUT_FIXO(uvria_TTeamPlayerLink_15, ids, 0x88);

enum { TEM_BUSCA = 1, TEM_EMAIL = 2, TEM_RESULTADO = 4, TEM_TREINADOR = 8, TEM_TREINO = 0x10 };
enum { TEXTO = 1, ESCUDO, IMAGEM, TIME };
enum { SEM_ESTRELAS = 1, IMAGEM_A_ESQUERDA = 4, FUNDO_ESCURO = 8, SO_ESTRELAS = 0x10, CADEADO = 0x100, QUEBRA_LINHA = 0x200 };

UVRIA_JOGO(_ZN8CFEStarsC2Eiffif) extern uvria_CFEStars *uvria_CFEStars_cria(uvria_CFEStars *este, int32_t time, float x, float y, int32_t estilo, float altura);
UVRIA_JOGO(_ZN9CDataBase19GetPlayerInfoSimpleER11TPlayerInfoib) extern bool uvria_CDataBase_GetPlayerInfoSimple(uvria_TPlayerInfo *saida, int32_t id, bool completo);
UVRIA_JOGO(_ZN12CFETableCell15RenderEmailInfoEif) extern void uvria_CFETableCell_RenderEmailInfo(void *este, int32_t coluna, float alfa);
UVRIA_JOGO(GFXUTIL_fHardwareScale) extern float uvria_GFXUTIL_fHardwareScale;
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo, float largura, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(void *este);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z14FEBU_RatingBoxffffj) extern void uvria_FEBU_RatingBox(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_ZN8CFEPitch25GetPlayerPosColourFromPosEh) extern uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t setor);
UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int uvria_PU_GetGeneralPosFromPos(int32_t posicao);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a, uint32_t b, float t);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float x, float y, float w, float h, uint32_t cor, bool plano, float raio, int32_t mascara, float alfa, bool extra, uint32_t contorno);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN12CFEComponent16s_eTransitionDirE) extern int32_t uvria_CFEComponent_s_eTransitionDir;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, void *jogador, float largura);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink_15 *uvria_CDataBase_GetTeamLink(int32_t time, void *lista, int32_t total);
UVRIA_JOGO(_Z8xstrlcatPwPKwj) extern int uvria_xstrlcat(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x, float y, int modo, float largura, float altura, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN8CFEStars6RenderEv) extern void uvria_CFEStars_Render(void *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void *uvria_CFEComponent_destroi(void *este);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_Z21FETU_GetTeamLogoThumbP6TImageii) extern void uvria_FETU_GetTeamLogoThumb(void *imagem, int32_t equipe, int32_t modo);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(void *imagem, int32_t time, bool a, int32_t b, int32_t c, int32_t d);
UVRIA_JOGO(_Z36XGSFont_GetUnicodeTextDimensionsWrap13EFontWrapTypefPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrap(int32_t modo, float largura, const uvria_letra *texto);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z17FEBU_CoachStatBoxfffi) extern void uvria_FEBU_CoachStatBox(float x, float y, float lado, int32_t nivel);
UVRIA_JOGO(_ZN12CFETableCell17RenderCoachResultEiif) extern void uvria_CFETableCell_RenderCoachResult(void *este, int32_t linha, int32_t coluna, float alpha);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(void *este);

/* A original usa o texto como formato. Só com '%' no texto isso muda alguma coisa, e aí ele vai como argumento */
static uvria_CXGSVector32x2 mede_quebrado(float largura, const uvria_letra *texto)
{
    for (const uvria_letra *p = texto; *p; ++p)
        if (*p == '%') return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura, u"%s", texto);
    return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura, texto);
}

/* _ZN12CFETableCell24RenderTransferSearchInfoEif @002162c0 : uma coluna do resultado da busca. guarda: nas outras colunas (o trecho morto) a original imprime texto sem valor
*/
void uvria_CFETableCell_RenderTransferSearchInfo(uvria_CelulaBusca_15 *este, int32_t coluna, float alfa)
{
    const uvria_LinhaBusca_15 *j = este->dados;
    if (!j) return;
    uvria_letra texto[256] = { 0 };
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(este);
    uvria_XGSColour_AddPercentileAlpha(0xffffffff, alfa);
    float desvio = este->desvio_texto_x;
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    switch (coluna) {
    case 0:
        uvria_xsnprintf(texto, 256, u"%s", j->nome);
        desvio += 5.0f;
        break;
    case 1:
        uvria_xstrlcpy(texto, j->time != -1 ? uvria_CDataBase_GetTeamName(j->time, 2, true, -1) : uvria_FTSstring(0x66e), 256);
        break;
    case 2: {
        uvria_XGSFont_SetColour(0xff242424, 0);
        uvria_XGSFont_SetAlign(2);
        float lado = (float)(int32_t)(r.altura * 0.8f);
        uvria_FEBU_RatingBox(r.x + (r.largura - lado) * 0.5f, r.y + (r.altura - lado) * 0.5f, lado, lado, 0xffffffff);
        uvria_xsnprintf(texto, 256, u"%i", j->nota);
        desvio = r.largura * 0.5f;
        break;
    }
    case 3: {
        uint32_t cor = uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)uvria_PU_GetGeneralPosFromPos(j->posicao));
        cor = uvria_XGSColour_AddPercentileAlpha(uvria_XMixCol(cor, 0xff000000, 0.2f), 1.0f);
        uvria_FEBU_RoundedBox_coordenadas(r.x + 2.0f, r.y + 2.0f, r.largura - 4.0f, r.altura - 4.0f, cor, true, 0.0f, 0xf, 1.0f, false, 0xff000000);
        uvria_FESU_SetFont(0);
        uvria_XGSFont_SetAlign(2);
        uvria_xsprintf_c(texto, "%s", uvria_FESU_GetPlayerPosString(j->posicao));
        desvio = r.largura * 0.5f;
        break;
    }
    case 4:
        uvria_XGSFont_SetAlign(2);
        uvria_xsprintf_c(texto, "%s", j->time != -1 ? uvria_FESU_GetMoneyString(j->preco, -1, 1, -1, true) : uvria_FTSstring(0x747));
        desvio = r.largura * 0.5f;
        break;
    default: break;
    }
    uvria_CXGSVector32x2 t = uvria_XGSFont_GetUnicodeTextDimensions(texto);
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(r.largura - 4.0f), -1.0f);
    uvria_XGSFont_PrintfUnicode(r.x + desvio, r.y + r.altura * 0.5f - t.y * 0.5f, u"%s", texto);
}

/* o jogador é do time? Se não for, o gol foi contra */
static bool joga_no_time(const uvria_TTeamPlayerLink_15 *elenco, int32_t jogador)
{
    for (int32_t i = 0; i < elenco->total; ++i)
        if (elenco->ids[i] == jogador) return true;
    return false;
}

static bool ja_apareceu(const uvria_Gol_15 *gols, int32_t i)
{
    for (int32_t k = 0; k < i; ++k)
        if (gols[k].jogador == gols[i].jogador) return true;
    return false;
}

/* _ZN12CFETableCell23RenderLatestResultsInfoEiif @00215b04 : quem fez os gols, um autor por linha com todos os minutos dele. O último parâmetro não é usado.
 * A original guarda no máximo 30 gols, mas no segundo laço conta pelo total. guarda: para em 30.
 * O trecho morto marca repetidos num vetor local que ninguém lê e que nasce todo preenchido.
*/
void uvria_CFETableCell_RenderLatestResultsInfo(uvria_CelulaResultado_15 *este, int32_t coluna, int32_t linha, float alfa)
{
    (void)alfa;
    const uvria_UltimoResultado_15 *dados = este->dados;
    if (uvria_CFEComponent_s_eTransitionDir != 0) return;
    float x = uvria_CFEComponent_GetDrawX(este), y = uvria_CFEComponent_GetDrawY(este);
    float w = uvria_CFEComponent_GetDrawW(este), h = uvria_CFEComponent_GetDrawH(este);
    if (coluna != 0 && coluna != 8) return;
    int32_t lado = coluna == 0 ? linha - 1 : linha;
    uvria_Gol_15 gols[30];
    memcpy(gols, *dados->autores[lado], sizeof gols);
    int32_t total = dados->gols[lado] < 30 ? dados->gols[lado] : 30;
    for (int32_t i = 1; i < total; ++i) {       /* em ordem de minuto */
        uvria_Gol_15 g = gols[i];
        int32_t k = i;
        for (; k > 0 && gols[k - 1].minuto > g.minuto; --k) gols[k] = gols[k - 1];
        gols[k] = g;
    }
    uvria_letra texto[256] = { 0 }, nome[512];
    float desceu = 0.0f;
    for (int32_t i = 0; i < total; ++i) {
        uvria_FESU_SetFont(0);
        if (ja_apareceu(gols, i)) continue;
        uvria_XGSFont_SetAlign(coluna == 0 ? 1 : 0);
        if (gols[i].jogador == 0xffff) uvria_xsnprintf(texto, 256, u"%s %i", uvria_FTSstring(0x717), gols[i].minuto);
        else {
            uvria_TPlayerInfo info;
            if (uvria_CDataBase_GetPlayerInfoSimple(&info, gols[i].jogador, true)) {
                uvria_FESU_GetPlayerName(nome, &info, 256.0f);
                if (gols[i].contra) uvria_xsnprintf(texto, 256, u"%s %i (%s)", nome, gols[i].minuto, uvria_FTSstring(0x364));
                else uvria_xsnprintf(texto, 256, u"%s %i", nome, gols[i].minuto);
            }
        }
        for (int32_t k = i + 1; k < total; ++k) {
            if (gols[k].jogador != gols[i].jogador) continue;
            if (joga_no_time(uvria_CDataBase_GetTeamLink(dados->times[lado], NULL, 0), gols[i].jogador)) uvria_xsnprintf(nome, 512, u", %i", gols[k].minuto);
            else uvria_xsnprintf(nome, 512, u", %i (%s)", gols[k].minuto, uvria_FTSstring(0x364));
            uvria_xstrlcat(texto, nome, 256);
        }
        uvria_CXGSVector32x2 t = mede_quebrado(w - 2.0f, texto);
        uvria_XGSFont_PrintWrapfUnicode(coluna == 0 ? x + w : x, y + 1.0f + desceu, 2, w - 2.0f, h - desceu, u"%s", texto);
        desceu += t.y;
    }
}

/* A linha de título em que só uma coluna tem texto usa a largura inteira da tabela */
static int32_t indice_celula(const uvria_CFETable_15 *t, int32_t coluna, int32_t linha)
{
    int32_t i = (coluna == -1 ? t->colunas : coluna) + (linha == -1 ? t->linhas : linha) * (t->colunas + 1);
    return i < 0 || i >= t->total ? 0 : i;
}

static bool titulo_unico(const uvria_CFETable_15 *t)
{
    int32_t com_texto = 0;
    for (int32_t c = -1; c < t->colunas; ++c) com_texto += t->celulas[indice_celula(t, c, -1)]->rotulo != NULL;
    return com_texto == 1;
}

typedef struct { float x, y, largura; int32_t alinhamento; } uvria_LugarTexto_15;

static uvria_LugarTexto_15 lugar_do_texto(uvria_CFETableCell_15 *este, bool titulo)
{
    uvria_CFETable_15 *t = este->tabela;
    uvria_LugarTexto_15 l;
    l.alinhamento = este->alinhamento;
    l.x = uvria_CFEComponent_GetDrawX(este);
    if (l.alinhamento == 2) l.x += uvria_CFEComponent_GetDrawW(este) * 0.5f;
    else if (l.alinhamento != 0) l.x = l.x + uvria_CFEComponent_GetDrawW(este) - 2.0f;
    else l.x += 0.0f;
    l.largura = uvria_CFEComponent_GetDrawW(este);
    if (titulo && t->colunas >= 0 && titulo_unico(t)) {
        l.x = uvria_CFEComponent_GetDrawX(t);
        l.x += uvria_CFEComponent_GetDrawW(t) * 0.5f;
        float soma = 0.0f;
        for (int32_t c = -1; c < t->colunas; ++c) soma += uvria_CFEComponent_GetDrawW(t->celulas[indice_celula(t, c, 0)]);
        l.largura = soma - 8.0f;
        l.alinhamento = 2;
        uvria_FESU_SetFont(2);
        if (uvria_XGSFont_GetUnicodeTextDimensions(este->rotulo).x > l.largura) uvria_FESU_SetFont(1);
    } else {
        l.x += este->desvio_texto_x;
        l.largura -= este->desvio_texto_x;
    }
    return l;
}

static void desenha_estrelas(int32_t time, float x, float y, int32_t estilo)
{
    uvria_CFEStars estrelas;
    uvria_CFEStars_cria(&estrelas, time, x, y, estilo, -1.0f);
    uvria_CFEStars_Render(&estrelas);
    uvria_CFEComponent_destroi(&estrelas);
}

/* texto simples, com um quadrado atrás quando é nota */
static void prepara_texto(uvria_CFETableCell_15 *este, const uvria_TRect *r, uvria_LugarTexto_15 *l, int32_t coluna)
{
    if (este->opcoes & FUNDO_ESCURO) {
        uvria_XGSFont_SetAlign(0);
        uvria_CXGSVector32x2 t = uvria_XGSFont_GetUnicodeTextDimensions(este->rotulo);
        float lado = (float)(int32_t)(t.y + 6.0f);
        uvria_FEBU_RatingBox(r->x + (r->largura - lado) * 0.5f, l->y + (r->altura - lado) * 0.5f, lado, lado, 0xff303030);
        l->x -= t.x * 0.5f;
    }
    if (coluna <= 0 && l->alinhamento == 0 && l->x == uvria_CFEComponent_GetDrawX(este->tabela)) {
        l->x += 5.0f;           /* não encosta na borda da tabela */
        l->largura -= 5.0f;
    }
    if (l->alinhamento == 1) {
        int32_t x = (int32_t)uvria_CFEComponent_GetDrawX(este->tabela), w = (int32_t)uvria_CFEComponent_GetDrawW(este->tabela);
        if (r->x + r->largura >= (float)(w + x)) {
            l->x -= 5.0f;
            l->largura -= 5.0f;
        }
    } else if (l->alinhamento == 2 && l->largura == r->largura) l->largura = r->largura * 0.9f;
}

static void desenha_escudo(uvria_CFETableCell_15 *este, const uvria_TRect *r, uvria_LugarTexto_15 *l, uint32_t cor)
{
    uvria_XGSColour_AddPercentileAlpha(este->cor_imagem, uvria_CFEComponent_s_fAlpha_General);
    if (!uvria_CDataBase_IsTeamIDValid(este->time)) return;
    uvria_Imagem_2d imagem;
    uvria_FETU_GetTeamLogoThumb(&imagem, este->time, 3);
    float w = este->imagem_largura != -1.0f ? este->imagem_largura : (float)imagem.meia_largura;
    float h = este->imagem_altura != -1.0f ? este->imagem_altura : (float)imagem.meia_altura;
    if (este->imagem_largura == -1.0f && este->imagem_altura == -1.0f) {
        float escala = r->altura > r->largura ? (r->largura - 4.0f) / w : (r->altura - 4.0f) / h;
        w *= escala;
        h *= escala;
    }
    float x = l->alinhamento == 2 ? l->x + w * -0.5f : l->alinhamento == 1 ? l->x - w : l->x;
    if (este->opcoes & IMAGEM_A_ESQUERDA) {
        x = l->x + 2.0f;
        l->x += l->largura - w;
        l->largura -= w + 3.0f;
    }
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, x, l->y + (r->altura - h) * 0.5f, w, h, cor);
}

static void desenha_imagem(uvria_CFETableCell_15 *este, const uvria_TRect *r, uvria_LugarTexto_15 *l, uint32_t cor)
{
    uvria_XGSColour_AddPercentileAlpha(este->cor_imagem, uvria_CFEComponent_s_fAlpha_General);
    uvria_Imagem_2d imagem;
    uvria_FETU_GetImage(&imagem, este->imagem, false, -1, false, false);
    float w = este->imagem_largura != -1.0f ? este->imagem_largura : (float)imagem.meia_largura;
    float h = este->imagem_altura != -1.0f ? este->imagem_altura : (float)imagem.meia_altura;
    if (este->imagem_largura == -1.0f && este->imagem_altura == -1.0f) {
        float escala = (r->altura - 4.0f) / h;
        w *= escala;
        h *= escala;
    } else {                    /* só diminui o que não couber */
        if (h > r->altura) { float escala = (r->altura - 1.0f) / h; w *= escala; h *= escala; }
        if (w > r->largura) { float escala = (r->largura - 1.0f) / w; w *= escala; h *= escala; }
    }
    float x = l->x + w * -0.5f;
    if (este->opcoes & IMAGEM_A_ESQUERDA) {
        x = l->x + 2.0f;
        l->x += w + 3.0f;
        l->largura -= w + 3.0f;
    }
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, x, l->y + (r->altura - h) * 0.5f, w, h, este->opcoes & FUNDO_ESCURO ? 0xff000000 : cor);
}

/* escudo e estrelas do time; o nome fica embaixo */
static void desenha_time(uvria_CFETableCell_15 *este, const uvria_TRect *r, uvria_LugarTexto_15 *l, uint32_t cor)
{
    if (este->opcoes & SO_ESTRELAS) {
        uvria_CFEStars estrelas;
        uvria_CFEStars_cria(&estrelas, este->time, r->x, r->altura + l->y - 12.0f, 1, -1.0f);
        uvria_CFEStars_Render(&estrelas);
        uvria_xsprintf_c(este->rotulo, "");
        uvria_CFEComponent_destroi(&estrelas);
        return;
    }
    if (uvria_CDataBase_IsTeamIDValid(este->time)) {
        uvria_Imagem_2d escudo;
        float lado = r->altura - 14.0f;
        if (uvria_GFXUTIL_fHardwareScale >= 2.0f) uvria_FETU_GetTeamLogo(&escudo, este->time, false, -1, -2, 3);
        else uvria_FETU_GetTeamLogoThumb(&escudo, este->time, 3);
        uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, r->x + 8.0f, (r->altura - lado) * 0.5f + l->y, lado, lado, cor);
        l->largura -= lado + 12.0f;
        if (!(este->opcoes & SEM_ESTRELAS))
            desenha_estrelas(este->time, lado + este->peca.desenho.x + 10.0f, r->altura + este->peca.desenho.y - 16.0f + (float)este->peca.desvio_y, 0);
        l->x += lado + 10.0f;
        l->y += 18.0f;
    }
    este->escala_fonte = 1.0f;
}

static void escreve_rotulo(uvria_CFETableCell_15 *este, const uvria_TRect *r, uvria_LugarTexto_15 *l, float topo, bool selecionada, bool marcada, int32_t seta, float alfa, bool titulo)
{
    uvria_XGSColour_AddPercentileAlpha(0xffffffff, alfa);
    bool quebra = (este->opcoes & QUEBRA_LINHA) != 0;
    uvria_CXGSVector32x2 t = quebra || este->conteudo == IMAGEM ? uvria_XGSFont_GetUnicodeTextDimensionsWrap(2, l->largura, este->rotulo) : uvria_XGSFont_GetUnicodeTextDimensions(este->rotulo);
    float y = l->y;
    if (y == topo) y = este->desvio_texto_y + (topo + uvria_CFEComponent_GetDrawH(este) * 0.5f - t.y * 0.5f);
    uint32_t cor = titulo || selecionada ? 0xffffffff : este->tem_cor ? este->cor_texto : 0xffff0000;
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor, alfa), 0);
    float escala = este->escala_fonte;
    if (t.x >= l->largura - 4.0f && este->conteudo != IMAGEM && este->conteudo != TIME && !quebra)
        escala = uvria_FESU_SetFontScaleForWidth(este->rotulo, (int32_t)l->largura - 6, -1.0f);
    uvria_FESU_SetFontScale(escala, 1.0f);
    t = uvria_XGSFont_GetUnicodeTextDimensions(este->rotulo);
    if (este->conteudo == TIME) {
        t = mede_quebrado(l->largura, este->rotulo);
        y += t.y * -0.5f;
    }
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_BeginBatch();
    uvria_XGSFont_PrintWrapfUnicode(l->x, y, 2, l->largura, r->altura, u"%s", este->rotulo);
    if (seta == 0 || !marcada) return;
    float x = l->alinhamento == 1 ? l->x - t.x : l->alinhamento == 2 ? l->x + t.x * -0.5f : l->x;
    uvria_FTS2D_DrawRectCol(x, t.y + y - 1.5f, t.x, 1.5f, seta == 1 ? 0xff000000 : 0xffffffff);
}

static void desenha_cadeado(uvria_CFETableCell_15 *este)
{
    uvria_Imagem_2d imagem;
    uvria_FETU_GetImage(&imagem, "fe_lock.png", false, -1, false, false);
    float lado = uvria_CFEComponent_GetDrawH(este) * 0.5f, x = uvria_CFEComponent_GetDrawX(este), dx = 13.0f;
    if (este->conteudo != TIME) dx = (lado + uvria_CFEComponent_GetDrawW(este)) * 0.5f;
    float y = uvria_CFEComponent_GetDrawY(este);
    y += uvria_CFEComponent_GetDrawH(este) * 0.5f;
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, x + dx, y - lado * 0.5f, lado, lado, uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General));
}

static void desenha_dados(uvria_CFETableCell_15 *este, float alfa, int32_t coluna, int32_t linha)
{
    if (!este->dados) return;
    if (este->tem_dados & TEM_BUSCA) {
        if (coluna >= 0) uvria_CFETableCell_RenderTransferSearchInfo((uvria_CelulaBusca_15 *)este, coluna, alfa);
    } else if (este->tem_dados & TEM_EMAIL) uvria_CFETableCell_RenderEmailInfo(este, coluna, alfa);
    else if (este->tem_dados & TEM_RESULTADO) uvria_CFETableCell_RenderLatestResultsInfo((uvria_CelulaResultado_15 *)este, coluna, linha, alfa);
    else if (este->tem_dados & TEM_TREINADOR) {
        uvria_TRect r = uvria_CFEComponent_GetDrawRect(este);
        if (coluna < 2 || coluna > 7) return;
        int32_t cabe = (int32_t)r.largura - 4;
        float lado = cabe < 20 ? (float)cabe : 20.0f;
        uvria_FEBU_CoachStatBox(r.x + (r.largura - lado) * 0.5f, r.y + (r.altura - lado) * 0.5f, lado, ((const uvria_LinhaTreinador_15 *)este->dados)->niveis[coluna - 2]);
    } else if (este->tem_dados & TEM_TREINO) uvria_CFETableCell_RenderCoachResult(este, 0, coluna, alfa);
}

/* _ZN12CFETableCell6RenderEbbifbii @002166b8 : três chamadas recebem da original um registrador que ninguém preencheu e que elas não usam.
 * Trecho morto: índice negativo na linha 0, que só existiria com menos de zero colunas, e aí nem se chega a esse laço
*/
void uvria_CFETableCell_Render_detalhe(uvria_CFETableCell_15 *este, bool selecionada, bool marcada, int32_t seta, float alfa, bool titulo, int32_t coluna, int32_t linha)
{
    if (!uvria_CFEComponent_IsOnScreen(este) && !titulo) return;
    uvria_TRect r;
    r.x = uvria_CFEComponent_GetDrawX(este);
    r.y = uvria_CFEComponent_GetDrawY(este);
    r.largura = uvria_CFEComponent_GetDrawW(este);
    r.altura = uvria_CFEComponent_GetDrawH(este);
    if (selecionada) uvria_FTS2D_DrawRectCol(r.x, r.y, r.largura, r.altura, 0xff2171bb);
    desenha_dados(este, alfa, coluna, linha);
    if (este->conteudo == 0) return;
    float topo = titulo && este->peca.rolagem ? r.y - este->peca.rolagem->desvio_y : r.y;       /* o título não rola */
    uvria_FESU_SetFont(este->fonte);
    uvria_FESU_SetFontScale(este->escala_fonte, este->escala_fonte);
    uvria_XGSFont_SetAlign(este->alinhamento);
    uvria_LugarTexto_15 l = lugar_do_texto(este, titulo);
    l.y = topo;
    uvria_XGSFont_SetAlign(l.alinhamento);
    uint32_t cor = uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General * alfa);
    if (este->largura_texto != -1.0f) l.largura = este->largura_texto;
    switch (este->conteudo) {
    case TEXTO: prepara_texto(este, &r, &l, coluna); break;
    case ESCUDO: desenha_escudo(este, &r, &l, cor); break;
    case IMAGEM: desenha_imagem(este, &r, &l, cor); break;
    case TIME: desenha_time(este, &r, &l, cor); break;
    default: break;
    }
    if (este->rotulo) escreve_rotulo(este, &r, &l, topo, selecionada, marcada, seta, alfa, titulo);
    if (este->opcoes & CADEADO) desenha_cadeado(este);
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_BeginBatch();
}
