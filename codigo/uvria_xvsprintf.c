/* O printf de 16 bits do motor: separa cada especificador, formata com o sprintf comum e alarga o resultado. */
#include "uvria_fts15_tipos.h"
#include <stdarg.h>
typedef struct {char formato[32];int tipo,modificador;uint8_t espaco,sinal,esquerda,alternativo,zero,d2d[3];int largura,precisao;} uvria_TPrintfSpec_3;
UVRIA_TAMANHO_FIXO(uvria_TPrintfSpec_3,0x38);
UVRIA_JOGO(_Z10parse_specPKwP11TPrintfSpec) extern int uvria_parse_spec_w(const uvria_letra *formato,uvria_TPrintfSpec_3 *e);
UVRIA_JOGO(_Z10parse_specPKcP11TPrintfSpec) extern int uvria_parse_spec_c(const char *formato,uvria_TPrintfSpec_3 *e);
UVRIA_JOGO(sprintf) extern int uvria_sprintf(char *destino,const char *formato,...);
enum { UVRIA_FMT_INTEIRO = 0, UVRIA_FMT_LETRA_C = 1, UVRIA_FMT_LETRA = 2, UVRIA_FMT_REAL = 3, UVRIA_FMT_TEXTO_8 = 5, UVRIA_FMT_TEXTO_16 = 6, UVRIA_FMT_PONTEIRO = 7, UVRIA_FMT_PORCENTO = 8 };
enum { UVRIA_LIMITE_TEXTO = 0x1000 };
typedef struct { uvria_letra *destino; uint32_t n, limite; } uvria_Saida16;
typedef struct { va_list va; } uvria_Argumentos;        /* para passar a lista por endereço nas duas ABIs */

static void uvria_poe_letra(uvria_Saida16 *s, uvria_letra c) { s->destino[s->n++] = c; }
static void uvria_poe_8(uvria_Saida16 *s, const char *t)
{
    while (s->n < s->limite && *t) uvria_poe_letra(s, (uint8_t)*t++);
}
static void uvria_poe_16(uvria_Saida16 *s, const uvria_letra *t)
{
    while (s->n < s->limite && *t) uvria_poe_letra(s, *t++);
}
/* escreve um valor; defeito mantido da original: depois do ponteiro (%p) ela ainda consome e escreve um caractere */
static void uvria_poe_valor(uvria_Saida16 *s, const uvria_TPrintfSpec_3 *e, uvria_Argumentos *a)
{
    char texto[UVRIA_LIMITE_TEXTO + 4];
    switch (e->tipo) {
    case UVRIA_FMT_INTEIRO:
        uvria_sprintf(texto, e->formato, va_arg(a->va, int32_t));
        uvria_poe_8(s, texto);
        break;
    case UVRIA_FMT_REAL:
        uvria_sprintf(texto, e->formato, va_arg(a->va, double));
        uvria_poe_8(s, texto);
        break;
    case UVRIA_FMT_TEXTO_8: uvria_poe_8(s, va_arg(a->va, const char *)); break;
    case UVRIA_FMT_TEXTO_16: uvria_poe_16(s, va_arg(a->va, const uvria_letra *)); break;
    case UVRIA_FMT_PONTEIRO:
        uvria_sprintf(texto, e->formato, va_arg(a->va, void *));
        uvria_poe_8(s, texto);
        uvria_poe_letra(s, (uvria_letra)va_arg(a->va, int32_t));
        break;
    case UVRIA_FMT_LETRA_C: case UVRIA_FMT_LETRA: uvria_poe_letra(s, (uvria_letra)va_arg(a->va, int32_t)); break;
    case UVRIA_FMT_PORCENTO: uvria_poe_letra(s, '%'); break;
    default: break;
    }
}
static int uvria_formata_16(uvria_Saida16 *s, const uvria_letra *formato, uvria_Argumentos *a)
{
    while (*formato && s->n < s->limite) {
        uvria_letra c = *formato++;
        uvria_TPrintfSpec_3 e;
        if (c != '%') uvria_poe_letra(s, c);
        else {
            formato += uvria_parse_spec_w(formato, &e);
            uvria_poe_valor(s, &e, a);
        }
    }
    s->destino[s->n] = 0;
    return (int)s->n;
}

/* O dublê de parse_spec entrega um único especificador a sprintf, não o formato
 * inteiro (que consumiria argumentos inexistentes). Cada linha de 29 bytes
 * avança 32 % 29 = 3 posições por chamada: %d, %g ou %x (endereço em hex).
 * As sequências acompanham e.tipo nas três provas. */
/* _Z9xvsprintfPwPKcSt9__va_list @003b8588
*/
int uvria_xvsprintf_c(uvria_letra *destino, const char *formato, va_list va)
{
    uvria_Saida16 s = { destino, 0, UINT32_MAX };
    uvria_Argumentos a;
    va_copy(a.va, va);
    while (*formato) {
        char c = *formato++;
        uvria_TPrintfSpec_3 e;
        if (c != '%') uvria_poe_letra(&s, (uint8_t)c);
        else {
            formato += uvria_parse_spec_c(formato, &e);
            uvria_poe_valor(&s, &e, &a);
        }
    }
    va_end(a.va);
    destino[s.n] = 0;
    return (int)s.n;
}

/* _Z9xvsprintfPwPKwSt9__va_list @003b87dc
*/
int uvria_xvsprintf(uvria_letra *destino, const uvria_letra *formato, va_list va)
{
    uvria_Saida16 s = { destino, 0, UINT32_MAX };
    uvria_Argumentos a;
    va_copy(a.va, va);
    int n = uvria_formata_16(&s, formato, &a);
    va_end(a.va);
    return n;
}

/* _Z10xvsnprintfPwjPKwSt9__va_list @003b8a90 : cabem no máximo 4095 letras, mesmo que o destino seja maior
*/
int uvria_xvsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, va_list va)
{
    uvria_Saida16 s = { destino, 0, cabe > UVRIA_LIMITE_TEXTO ? UVRIA_LIMITE_TEXTO - 1 : cabe - 1 };
    uvria_Argumentos a;
    va_copy(a.va, va);
    int n = uvria_formata_16(&s, formato, &a);
    va_end(a.va);
    return n;
}
