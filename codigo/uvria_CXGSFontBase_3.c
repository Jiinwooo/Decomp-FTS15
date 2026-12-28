/* Medida e arrumação de um texto: espaços, quebras de linha, hífen e alinhamento. */
#include "uvria_CXGSFont2D_3.h"
UVRIA_JOGO(_ZN12CXGSFontBase9CharIndexEw) extern uint32_t uvria_CXGSFontBase_CharIndex(uvria_Fonte_3 *este, uvria_letra letra);

typedef enum { LETRA_FIM, LETRA_NORMAL, LETRA_NOVA_LINHA, LETRA_INVISIVEL } uvria_TipoLetra_3;

/* 0x200b a 0x200d não aparecem; "%%" vale um só; ¡ e ¿ somem quando a fonte não tem o desenho. */
static inline uvria_TipoLetra_3 classifica(const uvria_Fonte_3 *fonte, uvria_letra c, uvria_letra seguinte)
{
    if (c == 0) return LETRA_FIM;
    if (c == '\n') return LETRA_NOVA_LINHA;
    if (c == ' ' || c == 0xa0 || (c >= 0x200b && c <= 0x200d)) return LETRA_INVISIVEL;
    if (c == '%' && seguinte == '%') return LETRA_INVISIVEL;
    if (c == 0xa1 && !fonte->tem_exclamacao) return LETRA_INVISIVEL;
    if (c == 0xbf && !fonte->tem_interrogacao) return LETRA_INVISIVEL;
    return LETRA_NORMAL;
}

static inline void invisivel(uvria_LugarLetra_3 *lugar, uvria_letra c, float espaco)
{
    if (lugar->marcas & UVRIA_INICIO_DE_LINHA || c == '%') return;
    if (c == ' ' || c == 0xa0) lugar->x += espaco;
    if (c != 0xa0) lugar->marcas |= UVRIA_PODE_QUEBRAR;
}

/* As letras japonesas e chinesas podem quebrar em qualquer ponto; o traço longo (0x30fc) não. */
static inline bool quebra_livre(uvria_letra c)
{
    if ((uint16_t)(c - 0x3040) <= 0xbf) return c != 0x30fc;
    return (uint16_t)(c - 0x4e00) <= 0x51bf;
}

static inline void poe_letra(uvria_Fonte_3 *fonte, const uvria_Texto_3 *texto, uvria_LugarLetra_3 *lugar, uvria_letra c)
{
    lugar->glifo = fonte->vt->glifo(fonte, uvria_CXGSFontBase_CharIndex(fonte, c));
    if (quebra_livre(c)) lugar->marcas |= UVRIA_PODE_QUEBRAR;
    if (fonte->kerning->funcao && !(lugar->marcas & (UVRIA_INICIO_DE_LINHA | UVRIA_PODE_QUEBRAR)))
        lugar->x += (float)fonte->kerning->funcao(lugar[-1].glifo->letra, lugar->glifo->letra) * texto->escala_x;
}

static inline float fim_da_letra(const uvria_Texto_3 *texto, const uvria_LugarLetra_3 *lugar)
{
    return lugar->x + lugar->glifo->largura * texto->escala_x;
}

static inline float maior(float a, float b) { return a > b ? a : b; }

/* Procura para trás onde a palavra (ou, no modo 4, a linha) começa. */
static inline int comeco(const uvria_LugarLetra_3 *letras, int n, int quebra)
{
    int parada = quebra == 4 ? UVRIA_INICIO_DE_LINHA : UVRIA_INICIO_DE_LINHA | UVRIA_PODE_QUEBRAR;
    while (!(letras[n].marcas & parada)) n--;
    return n;
}

/* _ZN12CXGSFontBase17GetTextDimensionsEP10TXGSStringb13EFontWrapTypefPKw @0039710c
 * : 0x39761c só é alcançada por um texto de 3072 letras, que a prova não monta.
 * : defeito da original: quando a linha não cabe e não há onde quebrar, a largura volta 0 ou -1 e a altura fica 0.
*/
uvria_CXGSVector32x2 uvria_CXGSFontBase_GetTextDimensions(uvria_Fonte_3 *este, uvria_Texto_3 *texto, bool sem_limite, int32_t quebra, float largura_maxima, const uvria_LetraTexto_3 *letras)
{
    uvria_CXGSVector32x2 tamanho = {0.0f, 0.0f};
    uvria_LugarLetra_3 *lugar = texto->letras;
    int n = 0;
    lugar->x = 0.0f;
    lugar->y = 0.0f;
    lugar->marcas |= UVRIA_INICIO_DE_LINHA;
    float espaco = (float)este->espaco * texto->escala_x;
    float linha = ((float)este->entrelinha + este->tamanho) * texto->escala_y;
    bool so_largura = quebra != 2 && !sem_limite;
    while (n < UVRIA_MAX_LETRAS) {
        uvria_letra c = (letras++)->valor;
        uvria_TipoLetra_3 tipo = classifica(este, c, c == '%' ? letras->valor : 0);
        lugar = &texto->letras[n];
        if (tipo == LETRA_FIM) break;
        if (tipo == LETRA_INVISIVEL) {
            invisivel(lugar, c, espaco);
            continue;
        }
        if (tipo == LETRA_NOVA_LINHA) {
            if (!(lugar->marcas & UVRIA_INICIO_DE_LINHA)) tamanho.x = maior(tamanho.x, fim_da_letra(texto, lugar - 1));
            lugar->x = 0.0f;
            lugar->y += linha;
            lugar->marcas |= UVRIA_INICIO_DE_LINHA;
            continue;
        }
        poe_letra(este, texto, lugar, c);
        lugar[1].x = lugar->x + texto->escala_x * lugar->glifo->avanco;
        if (!quebra || !(fim_da_letra(texto, lugar) > largura_maxima)) {
            lugar[1].y = lugar->y;
            lugar[1].marcas &= (uint8_t)~(UVRIA_INICIO_DE_LINHA | UVRIA_PODE_QUEBRAR);
            n++;
            continue;
        }
        if (so_largura) {
            tamanho.x = largura_maxima;
            return tamanho;
        }
        if (quebra == 1) return (uvria_CXGSVector32x2){largura_maxima, linha};
        if (quebra < 2 || quebra > 4) continue;

        int corte = comeco(texto->letras, n, quebra);
        if (texto->letras[corte].marcas & UVRIA_INICIO_DE_LINHA) {
            if (quebra == 2) {
                tamanho.x = -1.0f;
                return tamanho;
            }
            if (quebra == 3) {
                /* A palavra ocupa a linha toda: recua até caber um hífen. */
                const uvria_Glifo_3 *hifen = este->vt->glifo(este, uvria_CXGSFontBase_CharIndex(este, '-'));
                float largura = texto->escala_x * hifen->largura;
                while (!(lugar->marcas & UVRIA_INICIO_DE_LINHA) && lugar->x + largura > largura_maxima) {
                    letras--;
                    n--;
                    lugar--;
                }
                if (lugar->marcas & UVRIA_INICIO_DE_LINHA) {
                    tamanho.x = 0.0f;
                    return tamanho;
                }
                lugar->glifo = hifen;
                letras--;
                n++;
                tamanho.x = maior(tamanho.x, fim_da_letra(texto, lugar));
                lugar[1].x = 0.0f;
                lugar[1].y = lugar->y + linha;
                lugar[1].marcas |= UVRIA_INICIO_DE_LINHA;
            } else {
                corte = n;
            }
        }
        if (corte == 0) {
            tamanho.x = -1.0f;
            return tamanho;
        }
        /* Passa para a linha de baixo tudo que vem depois do corte. */
        lugar = &texto->letras[corte];
        tamanho.x = maior(tamanho.x, fim_da_letra(texto, lugar - 1));
        float recuo = lugar->x;
        lugar->x = recuo - recuo;
        lugar->y = linha + lugar[-1].y;
        lugar->marcas |= UVRIA_INICIO_DE_LINHA;
        for (; corte <= n; corte++, lugar++) {
            lugar[1].x -= recuo;
            lugar[1].y = lugar->y;
        }
        n++;
        lugar->marcas &= (uint8_t)~(UVRIA_INICIO_DE_LINHA | UVRIA_PODE_QUEBRAR);
    }
    lugar = &texto->letras[n];
    if (lugar->marcas & UVRIA_INICIO_DE_LINHA) {
        tamanho.y = lugar->y;
    } else {
        tamanho.x = maior(tamanho.x, fim_da_letra(texto, lugar - 1));
        tamanho.y = linha + lugar->y;
    }
    tamanho.y -= este->tamanho * texto->escala_y;
    return tamanho;
}

/* Alinha a linha que termina nesta letra: 0 à esquerda, 2 no meio, os outros à direita. */
static inline void alinha(const uvria_Texto_3 *texto, uvria_LugarLetra_3 *ultima, float x)
{
    float desvio = 0.0f;
    if (texto->alinhamento) {
        desvio = x - fim_da_letra(texto, ultima);
        if (texto->alinhamento == 2) desvio *= 0.5f;
    }
    for (;; ultima--) {
        ultima->x += desvio;
        if (ultima->marcas & UVRIA_INICIO_DE_LINHA) return;
    }
}

/* _ZN12CXGSFontBase13PrepareStringEP10TXGSStringff13EFontWrapTypeffPKw @003976dc
 * : 0x397d14 é morto: a altura já foi conferida na volta anterior, e daí em diante o y não muda.
*/
void uvria_CXGSFontBase_PrepareString(uvria_Fonte_3 *este, uvria_Texto_3 *texto, float x, float y, int32_t quebra, float largura, float altura, const uvria_LetraTexto_3 *letras)
{
    uvria_LugarLetra_3 *lugar = texto->letras;
    int n = 0;
    lugar->x = x;
    lugar->y = y;
    lugar->marcas |= UVRIA_INICIO_DE_LINHA;
    float direita = x + largura, embaixo = y + altura;
    float espaco = (float)este->espaco * texto->escala_x;
    float linha = ((float)este->entrelinha + este->tamanho) * texto->escala_y;
    for (;;) {
        uvria_letra c = (letras++)->valor;
        uvria_TipoLetra_3 tipo = classifica(este, c, c == '%' ? letras->valor : 0);
        lugar = &texto->letras[n];
        if (tipo == LETRA_FIM) break;
        if (tipo == LETRA_INVISIVEL) {
            invisivel(lugar, c, espaco);
        } else if (tipo == LETRA_NOVA_LINHA) {
            if (!(lugar->marcas & UVRIA_INICIO_DE_LINHA)) alinha(texto, lugar - 1, x);
            lugar->x = x;
            lugar->y += linha;
            lugar->marcas |= UVRIA_INICIO_DE_LINHA;
        } else {
            poe_letra(este, texto, lugar, c);
            lugar[1].x = texto->escala_x * lugar->glifo->avanco + lugar->x;
            if (!quebra || !(fim_da_letra(texto, lugar) > direita)) {
                lugar[1].y = lugar->y;
                lugar[1].marcas &= (uint8_t)~(UVRIA_INICIO_DE_LINHA | UVRIA_PODE_QUEBRAR);
                n++;
            } else if (quebra == 1) {
                break;
            } else if (quebra >= 2 && quebra <= 4) {
                int corte = comeco(texto->letras, n, quebra);
                if (texto->letras[corte].marcas & UVRIA_INICIO_DE_LINHA) {
                    corte = quebra == 4 ? n : 0;
                    if (quebra == 3) {
                        /* A palavra ocupa a linha toda: recua até caber um hífen e continua embaixo. */
                        const uvria_Glifo_3 *hifen = este->vt->glifo(este, uvria_CXGSFontBase_CharIndex(este, '-'));
                        float tamanho = texto->escala_x * hifen->largura;
                        while (!(lugar->marcas & UVRIA_INICIO_DE_LINHA) && lugar->x + tamanho > direita) {
                            letras--;
                            n--;
                            lugar--;
                        }
                        if (!(lugar->marcas & UVRIA_INICIO_DE_LINHA)) {
                            lugar->glifo = hifen;
                            alinha(texto, lugar, x);
                            letras--;
                            n++;
                            lugar[1].x = x;
                            lugar[1].y = linha + lugar->y;
                            lugar[1].marcas |= UVRIA_INICIO_DE_LINHA;
                        }
                    }
                }
                if (corte) {
                    lugar = &texto->letras[corte];
                    alinha(texto, lugar - 1, x);
                    float desvio = x - lugar->x;
                    lugar->x += desvio;
                    lugar->y = linha + lugar[-1].y;
                    lugar->marcas |= UVRIA_INICIO_DE_LINHA;
                    for (; corte <= n; corte++, lugar++) {
                        lugar[1].x = desvio + lugar[1].x;
                        lugar[1].y = lugar->y;
                    }
                    n++;
                    lugar->marcas &= (uint8_t)~(UVRIA_INICIO_DE_LINHA | UVRIA_PODE_QUEBRAR);
                }
            }
        }
        if (n >= UVRIA_MAX_LETRAS) break;
        if (!quebra) continue;
        lugar = &texto->letras[n];
        float fim = lugar->marcas & UVRIA_INICIO_DE_LINHA ? lugar->y : linha + lugar->y;
        if (!(fim > embaixo)) continue;
        /* A linha não cabe na altura: tira ela. */
        if (n == 0) return;
        do n--; while (!(texto->letras[n].marcas & UVRIA_INICIO_DE_LINHA));
        break;
    }
    lugar = &texto->letras[n];
    if (!(lugar->marcas & UVRIA_INICIO_DE_LINHA)) {
        if (quebra && linha + lugar->y > embaixo) do n--; while (!(texto->letras[n].marcas & UVRIA_INICIO_DE_LINHA));
        else alinha(texto, lugar - 1, x);
    }
    texto->letras[n].glifo = NULL;
}
