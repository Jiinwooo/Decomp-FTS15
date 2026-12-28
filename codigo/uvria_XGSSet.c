/* Caches das constantes de usuário e dos registradores em sombra da GPU. */
#include "uvria_fts15_tipos.h"
typedef struct { uint32_t x,y,z,w; } uvria_RegistroGPU;
typedef struct { uint32_t formato; } uvria_DescricaoGPU;
UVRIA_JOGO(g_uShaderCacheOffset) extern uint32_t uvria_g_uShaderCacheOffset[39];
UVRIA_JOGO(g_fConstUserCache) extern float uvria_g_fConstUserCache[384];
UVRIA_JOGO(g_iCurrentPixelShader) extern int uvria_g_iCurrentPixelShader;
UVRIA_JOGO(g_tConstShadowVSCache) extern uvria_RegistroGPU uvria_g_tConstShadowVSCache[64];
UVRIA_JOGO(g_tConstShadowPSCache) extern uvria_RegistroGPU uvria_g_tConstShadowPSCache[80];
UVRIA_JOGO(g_tConstShadowVSDesc) extern uvria_DescricaoGPU uvria_g_tConstShadowVSDesc[64];
UVRIA_JOGO(g_tConstShadowPSDesc) extern uvria_DescricaoGPU uvria_g_tConstShadowPSDesc[80];
UVRIA_JOGO(g_uDirtyPSShadowConsts) extern uint32_t uvria_g_uDirtyPSShadowConsts[3];
UVRIA_JOGO(dado_0084e100) extern uint32_t uvria_sombraVSAlterada[2];
static bool diferente(const uvria_RegistroGPU *a,const uvria_RegistroGPU *b)
{ return a->x!=b->x || a->y!=b->y || a->z!=b->z || a->w!=b->w; }

/* _Z20XGSSetShaderConstant15EShaderConstantPKfj @003872ac
*/
void uvria_XGSSetShaderConstant(unsigned tipo,const float *entrada,unsigned quantidade)
{
    uint32_t n=quantidade?quantidade*16u:4u;
    __builtin_memcpy(&uvria_g_fConstUserCache[uvria_g_uShaderCacheOffset[tipo]],entrada,n);
}

/* _Z17XGSSetPixelShaderi @0038c180 */
void uvria_XGSSetPixelShader(int programa)
{
    if(uvria_g_iCurrentPixelShader!=programa)uvria_g_iCurrentPixelShader=programa;
}

/* _Z22XGSSetRenderStateBlocki @0039e544 */
int uvria_XGSSetRenderStateBlock(int bloco)
{
    return bloco;
}

/* _Z22XGSSetShadowVSRegisteriPK15CShaderRegister16CShaderConstDesc @0038794c
*/
void uvria_XGSSetShadowVSRegister(int indice,const uvria_RegistroGPU *valor,uvria_DescricaoGPU descricao)
{
    if(diferente(&uvria_g_tConstShadowVSCache[indice],valor)){
        uvria_g_tConstShadowVSCache[indice]=*valor;
        uvria_sombraVSAlterada[(unsigned)indice/32u]|=1u<<((unsigned)indice%32u);
    }
    uvria_g_tConstShadowVSDesc[indice]=descricao;
}

/* _Z22XGSSetShadowPSRegisteriPK15CShaderRegister16CShaderConstDesc @00387a3c
*/
void uvria_XGSSetShadowPSRegister(int indice,const uvria_RegistroGPU *valor,uvria_DescricaoGPU descricao)
{
    if(diferente(&uvria_g_tConstShadowPSCache[indice],valor)){
        uvria_g_tConstShadowPSCache[indice]=*valor;
        uvria_g_uDirtyPSShadowConsts[(unsigned)indice/32u]|=1u<<((unsigned)indice%32u);
    }
    uvria_g_tConstShadowPSDesc[indice]=descricao;
}
