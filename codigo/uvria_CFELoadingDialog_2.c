#include "uvria_CFEComponent.h"
typedef struct {int32_t indice;} uvria_DownloadInfoVisual_2;
UVRIA_JOGO(_ZN16CFELoadingDialog10ms_bActiveE) extern uint8_t uvria_CFELoadingDialog_ms_bActive;
UVRIA_JOGO(_ZN16CFELoadingDialog10ms_iFramesE) extern int32_t uvria_CFELoadingDialog_ms_iFrames;
UVRIA_JOGO(_ZN16CFELoadingDialog8ms_tRectE) extern uvria_TRect uvria_CFELoadingDialog_ms_tRect;
UVRIA_JOGO(_ZN16CFELoadingDialog13ms_pTitleTextE) extern const uvria_letra *uvria_CFELoadingDialog_ms_pTitleText;
UVRIA_JOGO(_ZN16CFELoadingDialog12ms_pBodyTextE) extern const uvria_letra *uvria_CFELoadingDialog_ms_pBodyText;
UVRIA_JOGO(_ZN16CFELoadingDialog8ms_eTypeE) extern uint32_t uvria_CFELoadingDialog_ms_eType;
UVRIA_JOGO(_ZN16CFELoadingDialog16ms_pCancelButtonE) extern uvria_CFEComponent *uvria_CFELoadingDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z15FEBU_RoundedBoxP5TRectjbfifbj) extern void uvria_FEBU_RoundedBox(uvria_TRect *,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *,float,float,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_Z23FETU_RenderLoadingWheelff) extern void uvria_FETU_RenderLoadingWheel(float,float);
UVRIA_JOGO(_ZN10CDownloads20GetDownloadFilesInfoEv) extern uvria_DownloadInfoVisual_2 *uvria_CDownloads_GetDownloadFilesInfo(void);
UVRIA_JOGO(g_iDownloadDBFileStrings) extern int32_t uvria_g_iDownloadDBFileStrings[12];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
/* _ZN16CFELoadingDialog6RenderEPv @001f0580
*/
void uvria_CFELoadingDialog_Render(void *dados)
{
    (void)dados;
    if(!uvria_CFELoadingDialog_ms_bActive||uvria_CFELoadingDialog_ms_iFrames<5) return;
    uvria_TRect *r=&uvria_CFELoadingDialog_ms_tRect;
    float x=r->x,y=r->y,w=r->largura,h=r->altura;
    float vw=uvria_CContext_s_fViewportWidth,vh=uvria_CContext_s_fViewportHeight;
    uint32_t sombra=0xaa000000u;
    uvria_FTS2D_DrawRectCol(0,0,x,vh,sombra);
    float direita=x+w;
    uvria_FTS2D_DrawRectCol(direita,0,vw-direita,vh,sombra);
    float largura=direita-x;
    uvria_FTS2D_DrawRectCol(x,0,largura,y,sombra);
    float baixo=y+h;
    uvria_FTS2D_DrawRectCol(x,baixo,largura,vh-baixo,sombra);
    uvria_TRect cabecalho={r->x,r->y,r->largura,20.0f};
    uvria_FEBU_RoundedBox(r,0xf5f0f0f0u,true,0,15,1.0f,false,0xff000000u);
    uvria_FEBU_RoundedBox(&cabecalho,0xffe6293bu,true,0,15,1.0f,false,0xff000000u);
    uvria_FESU_SetFont(2);uvria_XGSFont_SetAlign(2);uvria_XGSFont_SetColour(UINT32_MAX,0);
    if(uvria_CFELoadingDialog_ms_pTitleText) uvria_XGSFont_PrintfUnicode(r->x+r->largura*0.5f,r->y+2.0f,uvria_CFELoadingDialog_ms_pTitleText);
    uvria_CFEComponent *p=uvria_CFELoadingDialog_ms_pCancelButton;
    switch(uvria_CFELoadingDialog_ms_eType) {
    case 0:case 2:case 3:
        uvria_FETU_RenderLoadingWheel(r->x+r->largura*0.5f,(r->y+r->altura*0.5f)+(p?-4.0f:12.0f));break;
    case 1:case 4:case 5: {
        float deslocamento=0;
        if(p) {
            float cx=r->x+r->largura*0.5f;
            float bw=uvria_CFEComponent_GetDrawW(p);
            float by=r->y+r->altura;
            float bh=uvria_CFEComponent_GetDrawH(p);
            uvria_CFEComponent_SetPosition(p,cx-bw*0.5f,(by-bh)-8.0f,0,NULL);
            p->vt->Render(p);deslocamento=-12.0f;
        }
        uvria_FESU_SetFont(2);uvria_XGSFont_SetAlign(2);uvria_XGSFont_SetColour(0xff242424u,0);
        uvria_XGSFont_PrintfUnicode(r->x+r->largura*0.5f,r->y+32.0f,uvria_CFELoadingDialog_ms_pBodyText);
        uvria_FETU_RenderLoadingWheel(r->x+r->largura*0.5f,((deslocamento+r->y)+r->altura*0.5f)+16.0f);
        break;
    }
    case 6: {
        uvria_DownloadInfoVisual_2 *info=uvria_CDownloads_GetDownloadFilesInfo();
        uvria_FETU_RenderLoadingWheel(r->x+r->largura*0.5f,(r->y+r->altura*0.5f)+16.0f);
        uvria_FESU_SetFont(1);uvria_XGSFont_SetColour(0xff242424u,0);uvria_XGSFont_SetAlign(2);
        if(info->indice) uvria_XGSFont_PrintfUnicode(r->x+r->largura*0.5f,r->y+32.0f,uvria_FTSstring(uvria_g_iDownloadDBFileStrings[info->indice]));
        break;
    }
    case 7:uvria_FETU_RenderLoadingWheel(r->x+r->largura*0.5f,r->y+50.0f);break;
    default:break;
    }
}
