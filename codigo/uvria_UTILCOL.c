/* Colisão em ponto fixo: filtro de distância e amostragem de duas cápsulas. */
#include "uvria_pontos.h"
typedef struct {uint8_t inicio[0x14 + UVRIA_PONTEIROS(3)];void *jogadores[22];uint8_t desconhecido_6c[0x8e88-0x6c + UVRIA_PONTEIROS(76)];uvria_TPoint3D contato_a,contato_b;int raio_a,raio_b;} uvria_PartidaContatos;
UVRIA_LAYOUT32(uvria_PartidaContatos,contato_a,0x8e88);
UVRIA_JOGO(tGame) extern uvria_PartidaContatos uvria_tGame;
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int32_t uvria_XMATH_DistanceSq(const uvria_TPoint *,const uvria_TPoint *);
extern float sqrtf(float);
static int32_t sub32(int32_t a,int32_t b){return (int32_t)((uint32_t)a-(uint32_t)b);}
static int32_t inteiro(float x){if(x!=x)return 0;if(x>=0x1p31f)return INT32_MAX;if(x<=-0x1p31f)return INT32_MIN;return (int32_t)x;}
static uvria_CXGSVector32 passo(uvria_TPoint3D a,uvria_TPoint3D b){
    return (uvria_CXGSVector32){(float)sub32(b.x,a.x),(float)sub32(b.y,a.y),(float)sub32(b.z,a.z)};
}
static int divide(uvria_CXGSVector32 *v,int raio){
    float comprimento=sqrtf(v->x*v->x+v->y*v->y+v->z*v->z);
    int n=inteiro((comprimento+comprimento)/(float)raio+0.5f);
    if(n){v->x/=(float)n;v->y/=(float)n;v->z/=(float)n;}return n;
}

/* _Z21UTILCOL_RayCircleTestP6TPointiS0_S0_i @00309804 */
int uvria_UTILCOL_RayCircleTest(uvria_TPoint *centro,int raio,uvria_TPoint *origem,uvria_TPoint *direcao,int alcance)
{
    int32_t r=raio/256,l=alcance/256,filtro=(r+l)/4;
    uint32_t q=(uint32_t)filtro*(uint32_t)filtro;
    if(uvria_XMATH_DistanceSq(centro,origem)>(int32_t)(q+1u))return 0;
    int x=sub32(centro->x,origem->x)/256,y=sub32(centro->y,origem->y)/256;
    uint32_t d=(uint32_t)x*(uint32_t)x+(uint32_t)y*(uint32_t)y;
    if((uint32_t)alcance+255u>=511u){
        uint32_t proj=(uint32_t)direcao->x*(uint32_t)x+(uint32_t)direcao->y*(uint32_t)y;
        proj*=proj;d-=proj;
        if((int32_t)((uint32_t)l*(uint32_t)l)<(int32_t)(proj-d))return 0;
    }
    return (int32_t)d<=(int32_t)((uint32_t)r*(uint32_t)r);
}

/* _Z27UTILCOL_CapsuleCapsuleCheck8TPoint3DS_S_S_iiii @0030995c
 * As chamadas alternativas de sqrtf exigem NaN; somas de quadrados de diferenças inteiras finitas não geram NaN.
*/
int uvria_UTILCOL_CapsuleCapsuleCheck(uvria_TPoint3D a,uvria_TPoint3D b,uvria_TPoint3D c,uvria_TPoint3D d,int raio_a,int raio_b,int dado_a,int dado_b)
{
    (void)dado_a;(void)dado_b;uvria_CXGSVector32 da=passo(a,b),db=passo(c,d);
    int na=divide(&da,raio_a),nb=divide(&db,raio_b);
    float raio=(float)(int32_t)((uint32_t)raio_a+(uint32_t)raio_b),x=a.x,y=a.y,z=a.z;
    for(uint32_t i=0;na>=0 && i<=(uint32_t)na;i++){
        float u=c.x,v=c.y,w=c.z;
        for(uint32_t j=0;nb>=0 && j<=(uint32_t)nb;j++){
            float dx=x-u,dy=y-v,dz=z-w;
            if(dz*dz+(dy*dy+dx*dx)<raio*raio){
                uvria_tGame.contato_a=(uvria_TPoint3D){inteiro(x),inteiro(y),inteiro(z)};
                uvria_tGame.contato_b=(uvria_TPoint3D){inteiro(u),inteiro(v),inteiro(w)};
                uvria_tGame.raio_a=raio_a;uvria_tGame.raio_b=raio_b;return 1;
            }
            u+=db.x;v+=db.y;w+=db.z;
        }
        x+=da.x;y+=da.y;z+=da.z;
    }
    return 0;
}
