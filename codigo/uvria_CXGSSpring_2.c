/* Integração da mola com as partículas e amortecimento do motor. */
#include "uvria_pontos.h"
typedef struct {
    uvria_CXGSVector32 posicao,velocidade,gravidade;
    uvria_CXGSVector32 preso_em; void *corpo;
    float massa,arrasto,passo,raio,restituicao;
    uint8_t colisao,fixa,especial,ativa,desconhecido_4c,desconhecido_4d[3];
    uvria_CXGSVector32 gravidade_passo;
    float arrasto_passo,inverso_massa,inverso_passo;
} uvria_ParticulaFisica_2;
typedef struct {
    uvria_ParticulaFisica_2 *ponta_a,*ponta_b;
    float comprimento,rigidez,amortecimento,rigidez_passo,amortecimento_passo,passo;
    uint8_t ativa,reservado[3];
} uvria_Mola_2;
UVRIA_TAMANHO32(uvria_ParticulaFisica_2,0x68);
UVRIA_LAYOUT32(uvria_ParticulaFisica_2,inverso_massa,0x60);
UVRIA_LAYOUT32(uvria_Mola_2,rigidez_passo,0x14);
UVRIA_TAMANHO32(uvria_Mola_2,36);
/* _ZN10CXGSSpring9IntegrateEv @00444558
 * Complementares: NaN/Inf em coordenadas (600 casos, 100% de
 * instruções), e distância igual a 1e-5 (600 casos, sem falhas).
 * Mutantes <= e 0.50001 no limiar reprovados.
*/
void uvria_CXGSSpring_Integrate(uvria_Mola_2 *este)
{
    uvria_ParticulaFisica_2 *a=este->ponta_a,*b=este->ponta_b;
    if(!a->colisao&&!b->colisao)return;
    uvria_CXGSVector32 delta={b->posicao.x-a->posicao.x,b->posicao.y-a->posicao.y,b->posicao.z-a->posicao.z};
    float distancia=__builtin_sqrtf((delta.x*delta.x+delta.y*delta.y)+delta.z*delta.z);
    if(distancia<0.00001f)return;
    float inv=1.0f/distancia;
    float velocidade=(delta.x*(b->velocidade.x-a->velocidade.x)+delta.y*(b->velocidade.y-a->velocidade.y))+delta.z*(b->velocidade.z-a->velocidade.z);
    float magnitude=((este->rigidez_passo*(distancia-este->comprimento)+este->amortecimento_passo*(inv*velocidade))*0.5f)*inv;
    uvria_CXGSVector32 impulso={delta.x*magnitude,delta.y*magnitude,delta.z*magnitude};
    a->velocidade.x+=a->inverso_massa*impulso.x;
    a->velocidade.y+=a->inverso_massa*impulso.y;
    a->velocidade.z+=a->inverso_massa*impulso.z;
    b=este->ponta_b;
    b->velocidade.x-=b->inverso_massa*impulso.x;
    b->velocidade.y-=b->inverso_massa*impulso.y;
    b->velocidade.z-=b->inverso_massa*impulso.z;
}
