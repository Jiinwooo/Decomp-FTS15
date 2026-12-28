#include "uvria_CXGSVertexList.h"
UVRIA_JOGO(_Z16GravelMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_GravelMaterialCB(const void *,int,void **,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *,int,void **,void *),void *,void *,void *);
UVRIA_JOGO(_ZN10CGfxGravel14ms_pVertexListE) extern uvria_CXGSVertexList *uvria_CGfxGravel_ms_pVertexList;
UVRIA_JOGO(_ZN10CGfxGravel18ms_pEdgeVertexListE) extern uvria_CXGSVertexList *uvria_CGfxGravel_ms_pEdgeVertexList;
UVRIA_JOGO(_ZN10CGfxGravel11ms_uIndicesE) extern uint16_t uvria_CGfxGravel_ms_uIndices[24];

/* _ZN10CGfxGravel6RenderEv @0016edd0 */
void uvria_CGfxGravel_Render(void)
{
    uvria_CXGSMatLib_SetCallbacks(uvria_GravelMaterialCB,NULL,NULL,NULL);
    uvria_CGfxGravel_ms_pVertexList->vt->InsertIntoDisplayList(uvria_CGfxGravel_ms_pVertexList,uvria_CGfxGravel_ms_uIndices,24,NULL);
    uvria_CGfxGravel_ms_pEdgeVertexList->vt->InsertIntoDisplayList(uvria_CGfxGravel_ms_pEdgeVertexList,uvria_CGfxGravel_ms_uIndices,24,NULL);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}


