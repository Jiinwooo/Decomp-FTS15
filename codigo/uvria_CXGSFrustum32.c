/* Extrai os planos de visão e testa caixas pelo centro ou pelos oito vértices. */
#include "uvria_CXGSFrustum32.h"
static float produto(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
static float meio(float minimo, float maximo) { return (minimo + maximo) * 0.5f; }

/* _ZNK13CXGSFrustum3220IsAABBInFrustum_FastERK10CXGSAABB32Pb @0037ee94 */
bool uvria_CXGSFrustum32_IsAABBInFrustum_Fast(const uvria_CXGSFrustum32 *este, uvria_CXGSAABB32_frustum *caixa, bool *inteira)
{
    if (inteira) *inteira = true;
    if (caixa->atualizar) {
        caixa->centro = (uvria_CXGSVector32){meio(caixa->minimo.x, caixa->maximo.x),
                                            meio(caixa->minimo.y, caixa->maximo.y),
                                            meio(caixa->minimo.z, caixa->maximo.z)};
        caixa->semieixo = (uvria_CXGSVector32){caixa->maximo.x - caixa->centro.x,
                                              caixa->maximo.y - caixa->centro.y,
                                              caixa->maximo.z - caixa->centro.z};
        caixa->atualizar = 0;
    }
    for (unsigned i = 0; i < 6; ++i) {
        const uvria_Plano_frustum *p = &este->planos[i];
        uvria_CXGSVector32 absnormal = {__builtin_fabsf(p->normal.x), __builtin_fabsf(p->normal.y), __builtin_fabsf(p->normal.z)};
        float raio = produto(caixa->semieixo, absnormal);
        float d = produto(caixa->centro, p->normal) + p->constante;
        if (d + raio < 0.0f) {
            if (inteira) *inteira = false;
            return false;
        }
        if (inteira && d - raio < 0.0f) *inteira = false;
    }
    return true;
}

/* _ZNK13CXGSFrustum3223IsAABBInFrustum_PreciseERK10CXGSAABB32Pb @0037f104
*/
bool uvria_CXGSFrustum32_IsAABBInFrustum_Precise(const uvria_CXGSFrustum32 *este, const uvria_CXGSAABB32_frustum *caixa, bool *inteira)
{
    if (inteira) *inteira = false;
    bool dentro = true;
    for (unsigned i = 0; i < 6; ++i) {
        const uvria_Plano_frustum *p = &este->planos[i];
        unsigned fora = 0;
        for (unsigned canto = 0; canto < 8; ++canto) {
            uvria_CXGSVector32 ponto = {canto & 1u ? caixa->maximo.x : caixa->minimo.x,
                                         canto & 2u ? caixa->maximo.y : caixa->minimo.y,
                                         canto & 4u ? caixa->maximo.z : caixa->minimo.z};
            float d = p->constante + produto(p->normal, ponto);
            if (!(__builtin_fabsf(d) < 0.00001f) && !(d > 0.0f)) ++fora;
        }
        if (fora == 8) return false;
        if (fora) dentro = false;
    }
    if (inteira && dentro) *inteira = true;
    return true;
}

static uvria_Plano_frustum extrai(const uvria_CXGSMatrix32 *m, unsigned coluna, bool subtrai)
{
    float valores[4];
    for (unsigned i = 0; i < 4; ++i)
        valores[i] = subtrai ? m->m[i][3] - m->m[i][coluna] : m->m[i][3] + m->m[i][coluna];
    return (uvria_Plano_frustum){{valores[0], valores[1], valores[2]}, valores[3]};
}

/* _ZN13CXGSFrustum3210SetFrustumERK12CXGSMatrix32 @0037f41c : 0x37f580–0x37f588 só se alcança com NaN: o comprimento ao quadrado nunca é negativo para entrada finita. Prova adicional com matrizes contendo NaN cobriu 100% nas duas ABIs. */
void uvria_CXGSFrustum32_SetFrustum(uvria_CXGSFrustum32 *este, const uvria_CXGSMatrix32 *m)
{
    este->planos[1] = extrai(m, 0, false);
    este->planos[2] = extrai(m, 0, true);
    este->planos[4] = extrai(m, 1, true);
    este->planos[3] = extrai(m, 1, false);
    este->planos[0] = extrai(m, 2, false);
    este->planos[5] = extrai(m, 2, true);
    for (unsigned i = 0; i < 6; ++i) {
        uvria_Plano_frustum *p = &este->planos[i];
        float inverso = 1.0f / sqrtf(produto(p->normal,p->normal));
        p->normal.x *= inverso;
        p->normal.y *= inverso;
        p->normal.z *= inverso;
        p->constante *= inverso;
    }
}
