/* Montador de shaders: estruturas e as peças que os dois textos usam. */
#ifndef UVRIA_CXGSSHADERBUILDER_3_H
#define UVRIA_CXGSSHADERBUILDER_3_H
#include "uvria_fts15_tipos.h"
enum { UVRIA_GLSL = 1, UVRIA_MAX_PARAMETROS = 128, UVRIA_PARAMETROS_POR_PARTE = 8,
       UVRIA_VTX_ENTRADA = 0x20, UVRIA_VTX_RASCUNHO = 0x40, UVRIA_VTX_SAIDA = 0x80, UVRIA_PIX_RASCUNHO = 1 };
typedef struct {
    char nome[0x64];
    const char *comum_vertice, *comum_pixel, *codigo_vertice, *codigo_pixel;
} uvria_PedacoShader_3;
UVRIA_LAYOUT32(uvria_PedacoShader_3, codigo_pixel, 0x70);
typedef struct {
    const char *tipo, *nome;
    uintptr_t desconhecido_08;
    uint8_t em_vertice, em_pixel, atributo, desconhecido_0f;
} uvria_ParametroShader_3;
UVRIA_TAMANHO32(uvria_ParametroShader_3, 0x10);
/* A lista de parâmetros vai em partes de oito, uma atrás da outra. */
typedef struct { uvria_ParametroShader_3 itens[UVRIA_PARAMETROS_POR_PARTE]; } uvria_ParteParametros_3;
typedef struct { uvria_ParteParametros_3 partes[UVRIA_MAX_PARAMETROS / UVRIA_PARAMETROS_POR_PARTE]; } uvria_ParametrosShader_3;
typedef struct {
    const uvria_PedacoShader_3 *const *pedacos;
    int32_t total;
    bool opcao;
    int32_t linguagem;
    void *relatar, *contexto;
    bool erro;
} uvria_MontadorShader_3;
UVRIA_LAYOUT32(uvria_MontadorShader_3, erro, 0x18);

static inline char *fim(char *texto) { return texto + strlen(texto); }
static inline const uvria_ParametroShader_3 *parametro(const uvria_ParametrosShader_3 *p, int32_t i)
{
    return &p->partes[i / UVRIA_PARAMETROS_POR_PARTE].itens[i % UVRIA_PARAMETROS_POR_PARTE];
}
static inline void lista_rascunho(char *saida, const uvria_ParametroShader_3 *p) { sprintf(fim(saida), "\t%s\t%s;\n", p->tipo, p->nome); }

/* Um pedaço de código entre chaves, com o nome dele em cima. Pedaço vazio não entra. */
static inline char *poe_codigo(char *saida, const char *titulo, const char *nome, const char *codigo)
{
    if (!*codigo) return saida;
    sprintf(saida, titulo, nome);
    strcat(saida, codigo);
    strcat(saida, "\n\t}\n");
    return fim(saida);
}
#endif
