/* Partículas: inicialização e resposta física a colisões. */
#include "uvria_CXGSPhys.h"
typedef struct {
    uvria_CXGSVector32 posicao,velocidade,gravidade;
    uvria_CXGSVector32 preso_em;
    void *corpo;
    float massa,arrasto,passo,raio,restituicao;
    uint8_t colisao,fixa,especial,ativa,desconhecido_4c,desconhecido_4d[3];
    uvria_CXGSVector32 gravidade_passo;
    float arrasto_passo,inverso_massa,inverso_passo;
} uvria_ParticulaFisica_2;
typedef struct {
    uvria_CXGSVector32 posicao;
    float massa,raio,arrasto,restituicao;
    uint8_t fixa,especial,reusar,colisao;
    uvria_CXGSVector32 velocidade,gravidade;
} uvria_ParamsParticula_2;
typedef struct {
    uvria_CXGSVector32 ponto,normal;
    float profundidade;
    uintptr_t desconhecido_1c;
    uint16_t material,desconhecido_22;
} uvria_HitParticula_2;
UVRIA_TAMANHO32(uvria_ParticulaFisica_2,0x68);
UVRIA_TAMANHO_FIXO(uvria_ParamsParticula_2,0x38);
UVRIA_LAYOUT32(uvria_ParticulaFisica_2,gravidade_passo,0x50);
UVRIA_LAYOUT32(uvria_ParticulaFisica_2,passo,0x3c);
UVRIA_TAMANHO32(uvria_HitParticula_2,36);
UVRIA_JOGO(_ZN8CXGSPhys15GetPhysMaterialEi) extern const uvria_MatFisico *uvria_CXGSPhys_GetPhysMaterial(uvria_CXGSPhys *,int);

/* _ZN16CXGSPhysParticleC1EfR27CXGSPhysParticle_InitParams @004411a8
*/
uvria_ParticulaFisica_2 *uvria_CXGSPhysParticle_cria(uvria_ParticulaFisica_2 *este,float passo,uvria_ParamsParticula_2 *p)
{
    este->passo=passo;
    este->posicao=p->posicao;este->velocidade=p->velocidade;este->gravidade=p->gravidade;
    este->massa=p->massa;este->raio=p->raio;este->arrasto=p->arrasto;este->restituicao=p->restituicao;
    este->fixa=p->fixa;este->especial=p->especial;este->colisao=p->colisao;
    este->arrasto_passo=p->arrasto*passo;
    este->preso_em=(uvria_CXGSVector32){0,0,0};este->corpo=NULL;
    este->ativa=1;
    este->gravidade_passo=(uvria_CXGSVector32){p->massa*p->gravidade.x*passo,p->massa*p->gravidade.y*passo,p->massa*p->gravidade.z*passo};
    este->inverso_massa=1.0f/p->massa;este->inverso_passo=1.0f/passo;
    este->desconhecido_4c=0;
    return este;
}

/* _ZN16CXGSPhysParticle19DoCollisionResponseEP8CXGSPhysP11TXGSHitInfo @00441368
 * A contingência sqrtf só ocorreria para raiz NaN, impossível depois
 * da comparação ordenada de módulo quadrado > 0.001.
 * Prova complementar: 600 casos com NaN, +/-Inf e valores finitos
 * em restituição; iguais. Mutante de <= que omite NaN reprovou.
*/
void uvria_CXGSPhysParticle_DoCollisionResponse(uvria_ParticulaFisica_2 *este,uvria_CXGSPhys *fisica,uvria_HitParticula_2 *hit)
{
    uvria_CXGSVector32 v=este->velocidade,n=hit->normal;
    float vn=(v.x*n.x+v.y*n.y)+v.z*n.z-hit->profundidade;
    if(!(vn<0.0f))return;
    const uvria_MatFisico *mat=uvria_CXGSPhys_GetPhysMaterial(fisica,hit->material);
    float restit=este->restituicao;
    if(!(restit>0.0f))restit=mat->coeficiente;
    uvria_CXGSVector32 tang={v.x-vn*n.x,v.y-vn*n.y,v.z-vn*n.z};
    float modulo2=(tang.x*tang.x+tang.y*tang.y)+tang.z*tang.z;
    float forca=vn*restit*este->massa;
    uvria_CXGSVector32 impulso={-(forca*n.x),-(forca*n.y),-(forca*n.z)};
    if(modulo2>0.001f){
        float modulo=__builtin_sqrtf(modulo2);
        float atrito=mat->atrito*(-forca);
        float maximo=modulo*este->massa;
        if(atrito>maximo)atrito=maximo;
        float f=atrito/modulo;
        impulso.x-=tang.x*f;impulso.y-=tang.y*f;impulso.z-=tang.z*f;
    }
    este->velocidade=(uvria_CXGSVector32){impulso.x*este->inverso_massa+v.x,impulso.y*este->inverso_massa+v.y,impulso.z*este->inverso_massa+v.z};
}
