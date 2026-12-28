#include "uvria_CFEComponent.h"
typedef struct {void *textura,*atlas;uint32_t indice;uint16_t flags;uint8_t pad[2];int32_t largura,altura;} uvria_FEBUImagem_2;
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffjjjj) extern void uvria_FTS2D_DrawRectCol_quatro(float,float,float,float,uint32_t,uint32_t,uint32_t,uint32_t);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_FEBUImagem_2 *,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP6TImageffffjjjjfff) extern void uvria_FTS2D_DrawTexScaleColRot_quatro(uvria_FEBUImagem_2 *,float,float,float,float,uint32_t,uint32_t,uint32_t,uint32_t,float,float,float);
UVRIA_JOGO(_Z10FEBU_Bevelffffff) extern void uvria_FEBU_Bevel(float,float,float,float,float,float);
/* _Z15FEBU_RoundedBoxffffjbfifbj @001cdcac
*/
void uvria_FEBU_RoundedBox_coordenadas(float x,float y,float w,float h,uint32_t cor,bool plano,float raio,int32_t mascara,float alfa,bool extra,uint32_t contorno)
{
    (void)extra;(void)contorno;
    if(raio==0.0f) {
        uint32_t c=plano?cor:uvria_XMixCol(cor,0xff000000u,alfa*0.3f);
        uvria_FTS2D_DrawRectCol_quatro(x,y,w,h,cor,cor,c,c);
        return;
    }
    uvria_FEBUImagem_2 imagem;
    uvria_FETU_GetImage(&imagem,"PKG:/data/fe/panel/panelCorner_mask.png",false,-1,false,false);
    (void)uvria_XMixCol(cor,0xff000000u,0.4f);
    uint32_t b=uvria_XMixCol(cor,0xff000000u,0.3f);
    uint32_t a=uvria_XMixCol(cor,0xff000000u,0.0f);
    uint32_t c=uvria_XMixCol(b,0xff000000u,0.0f);
    uint32_t tl=cor,br=cor,bl=cor;
    if(!plano) {
        tl=a;br=b;bl=c;
        if(alfa!=1.0f) {
            bl=uvria_XMixCol(a,0xff000000u,alfa*0.3f);
            br=uvria_XMixCol(cor,0xff000000u,alfa*0.3f);
        }
    }
    float dobro=raio+raio;
    uvria_FTS2D_DrawRectCol_quatro(x+raio,y,w-dobro,h,tl,cor,br,bl);
    uint32_t lt=tl,rt=cor,rb=br,lb=bl;
    if(mascara&4) {
        lt=uvria_XMixCol(tl,bl,raio/h);
        uvria_FTS2D_DrawTexScaleColRot_quatro(&imagem,x,y,raio,raio,tl,lt,lt,tl,1.57079637f,-999999.0f,-999999.0f);
    }
    if(mascara&8) {
        rt=uvria_XMixCol(cor,br,raio/h);
        uvria_FTS2D_DrawTexScaleColRot_quatro(&imagem,(x+w)-raio,y,raio,raio,rt,rt,cor,cor,3.14159274f,-999999.0f,-999999.0f);
    }
    if(mascara&2) {
        rb=uvria_XMixCol(cor,br,1.0f-raio/h);
        uvria_FTS2D_DrawTexScaleColRot_quatro(&imagem,(x+w)-raio,(y+h)-raio,raio,raio,br,rb,rb,br,-1.57079637f,-999999.0f,-999999.0f);
    }
    if(mascara&1) {
        lb=uvria_XMixCol(tl,bl,1.0f-raio/h);
        uvria_FTS2D_DrawTexScaleColRot_quatro(&imagem,x,(y+h)-raio,raio,raio,lb,lb,bl,bl,0,-999999.0f,-999999.0f);
    }
    float esquerda=0,direita=0,dy1=0,dy2=0;
    if(!(mascara&4)) {esquerda+=raio;dy1=-raio;}
    if(!(mascara&8)) {direita+=raio;dy2=-raio;}
    if(!(mascara&1)) esquerda+=raio;
    if(!(mascara&2)) direita+=raio;
    uvria_FTS2D_DrawRectCol_quatro(x,(y+raio)+dy1,raio,(h-dobro)+esquerda,lt,lt,lb,lb);
    uvria_FTS2D_DrawRectCol_quatro((x+w)-raio,(y+raio)+dy2,raio,(h-dobro)+direita,rt,rt,rb,rb);
    if(mascara&16) uvria_FEBU_Bevel(x,(y+h)-0.5f,w,0.5f,0.8f,0.6f);
}

#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile13GetCurXPLevelEv) extern int32_t uvria_CMyProfile_GetCurXPLevel(uvria_CMyProfile *);
UVRIA_JOGO(_ZN10CMyProfile10GetXPLevelEi) extern int32_t uvria_CMyProfile_GetXPLevel(uvria_CMyProfile *,int32_t);
UVRIA_JOGO(_ZN10CMyProfile20GetXPLevelBoundariesEiRiS0_) extern void uvria_CMyProfile_GetXPLevelBoundaries(uvria_CMyProfile *,int32_t,int32_t *inicio,int32_t *fim);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(sinf) extern float uvria_sinf(float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float,float,float);
UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP6TImageffffjfff) extern void uvria_FTS2D_DrawTexScaleColRot_imagem(uvria_FEBUImagem_2 *,float,float,float,float,uint32_t,float,float,float);
UVRIA_JOGO(cos) extern double uvria_cos(double);
UVRIA_JOGO(sin) extern double uvria_sin(double);
UVRIA_JOGO(_ZN10CFEEffects26ProcessVerticalXPWaterfallEfff) extern void uvria_CFEEffects_ProcessVerticalXPWaterfall(float,float,float);
UVRIA_JOGO(_ZN10CFEEffects24ProcessLevelUpCircleAnimEfff) extern void uvria_CFEEffects_ProcessLevelUpCircleAnim(float,float,float);
/* _Z10FEBU_XPBarffffiRi22ECreditRewardAnimStateji @001cf1c4
*/
bool uvria_FEBU_XPBar(float x,float y,float w,float h,int32_t xp,int32_t *quadro,int32_t estado,uint32_t cor,int32_t nivel)
{
    if(nivel==-1) nivel=uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile);
    int32_t atual=uvria_CMyProfile_GetXPLevel(&uvria_MP_cMyProfile,xp);
    int32_t inicio,fim;
    uvria_CMyProfile_GetXPLevelBoundaries(&uvria_MP_cMyProfile,atual,&inicio,&fim);
    int32_t q=*quadro;
    if(nivel<atual||q) *quadro=estado==3&&q>39?0:q+1;
    uvria_FESU_SetFont(2);uvria_XGSFont_SetAlign(0);uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_FEBUImagem_2 imagem;
    uvria_FETU_GetImage(&imagem,"xp_logo.png",false,-1,false,false);
    uint32_t tom=nivel==19?0xffdcb900u:0xff0080ffu;
    uint32_t brilho=0xff000000u;
    if(*quadro) {
        float fase=uvria_XMATH_InterpolateClampFloat((float)*quadro,0,40.0f,0,3.14159274f);
        float b=uvria_sinf(fase)*200.0f;uint32_t v=b>0?(uint32_t)b:0;
        brilho=v|(v<<8)|(v<<16)|0xff000000u;
    }
    uvria_FESU_SetFont(2);uvria_XGSFont_SetAlign(0);uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_letra texto[64];
    uvria_xsprintf_c(texto,"%s %i",uvria_FTSstring(0x87b),atual+1);
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(texto);
    float tam=h-2.0f;
    uvria_XGSFont_PrintfUnicode((h*0.5f+((w-dim.x)*0.5f+x))+3.0f,(tam-dim.y)*0.5f+y,texto);
    float fracao=(float)(xp-inicio)/(float)(fim-inicio);
    float ang=fracao*3.14159274f;ang+=ang;
    float a=uvria_XMATH_ClampFloat(ang,0,3.14159274f);
    float b=uvria_XMATH_ClampFloat(ang,0,6.28318548f);
    float xx=(((w-dim.x)-tam)*0.5f+x)-3.0f,yy=y+1.0f;
    uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,xx,yy,tam,tam,UINT32_MAX,3.14159274f,-999999.0f,-999999.0f);
    if(fracao>0) uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,xx,yy,tam,tam,tom,a,-999999.0f,-999999.0f);
    uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,xx,yy,tam,tam,UINT32_MAX,0,-999999.0f,-999999.0f);
    if(fracao>0.5f) uvria_FTS2D_DrawTexScaleColRot_imagem(&imagem,xx,yy,tam,tam,tom,b,-999999.0f,-999999.0f);
    float centro_x=xx+tam*0.5f,centro_y=yy+tam*0.5f;
    if(cor!=0xff000000u&&!*quadro) {
        double theta=(double)(b-1.57079637f),r=(double)(tam*0.5f-2.0f);
        double c=uvria_cos(theta),s=uvria_sin(theta);
        uvria_CFEEffects_ProcessVerticalXPWaterfall((float)((double)centro_x+r*c),(float)((double)centro_y+r*s),5.0f);
    }
    if(brilho!=0xff000000u) uvria_CFEEffects_ProcessLevelUpCircleAnim(centro_x,centro_y,5.0f);
    return *quadro!=0;
}
