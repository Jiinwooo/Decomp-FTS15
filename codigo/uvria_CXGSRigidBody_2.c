/* Corpo rígido: forças, movimento, consultas geométricas e desenho. */
#include "uvria_CXGSPhys.h"
typedef struct {
    uint8_t desconhecido_0[0x2c];
    float raio;
    void *vertices,*arestas,*triangulos,*esferas,*modelo;
    char nome[32];
    uvria_CXGSVector32 posicao;
    uvria_CXGSVector32 eixos[3];
    uint8_t desconhecido_94[12];
    void *malhas[6];
    uint8_t desconhecido_b8[0x20];
    void *vertices_mundo,*triangulos_mundo,*esferas_mundo;
    uint8_t desconhecido_e4[0x24];
} uvria_HullCorpo_2;
typedef struct {int32_t *indices;uint32_t total,capacidade;} uvria_CelulaCorpo_2;
typedef struct {
    uvria_CXGSVector32 posicao;
    float q[4];
    uvria_CXGSVector32 velocidade,angular,gravidade;
    float desconhecido_40[4];
    float inercia,massa,arrasto,desconhecido_5c,passo;
    uvria_CXGSVector32 deslocamento_modelo;
    uvria_HullCorpo_2 hull;
    uint8_t dorme,renderiza,desconhecido_17a,limita,desconhecido_17c,desconhecido_17d[3];
    uvria_CXGSVector32 escala;
    float desconhecido_18c[12];
    uvria_CXGSVector32 deslocamento_colisao;
    float coef_angular1,coef_angular2,coef_angular3;
    int32_t material;
    uint8_t desconhecido_1d8,pede_precalc,desconhecido_1da[2];
    float inv_massa;
    uvria_CXGSVector32 gravidade_passo;
    float inv_inercia,coef_passo1,coef_passo2,arrasto_passo,limite_passo,limite2;
    uvria_CXGSVector32 impulso;
    float desconhecido_210[3];
    uvria_CXGSVector32 impulso_extra;
    float desconhecido_228,distancia_choque,distancia_parede,desconhecido_234;
    uint8_t desconhecido_238,desconhecido_239[3];
    uvria_CelulaCorpo_2 *celula;
    uint32_t desconhecido_240; uintptr_t desconhecido_244, desconhecido_248, desconhecido_24c, desconhecido_250;
} uvria_CorpoRigid_2;
UVRIA_LAYOUT32(uvria_HullCorpo_2,raio,0x2c);
UVRIA_LAYOUT32(uvria_HullCorpo_2,modelo,0x40);
UVRIA_LAYOUT32(uvria_HullCorpo_2,eixos,0x70);
UVRIA_TAMANHO32(uvria_HullCorpo_2,0x108);
UVRIA_LAYOUT32(uvria_CorpoRigid_2,hull,0x70);
UVRIA_LAYOUT32(uvria_CorpoRigid_2,dorme,0x178);
UVRIA_LAYOUT32(uvria_CorpoRigid_2,inv_massa,0x1dc);
UVRIA_LAYOUT32(uvria_CorpoRigid_2,impulso_extra,0x21c);
UVRIA_LAYOUT32(uvria_CorpoRigid_2,celula,0x23c);
UVRIA_TAMANHO32(uvria_CorpoRigid_2,0x254);

typedef struct {
    uvria_CXGSVector32 ponto,normal;
    uint8_t desconhecido_18[8 + UVRIA_PONTEIROS(1)];
    uint16_t material,desconhecido_22;
} uvria_HitCorpo_2;
UVRIA_TAMANHO32(uvria_HitCorpo_2,36);
UVRIA_JOGO(dado_00934284) extern uvria_HitCorpo_2 uvria_hits_corpo[200];
UVRIA_JOGO(_ZN8CXGSHull17GetCollisionDepthERK12CXGSVector32S2_) extern float uvria_CXGSHull_GetCollisionDepth(uvria_HullCorpo_2 *,const uvria_CXGSVector32 *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN13CXGSRigidBody23DoWallCollisionResponseEP8CXGSPhysP12CXGSVector32S3_tf) extern void uvria_CXGSRigidBody_DoWallCollisionResponse(uvria_CorpoRigid_2 *,uvria_CXGSPhys *,uvria_CXGSVector32 *,uvria_CXGSVector32 *,uint16_t,float);
UVRIA_JOGO(_ZN8CXGSHull8FindHitsEP10CXGSKDTreeP11TXGSHitInfoiPFbtE) extern int uvria_CXGSHull_FindHits(uvria_HullCorpo_2 *,void *,uvria_HitCorpo_2 *,int,bool (*)(uint16_t));
UVRIA_JOGO(_ZN8CXGSHull11SetPositionERK12CXGSVector32) extern void uvria_CXGSHull_SetPosition(uvria_HullCorpo_2 *,const uvria_CXGSVector32 *);
UVRIA_JOGO(func_00443ccc) extern bool uvria_CXGSRigidBody_aceita_material(uint16_t);
UVRIA_JOGO(_ZN8CXGSHullC1EP9CXGSModelPKcPK12CXGSVector32) extern uvria_HullCorpo_2 *uvria_CXGSHull_cria(uvria_HullCorpo_2 *,void *,const char *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,const uvria_CXGSMatrix32 *,float);

static uvria_CXGSVector32 soma(uvria_CXGSVector32 a,uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.x+b.x,a.y+b.y,a.z+b.z};
}
static uvria_CXGSVector32 sub(uvria_CXGSVector32 a,uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.x-b.x,a.y-b.y,a.z-b.z};
}
static uvria_CXGSVector32 multiplica(uvria_CXGSVector32 a,float s)
{
    return (uvria_CXGSVector32){a.x*s,a.y*s,a.z*s};
}
static uvria_CXGSVector32 cruz(uvria_CXGSVector32 a,uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}
static float modulo2(uvria_CXGSVector32 a)
{
    return (a.x*a.x+a.y*a.y)+a.z*a.z;
}
static void precalcula(uvria_CorpoRigid_2 *c)
{
    c->inv_massa=1.0f/c->massa;
    c->gravidade_passo=multiplica(multiplica(c->gravidade,c->massa),c->passo);
    float m=c->inercia*c->massa;
    c->inv_inercia=1.0f/m;
    c->coef_passo1=c->coef_angular1/m;c->coef_passo2=c->coef_angular2/m;
    c->arrasto_passo=c->arrasto*c->passo;
    if(c->limita){float limite=c->hull.raio*0.8f/c->passo;c->limite_passo=limite;c->limite2=limite*limite;}
    else c->limite_passo=c->limite2=__builtin_inff();
    c->pede_precalc=0;
}

/* _ZN13CXGSRigidBody12ForcePrecalcEv @00441d54 */
void uvria_CXGSRigidBody_ForcePrecalc(uvria_CorpoRigid_2 *este)
{
    precalcula(este);
}

/* _ZN13CXGSRigidBody7SetMassEf @00441eb0 */
void uvria_CXGSRigidBody_SetMass(uvria_CorpoRigid_2 *este,float massa)
{
    este->massa=massa;precalcula(este);
}

/* _ZN13CXGSRigidBody15ApplyWorldForceERK12CXGSVector32S2_b @0044209c */
void uvria_CXGSRigidBody_ApplyWorldForce(uvria_CorpoRigid_2 *este,const uvria_CXGSVector32 *f,const uvria_CXGSVector32 *p,bool extra)
{
    uvria_CXGSVector32 v=multiplica(*f,este->inv_massa);
    este->impulso=soma(v,este->impulso);
    este->velocidade=soma(v,este->velocidade);
    if(extra)este->impulso_extra=soma(v,este->impulso_extra);
    uvria_CXGSVector32 torque=multiplica(cruz(sub(*p,este->posicao),*f),este->inv_inercia);
    este->angular=soma(torque,este->angular);
    este->dorme=0;
}

/* _ZN13CXGSRigidBody14ApplyBodyForceERK12CXGSVector32S2_ @00442470 */
void uvria_CXGSRigidBody_ApplyBodyForce(uvria_CorpoRigid_2 *este,const uvria_CXGSVector32 *f,const uvria_CXGSVector32 *p)
{
    uvria_CXGSVector32 c=cruz(*p,*f);
    float x=este->q[0],y=este->q[1],z=este->q[2],w=este->q[3];
    float tx=(c.x*(-(y*y)-z*z)+c.y*(x*y-z*w))+c.z*(x*z+y*w);
    float ty=c.z*(y*z-x*w)+(c.y*(-(x*x)-z*z)+c.x*(x*y+z*w));
    float tz=c.z*(-(y*y)-x*x)+(c.x*(x*z-y*w)+c.y*(y*z+x*w));
    este->angular.x=este->angular.x+este->inv_inercia*(c.x+(tx+tx));
    este->angular.y=este->angular.y+este->inv_inercia*(c.y+(ty+ty));
    este->angular.z=este->angular.z+este->inv_inercia*(c.z+(tz+tz));
    uvria_CXGSVector32 *m=este->hull.eixos;
    uvria_CXGSVector32 forca=soma(soma(multiplica(m[2],f->x),multiplica(m[0],f->y)),multiplica(m[1],f->z));
    uvria_CXGSVector32 v=multiplica(forca,este->inv_massa);
    este->impulso=soma(v,este->impulso);este->velocidade=soma(v,este->velocidade);este->dorme=0;
}

/* _ZN13CXGSRigidBody15ProcessWallHitsEP8CXGSPhysi @00443950
 * Prova adicional (600 casos, 98%): normais NaN por bits 0x7fc00000,
 * cobrindo a primeira chamada sqrtf de contingência. A segunda só ocorre
 * após n2>1: sqrt de número positivo não é NaN, ramo impossível.
*/
void uvria_CXGSRigidBody_ProcessWallHits(uvria_CorpoRigid_2 *este,uvria_CXGSPhys *fisica,int total)
{
    este->distancia_parede=0;
    uvria_CXGSVector32 p={0},normal={0};
    for(int i=0;i<total;i++){
        p=soma(uvria_hits_corpo[i].ponto,p);
        normal=soma(normal,uvria_hits_corpo[i].normal);
    }
    float n2=modulo2(normal),inv=1.0f/(float)total;
    p=multiplica(p,inv);
    normal=multiplica(normal,1.0f/__builtin_sqrtf(n2));
    float prof=uvria_CXGSHull_GetCollisionDepth(&este->hull,&p,&normal);
    este->deslocamento_colisao=soma(multiplica(normal,prof),este->deslocamento_colisao);
    if(n2>1.0f)inv=1.0f/__builtin_sqrtf(n2);
    for(int i=0;i<total;i++){
        uvria_HitCorpo_2 *h=&uvria_hits_corpo[i];
        uvria_CXGSRigidBody_DoWallCollisionResponse(este,fisica,&h->normal,&h->ponto,h->material,inv);
    }
}

/* _ZN13CXGSRigidBody11DoCollisionEP8CXGSPhysP10CXGSKDTree @00443b60
 * A contingência sqrtf não pode ser alcançada após v2>limite2: se v2
 * é NaN, a original retorna; a soma de quadrados não é negativa.
 * Provas adicionais: limite NaN (600 casos, mutante conversão 0->1
 * rejeitado no caso 6), e limites -4,-1,0,1,4 (600 iguais).
 * Mutante 2147483648.0f->2147483648.5f arredonda ao mesmo float.
*/
int uvria_CXGSRigidBody_DoCollision(uvria_CorpoRigid_2 *este,uvria_CXGSPhys *fisica,void *kd)
{
    (void)fisica;
    int achou=uvria_CXGSHull_FindHits(&este->hull,kd,uvria_hits_corpo,200,uvria_CXGSRigidBody_aceita_material);
    if(achou>0)return achou;
    float v2=modulo2(este->velocidade);
    if(!(v2>este->limite2))return achou;
    float v=__builtin_sqrtf(v2),quociente=v/este->limite_passo;
    int32_t qt=quociente!=quociente?0:quociente>=2147483648.0f?INT32_MAX:quociente<=-2147483648.0f?INT32_MIN:(int32_t)quociente;
    int32_t passos=(int32_t)((uint32_t)qt+1);
    uvria_CXGSVector32 p=este->posicao,d=multiplica(este->velocidade,este->limite_passo*este->passo/v);
    do{
        p=soma(d,p);
        uvria_CXGSHull_SetPosition(&este->hull,&p);
        achou=uvria_CXGSHull_FindHits(&este->hull,kd,uvria_hits_corpo,200,uvria_CXGSRigidBody_aceita_material);
        if(passos<2)return achou;
        --passos;
    }while(achou<1);
    return achou;
}

/* _ZN13CXGSRigidBodyC2EfP9CXGSModelPKc @00441b84
 * Zeros pelo tamanho real do campo: antigo mutante de 4->5 sobrescrevia
 * inercia antes da atribuição original e não mudava resultado, mas seria
 * escrita além do vetor C. */
uvria_CorpoRigid_2 *uvria_CXGSRigidBody_cria(uvria_CorpoRigid_2 *este,float passo,void *modelo,const char *nome)
{
    uvria_CXGSHull_cria(&este->hull,modelo,nome,NULL);
    este->posicao=(uvria_CXGSVector32){0};
    este->q[0]=este->q[1]=este->q[2]=0;este->q[3]=1;
    este->velocidade=este->angular=(uvria_CXGSVector32){0};
    este->gravidade=(uvria_CXGSVector32){0,-9.8f,0};
    memset(este->desconhecido_40,0,sizeof este->desconhecido_40);
    este->inercia=0.16666667f;este->massa=1;este->arrasto=este->desconhecido_5c=0;
    este->passo=passo;este->deslocamento_modelo=(uvria_CXGSVector32){0};
    este->dorme=0;este->renderiza=este->desconhecido_17a=este->limita=este->desconhecido_17c=1;
    este->escala=(uvria_CXGSVector32){1,1,1};
    memset(este->desconhecido_18c,0,sizeof este->desconhecido_18c);
    este->deslocamento_colisao=(uvria_CXGSVector32){0};
    este->coef_angular1=este->coef_angular2=este->coef_angular3=1;
    este->material=-1;este->desconhecido_1d8=1;este->pede_precalc=0;este->inv_massa=1;
    este->gravidade_passo=(uvria_CXGSVector32){passo*0.0f,passo*(-9.8f),passo*0.0f};
    este->inv_inercia=6.0f;
    este->coef_passo1=este->coef_angular1/0.16666667f;este->coef_passo2=este->coef_angular2/0.16666667f;
    este->arrasto_passo=este->arrasto*passo;
    este->limite_passo=este->hull.raio*0.8f/passo;este->limite2=este->limite_passo*este->limite_passo;
    este->impulso=este->impulso_extra=(uvria_CXGSVector32){0};
    memset(este->desconhecido_210,0,sizeof este->desconhecido_210);
    este->desconhecido_228=este->desconhecido_234=0;
    este->distancia_choque=este->distancia_parede=__builtin_inff();
    este->desconhecido_238=1;
    este->desconhecido_240=este->desconhecido_244=este->desconhecido_24c=0;
    return este;
}

/* _ZN13CXGSRigidBody6RenderEv @00444398 */
void uvria_CXGSRigidBody_Render(uvria_CorpoRigid_2 *este)
{
    if(!este->renderiza)return;
    uvria_CXGSVector32 *v=este->hull.eixos;
    uvria_CXGSVector32 p=soma(soma(soma(multiplica(v[2],este->deslocamento_modelo.x),multiplica(v[0],este->deslocamento_modelo.y)),multiplica(v[1],este->deslocamento_modelo.z)),este->posicao);
    uvria_CXGSMatrix32 m={{{v[2].x,v[2].y,v[2].z,0},{v[0].x,v[0].y,v[0].z,0},{v[1].x,v[1].y,v[1].z,0},{p.x,p.y,p.z,1}}};
    uvria_CXGSModel_Render(este->hull.modelo,&m,-1.0f);
}
