#include "uvria_CXGSVertexList.h"
UVRIA_JOGO(_ZN6CGFXFX22ms_pVertexListAdditiveE) extern uvria_CXGSVertexList *uvria_CGFXFX_ms_pVertexListAdditive;
UVRIA_JOGO(_ZN6CGFXFX14ms_pVertexListE) extern uvria_CXGSVertexList *uvria_CGFXFX_ms_pVertexList;
UVRIA_JOGO(_ZN6CGFXFX18ms_iCineBorderSizeE) extern int uvria_CGFXFX_ms_iCineBorderSize;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext12Begin2DSceneEv) extern void uvria_CContext_Begin2DScene(void);
UVRIA_JOGO(_ZN8CContext10End2DSceneEv) extern void uvria_CContext_End2DScene(void);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,unsigned);

/* _ZN6CGFXFX8ShutdownEv @00369164 */
void uvria_CGFXFX_Shutdown(void)
{
    if(uvria_CGFXFX_ms_pVertexListAdditive){uvria_CGFXFX_ms_pVertexListAdditive->vt->destroi_e_apaga(uvria_CGFXFX_ms_pVertexListAdditive); uvria_CGFXFX_ms_pVertexListAdditive=NULL;}
    if(uvria_CGFXFX_ms_pVertexList){uvria_CGFXFX_ms_pVertexList->vt->destroi_e_apaga(uvria_CGFXFX_ms_pVertexList); uvria_CGFXFX_ms_pVertexList=NULL;}
}

/* _ZN6CGFXFX8Render2DEv @00369a84 */
void uvria_CGFXFX_Render2D(void)
{
    uvria_CContext_Begin2DScene();
    if(uvria_CGFXFX_ms_iCineBorderSize){
        uvria_FTS2D_DrawRectCol(0,0,uvria_CContext_s_fViewportWidth,(float)uvria_CGFXFX_ms_iCineBorderSize,0xff000000u);
        float h=(float)uvria_CGFXFX_ms_iCineBorderSize;
        uvria_FTS2D_DrawRectCol(0,uvria_CContext_s_fViewportHeight-h,uvria_CContext_s_fViewportWidth,h,0xff000000u);
    }
    uvria_CContext_End2DScene();
}


