#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;int32_t titulo;char imagem[256],sobreposta[256];uint8_t apagado,pad[3];float efeito;uint8_t sobrepor,pulsar;} uvria_PictureButton_2;
UVRIA_LAYOUT32(uvria_PictureButton_2,efeito,0x2ac);
typedef struct {void *textura,*atlas;uint32_t indice;uint16_t flags;uint8_t pad[2];int32_t largura,altura;} uvria_PictureImagem_2;
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_ZN12CFEComponent17s_fAlpha_MenuItemE) extern float uvria_CFEComponent_s_fAlpha_MenuItem;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN12CFEComponent8s_fPulseE) extern float uvria_CFEComponent_s_fPulse;
UVRIA_JOGO(_Z27XMATH_InterpolateClampColorfffjj) extern uint32_t uvria_XMATH_InterpolateClampColor(float,float,float,uint32_t,uint32_t);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_PictureImagem_2 *imagem,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_PictureImagem_2 *,float,float,float,float,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
/* _ZN20CFEPictureMenuButton6RenderEv @001fb3b0
*/
void uvria_CFEPictureMenuButton_Render(uvria_PictureButton_2 *este)
{
    uvria_CFEComponent *p=&este->peca;
    if(!uvria_CFEComponent_IsOnScreen(p)) return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(p);
    float t=1.0f-uvria_CFEComponent_s_fTransitionTime;
    float inicio=este->efeito>0?0.4f:0.7f;
    uint32_t cor=UINT32_MAX;
    if(este->efeito<=0) cor=uvria_XMATH_InterpolateClampColor(t,inicio,1.0f,0xff000000u,UINT32_MAX);
    cor=uvria_XGSColour_AddPercentileAlpha(cor,uvria_CFEComponent_s_fAlpha_MenuItem);
    uint32_t texto=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,uvria_CFEComponent_s_fAlpha_MenuItem);
    if(este->apagado) {texto=0x808080u;cor=texto|((uint32_t)(int32_t)(uvria_CFEComponent_s_fAlpha_MenuItem*255.0f)<<24);}
    uvria_PictureImagem_2 imagem;
    uvria_FETU_GetImage(&imagem,este->imagem,false,-1,false,false);
    if(imagem.flags) {
        float alvo=este->efeito>0?30.0f:10.0f;
        float largura=uvria_XMATH_InterpolateClampFloat(t,inicio,1.0f,alvo,uvria_CFEComponent_GetDrawW(p));
        float altura=uvria_XMATH_InterpolateClampFloat(t,inicio,1.0f,alvo,uvria_CFEComponent_GetDrawH(p));
        float escala=este->efeito/6.0f+1.0f;
        float x=uvria_CFEComponent_GetDrawX(p);
        largura*=escala;altura*=escala;
        float w=uvria_CFEComponent_GetDrawW(p),y=uvria_CFEComponent_GetDrawY(p),h=uvria_CFEComponent_GetDrawH(p);
        y-=(altura-h)*0.5f;x-=(largura-w)*0.5f;
        if(este->pulsar) {
            float pulso=uvria_CFEComponent_s_fPulse;
            largura+=pulso;altura+=pulso;x-=pulso*0.5f;y-=pulso*0.5f;
        }
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,x,y,largura,altura,cor);
    }
    if(este->sobrepor) {
        uvria_FETU_GetImage(&imagem,este->sobreposta,false,-1,false,false);
        float x=uvria_CFEComponent_GetDrawX(p),y=uvria_CFEComponent_GetDrawY(p),w=uvria_CFEComponent_GetDrawW(p),h=uvria_CFEComponent_GetDrawH(p);
        uint32_t c=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,uvria_CFEComponent_s_fAlpha_General);
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,x,y,w,h,c);
    }
    if(este->titulo!=-1) {
        uvria_FESU_SetFont(3);uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_SetColour(cor,0);uvria_FESU_SetFontScale(t,-1.0f);
        uvria_XGSFont_SetColour(texto,0);uvria_XGSFont_SetAlign(2);
        float x=uvria_CFEComponent_GetDrawX(p),w=uvria_CFEComponent_GetDrawW(p),y=uvria_CFEComponent_GetDrawY(p),h=uvria_CFEComponent_GetDrawH(p);
        uvria_XGSFont_PrintfUnicode(x+w*0.5f,y+h,uvria_FTSstring(este->titulo));
    }
}
