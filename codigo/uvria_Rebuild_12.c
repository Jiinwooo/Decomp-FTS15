/* Manda a textura para a placa de vídeo e gera os níveis menores dela. */
#include "uvria_fts15_tipos.h"

/* A mesma textura de uvria_Imagem_12.h, com os pontos contados em blocos de 8 bytes. */
typedef struct {
    uint16_t largura, sobra_x, altura, sobra_y;
    float largura_real, altura_real;
    int32_t niveis, formato;
    uint8_t desconhecido_18[8], estado;
    uint64_t *dados;
    uint8_t desconhecido_28[4 + UVRIA_PONTEIROS(1)];
    uint32_t nome;
    uint8_t desconhecido_30[8];
    uint32_t marcas;
    int32_t minimo, maximo;
} uvria_TexturaPlaca_12;
UVRIA_LAYOUT32(uvria_TexturaPlaca_12, dados, 0x24);
UVRIA_LAYOUT32(uvria_TexturaPlaca_12, nome, 0x2c);
UVRIA_TAMANHO32(uvria_TexturaPlaca_12, 0x44);

UVRIA_JOGO(s_uTextureBindings) extern uint32_t uvria_texturas_ligadas[8];
UVRIA_JOGO(s_iActiveTexture) extern int32_t uvria_unidade_ativa;
UVRIA_JOGO(_Z35XGSGraphics_Android_GetNoMipMappingv) extern uint8_t uvria_XGSGraphics_Android_GetNoMipMapping(void);
UVRIA_JOGO(_ZN11CXGSTexture19ApplyTexAddressModeEv) extern void uvria_CXGSTexture_ApplyTexAddressMode(uvria_TexturaPlaca_12 *este);
UVRIA_JOGO(_ZN11CXGSTexture20FreeLocalTextureDataEv) extern void uvria_CXGSTexture_FreeLocalTextureData(uvria_TexturaPlaca_12 *este);
UVRIA_JOGO(_ZN11CXGSTexture8AddFlagsEi) extern void uvria_CXGSTexture_AddFlags(uvria_TexturaPlaca_12 *este, int32_t novas);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(glActiveTexture) extern void uvria_glActiveTexture(uint32_t unidade);
UVRIA_JOGO(glBindTexture) extern void uvria_glBindTexture(uint32_t alvo, uint32_t textura);
UVRIA_JOGO(glCompressedTexImage2D) extern void uvria_glCompressedTexImage2D(uint32_t alvo, int32_t nivel, uint32_t formato, int32_t largura, int32_t altura, int32_t borda, int32_t bytes, const void *dados);
UVRIA_JOGO(glDeleteTextures) extern void uvria_glDeleteTextures(int32_t total, const uint32_t *texturas);
UVRIA_JOGO(glFlush) extern void uvria_glFlush(void);
UVRIA_JOGO(glGenTextures) extern void uvria_glGenTextures(int32_t total, uint32_t *texturas);
UVRIA_JOGO(glGenerateMipmap) extern void uvria_glGenerateMipmap(uint32_t alvo);
UVRIA_JOGO(glPixelStorei) extern void uvria_glPixelStorei(uint32_t nome, int32_t valor);
UVRIA_JOGO(glTexImage2D) extern void uvria_glTexImage2D(uint32_t alvo, int32_t nivel, int32_t interno, int32_t largura, int32_t altura, int32_t borda, uint32_t formato, uint32_t tipo, const void *dados);

enum { UVRIA_TEXTURA_2D_12 = 0xde1, UVRIA_TIPO_BYTE_12 = 0x1401, UVRIA_MAIOR_SEM_NIVEIS_12 = 0x40 };
enum { UVRIA_SEM_NIVEIS_12, UVRIA_NIVEIS_PRONTOS_12, UVRIA_GERA_NIVEIS_12 };

typedef struct { uint32_t tipo, canais; int32_t bytes; bool comprimida; } uvria_FormatoGl_12;
static const uvria_FormatoGl_12 uvria_formatos_gl_12[18] = {
    [0] = {0x8363, 0x1907, 2, false}, [1] = {0x8034, 0x1908, 2, false}, [2] = {0x8033, 0x1908, 2, false},
    [3] = {UVRIA_TIPO_BYTE_12, 0x1908, 4, false}, [11] = {UVRIA_TIPO_BYTE_12, 0x1907, 4, false},
    [12] = {UVRIA_TIPO_BYTE_12, 0x1909, 1, false}, [13] = {UVRIA_TIPO_BYTE_12, 0x190a, 2, false},
    [14] = {0x8c01, 0x1907, 2, true}, [15] = {0x8c03, 0x1907, 2, true}, [16] = {0x8c00, 0x1907, 4, true}, [17] = {0x8c02, 0x1907, 4, true},
};
/* Onde fica cada canal nos três formatos de 16 bits. */
typedef struct { uint8_t inicio, bits; } uvria_Canal_12;
static const uvria_Canal_12 uvria_canais_16_12[3][4] = {
    {{11, 5}, {5, 6}, {0, 5}, {0, 0}}, {{11, 5}, {6, 5}, {1, 5}, {0, 1}}, {{12, 4}, {8, 4}, {4, 4}, {0, 4}},
};

static int32_t metade(int32_t lado) { return lado >> 1 > 1 ? lado >> 1 : 1; }

static int32_t total_de_niveis(int32_t largura, int32_t altura)
{
    int32_t total = 1;
    for (int32_t maior = largura > altura ? largura : altura; maior > 1; maior >>= 1) ++total;
    return total;
}

static int32_t como_gera(const uvria_TexturaPlaca_12 *t)
{
    if (t->estado) return t->niveis > 1 ? UVRIA_GERA_NIVEIS_12 : UVRIA_SEM_NIVEIS_12;
    if (t->niveis == 1) return UVRIA_SEM_NIVEIS_12;
    return t->niveis == total_de_niveis(t->largura, t->altura) ? UVRIA_NIVEIS_PRONTOS_12 : UVRIA_GERA_NIVEIS_12;
}

static void troca_nome(uvria_TexturaPlaca_12 *t)
{
    uint32_t nome = t->nome;
    if (nome) {
        for (int i = 0; i < 8; ++i)
            if (uvria_texturas_ligadas[i] == nome) uvria_texturas_ligadas[i] = 0;
        uvria_glDeleteTextures(1, &nome);
        t->nome = 0;
    }
    uvria_glGenTextures(1, &nome);
    t->nome = nome;
    if (uvria_unidade_ativa) {
        uvria_glActiveTexture(0x84c0);
        uvria_unidade_ativa = 0;
    }
    uvria_glBindTexture(UVRIA_TEXTURA_2D_12, t->nome);
    uvria_texturas_ligadas[0] = t->nome;
    uvria_CXGSTexture_ApplyTexAddressMode(t);
}

/* Envia um nível e devolve quantos bytes ele ocupa. */
static int32_t envia_nivel(const uvria_FormatoGl_12 *f, int32_t formato, int32_t nivel, int32_t largura, int32_t altura, const uint8_t *dados)
{
    if (!f->comprimida) {
        uvria_glTexImage2D(UVRIA_TEXTURA_2D_12, nivel, (int32_t)f->canais, largura, altura, 0, f->canais, f->tipo, dados);
        return largura * f->bytes * altura;
    }
    const int32_t linha = formato == 16 || formato == 17 ? (largura > 8 ? largura * 4 : 32) : (largura > 16 ? largura * 2 : 32);
    const int32_t bytes = (int32_t)(((uint32_t)(linha * (altura > 8 ? altura : 8)) + 7) >> 3);
    uvria_glCompressedTexImage2D(UVRIA_TEXTURA_2D_12, nivel, f->tipo, largura, altura, 0, bytes, dados);
    return bytes;
}

static uint16_t mistura_16(const uvria_Canal_12 canais[4], uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t cor = 0;
    for (int i = 0; i < 4; ++i) {
        const uint32_t inicio = canais[i].inicio, mascara = (1u << canais[i].bits) - 1;
        const uint32_t soma = (a >> inicio & mascara) + (b >> inicio & mascara) + (c >> inicio & mascara) + (d >> inicio & mascara);
        cor |= (soma + 2) >> 2 << inicio;
    }
    return (uint16_t)cor;
}

typedef struct { int32_t largura, altura; } uvria_Medida_12;

/* Cada ponto novo é a média de quatro. Lado que já tem um ponto só repete o mesmo. */
static void reduz(uint8_t *destino, uvria_Medida_12 novo, const uint8_t *origem, uvria_Medida_12 velho, int32_t formato, int32_t bytes)
{
    const int32_t ao_lado = velho.largura > 1 ? 1 : 0, abaixo = velho.altura > 1 ? velho.largura : 0;
    const uint16_t *origem_16 = (const void *)origem;
    uint16_t *destino_16 = (void *)destino;
    for (int32_t y = 0; y < novo.altura; ++y) {
        for (int32_t x = 0; x < novo.largura; ++x) {
            const int32_t p = y * (velho.largura + abaixo) + x * (1 + ao_lado), q = y * novo.largura + x;
            if (formato < 3) {
                destino_16[q] = mistura_16(uvria_canais_16_12[formato], origem_16[p], origem_16[p + ao_lado], origem_16[p + abaixo], origem_16[p + abaixo + ao_lado]);
                continue;
            }
            for (int32_t c = 0; c < bytes; ++c)
                destino[q * bytes + c] = (uint8_t)((origem[p * bytes + c] + origem[(p + ao_lado) * bytes + c] + origem[(p + abaixo) * bytes + c] + origem[(p + abaixo + ao_lado) * bytes + c] + 2) >> 2);
        }
    }
}

/* Dois blocos se revezam: um guarda o nível de onde sai o próximo. */
static void gera_niveis(const uvria_TexturaPlaca_12 *t, const uvria_FormatoGl_12 *f, uvria_Medida_12 novo)
{
    const int32_t primeiro = novo.largura * f->bytes * novo.altura, segundo = metade(novo.largura) * f->bytes * metade(novo.altura);
    uint8_t *bloco = uvria_novo_vetor((uint32_t)(primeiro + segundo), 0, 0);
    if (!bloco) return;
    uvria_Medida_12 velho = {t->largura, t->altura};
    const uint8_t *origem = (const void *)t->dados;
    for (int32_t nivel = 1;; ++nivel) {
        uint8_t *destino = nivel & 1 ? bloco : &bloco[primeiro];
        reduz(destino, novo, origem, velho, t->formato, f->bytes);
        uvria_glTexImage2D(UVRIA_TEXTURA_2D_12, nivel, (int32_t)f->canais, novo.largura, novo.altura, 0, f->canais, f->tipo, destino);
        if (novo.largura == 1 && novo.altura == 1) break;
        velho = novo;
        origem = destino;
        novo = (uvria_Medida_12){metade(velho.largura), metade(velho.altura)};
    }
    uvria_apaga_vetor(bloco);
}

/* _Z21RebuildMipMaps_IPhoneP11CXGSTexture20EXGSTex_MipGenFilter @003a98d4 : guarda: falta de memória para gerar os níveis
 * Trechos mortos: a largura reduzida nunca é menor que 1 e sempre há ao menos um nível para enviar, então os desvios de laço vazio não acontecem.
*/
void uvria_RebuildMipMaps_IPhone(uvria_TexturaPlaca_12 *este, int32_t filtro)
{
    (void)filtro;
    if (este->marcas & 4 || (!este->estado && este->nome) || (uint32_t)este->formato >= 18) return;
    const int32_t formato = este->formato;
    const uvria_FormatoGl_12 *f = &uvria_formatos_gl_12[formato];
    if (!f->bytes) return;
    troca_nome(este);
    const int32_t niveis = este->niveis;
    int32_t modo = como_gera(este);
    if (uvria_XGSGraphics_Android_GetNoMipMapping()) este->niveis = 1;
    uvria_CXGSTexture_AddFlags(este, 0x10);
    uvria_glPixelStorei(0xcf5, 1);
    const uint8_t *dados = (const void *)este->dados;
    int32_t enviar = modo == UVRIA_NIVEIS_PRONTOS_12 ? este->niveis : 1;
    uvria_Medida_12 m = {este->largura, este->altura};
    if (uvria_XGSGraphics_Android_GetNoMipMapping()) {
        /* Aparelho sem níveis: pula os maiores até a largura caber em 64. */
        for (int32_t resta = niveis; modo != UVRIA_GERA_NIVEIS_12 && resta >= 2 && m.largura > UVRIA_MAIOR_SEM_NIVEIS_12; --resta) {
            dados = &dados[m.largura * f->bytes * m.altura];
            m = (uvria_Medida_12){metade(m.largura), metade(m.altura)};
            if (enviar > 1) --enviar;
        }
        modo = UVRIA_SEM_NIVEIS_12;
    }
    for (int32_t nivel = 0; nivel < enviar; ++nivel) {
        dados = &dados[envia_nivel(f, este->formato, nivel, m.largura, m.altura, dados)];
        m = (uvria_Medida_12){metade(m.largura), metade(m.altura)};
    }
    if (modo == UVRIA_GERA_NIVEIS_12) {
        if (f->comprimida) uvria_glGenerateMipmap(UVRIA_TEXTURA_2D_12);
        else gera_niveis(este, f, m);
    }
    este->estado = 0;
    if (!(este->marcas & 8)) uvria_CXGSTexture_FreeLocalTextureData(este);
    uvria_glFlush();
}
