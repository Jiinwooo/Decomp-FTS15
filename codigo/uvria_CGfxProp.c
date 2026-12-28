/* Acessório em sua própria matriz ou vinculado ao personagem. */
#include "uvria_CGfxSubBoard.h"
UVRIA_JOGO(_ZTV8CGfxProp) extern const void *const uvria_vt_CGfxProp[];
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
typedef struct { float r,g,b,a; } uvria_CorUniforme;
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_CorUniforme *,unsigned);
UVRIA_JOGO(_ZN9CXGSModel16SetPhysiqueVertsEii) extern void uvria_CXGSModel_SetPhysiqueVerts(uvria_CXGSModel *,int,int);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(uvria_CXGSModel *,uvria_CXGSMatrix32 *,float);
static void liberar(uvria_GfxPropPlacar *este){
    este->vt=(const uvria_GfxPropPlacarVT *)(uvria_vt_CGfxProp+2);
    if(este->modelo) este->modelo->vt->apaga(este->modelo);
}

/* _ZN8CGfxProp6RenderEb @00189e00
*/
void uvria_CGfxProp_Render(uvria_GfxPropPlacar *este,bool modo)
{
    (void)modo;
    if(!este->modelo) return;
    uvria_CorUniforme branco={1,1,1,1}; uvria_XGSSetShaderConstant(28,&branco,1);
    if(este->jogador){
        uvria_CXGSMatrix32 *anterior=*este->modelo->matriz_externa;
        *este->modelo->matriz_externa=&este->jogador->transformacao;
        uvria_CXGSModel_SetPhysiqueVerts(este->modelo,0,-1); uvria_CXGSModel_Render(este->modelo,NULL,-1.0f);
        *este->modelo->matriz_externa=anterior;
    } else uvria_CXGSModel_Render(este->modelo,&este->matriz,-1.0f);
}

/* _ZN8CGfxPropC1Ev @00189cf4 */
uvria_GfxPropPlacar *uvria_CGfxProp_cria(uvria_GfxPropPlacar *este){
    este->vt=(const uvria_GfxPropPlacarVT *)(uvria_vt_CGfxProp+2); este->modelo=NULL;
    este->matriz=uvria_matriz_identidade; return este;
}
/* _ZN8CGfxPropD2Ev @00189d64 */
uvria_GfxPropPlacar *uvria_CGfxProp_destroi(uvria_GfxPropPlacar *este){ liberar(este); este->modelo=NULL; return este; }
/* _ZN8CGfxPropD0Ev @00189db4 */
void uvria_CGfxProp_destroi_e_apaga(uvria_GfxPropPlacar *este){ liberar(este); uvria_apaga(este); }

