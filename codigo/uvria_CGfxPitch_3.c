/* Gramado: pegadas dos jogadores, desgaste e desenho do corte da grama, pintados numa textura de 512 x 1024 pontos. */
#include "uvria_CXGSTexture.h"
#include "uvria_pontos.h"
#define UVRIA_MAX_PEGADAS 33
#define UVRIA_PE_NO_CHAO 0x800
#define UVRIA_SEM_CENTRO -999999.0f
#define UVRIA_GRAMADO_X 3735552.0f  /* 57 m em ponto fixo 16.16 */
#define UVRIA_GRAMADO_Y 4915200.0f  /* 75 m */

typedef struct { uint8_t desconhecido_000[4]; uvria_TPoint3D posicao; uint8_t desconhecido_010[0x2e - 0x10], fora; uint8_t desconhecido_02f[0x174 - 0x2f + UVRIA_PONTEIROS(1)]; } uvria_JogadorPitch_3;
UVRIA_TAMANHO32(uvria_JogadorPitch_3, 0x174);
typedef struct { int32_t quadro, jogadores; uint8_t desconhecido_0008[0x4a30 - 0x8 + UVRIA_PONTEIROS(41)]; uvria_JogadorPitch_3 lista[UVRIA_MAX_PEGADAS]; } uvria_JogoPitch_3;
typedef struct { float tempo, tempo_1; } uvria_RelogiosPitch_3;
typedef struct { int32_t formato, filtro; uintptr_t opcoes; int32_t descartar; uint8_t ativada, reservar, opcao8, opcao4, marcas, opcao2; int32_t minimo, maximo; } uvria_OpcoesTexPitch_3;
UVRIA_TAMANHO32(uvria_OpcoesTexPitch_3, 0x20);
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTexPitch_3 padrao; } uvria_OpcoesGlobaisPitch_3;
typedef struct { uint8_t desconhecido_00[8]; uvria_CXGSTexture *textura; uint8_t desconhecido_0c[0x98 - 0xc]; } uvria_EntradaPitch_3;
UVRIA_TAMANHO32(uvria_EntradaPitch_3, 0x98);
typedef struct { uvria_EntradaPitch_3 *entradas; int32_t desconhecido_4, limite; } uvria_GestorPitch_3;

UVRIA_JOGO(tGame) extern uvria_JogoPitch_3 uvria_tGame;
UVRIA_JOGO(dado_00704be0) extern uvria_RelogiosPitch_3 uvria_pitch_relogios;
UVRIA_JOGO(g_bUpdatePitch) extern bool uvria_g_bUpdatePitch;
UVRIA_JOGO(g_vFootPos) extern uvria_TPoint3D uvria_g_vFootPos[UVRIA_MAX_PEGADAS];
UVRIA_JOGO(g_iFootBoneList) extern int32_t uvria_g_iFootBoneList[2];
UVRIA_JOGO(g_iPlayerFootDown) extern int32_t uvria_g_iPlayerFootDown[UVRIA_MAX_PEGADAS][2];
UVRIA_JOGO(GFXPITCH_pPatternRTT) extern void *uvria_GFXPITCH_pPatternRTT;
UVRIA_JOGO(GFXPITCH_pPatternTex) extern uvria_CXGSTexture *uvria_GFXPITCH_pPatternTex;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorPitch_3 *uvria_XGS_pTex;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisPitch_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_CXGSTexture *tex, uint16_t unidade);
UVRIA_JOGO(_ZN10CGfxPlayer15GetBonePositionEP8TPoint3DP7CPlayeri) extern void uvria_CGfxPlayer_GetBonePosition(uvria_TPoint3D *saida, uvria_JogadorPitch_3 *, int osso);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *, bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_EndRenderToTexture(void *, bool, bool, bool);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z25FTS2D_SetBlendSubtractivev) extern void uvria_FTS2D_SetBlendSubtractive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_Z12XSYS_RandomFf) extern float uvria_XSYS_RandomF(float limite);
UVRIA_JOGO(_Z12XMATH_BitSumj) extern int32_t uvria_XMATH_BitSum(uint32_t bits);
UVRIA_JOGO(_Z14XGS2D_DrawRectffffjfff) extern void uvria_XGS2D_DrawRect(float x, float y, float largura, float altura, uint32_t cor, float angulo, float centro_x, float centro_y);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float largura, float altura, uint32_t cor);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP11CXGSTextureffffj) extern void uvria_FTS2D_DrawTexScaleCol(uvria_CXGSTexture *, float x, float y, float largura, float altura, uint32_t cor);
UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP11CXGSTextureffffjfff) extern void uvria_FTS2D_DrawTexScaleColRot(uvria_CXGSTexture *, float x, float y, float largura, float altura, uint32_t cor, float angulo, float px, float py);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(void *, const char *caminho, const uvria_OpcoesTexPitch_3 *opcoes);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEP11CXGSTextureb) extern bool uvria_CXGSTextureManager_ReleaseTexture(void *, uvria_CXGSTexture *textura, bool imediato);
UVRIA_JOGO(_ZN11CXGSTexture8AddFlagsEi) extern void uvria_CXGSTexture_AddFlags(uvria_CXGSTexture *, int novas);

static float largura_na_textura(float x) { return x * 512.0f / UVRIA_GRAMADO_X; }
static float altura_na_textura(float y) { return y * 1024.0f / UVRIA_GRAMADO_Y; }
static float x_na_textura(float x) { return largura_na_textura(x + 1867776.0f); }
static float y_na_textura(float y) { return altura_na_textura(y + 2457600.0f); }

static uvria_CXGSTexture *carrega_textura(const char *caminho, const uvria_OpcoesTexPitch_3 *opcoes)
{
    int32_t qual = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, caminho, opcoes);
    return qual >= 0 && qual < uvria_XGS_pTex->limite ? uvria_XGS_pTex->entradas[qual].textura : NULL;
}

static void pinta_pegada(const uvria_TPoint3D *pe, uint32_t cor)
{
    float x = (float)(int32_t)x_na_textura((float)-pe->x), y = (float)(int32_t)y_na_textura((float)-pe->y);
    uvria_XGS2D_DrawRect(x, y, 1.0f, 1.0f, cor, 0.0f, UVRIA_SEM_CENTRO, UVRIA_SEM_CENTRO);
}

/* 0: pé no ar, 1: acabou de pisar, 2: continua no chão. Devolve se já há pegada pintada neste quadro. */
static bool anda_pe(int32_t jogador, int32_t lado, bool pintando, int32_t subtrai)
{
    uvria_TPoint3D pe = uvria_tGame.lista[jogador].posicao;
    uvria_CGfxPlayer_GetBonePosition(&pe, &uvria_tGame.lista[jogador], uvria_g_iFootBoneList[lado]);
    int32_t *estado = &uvria_g_iPlayerFootDown[jogador][lado];
    if (pe.z >= UVRIA_PE_NO_CHAO) { *estado = 0; return pintando; }
    if (*estado) { *estado = 2; return pintando; }
    if (!pintando) {
        uvria_CXGSRenderToTexture_BeginRenderToTexture(uvria_GFXPITCH_pPatternRTT, false);
        uvria_XGS2D_BeginScene();
        uvria_XGS2D_BeginBatch();
        if (subtrai) uvria_FTS2D_SetBlendSubtractive();
        else uvria_FTS2D_SetBlendAdditive();
    }
    pinta_pegada(&pe, 0xff000000u | (uint32_t)uvria_XSYS_RandomNoSync(0x40));
    *estado = 1;
    uvria_g_vFootPos[jogador] = pe;
    return true;
}

static bool perto_do_campo(const uvria_JogadorPitch_3 *jogador)
{
    int32_t x = jogador->posicao.x, y = jogador->posicao.y;
    if (x < 0) x = -x;
    if (y < 0) y = -y;
    return x <= 0x130000 && y <= 0x1c0000;
}

/* _ZN9CGfxPitch6UpdateEf @00174fc4
 * : defeito da original: os dois pés do jogador guardam a pegada na mesma posição, então a segunda passada pinta duas vezes o pé direito.
*/
void uvria_CGfxPitch_Update(float tempo)
{
    (void)tempo;
    int32_t quadro = uvria_tGame.quadro;
    float relogio = uvria_pitch_relogios.tempo + 0.0002f;
    uvria_pitch_relogios.tempo_1 += 0.00025f;
    while (relogio >= 2.0f) relogio += -2.0f;
    uvria_pitch_relogios.tempo = relogio;
    if (!uvria_g_bUpdatePitch || quadro & 1) return;
    uvria_XGS2D_SetTexture(NULL, 0);
    int32_t subtrai = quadro / 2 & 1;
    bool pintando = false;
    for (int32_t i = 0; i < uvria_tGame.jogadores; i++) {
        if (uvria_tGame.lista[i].fora || !perto_do_campo(&uvria_tGame.lista[i])) continue;
        pintando = anda_pe(i, 0, pintando, subtrai);
        pintando = anda_pe(i, 1, pintando, subtrai);
    }
    if (!pintando) return;
    uvria_FTS2D_SetBlendAdditive();
    for (int32_t i = 0; i < uvria_tGame.jogadores; i++)
        for (int32_t lado = 0; lado < 2; lado++) if (uvria_g_iPlayerFootDown[i][lado] == 1) pinta_pegada(&uvria_g_vFootPos[i], 0xff000800u);
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_EndScene();
    uvria_GFXPITCH_pPatternTex = uvria_CXGSRenderToTexture_EndRenderToTexture(uvria_GFXPITCH_pPatternRTT, false, false, false);
}

typedef struct { float x, y, largura, altura; } uvria_LugarPitch_3;
static uvria_LugarPitch_3 sorteia_lugar(void)
{
    uvria_LugarPitch_3 lugar;
    int32_t x = uvria_XSYS_RandomNoSync(0x2a0000) - 0x150000, y = uvria_XSYS_RandomNoSync(0x3c0000) - 0x1e0000;
    int32_t largura = uvria_XSYS_RandomNoSync(0x18000) + 0x8000, altura = uvria_XSYS_RandomNoSync(0x18000) + 0x8000;
    lugar.x = x_na_textura((float)x);
    lugar.y = y_na_textura((float)y);
    lugar.largura = largura_na_textura((float)largura);
    lugar.altura = altura_na_textura((float)altura);
    return lugar;
}

static void pinta_manchas(uvria_CXGSTexture *textura, int32_t quantas, int32_t limite, uint32_t desloca)
{
    for (int32_t i = 0; i < quantas; i++) {
        uvria_LugarPitch_3 lugar = sorteia_lugar();
        float angulo = uvria_XSYS_RandomF(3.14159274f);
        uint32_t cor = 0xff000000u | (uint32_t)uvria_XSYS_RandomNoSync(limite) << desloca;
        uvria_FTS2D_DrawTexScaleColRot(textura, lugar.x, lugar.y, lugar.largura, lugar.altura, cor, angulo, UVRIA_SEM_CENTRO, UVRIA_SEM_CENTRO);
    }
}

/* Marcas compridas ao lado das linhas laterais. */
static void gasta_laterais(uvria_CXGSTexture *textura, int32_t forca)
{
    for (int32_t i = 0; i < forca * 3 / 2; i++) {
        float y = y_na_textura((float)(uvria_XSYS_RandomNoSync(0x370000) - 0x1b8000));
        float altura = altura_na_textura((float)(uvria_XSYS_RandomNoSync(0x18000) + 0x10000));
        uint32_t cor = 0xff000000u | (0x1000 + ((uint32_t)uvria_XSYS_RandomNoSync(forca) << 8));
        uvria_FTS2D_DrawTexScaleCol(textura, x_na_textura(-0x134000), y, largura_na_textura(0x8000), altura, cor);
        y = y_na_textura((float)(uvria_XSYS_RandomNoSync(0x370000) - 0x1b8000));
        cor = 0xff000000u | (0x1000 + ((uint32_t)uvria_XSYS_RandomNoSync(forca) << 8));
        uvria_FTS2D_DrawTexScaleCol(textura, x_na_textura(0x12c000), y, largura_na_textura(0x8000), altura, cor);
    }
}

/* Meio de campo e as duas áreas do gol. */
static void gasta_centro_e_gols(uvria_CXGSTexture *geral, uvria_CXGSTexture *gol, int32_t desgaste)
{
    float sorte = uvria_XSYS_RandomF(1.0f) + 1.0f, peso = (float)(desgaste + 100);
    uint32_t cor = 0xff00 | (uint32_t)((int32_t)(255.0f / sorte) * (desgaste + 100) / 200) << 24;
    int32_t lado = (int32_t)(peso * (sorte * 98304.0f) / 200.0f);
    uvria_FTS2D_DrawTexScaleCol(geral, x_na_textura((float)-(lado / 2)), y_na_textura((float)-(lado / 2)), largura_na_textura((float)lado), altura_na_textura((float)lado), cor);
    lado = (int32_t)(peso * (sorte * 327680.0f) / 200.0f);
    float x = x_na_textura((float)-(lado / 2)), largura = largura_na_textura((float)lado), altura = altura_na_textura((float)lado);
    uvria_FTS2D_DrawTexScaleCol(gol, x, y_na_textura(-0x1b8000), largura, altura, cor);
    uvria_FTS2D_DrawTexScaleCol(gol, x, y_na_textura(0x1b8000), largura, -altura, cor);
}

/* _ZN9CGfxPitch10RenderWearEi @0016fd58
*/
void uvria_CGfxPitch_RenderWear(int desgaste)
{
    uvria_FTS2D_SetBlendAdditive();
    for (int32_t i = 0; i < desgaste / 4; i++) {
        uvria_LugarPitch_3 lugar = sorteia_lugar();
        uint32_t cor = 0xff000000u | (0x1000 + ((uint32_t)uvria_XSYS_RandomNoSync(0x21) << 8));
        uvria_FTS2D_DrawRectCol(lugar.x, lugar.y, lugar.largura, lugar.altura, cor);
    }
    uvria_CXGSTexture *gol = carrega_textura("data/models/pitch/wear_goal.png", &uvria_g_tGlobalTexLoadOptions.padrao);
    uvria_CXGSTexture *geral = carrega_textura("data/models/pitch/wear_gen.png", &uvria_g_tGlobalTexLoadOptions.padrao);
    gasta_centro_e_gols(geral, gol, desgaste);
    pinta_manchas(geral, desgaste, 0x80, 8);
    gasta_laterais(geral, (int32_t)(sqrt((float)desgaste) * 10.0));
    pinta_manchas(geral, desgaste / 2, 0x21, 16);
    uvria_FTS2D_SetBlendSubtractive();
    pinta_manchas(geral, desgaste / 2, 0x21, 16);
    uvria_FTS2D_SetBlendModulate();
    uvria_CXGSTextureManager_ReleaseTexture(uvria_XGS_pTex, gol, false);
    uvria_CXGSTextureManager_ReleaseTexture(uvria_XGS_pTex, geral, false);
}

enum { UVRIA_CORTE_FAIXAS = 1, UVRIA_CORTE_AO_COMPRIDO = 2, UVRIA_CORTE_DIAGONAL = 4, UVRIA_CORTE_DIAGONAL_1 = 8, UVRIA_CORTE_CIRCULOS = 16 };
typedef struct { uint32_t claro, escuro; } uvria_TonsPitch_3;

static uvria_TonsPitch_3 tons_do_corte(int32_t contraste)
{
    uvria_TonsPitch_3 tons;
    tons.escuro = contraste > 0x6b ? 0 : (uint32_t)(0x6b - contraste);
    tons.claro = contraste + 0x6b >= 0xff ? 0xff : (uint32_t)(contraste + 0x6b);
    return tons;
}

/* Cada corte novo entra mais transparente, para todos pesarem igual. */
static uvria_TonsPitch_3 cores_do_corte(int32_t contraste, int32_t camada)
{
    uvria_TonsPitch_3 cores = tons_do_corte(contraste);
    uint32_t alfa = (uint32_t)(255 / camada) << 24;
    cores.claro = 0x80 | cores.claro << 16 | alfa;
    cores.escuro = 0x80 | cores.escuro << 16 | alfa;
    return cores;
}

static void faixa(float x, float y, float largura, float altura, uint32_t cor, float angulo)
{
    uvria_XGS2D_DrawRect(x, y, largura, altura, cor, angulo, UVRIA_SEM_CENTRO, UVRIA_SEM_CENTRO);
}

static void corta_circulos(int32_t contraste)
{
    uvria_OpcoesTexPitch_3 opcoes = uvria_g_tGlobalTexLoadOptions.padrao;
    opcoes.ativada = 0;
    uvria_CXGSTexture *quarto = carrega_textura("data/models/pitch/circle_q.png", &opcoes);
    uvria_CXGSTexture_AddFlags(quarto, 3);
    uvria_TonsPitch_3 tons = tons_do_corte(contraste);
    for (int32_t i = 19, raio = 0x390000; i > 0; i--, raio -= 0x30000) {
        uint32_t cor = 0xff000080u | (i & 1 ? tons.claro : tons.escuro) << 16;
        float r = (float)raio, largura = largura_na_textura(r), altura = altura_na_textura(r);
        float x = x_na_textura(-r), y = y_na_textura(-r), x_1 = x_na_textura(r), y_1 = y_na_textura(r);
        uvria_FTS2D_DrawTexScaleCol(quarto, x, y, largura, altura, cor);
        uvria_FTS2D_DrawTexScaleCol(quarto, x_1, y, -largura, altura, cor);
        uvria_FTS2D_DrawTexScaleCol(quarto, x, y_1, largura, -altura, cor);
        uvria_FTS2D_DrawTexScaleCol(quarto, x_1, y_1, -largura, -altura, cor);
    }
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_BeginBatch();
    uvria_CXGSTextureManager_ReleaseTexture(uvria_XGS_pTex, quarto, false);
}

static void corta_faixas(uvria_TonsPitch_3 cores)
{
    const float x = 67.3684235f, largura = 377.263153f, altura = 40.9599991f;
    for (int32_t i = 0; i < 10; i += 2) {
        faixa(x, (float)i * 40.9599991f + 95.5733337f, largura, altura, cores.claro, 0.0f);
        faixa(x, (float)(i + 1) * 40.9599991f + 95.5733337f, largura, altura, cores.escuro, 0.0f);
        faixa(x, (float)(i + 10) * 40.9599991f + 109.226669f, largura, altura, cores.claro, 0.0f);
        faixa(x, (float)(i + 11) * 40.9599991f + 109.226669f, largura, altura, cores.escuro, 0.0f);
    }
    faixa(x, 505.173340f, largura, 6.82666683f, cores.escuro, 0.0f);
    faixa(x, 512.0f, largura, 6.82666683f, cores.claro, 0.0f);
}

static void corta_ao_comprido(uvria_TonsPitch_3 cores)
{
    for (int32_t i = 0; i < 14; i += 2) {
        faixa((float)i * 26.9473686f + 67.3684235f, 102.400002f, 26.9473686f, 819.200012f, cores.claro, 0.0f);
        faixa((float)(i + 1) * 26.9473686f + 67.3684235f, 102.400002f, 26.9473686f, 819.200012f, cores.escuro, 0.0f);
    }
}

static void corta_diagonal(uvria_TonsPitch_3 cores, float cosseno, float folga, float angulo)
{
    int32_t quantas = (int32_t)(folga * 3932160.0f / 196608.0f);
    float x = x_na_textura(folga * -1376256.0f), y = y_na_textura(folga * -1966080.0f);
    float largura = largura_na_textura(folga * 2752512.0f), altura = altura_na_textura(cosseno * 196608.0f);
    for (int32_t i = 0; i < quantas; i += 2) {
        faixa(x, (float)i * 40.9599991f + y, largura, altura, cores.claro, angulo);
        faixa(x, (float)(i + 1) * 40.9599991f + y, largura, altura, cores.escuro, angulo);
    }
}

/* _ZN9CGfxPitch13RenderPatternEi @001704e0
*/
void uvria_CGfxPitch_RenderPattern(int cortes)
{
    float angulo = atan2f(6.82666683f, 4.49122810f), cosseno = cosf(angulo);
    int32_t contraste = uvria_XMATH_BitSum((uint32_t)cortes) * 8, camadas = 0;
    if (contraste > 24) contraste = 24;
    if (cortes & UVRIA_CORTE_CIRCULOS) { corta_circulos(contraste); camadas = 1; }
    if (cortes & UVRIA_CORTE_FAIXAS) { camadas++; corta_faixas(cores_do_corte(contraste, camadas)); }
    if (cortes & UVRIA_CORTE_AO_COMPRIDO) { camadas++; corta_ao_comprido(cores_do_corte(contraste, camadas)); }
    float folga = 1.10000002f / cosseno;
    if (cortes & UVRIA_CORTE_DIAGONAL) { camadas++; corta_diagonal(cores_do_corte(contraste, camadas), cosseno, folga, -angulo); }
    if (cortes & UVRIA_CORTE_DIAGONAL_1) { camadas++; corta_diagonal(cores_do_corte(contraste, camadas), cosseno, folga, angulo); }
    const uint32_t borda = 0xff6bff80u;
    faixa(0.0f, 0.0f, 512.0f, 102.400002f, borda, 0.0f);
    faixa(0.0f, 921.599976f, 512.0f, 102.400024f, borda, 0.0f);
    faixa(0.0f, 0.0f, 67.3684235f, 1024.0f, borda, 0.0f);
    faixa(444.631592f, 0.0f, 67.3684082f, 1024.0f, borda, 0.0f);
}
