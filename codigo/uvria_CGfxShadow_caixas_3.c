/* Sombras: junta um retângulo à lista de caixas da tela sem deixar duas se cobrirem. */
#include "uvria_fts15_tipos.h"
#define UVRIA_MAX_CAIXAS 384
typedef struct { int32_t x, y, largura, altura; } uvria_RetanguloSombra_3;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(GFXSHADOW_iBoxCount) extern int uvria_GFXSHADOW_iBoxCount;
UVRIA_JOGO(GFXSHADOW_tBox) extern uvria_RetanguloSombra_3 uvria_GFXSHADOW_tBox[UVRIA_MAX_CAIXAS];
void uvria_CGfxShadow_BoxAdd(uvria_RetanguloSombra_3 *caixa);

typedef struct { int32_t x, y, x2, y2; } uvria_LimitesSombra_3;
enum { UVRIA_CAIXA_SEGUE, UVRIA_CAIXA_RECOMECA, UVRIA_CAIXA_COBERTA };

static int32_t limita(int32_t valor, int32_t maximo)
{
    if (valor < 0) return 0;
    return valor > maximo ? maximo : valor;
}

static void junta_pedaco(int32_t x, int32_t y, int32_t x2, int32_t y2)
{
    uvria_RetanguloSombra_3 pedaco = {x, y, x2 - x, y2 - y};
    uvria_CGfxShadow_BoxAdd(&pedaco);
}

/* Só um canto se cobre: a parte de cima ou de baixo que sobra vira outra caixa. */
static int32_t separa_canto(uvria_LimitesSombra_3 *n, const uvria_RetanguloSombra_3 *velha, uvria_LimitesSombra_3 v)
{
    if (v.y > n->y && (v.x > n->x || n->x2 > v.x2)) {
        if (v.x > n->x) junta_pedaco(n->x, v.y, v.x, n->y2);
        else junta_pedaco(v.x2, v.y, n->x2, n->y2);
        n->y2 = velha->y;
        return UVRIA_CAIXA_RECOMECA;
    }
    if (v.y2 < n->y2 && (v.x > n->x || n->x2 > v.x2)) {
        if (v.x > n->x) junta_pedaco(n->x, n->y, v.x, v.y2);
        else junta_pedaco(v.x2, n->y, n->x2, v.y2);
        n->y = velha->y + velha->altura;
        return UVRIA_CAIXA_RECOMECA;
    }
    return UVRIA_CAIXA_SEGUE;
}

/* A nova passa dos lados da velha. */
static int32_t separa_mais_larga(uvria_LimitesSombra_3 *n, uvria_RetanguloSombra_3 *velha, uvria_LimitesSombra_3 v)
{
    if (v.y <= n->y && v.y2 >= n->y2) {
        if (v.x > n->x && n->x2 > v.x2) {
            junta_pedaco(n->x, n->y, v.x, n->y2);
            n->x = velha->x + velha->largura;
            return UVRIA_CAIXA_RECOMECA;
        }
        if (v.x > n->x) n->x2 = v.x;
        else if (n->x2 > v.x2) n->x = v.x2;
        return UVRIA_CAIXA_SEGUE;
    }
    if (n->x2 >= v.x2 && v.x >= n->x) {
        if (v.y > n->y) {
            velha->altura = v.y2 - n->y2;
            velha->y = n->y2;
        } else if (v.y2 < n->y2) velha->altura = n->y - v.y;
        return UVRIA_CAIXA_SEGUE;
    }
    if (v.y >= n->y && v.y2 <= n->y2) {
        if (v.x > n->x) {
            velha->largura = v.x2 - n->x2;
            velha->x = n->x2;
        } else if (n->x2 > v.x2) velha->largura = n->x - v.x;
        return UVRIA_CAIXA_SEGUE;
    }
    return separa_canto(n, velha, v);
}

static int32_t separa(uvria_LimitesSombra_3 *n, uvria_RetanguloSombra_3 *velha)
{
    uvria_LimitesSombra_3 v = {velha->x, velha->y, velha->x + velha->largura, velha->y + velha->altura};
    if (n->x2 <= v.x || n->x >= v.x2 || n->y2 <= v.y || n->y >= v.y2) return UVRIA_CAIXA_SEGUE;
    bool mais_larga = n->x2 > v.x2 || v.x > n->x;
    if (v.y <= n->y && !mais_larga && v.y2 >= n->y2) return UVRIA_CAIXA_COBERTA;
    if (n->x2 >= v.x2 && v.x >= n->x && v.y >= n->y && v.y2 <= n->y2) {
        velha->largura = 0;
        return UVRIA_CAIXA_SEGUE;
    }
    if (mais_larga) return separa_mais_larga(n, velha, v);
    if (v.y <= n->y) {
        if (v.y2 < n->y2) n->y = v.y2;
        return UVRIA_CAIXA_SEGUE;
    }
    if (v.y2 >= n->y2) {
        n->y2 = v.y;
        return UVRIA_CAIXA_SEGUE;
    }
    junta_pedaco(n->x, n->y, n->x2, v.y);
    n->y = velha->y + velha->altura;
    return UVRIA_CAIXA_RECOMECA;
}

/* _ZN10CGfxShadow6BoxAddEP6TRectI @001780c0
 * : defeitos da original: depois de juntar um pedaço, a lista é relida a partir da segunda caixa, e o limite de 384 só é olhado na entrada.
*/
void uvria_CGfxShadow_BoxAdd(uvria_RetanguloSombra_3 *caixa)
{
    if (uvria_GFXSHADOW_iBoxCount >= UVRIA_MAX_CAIXAS) return;
    int32_t largura = (int32_t)uvria_CContext_s_fHardwareWidth, altura = (int32_t)uvria_CContext_s_fHardwareHeight;
    uvria_LimitesSombra_3 n = {limita(caixa->x, largura), limita(caixa->y, altura), limita(caixa->x + caixa->largura, largura), limita(caixa->y + caixa->altura, altura)};
    for (int32_t i = 0; i < uvria_GFXSHADOW_iBoxCount; i++) {
        int32_t resultado = separa(&n, &uvria_GFXSHADOW_tBox[i]);
        if (resultado == UVRIA_CAIXA_COBERTA) return;
        if (resultado == UVRIA_CAIXA_RECOMECA) i = 0;
    }
    *caixa = (uvria_RetanguloSombra_3){n.x, n.y, n.x2 - n.x, n.y2 - n.y};
    uvria_GFXSHADOW_tBox[uvria_GFXSHADOW_iBoxCount] = *caixa;
    uvria_GFXSHADOW_iBoxCount++;
}
