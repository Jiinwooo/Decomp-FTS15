/* Geometria, rolagem e transições de componentes. */
#include "uvria_CFEPanel.h"

typedef struct {
    const uvria_CFEComponent_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    bool ativo;
    uint8_t desconhecido_1d[3];
    uvria_CFEPanel *painel;
    uvria_TPoint copias[8];
    bool desenhando_copias;
    uint8_t desconhecido_65[3];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
} uvria_CFEComponent_2;
UVRIA_LAYOUT32(uvria_CFEComponent_2,copias,0x24);
UVRIA_LAYOUT32(uvria_CFEComponent_2,desenhando_copias,0x64);
UVRIA_LAYOUT32(uvria_CFEComponent_2,toque_inicial,0x94);
UVRIA_TAMANHO32(uvria_CFEComponent_2,0xa4);
UVRIA_JOGO(_ZTV12CFEComponent) extern const void *const uvria_vt_CFEComponent[];
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN11CFEScroller9FindRealXEf) extern float uvria_CFEScroller_FindRealX(uvria_CFEScroller *este,float x);
UVRIA_JOGO(_ZN11CFEScroller9FindRealYEf) extern float uvria_CFEScroller_FindRealY(uvria_CFEScroller *este,float y);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN12CFEComponent22s_fTransitionDeltaTimeE) extern float uvria_CFEComponent_s_fTransitionDeltaTime;
UVRIA_JOGO(_ZN12CFEComponent22s_fTransitionTime_DiffE) extern float uvria_CFEComponent_s_fTransitionTime_Diff;
UVRIA_JOGO(_ZN12CFEComponent26s_fTransitionTime_InternalE) extern float uvria_CFEComponent_s_fTransitionTime_Internal;
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN12CFEComponent16s_eTransitionDirE) extern int32_t uvria_CFEComponent_s_eTransitionDir;
UVRIA_JOGO(_ZN8CXGSTime13s_uScaledTimeE) extern uint64_t uvria_CXGSTime_s_uScaledTime;
UVRIA_JOGO(_ZN12CFEComponent8s_fPulseE) extern float uvria_CFEComponent_s_fPulse;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN12CFEComponent17s_fAlpha_MenuItemE) extern float uvria_CFEComponent_s_fAlpha_MenuItem;
UVRIA_JOGO(_Z22XMATH_InterpolateFloatfffff) extern float uvria_XMATH_InterpolateFloat(float v,float a,float b,float c,float d);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float v,float a,float b,float c,float d);

/* _ZN12CFEComponentC2Ev @001dd88c : comparações de cada elemento do vetor com a pilha temporária são impossíveis para um objeto válido. */
uvria_CFEComponent_2 *uvria_CFEComponent_cria(uvria_CFEComponent_2 *este)
{
    este->vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEComponent+2);
    este->desenho=(uvria_TRect){0,0,0,0};
    este->rolagem=NULL;este->tela=NULL;este->ativo=true;este->painel=NULL;
    este->desenhando_copias=false;
    este->ancora=este->desvio_x=este->desvio_y=0;
    este->toque=este->desenho_inicial=este->toque_inicial=(uvria_TRect){0,0,0,0};
    __builtin_memset(este->copias,0,sizeof este->copias);
    return este;
}

/* _ZN12CFEComponent25Scroller_RenderWrapCopiesEv @001de9f4
*/
void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent_2 *este)
{
    if(este->rolagem&&!este->desenhando_copias) {
        este->desenhando_copias=true;
        for(int i=0;i<8;++i) {
            uvria_TPoint copia=este->copias[i];
            if(copia.x!=0 || copia.y!=0) {
                float x=este->desenho.x,y=este->desenho.y;
                este->desenho.x=x+(float)copia.x;este->desenho.y=y+(float)copia.y;
                este->toque.x+=(float)copia.x;este->toque.y+=(float)copia.y;
                este->vt->Render((uvria_CFEComponent *)este);
                este->desenho.x=x;este->desenho.y=y;este->toque.x=x;este->toque.y=y;
            }
        }
        este->desenhando_copias=false;
    }
}

/* _ZN12CFEComponent22UpdateTransitionTimersEfRbS0_ @001de52c
*/
void uvria_CFEComponent_UpdateTransitionTimers(float delta,bool *terminou,bool *outro)
{
    (void)outro;
    uvria_CFEComponent_s_fTransitionDeltaTime=delta;
    if(delta!=0.0f) {
        uvria_CFEComponent_s_fTransitionTime_Internal+=uvria_CFEComponent_s_fTransitionTime_Diff*delta*2.5f;
        *terminou=false;
        float t=uvria_CFEComponent_s_fTransitionTime_Internal;
        if(t>=0.0f&&t<=1.0f) return;
        *terminou=true;
        uvria_CFEComponent_s_fTransitionTime=0.0f;
        uvria_CFEComponent_s_fTransitionTime_Diff=0.0f;
        uvria_CFEComponent_s_fTransitionTime_Internal=1.0f;
    }
}

/* _ZN12CFEComponent10GetYOffsetEv @001ddbd4
*/
float uvria_CFEComponent_GetYOffset(uvria_CFEComponent_2 *este)
{
    float y=0.0f,h=uvria_CContext_s_fViewportHeight;
    if(este->painel) {
        uvria_CFEComponent *p=(uvria_CFEComponent *)este->painel;
        (void)p->vt->GetXOffset(p);
        float base=p->desenho.y;
        float offset=p->vt->GetYOffset(p);
        y=base+offset;h=p->desenho.altura;
    }
    float offset=-1.0f;
    if((uint32_t)este->ancora<9) {
        uint32_t b=1u<<este->ancora;
        if(b&7u) offset=y;
        else if(b&0x188u) offset=y+h*0.5f;
        else if(b&0x70u) offset=y+h;
    }
    return offset+(float)este->desvio_y;
}

/* _ZN12CFEComponent10GetXOffsetEv @001dda30
*/
float uvria_CFEComponent_GetXOffset(uvria_CFEComponent_2 *este)
{
    float x=0.0f,w=uvria_CContext_s_fViewportWidth;
    if(este->painel) {
        uvria_CFEComponent *p=(uvria_CFEComponent *)este->painel;
        float base=p->desenho.x;
        float offset=p->vt->GetXOffset(p);
        (void)p->vt->GetYOffset(p);
        x=base+offset;w=p->desenho.largura;
    }
    float offset=-1.0f;
    if((uint32_t)este->ancora<9) {
        uint32_t b=1u<<este->ancora;
        if(b&0x91u) offset=x;
        else if(b&0x122u) offset=x+w;
        else if(b&0x4cu) offset=x+w*0.5f;
    }
    return offset+(float)este->desvio_x;
}

/* _ZN12CFEComponent10IsOnScreenEv @001de150 */
bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent_2 *este)
{
    float x=este->desenho.x,y=este->desenho.y;
    if(este->rolagem) {
        x=uvria_CFEScroller_FindRealX(este->rolagem,x);
        y=uvria_CFEScroller_FindRealY(este->rolagem,y);
    }
    return x+este->desenho.largura>=0.0f && x<=uvria_CContext_s_fViewportWidth &&
        y+este->desenho.altura>=0.0f && y<=uvria_CContext_s_fViewportHeight;
}

/* _ZN12CFEComponent22SetTransitionDirectionE17EFECTransitionDir @001de25c
*/
void uvria_CFEComponent_SetTransitionDirection(int32_t direcao)
{
    uvria_CFEComponent_s_eTransitionDir=direcao;
    if(direcao==1) uvria_CFEComponent_s_fTransitionTime=uvria_CFEComponent_s_fTransitionTime_Internal;
    else if(direcao==2) uvria_CFEComponent_s_fTransitionTime=uvria_XMATH_InterpolateFloat(uvria_CFEComponent_s_fTransitionTime_Internal,0.0f,1.0f,1.0f,0.0f);
    uint32_t k=(uint32_t)(uvria_CXGSTime_s_uScaledTime/100000u)&7u;
    int32_t pulso=(k&4u)?(int32_t)k:-(int32_t)k;
    uvria_CFEComponent_s_fPulse=(float)(pulso-4);
    float t=uvria_CFEComponent_s_fTransitionTime;
    float alpha=t==0.0f?1.0f:1.0f-__builtin_fabsf(t);
    uvria_CFEComponent_s_fAlpha_General=alpha;
    uvria_CFEComponent_s_fAlpha_MenuItem=uvria_XMATH_InterpolateClampFloat(alpha,0.65f,1.0f,0.0f,1.0f);
}

static bool dentro_area(float x,float y,float left,float top,float right,float bottom)
{
    return left<=x && x<=right && top<=y && y<=bottom;
}
/* _ZN12CFEComponent11InTouchRectEi @001ddf50
*/
bool uvria_CFEComponent_InTouchRect(uvria_CFEComponent_2 *este,int32_t margem)
{
    float x,y;uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    uvria_TRect r=este->toque_inicial;
    float m=(float)margem,duplo=(float)(int32_t)((uint32_t)margem<<1);
    bool ok=dentro_area(x,y,r.x-m,r.y-m,((r.x-m)+duplo)+r.largura,((r.y-m)+duplo)+r.altura);
    if(!este->rolagem) return ok;
    uvria_TRect janela=este->rolagem->tocavel;
    ok=ok&&dentro_area(x,y,janela.x,janela.y,janela.x+janela.largura,janela.y+janela.altura);
    if(este->rolagem->direcao&3)
        for(int i=0;i<8;++i) {
            uvria_TPoint p=este->copias[i];
            if(p.x||p.y) {
                float a=r.x+(float)p.x,b=r.y+(float)p.y;
                ok=ok|dentro_area(x,y,a,b,a+r.largura,b+r.altura);
            }
        }
    return ok;
}

/* _ZN12CFEComponent26Scroller_Process_ComponentEv @001de68c
*/
bool uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent_2 *este)
{
    uvria_CFEScroller *r=este->rolagem;
    if(!r) return false;
    float antes_x=este->toque.x,antes_y=este->toque.y;
    este->desenho.x=este->desenho_inicial.x+r->desvio_x;
    este->desenho.y=este->desenho_inicial.y+r->desvio_y;
    este->toque.x=este->toque_inicial.x+r->desvio_x;
    este->toque.y=este->toque_inicial.y+r->desvio_y;
    memset(este->copias,0,sizeof este->copias);
    float esquerda=0,direita=0,cima=0,baixo=0;
    if(r->direcao&2) {
        float x=este->desenho.x;
        float desloc=este->vt->GetXOffset((uvria_CFEComponent *)este);
        float x2=este->desenho.x;
        float desloc2=este->vt->GetXOffset((uvria_CFEComponent *)este);
        r=este->rolagem;
        esquerda=x+desloc>0?-1.0f:0.0f;
        float vw=uvria_CContext_s_fViewportWidth;
        direita=((x2+desloc2)+r->rolavel.largura)+vw*-0.5f<vw?1.0f:0.0f;
        este->copias[0].x=(int32_t)(esquerda*r->rolavel.largura);
        este->copias[1].x=(int32_t)(direita*r->rolavel.largura);
    }
    if(r->direcao&1) {
        float y=este->desenho.y;
        float desloc=este->vt->GetYOffset((uvria_CFEComponent *)este);
        float y2=este->desenho.y;
        float desloc2=este->vt->GetYOffset((uvria_CFEComponent *)este);
        r=este->rolagem;
        cima=y+desloc>0?-1.0f:0.0f;
        float vh=uvria_CContext_s_fViewportHeight;
        baixo=((y2+desloc2)+r->rolavel.altura)+vh*-0.5f<vh?1.0f:0.0f;
        este->copias[2].y=(int32_t)(cima*r->rolavel.altura);
        este->copias[3].y=(int32_t)(baixo*r->rolavel.altura);
    }
    if((r->direcao&3)==3) {
        este->copias[4]=(uvria_TPoint){(int32_t)(esquerda*r->rolavel.largura),(int32_t)(cima*r->rolavel.altura)};
        este->copias[5]=(uvria_TPoint){(int32_t)(esquerda*r->rolavel.largura),(int32_t)(baixo*r->rolavel.altura)};
        este->copias[6]=(uvria_TPoint){(int32_t)(direita*r->rolavel.largura),(int32_t)(cima*r->rolavel.altura)};
        este->copias[7]=(uvria_TPoint){(int32_t)(direita*r->rolavel.largura),(int32_t)(baixo*r->rolavel.altura)};
    }
    este->desenhando_copias=false;
    return antes_x!=este->toque.x||antes_y!=este->toque.y;
}
