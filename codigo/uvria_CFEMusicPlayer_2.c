/* Renderiza apenas a notificação textual/visual; não reproduz áudio. */
#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;int32_t desconhecido_a4,quadro;} uvria_MusicPlayerVisual_2;
UVRIA_LAYOUT32(uvria_MusicPlayerVisual_2,quadro,0xa8);
typedef struct {void *textura,*atlas;uint32_t indice;uint16_t flags;uint8_t desconhecido_e[2];int32_t largura,altura;} uvria_MusicImagem_2;
UVRIA_JOGO(_ZN13CXGSBannerAds11GetAdHeightEbfb) extern int32_t uvria_CXGSBannerAds_GetAdHeight(bool,float,bool);
UVRIA_JOGO(_ZN13CXGSBannerAds17GetIsBannerActiveEv) extern bool uvria_CXGSBannerAds_GetIsBannerActive(void);
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z22XMATH_InterpolateFloatfffff) extern float uvria_XMATH_InterpolateFloat(float,float,float,float,float);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_MusicImagem_2 *,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_MusicImagem_2 *,float,float,float,float);
UVRIA_JOGO(_Z25SNDFE_Music_GetArtistNamev) extern const char *uvria_SNDFE_Music_GetArtistName(void);
UVRIA_JOGO(_Z24SNDFE_Music_GetTrackNamev) extern const char *uvria_SNDFE_Music_GetTrackName(void);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z26XGSFont_GetTextDimensionsfPKcz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetTextDimensionsf(const char *,...);
UVRIA_JOGO(_Z14XGSFont_PrintfffPKcz) extern void uvria_XGSFont_Printf(float,float,const char *,...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *,...);
/* _ZN14CFEMusicPlayer6RenderEv @001f5c84
*/
void uvria_CFEMusicPlayer_Render(uvria_MusicPlayerVisual_2 *este)
{
    if(este->quadro<0) return;
    int32_t altura=0;
    (void)uvria_CXGSBannerAds_GetAdHeight(false,-1.0f,false);
    if(uvria_CXGSBannerAds_GetIsBannerActive()) {
        int32_t a=uvria_CXGSBannerAds_GetAdHeight(false,-1.0f,false);
        altura=(int32_t)((float)a*(uvria_CContext_s_fViewportHeight/uvria_CContext_s_fHardwareHeight));
    }
    int32_t quadro=este->quadro;
    float y;
    if(quadro<25) y=uvria_XMATH_InterpolateFloat((float)quadro,0,25.0f,(float)(altura-30),(float)altura);
    else if(quadro<105) y=(float)altura;
    else if(quadro<130) y=uvria_XMATH_InterpolateFloat((float)quadro,105.0f,130.0f,(float)altura,(float)(altura-30));
    else {y=-30.0f;este->quadro=-1;}
    uvria_FTS2D_DrawRectCol(0,y,uvria_CContext_s_fViewportWidth,24.0f,0xeb000000u);
    uvria_MusicImagem_2 imagem;
    uvria_FETU_GetImage(&imagem,"musicplay.png",false,-1,false,false);
    uvria_FTS2D_DrawTexScale_imagem(&imagem,5.0f,y+2.0f,20.0f,20.0f);
    const char *artista=uvria_SNDFE_Music_GetArtistName(),*faixa=uvria_SNDFE_Music_GetTrackName();
    uvria_letra conector[32];
    uvria_xstrcpy(conector,uvria_FTSstring(0xa9b));
    uvria_FESU_SetFont(2);uvria_XGSFont_SetAlign(0);uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetTextDimensionsf(faixa);
    y+=5.0f;uvria_XGSFont_Printf(35.0f,y,faixa);
    uvria_FESU_SetFont(1);uvria_XGSFont_SetColour(0xffa0a0a0u,0);
    float x=(dim.x+5.0f)+35.0f;
    uvria_XGSFont_PrintfUnicode(x,y+1.0f,conector);
    dim=uvria_XGSFont_GetUnicodeTextDimensionsf(conector);
    uvria_FESU_SetFont(2);uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_XGSFont_Printf(x+(dim.x+5.0f),y,artista);
}
