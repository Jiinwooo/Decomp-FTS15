/* Expressões vetoriais dos roteiros de cenas. */
#include "uvria_CNISExpression.h"
typedef struct {
    uvria_CNISExpression base;
    uint8_t flags,eixo,indice_constante,desconhecido_1f;
    float valor;
} uvria_CNISExpIntVec_2;
UVRIA_TAMANHO32(uvria_CNISExpIntVec_2,0x24);
typedef struct {uvria_CNISExpIntVec_2 lista[2];} uvria_DuasExpIntVec_2;
typedef struct {uvria_CNISExpIntVec_2 lista[3];} uvria_TresExpIntVec_2;
typedef struct {
    uvria_CNISExpression base;
    int32_t forma;
    uint8_t total,indice_constante,desconhecido_22[2];
    uvria_CNISExpIntVec_2 *componentes;
    uvria_CXGSVector32 vetor;
} uvria_CNISExpVector_2;
UVRIA_LAYOUT32(uvria_CNISExpVector_2,forma,0x1c);
UVRIA_LAYOUT32(uvria_CNISExpVector_2,total,0x20);
UVRIA_LAYOUT32(uvria_CNISExpVector_2,componentes,0x24);
UVRIA_LAYOUT32(uvria_CNISExpVector_2,vetor,0x28);
UVRIA_JOGO(_ZN18CNISRelativeConsts8GetIndexEPKc) extern int uvria_CNISRelativeConsts_GetIndex(const char *nome);
UVRIA_JOGO(_ZN16CNISConstVectors8GetConstEPKcR8TPoint3D) extern int uvria_CNISConstVectors_GetConst(const char *texto,uvria_TPoint3D *ponto);
UVRIA_JOGO(_ZN14CNISExpression3AddEPKc) extern bool uvria_CNISExpression_Add(uvria_CNISExpression *este,const char *texto);
UVRIA_JOGO(_ZN14CNISExpression15GetRelativeTypeEPKcRa) extern int uvria_CNISExpression_GetRelativeType(const char *texto,int8_t *numero);
UVRIA_JOGO(_ZN14CNISExpression7CleanUpEv) extern void uvria_CNISExpression_CleanUp(uvria_CNISExpression *este);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo,const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern uvria_CNISExpIntVec_2 *uvria_NISMem_Malloc(uint32_t tamanho);
UVRIA_JOGO(_ZN10CNISExpIntC2Ev) extern uvria_CNISExpIntVec_2 *uvria_CNISExpInt_cria(uvria_CNISExpIntVec_2 *este);

/* Tipos de bloco explícitos guardam o tamanho nativo de cada uma das duas listas. */
static __attribute__((noinline)) uvria_DuasExpIntVec_2 *aloca_duas_vec(void)
{ return (void *)uvria_NISMem_Malloc(sizeof(uvria_DuasExpIntVec_2)); }
static __attribute__((noinline)) uvria_TresExpIntVec_2 *aloca_tres_vec(void)
{ return (void *)uvria_NISMem_Malloc(sizeof(uvria_TresExpIntVec_2)); }

/* _ZN13CNISExpVector13AddComponentsEPKc @002ec820
 * A alocação válida produz uma lista nova, com dois ou três componentes. NISMem_Malloc recebe só o tamanho: não zera a quantidade no objeto. O canário só falha com memória corrompida.
*/
bool uvria_CNISExpVector_AddComponents(uvria_CNISExpVector_2 *este,const char *texto)
{
    int n=(int)strlen(texto)-5;
    char dados[1024],partes[3][1024];
    strcpy(dados,texto+4);dados[n]=0;
    int inicio=0;
    for(int i=0;i<n;i++){
        if(i!=n-1 && dados[i]!=',')continue;
        int tam=i-inicio+(i==n-1);
        if(este->total>=3){uvria_NISError_Print(2,"too many components in VEC[..]");return false;}
        strncpy(partes[este->total],dados+inicio,(size_t)tam);
        partes[este->total][tam]=0;este->total++;inicio=i+1;
    }
    if(este->total<2){uvria_NISError_Print(2,"Not enough components in VEC[..]");return false;}
    uvria_CNISExpIntVec_2 *p;
    if(este->total==2) {
        uvria_DuasExpIntVec_2 *d=aloca_duas_vec();
        p=d->lista;
    } else {
        uvria_TresExpIntVec_2 *d=aloca_tres_vec();
        p=d->lista;
    }
    uvria_CNISExpIntVec_2 *q=p;
    for(int i=0;i<este->total;i++){
        q=uvria_CNISExpInt_cria(q);
        q++;este->componentes=q;
    }
    este->componentes=p;
    for(int i=0;i<este->total;i++)if(!este->componentes[i].base.vt->Add(&este->componentes[i].base,partes[i])){
        este->componentes=0;return false;
    }
    return true;
}

UVRIA_JOGO(_ZN13CNISExpVector13GetVectorTypeEPKc) extern int uvria_CNISExpVector_GetVectorType(const char *texto);

/* _ZN13CNISExpVector3AddEPKc @002eca6c
*/
bool uvria_CNISExpVector_Add(uvria_CNISExpVector_2 *este,const char *texto)
{
    if(uvria_CNISExpression_Add(&este->base,texto)!=1)return false;
    if(este->base.total)return true;
    int tipo=uvria_CNISExpVector_GetVectorType(texto),rel;bool ok=true;
    este->forma=tipo;
    if(tipo==6){
        int16_t i=(int16_t)uvria_CNISRelativeConsts_GetIndex(texto);
        este->indice_constante=(uint8_t)i;ok=i!=-1;rel=3;
    } else if(tipo==5){
        uvria_TPoint3D p;uvria_CNISConstVectors_GetConst(texto,&p);
        este->vetor=(uvria_CXGSVector32){(float)p.x/32768.0f,(float)p.y/32768.0f,(float)p.z/32768.0f};
        este->base.desconhecido_8=3;return true;
    } else if(tipo==4){
        if(!uvria_CNISExpVector_AddComponents(este,texto)){este->forma=7;este->base.desconhecido_8=2;return false;}
        rel=3;
    }else rel=uvria_CNISExpression_GetRelativeType(texto,&este->base.desconhecido_10);
    este->base.desconhecido_8=rel;
    if(este->forma==7 || rel==2 || ((uint32_t)este->forma<3 && rel!=0)){
        uvria_CNISExpression_CleanUp(&este->base);uvria_NISError_Print(2,"Invalid Vector type");return false;
    }
    return ok;
}
