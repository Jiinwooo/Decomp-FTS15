/* Imagens de telas: escudos de times e ligas, com o arquivo personalizado na frente do original. */
#include "uvria_FTS2D.h"
#include "uvria_CXGSTextureAtlas.h"
#include "uvria_CConfig.h"

typedef struct { int32_t id; } uvria_TCustomTeamData_15;
typedef struct { uint8_t desconhecido_0[4]; uvria_OpcoesTextura opcoes; uint8_t desconhecido_24[0x5c - 0x24]; } uvria_TGlobalTexLoadOptions_15;
UVRIA_LAYOUT_FIXO(uvria_TGlobalTexLoadOptions_15, opcoes, 4);
typedef struct { uint8_t desconhecido_0[0x18]; int32_t largura, altura; } uvria_Regiao_atlas_15;
UVRIA_TAMANHO_FIXO(uvria_Regiao_atlas_15, 0x20);
typedef struct { uint8_t desconhecido_0[0x28 + UVRIA_PONTEIROS(1)]; uint16_t total_regioes; uvria_Regiao_atlas_15 *regioes; } uvria_Atlas_15;
UVRIA_LAYOUT32(uvria_Atlas_15, regioes, 0x2c);
typedef struct { uvria_Atlas_15 *atlas; uint16_t regiao, reservado; } uvria_TAtlasData_15;
typedef struct { uint16_t largura, desconhecido_2, altura; } uvria_Textura_tamanho_15;
typedef struct { int32_t inicio, fim; } uvria_Faixa_pixels_15;    /* em 1/256 de pixel */
enum { ESCUDO, ESCUDO_PEQUENO, EMBLEMA_LIGA = 6, ESCUDO_BAIXADO = 8, ESCUDO_PEQUENO_BAIXADO };     /* ECustomFileType */

UVRIA_JOGO(g_sGroupLogoFileName) extern const char *uvria_g_sGroupLogoFileName[44];
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_TGlobalTexLoadOptions_15 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN9CFEImages16FindAndOpenAtlasEP10TAtlasDataPKcRi) extern bool uvria_CFEImages_FindAndOpenAtlas(void *este, uvria_TAtlasData_15 *saida, const char *nome, int32_t *id);
UVRIA_JOGO(_ZN15CCustomLogoInfo11GetLogoInfoEi) extern uvria_TLogoInfo *uvria_CCustomLogoInfo_GetLogoInfo(void *este, int32_t time);
/* tabelas das colunas, guardadas entre uma chamada e outra; a capacidade conta em dobro */
UVRIA_JOGO(dado_00730640) extern int32_t uvria_FETU_cabe_ampliar;
UVRIA_JOGO(dado_00730644) extern int32_t *uvria_FETU_colunas_ampliar;
UVRIA_JOGO(dado_00730648) extern int32_t uvria_FETU_cabe_reduzir;
UVRIA_JOGO(dado_0073064c) extern uvria_Faixa_pixels_15 *uvria_FETU_colunas_reduzir;
UVRIA_JOGO(_ZN7CConfig17GetCustomLogoInfoEv) extern void *uvria_CConfig_GetCustomLogoInfo(void);
UVRIA_JOGO(_ZN11CCustomData21GetCustomLogoFileNameEPciibb) extern void uvria_CCustomData_GetCustomLogoFileName(char *sai, int32_t time, int32_t b, bool pequeno, bool com_pasta);
UVRIA_JOGO(_ZN9CDataBase17GetCustomTeamDataEi) extern uvria_TCustomTeamData_15 *uvria_CDataBase_GetCustomTeamData(int32_t id);
UVRIA_JOGO(_ZN9CDataBase16CustomFileExistsE15ECustomFileTypei) extern bool uvria_CDataBase_CustomFileExists(int32_t tipo, int32_t id);
UVRIA_JOGO(_ZN9CDataBase17GetCustomFilePathE15ECustomFileType) extern const char *uvria_CDataBase_GetCustomFilePath(int32_t tipo);
UVRIA_JOGO(_Z11UtilOpenPakiPKc) extern void uvria_UtilOpenPak(int id, const char *prefixo);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern void *uvria_CXGSTexture_LoadName(const char *arquivo, const uvria_OpcoesTextura *opcoes, bool a, bool b);
UVRIA_JOGO(_ZN9CFEImages11GetInstanceEv) extern void *uvria_CFEImages_GetInstance(void);
UVRIA_JOGO(_ZN9CFEImages10GetTextureEPKcbibb) extern uvria_Textura_tamanho_15 *uvria_CFEImages_GetTexture(void *este, const char *p1, bool p2, int32_t p3, bool p4, bool p5);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern void *uvria_CDataBase_GetTeamByID(int time);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iLinkNumber) extern int uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern uint32_t *uvria_CXGSTexture_GetPixel(void *este, int x, int y);

/* nome do escudo que o servidor mandou. guarda: sem registro no catálogo, vale a versão 0 */
static void nome_baixado(char *nome, int32_t time, bool pequeno)
{
    const uvria_TLogoInfo *info = uvria_CCustomLogoInfo_GetLogoInfo(uvria_CConfig_GetCustomLogoInfo(), time);
    uvria_CCustomData_GetCustomLogoFileName(nome, time, info ? info->versao : 0, pequeno, true);
}

/* miniatura do escudo; diz se é personalizada */
static bool nome_miniatura(char nome[512], int32_t time)
{
    const uvria_TCustomTeamData_15 *dados = uvria_CDataBase_GetCustomTeamData(time);
    if (dados) {
        if (uvria_CDataBase_CustomFileExists(ESCUDO_PEQUENO, dados->id)) {
            snprintf(nome, 512, uvria_CDataBase_GetCustomFilePath(ESCUDO_PEQUENO), dados->id);
            return true;
        }
        if (uvria_CDataBase_CustomFileExists(ESCUDO_PEQUENO_BAIXADO, dados->id)) {
            nome_baixado(nome, dados->id, true);
            return true;
        }
    }
    uvria_UtilOpenPak(0, "PAK");
    snprintf(nome, 512, "PAK:t%i_thumb.png", time);
    return false;
}

static uvria_CXGSTexture *carrega(const char *nome, int32_t tamanho, const uvria_OpcoesTextura *opcoes)
{
    uvria_OpcoesTextura o = opcoes ? *opcoes : uvria_g_tGlobalTexLoadOptions.opcoes;
    o.desconhecido_00 = o.desconhecido_04 = tamanho;
    return uvria_CXGSTexture_LoadName(nome, &o, true, false);
}

/* _Z13FETU_GetImageP6TImagePKcbibb @001d5b84 : guarda: região fora do atlas fica com tamanho 0
*/
void uvria_FETU_GetImage(uvria_Imagem_2d *imagem, const char *nome, bool a, int32_t indice, bool b, bool c)
{
    if (!imagem || !nome) return;
    int32_t id = -1;
    uvria_TAtlasData_15 dado = { 0 };
    if (uvria_CFEImages_FindAndOpenAtlas(uvria_CFEImages_GetInstance(), &dado, nome, &id)) {
        const uvria_Regiao_atlas_15 *r = dado.regiao < dado.atlas->total_regioes ? &dado.atlas->regioes[dado.regiao] : NULL;
        imagem->meia_largura = r ? (int32_t)((float)r->largura * 0.5f) : 0;
        imagem->meia_altura = r ? (int32_t)((float)r->altura * 0.5f) : 0;
        imagem->atlas = (uvria_Atlas_2d *)dado.atlas;
        imagem->regiao = dado.regiao;
        imagem->reservado_a = dado.reservado;
        imagem->tem_textura = false;
        imagem->usa_atlas = true;
        return;
    }
    uvria_Textura_tamanho_15 *t = uvria_CFEImages_GetTexture(uvria_CFEImages_GetInstance(), nome, a, indice, b, c);
    if (t) {
        imagem->textura = (uvria_CXGSTexture *)t;
        imagem->meia_largura = (int32_t)((float)t->largura * 0.5f);
        imagem->meia_altura = (int32_t)((float)t->altura * 0.5f);
    }
    imagem->tem_textura = t != NULL;
    imagem->usa_atlas = false;
}

/* _Z21FETU_GetTeamLogoThumbP6TImageii @001d5f18
*/
bool uvria_FETU_GetTeamLogoThumb(uvria_Imagem_2d *imagem, int32_t time, int32_t indice)
{
    char nome[512];
    bool personalizado = nome_miniatura(nome, time);
    uvria_FETU_GetImage(imagem, nome, false, indice, false, false);
    return personalizado;
}

/* _Z21FETU_GetTeamLogoThumbPP11CXGSTextureiiPK18CXGSTexLoadOptions @001d6070
*/
bool uvria_FETU_GetTeamLogoThumb_textura(uvria_CXGSTexture **textura, int32_t time, int32_t tamanho, const uvria_OpcoesTextura *opcoes)
{
    char nome[512];
    bool personalizado = nome_miniatura(nome, time);
    *textura = carrega(nome, tamanho, opcoes);
    return personalizado;
}

/* escudo grande; no jogo em rede, só o time deste aparelho pode ser personalizado */
static bool nome_escudo(char nome[512], int32_t time, bool aceita_personalizado, bool aceita_baixado, bool pequeno)
{
    if (time == -1) {
        uvria_UtilOpenPak(0, "PAK");
        strlcpy(nome, "PAK:tQ.png", 512);
        return false;
    }
    if (aceita_personalizado && uvria_CDataBase_CustomFileExists(ESCUDO, time)) {
        snprintf(nome, 512, uvria_CDataBase_GetCustomFilePath(ESCUDO), time);
        return true;
    }
    if (aceita_baixado && uvria_CDataBase_CustomFileExists(ESCUDO_BAIXADO, time)) {
        nome_baixado(nome, time, pequeno);
        return true;
    }
    uvria_UtilOpenPak(0, "PAK");
    snprintf(nome, 512, "PAK:t%i.png", time);
    return false;
}

/* _Z16FETU_GetTeamLogoPP11CXGSTextureiiiPK18CXGSTexLoadOptions @001d61f0
*/
void uvria_FETU_GetTeamLogo_textura(uvria_CXGSTexture **textura, int32_t time, int32_t lado, int32_t tamanho, const uvria_OpcoesTextura *opcoes)
{
    char nome[512];
    if (time != -1) uvria_CDataBase_GetTeamByID(time);
    nome_escudo(nome, time, !uvria_XNET_bAreLinked || uvria_XNET_iLinkNumber == lado, true, true);
    *textura = carrega(nome, tamanho, opcoes);
}

/* _Z16FETU_GetTeamLogoP6TImageibiii @001d63e8
*/
void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool guarda, int32_t lado, int32_t rede, int32_t indice)
{
    char nome[512];
    bool em_rede = false;
    if (time != -1) {
        uvria_CDataBase_GetTeamByID(time);
        em_rede = rede == -2 ? uvria_XNET_bAreLinked : rede == 1;
    }
    bool aceita = !em_rede || uvria_XNET_iLinkNumber == lado;
    bool personalizado = nome_escudo(nome, time, aceita, aceita, false);
    uvria_FETU_GetImage(imagem, nome, false, indice, personalizado ? false : guarda, false);
}

/* _Z18FETU_GetLeagueLogoP6TImageiiPc @001d65f0 : quem pede o nome passa um vetor de 512. guarda: liga fora da tabela não tem emblema
*/
void uvria_FETU_GetLeagueLogo(uvria_Imagem_2d *imagem, int32_t liga, int32_t indice, char *arquivo)
{
    char local[128], *nome = arquivo ? arquivo : local;
    size_t cabe = arquivo ? 512 : sizeof local;
    bool original = !uvria_CDataBase_CustomFileExists(EMBLEMA_LIGA, liga);
    if (!original) snprintf(nome, cabe, uvria_CDataBase_GetCustomFilePath(EMBLEMA_LIGA), liga);
    else if ((uint32_t)liga < 44) snprintf(nome, cabe, "data/fe/league/%s.png", uvria_g_sGroupLogoFileName[liga]);
    else return;
    if (imagem) uvria_FETU_GetImage(imagem, nome, false, indice, true, original);
}

/* ---- mudar o tamanho de uma textura já aberta */
static uint32_t canal(uint32_t cor, int32_t qual) { return cor >> (8 * qual) & 0xff; }

/* 16 bits: pega o pixel mais próximo */
static void copia_16bits(const uvria_CXGSTexture *origem, const uvria_CXGSTexture *destino, const uint16_t *de, uint16_t *para)
{
    for (int32_t y = 0; y < destino->altura; ++y) {
        const uint16_t *linha = de + y * origem->altura / destino->altura * origem->largura;
        for (int32_t x = 0; x < destino->largura; ++x) *para++ = linha[x * origem->largura / destino->largura];
    }
}

/* exatamente a metade: média de quatro pixels, com o resto da divisão passando para o pixel seguinte */
static void reduz_metade(const uvria_CXGSTexture *origem, const uvria_CXGSTexture *destino, const uint32_t *de, uint32_t *para)
{
    uint32_t resto = 0;
    int32_t w = origem->largura;
    for (int32_t y = 0; y < destino->altura; ++y)
        for (int32_t x = 0; x < destino->largura; ++x) {
            const uint32_t *p = de + 2 * (y * w + x);
            uint32_t a = p[0], b = p[1], c = p[w], d = p[w + 1];
            uint32_t rb = (a & 0xff00ff) + (resto & 0xff00ff) + (b & 0xff00ff) + (c & 0xff00ff) + (d & 0xff00ff);
            uint32_t g = (resto & 0xff00) + (a & 0xff00) + (b & 0xff00) + (c & 0xff00) + (d & 0xff00);
            uint32_t alfa = (b >> 2 & 0x3fc00000) + (a >> 2 & 0x3fc00000) + (c >> 2 & 0x3fc00000) + (d >> 2 & 0x3fc00000);
            resto = (g & 0x300) | (rb & 0x30003);
            *para++ = (alfa & 0xff000000) | ((rb & 0x3fc03fc) | (g & 0x3fc00)) >> 2;
        }
}

/* Entre quatro vizinhos. defeito da original: conta as linhas pela largura; destino mais alto que largo fica sem as últimas.
 * guarda: para na altura do destino, e origem de um pixel só repete esse pixel */
static void amplia(const uvria_CXGSTexture *origem, const uvria_CXGSTexture *destino, const uint32_t *de, uint32_t *para, float escala_x, float escala_y, int32_t corte)
{
    int32_t w = origem->largura, h = origem->altura, largura = destino->largura;
    if (uvria_FETU_cabe_ampliar < largura) {
        if (uvria_FETU_colunas_ampliar) {
            uvria_apaga_vetor(uvria_FETU_colunas_ampliar);
            uvria_FETU_colunas_ampliar = NULL;
        }
        uvria_FETU_colunas_ampliar = uvria_novo_vetor((uint32_t)largura * 8, 0, 0);
        uvria_FETU_cabe_ampliar = largura * 2;
    }
    for (int32_t x = 0; x < largura; ++x) {
        int32_t v = (int32_t)(escala_x * (float)x);
        uvria_FETU_colunas_ampliar[x] = v > w * 256 - 257 ? w * 256 - 257 : v;
    }
    for (int32_t y = 0; y < largura && y < destino->altura; ++y) {
        int32_t v = (int32_t)(escala_y * (float)y);
        if (v > h * 256 - 257) v = h * 256 - 257;
        uint32_t fy = (uint32_t)v & 0xff;
        for (int32_t x = 0; x < largura; ++x) {
            int32_t u = uvria_FETU_colunas_ampliar[x];
            uint32_t fx = (uint32_t)u & 0xff;
            int32_t passo_x = u < 0 ? 0 : 1, passo_y = v < 0 ? 0 : w;
            const uint32_t *p = de + (v < 0 ? 0 : v >> 8) * w + (u < 0 ? 0 : u >> 8);
            uint32_t cor[4] = { p[0], p[passo_x], p[passo_y], p[passo_y + passo_x] };
            uint32_t peso[4] = { (256 - fx) * (256 - fy) >> corte, fx * (256 - fy) >> corte, (256 - fx) * fy >> corte, fx * fy >> corte };
            uint32_t soma[4] = { 0, 0, 0, 0 }, total = 0;
            for (int32_t i = 0; i < 4; ++i) {
                total += peso[i];
                for (int32_t c = 0; c < 4; ++c) soma[c] += canal(cor[i], c) * peso[i];
            }
            para[y * largura + x] = (soma[1] >> 8 & 0xff00) | (soma[2] & 0xff0000) | soma[0] >> 16 | (total ? soma[3] / total : 0) << 24;
        }
    }
}

/* o trecho da origem que vira o pixel i do destino */
static uvria_Faixa_pixels_15 faixa(int32_t i, float escala, int32_t de, int32_t para)
{
    uvria_Faixa_pixels_15 f;
    f.inicio = (int32_t)(escala * (float)i);
    f.fim = de < para ? f.inicio + 256 : (int32_t)(escala * (float)(i + 1));
    if (f.fim > de * 256 - 1) f.fim = de * 256 - 1;
    return f;
}

/* quanto do pixel i está dentro da faixa, de 0 a 256 */
static uint32_t parte(const uvria_Faixa_pixels_15 *f, int32_t i)
{
    int32_t a = f->inicio >> 8, b = f->fim >> 8;
    if (a == b) return 256;
    if (i == a) return 256 - ((uint32_t)f->inicio & 0xff);
    return i == b ? (uint32_t)f->fim & 0xff : 256;
}

/* média de tudo que cai dentro do pixel novo */
static void reduz(const uvria_CXGSTexture *origem, const uvria_CXGSTexture *destino, const uint32_t *de, uint32_t *para, float escala_x, float escala_y, int32_t corte)
{
    int32_t w = origem->largura, h = origem->altura, largura = destino->largura;
    if (uvria_FETU_cabe_reduzir < largura) {
        if (uvria_FETU_colunas_reduzir) uvria_apaga_vetor(uvria_FETU_colunas_reduzir);
        uvria_FETU_colunas_reduzir = uvria_novo_vetor((uint32_t)largura * 16, 0, 0);
        uvria_FETU_cabe_reduzir = largura * 2;
    }
    for (int32_t x = 0; x < largura; ++x) uvria_FETU_colunas_reduzir[x] = faixa(x, escala_x, w, largura);
    for (int32_t y = 0; y < destino->altura; ++y) {
        uvria_Faixa_pixels_15 fy = faixa(y, escala_y, h, destino->altura);
        for (int32_t x = 0; x < largura; ++x) {
            const uvria_Faixa_pixels_15 *fx = &uvria_FETU_colunas_reduzir[x];
            uint32_t soma[4] = { 0, 0, 0, 0 }, total = 0;
            for (int32_t j = fy.inicio >> 8; j <= fy.fim >> 8; ++j)
                for (int32_t i = fx->inicio >> 8; i <= fx->fim >> 8; ++i) {
                    uint32_t cor = de[j * w + i], peso = parte(fx, i) * parte(&fy, j) >> corte;
                    total += peso;
                    for (int32_t c = 0; c < 4; ++c) soma[c] += canal(cor, c) * peso;
                }
            uint32_t cor = 0;       /* guarda: sem peso nenhum, fica transparente */
            for (int32_t c = 0; c < 4 && total; ++c) cor |= soma[c] / total << (8 * c);
            *para++ = cor;
        }
    }
}

/* _Z18FETU_ResizeTextureP11CXGSTextureS0_ @001d6900 : nos trechos mortos a faixa de colunas viria vazia ou ao contrário, e o fim nunca é menor que o começo
*/
void uvria_FETU_ResizeTexture_filtrada(uvria_CXGSTexture *origem, uvria_CXGSTexture *destino)
{
    uint32_t *de = uvria_CXGSTexture_GetPixel(origem, 0, 0), *para = uvria_CXGSTexture_GetPixel(destino, 0, 0);
    if (origem->formato == 2 && destino->formato == 2) {
        copia_16bits(origem, destino, (const uint16_t *)de, (uint16_t *)para);
        return;
    }
    int32_t w = origem->largura, h = origem->altura, w2 = destino->largura, h2 = destino->altura;
    if (w == w2 * 2 && h == h2 * 2) reduz_metade(origem, destino, de, para);
    else {
        /* quantos bits cortar dos pesos para a soma caber em 32 */
        float area = ((float)w / (float)w2 + 1.0f) * ((float)h / (float)h2 + 1.0f) * 256.0f * 256.0f * 256.0f / 4294967296.0f;
        int32_t corte = area > 1.0f ? (int32_t)ceilf(logf(area) / logf(2.0f)) : 0;
        if (corte > 15) corte = 15;
        float escala_x = (float)(w * 256) / (float)w2, escala_y = (float)(h * 256) / (float)h2;
        if (w < w2 && h < h2) amplia(origem, destino, de, para, escala_x, escala_y, corte);
        else reduz(origem, destino, de, para, escala_x, escala_y, corte);
    }
    if (uvria_FETU_colunas_ampliar) {
        uvria_apaga_vetor(uvria_FETU_colunas_ampliar);
        uvria_FETU_colunas_ampliar = NULL;
        uvria_FETU_cabe_ampliar = 0;
    }
    if (uvria_FETU_colunas_reduzir) {
        uvria_apaga_vetor(uvria_FETU_colunas_reduzir);
        uvria_FETU_colunas_reduzir = NULL;
        uvria_FETU_cabe_reduzir = 0;
    }
}
