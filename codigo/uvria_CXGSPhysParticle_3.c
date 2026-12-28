/* Partícula da física: andar um passo e bater num corpo rígido. */
#include "uvria_CXGSRigidBody_3.h"
UVRIA_JOGO(_ZN10CXGSKDTree15SphereIntersectERK12CXGSVector32fP11TXGSHitInfoPFbtE) extern bool uvria_CXGSKDTree_SphereIntersect(void *este, const uvria_CXGSVector32 *centro, float raio, uvria_Contato_3 *hit, bool (*filtro)(uint16_t));
UVRIA_JOGO(_ZN16CXGSPhysParticle19DoCollisionResponseEP8CXGSPhysP11TXGSHitInfo) extern void uvria_CXGSPhysParticle_DoCollisionResponse(uvria_Particula_3 *este, uvria_MundoFisico_3 *fisica, uvria_Contato_3 *hit);
UVRIA_JOGO(_ZN8CXGSPhys15GetPhysMaterialEi) extern const uvria_MatFisico *uvria_CXGSPhys_GetPhysMaterial(uvria_MundoFisico_3 *fisica, int32_t qual);
UVRIA_JOGO(_ZN13CXGSRigidBody12ForcePrecalcEv) extern void uvria_CXGSRigidBody_ForcePrecalc(uvria_Corpo_3 *este);
UVRIA_JOGO(_ZN13CXGSRigidBody15ApplyWorldForceERK12CXGSVector32S2_b) extern void uvria_CXGSRigidBody_ApplyWorldForce(uvria_Corpo_3 *este, const uvria_CXGSVector32 *forca, const uvria_CXGSVector32 *ponto, bool extra);

static inline float freio_do_ar(float v, float vento, float arrasto)
{
    const float relativa = v - vento;
    return arrasto * (relativa * uvria_modulo(relativa));
}

/* Presa num corpo: vai para onde o corpo levou o ponto dela. */
static inline void acompanha_corpo(uvria_Particula_3 *p)
{
    p->velocidade = (uvria_CXGSVector32){0, 0, 0};
    const uvria_Corpo_3 *c = p->corpo;
    if (!c) return;
    const uvria_CXGSHull_3 *k = &c->casco;
    const uvria_CXGSVector32 em_x_y = uvria_v3_mais(uvria_v3_vezes(k->eixo_x, p->preso_em.x), uvria_v3_vezes(k->eixo_y, p->preso_em.y));
    const uvria_CXGSVector32 braco = uvria_v3_mais(em_x_y, uvria_v3_vezes(k->eixo_z, p->preso_em.z));
    p->posicao = uvria_v3_mais(braco, c->posicao);
    p->velocidade = uvria_v3_mais(uvria_v3_cruz(c->giro, braco), c->velocidade);
}

/* _ZN16CXGSPhysParticle9IntegrateEP8CXGSPhysP10CXGSKDTree @004418e0
*/
void uvria_CXGSPhysParticle_Integrate(uvria_Particula_3 *este, uvria_MundoFisico_3 *fisica, void *arvore)
{
    if (este->pede_precalc) {
        este->gravidade_passo = uvria_v3_vezes(uvria_v3_vezes(este->gravidade, este->massa), este->passo);
        este->inverso_massa = 1.0f / este->massa;
        este->inverso_passo = 1.0f / este->passo;
        este->pede_precalc = false;
    }
    if (!este->solta) {
        acompanha_corpo(este);
        return;
    }
    const uvria_CXGSVector32 v = este->velocidade, vento = fisica->vento;
    const uvria_CXGSVector32 ar = {freio_do_ar(v.x, vento.x, este->arrasto_passo), freio_do_ar(v.y, vento.y, este->arrasto_passo), freio_do_ar(v.z, vento.z, este->arrasto_passo)};
    este->velocidade = uvria_v3_mais(v, uvria_v3_vezes(uvria_v3_menos(este->gravidade_passo, ar), este->inverso_massa));
    if (este->colide && arvore) {
        uvria_Contato_3 hit;
        if (uvria_CXGSKDTree_SphereIntersect(arvore, &este->posicao, este->raio, &hit, NULL)) uvria_CXGSPhysParticle_DoCollisionResponse(este, fisica, &hit);
    }
    este->posicao = uvria_v3_mais(uvria_v3_vezes(este->velocidade, este->passo), este->posicao);
}

/* _ZN16CXGSPhysParticle19DoCollisionResponseEP8CXGSPhysP13CXGSRigidBodyR11TXGSHitInfo @004414dc
 * : o caso sem deslize foi conferido à parte, com choques de frente: 200 iguais, 100% com os daqui.
*/
void uvria_CXGSPhysParticle_DoCollisionResponse_corpo(uvria_Particula_3 *este, uvria_MundoFisico_3 *fisica, uvria_Corpo_3 *corpo, uvria_Contato_3 *hit)
{
    const uvria_MatFisico *mat = uvria_CXGSPhys_GetPhysMaterial(fisica, hit->material);
    const uvria_CXGSVector32 braco = uvria_v3_menos(hit->ponto, corpo->posicao), n = hit->normal;
    const uvria_CXGSVector32 v = uvria_v3_menos(este->velocidade, uvria_v3_mais(uvria_v3_cruz(corpo->giro, braco), corpo->velocidade));
    const float contra = uvria_v3_ponto(v, n) + hit->profundidade * -35.0f;
    if (!(contra < 0.0f)) return;
    const float quique = -(contra * mat->coeficiente);
    if (corpo->pede_precalc) uvria_CXGSRigidBody_ForcePrecalc(corpo);
    const float do_corpo = corpo->inverso_massa, cede = do_corpo + este->inverso_massa;
    if (corpo->pede_precalc) uvria_CXGSRigidBody_ForcePrecalc(corpo);
    const float inercia = corpo->inverso_inercia;
    const float forca = quique / (cede + uvria_cede_giro(braco, n, inercia));
    const uvria_CXGSVector32 desliza = uvria_v3_menos(v, uvria_v3_vezes(n, contra));
    uvria_CXGSVector32 empurrao = uvria_v3_vezes(n, forca);
    if (uvria_v3_passa_de(desliza, 0.02f)) {
        const uvria_CXGSVector32 d = uvria_v3_vezes(desliza, 1.0f / __builtin_sqrtf(uvria_v3_ponto(desliza, desliza)));
        const float freio = uvria_v3_ponto(v, d) / ((do_corpo + este->inverso_massa) + uvria_cede_giro(braco, d, inercia));
        empurrao = uvria_v3_menos(empurrao, uvria_v3_vezes(d, uvria_freia(freio, forca * mat->atrito)));
    }
    este->velocidade = uvria_v3_mais(uvria_v3_vezes(empurrao, este->inverso_massa), este->velocidade);
    empurrao = uvria_v3_oposto(empurrao);
    uvria_CXGSRigidBody_ApplyWorldForce(corpo, &empurrao, &hit->ponto, false);
}
