/* Animação da publicidade e projeção sobre o gramado. */
#include "uvria_CXGSVertexList.h"
typedef struct { float tempo,deslocamento; } uvria_AnimacaoPainel;
typedef struct { uint16_t item[384]; } uvria_IndicesPainel;
typedef void (*uvria_ConstantePainel)(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN11CGfxAdboard17s_tAdboardAnimateE) extern uvria_AnimacaoPainel uvria_animacao_painel;
UVRIA_JOGO(_ZN11CGfxAdboard20s_pAdBoardVertexListE) extern uvria_CXGSVertexList *uvria_vertices_painel;
UVRIA_JOGO(_ZN11CGfxAdboard10s_uIndicesE) extern uvria_IndicesPainel uvria_indices_painel;
UVRIA_JOGO(_ZN11CGfxAdboard13s_iIndexCountE) extern int uvria_total_indices_painel;
UVRIA_JOGO(_Z17AdboardConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_AdboardConstantCB(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void *,uvria_ConstantePainel,void *,void *);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(GFXSHADOW_iLightCount) extern int uvria_GFXSHADOW_iLightCount;
UVRIA_JOGO(GFXSHADOW_vLightDir) extern uvria_CXGSVector32 uvria_GFXSHADOW_vLightDir[4];
/* _ZN11CGfxAdboard7ProcessEf @0015bad4
*/
void uvria_CGfxAdboard_Process(float deslocamento)
{
    if(uvria_CGameLoop_IsPaused()&&!uvria_CReplay_Playing())return;
    if(deslocamento==-1.0f){
        float t=uvria_animacao_painel.tempo+0.01666666753590107f;
        uvria_animacao_painel.tempo=t;
        int volta=(int)(t/5.0f);
        float fase=(float)fmod((double)t,5.0);
        float f=(float)volta*0.25f;
        if(fase>4.0f)f+=(fase-4.0f)*0.25f;
        deslocamento=-(float)fmod((double)f,-1.0);
    }
    uvria_animacao_painel.deslocamento=deslocamento;
}
/* _ZN11CGfxAdboard12RenderShadowEv @0015bcb4
*/
void uvria_CGfxAdboard_RenderShadow(void)
{
    if(!uvria_vertices_painel)return;
    uvria_CXGSMatLib_SetCallbacks(NULL,uvria_AdboardConstantCB,NULL,&uvria_animacao_painel);
    for(int i=0;i<uvria_GFXSHADOW_iLightCount;i++){
        uvria_CXGSVector32 dir=uvria_GFXSHADOW_vLightDir[i];
        uvria_CXGSMatrix32 m={{{1,0,0,0},{-(dir.x/dir.y),0.01f,-(dir.z/dir.y),0},{0,0,1,0},{0,0,0,1}}};
        uvria_vertices_painel->vt->InsertIntoDisplayList(uvria_vertices_painel,uvria_indices_painel.item,uvria_total_indices_painel,&m);
    }
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}
