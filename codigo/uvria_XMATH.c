/* Matemática de campo: ângulos, vetores em ponto fixo e limites de coordenadas. */
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
static int32_t soma32(int32_t a,int32_t b){return (int32_t)((uint32_t)a+(uint32_t)b);}
static int32_t sub32(int32_t a,int32_t b){return (int32_t)((uint32_t)a-(uint32_t)b);}
static int32_t mul32(int32_t a,int32_t b){return (int32_t)((uint32_t)a*(uint32_t)b);}
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t a,int32_t b);
/* Mantém inclusive a entrega da divisão por zero ao manipulador da biblioteca original. */
static int32_t div32(int32_t a,int32_t b){return uvria_divisao_inteira(a,b);}
static int32_t abs32(int32_t x){return x<0?sub32(0,x):x;}
static int32_t inteiro_float(float x){
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return x==x?(int32_t)x:0;
}
static int32_t limita_i(int32_t v,int32_t min,int32_t max){return v<min?min:v>max?max:v;}
static float limita_f(float v,float min,float max){return v<min?min:v>max?max:v;}
UVRIA_JOGO(__modsi3) extern int32_t uvria_resto_inteiro(int32_t dividendo,int32_t divisor);
int32_t uvria_XMATH_Mag3D(const uvria_TPoint3D *p);

/* _Z12XMATH_ArcTanii @00152be4 */
int32_t uvria_XMATH_ArcTan(int32_t y,int32_t x)
{
    if(!(x||y))return 0;
    float rad=atan2f((float)y,(float)x);
    return inteiro_float(rad*(-8192.0f)/0x1.921fb6p1f+4096.0f)&0x3fff;
}
static int32_t fracao_recorte(int32_t limite,int32_t inicio,int32_t fim)
{
    int32_t distancia=sub32(limite,inicio),extensao=sub32(fim,inicio);
    if(abs32(distancia)>0x100000){distancia/=32;extensao/=32;}
    return div32(mul32(distancia,1024),extensao);
}
/* _Z17XMATH_ClipVectorXP6TPointS0_i @00153d3c */
void uvria_XMATH_ClipVectorX(const uvria_TPoint *inicio,uvria_TPoint *fim,int32_t limite)
{
    if(fim->x==inicio->x)return;
    int32_t f=fracao_recorte(limite,inicio->x,fim->x);
    fim->x=limite;fim->y=soma32(inicio->y,mul32(sub32(fim->y,inicio->y),f)/1024);
}
/* _Z17XMATH_ClipVectorYP6TPointS0_i @00153dc8 */
void uvria_XMATH_ClipVectorY(const uvria_TPoint *inicio,uvria_TPoint *fim,int32_t limite)
{
    if(fim->y==inicio->y)return;
    int32_t f=fracao_recorte(limite,inicio->y,fim->y);
    fim->y=limite;fim->x=soma32(inicio->x,mul32(sub32(fim->x,inicio->x),f)/1024);
}
/* _Z16XMATH_Distance3DPK8TPoint3DS1_ @00154d10 */
int32_t uvria_XMATH_Distance3D(const uvria_TPoint3D *a,const uvria_TPoint3D *b)
{
    uvria_TPoint3D delta={sub32(a->x,b->x),sub32(a->y,b->y),sub32(a->z,b->z)};
    return uvria_XMATH_Mag3D(&delta);
}
/* _Z27XMATH_InterpolateClampFloatfffff @00154fbc */
float uvria_XMATH_InterpolateClampFloat(float v,float a,float b,float inicio,float fim)
{
    if(a==b)return inicio;
    float x=a<b?limita_f(v,a,b):limita_f(v,b,a);
    return ((fim-inicio)*(x-a))/(b-a)+inicio;
}
/* _Z11XMATH_Powerii @00155f10
*/
int32_t uvria_XMATH_Power(int32_t base,int32_t expoente)
{
    uint32_t r=1,fator=(uint32_t)base;
    for(uint32_t n=(uint32_t)expoente;n;n>>=1){if(n&1u)r*=fator;fator*=fator;}
    return (int32_t)r;
}
/* _Z11XMATH_Clampiii @00155fb8 */
int32_t uvria_XMATH_Clamp(int32_t v,int32_t minimo,int32_t maximo){return limita_i(v,minimo,maximo);}
/* _Z16XMATH_ClampFloatfff @00155ff0 */
float uvria_XMATH_ClampFloat(float v,float minimo,float maximo){return limita_f(v,minimo,maximo);}
/* _Z15XMATH_WrapFloatfff @00156020 */
float uvria_XMATH_WrapFloat(float v,float inicio,float fim)
{
    float volta=fim-inicio;
    float x=(float)((double)inicio+fmod((double)(v-inicio),(double)volta));
    return x<inicio?volta+x:x;
}
/* _Z10XMATH_Wrapiii @00156078 */
int32_t uvria_XMATH_Wrap(int32_t v,int32_t inicio,int32_t fim)
{
    int32_t resto=uvria_resto_inteiro(sub32(v,inicio),sub32(fim,inicio));
    return soma32(resto<0?fim:inicio,resto);
}
/* _Z15XMATH_WrapLimitiii @001560a0 */
int32_t uvria_XMATH_WrapLimit(int32_t v,int32_t minimo,int32_t maximo)
{
    if(v<minimo)return maximo;
    return v>maximo?minimo:v;
}
static int32_t quadrado_2d(int32_t x,int32_t y)
{
    x/=1024;y/=1024;
    return soma32(1,soma32(mul32(x,x),mul32(y,y)));
}
/* _Z11XMATH_MagSqPK6TPoint @001560c0 */
int32_t uvria_XMATH_MagSq(const uvria_TPoint *p){return quadrado_2d(p->x,p->y);}
/* _Z16XMATH_DistanceSqPK6TPointS1_ @0015617c */
int32_t uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b){return quadrado_2d(sub32(a->x,b->x),sub32(a->y,b->y));}
/* _Z17XMATH_Interpolateiiiii @00156268 */
int32_t uvria_XMATH_Interpolate(int32_t v,int32_t a,int32_t b,int32_t inicio,int32_t fim)
{
    return soma32(inicio,div32(mul32(sub32(fim,inicio),sub32(v,a)),sub32(b,a)));
}
/* _Z22XMATH_InterpolateFloatfffff @001562c8 */
float uvria_XMATH_InterpolateFloat(float v,float a,float b,float inicio,float fim){return ((v-a)*(fim-inicio))/(b-a)+inicio;}
/* _Z22XMATH_InterpolateClampiiiii @001562fc */
int32_t uvria_XMATH_InterpolateClamp(int32_t v,int32_t a,int32_t b,int32_t inicio,int32_t fim)
{
    if(a==b)return inicio;
    int32_t x=a<b?limita_i(v,a,b):limita_i(v,b,a);
    float f=(float)sub32(x,a)/(float)sub32(b,a);
    return inteiro_float((float)inicio+(float)sub32(fim,inicio)*f);
}
/* _Z15XMATH_SetupRectP5TRectffff @00156bd4 */
void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura)
{
    r->x=x;r->y=y;r->largura=largura;r->altura=altura;
}
/* _Z13XMATH_RGBDiffjj @00156c94 : a soma ponderada de quadrados é sempre não negativa. */
int32_t uvria_XMATH_RGBDiff(uint32_t a,uint32_t b)
{
    int db=(int)(a&255u)-(int)(b&255u),dg=(int)((a>>8)&255u)-(int)((b>>8)&255u),dr=(int)((a>>16)&255u)-(int)((b>>16)&255u);
    return (int32_t)sqrt((double)(float)(4*dg*dg+2*db*db+3*dr*dr));
}
/* _Z10XMATH_MaxFff @00156d0c */
float uvria_XMATH_MaxF(float a,float b){return a>b?a:b;}
/* _Z10XMATH_MinFff @00156d28 */
float uvria_XMATH_MinF(float a,float b){return a<b?a:b;}
/* _Z20XMATH_IsCrossingLineiii @00156d44 */
bool uvria_XMATH_IsCrossingLine(int32_t a,int32_t b,int32_t linha){return (a<linha&&linha<b)||(b<linha&&linha<a);}
/* _Z20XMATH_CountNumDigitsi @00157030 : o valor mínimo em complemento de dois é tratado como um dígito na original. */
int32_t uvria_XMATH_CountNumDigits(int32_t n)
{
    int32_t d=1;n=abs32(n);while(n>9){n/=10;++d;}return d;
}
/* _Z20XMATH_RoundToNearestii @00157070 */
int32_t uvria_XMATH_RoundToNearest(int32_t v,int32_t passo)
{
    int32_t r=uvria_resto_inteiro(v,passo),truncado=sub32(v,r);
    return r>passo/2?soma32(truncado,passo):truncado;
}

/* O motor reduz os eixos na ordem X, Y, Z para manter a soma dos quadrados em 32 bits. */
static int32_t reduz_eixos(uvria_TPoint3D *p,int dimensoes)
{
    int32_t escala=1;
    for(int eixo=0;eixo<dimensoes;++eixo){
        int32_t *coordenada=eixo==0?&p->x:eixo==1?&p->y:&p->z;
        while(abs32(*coordenada)>0x6880){
            p->x/=4;p->y/=4;if(dimensoes==3)p->z/=4;escala=mul32(escala,4);
        }
    }
    return escala;
}
static int32_t soma_quadrados(uvria_TPoint3D p,int dimensoes)
{
    int32_t xy=soma32(mul32(p.x,p.x),mul32(p.y,p.y));
    return dimensoes==3?soma32(xy,mul32(p.z,p.z)):xy;
}
static int32_t raiz_reduzida(int32_t quadrado)
{
    double r=sqrt((double)(float)quadrado);
    return r==r?(int32_t)r:0;
}
static uvria_TPoint3D normaliza(uvria_TPoint3D p,int32_t comprimento,int dimensoes,bool manter_z)
{
    reduz_eixos(&p,dimensoes);
    int32_t q=soma_quadrados(p,dimensoes);
    if(!q)return (uvria_TPoint3D){0,comprimento,0};
    int32_t divisor=raiz_reduzida(q);
    while(abs32(comprimento)>0x6880){comprimento/=4;divisor/=4;}
    if(!divisor && !manter_z)return (uvria_TPoint3D){0,comprimento,0};
    p.x=div32(mul32(p.x,comprimento),divisor);
    p.y=div32(mul32(p.y,comprimento),divisor);
    if(dimensoes==3)p.z=div32(mul32(p.z,comprimento),divisor);
    return p;
}
/* _Z15XMATH_NormalizeP8TPoint3Di @00152e44
*/
void uvria_XMATH_Normalize3D(uvria_TPoint3D *p,int32_t comprimento){*p=normaliza(*p,comprimento,3,false);}
/* _Z15XMATH_NormalizeP6TPointi @0015307c : a redução em dois eixos mantém a soma dos quadrados não negativa, sem chamar o fallback de sqrt. */
void uvria_XMATH_Normalize(uvria_TPoint *p,int32_t comprimento)
{
    uvria_TPoint3D r=normaliza((uvria_TPoint3D){p->x,p->y,0},comprimento,2,false);
    p->x=r.x;p->y=r.y;
}
/* _Z15XMATH_Normalize8TPoint3Di @00153218
*/
uvria_TPoint3D uvria_XMATH_Normalize_ponto3(uvria_TPoint3D p,int32_t comprimento){return normaliza(p,comprimento,3,false);}
/* _Z17XMATH_Normalize2D8TPoint3Di @00153444 : raiz de uma soma de dois quadrados reduzidos. */
uvria_TPoint3D uvria_XMATH_Normalize2D(uvria_TPoint3D p,int32_t comprimento){return normaliza(p,comprimento,2,true);}
/* _Z15XMATH_Normalize6TPointi @001535cc : raiz de uma soma de dois quadrados reduzidos. */
uvria_TPoint uvria_XMATH_Normalize_ponto2(uvria_TPoint p,int32_t comprimento)
{
    uvria_TPoint3D r=normaliza((uvria_TPoint3D){p.x,p.y,0},comprimento,2,false);
    return (uvria_TPoint){r.x,r.y};
}
/* _Z19XMATH_LineIntersectPK6TPointS1_S1_PS_Pi @00153fac */
void uvria_XMATH_LineIntersect(const uvria_TPoint *a,const uvria_TPoint *b,const uvria_TPoint *p,uvria_TPoint *saida,int32_t *fator)
{
    int32_t dx=sub32(b->x,a->x),x=dx/2048,y=sub32(b->y,a->y)/2048;
    int32_t l2=soma32(mul32(x,x),mul32(y,y));
    int32_t prod=soma32(mul32(sub32(p->x,a->x)/2048,x),mul32(sub32(p->y,a->y)/2048,y));
    int32_t f=div32(mul32(prod,1024),l2?l2:1);
    saida->x=soma32(a->x,mul32(f,dx)/1024);
    saida->y=soma32(a->y,mul32(f,sub32(b->y,a->y))/1024);
    *fator=f;
}
static int32_t modulo_vetor(uvria_TPoint3D p,int dimensoes)
{
    int32_t escala=reduz_eixos(&p,dimensoes);
    return mul32(raiz_reduzida(soma_quadrados(p,dimensoes)),escala);
}
/* _Z14XMATH_DistancePK6TPointS1_ @00154204 : raiz de uma soma de dois quadrados reduzidos. */
int32_t uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b)
{
    return modulo_vetor((uvria_TPoint3D){sub32(a->x,b->x),sub32(a->y,b->y),0},2);
}
/* _Z23XMATH_LineLineIntersectPK6TPointS1_S1_S1_PS_ @00154434 */
bool uvria_XMATH_LineLineIntersect(const uvria_TPoint *a,const uvria_TPoint *b,const uvria_TPoint *c,const uvria_TPoint *d,uvria_TPoint *saida)
{
    float ax=(float)a->x/2048.0f,ay=(float)a->y/2048.0f,bx=(float)b->x/2048.0f,by=(float)b->y/2048.0f;
    float cx=(float)c->x/2048.0f,cy=(float)c->y/2048.0f,dx=(float)d->x/2048.0f,dy=(float)d->y/2048.0f;
    float x1=bx-ax,y1=by-ay,x2=dx-cx,y2=dy-cy,det=y1*x2-x1*y2;
    if(det==0.0f){if(saida!=a)*saida=*a;return false;}
    float k2=cy*dx-cx*dy,k1=ay*bx-ax*by;
    saida->x=inteiro_float(((x1*k2-k1*x2)/det)*2048.0f);
    saida->y=inteiro_float(((y1*k2-k1*y2)/det)*2048.0f);
    return true;
}
/* _Z9XMATH_MagPK6TPoint @00154520 : a soma dos quadrados reduzidos não é negativa. */
int32_t uvria_XMATH_Mag(const uvria_TPoint *p){return modulo_vetor((uvria_TPoint3D){p->x,p->y,0},2);}
/* _Z11XMATH_Mag3DPK8TPoint3D @0015461c
*/
int32_t uvria_XMATH_Mag3D(const uvria_TPoint3D *p){return modulo_vetor(*p,3);}
static int32_t desloca_sinal(int32_t n,uint32_t casas)
{
    casas&=255;
    if(casas>=32)return n<0?-1:0;
    return n>>casas;
}
static uvria_TPoint projeta(int32_t angulo,int32_t distancia)
{
    uint32_t casas=14;
    while(abs32(distancia)>65536){distancia/=2;--casas;}
    float rad=(float)mul32(angulo,2)*0x1.921fb6p1f*0x1p-14f;
    int32_t seno=inteiro_float(sinf(rad)*16384.0f),cosseno=inteiro_float(cosf(rad)*16384.0f);
    return (uvria_TPoint){desloca_sinal(mul32(seno,distancia),casas),desloca_sinal(mul32(cosseno,sub32(0,distancia)),casas)};
}
/* _Z13XMATH_Projectii @00154798 */
uvria_TPoint uvria_XMATH_Project(int32_t angulo,int32_t distancia){return projeta(angulo,distancia);}
/* _Z18XMATH_PointProject6TPointii @00154880 : a área de retorno não é o temporário da própria função. */
uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem,int32_t angulo,int32_t distancia)
{
    uvria_TPoint d=projeta(angulo,distancia);return (uvria_TPoint){soma32(origem.x,d.x),soma32(origem.y,d.y)};
}
/* _Z18XMATH_PointProject8TPoint3Dii @001549a8 : a área de retorno não é o temporário da própria função. */
uvria_TPoint3D uvria_XMATH_PointProject_3D(uvria_TPoint3D origem,int32_t angulo,int32_t distancia)
{
    uvria_TPoint d=projeta(angulo,distancia);return (uvria_TPoint3D){soma32(origem.x,d.x),soma32(origem.y,d.y),origem.z};
}
/* _Z27XMATH_InterpolateClampColorfffjj @00154da8 */
uint32_t uvria_XMATH_InterpolateClampColor(float v,float a,float b,uint32_t inicial,uint32_t final)
{
    float x=a<b?limita_f(v,a,b):limita_f(v,b,a);
    uint32_t cor=0;
    for(unsigned i=0;i<32;i+=8){
        float ca=(float)((inicial>>i)&255u)/255.0f,cb=(float)((final>>i)&255u)/255.0f;
        float c=a==b?ca:ca+((cb-ca)*(x-a))/(b-a);
        cor|=(uint32_t)inteiro_float(c*255.0f)<<i;
    }
    return cor;
}
/* _Z12XMATH_BitSumj @00155028 */
int32_t uvria_XMATH_BitSum(uint32_t bits)
{
    int32_t total=0;
    while(bits){bits&=bits-1u;++total;}
    return total;
}
/* _Z17XMATH_RotatePointP6TPointi @001556e8 */
uvria_TPoint uvria_XMATH_RotatePoint(const uvria_TPoint *p,int32_t angulo)
{
    float rad=(float)mul32(angulo,2)*0x1.921fb6p1f*0x1p-14f;
    float seno=(float)inteiro_float(sinf(rad)*16384.0f),cosseno=(float)inteiro_float(cosf(rad)*16384.0f);
    float x=(float)p->x,y=(float)p->y;
    return (uvria_TPoint){inteiro_float((x*cosseno-y*seno)*0x1p-14f),inteiro_float((seno*x+cosseno*y)*0x1p-14f)};
}
typedef struct { int32_t x,y,z,w; } uvria_TQuat;
UVRIA_JOGO(_Z17XMATH_EulerToQuatiiiP5TQuat) extern void uvria_XMATH_EulerToQuat(int32_t x,int32_t z,int32_t y,uvria_TQuat *saida);
UVRIA_JOGO(_Z15XMATH_QuatSlerpP5TQuatS0_S0_i) extern void uvria_XMATH_QuatSlerp(uvria_TQuat *saida,const uvria_TQuat *a,const uvria_TQuat *b,int32_t peso);
static void normaliza_quat(uvria_TQuat *q)
{
    int32_t norma=raiz_reduzida(soma32(soma32(mul32(q->x,q->x),mul32(q->y,q->y)),soma32(mul32(q->z,q->z),mul32(q->w,q->w))));
    if(!norma){*q=(uvria_TQuat){0,0,0,4096};return;}
    q->w=uvria_divisao_inteira(mul32(q->w,4096),norma);
    q->x=uvria_divisao_inteira(mul32(q->x,4096),norma);
    q->y=uvria_divisao_inteira(mul32(q->y,4096),norma);
    q->z=uvria_divisao_inteira(mul32(q->z,4096),norma);
}
static int32_t prod_quat(int32_t a,int32_t b){return mul32(a,b)>>12;}
/* _Z21XMATH_QuatRotateEulerP5TQuatP8TPoint3D @001557b0 */
void uvria_XMATH_QuatRotateEuler(uvria_TQuat *q,const uvria_TPoint3D *angulos)
{
    uvria_TQuat giro;
    uvria_XMATH_EulerToQuat(sub32(0,angulos->x)&65535,sub32(0,angulos->z)&65535,sub32(0,angulos->y)&65535,&giro);
    normaliza_quat(&giro);
    uvria_TQuat a=*q,g=giro;
    q->x=soma32(soma32(prod_quat(g.w,a.x),prod_quat(g.x,a.w)),sub32(prod_quat(g.y,a.z),prod_quat(g.z,a.y)));
    q->y=soma32(soma32(prod_quat(g.w,a.y),prod_quat(g.y,a.w)),sub32(prod_quat(g.z,a.x),prod_quat(g.x,a.z)));
    q->z=soma32(soma32(prod_quat(g.w,a.z),prod_quat(g.z,a.w)),sub32(prod_quat(g.x,a.y),prod_quat(g.y,a.x)));
    q->w=sub32(prod_quat(g.w,a.w),soma32(prod_quat(g.x,a.x),soma32(prod_quat(g.y,a.y),prod_quat(g.z,a.z))));
    normaliza_quat(q);
}
/* _Z15XMATH_QuatBlendP5TQuatS0_S0_i @00155d6c */
void uvria_XMATH_QuatBlend(uvria_TQuat *saida,const uvria_TQuat *a,const uvria_TQuat *b,int32_t peso)
{
    uvria_XMATH_QuatSlerp(saida,a,b,peso);normaliza_quat(saida);
}
static float peso_seno(float rad)
{
    int32_t k=inteiro_float(sinf(rad)*16384.0f);
    return (float)limita_i(k,0,16384)*0x1p-14f;
}
/* _Z25XMATH_SinInterpolateClampiiiii @00156378 : o limite maior que 16384 é inalcançável para seno real. */
int32_t uvria_XMATH_SinInterpolateClamp(int32_t v,int32_t a,int32_t b,int32_t inicio,int32_t fim)
{
    float rad=0;
    if(a!=b){
        int32_t x=a<b?limita_i(v,a,b):limita_i(v,b,a);
        float fracao=(float)sub32(x,a)/(float)sub32(b,a);
        int32_t fase=inteiro_float(fracao*4096.0f);
        rad=(float)mul32(fase,2)*0x1.921fb6p1f*0x1p-14f;
    }
    return inteiro_float((float)inicio+(float)sub32(fim,inicio)*peso_seno(rad));
}
/* _Z30XMATH_SinInterpolateClampFloatfffff @00156490 : o limite maior que 16384 é inalcançável para seno real. */
float uvria_XMATH_SinInterpolateClampFloat(float v,float a,float b,float inicio,float fim)
{
    float rad=0.0f;
    if(a!=b){
        float x=a<b?limita_f(v,a,b):limita_f(v,b,a);
        float fase=((x-a)*4096.0f)/(b-a)+0.0f;
        rad=(fase+fase)*0x1.921fb6p1f*0x1p-14f;
    }
    int32_t k=limita_i(inteiro_float(sinf(rad)*16384.0f),0,16384);
    return (fim-inicio)*(float)k*0x1p-14f+inicio;
}
static int32_t interp_coordenada(int32_t v,int32_t a,int32_t b,int32_t c0,int32_t c1)
{
    int32_t inicio=c0/1024,fim=c1/1024,x=a<b?limita_i(v,a,b):limita_i(v,b,a);
    float f=a==b?0.0f:(float)sub32(x,a)/(float)sub32(b,a);
    return mul32(a==b?inicio:inteiro_float((float)inicio+(float)sub32(fim,inicio)*f),1024);
}
/* _Z22XMATH_InterpolatePos3DP8TPoint3DiiiS_S_ @001566bc */
void uvria_XMATH_InterpolatePos3D(uvria_TPoint3D *saida,int32_t v,int32_t a,int32_t b,uvria_TPoint3D inicio,uvria_TPoint3D fim)
{
    saida->x=interp_coordenada(v,a,b,inicio.x,fim.x);
    saida->y=interp_coordenada(v,a,b,inicio.y,fim.y);
    saida->z=interp_coordenada(v,a,b,inicio.z,fim.z);
}
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
/* _Z28XMATH_CreateRandomIndexArrayPii @00156f60
*/
void uvria_XMATH_CreateRandomIndexArray(int32_t *indices,int32_t total)
{
    for(int32_t i=0;i<total;++i)indices[i]=i;
    for(int32_t n=total;n>1;--n){
        int32_t k=uvria_XSYS_Random(n),escolhido=indices[k];indices[k]=indices[n-1];indices[n-1]=escolhido;
    }
}
