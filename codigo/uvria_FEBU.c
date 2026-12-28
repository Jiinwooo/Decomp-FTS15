/* Primitivas visuais dos botões, caixas e painéis da interface. */
#include "uvria_pontos.h"
#include "uvria_FTS2D.h"
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffjjjj) extern void uvria_FTS2D_DrawRectCol_quatro(float x,float y,float w,float h,uint32_t a,uint32_t b,uint32_t c,uint32_t d);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float x,float y,float w,float h,uint32_t cor,bool lisa,float raio,int32_t estilo,float mistura,bool extra,uint32_t cor_extra);
/* _Z14FEBU_Highlightffffi @001cdaf8 */
void uvria_FEBU_Highlight(float x,float y,float w,float h,int32_t cor)
{
    uvria_FTS2D_DrawRectCol(x,y,w,h,(uint32_t)cor);uvria_XGS2D_EndBatch();uvria_XGS2D_BeginBatch();
}
/* _Z15FEBU_RoundedBoxP5TRectjbfifbj @001cdc64; a rotina por coordenadas não lê a última cor (pilha ARM +0x18).
*/
void uvria_FEBU_RoundedBox(const uvria_TRect *caixa,uint32_t cor,bool lisa,float raio,int32_t estilo,float mistura,bool extra,uint32_t cor_extra)
{
    (void)extra;(void)cor_extra;
    uvria_FEBU_RoundedBox_coordenadas(caixa->x,caixa->y,caixa->largura,caixa->altura,cor,lisa,raio,estilo,mistura,false,0);
}
void uvria_FEBU_PanelBox_coordenadas(float x,float y,float w,float h,uint32_t cor,bool gradiente,uint32_t borda,bool extra);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
/* _Z13FEBU_PanelBox5TRectjbjb @001cea48; a versão por coordenadas não lê a cor de borda.
*/
void uvria_FEBU_PanelBox(uvria_TRect caixa,uint32_t cor,bool gradiente,uint32_t borda,bool extra)
{(void)extra;uvria_FEBU_PanelBox_coordenadas(caixa.x,caixa.y,caixa.largura,caixa.altura,cor,gradiente,borda,false);}
/* _Z14FEBU_ButtonBoxffffj @001cea74; nesta versão, a caixa de botão não desenha nada. */
void uvria_FEBU_ButtonBox(float x,float y,float w,float h,uint32_t cor)
{(void)x;(void)y;(void)w;(void)h;(void)cor;}
/* _Z14FEBU_RatingBoxffffj @001cf664 */
void uvria_FEBU_RatingBox(float x,float y,float w,float h,uint32_t cor)
{uvria_FTS2D_DrawRectCol_quatro(x+0.0f,y+0.0f,w,h,cor,cor,cor,cor);}
static float lado_do_canto(float h)
{
    if(!(h<40.0f))return 40.0f;
    if(h<=-2147483648.0f)return -2147483648.0f;
    return (float)(int32_t)h;
}
static void desenha_canto(float x,float y,float w,float h,uint32_t cor,const char *nome)
{
    uvria_Imagem_2d imagem;uvria_FETU_GetImage(&imagem,nome,false,-1,false,false);
    float lado=lado_do_canto(h);uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,(x+w)-lado,y,lado,lado,cor);
}
/* _Z20FEBU_DrawCornerImageffffiPKc @001cf858 */
void uvria_FEBU_DrawCornerImage(float x,float y,float w,float h,int32_t cor,const char *nome)
{desenha_canto(x,y,w,h,(uint32_t)cor,nome);}
UVRIA_JOGO(_Z13FTS2D_DrawBoxffffjf) extern void uvria_FTS2D_DrawBox(float x,float y,float w,float h,uint32_t cor,float esp);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a,uint32_t b,float mistura);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
/* _Z14FEBU_DrawPitchffffjj @001cd8a8 */
void uvria_FEBU_DrawPitch(float x,float y,float w,float h,uint32_t fundo,uint32_t linha)
{
    uint32_t sombra=(fundo>>1)&0x7f000000u;
    uvria_FTS2D_DrawRectCol_quatro(x,y,w,h,sombra,sombra,sombra,sombra);
    x+=16;y+=16;w-=32;h-=32;
    const float base_x=2424832.0f,base_y=1802240.0f;
    uvria_FTS2D_DrawBox(x+w*0.0f/base_x,y+h*0.0f/base_y,w*base_x/base_x,h*base_y/base_y,linha,1);
    uvria_FTS2D_DrawBox(x+w*491520.0f/base_x,y+h*1212416.0f/base_y,w*1441792.0f/base_x,h*589824.0f/base_y,linha,1);
    uvria_FTS2D_DrawBox(x+w*884736.0f/base_x,y+h*1605632.0f/base_y,w*655360.0f/base_x,h*196608.0f/base_y,linha,1);
}
/* _Z13FEBU_PanelBoxffffjbjb @001cda44 */
void uvria_FEBU_PanelBox_coordenadas(float x,float y,float w,float h,uint32_t cor,bool gradiente,uint32_t borda,bool extra)
{
    (void)borda;(void)extra;uint32_t a=cor,c=cor,d=cor;
    if(gradiente){
        (void)uvria_XMixCol(cor,0xff000000u,0.4f);
        c=uvria_XMixCol(cor,0xff000000u,0.3f);
        a=uvria_XMixCol(cor,0xff000000u,0.0f);
        d=uvria_XMixCol(c,0xff000000u,0.0f);
    }
    uvria_FTS2D_DrawRectCol_quatro(x,y,w,h,a,cor,c,d);
}
/* _Z10FEBU_Bevelffffff @001ce164 */
void uvria_FEBU_Bevel(float x,float y,float w,float h,float sombra,float brilho)
{
    uint32_t escuro=uvria_XGSColour_AddPercentileAlpha(0xff000000u,sombra);
    if(w>h)uvria_FTS2D_DrawRectCol(x,y-h,w,h,escuro);
    else uvria_FTS2D_DrawRectCol(x-w,y,w,h,escuro);
    uint32_t claro=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,brilho);
    uvria_FTS2D_DrawRectCol(x,y,w,h,claro);
}
#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(uvria_CMyProfile *perfil,int32_t item);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
/* _Z12FEBU_VipLogoffff @001cf6f4 */
void uvria_FEBU_VipLogo(float x,float y,float w,float h)
{
    if(uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile,0)){
        uvria_FTS2D_SetBlendAdditive();desenha_canto(x-1,y+1,w-1,h-1,0x50646464u,"VIP.png");
        uvria_FTS2D_SetBlendModulate();
    }else desenha_canto(x,y,w,h,UINT32_MAX,"VIP.png");
}
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float a,float min,float max);
void uvria_FEBU_BlurredBackground(float x,float y,float w,float h,float alfa,float realce,uint32_t cima,uint32_t baixo);
/* _Z26FEBU_BlurredBackgroundFadeffffff @001cf8e4 */
void uvria_FEBU_BlurredBackgroundFade(float x,float y,float w,float h,float faixa,float opacidade)
{
    float a=uvria_XMATH_ClampFloat(opacidade,0,1);
    uint32_t transparente=uvria_XGSColour_AddPercentileAlpha(0x00ffffffu,a);
    uint32_t cheio=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,a);
    if(faixa>0){
        uvria_FEBU_BlurredBackground(x,y,w,faixa,1,0.2f,transparente,cheio);
        uvria_FEBU_BlurredBackground(x,y+faixa,w,h-faixa,1,0.2f,cheio,cheio);
    }else{
        float centro=h+faixa;
        uvria_FEBU_BlurredBackground(x,centro+y,w,-faixa,1,0.2f,cheio,transparente);
        uvria_FEBU_BlurredBackground(x,y,w,centro,1,0.2f,cheio,cheio);
    }
}
UVRIA_JOGO(_ZN8CContext23GetBackgroundDimensionsERfS0_S0_S0_S0_6TImage) extern void uvria_CContext_GetBackgroundDimensions(float *x,float *y,float *w,float *h,float *escala,uvria_Imagem_2d imagem);
UVRIA_JOGO(_Z25FTS2D_DrawTexScaleColCropP6TImageffffjjjjffff) extern void uvria_FTS2D_DrawTexScaleColCrop_quatro(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t a,uint32_t b,uint32_t c,uint32_t d,float u,float v,float du,float dv);
/* _Z22FEBU_BlurredBackgroundffffffjj @001cfa00
*/
void uvria_FEBU_BlurredBackground(float x,float y,float w,float h,float alfa,float realce,uint32_t cima,uint32_t baixo)
{
    uvria_Imagem_2d imagem;float ox,oy,largura,altura,escala;
    uvria_FETU_GetImage(&imagem,"PKG:/Data/FE/UI/fe_backgroundBlur.png",false,-1,false,false);
    uvria_CContext_GetBackgroundDimensions(&ox,&oy,&largura,&altura,&escala,imagem);
    uint32_t a=uvria_XGSColour_AddPercentileAlpha(cima,alfa);
    uint32_t b=uvria_XGSColour_AddPercentileAlpha(cima,alfa);
    uint32_t d=uvria_XGSColour_AddPercentileAlpha(baixo,alfa);
    uint32_t c=uvria_XGSColour_AddPercentileAlpha(baixo,alfa);
    float u=x/escala-ox/escala,v=oy/escala-y/escala,du=w/escala,dv=h/escala;
    uvria_FTS2D_DrawTexScaleColCrop_quatro(&imagem,x,y,w,h,a,b,c,d,u+u,v*-2.0f,du+du,dv+dv);
    (void)uvria_XGSColour_AddPercentileAlpha(cima,realce);(void)uvria_XGSColour_AddPercentileAlpha(cima,realce);
    (void)uvria_XGSColour_AddPercentileAlpha(baixo,realce);(void)uvria_XGSColour_AddPercentileAlpha(baixo,realce);
}
UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP6TImageffffjfff) extern void uvria_FTS2D_DrawTexScaleColRot_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py);
/* _Z17FEBU_CoachStatBoxfffi @001cfb98
*/
void uvria_FEBU_CoachStatBox(float x,float y,float lado,int32_t nivel)
{
    const float pi=3.14159274f,pivo=-999999.0f;uvria_Imagem_2d imagem;
    uvria_FETU_GetImage(&imagem,"xp_logo.png",false,-1,false,false);
    uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,x,y,lado,lado,UINT32_MAX,pi,pivo,pivo);
    float parte=(float)nivel/10.0f,angulo=parte*pi;
    if(parte>0)uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,x,y,lado,lado,0xff19d242u,angulo,pivo,pivo);
    uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,x,y,lado,lado,UINT32_MAX,0,pivo,pivo);
    if(parte>0.5f)uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,x,y,lado,lado,0xff19d242u,angulo+angulo,pivo,pivo);
}
