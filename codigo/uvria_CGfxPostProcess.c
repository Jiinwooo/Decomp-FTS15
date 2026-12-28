/* Parâmetros e callbacks de pós-processamento. */
#include "uvria_CGfxPostProcess.h"
typedef void (*uvria_EfeitoConstante)(const uvria_EfeitoID *,const uvria_EfeitoID *,uvria_RegistroEfeito *,uvria_CGfxPostProcess *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void *,uvria_EfeitoConstante,void *,void *);

/* _ZN15CGfxPostProcess14SetBloomValuesEff @00189208 */
void uvria_CGfxPostProcess_SetBloomValues(uvria_CGfxPostProcess *este,float ganho,float limiar)
{
    este->bloom_ganho=ganho; este->bloom_limiar=limiar;
}

/* _ZN15CGfxPostProcess12SetDOFValuesEbfff @00189214 */
void uvria_CGfxPostProcess_SetDOFValues(uvria_CGfxPostProcess *este,bool ativo,float inicio,float fim,float intensidade)
{
    este->habilita_foco=ativo; este->foco_inicio=inicio; este->foco_fim=fim; este->foco_intensidade=intensidade;
}

/* _ZN15CGfxPostProcess12SetFogValuesEbfffj @0018922c */
void uvria_CGfxPostProcess_SetFogValues(uvria_CGfxPostProcess *este,bool ativo,float inicio,float fim,float densidade,unsigned cor)
{
    este->habilita_nevoa=ativo; este->nevoa_inicio=inicio; este->nevoa_fim=fim; este->nevoa_densidade=densidade; este->nevoa_cor=cor;
}

/* _ZN15CGfxPostProcess16SamplerCB_StaticEPK12CXGSMatLibIDiRP11CXGSTexturePv @00189acc
*/
void uvria_CGfxPostProcess_SamplerCB_Static(const uvria_EfeitoID *material,int indice,void **textura,uvria_CGfxPostProcess *este)
{
    (void)material; *textura=este->texturas[indice];
}

/* _ZN15CGfxPostProcess17ConstantCB_StaticEPK12CXGSMatLibIDS2_R15CShaderRegisterPv @00189adc
*/
void uvria_CGfxPostProcess_ConstantCB_Static(const uvria_EfeitoID *material,const uvria_EfeitoID *constante,uvria_RegistroEfeito *saida,uvria_CGfxPostProcess *este)
{
    (void)material; *saida=este->constantes[constante->simbolo->registro-48];
}

/* _ZN15CGfxPostProcess23LinearDepthMatCB_StaticEtP12CXGSMaterialPv @00189c58 */
uint16_t uvria_CGfxPostProcess_LinearDepthMatCB_Static(uint16_t id,void *material,uvria_CGfxPostProcess *este)
{
    (void)id; (void)material;
    uvria_CXGSMatLib_SetCallbacks(NULL,uvria_CGfxPostProcess_ConstantCB_Static,NULL,este);
    return este->material_profundidade;
}

