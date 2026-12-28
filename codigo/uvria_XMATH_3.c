/* Rotações em ponto fixo (4096 = 1; volta inteira = 65536) e o vaivém suave de uma posição. */
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
typedef struct { int32_t x, y, z, w; } uvria_Quat_3;
enum { UVRIA_UM = 0x1000 };
#define UVRIA_PASSO_RADIANO 0x1p-14f
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t a, int32_t b);        /* a original entrega a ela até a divisão por zero */

static int32_t inteiro(double x) { return x != x ? 0 : x >= 2147483648.0 ? INT32_MAX : x <= -2147483648.0 ? INT32_MIN : (int32_t)x; }
static int32_t vezes(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }
static int32_t mais(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }
static int32_t menos(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }

/* _Z25XMATH_SinInterpolatePos3DP8TPoint3DiiiS_S_ @00156860 */
void uvria_XMATH_SinInterpolatePos3D(uvria_TPoint3D *saida, int32_t valor, int32_t inicio, int32_t fim, uvria_TPoint3D de, uvria_TPoint3D ate)
{
    float angulo = 0;
    if (fim != inicio) {
        int32_t menor = fim < inicio ? fim : inicio, maior = fim < inicio ? inicio : fim;
        int32_t v = menor > valor ? menor : maior >= valor ? valor : maior;
        int32_t fase = inteiro((float)menos(v, inicio) / (float)menos(fim, inicio) * 4096.0f);
        angulo = (float)vezes(fase, 2) * 3.14159274f * UVRIA_PASSO_RADIANO;
    }
    int32_t altura = inteiro(sinf(angulo) * 16384.0);
    float peso = altura < 0 ? 0 : altura > 0x4000 ? 1.0f : (float)altura * 0x1p-14f;
    const int32_t a[3] = {de.x / 1024, de.y / 1024, de.z / 1024}, b[3] = {ate.x / 1024, ate.y / 1024, ate.z / 1024};
    int32_t *eixos[3] = {&saida->x, &saida->y, &saida->z};
    for (int32_t i = 0; i < 3; i++) *eixos[i] = vezes(inteiro((float)a[i] + (float)(b[i] - a[i]) * peso), 1024);
}

static void reduz(int32_t q[4], int32_t *um)                       /* parte ao meio até caber, para a soma dos produtos não estourar */
{
    for (int32_t i = 0; i < 4; i++)
        while (q[i] > 0x6880) {
            for (int32_t k = 0; k < 4; k++) q[k] /= 2;
            *um /= 2;
        }
}
/* _Z15XMATH_QuatSlerpP5TQuatS0_S0_i @001559f4
 * : defeito da original: só valores positivos grandes são reduzidos; os negativos ficam como vieram.
*/
void uvria_XMATH_QuatSlerp(uvria_Quat_3 *saida, const uvria_Quat_3 *a, const uvria_Quat_3 *b, int32_t peso)
{
    int32_t p[4] = {a->x, a->y, a->z, a->w}, q[4] = {b->x, b->y, b->z, b->w}, um = UVRIA_UM, soma = 0, r[4];
    reduz(p, &um);
    reduz(q, &um);
    for (int32_t i = 0; i < 4; i++) soma = mais(soma, vezes(p[i], q[i]));
    int32_t peso_a = menos(UVRIA_UM, peso), peso_b = uvria_divisao_inteira(soma, um) < 0 ? menos(0, peso) : peso;
    for (int32_t i = 0; i < 4; i++) {
        r[i] = uvria_divisao_inteira(vezes(p[i], peso_a), um);
        r[i] = mais(r[i], uvria_divisao_inteira(vezes(peso_b, q[i]), um));
    }
    *saida = (uvria_Quat_3){r[0], r[1], r[2], r[3]};
}

typedef struct { int32_t cosseno, seno; } uvria_MeioAngulo_3;
static int32_t raiz(int32_t quadrado) { return inteiro(sqrt((double)(float)quadrado)); }
static uvria_MeioAngulo_3 meio_angulo(int32_t angulo)
{
    float radianos = (float)(angulo / 8 * 2) * 3.14159274f * UVRIA_PASSO_RADIANO;
    return (uvria_MeioAngulo_3){inteiro(cosf(radianos) * 16384.0) / 4, inteiro(sinf(radianos) * 16384.0) / 4};
}
static void normaliza(uvria_MeioAngulo_3 *m)
{
    int32_t tamanho = raiz(mais(vezes(m->cosseno, m->cosseno), vezes(m->seno, m->seno)));
    if (tamanho) {
        m->cosseno = uvria_divisao_inteira(vezes(m->cosseno, UVRIA_UM), tamanho);
        m->seno = uvria_divisao_inteira(vezes(m->seno, UVRIA_UM), tamanho);
    } else *m = (uvria_MeioAngulo_3){UVRIA_UM, 0};
}
static int32_t produto(int32_t a, int32_t b) { return vezes(a, b) >> 12; }

/* _Z17XMATH_EulerToQuatiiiP5TQuat @00155298
 * : 94%: o resto só roda com raiz de número negativo ou com seno e cosseno nulos juntos, o que não existe.
*/
void uvria_XMATH_EulerToQuat(int32_t x, int32_t z, int32_t y, uvria_Quat_3 *saida)
{
    uvria_MeioAngulo_3 a = meio_angulo(x), b = meio_angulo(z), c = meio_angulo(y);
    normaliza(&a);
    normaliza(&b);
    normaliza(&c);
    int32_t sc = produto(b.cosseno, a.seno), cs = produto(b.seno, a.cosseno), cc = produto(b.cosseno, a.cosseno), ss = menos(0, produto(b.seno, a.seno));
    uvria_Quat_3 q = {menos(produto(c.cosseno, sc), produto(c.seno, cs)), mais(produto(c.seno, sc), produto(c.cosseno, cs)),
                      mais(produto(c.seno, cc), produto(c.cosseno, ss)), menos(produto(c.cosseno, cc), produto(c.seno, ss))};
    int32_t tamanho = raiz(mais(mais(vezes(q.x, q.x), vezes(q.y, q.y)), mais(vezes(q.z, q.z), vezes(q.w, q.w))));
    if (tamanho) {
        q.w = uvria_divisao_inteira(vezes(q.w, UVRIA_UM), tamanho);
        q.x = uvria_divisao_inteira(vezes(q.x, UVRIA_UM), tamanho);
        q.y = uvria_divisao_inteira(vezes(q.y, UVRIA_UM), tamanho);
        q.z = uvria_divisao_inteira(vezes(q.z, UVRIA_UM), tamanho);
    } else q = (uvria_Quat_3){0, 0, 0, UVRIA_UM};
    *saida = q;
}
