/* Textura, animação e lista de vértices dos painéis laterais do estádio. */
#include "uvria_CXGSVertexList.h"
typedef struct { float tempo,deslocamento; } uvria_AnimacaoPainel;
typedef struct { uint16_t item[384]; } uvria_IndicesPainel;
typedef void (*uvria_ConstantePainel)(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN9CDataBase16CustomFileExistsE15ECustomFileTypei) extern bool uvria_CDataBase_CustomFileExists(int,int);
UVRIA_JOGO(_ZN9CDataBase17GetCustomFilePathE15ECustomFileType) extern const char *uvria_CDataBase_GetCustomFilePath(int);
UVRIA_JOGO(_ZN11CGfxAdboard14s_bInitialisedE) extern bool uvria_painel_iniciado;
UVRIA_JOGO(_ZN11CGfxAdboard17s_tAdboardAnimateE) extern uvria_AnimacaoPainel uvria_animacao_painel;
UVRIA_JOGO(_ZN11CGfxAdboard20s_pAdBoardVertexListE) extern uvria_CXGSVertexList *uvria_vertices_painel;
UVRIA_JOGO(_ZN11CGfxAdboard10s_uIndicesE) extern uvria_IndicesPainel uvria_indices_painel;
UVRIA_JOGO(_ZN11CGfxAdboard13s_iIndexCountE) extern int uvria_total_indices_painel;
UVRIA_JOGO(_Z17AdboardConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_AdboardConstantCB(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void *,uvria_ConstantePainel,void *,void *);

/* _ZN11CGfxAdboard14GetTexturePathEv @0015b54c
 * CDataBase_CustomFileExists devolve bool. O dublê deve fornecer 0 ou 1, pois 2 viola a ABI.
*/
const char * uvria_CGfxAdboard_GetTexturePath(void)
{
    return uvria_CDataBase_CustomFileExists(7,-1)==1?uvria_CDataBase_GetCustomFilePath(7):"PKG:/data/env/textures/adboards.png";
}

/* _ZN11CGfxAdboard8ShutdownEv @0015ba48 */
void uvria_CGfxAdboard_Shutdown(void)
{
    if(!uvria_painel_iniciado) return;
    if(uvria_vertices_painel){ uvria_vertices_painel->vt->destroi_e_apaga(uvria_vertices_painel); uvria_vertices_painel=NULL; }
    uvria_painel_iniciado=false;
}

/* _ZN11CGfxAdboard13GetAnimOffsetEv @0015bbf0 */
float uvria_CGfxAdboard_GetAnimOffset(void)
{
    return uvria_animacao_painel.deslocamento;
}

/* _ZN11CGfxAdboard6RenderEv @0015bc2c
*/
void uvria_CGfxAdboard_Render(void)
{
    uvria_CXGSMatLib_SetCallbacks(NULL,uvria_AdboardConstantCB,NULL,&uvria_animacao_painel);
    uvria_vertices_painel->vt->InsertIntoDisplayList(uvria_vertices_painel,uvria_indices_painel.item,uvria_total_indices_painel,NULL);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}


