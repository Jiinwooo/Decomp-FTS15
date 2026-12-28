/* Personagem em campo: modelos e texturas de fábrica, textura montada com nome e número, e o envio para o lote de desenho. */
#include "uvria_CGfxCharacter_3.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_PASTA_TEXTURAS "data/models/player/textures/"
typedef struct { int32_t formato, filtro; uintptr_t opcoes; int32_t descartar; uint8_t ativada, reservar, opcao8, opcao4, marcas, opcao2; int32_t minimo, maximo; } uvria_OpcoesTexChar_3;
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTexChar_3 padrao; } uvria_OpcoesGlobaisChar_3;
UVRIA_TAMANHO32(uvria_OpcoesTexChar_3, 0x20);
typedef struct { uint8_t desconhecido_00[0x24]; uint8_t descartar_mips; } uvria_EspecChar_3;
typedef struct { uint8_t dados[0x24 + UVRIA_PONTEIROS(9)]; } uvria_MutexChar_3;

UVRIA_JOGO(_ZN13CGfxCharacter19s_pDefaultBodyModelE) extern uvria_ParteChar_3 uvria_modelos_corpo[UVRIA_CORPOS];
UVRIA_JOGO(_ZN13CGfxCharacter19s_pDefaultHairModelE) extern uvria_ParteChar_3 uvria_modelos_cabelo[UVRIA_CABELOS];
UVRIA_JOGO(_ZN13CGfxCharacter19s_pDefaultHeadModelE) extern uvria_ParteChar_3 uvria_modelos_cabeca[UVRIA_CABECAS];
UVRIA_JOGO(_ZN13CGfxCharacter21s_pDefaultShadowModelE) extern uvria_ModeloChar_3 *uvria_modelo_sombra;
UVRIA_JOGO(_ZN13CGfxCharacter12s_pPropModelE) extern uvria_ModeloChar_3 *uvria_CGfxCharacter_s_pPropModel[UVRIA_ADERECOS];
UVRIA_JOGO(_ZN13CGfxCharacter22s_bDefaultModelsLoadedE) extern bool uvria_modelos_carregados;
UVRIA_JOGO(s_sShadowModelFile) extern const char *uvria_s_sShadowModelFile;
UVRIA_JOGO(s_sBodyModelFile) extern const char *uvria_s_sBodyModelFile[UVRIA_CORPOS][UVRIA_DETALHES];
UVRIA_JOGO(s_sHairModelFile) extern const char *uvria_s_sHairModelFile;
UVRIA_JOGO(s_sHeadModelFile) extern const char *uvria_s_sHeadModelFile;
UVRIA_JOGO(s_sPropsModelFile) extern const char *uvria_s_sPropsModelFile[UVRIA_ADERECOS];
UVRIA_JOGO(s_sManagerSuitTextureFile) extern const char *uvria_s_sManagerSuitTextureFile[7];
UVRIA_JOGO(_ZN13CGfxCharacter15s_iSkinTexturesE) extern int32_t uvria_CGfxCharacter_s_iSkinTextures[6][3];
UVRIA_JOGO(_ZN13CGfxCharacter18s_iHairMegaTextureE) extern int32_t uvria_CGfxCharacter_s_iHairMegaTexture;
UVRIA_JOGO(_ZN13CGfxCharacter22s_iHairSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iHairSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter20s_iHairNormalTextureE) extern int32_t uvria_CGfxCharacter_s_iHairNormalTexture;
UVRIA_JOGO(_ZN13CGfxCharacter17s_iGlovesTexturesE) extern int32_t uvria_CGfxCharacter_s_iGlovesTextures[5];
UVRIA_JOGO(_ZN13CGfxCharacter16s_iBootsTexturesE) extern int32_t uvria_CGfxCharacter_s_iBootsTextures[11];
UVRIA_JOGO(_ZN13CGfxCharacter21s_iFacialHairTexturesE) extern int32_t uvria_CGfxCharacter_s_iFacialHairTextures[7];
UVRIA_JOGO(_ZN13CGfxCharacter15s_iSuitTexturesE) extern int32_t uvria_CGfxCharacter_s_iSuitTextures[7];
UVRIA_JOGO(_ZN13CGfxCharacter22s_iSuitSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iSuitSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter20s_iSuitNormalTextureE) extern int32_t uvria_CGfxCharacter_s_iSuitNormalTexture;
UVRIA_JOGO(_ZN13CGfxCharacter23s_iCoachSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iCoachSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter21s_iCoachNormalTextureE) extern int32_t uvria_CGfxCharacter_s_iCoachNormalTexture;
UVRIA_JOGO(_ZN13CGfxCharacter21s_iKitSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iKitSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter19s_iKitNormalTextureE) extern int32_t uvria_CGfxCharacter_s_iKitNormalTexture;
UVRIA_JOGO(_ZN13CGfxCharacter23s_iAtlasSpecularTextureE) extern int32_t uvria_CGfxCharacter_s_iAtlasSpecularTexture;
UVRIA_JOGO(_ZN13CGfxCharacter21s_iAtlasNormalTextureE) extern int32_t uvria_CGfxCharacter_s_iAtlasNormalTexture;
UVRIA_JOGO(_ZN13CGfxCharacter12CHAR_ATLAS_WE) extern int uvria_CHAR_ATLAS_W;
UVRIA_JOGO(_ZN13CGfxCharacter12CHAR_ATLAS_HE) extern int uvria_CHAR_ATLAS_H;
UVRIA_JOGO(_ZN13CGfxCharacter15CHAR_MEGA_NUM_YE) extern int uvria_CHAR_MEGA_NUM_Y;
UVRIA_JOGO(_ZN13CGfxCharacter10s_pMegaRTTE) extern void *uvria_CGfxCharacter_textura_global;
UVRIA_JOGO(_ZN8CContext14s_tRenderMutexE) extern uvria_MutexChar_3 uvria_CContext_s_tRenderMutex;
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisChar_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecChar_3 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern uvria_ModeloChar_3 *uvria_CModelManager_LoadModel(const char *arquivo, const char *texturas, int32_t marcas, bool a, bool b);
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(void *gerente, const char *caminho, const uvria_OpcoesTexChar_3 *opcoes);
UVRIA_JOGO(_Z19FETU_ResizeTextureIRiii) extern void uvria_FETU_ResizeTextureI(int32_t *indice, int32_t w, int32_t h);
UVRIA_JOGO(_ZN21CXGSBatchModelManager10SetTextureEiiP11CXGSTexture) extern void uvria_CXGSBatchModelManager_SetTexture(void *, int32_t, int32_t, const uvria_CXGSTexture *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager8AddModelEP9CXGSModelP12CXGSMatrix32P3TUV) extern void uvria_CXGSBatchModelManager_AddModel(void *, void *, const uvria_CXGSMatrix32 *, void *);
UVRIA_JOGO(_ZN19CXGSRenderToTexture10GetTextureEv) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_GetTexture(void *);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *, bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_EndRenderToTexture(void *, bool, bool, bool);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(__modsi3) extern int32_t uvria_resto_inteiro(int32_t dividendo, int32_t divisor);
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t, int32_t);
UVRIA_JOGO(_Z17XGetContrastBWColj) extern uint32_t uvria_XGetContrastBWCol(uint32_t cor);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z18FTS2D_SetBlendCopyv) extern void uvria_FTS2D_SetBlendCopy(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float largura, float altura, uint32_t cor);
UVRIA_JOGO(_Z22FTS2D_DrawTexScaleCropP11CXGSTextureffffffff) extern void uvria_FTS2D_DrawTexScaleCrop(const uvria_CXGSTexture *textura, float x, float y, float w, float h, float u1, float v1, float u2, float v2);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP11CXGSTextureffffj) extern void uvria_FTS2D_DrawTexScaleCol(const uvria_CXGSTexture *, float, float, float, float, uint32_t);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float, float);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t, uint32_t);
UVRIA_JOGO(_Z27XGSFont_GetUnicodeTextWidthPKwz) extern float uvria_XGSFont_GetUnicodeTextWidth(const uvria_letra *formato, ...);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float, float, const uvria_letra *);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *, const char *, ...);

static void solta(uvria_ModeloChar_3 **modelo)
{
    if (!*modelo) return;
    uvria_CModelManager_FreeModel(*modelo);
    *modelo = NULL;
}
static void solta_partes(uvria_ParteChar_3 *partes, int quantas)
{
    for (int i = 0; i < quantas; i++) for (int j = 0; j < UVRIA_DETALHES; j++) solta(&partes[i].nivel[j]);
}

/* _ZN13CGfxCharacter19DeleteDefaultModelsEv @0017e20c
*/
void uvria_CGfxCharacter_DeleteDefaultModels(void)
{
    solta(&uvria_modelo_sombra);
    solta_partes(uvria_modelos_corpo, UVRIA_CORPOS);
    solta_partes(uvria_modelos_cabelo, UVRIA_CABELOS);
    solta_partes(uvria_modelos_cabeca, UVRIA_CABECAS);
    for (int i = 0; i < UVRIA_ADERECOS; i++) solta(&uvria_CGfxCharacter_s_pPropModel[i]);
    uvria_modelos_carregados = false;
}

static void carrega_modelos(void)
{
    char caminho[256];
    uvria_modelo_sombra = uvria_CModelManager_LoadModel(uvria_s_sShadowModelFile, UVRIA_PASTA_TEXTURAS, 0x40, true, false);
    for (int i = 0; i < UVRIA_CORPOS; i++) for (int j = 0; j < UVRIA_DETALHES; j++) {
        sprintf(caminho, "%s%s", "data/models/player/body/", uvria_s_sBodyModelFile[i][j]);
        uvria_modelos_corpo[i].nivel[j] = uvria_CModelManager_LoadModel(caminho, UVRIA_PASTA_TEXTURAS, 0x40, true, true);
    }
    for (int i = 1; i < UVRIA_CABELOS; i++) for (int j = 0; j < UVRIA_DETALHES; j++) {       /* o 0 é careca */
        sprintf(caminho, uvria_s_sHairModelFile, i, j + 1);
        uvria_modelos_cabelo[i].nivel[j] = uvria_CModelManager_LoadModel(caminho, UVRIA_PASTA_TEXTURAS, 0x40, true, true);
    }
    for (int i = 0; i < UVRIA_CABECAS; i++) for (int j = 0; j < UVRIA_DETALHES; j++) {       /* de longe, todas usam a primeira cabeça */
        sprintf(caminho, uvria_s_sHeadModelFile, j < 2 ? i : 0, j + 1);
        uvria_modelos_cabeca[i].nivel[j] = uvria_CModelManager_LoadModel(caminho, UVRIA_PASTA_TEXTURAS, 0x40, true, true);
    }
    for (int i = 0; i < UVRIA_ADERECOS; i++) {
        sprintf(caminho, "%s%s", "data/models/player/props/", uvria_s_sPropsModelFile[i]);
        uvria_CGfxCharacter_s_pPropModel[i] = uvria_CModelManager_LoadModel(caminho, UVRIA_PASTA_TEXTURAS, 0, false, false);
    }
}
static int32_t textura(const char *caminho, const uvria_OpcoesTexChar_3 *opcoes) { return uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, caminho, opcoes); }
static int32_t textura_fixa(const char *formato, const uvria_OpcoesTexChar_3 *opcoes)
{
    char caminho[256];
    sprintf(caminho, formato, UVRIA_PASTA_TEXTURAS);
    return textura(caminho, opcoes);
}
static int32_t textura_numerada(const char *formato, int qual, const uvria_OpcoesTexChar_3 *opcoes)
{
    char caminho[256];
    sprintf(caminho, formato, UVRIA_PASTA_TEXTURAS, qual);
    return textura(caminho, opcoes);
}
static int32_t textura_de_nome(const char *nome, const uvria_OpcoesTexChar_3 *opcoes)
{
    char caminho[256];
    sprintf(caminho, "%s%s.png", UVRIA_PASTA_TEXTURAS, nome);
    return textura(caminho, opcoes);
}
static void carrega_texturas(void)
{
    static const char *const PELES[6] = {"white", "whitetanned", "blacklight", "blackmedium", "blacktanned", "asian"};
    static const char *const BARBAS[7] = {"facialhair_moustache", "facialhair_goatee", "facialhair_chinstrap", "facialhair_lightbeard", "facialhair_beard", "facialhair_chops", "facialhair_stubble"};
    char caminho[256];
    uvria_OpcoesTexChar_3 opcoes = uvria_g_tGlobalTexLoadOptions.padrao;
    opcoes.opcao8 = 1;
    opcoes.descartar = uvria_GFXSPEC_pSpecification->descartar_mips;
    for (int i = 0; i < 6; i++) for (int j = 0; j < 3; j++) {
        sprintf(caminho, "%sskin_%s_%i.png", UVRIA_PASTA_TEXTURAS, PELES[i], j);
        uvria_CGfxCharacter_s_iSkinTextures[i][j] = textura(caminho, &opcoes);
        uvria_FETU_ResizeTextureI(&uvria_CGfxCharacter_s_iSkinTextures[i][j], (int32_t)((float)uvria_CHAR_ATLAS_W * 256.0f * 0.00390625f), (int32_t)((float)uvria_CHAR_ATLAS_H * 256.0f * 0.00390625f));
    }
    opcoes.opcao8 = 0;
    uvria_CGfxCharacter_s_iHairMegaTexture = textura_fixa("%shair_all.png", &opcoes);
    uvria_CGfxCharacter_s_iHairSpecularTexture = textura_fixa("%shair_s.png", &opcoes);
    uvria_CGfxCharacter_s_iHairNormalTexture = textura_fixa("%shair_n.png", &opcoes);
    for (int i = 0; i < 5; i++) uvria_CGfxCharacter_s_iGlovesTextures[i] = textura_numerada("%skeepergloves_%i.png", i, &opcoes);
    for (int i = 0; i < 11; i++) uvria_CGfxCharacter_s_iBootsTextures[i] = textura_numerada("%sboots_%i.png", i, &opcoes);
    for (int i = 0; i < 7; i++) uvria_CGfxCharacter_s_iFacialHairTextures[i] = textura_de_nome(BARBAS[i], &opcoes);
    for (int i = 0; i < 7; i++) uvria_CGfxCharacter_s_iSuitTextures[i] = textura_de_nome(uvria_s_sManagerSuitTextureFile[i], &opcoes);
    uvria_CGfxCharacter_s_iSuitSpecularTexture = textura_fixa("%smanagersuit_s.png", &opcoes);
    uvria_CGfxCharacter_s_iSuitNormalTexture = textura_fixa("%smanagersuit_n.png", &opcoes);
    uvria_CGfxCharacter_s_iCoachSpecularTexture = textura_fixa("%scoach_s.png", &opcoes);
    uvria_CGfxCharacter_s_iCoachNormalTexture = textura_fixa("%scoach_n.png", &opcoes);
    uvria_CGfxCharacter_s_iKitSpecularTexture = textura_fixa("%skit_specular.png", &opcoes);
    uvria_CGfxCharacter_s_iKitNormalTexture = textura_fixa("%skit_n.png", &opcoes);
    uvria_CGfxCharacter_s_iAtlasSpecularTexture = textura_fixa("%satlas_s.png", &opcoes);
    uvria_CGfxCharacter_s_iAtlasNormalTexture = textura_fixa("%satlas_n.png", &opcoes);
}

/* _ZN13CGfxCharacter17LoadDefaultModelsEv @0017d204

 *        uvria_CHAR_ATLAS_W=0..2048 uvria_CHAR_ATLAS_H=0..2048 */
void uvria_CGfxCharacter_LoadDefaultModels(void)
{
    if (uvria_modelos_carregados) return;
    carrega_modelos();
    carrega_texturas();
    uvria_modelos_carregados = true;
}

static const uvria_CXGSTexture *da_tabela(int32_t indice)
{
    return indice >= 0 && uvria_XGS_pTex->capacidade > indice ? uvria_XGS_pTex->entradas[indice].textura : NULL;
}
static void usa(int32_t material, int32_t camada, const uvria_CXGSTexture *qual) { uvria_CXGSBatchModelManager_SetTexture(uvria_GFXPLAYER_pBatch, material, camada, qual); }

/* _ZN13CGfxCharacter11RenderBatchEv @001806d8

 *        uvria_CGfxCharacter_s_iKitNormalTexture=-1..70 uvria_CGfxCharacter_s_iAtlasSpecularTexture=-1..70 uvria_CGfxCharacter_s_iAtlasNormalTexture=-1..70 uvria_CGfxCharacter_s_iHairSpecularTexture=-1..70
 *        uvria_CGfxCharacter_s_iHairNormalTexture=-1..70 uvria_CGfxCharacter_s_iHairMegaTexture=-1..70 uvria_CGfxCharacter_s_iCoachSpecularTexture=-1..70 uvria_CGfxCharacter_s_iCoachNormalTexture=-1..70
 *        uvria_CGfxCharacter_s_iSuitSpecularTexture=-1..70 uvria_CGfxCharacter_s_iSuitNormalTexture=-1..70 */
void uvria_CGfxCharacter_RenderBatch(uvria_Char_3 *este)
{
    uvria_ModeloChar_3 *corpo = este->corpo[este->detalhe_corpo], *cabelo = este->cabelo[este->detalhe_cabelo], *cabeca = este->cabeca[este->detalhe_cabeca];
    usa(1, 0, da_tabela(uvria_CGfxCharacter_s_iKitSpecularTexture));
    usa(1, 1, da_tabela(uvria_CGfxCharacter_s_iKitNormalTexture));
    usa(1, 2, da_tabela(este->uniforme));
    usa(2, 0, da_tabela(este->uniforme));
    usa(2, 1, da_tabela(uvria_CGfxCharacter_s_iKitSpecularTexture));
    usa(4, 0, da_tabela(uvria_CGfxCharacter_s_iAtlasSpecularTexture));
    usa(4, 1, da_tabela(uvria_CGfxCharacter_s_iAtlasNormalTexture));
    usa(4, 2, uvria_CXGSRenderToTexture_GetTexture(uvria_CGfxCharacter_textura_global));
    usa(3, 0, uvria_CXGSRenderToTexture_GetTexture(uvria_CGfxCharacter_textura_global));
    usa(3, 1, da_tabela(uvria_CGfxCharacter_s_iAtlasSpecularTexture));
    usa(5, 0, da_tabela(uvria_CGfxCharacter_s_iHairSpecularTexture));
    usa(5, 1, da_tabela(uvria_CGfxCharacter_s_iHairNormalTexture));
    usa(5, 2, da_tabela(uvria_CGfxCharacter_s_iHairMegaTexture));
    if (este->tecnico) {
        bool abrigo = este->modelo_corpo == 5;
        usa(0, 0, da_tabela(abrigo ? uvria_CGfxCharacter_s_iCoachSpecularTexture : uvria_CGfxCharacter_s_iSuitSpecularTexture));
        usa(0, 1, da_tabela(abrigo ? uvria_CGfxCharacter_s_iCoachNormalTexture : uvria_CGfxCharacter_s_iSuitNormalTexture));
        usa(0, 2, da_tabela(este->textura_terno));
    }
    uvria_CXGSBatchModelManager_AddModel(uvria_GFXPLAYER_pBatch, corpo, este->ossos, este->uvs[este->detalhe_corpo]);
    if (cabeca) uvria_CXGSBatchModelManager_AddModel(uvria_GFXPLAYER_pBatch, cabeca, este->ossos, este->uvs[2 * UVRIA_DETALHES + este->detalhe_cabeca]);
    if (cabelo) uvria_CXGSBatchModelManager_AddModel(uvria_GFXPLAYER_pBatch, cabelo, este->ossos, este->uvs[UVRIA_DETALHES + este->detalhe_cabelo]);
}

/* A textura de cada personagem é desenhada numa folha de 512 (textos) ou 256 (figuras) partes, no tamanho que a qualidade gráfica pedir. */
typedef struct { float x, y; } uvria_CantoChar_3;
static float largura(float partes, float inverso) { return (float)uvria_CHAR_ATLAS_W * partes * inverso; }
static float altura(float partes, float inverso) { return (float)uvria_CHAR_ATLAS_H * partes * inverso; }
#define UVRIA_TEXTO 0.001953125f
#define UVRIA_FIGURA 0.00390625f

static void nome_e_numero_das_costas(uvria_CantoChar_3 p, const uvria_FichaChar_3 *ficha, uint32_t cor, int32_t fonte)
{
    uvria_letra texto[64];
    uvria_FESU_Capitalize(texto, ficha->nome_camisa, 64);
    uvria_FESU_SetFont(3);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFontScale(largura(3.0f, UVRIA_TEXTO), -1.0f);
    float cabe = largura(280.0f, UVRIA_TEXTO), ocupa = uvria_XGSFont_GetUnicodeTextWidth(texto);
    if (ocupa > cabe) uvria_FESU_SetFontScale(largura(3.0f, UVRIA_TEXTO) * cabe / ocupa, largura(3.0f, UVRIA_TEXTO));
    uvria_XGSFont_SetColour(cor, 0);
    for (int i = 0; i < 4; i++)                                     /* quatro vezes, meio ponto para cada lado: engrossa a letra */
        uvria_XGSFont_PrintUnicode(p.x + largura(256.0f, UVRIA_TEXTO) + (i & 2 ? 0.5f : -0.5f), p.y + altura(430.0f, UVRIA_TEXTO) + (i & 1 ? 0.5f : -0.5f), texto);

    uvria_FESU_SetFont(fonte);
    float y = fonte == 7 ? p.y + largura(-8.0f, UVRIA_FIGURA) : p.y;
    uvria_XGSFont_SetAlign(2);
    float escala = largura(2.79999995f, UVRIA_TEXTO);
    uvria_FESU_SetFontScale(escala, escala * 1.5f);
    uvria_xsprintf_c(texto, "%d", ficha->numero);
    ocupa = uvria_XGSFont_GetUnicodeTextWidth(texto);
    cabe = largura(150.0f, UVRIA_TEXTO);
    if (ocupa > cabe) uvria_FESU_SetFontScale(largura(2.79999995f, UVRIA_TEXTO) * cabe / ocupa, largura(2.79999995f, UVRIA_TEXTO));
    uvria_XGSFont_SetColour(cor, 0);
    uvria_XGSFont_PrintUnicode(p.x + largura(82.0f, UVRIA_TEXTO), y + altura(294.0f, UVRIA_TEXTO), texto);
}
static void numero_do_calcao(uvria_CantoChar_3 p, int32_t numero, uint32_t cor, int32_t fonte)
{
    uvria_letra texto[64];
    uvria_FESU_SetFont(fonte);
    uvria_XGSFont_SetAlign(2);
    double escala = (double)uvria_CHAR_ATLAS_W * 2.2 * 0.001953125;
    uvria_FESU_SetFontScale((float)escala, (float)(escala * 1.10000002));
    uvria_xsprintf_c(texto, "%d", numero);
    float ocupa = uvria_XGSFont_GetUnicodeTextWidth(texto), cabe = largura(100.0f, UVRIA_TEXTO);
    if (ocupa > cabe) {
        escala = (double)uvria_CHAR_ATLAS_W * 2.2 * 0.001953125;
        uvria_FESU_SetFontScale((float)(escala * (double)cabe / (double)ocupa), (float)escala);
    }
    uvria_XGSFont_SetColour(cor, 0);
    uvria_XGSFont_PrintUnicode(p.x + largura(50.0f, UVRIA_TEXTO), p.y + altura(432.0f, UVRIA_TEXTO), texto);
}
static void pele_chuteira_e_barba(const uvria_Char_3 *este, uvria_CantoChar_3 p)
{
    const uvria_CXGSTexture *pele = uvria_XGS_pTex->entradas[este->textura_pele].textura;
    uvria_FTS2D_DrawTexScaleCrop(pele, p.x, p.y, largura(256.0f, UVRIA_FIGURA), altura(256.0f, UVRIA_FIGURA), 0.0f, 0.0f, (float)pele->largura, (float)pele->altura);
    uvria_FTS2D_SetBlendModulate();
    const uvria_CXGSTexture *pe = da_tabela(este->textura_chuteira);
    float w = (float)pe->largura, h = (float)pe->altura;
    uvria_FTS2D_DrawTexScaleCrop(pe, p.x + largura(108.0f, UVRIA_FIGURA), p.y + altura(98.0f, UVRIA_FIGURA), largura(98.0f, UVRIA_FIGURA), altura(80.0f, UVRIA_FIGURA),
                                 w * 4.0f * UVRIA_FIGURA, h * 4.0f * UVRIA_FIGURA, w * 196.0f * UVRIA_FIGURA, h * 160.0f * UVRIA_FIGURA);
    if (este->textura_barba == -1) return;
    float lado = largura(128.0f, UVRIA_FIGURA);
    uvria_FTS2D_DrawTexScaleCol(da_tabela(este->textura_barba), p.x + lado, p.y, lado, lado, este->cor_barba);
}

/* _ZN13CGfxCharacter19CreateAtlasTexturesEP11TPlayerInfoiiii @0017ef70
 * : defeito da original: a altura da barba e a subida do número na fonte 7 saem da largura da folha.

 *        uvria_CHAR_ATLAS_W=64,128,256 uvria_CHAR_ATLAS_H=64,128,256 ret(uvria_XGSFont_GetUnicodeTextWidth)=0.0..200.0 ret(uvria_resto_inteiro)=0..7 ret(uvria_divisao_inteira)=0..3 */
void uvria_CGfxCharacter_CreateAtlasTextures(uvria_Char_3 *este, const uvria_FichaChar_3 *ficha, uint32_t cor_nome, uint32_t cor_numero, uint32_t cor_borda, int32_t fonte)
{
    (void)cor_borda;
    uvria_XGetContrastBWCol(cor_nome);                              /* os dois contrastes são calculados e ninguém usa */
    uvria_XGetContrastBWCol(cor_numero);
    uvria_XGSMutex_Lock(&uvria_CContext_s_tRenderMutex);
    if (uvria_CGfxCharacter_textura_global) {
        bool juiz = este->juiz;
        uvria_CXGSRenderToTexture_BeginRenderToTexture(uvria_CGfxCharacter_textura_global, false);
        int32_t atlas = este->atlas, linhas = uvria_CHAR_MEGA_NUM_Y;
        int32_t y = uvria_CHAR_ATLAS_H * uvria_resto_inteiro(atlas, linhas), x = uvria_CHAR_ATLAS_W * uvria_divisao_inteira(atlas, linhas);
        uvria_CantoChar_3 p = {(float)x, (float)y};
        uvria_XGS2D_BeginScene();
        uvria_XGS2D_BeginBatch();
        uvria_FTS2D_SetBlendCopy();
        uvria_FTS2D_DrawRectCol(p.x, p.y, (float)uvria_CHAR_ATLAS_W, (float)uvria_CHAR_ATLAS_H, 0x00ffffff);
        uvria_FTS2D_SetBlendModulate();
        if (ficha) {
            if (!juiz) nome_e_numero_das_costas(p, ficha, cor_nome | 0xff000000, fonte);
            numero_do_calcao(p, ficha->numero, cor_numero | 0xff000000, fonte);
        }
        pele_chuteira_e_barba(este, p);
        uvria_XGS2D_EndBatch();
        uvria_XGS2D_EndScene();
        uvria_CXGSRenderToTexture_EndRenderToTexture(uvria_CGfxCharacter_textura_global, false, false, false);
    }
    uvria_XGSMutex_Unlock(&uvria_CContext_s_tRenderMutex);
}
