/* Créditos do jogo: quebra os 97 textos em linhas que cabem na tela e desenha as que estão passando. */
#include "uvria_CFEPanelScreen.h"

enum { TEXTOS = 97, LINHAS = 1024, BANCO_DOS_CREDITOS = 1, ALTURA_DA_LINHA = 15 };
typedef struct { const uvria_letra *textos[LINHAS]; } uvria_Linhas_dos_creditos_15;
typedef struct { uint16_t letras[LINHAS]; } uvria_Medidas_dos_creditos_15;
typedef struct {
    uvria_CFEPanelScreen tela;
    float toque_inicial_y;
    uvria_Linhas_dos_creditos_15 *linhas;       /* 0xf0: cada uma aponta para o meio do próprio texto */
    uvria_Medidas_dos_creditos_15 *medidas;     /* e tem este tanto de letras */
    int32_t altura;
    int32_t total;                              /* 0xfc */
    float posicao, y, velocidade, centro;
} uvria_CFESCredits_15;
UVRIA_LAYOUT32(uvria_CFESCredits_15, linhas, 0xf0);
UVRIA_LAYOUT32(uvria_CFESCredits_15, centro, 0x10c);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_dos_creditos_15;

UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_dos_creditos_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(sEmptyString) extern const uvria_letra *uvria_sEmptyString;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_Z13UnicodeToUTF8PcPKwj) extern bool uvria_UnicodeToUTF8(char *destino, const uvria_letra *origem, uint32_t capacidade);
UVRIA_JOGO(_ZN16CXGSLangDatabase14GetUnicodeTextEi) extern const uvria_letra * uvria_CXGSLangDatabase_GetUnicodeText(void *este, int indice);
UVRIA_JOGO(_ZN13CTextDatabase15GetLangDatabaseE13ETextDatabase) extern void *uvria_CTextDatabase_GetLangDatabase(int32_t qual);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z27XGSFont_GetUnicodeTextWidthPKwz) extern float uvria_XGSFont_GetUnicodeTextWidth(const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(void *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern void *uvria_CFEPanelScreen_GetPanel(void *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(void *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto, ...);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float v, float a, float b, float c, float d);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z13FEBU_PanelBoxffffjbjb) extern void uvria_FEBU_PanelBox_coordenadas(float x, float y, float w, float h, uint32_t cor, bool gradiente, uint32_t borda, bool extra);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(void *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);

static const uvria_letra *texto_dos_creditos(int32_t i)
{
    char simples[256];
    uvria_UnicodeToUTF8(simples, uvria_CXGSLangDatabase_GetUnicodeText(uvria_CTextDatabase_GetLangDatabase(BANCO_DOS_CREDITOS), i), 128);
    if (!strcmp(simples, "[MISSING]")) return uvria_sEmptyString;
    return uvria_CXGSLangDatabase_GetUnicodeText(uvria_CTextDatabase_GetLangDatabase(BANCO_DOS_CREDITOS), i);
}

static void guarda_linha(uvria_CFESCredits_15 *este, const uvria_letra *texto, int32_t letras)
{
    este->linhas->textos[este->total] = texto;
    este->medidas->letras[este->total] = (uint16_t)letras;
    ++este->total;
}

/* até onde o texto cabe, somando a largura de letra em letra */
static const uvria_letra *onde_corta(const uvria_letra *texto, float cabe)
{
    const uint32_t limite = (uint32_t)(int32_t)cabe;
    const int32_t total = (uint16_t)uvria_xstrlen(texto);
    uint16_t largura = 0;
    for (int32_t i = 0; i < total; ++i) {
        const uvria_letra letra[2] = { texto[i], 0 };
        largura = (uint16_t)(largura + (int32_t)uvria_XGSFont_GetUnicodeTextWidth(letra));
        if (largura >= limite) return &texto[i];
    }
    return &texto[total];
}

/* volta ao espaço antes do corte, para não partir a palavra */
static const uvria_letra *fim_da_palavra(const uvria_letra *texto, const uvria_letra *corte)
{
    for (const uvria_letra *p = corte; p >= texto; --p) if (*p == u' ') return p;
    /* palavra maior que a linha: a original seguiria para trás do começo do texto; aqui ela é partida */
    return corte > texto ? corte : texto + 1;
}

static void quebra_texto(uvria_CFESCredits_15 *este, const uvria_letra *texto, float cabe)
{
    const uvria_letra *fim = &texto[uvria_xstrlen(texto)];
    do {
        const uvria_letra *corte = onde_corta(texto, cabe);
        if (corte != fim) corte = fim_da_palavra(texto, corte);
        guarda_linha(este, texto, (int32_t)(corte - texto));
        while (corte < fim && *corte == u' ') ++corte;
        texto = corte;
    } while (texto < fim);
}

/* _ZN11CFESCredits4InitEPvS0_ @002287ac : no teste a largura 65546 é a de um texto inteiro que não cabe e, na soma de 16 bits, a de uma letra de 10
*/
void uvria_CFESCredits_Init(uvria_CFESCredits_15 *este, void *a, void *b)
{
    (void)a;
    (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    const float x = uvria_CFEComponent_GetDrawX(&painel->peca);
    este->centro = x + uvria_CFEComponent_GetDrawW(&painel->peca) * 0.5f;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x5d, -1);
    este->velocidade = 1.0f;
    este->total = 0;
    este->posicao = -5.0f;
    este->linhas = uvria_novo_vetor(sizeof *este->linhas, 0, 0);
    este->medidas = uvria_novo_vetor(sizeof *este->medidas, 0, 0);
    uvria_FESU_SetFont(1);
    const uvria_letra *primeiro = uvria_CXGSLangDatabase_GetUnicodeText(uvria_CTextDatabase_GetLangDatabase(BANCO_DOS_CREDITOS), 0);
    este->altura = (int32_t)(uvria_XGSFont_GetUnicodeTextDimensionsf(primeiro).y * (float)TEXTOS) + 220;
    for (int32_t i = 0; i < TEXTOS; ++i) {
        const uvria_letra *texto = texto_dos_creditos(i);
        const float cabe = uvria_CContext_s_fViewportWidth - 40.0f - 20.0f;
        if (uvria_XGSFont_GetUnicodeTextWidth(texto) > cabe) quebra_texto(este, texto, cabe);
        else guarda_linha(este, texto, uvria_xstrlen(texto));
    }
}

/* some perto da borda de cima e da de baixo, e junto com a tela */
static float alfa_da_linha(float y)
{
    float alfa = 1.0f;
    if (y < 67.0f) alfa = uvria_XMATH_InterpolateClampFloat(y, 67.0f, 22.0f, 1.0f, 0.0f);
    const float embaixo = uvria_CContext_s_fViewportHeight - 22.0f - 15.0f;
    if (y >= embaixo - 30.0f) alfa = uvria_XMATH_InterpolateClampFloat(y, embaixo - 30.0f, embaixo, 1.0f, 0.0f);
    if (uvria_CFEComponent_s_fTransitionTime != 0.0f) alfa *= uvria_XMATH_InterpolateClampFloat(1.0f - uvria_CFEComponent_s_fTransitionTime, 0.7f, 1.0f, 0.0f, 1.0f);
    return alfa;
}

/* "--" é título, "-" é subtítulo; os dois levam uma faixa atrás */
static void desenha_linha(const uvria_CFESCredits_15 *este, int32_t i, float alfa)
{
    const uvria_letra *texto = este->linhas->textos[i];
    const uint32_t letras = este->medidas->letras[i];
    if (letras == 0) return;
    const bool subtitulo = texto[0] == u'-', titulo = subtitulo && texto[1] == u'-';
    uvria_letra linha[256];
    uvria_FESU_SetFont(titulo ? 3 : 2);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(titulo ? 0xff242424 : subtitulo ? 0xffe6293b : 0xffffffff, alfa), 0);
    const uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensions(texto);
    if (subtitulo) uvria_FEBU_PanelBox_coordenadas(este->centro + tamanho.x * -0.5f - 10.0f, este->y - 1.0f, tamanho.x + 20.0f, tamanho.y + 2.0f,
        uvria_XGSColour_AddPercentileAlpha(titulo ? 0xffffffff : 0xff404040, alfa), 0, 15, 1);
    uvria_xstrlcpy(linha, texto, letras < 256 ? letras + 1 : 256);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintfUnicode(este->centro, este->y, u"%s", linha);
}

/* _ZN11CFESCredits6RenderEv @00228f00
*/
void uvria_CFESCredits_Render(uvria_CFESCredits_15 *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, 1, 0, 0, 0);
    este->y = este->posicao;
    if ((double)uvria_CFEComponent_s_fTransitionTime > 0.3) return;
    float y = este->posicao;
    for (int32_t i = 0; i <= este->total && y < este->posicao + (float)(este->total * ALTURA_DA_LINHA); ++i) {
        const float altura = uvria_CContext_s_fViewportHeight - 22.0f - 22.0f;
        este->y = y + (altura + 15.0f);
        if (este->y >= 22.0f && este->y <= altura + 22.0f && i < este->total) desenha_linha(este, i, alfa_da_linha(este->y));
        y += 15.0f;
        este->y = y;
    }
}
