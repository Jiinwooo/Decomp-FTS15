/* Bandeiras escritas no roteiro, separadas por "|" (EFLAGS_FOUNTAINS e as outras). */
#ifndef UVRIA_NISBANDEIRAS_H
#define UVRIA_NISBANDEIRAS_H
#include "uvria_fts15_tipos.h"
typedef struct { char nome[0x100]; uint32_t valor; } uvria_TSceneFlagsInfo;
UVRIA_TAMANHO_FIXO(uvria_TSceneFlagsInfo, 0x104);
enum { UVRIA_BANDEIRAS_NIS = 7 };
/* defeito da original: da segunda palavra em diante a primeira letra não é comparada, e um começo de nome já serve. */
static inline bool uvria_tem_bandeira(const char *texto, const char *nome)
{
    const char *t = texto, *n = nome;
    for (;;) {
        if (*n != *t || !*t) {
            if (!*t || *t == '|') return true;
            while (*t && *t != '|') t++;
            if (!*t || !t[1]) return false;     /* guarda: barra no fim do texto */
            t++;
            n = nome;
        }
        n++;
        t++;
    }
}
static inline uint32_t uvria_le_bandeiras(const char *texto, const uvria_TSceneFlagsInfo *tabela)
{
    uint32_t todas = 0;
    for (int i = 0; i < UVRIA_BANDEIRAS_NIS; i++) if (uvria_tem_bandeira(texto, tabela[i].nome)) todas |= tabela[i].valor;
    return todas;
}
#endif
