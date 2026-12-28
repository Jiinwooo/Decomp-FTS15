/* Carregamento e seleção de estado de renderização do modelo. */
#include "uvria_CXGSModel.h"
UVRIA_JOGO(_ZTV9CXGSModel) extern const void *const uvria_vt_CXGSModel[];
UVRIA_JOGO(_ZN9CXGSModel18InitModel_FilenameEPKcRK16CXGSMatSetupData15EModelLoadFlags) extern void uvria_CXGSModel_InitModel_Filename(uvria_CXGSModel *,const char *,const uvria_PreparacaoMaterial *,int);
UVRIA_JOGO(_ZN9CXGSModelD1Ev) extern uvria_CXGSModel *uvria_CXGSModel_destroi(uvria_CXGSModel *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int,int);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN19CXGSMaterialManager19SetupMaterialStatesEtj) extern bool uvria_CXGSMaterialManager_SetupMaterialStates(void *,uint16_t,unsigned);
UVRIA_JOGO(_ZN19CXGSMaterialManager21RestoreMaterialStatesEt) extern void uvria_CXGSMaterialManager_RestoreMaterialStates(void *,uint16_t);
/* _ZN9CXGSModel17SetOverrideShaderEi @0037fcac */
void uvria_CXGSModel_SetOverrideShader(uvria_CXGSModel *este,int shader)
{
    este->shader=shader;
}

/* _ZN9CXGSModelC2EPKcRK16CXGSMatSetupData15EModelLoadFlags @003800fc
*/
uvria_CXGSModel * uvria_CXGSModel_cria(uvria_CXGSModel *este,const char *nome,const uvria_PreparacaoMaterial *cfg,int flags)
{
    este->vt=(const uvria_ModeloVT *)(uvria_vt_CXGSModel+2);
    if (cfg->material) uvria_CXGSModel_InitModel_Filename(este,nome,cfg,flags);
    else { uvria_PreparacaoMaterial copia=*cfg; copia.material=&este->material_padrao;
           uvria_CXGSModel_InitModel_Filename(este,nome,&copia,flags); }
    return este;
}

/* _ZNK9CXGSModel11GetNumBonesEi @00383edc
*/
uint16_t uvria_CXGSModel_GetNumBones(const uvria_CXGSModel *este,int grupo)
{
    return este->grupos ? este->grupos[grupo].total : 0;
}

/* _ZN9CXGSModelD0Ev @00384a48 */
void uvria_CXGSModel_destroi_e_apaga(uvria_CXGSModel *este)
{
    uvria_apaga(uvria_CXGSModel_destroi(este));
}

/* _ZN9CXGSModel17SetupRenderStatesEitt @00384e04
*/
bool uvria_CXGSModel_SetupRenderStates(uvria_CXGSModel *este,int passe,uint16_t marcas,uint16_t material)
{
    if (este->shader != -1) {
        uvria_XGSSetVertexShader(este->shader,4); uvria_XGSSetPixelShader(este->shader); return true;
    }
    if ((marcas & 1) != passe) return false;
    if (!(este->estado & 4)) return true;
    return uvria_CXGSMaterialManager_SetupMaterialStates(uvria_XGS_pMtlL,material,passe ? ~128u : ~32u);
}

/* _ZN9CXGSModel19RestoreRenderStatesEt @00384e84 */
void uvria_CXGSModel_RestoreRenderStates(uvria_CXGSModel *este,uint16_t material)
{
    if (este->estado & 4) uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_XGS_pMtlL,material);
}


