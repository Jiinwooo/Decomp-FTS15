/* Interação do dedo com a janela e o conteúdo rolável. */
#include "uvria_Scroller.h"
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *,float,float,float,float);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int,int,int,int,int);
UVRIA_JOGO(__modsi3) extern int32_t uvria_resto_inteiro(int32_t dividendo,int32_t divisor);
int uvria_ScrollerHelper_ProcessTouchPressDown(uvria_RolagemToque *,uvria_CXGSVector32x2,uvria_TRect);
int uvria_ScrollerHelper_ProcessTouchHeldDown(uvria_RolagemToque *,uvria_CXGSVector32x2);
static bool contem(uvria_TRect r,uvria_CXGSVector32x2 p)
{ return p.x>=r.x && p.x<=r.x+r.largura && p.y>=r.y && p.y<=r.y+r.altura; }
static float largura_efetiva(const uvria_RolagemToque *r)
{ float l=r->conteudo.largura;return !(r->direcao&1) && l<uvria_CContext_s_fViewportWidth?uvria_CContext_s_fViewportWidth:l; }

/* _Z29ScrollerHelper_ProcessTouchesP11CFEScroller7TPointF @00207698
*/
int uvria_ScrollerHelper_ProcessTouches(uvria_RolagemToque *r,uvria_CXGSVector32x2 p)
{
    float l=largura_efetiva(r);uvria_TRect janela=r->janela;
    if(janela.x==-1.0f){
        if(r->estilo==1) uvria_XMATH_SetupRect(&janela,r->conteudo.x,0,l,uvria_CContext_s_fViewportHeight);
        else uvria_XMATH_SetupRect(&janela,0,0,0,0);
    }
    if(uvria_CFETouchPointer_PressDown()==1) return uvria_ScrollerHelper_ProcessTouchPressDown(r,p,janela);
    if(uvria_CFETouchPointer_HeldDown()==1 && r->inicio_x!=-1.0f){uvria_ScrollerHelper_ProcessTouchHeldDown(r,p);return 0;}
    if(uvria_CFETouchPointer_Released()==1){
        if(r->inicio_x!=-1.0f){
            r->soltou_x=p.x;r->soltou_y=p.y;
            if((r->estilo&1) && r->rodou_y) r->inicio_x=r->inicio_y=r->soltou_x=r->soltou_y=-1.0f;
        }
    }else r->arrasta_x=r->arrasta_y=0;
    return 0;
}

/* _Z30ScrollerHelper_ProcessWrappingP11CFEScroller @00207884
*/
void uvria_ScrollerHelper_ProcessWrapping(uvria_RolagemToque *r)
{
    float l=largura_efetiva(r),a=r->conteudo.altura;
    if(!(r->direcao&2)){if(a<uvria_CContext_s_fViewportHeight)a=uvria_CContext_s_fViewportHeight;}
    else if(r->rodou_x){
        float meio=r->passo_x*0.5f;
        if(r->x>meio)r->x-=l;
        if(r->x<meio-l)r->x=l+r->x;
    }
    if((r->direcao&1) && r->rodou_y){
        float meio=r->passo_y*0.5f;
        if(r->y>meio)r->y-=a;
        if(r->y<meio-a)r->y=a+r->y;
    }
}

/* _Z36ScrollerHelper_ProcessSnapToBoundaryP11CFEScrolleri @0020797c
*/
void uvria_ScrollerHelper_ProcessSnapToBoundary(uvria_RolagemToque *r,int eixo)
{
    float fator=r->usa_fator?r->fator:1.0f,l=largura_efetiva(r);
    if(eixo==1 && (r->estilo&1) && !(r->direcao&1)){
        float sobra=r->conteudo.altura-r->janela.altura;
        if(r->y>0){
            float v=r->vel_y,k=uvria_XMATH_InterpolateClampFloat(r->y,30,0,8,0);
            r->vel_y=v>0?r->vel_y/k:-k;
        }else if(sobra>0 && __builtin_fabsf(r->y)>sobra){
            float v=r->vel_y,k=uvria_XMATH_InterpolateClampFloat(__builtin_fabsf(r->y)-sobra,30,0,8,0);
            r->vel_y=v<0?r->vel_y/k:k;
        }
    }else if(eixo==0 && (r->estilo&2) && !(r->direcao&2)){
        float falta=l-(r->x+uvria_CContext_s_fViewportWidth);
        if(__builtin_fabsf(r->x)<r->margem || __builtin_fabsf(falta)<r->margem)fator=1.0f;
        if(r->x<0)r->x=r->x+r->x*fator;
        else if(falta<0)r->x=r->x-falta*fator;
    }
}

/* _Z36ScrollerHelper_ProcessTouchPressDownP11CFEScroller7TPointF5TRect @00207d34
*/
int uvria_ScrollerHelper_ProcessTouchPressDown(uvria_RolagemToque *r,uvria_CXGSVector32x2 p,uvria_TRect janela)
{
    bool dentro=contem(janela,p);
    r->inicio_x=dentro?p.x:-1;r->inicio_y=dentro?p.y:-1;
    r->soltou_x=r->soltou_y=-1;
    r->origem_x=r->x;r->origem_y=r->y;
    if(!dentro)return 0;
    if(r->estilo&1){
        int resto=uvria_resto_inteiro((int)(0.5f-r->y),(int)r->passo_y);
        if(resto){float d=(float)resto;if(d<=r->passo_y*0.5f)r->origem_y=d+r->y;
        else if(d>r->passo_y*0.5f)r->origem_y=r->y-(r->passo_y-d);}
    }
    r->ultimo_x=p.x;r->ultimo_y=p.y;return 1;
}

/* _Z35ScrollerHelper_ProcessTouchHeldDownP11CFEScroller7TPointF @00207e70
*/
int uvria_ScrollerHelper_ProcessTouchHeldDown(uvria_RolagemToque *r,uvria_CXGSVector32x2 p)
{
    bool dentro=contem(r->conteudo,p);
    if(p.x-r->inicio_x!=0 && !r->rodou_y && (r->estilo&3)==2){
        if(dentro){r->arrasta_x=r->moveu=r->rodou_x=1;r->vel_x+=p.x-r->ultimo_x;}
        else if(r->direcao&2)r->arrasta_x=0;
    }
    float excesso=r->conteudo.altura-r->janela.altura;
    if((r->estilo&1) && excesso>0){
        if(dentro && r->ultimo_y>-1.0f){
            r->arrasta_y=r->rodou_y=1;r->vel_y=p.y-r->ultimo_y;
            if(r->vel_y!=0)r->moveu=1;else r->vel_x=0;
            if(r->y>0 || __builtin_fabsf(r->y)>excesso)
                r->vel_y/=(float)uvria_XMATH_InterpolateClamp((int)r->y,0,(int)uvria_CContext_s_fViewportHeight,2,8);
        }else if(r->direcao&1)r->arrasta_y=0;
    }
    r->ultimo_x=p.x;r->ultimo_y=p.y;return 0;
}
