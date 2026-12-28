/* A tela de título e seus estados de desenho. */
#include "uvria_CFEPanelScreen.h"
typedef struct { uvria_CFEPanelScreen tela; float tempo; uint8_t desconhecido_f0[4]; float largura_legal,escala_legal; uint8_t desconhecido_fc[4]; float tempo_modo; uint8_t desconhecido_104[4]; bool legal_pronto; uint8_t etapa; } uvria_TelaTitulo_2;
UVRIA_LAYOUT32(uvria_TelaTitulo_2,tempo,0xec);
UVRIA_LAYOUT32(uvria_TelaTitulo_2,tempo_modo,0x100);
UVRIA_LAYOUT32(uvria_TelaTitulo_2,etapa,0x109);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *,bool,bool,void (*)(void *),void *);
UVRIA_JOGO(_ZN9CFESTitle12ms_iPrevModeE) extern uint32_t uvria_CFESTitle_ms_iPrevMode;
UVRIA_JOGO(_ZN9CFESTitle8ms_iModeE) extern uint32_t uvria_CFESTitle_ms_iMode;
void uvria_CFESTitle_RenderLegal(uvria_TelaTitulo_2 *);
void uvria_CFESTitle_RenderTitle(uvria_TelaTitulo_2 *);
UVRIA_JOGO(_ZN9CFESTitle18RenderDataDownloadEv) extern void uvria_CFESTitle_RenderDataDownload(void);
UVRIA_JOGO(_ZN7CConfig15GetMessagesInfoEv) extern void *uvria_CConfig_GetMessagesInfo(void);
UVRIA_JOGO(_ZN13CMessagesInfo14RenderMessagesEv) extern void uvria_CMessagesInfo_RenderMessages(void *);
UVRIA_JOGO(_ZN10CDownloads20GetDownloadFilesInfoEv) extern void uvria_CDownloads_GetDownloadFilesInfo(void);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
/* _ZN9CFESTitle6RenderEv @00245a5c
*/
void uvria_CFESTitle_Render(uvria_TelaTitulo_2 *este)
{
    if(!este->etapa) {
        uvria_FTS2D_DrawRectCol(0,0,uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight,UINT32_MAX);
        return;
    }
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    if(uvria_CFESTitle_ms_iPrevMode!=uvria_CFESTitle_ms_iMode) {
        este->tempo_modo=este->tempo;
        uvria_CFESTitle_ms_iPrevMode=uvria_CFESTitle_ms_iMode;
    }
    if(uvria_CFESTitle_ms_iPrevMode<2) uvria_CFESTitle_RenderLegal(este);
    else if(uvria_CFESTitle_ms_iPrevMode==2) uvria_CFESTitle_RenderTitle(este);
    else uvria_CFESTitle_RenderDataDownload();
    void *mensagens=uvria_CConfig_GetMessagesInfo();
    if(mensagens&&uvria_CFESTitle_ms_iMode==2) uvria_CMessagesInfo_RenderMessages(mensagens);
    uvria_CDownloads_GetDownloadFilesInfo();
}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t,float,const uvria_letra *,...);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float,float,int32_t,float,float,const uvria_letra *,...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
/* _ZN9CFESTitle11RenderLegalEv @00244e58
*/
void uvria_CFESTitle_RenderLegal(uvria_TelaTitulo_2 *este)
{
    uvria_letra texto[8192];
    if(uvria_CFESTitle_ms_iMode==1) {
        const uvria_letra *a=uvria_FTSstring(0x31c),*b=uvria_FTSstring(0x31d),*c=uvria_FTSstring(0x31e);
        uvria_xsprintf_c(texto,"%s\n\n%s %s",a,b,c);
    } else uvria_xstrcpy(texto,uvria_FTSstring(0x31a));
    (void)uvria_xstrlen(texto);
    uvria_FESU_SetFont(2);
    uvria_FESU_SetFontScale(este->escala_legal,-1.0f);
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,este->largura_legal,texto);
    while(dim.y>=uvria_CContext_s_fViewportHeight-80.0f) {
        este->escala_legal-=0.01f;
        uvria_FESU_SetFontScale(este->escala_legal,-1.0f);
        dim=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,este->largura_legal,texto);
    }
    float w;
    do {
        este->largura_legal-=2.0f;
        w=uvria_CContext_s_fViewportWidth;
        dim=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,este->largura_legal,texto);
    } while(dim.y<=(uvria_CContext_s_fViewportHeight-80.0f)-((w-20.0f)-este->largura_legal));
    este->largura_legal+=2.0f;
    float h=uvria_CContext_s_fViewportHeight;
    uvria_XGSFont_SetAlign(2);
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel);
    uvria_FTS2D_DrawRectCol(r.x,r.y,r.largura,r.altura,0x32000000u);
    uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_XGSFont_PrintWrapfUnicode(uvria_CContext_s_fViewportWidth*0.5f,((h-dim.y)+10.0f)*0.5f,2,este->largura_legal,uvria_CContext_s_fViewportHeight,texto);
    uvria_XGSFont_SetAlign(1);
    int32_t id=este->legal_pronto?(uvria_CFESTitle_ms_iMode==0?0x31b:0x72d):0x118;
    uvria_xstrcpy(texto,uvria_FTSstring(id));
    uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_XGSFont_PrintfUnicode(uvria_CContext_s_fViewportWidth-5.0f,(uvria_CContext_s_fViewportHeight-22.0f)+6.0f,texto);
}

typedef struct {void *textura,*atlas;uint32_t indice;uint16_t flags;uint8_t desconhecido_e[2];int32_t largura,altura;} uvria_TImageTelaTitulo_2;
UVRIA_TAMANHO32(uvria_TImageTelaTitulo_2,0x18);
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float,float,float,float,float);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *,const uvria_letra *,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_TImageTelaTitulo_2 *imagem,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_TImageTelaTitulo_2 *,float,float,float,float);
/* _ZN9CFESTitle11RenderTitleEv @00245b94
*/
void uvria_CFESTitle_RenderTitle(uvria_TelaTitulo_2 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_TRect area=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)p);
    float t=uvria_CFEComponent_s_fTransitionTime;
    if(t<=0.0f) {
        float f=este->tempo<0.5f?este->tempo+este->tempo:1.0f;
        (void)uvria_XMATH_InterpolateClampFloat(f,0.0f,1.0f,0.0f,277.0f);
        (void)uvria_XMATH_InterpolateClampFloat(f,0.0f,1.0f,0.0f,52.0f);
    } else (void)uvria_XMATH_InterpolateClampFloat(1.0f-t,0.5f,1.0f,0.0f,1.0f);
    uvria_letra texto[512];
    if(uvria_CFEComponent_s_fTransitionTime<=0.0f) {
        uvria_FESU_SetFont(0);
        uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_SetColour(UINT32_MAX,0);
        float w=uvria_CContext_s_fViewportWidth-16.0f;
        (void)uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,w,uvria_FTSstring(0x33d));
        uvria_FESU_Capitalize(texto,uvria_FTSstring(0x33d),512);
        uvria_XGSFont_PrintWrapfUnicode(uvria_CContext_s_fViewportWidth*0.5f,area.y+5.0f,2,uvria_CContext_s_fViewportWidth-16.0f,uvria_CContext_s_fViewportHeight*0.5f,texto);
    }
    if(uvria_CFEComponent_s_fTransitionTime<=0.0f) {
        uvria_XGSFont_SetAlign(2);
        uvria_FESU_SetFont(2);
        uvria_XGSFont_SetColour(UINT32_MAX,0);
        p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
        float y=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)p);
        p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
        float h=uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)p);
        const uvria_letra *a=uvria_FTSstring(0x165),*b=uvria_FTSstring(0x166);
        uvria_xsprintf_c(texto,"%s %s",a,b);
        uvria_FESU_SetFontScaleForWidth(texto,140,-1.0f);
        uvria_XGSFont_PrintfUnicode(area.x+area.largura*0.5f,((y+h)-20.0f)+4.0f,texto);
    }
    uvria_TImageTelaTitulo_2 img;
    uvria_FETU_GetImage(&img,"PKG:/Data/FE/fts_logo_large.png",false,-1,false,false);
    float w=uvria_CContext_s_fViewportWidth, h=uvria_CContext_s_fViewportHeight;
    float terco=w/3.0f,largura=(terco+terco)-30.0f;
    float escala=largura/(float)img.largura,altura=escala*(float)img.altura;
    int32_t margem=(int32_t)(escala*8.0f);
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0xff303030u,0.1f);
    uvria_FTS2D_DrawRectCol(2.0f,(h*0.4f+(float)margem)+1.0f,w-4.0f,altura-(float)(margem*2),cor);
    uvria_FTS2D_DrawTexScale_imagem(&img,(uvria_CContext_s_fViewportWidth-largura)*0.5f,uvria_CContext_s_fViewportHeight*0.4f,largura,altura);
}
