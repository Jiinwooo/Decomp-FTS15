/* Navegação e rolagem da tela, segunda frente. */
#include "uvria_CFEScreen.h"

typedef struct {
    float desvio_x,desvio_y;
    uint8_t desconhecido_8[8];
    uvria_TRect rolavel,tocavel;
    int32_t estilo,direcao;
    float passo_x,passo_y,atrito;
    int32_t pagina_x,pagina_y,paginas_x,paginas_y;
    bool flag_54;
    uint8_t desconhecido_55[3];
    float amortecimento,limiar,elasticidade;
    bool flag_64;
    uint8_t desconhecido_65[3];
    float velocidade_x,velocidade_y;
    float limites[6];
    bool tocando_x,tocando_y;
    uint8_t desconhecido_8a[2];
    float opacidade;
    bool ligada,movendo;
    uint8_t desconhecido_92[2];
} uvria_CFEScroller_2;
UVRIA_LAYOUT_FIXO(uvria_CFEScroller_2,pagina_x,0x44);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller_2,limiar,0x5c);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller_2,velocidade_x,0x68);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller_2,movendo,0x91);
UVRIA_TAMANHO_FIXO(uvria_CFEScroller_2,0x94);

typedef struct {
    const uvria_CFEScreen_vt *vt;
    uvria_CFETitle *titulo;
    uvria_CFEHelpTextManager *ajuda;
    int32_t desconhecido_c,desvio_anuncio;
    uvria_CFEScroller_2 *rolagens,*ativa;
    int32_t total_rolagens,id;
    bool rolagem_ligada;
    uint8_t desconhecido_25[3];
    int32_t rolagem_atual;
} uvria_CFEScreen_2;
UVRIA_LAYOUT32(uvria_CFEScreen_2,rolagens,0x14);
UVRIA_LAYOUT32(uvria_CFEScreen_2,rolagem_atual,0x28);

/* _ZN9CFEScreen23Scroller_GetCurrentPageE23ePageNav_DirectionFlags @002075cc
*/
int32_t uvria_CFEScreen_Scroller_GetCurrentPage(uvria_CFEScreen_2 *este,uint32_t direcao)
{
    if(!este->rolagens || este->rolagem_atual>=este->total_rolagens) return 0;
    uvria_CFEScroller_2 *r=&este->rolagens[este->rolagem_atual];
    if((direcao&3u)==3u) return (r->pagina_y%r->paginas_y)*r->paginas_x+r->pagina_x%r->paginas_x;
    if(direcao&2u) return r->pagina_x%r->paginas_x;
    if(direcao&1u) return r->pagina_y%r->paginas_y;
    return 0;
}

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;

/* _ZN9CFEScreen13Scroller_InitEj @00207294
*/
void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen_2 *este,uint32_t quantos)
{
    if(este->rolagens) {
        for(int32_t i=0;i<este->total_rolagens;++i) {
            este->rolagens[i].desvio_x=0;
            este->rolagens[i].desvio_y=0;
        }
        return;
    }
    este->total_rolagens=(int32_t)quantos;
    uint64_t tamanho=(uint64_t)quantos*sizeof(uvria_CFEScroller_2);
    uvria_CFEScroller_2 *r=uvria_novo_vetor(tamanho>UINT32_MAX ? UINT32_MAX : (uint32_t)tamanho,0,0);
    for(uint32_t i=0;i<quantos;++i) {
        r[i].desvio_x=r[i].desvio_y=0;
        r[i].rolavel=(uvria_TRect){0,0,uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight};
        r[i].tocavel=(uvria_TRect){-1,-1,-1,-1};
        r[i].estilo=r[i].direcao=0;
        r[i].passo_x=uvria_CContext_s_fViewportWidth;
        r[i].passo_y=uvria_CContext_s_fViewportHeight;
        r[i].atrito=3;
        r[i].pagina_x=r[i].pagina_y=0;
        r[i].paginas_x=r[i].paginas_y=1;
        r[i].flag_54=true;
        r[i].amortecimento=0.4f;
        r[i].limiar=2;
        r[i].elasticidade=0.15f;
        r[i].flag_64=true;
        r[i].velocidade_x=r[i].velocidade_y=0;
        for(int32_t j=0;j<6;++j) r[i].limites[j]=-1;
        r[i].tocando_x=r[i].tocando_y=false;
        r[i].desconhecido_8a[0]=r[i].desconhecido_8a[1]=0;
        r[i].opacidade=0;
        r[i].ligada=true;
        r[i].movendo=false;
    }
    este->rolagens=r;
}

UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_Z29ScrollerHelper_ProcessTouchesP11CFEScroller7TPointF) extern bool uvria_ScrollerHelper_ProcessTouches(uvria_CFEScroller_2 *r,uvria_CXGSVector32x2 ponto);
UVRIA_JOGO(_Z30ScrollerHelper_ProcessWrappingP11CFEScroller) extern void uvria_ScrollerHelper_ProcessWrapping(uvria_CFEScroller_2 *r);
UVRIA_JOGO(_Z36ScrollerHelper_ProcessSnapToBoundaryP11CFEScrolleri) extern void uvria_ScrollerHelper_ProcessSnapToBoundary(uvria_CFEScroller_2 *r,int32_t eixo);

/* _ZN9CFEScreen23Scroller_Process_ScreenEv @002070fc
*/
void uvria_CFEScreen_Scroller_Process_Screen(uvria_CFEScreen_2 *este)
{
    if(!este->rolagens || !este->rolagem_ligada) return;
    uvria_CXGSVector32x2 ponto;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&ponto.x,&ponto.y);
    for(int32_t i=0;i<este->total_rolagens;++i) {
        uvria_CFEScroller_2 *r=&este->rolagens[i];
        if(!r->ligada) continue;
        float ax=r->velocidade_x<0 ? -r->velocidade_x : r->velocidade_x;
        float ay=r->velocidade_y<0 ? -r->velocidade_y : r->velocidade_y;
        if(ax>r->limiar || ay>r->limiar || r->velocidade_x>=0.5f || r->velocidade_y>=0.5f) r->movendo=true;
        if(uvria_ScrollerHelper_ProcessTouches(r,ponto)) este->ativa=r;
        r->desvio_x=r->velocidade_x+r->desvio_x;
        r->desvio_y=r->velocidade_y+r->desvio_y;
        if(!r->tocando_x && !r->tocando_y) {
            if(r->direcao!=0) uvria_ScrollerHelper_ProcessWrapping(r);
            uvria_ScrollerHelper_ProcessSnapToBoundary(r,0);
            uvria_ScrollerHelper_ProcessSnapToBoundary(r,1);
            if(r->velocidade_y!=0.0f) {
                r->velocidade_y=r->velocidade_y*7.0f*0.125f;
                float v=r->velocidade_y<0 ? -r->velocidade_y : r->velocidade_y;
                if(v>0.5f) continue;
                r->velocidade_y=0;
            }
            r->movendo=false;
        }
    }
}

UVRIA_JOGO(_ZN13CXGSBannerAds17GetIsBannerActiveEv) extern bool uvria_CXGSBannerAds_GetIsBannerActive(void);
UVRIA_JOGO(_ZN13CXGSBannerAds11GetAdHeightEbfb) extern int32_t uvria_CXGSBannerAds_GetAdHeight(bool modo,float largura,bool outra);
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN8CFETitle11SetAdOffsetEi) extern void uvria_CFETitle_SetAdOffset(uvria_CFETitle *este,int32_t desvio);
UVRIA_JOGO(_ZN18CFEHelpTextManager11SetAdOffsetEi) extern void uvria_CFEHelpTextManager_SetAdOffset(uvria_CFEHelpTextManager *este,int32_t desvio);
UVRIA_JOGO(_Z19SYS_GetHardwareTypev) extern uint32_t uvria_SYS_GetHardwareType(void);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float y);

/* _ZN9CFEScreen11SetAdOffsetEi @002082e8
*/
int32_t uvria_CFEScreen_SetAdOffset(uvria_CFEScreen_2 *este,int32_t desvio)
{
    if(desvio<0) {
        desvio=0;
        if(uvria_CXGSBannerAds_GetIsBannerActive()) {
            int32_t h=uvria_CXGSBannerAds_GetAdHeight(false,-1.0f,false);
            desvio=(int32_t)((float)h*(uvria_CContext_s_fViewportHeight/uvria_CContext_s_fHardwareHeight));
        }
    }
    este->desvio_anuncio=desvio;
    if(este->titulo) uvria_CFETitle_SetAdOffset(este->titulo,desvio);
    if(este->ajuda) uvria_CFEHelpTextManager_SetAdOffset(este->ajuda,desvio);
    uint32_t tipo=uvria_SYS_GetHardwareType();
    float y=uvria_CContext_GetNativeYFromUniformY((float)desvio);
    if(tipo>=13 || !(0x1c81u & (1u<<tipo))) y*=0.5f;
    return (int32_t)y;
}

UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int32_t tipo,int32_t zona);
UVRIA_JOGO(_ZN13CXGSBannerAds9AddBannerEi) extern void uvria_CXGSBannerAds_AddBanner(int32_t qual);
UVRIA_JOGO(_ZN13CXGSBannerAds12RemoveBannerEv) extern void uvria_CXGSBannerAds_RemoveBanner(void);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;

/* _ZN9CFEScreen13SetupBannerAdE20EFELastFlowDirection9EFEScreen @002083ec
*/
void uvria_CFEScreen_SetupBannerAd(uvria_CFEScreen_2 *este,int32_t direcao,int32_t tela)
{
    (void)direcao;
    uint32_t bit=(uint32_t)tela-6u;
    bool aceita=tela==1 || tela==42 || tela==50 ||
        (bit<=29u && ((0x21001001u & (1u<<bit)) || (bit==4 && uvria_FE_eMode!=3 && uvria_FE_eMode!=12)));
    if(aceita) {
        if(uvria_CConfig_GetShowAdvert(2,5)) {
            if(!uvria_CXGSBannerAds_GetIsBannerActive()) uvria_CXGSBannerAds_AddBanner(-1);
            uvria_CFEScreen_SetAdOffset(este,-1);
            return;
        }
        if(tela!=1 && tela!=42) return;
        uvria_CFEScreen_SetAdOffset(este,0);
    }
    uvria_CXGSBannerAds_RemoveBanner();
}

UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alpha);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);

/* _ZN9CFEScreen21Scroller_DrawScrollerEffffP11CFEScroller @00207b60
*/
void uvria_CFEScreen_Scroller_DrawScroller(uvria_CFEScreen_2 *este,float x,float y,float altura,float largura,uvria_CFEScroller_2 *r)
{
    (void)este;
    float alpha=r->opacidade;
    uint32_t claro=uvria_XGSColour_AddPercentileAlpha(0xffffffffu,alpha*0.9f);
    uint32_t escuro=uvria_XGSColour_AddPercentileAlpha(0xff303030u,alpha*0.5f);
    int32_t ix=(int32_t)x, iy=(int32_t)y, w=(int32_t)largura;
    uvria_FTS2D_DrawRectCol((float)(ix-1),r->tocavel.y+1.0f,(float)(w+1),r->tocavel.altura-2.0f,escuro);
    int32_t meio=(altura<5.0f ? 5 : (int32_t)altura)-w;
    int32_t metade=w/2;
    float largura_barra=(float)w-1.5f;
    if(meio>0) {
        (void)uvria_XGSColour_AddPercentileAlpha(0xff428ef0u,alpha);
        uvria_FTS2D_DrawRectCol((float)ix,(float)(iy+metade)-0.5f,largura_barra,(float)meio,claro);
    }
    uvria_FTS2D_DrawRectCol((float)ix,(float)(iy-metade),largura_barra,(float)w,claro);
    if(meio>=0) iy+=meio;
    uvria_FTS2D_DrawRectCol((float)ix,(float)(iy+metade)-1.0f,largura_barra,(float)w,claro);
}

UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float t,float inicio,float fim,float a,float b);

/* _ZN9CFEScreen24Scroller_RenderScrollBarEv @00208118
*/
void uvria_CFEScreen_Scroller_RenderScrollBar(uvria_CFEScreen_2 *este)
{
    if(!este->rolagens || !este->rolagem_ligada) return;
    for(int32_t i=0;i<este->total_rolagens;++i) {
        uvria_CFEScroller_2 *r=&este->rolagens[i];
        if(!r->ligada || !(r->estilo&1)) continue;
        float visivel=r->tocavel.altura;
        float total=r->rolavel.altura;
        float alcance=total-visivel;
        float h=visivel*(visivel/total);
        float pos=r->desvio_y;
        float x=r->tocavel.x, w=r->tocavel.largura;
        if(pos<=0.0f) pos=__builtin_fabsf(pos);
        else {
            float sobra=h-pos;
            h=sobra>0.0f ? sobra : 0.0f;
            pos=0.0f;
        }
        if(pos>alcance) {
            float sobra=h-(pos-alcance);
            h=sobra>0.0f ? sobra : 0.0f;
        }
        if(!(h>4.0f)) h=4.0f;
        float y=uvria_XMATH_InterpolateClampFloat(pos,0.0f,alcance,0.0f,(visivel-h)-16.0f);
        float alpha=r->opacidade;
        if(r->velocidade_y==0.0f) alpha*=0.95f;
        else alpha=(1.0f-alpha)*-0.5f+1.0f;
        if(alpha<0.001f) alpha=0.0f;
        r->opacidade=alpha;
        if(alpha!=0.0f) uvria_CFEScreen_Scroller_DrawScroller(este,x+w-4.0f-1.0f,y+r->tocavel.y+8.0f,h,4.0f,r);
    }
}
