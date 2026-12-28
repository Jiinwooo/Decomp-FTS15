/* Invalidação dos caches de programas e constantes. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(dado_0084e100) extern uint32_t uvria_sombraVSAlterada[2];
UVRIA_JOGO(g_uDirtyPSShadowConsts) extern uint32_t uvria_g_uDirtyPSShadowConsts[3];
UVRIA_JOGO(g_iCurrentVertexShader) extern int uvria_g_iCurrentVertexShader;
UVRIA_JOGO(g_iCurrentPixelShader) extern int uvria_g_iCurrentPixelShader;

/* _Z32XGSShader_DirtyConstantRegistersv @00387910 */
void uvria_XGSShader_DirtyConstantRegisters(void)
{
    uvria_sombraVSAlterada[0]=UINT32_MAX;uvria_sombraVSAlterada[1]=UINT32_MAX;
    for(unsigned i=0;i<3;i++)uvria_g_uDirtyPSShadowConsts[i]=UINT32_MAX;
}

/* _Z21XGSShaderOnBeginScenev @00387fa4 */
void uvria_XGSShaderOnBeginScene(void){uvria_g_iCurrentVertexShader=-1;uvria_g_iCurrentPixelShader=-1;}
