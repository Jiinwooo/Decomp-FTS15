/* Avaliação vetorial dos roteiros. */
#include "uvria_CNISExpVector.h"
#include "uvria_CNISExpInt.h"
#include "uvria_CNISScene.h"
#include "uvria_CPlayer_3.h"
typedef struct {uvria_CNISExpression base;int tipo_vetor;uint8_t quantos,indice,d22[2];uvria_CNISExpInt *componentes;uvria_CXGSVector32 valor;} uvria_CNISExpVector_3;
UVRIA_LAYOUT32(uvria_CNISExpVector_3,componentes,0x24);
UVRIA_TAMANHO32(uvria_CNISExpVector_3,0x34);
typedef struct {uvria_CNISAct *ato;uint8_t d4[0x98-4 + UVRIA_PONTEIROS(34)];uvria_CPlayer_3 **atores;uint8_t d9c[0x124-0x9c + UVRIA_PONTEIROS(11)];int8_t escala;} uvria_CenaVector_3;
UVRIA_LAYOUT32(uvria_CenaVector_3,escala,0x124);
UVRIA_JOGO(_ZN12CXGSVector3213s_vZeroVectorE) extern const uvria_CXGSVector32 uvria_CXGSVector32_s_vZeroVector;
UVRIA_JOGO(_ZNK14CNISExpression9GetVectorEPK9CNISScene) extern uvria_CXGSVector32 uvria_CNISExpression_GetVector(const uvria_CNISExpression *este,const uvria_CenaVector_3 *cena);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
UVRIA_JOGO(_ZNK7CNISAct16GetTriggerPlayerEii) extern uvria_CPlayer_3 *uvria_CNISAct_GetTriggerPlayer(const uvria_CNISAct *ato,int indice,int grupo);
UVRIA_JOGO(_ZN18CNISRelativeConsts15GetConstByIndexEhP7CPlayer) extern uvria_TPoint3D uvria_CNISRelativeConsts_GetConstByIndex(uint8_t indice,uvria_CPlayer_3 *jogador);
static uvria_CXGSVector32 vetor_ator_3(const uvria_CNISExpVector_3 *este,const uvria_CenaVector_3 *cena){
    uvria_CPlayer_3 *j=cena->atores[este->base.desconhecido_10];
    if(!j)return uvria_CXGSVector32_s_vZeroVector;
    int t=este->tipo_vetor;
    if(t==1)return (uvria_CXGSVector32){0.f,0.f,1.f};
    if(t==0||t==2){uvria_TPoint p=uvria_XMATH_Project((int)j->rot+(t==2?4096:0),4096);return (uvria_CXGSVector32){p.x/4096.f,p.y/4096.f,0.f};}
    float escala=(float)cena->escala;
    return (uvria_CXGSVector32){((float)j->posicao.x/32768.f)*escala*escala,((float)j->posicao.y/32768.f)*escala*escala,((float)j->posicao.z/32768.f)*escala*escala};
}
static uvria_CXGSVector32 vetor_expressao_3(const uvria_CNISExpVector_3 *este,const uvria_CenaVector_3 *cena){
    if(este->tipo_vetor==6){
       uvria_CPlayer_3 *j=uvria_CNISAct_GetTriggerPlayer(cena->ato,0,0);
       if(j){uvria_TPoint3D p=uvria_CNISRelativeConsts_GetConstByIndex(este->indice,j);return (uvria_CXGSVector32){p.x/32768.f,p.y/32768.f,p.z/32768.f};}
    }else if(este->tipo_vetor==5){
       float s=(float)cena->escala;return (uvria_CXGSVector32){este->valor.x*s,s*este->valor.y,s*este->valor.z};
    }else if(este->tipo_vetor==4){
       float v[3]={0,0,0};
       /* Defeito da original: a contagem é tomada diretamente da expressão, sem limite explícito de 3. */
       for(int i=0;i<este->quantos;i++)v[i]=este->componentes[i].base.vt->GetFloat(&este->componentes[i].base,(const uvria_CNISScene *)cena);
       return (uvria_CXGSVector32){v[0],v[1],v[2]};
    }
    return uvria_CXGSVector32_s_vZeroVector;
}
/* _ZNK13CNISExpVector9GetVectorEPK9CNISScene @002ece68
*/
uvria_CXGSVector32 uvria_CNISExpVector_GetVector(const uvria_CNISExpVector_3 *este,const uvria_CenaVector_3 *cena){
    if(este->base.total)return uvria_CNISExpression_GetVector(&este->base,cena);
    if(este->base.desconhecido_8==0)return vetor_ator_3(este,cena);
    if(este->base.desconhecido_8==3)return vetor_expressao_3(este,cena);
    return uvria_CXGSVector32_s_vZeroVector;
}
