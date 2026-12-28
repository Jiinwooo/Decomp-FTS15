/* Iluminação central nos tutoriais. */
#include "uvria_CHudComponent.h"
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z15XGS2D_DrawRect4ffffjjjjfff) extern void uvria_XGS2D_DrawRect4(float x,float y,float largura,float altura,uint32_t a,uint32_t b,uint32_t c,uint32_t d,float z,float u,float v);

/* _ZN21CHudCompTutorialPopup20DrawCentralSpotLightEv @0028b0c4 */
void uvria_CHudCompTutorialPopup_DrawCentralSpotLight(void)
{
    float w=uvria_CContext_s_fViewportWidth*0.5f,h=uvria_CContext_s_fViewportHeight*0.5f;
    uint32_t escuro=0xd2000000u,claro=0x00141414u;
    uvria_XGS2D_DrawRect4(0,0,w,h,escuro,escuro,claro,escuro,0,-999999.0f,-999999.0f);
    uvria_XGS2D_DrawRect4(w,0,w,h,escuro,escuro,escuro,claro,0,-999999.0f,-999999.0f);
    uvria_XGS2D_DrawRect4(w,h,w,h,claro,escuro,escuro,escuro,0,-999999.0f,-999999.0f);
    uvria_XGS2D_DrawRect4(0,h,w,h,escuro,claro,escuro,escuro,0,-999999.0f,-999999.0f);
}

UVRIA_JOGO(_Z14XGS2D_DrawRectffffjfff) extern void uvria_XGS2D_DrawRect(float x,float y,float largura,float altura,uint32_t cor,float z,float u,float v);

/* _ZN21CHudCompTutorialPopup13DrawSpotLightEii @0028ad84
*/
void uvria_CHudCompTutorialPopup_DrawSpotLight(uvria_CHudComponent *este,int32_t x,int32_t y)
{
    (void)este;
    float cx=(float)x,cy=(float)y;
    float w=uvria_CContext_s_fViewportWidth*0.5f,h=uvria_CContext_s_fViewportHeight*0.5f;
    float esq=cx-w,topo=cy-h;
    uint32_t escuro=0xd2000000u,claro=0x00141414u;
    uvria_XGS2D_DrawRect4(esq,topo,w,h,escuro,escuro,claro,escuro,0,-999999.0f,-999999.0f);
    uvria_XGS2D_DrawRect4(cx,topo,w,h,escuro,escuro,escuro,claro,0,-999999.0f,-999999.0f);
    uvria_XGS2D_DrawRect4(cx,cy,w,h,claro,escuro,escuro,escuro,0,-999999.0f,-999999.0f);
    uvria_XGS2D_DrawRect4(esq,cy,w,h,escuro,claro,escuro,escuro,0,-999999.0f,-999999.0f);
    if(esq>0.0f) {
        uvria_XGS2D_DrawRect(0,0,esq,uvria_CContext_s_fViewportHeight,escuro,0,-999999.0f,-999999.0f);
        if(topo>0.0f) {
            uvria_XGS2D_DrawRect(esq,0,uvria_CContext_s_fViewportWidth-esq,topo,escuro,0,-999999.0f,-999999.0f);
        } else {
            float fundo=cy+h;
            if(fundo<uvria_CContext_s_fViewportHeight)
                uvria_XGS2D_DrawRect(esq,fundo,uvria_CContext_s_fViewportWidth-esq,uvria_CContext_s_fViewportHeight-fundo,escuro,0,-999999.0f,-999999.0f);
        }
    } else {
        float dir=cx+w;
        if(dir>=uvria_CContext_s_fViewportWidth) return;
        uvria_XGS2D_DrawRect(dir,0,uvria_CContext_s_fViewportWidth-dir,uvria_CContext_s_fViewportHeight,escuro,0,-999999.0f,-999999.0f);
        if(topo>0.0f) {
            uvria_XGS2D_DrawRect(0,0,dir,topo,escuro,0,-999999.0f,-999999.0f);
        } else {
            float fundo=cy+h;
            if(fundo<uvria_CContext_s_fViewportHeight)
                uvria_XGS2D_DrawRect(0,fundo,dir,uvria_CContext_s_fViewportHeight-fundo,escuro,0,-999999.0f,-999999.0f);
        }
    }
}

#include "uvria_pontos.h"
typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_TImageTutorial_2;
UVRIA_TAMANHO32(uvria_TImageTutorial_2,24);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_TImageTutorial_2 *imagem,const char *nome,bool a,int32_t formato,bool b,bool c);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z13FTS2D_DrawTexP6TImageff) extern void uvria_FTS2D_DrawTex(uvria_TImageTutorial_2 *imagem,float x,float y);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_TImageTutorial_2 *imagem,float x,float y,float largura,float altura);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *saida,const uvria_letra *entrada,int32_t maximo);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float limite);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float x,float y,const uvria_letra *texto);
UVRIA_JOGO(_Z36XGSFont_GetUnicodeTextDimensionsWrap13EFontWrapTypefPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrap(int32_t modo,float largura,const uvria_letra *texto);
UVRIA_JOGO(_Z24XGSFont_PrintWrapUnicodeff13EFontWrapTypeffPKw) extern void uvria_XGSFont_PrintWrapUnicode(float x,float y,int32_t modo,float largura,float altura,const uvria_letra *texto);

/* _ZN21CHudCompTutorialPopup15DrawTutorialBoxEbiiPwfS0_ff @0028aa14
*/
void uvria_CHudCompTutorialPopup_DrawTutorialBox(uvria_CHudComponent *este,bool aponta,int32_t px,int32_t py,uvria_letra *titulo,float escala_titulo,uvria_letra *corpo,float escala_corpo,float extra)
{
    (void)este;(void)extra;
    uvria_TImageTutorial_2 img={0};
    float x,y;
    if(aponta) {
        /* O método de iluminação não usa o primeiro argumento, que a chamada original aponta para a imagem local. */
        uvria_CHudCompTutorialPopup_DrawSpotLight((uvria_CHudComponent *)&img,px,py);
        uvria_FETU_GetImage(&img,"HUD_Tutorial_Arrow.png",false,-1,false,false);
        float base=(float)(px+img.largura/2);
        if((float)px<uvria_CContext_s_fViewportWidth*0.5f) x=base+2.0f;
        else x=(base-2.0f)-340.0f;
        y=(float)(py-img.altura)-19.0f;
    } else {
        uvria_CHudCompTutorialPopup_DrawCentralSpotLight();
        y=(uvria_CContext_s_fViewportHeight-70.0f)*0.5f;
        x=(uvria_CContext_s_fViewportWidth-340.0f)*0.5f;
    }
    float topo=y-19.0f;
    uvria_FTS2D_DrawRectCol(x,topo,340.0f,70.0f,0xf5f0f0f0u);
    uvria_FTS2D_DrawRectCol(x,topo,340.0f,20.0f,0xffe6293bu);
    if(aponta) {
        if((float)px<uvria_CContext_s_fViewportWidth*0.5f) uvria_FTS2D_DrawTex(&img,x-4.0f,y+5.0f);
        else uvria_FTS2D_DrawTexScale_imagem(&img,x+340.0f+4.0f,y+5.0f,(float)-img.largura,(float)img.altura);
    }
    if(titulo) {
        uvria_FESU_SetFont(1);
        uvria_FESU_SetFontScale(escala_titulo,-1.0f);
        uvria_XGSFont_SetColour(UINT32_MAX,0);
        uvria_XGSFont_SetAlign(2);
        uvria_FESU_Capitalize(titulo,titulo,256);
        uvria_FESU_SetFontScaleForWidth(titulo,220,-1.0f);
        uvria_XGSFont_PrintUnicode(x+170.0f,topo+4.0f,titulo);
    }
    if(corpo) {
        uvria_FESU_SetFontScale(escala_corpo,-1.0f);
        uvria_XGSFont_SetColour(0xff242424u,0);
        uvria_XGSFont_SetAlign(2);
        uvria_CXGSVector32x2 d=uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,320.0f,corpo);
        uvria_XGSFont_PrintWrapUnicode(x+170.0f,y+((70.0f-d.y)-19.0f)*0.5f,2,320.0f,90.0f,corpo);
    }
}
