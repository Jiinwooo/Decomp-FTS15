/* Organização de cenas, lotes e coordenadas do renderizador 2D. */
#include "uvria_XGS2D.h"
#pragma STDC FP_CONTRACT OFF
UVRIA_JOGO(XGS2D_iOpenScenes) extern int32_t uvria_XGS2D_iOpenScenes;
UVRIA_JOGO(XGS2D_iBatched) extern int32_t uvria_XGS2D_iBatched;
UVRIA_JOGO(XGS2D_iBlendType) extern int32_t uvria_XGS2D_iBlendType;
UVRIA_JOGO(XGS2D_iMatLib) extern int32_t uvria_XGS2D_iMatLib;
UVRIA_JOGO(XGS2D_bWasLightingEnabled) extern uint8_t uvria_XGS2D_bWasLightingEnabled;
UVRIA_JOGO(_ZN12CXGSLighting19ms_bLightingEnabledE) extern uint8_t uvria_CXGSLighting_ms_bLightingEnabled;
UVRIA_JOGO(XGS2D_pBatchController) extern uvria_Controlador2D *uvria_XGS2D_pBatchController;
UVRIA_JOGO(XGS2D_pCurrentTexture) extern uvria_Textura2D *uvria_XGS2D_pCurrentTexture;
UVRIA_JOGO(XGS2D_Platform_pCurTexture) extern uvria_Textura2D *uvria_XGS2D_Platform_pCurTexture;
UVRIA_JOGO(XGS2D_CurrentTextureUV) extern uvria_UV2D uvria_XGS2D_CurrentTextureUV;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_ZN12CXGSLighting6EnableEv) extern void uvria_CXGSLighting_Enable(void);
UVRIA_JOGO(_ZN12CXGSLighting7DisableEv) extern void uvria_CXGSLighting_Disable(void);
UVRIA_JOGO(_ZN12CXGSLighting5FlushEv) extern void uvria_CXGSLighting_Flush(void);
UVRIA_JOGO(_Z24XGS2D_Platform_SetStatesv) extern void uvria_XGS2D_Platform_SetStates(void);
UVRIA_JOGO(_ZN22CXGS2D_BatchControllerD2Ev) extern uvria_Controlador2D *uvria_CXGS2D_BatchController_destroi(uvria_Controlador2D *);
UVRIA_JOGO(_ZN22CXGS2D_BatchController7PrepareEv) extern void uvria_CXGS2D_BatchController_Prepare(uvria_Controlador2D *);
UVRIA_JOGO(_ZN22CXGS2D_BatchController5FlushEv) extern void uvria_CXGS2D_BatchController_Flush(uvria_Controlador2D *);
UVRIA_JOGO(_ZN22CXGS2D_BatchController5ClearEb) extern void uvria_CXGS2D_BatchController_Clear(uvria_Controlador2D *,bool);
UVRIA_JOGO(_ZN22CXGS2D_BatchController14SetBatchParamsEP11CXGSTexturei) extern void uvria_CXGS2D_BatchController_SetBatchParams(uvria_Controlador2D *,uvria_Textura2D *,int);
UVRIA_JOGO(_ZN18CXGSTextureManager15GetDummyTextureE16EXGSDummyTexture) extern uvria_Textura2D *uvria_CXGSTextureManager_GetDummyTexture(uvria_GestorTexturas *,int);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int,uvria_Textura2D *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
void uvria_XGS2D_Platform_SetEndStates(void);
void uvria_XGS2D_SetTextureUV(const uvria_UV2D *,uint16_t);
static void abre_lote(void)
{
    if(uvria_XGS2D_pBatchController && !uvria_XGS2D_iBatched){
        uvria_CXGS2D_BatchController_Prepare(uvria_XGS2D_pBatchController);
        uvria_XGS2D_iBatched=(int32_t)((uint32_t)uvria_XGS2D_iBatched+1u);
    }
}
static void fecha_lote(void)
{
    if(uvria_XGS2D_pBatchController){
        uvria_XGS2D_iBatched=(int32_t)((uint32_t)uvria_XGS2D_iBatched-1u);
        if(!uvria_XGS2D_iBatched) uvria_CXGS2D_BatchController_Flush(uvria_XGS2D_pBatchController);
    }
}
static void configura_lote(uvria_Textura2D *textura)
{
    uvria_CXGS2D_BatchController_SetBatchParams(uvria_XGS2D_pBatchController,textura,uvria_XGS2D_iMatLib);
    if(textura) uvria_XGS2D_pCurrentTexture=textura;
}
/* _Z16XGS2D_BeginScenev @00372d88
*/
void uvria_XGS2D_BeginScene(void)
{
    int32_t anteriores=uvria_XGS2D_iOpenScenes;
    uvria_XGS2D_iOpenScenes=(int32_t)((uint32_t)anteriores+1u);
    if(anteriores) return;
    uvria_XGS2D_bWasLightingEnabled=uvria_CXGSLighting_ms_bLightingEnabled;
    uvria_CXGSLighting_Disable(); uvria_CXGSLighting_Flush();
    uvria_XGS2D_iBlendType=0; uvria_XGS2D_Platform_SetStates();
}
/* _Z14XGS2D_EndScenev @00372e2c
*/
void uvria_XGS2D_EndScene(void)
{
    uvria_XGS2D_iOpenScenes=(int32_t)((uint32_t)uvria_XGS2D_iOpenScenes-1u);
    if(uvria_XGS2D_iOpenScenes) return;
    uvria_XGS2D_pCurrentTexture=NULL; uvria_XGS2D_Platform_SetEndStates();
    if(uvria_XGS2D_bWasLightingEnabled){uvria_CXGSLighting_Enable(); uvria_CXGSLighting_Flush();}
}
/* _Z19XGS2D_BatchShutdownv @00372ef4 */
void uvria_XGS2D_BatchShutdown(void)
{
    if(!uvria_XGS2D_pBatchController) return;
    uvria_apaga(uvria_CXGS2D_BatchController_destroi(uvria_XGS2D_pBatchController));
    uvria_XGS2D_pBatchController=NULL;
}
/* _Z16XGS2D_BeginBatchv @00372f40
*/
void uvria_XGS2D_BeginBatch(void){abre_lote();}
/* _Z14XGS2D_EndBatchv @00372fa4
*/
void uvria_XGS2D_EndBatch(void){fecha_lote();}
/* _Z16XGS2D_SetTextureP11CXGSTexturet @00372ff8 */
void uvria_XGS2D_SetTexture(uvria_Textura2D *textura,uint16_t opcoes)
{
    if(!textura){uvria_XGS2D_pCurrentTexture=NULL;return;}
    configura_lote(textura);
    uvria_UV2D uv={0,0,textura->largura_uv,textura->altura_uv};
    uvria_XGS2D_SetTextureUV(&uv,opcoes);
}
/* _Z23XGS2D_SetupRenderStatesP11CXGSTexture @003730a4 */
void uvria_XGS2D_SetupRenderStates(uvria_Textura2D *textura){configura_lote(textura);}
/* _Z16XGS2D_SetTextureP11CXGSTextureP16CXGS2D_TextureUVt @00373248 */
void uvria_XGS2D_SetTexture_uv(uvria_Textura2D *textura,uvria_UV2D *uv,uint16_t opcoes)
{
    if(!textura){uvria_XGS2D_pCurrentTexture=NULL;return;}
    configura_lote(textura);uvria_XGS2D_SetTextureUV(uv,opcoes);
}
/* _Z16XGS2D_OnFrameEndv @003734e4 */
void uvria_XGS2D_OnFrameEnd(void)
{
    if(uvria_XGS2D_pBatchController) uvria_CXGS2D_BatchController_Clear(uvria_XGS2D_pBatchController,true);
}
/* _Z18XGS2D_SetMatLibMtli @003738ac */
void uvria_XGS2D_SetMatLibMtl(int material){uvria_XGS2D_iMatLib=material;}
/* _Z36XGS2D_AdjustTexturedVertsForViewportP19CXGS2D_TexturedVerti @00376014 */
uvria_Vertice2D *uvria_XGS2D_AdjustTexturedVertsForViewport(uvria_Vertice2D *vertices,int total)
{ (void)total; return vertices; }
/* _Z25XGS2D_Platform_SetTextureP11CXGSTexture @00376110 */
void uvria_XGS2D_Platform_SetTexture(uvria_Textura2D *textura)
{
    if(!textura){
        uvria_XGS2D_Platform_pCurTexture=uvria_CXGSTextureManager_GetDummyTexture(uvria_XGS_pTex,0);
        uvria_XGSSetTexture(0,uvria_XGS2D_Platform_pCurTexture);
    } else if(uvria_XGS2D_Platform_pCurTexture!=textura){
        uvria_XGSSetTexture(0,textura); uvria_XGS2D_Platform_pCurTexture=textura;
    }
}

UVRIA_JOGO(_Z35XGS2D_Platform_EnableScissorTestingiiii) extern void uvria_XGS2D_Platform_EnableScissorTesting(int,int,int,int);
UVRIA_JOGO(_Z36XGS2D_Platform_DisableScissorTestingv) extern void uvria_XGS2D_Platform_DisableScissorTesting(void);
UVRIA_JOGO(_ZN22CXGS2D_BatchController13AddBatchData2Ejjj) extern void *uvria_CXGS2D_BatchController_AddBatchData2(uvria_Controlador2D *,unsigned,unsigned,unsigned);
UVRIA_JOGO(_ZN22CXGS2D_BatchController12AddBatchDataEjPvjj) extern void uvria_CXGS2D_BatchController_AddBatchData(uvria_Controlador2D *,unsigned,const void *,unsigned,unsigned);
UVRIA_JOGO(_ZN22CXGS2D_BatchController13GetSpaceInBinEj) extern uint32_t uvria_CXGS2D_BatchController_GetSpaceInBin(uvria_Controlador2D *,unsigned);
UVRIA_JOGO(_ZN16CXGSTextureCache22s_pCurrentAlphaTextureE) extern uvria_Textura2D *uvria_CXGSTextureCache_s_pCurrentAlphaTexture;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_fCurrentAlphaE) extern float uvria_CXGSTextureCache_s_fCurrentAlpha;
UVRIA_JOGO(_Z10ScaleAlphaRjf) extern void uvria_ScaleAlpha(uint32_t *cor,float fator);

/* _Z27XGS2D_Platform_SetEndStatesv @003761a8 */
void uvria_XGS2D_Platform_SetEndStates(void){uvria_XGS2D_Platform_pCurTexture=NULL;}
/* _Z27XGS2D_Platform_SetTextureUVP16CXGS2D_TextureUVRtff @003761d0
*/
void uvria_XGS2D_Platform_SetTextureUV(const uvria_UV2D *uv,uint16_t *marcas,float fx,float fy)
{
    if(*marcas&1u) fx=fy=1.0f;
    uvria_XGS2D_CurrentTextureUV=(uvria_UV2D){uv->u*fx,uv->v*fy,uv->largura*fx,uv->altura*fy};
}
/* _Z18XGS2D_SetTextureUVP16CXGS2D_TextureUVt @00373104
*/
void uvria_XGS2D_SetTextureUV(const uvria_UV2D *uv,uint16_t opcoes)
{
    float x=1.0f/uvria_XGS2D_pCurrentTexture->largura_uv;
    float y=1.0f/uvria_XGS2D_pCurrentTexture->altura_uv;
    uvria_XGS2D_Platform_SetTextureUV(uv,&opcoes,x,y);
    uvria_UV2D *r=&uvria_XGS2D_CurrentTextureUV;
    if(opcoes&8u){r->u+=0.5f*x;r->largura-=x;}
    if(opcoes&16u){r->v+=0.5f*y;r->altura-=y;}
    if(opcoes&2u){r->u+=r->largura;r->largura=-r->largura;}
    if(opcoes&4u){r->v+=r->altura;r->altura=-r->altura;}
}
/* _Z16XGS2D_SetTextureP16CXGSTextureAtlastt @003732d4
*/
void uvria_XGS2D_SetTexture_atlas(uvria_Atlas2D *atlas,uint16_t indice,uint16_t opcoes)
{
    if(indice>=atlas->total || !atlas->itens){configura_lote(NULL);return;}
    uvria_ItemAtlas2D *item=&atlas->itens[indice];
    configura_lote(atlas->texturas[item->indice_textura]);uvria_XGS2D_SetTextureUV(&item->uv,opcoes|1u);
}
/* _Z16XGS2D_SetTextureP16CXGSTextureAtlastP16CXGS2D_TextureUVt @0037339c
*/
void uvria_XGS2D_SetTexture_recorte_atlas(uvria_Atlas2D *atlas,uint16_t indice,uvria_UV2D *uv,uint16_t opcoes)
{
    if(indice>=atlas->total || !atlas->itens){configura_lote(NULL);return;}
    uvria_ItemAtlas2D *item=&atlas->itens[indice];
    uvria_Textura2D *t=atlas->texturas[item->indice_textura]; configura_lote(t);
    if(!t) return;
    uvria_UV2D r={item->uv.u+uv->u/(float)t->largura,item->uv.v+uv->v/(float)t->altura,
        uv->largura/(float)t->largura,uv->altura/(float)t->altura};
    uvria_XGS2D_SetTextureUV(&r,opcoes|1u);
}
/* _Z26XGS2D_EnableScissorTestingiiii @003735d8
*/
void uvria_XGS2D_EnableScissorTesting(int x,int y,int largura,int altura)
{
    bool em_lote=uvria_XGS2D_iBatched>0;
    if(em_lote) fecha_lote();
    uvria_XGS2D_Platform_EnableScissorTesting(x,y,largura,altura);
    if(em_lote) abre_lote();
}
/* _Z27XGS2D_DisableScissorTestingv @003736d0
*/
void uvria_XGS2D_DisableScissorTesting(void)
{
    bool em_lote=uvria_XGS2D_iBatched>0;
    if(em_lote) fecha_lote();
    uvria_XGS2D_Platform_DisableScissorTesting();
    if(em_lote) abre_lote();
}
static uint32_t cor_2d(uint32_t cor)
{
    return (cor&0xff00ff00u) | ((cor&255u)<<16) | ((cor>>16)&255u);
}
void uvria_XGS2D_Platform_GenerateRect(uvria_Vertice2D *,float,float,float,float,uint32_t,uint32_t,uint32_t,uint32_t,float,float,float);
static void uv_retangulo(uvria_Vertice2D *p)
{
    uvria_UV2D r=uvria_XGS2D_CurrentTextureUV;
    float fim_x=r.u+r.largura,fim_y=r.v+r.altura;
    for(unsigned i=0;i<6;i++){
        p[i].u=(i==1 || i==3 || i==4) ? fim_x : r.u;
        p[i].v=(i==2 || i>=4) ? fim_y : r.v;
    }
}
static float alfa_textura(void)
{
    return uvria_CXGSTextureCache_s_pCurrentAlphaTexture==uvria_XGS2D_pCurrentTexture ?
        uvria_CXGSTextureCache_s_fCurrentAlpha : 1.0f;
}
static uvria_Vertice2D *reserva_vertices(unsigned tipo,unsigned total)
{
    return uvria_CXGS2D_BatchController_AddBatchData2(uvria_XGS2D_pBatchController,tipo,sizeof(uvria_Vertice2D),total);
}
static void limpa_uv(uvria_Vertice2D *p){for(unsigned i=0;i<6;i++)p[i].u=p[i].v=0.0f;}

/* _Z22XGS2D_DrawTexturedRectffffjfff @003744f4
*/
void uvria_XGS2D_DrawTexturedRect(float x,float y,float largura,float altura,uint32_t cor,float angulo,float cx,float cy)
{
    uvria_XGS2D_SetupRenderStates(uvria_XGS2D_pCurrentTexture);
    float alfa=alfa_textura(); if(alfa==0.0f) return;
    cor=cor_2d(cor);
    if(alfa!=1.0f) uvria_ScaleAlpha(&cor,alfa);
    uvria_XGS2D_SetupRenderStates(uvria_XGS2D_pCurrentTexture);
    uvria_Vertice2D *v=reserva_vertices(4,6);
    uvria_XGS2D_Platform_GenerateRect(v,x,y,largura,altura,cor,cor,cor,cor,angulo,cx,cy);
    uv_retangulo(v);
}

/* _Z23XGS2D_DrawTexturedRect4ffffjjjjfff @00374754
*/
void uvria_XGS2D_DrawTexturedRect4(float x,float y,float largura,float altura,uint32_t c1,uint32_t c2,uint32_t c3,uint32_t c4,float angulo,float cx,float cy)
{
    uvria_XGS2D_SetupRenderStates(uvria_XGS2D_pCurrentTexture);
    float alfa=alfa_textura(); if(alfa==0.0f) return;
    c1=cor_2d(c1);c2=cor_2d(c2);c3=cor_2d(c3);c4=cor_2d(c4);
    if(alfa!=1.0f){uvria_ScaleAlpha(&c1,alfa);uvria_ScaleAlpha(&c2,alfa);uvria_ScaleAlpha(&c3,alfa);uvria_ScaleAlpha(&c4,alfa);}
    uvria_XGS2D_SetupRenderStates(uvria_XGS2D_pCurrentTexture);
    uvria_Vertice2D *v=reserva_vertices(4,6);
    uvria_XGS2D_Platform_GenerateRect(v,x,y,largura,altura,c1,c2,c3,c4,angulo,cx,cy);
    uv_retangulo(v);
}

/* _Z22XGS2D_DrawUnfilledRectffffjfff @00375448
*/
void uvria_XGS2D_DrawUnfilledRect(float x,float y,float largura,float altura,uint32_t cor,float angulo,float cx,float cy)
{
    uvria_XGS2D_SetupRenderStates(NULL);
    cor=cor_2d(cor);
    uvria_Vertice2D *v=reserva_vertices(1,8);
    limpa_uv(v);
    uvria_XGS2D_Platform_GenerateRect(v,x,y,largura,altura,cor,cor,cor,cor,angulo,cx,cy);
    v[7]=v[0];v[6]=v[2];v[5]=v[2];v[3]=v[4];v[2]=v[1];
}

/* _Z14XGS2D_DrawRectffffjfff @00375980
*/
void uvria_XGS2D_DrawRect(float x,float y,float largura,float altura,uint32_t cor,float angulo,float cx,float cy)
{
    uvria_XGS2D_SetupRenderStates(NULL);
    cor=cor_2d(cor);
    uvria_XGS2D_SetupRenderStates(NULL);
    uvria_Vertice2D *v=reserva_vertices(4,6);
    limpa_uv(v);
    uvria_XGS2D_Platform_GenerateRect(v,x,y,largura,altura,cor,cor,cor,cor,angulo,cx,cy);
}

/* _Z15XGS2D_DrawRect4ffffjjjjfff @00375a70
*/
void uvria_XGS2D_DrawRect4(float x,float y,float largura,float altura,uint32_t c1,uint32_t c2,uint32_t c3,uint32_t c4,float angulo,float cx,float cy)
{
    uvria_XGS2D_SetupRenderStates(NULL);
    c1=cor_2d(c1);c2=cor_2d(c2);c3=cor_2d(c3);c4=cor_2d(c4);
    uvria_XGS2D_SetupRenderStates(NULL);
    uvria_Vertice2D *v=reserva_vertices(4,6);
    limpa_uv(v);
    uvria_XGS2D_Platform_GenerateRect(v,x,y,largura,altura,c1,c2,c3,c4,angulo,cx,cy);
}

/* _Z17XGS2D_DrawLineColffffj @00374c08
*/
void uvria_XGS2D_DrawLineCol(float x,float y,float dx,float dy,uint32_t cor)
{
    uvria_XGS2D_SetupRenderStates(NULL);
    uvria_Vertice2D *v=reserva_vertices(1,2); cor=cor_2d(cor);
    v[0]=(uvria_Vertice2D){x,y,cor,0,0};v[1]=(uvria_Vertice2D){x+dx,y+dy,cor,0,0};
}
/* _Z27XGS2D_Platform_GenerateRectI19CXGS2D_TexturedVertEvPT_ffffjjjjfff @003755a4
*/
void uvria_XGS2D_Platform_GenerateRect(uvria_Vertice2D *v,float x,float y,float largura,float altura,
    uint32_t c1,uint32_t c2,uint32_t c3,uint32_t c4,float angulo,float cx,float cy)
{
    float direita=x+largura,baixo=y+altura;
    float px[6]={x,direita,x,direita,direita,x},py[6]={y,y,baixo,y,baixo,baixo};
    uint32_t cores[6]={c1,c2,c4,c2,c3,c4};
    for(unsigned i=0;i<6;i++){v[i].x=px[i];v[i].y=py[i];v[i].cor=cores[i];}
    if(angulo!=0){
        if(cx==-999999.0f) cx=(direita+x)*0.5f;
        if(cy==-999999.0f) cy=(baixo+y)*0.5f;
        float c=cosf(angulo),sen=sinf(angulo);
        for(unsigned i=0;i<6;i++){
            float dx=v[i].x-cx,dy=v[i].y-cy;
            v[i].x=cx+(c*dx-sen*dy);v[i].y=cy+(sen*dx+c*dy);
        }
    }
}
