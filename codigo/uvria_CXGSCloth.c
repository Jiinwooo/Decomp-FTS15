/* Tecido simulado, sua geometria e os vínculos com o mundo físico. */
#include "uvria_CXGSCloth.h"
#include "uvria_CXGSTextureManager.h"
typedef struct { uint32_t bytes_elemento, elementos; uvria_CXGSTriangle itens[4]; } uvria_LoteTriangulos;
UVRIA_LAYOUT_FIXO(uvria_LoteTriangulos, itens, 8);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEP11CXGSTextureb) extern bool uvria_CXGSTextureManager_ReleaseTexture(uvria_GestorTexturas *gerente, uvria_CXGSTexture *textura, bool imediato);
UVRIA_JOGO(_ZN8CXGSPhys18RemovePhysParticleEP16CXGSPhysParticle) extern void uvria_CXGSPhys_RemovePhysParticle(uvria_CXGSPhys_cloth *mundo, uvria_Particula_cloth *particula);
UVRIA_JOGO(_ZN8CXGSPhys12RemoveSpringEP10CXGSSpring) extern void uvria_CXGSPhys_RemoveSpring(uvria_CXGSPhys_cloth *mundo, uvria_Mola_cloth *mola);
UVRIA_JOGO(_Z13XGSFreeShaderi) extern void uvria_XGSFreeShader(int32_t shader);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

UVRIA_JOGO(_ZN9CXGSCloth13UpdatePrecalcEv) extern void uvria_CXGSCloth_UpdatePrecalc(uvria_CXGSCloth *);
UVRIA_JOGO(_ZN9CXGSCloth14ApplyAeroForceEP13CXGSRigidBody) extern void uvria_CXGSCloth_ApplyAeroForce(void *corpo);
UVRIA_JOGO(_ZN8CXGSPhys22ProcessRigidBodiesWithEPFvP13CXGSRigidBodyE) extern void uvria_CXGSPhys_ProcessRigidBodiesWith(uvria_CXGSPhys_cloth *, void (*visita)(void *corpo));
UVRIA_JOGO(dado_00935ea8) extern uvria_CXGSCloth *uvria_tecido_do_callback;

/* _ZN9CXGSCloth9IntegrateEv @00447034
*/
void uvria_CXGSCloth_Integrate(uvria_CXGSCloth *este)
{
    uvria_CXGSCloth_UpdatePrecalc(este);
    if (!este->usa_vento) return;
    uvria_tecido_do_callback = este;
    uvria_CXGSPhys_ProcessRigidBodiesWith(este->mundo, uvria_CXGSCloth_ApplyAeroForce);
}

/* _ZN9CXGSClothD2Ev @00446340
*/
uvria_CXGSCloth *uvria_CXGSCloth_destroi(uvria_CXGSCloth *este)
{
    uvria_CXGSTextureManager_ReleaseTexture(uvria_XGS_pTex, este->textura, false);
    for (int32_t i = 0; i < este->quantidade_particulas; ++i)
        uvria_CXGSPhys_RemovePhysParticle(este->mundo, este->particulas[i]);
    for (int32_t i = 0; i < este->quantidade_molas; ++i)
        uvria_CXGSPhys_RemoveSpring(este->mundo, este->molas[i]);
    if (este->particulas) uvria_apaga_vetor(este->particulas);
    if (este->molas) uvria_apaga_vetor(este->molas);
    if (este->triangulos) {
        /* O construtor grava dois uint32_t (72, número de triângulos) antes do primeiro elemento. */
        uvria_apaga_vetor(UVRIA_DONO_DE(este->triangulos, uvria_LoteTriangulos, itens));
    }
    if (este->lista_triangulos) uvria_apaga_vetor(este->lista_triangulos);
    if (este->vertices) uvria_apaga_vetor(este->vertices);
    if (este->indices) uvria_apaga_vetor(este->indices);
    uvria_XGSFreeShader(este->shader);
    return este;
}
