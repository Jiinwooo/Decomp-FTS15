/* Área de desenho fora da tela: textura ou buffer de profundidade. */
#include "uvria_CXGSRenderBuffer_3.h"
enum { UVRIA_GL_TEXTURA = 0xde1, UVRIA_GL_RGB = 0x1907, UVRIA_GL_RGBA = 0x1908, UVRIA_GL_PROFUNDIDADE = 0x1902, UVRIA_GL_BYTE = 0x1401, UVRIA_GL_CURTO = 0x1403,
       UVRIA_GL_4444 = 0x8033, UVRIA_GL_5551 = 0x8034, UVRIA_GL_565 = 0x8363, UVRIA_GL_PROFUNDIDADE16 = 0x81a5,
       UVRIA_GL_REPETE = 0x2901, UVRIA_GL_PRENDE = 0x812f, UVRIA_GL_LINEAR = 0x2601, UVRIA_GL_RENDERBUFFER = 0x8d41 };
UVRIA_JOGO(glGenRenderbuffers) extern void uvria_glGenRenderbuffers(int32_t quantos, uint32_t *nomes);
UVRIA_JOGO(glBindRenderbuffer) extern void uvria_glBindRenderbuffer(uint32_t alvo, uint32_t nome);
UVRIA_JOGO(glRenderbufferStorage) extern void uvria_glRenderbufferStorage(uint32_t alvo, uint32_t formato, int32_t largura, int32_t altura);
UVRIA_JOGO(glGenTextures) extern void uvria_glGenTextures(int32_t quantas, uint32_t *nomes);
UVRIA_JOGO(glActiveTexture) extern void uvria_glActiveTexture(uint32_t unidade);
UVRIA_JOGO(glBindTexture) extern void uvria_glBindTexture(uint32_t alvo, uint32_t nome);
UVRIA_JOGO(glTexParameteri) extern void uvria_glTexParameteri(uint32_t alvo, uint32_t qual, int32_t valor);
UVRIA_JOGO(glTexImage2D) extern void uvria_glTexImage2D(uint32_t alvo, int32_t nivel, int32_t interno, int32_t largura, int32_t altura, int32_t borda, uint32_t formato, uint32_t tipo, const void *dados);
UVRIA_JOGO(glFlush) extern void uvria_glFlush(void);
UVRIA_JOGO(s_iActiveTexture) extern int32_t uvria_unidade_ativa;
UVRIA_JOGO(s_uTextureBindings) extern uint32_t uvria_texturas_ligadas[8];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN11CXGSTextureC1Ev) extern uvria_TexturaBuffer_3 *uvria_CXGSTexture_cria(uvria_TexturaBuffer_3 *este);
UVRIA_JOGO(_ZN11CXGSTexture12SetMinFilterE17EXGSTex_MinFilter) extern void uvria_CXGSTexture_SetMinFilter(uvria_TexturaBuffer_3 *este, int32_t filtro);
UVRIA_JOGO(_ZN11CXGSTexture12SetMagFilterE17EXGSTex_MagFilter) extern void uvria_CXGSTexture_SetMagFilter(uvria_TexturaBuffer_3 *este, int32_t filtro);
UVRIA_JOGO(_ZN11CXGSTexture13ResetAllFlagsEi) extern void uvria_CXGSTexture_ResetAllFlags(uvria_TexturaBuffer_3 *este, int32_t marcas);

static inline bool potencia_de_dois(int32_t n) { return ((uint32_t)(n - 1) & (uint32_t)n) == 0; }

/* Formato que não está na lista fica sem memória na placa, como na original. */
static inline void reserva_imagem(int32_t largura, int32_t altura, int32_t formato)
{
    switch (formato) {
    case UVRIA_GL_BYTE: case UVRIA_GL_4444: case UVRIA_GL_5551:
        uvria_glTexImage2D(UVRIA_GL_TEXTURA, 0, UVRIA_GL_RGBA, largura, altura, 0, UVRIA_GL_RGBA, (uint32_t)formato, NULL); break;
    case UVRIA_GL_565:
        uvria_glTexImage2D(UVRIA_GL_TEXTURA, 0, UVRIA_GL_RGB, largura, altura, 0, UVRIA_GL_RGB, UVRIA_GL_565, NULL); break;
    case UVRIA_GL_PROFUNDIDADE16:
        uvria_glTexImage2D(UVRIA_GL_TEXTURA, 0, UVRIA_GL_PROFUNDIDADE, largura, altura, 0, UVRIA_GL_PROFUNDIDADE, UVRIA_GL_CURTO, NULL); break;
    default: break;
    }
}

/* _ZN16CXGSRenderBufferC2Eiibi @0039e618
*/
uvria_BufferRender_3 *uvria_CXGSRenderBuffer_cria(uvria_BufferRender_3 *este, int32_t largura, int32_t altura, bool so_buffer, int32_t formato)
{
    este->largura = largura;
    este->altura = altura;
    este->so_buffer = so_buffer;
    este->textura = NULL;
    este->formato = formato;
    if (so_buffer) {
        uvria_glGenRenderbuffers(1, &este->id_buffer);
        uvria_glBindRenderbuffer(UVRIA_GL_RENDERBUFFER, este->id_buffer);
        uvria_glRenderbufferStorage(UVRIA_GL_RENDERBUFFER, (uint32_t)formato, largura, altura);
        uvria_glFlush();
        return este;
    }
    uvria_glGenTextures(1, &este->id_textura);
    if (uvria_unidade_ativa) {
        uvria_glActiveTexture(0x84c0);
        uvria_unidade_ativa = 0;
    }
    uvria_glBindTexture(UVRIA_GL_TEXTURA, este->id_textura);
    uvria_texturas_ligadas[0] = este->id_textura;
    const int32_t borda = potencia_de_dois(largura) && potencia_de_dois(altura) ? UVRIA_GL_REPETE : UVRIA_GL_PRENDE;
    uvria_glTexParameteri(UVRIA_GL_TEXTURA, 0x2802, borda);
    uvria_glTexParameteri(UVRIA_GL_TEXTURA, 0x2803, borda);
    uvria_glTexParameteri(UVRIA_GL_TEXTURA, 0x2801, UVRIA_GL_LINEAR);
    uvria_glTexParameteri(UVRIA_GL_TEXTURA, 0x2800, UVRIA_GL_LINEAR);
    reserva_imagem(largura, altura, formato);

    uvria_TexturaBuffer_3 *t = uvria_CXGSTexture_cria(uvria_novo(sizeof *t, 0, 0));
    este->textura = t;
    t->largura_real = (float)largura;
    t->altura_real = (float)altura;
    t->largura = (uint16_t)(int32_t)t->largura_real;
    t->altura = (uint16_t)(int32_t)t->altura_real;
    t->niveis = 1;
    t->formato = formato;
    t->formato_paleta = t->bytes_paleta = 0;
    t->estado = 0;
    t->dados = t->paleta = NULL;
    t->id = este->id_textura;
    t->desconhecido_30 = t->desconhecido_34 = 0;
    uvria_CXGSTexture_SetMinFilter(t, 1);
    uvria_CXGSTexture_SetMagFilter(este->textura, 1);
    uvria_CXGSTexture_ResetAllFlags(este->textura, 0x10);
    uvria_glFlush();
    return este;
}
