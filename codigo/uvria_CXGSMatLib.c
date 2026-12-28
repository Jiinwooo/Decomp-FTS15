/* Funções do ciclo de vida da biblioteca de materiais. */
#include "uvria_CXGSMaterialManager.h"
UVRIA_JOGO(_ZN10CXGSMatLib20s_bApplyingMatLibMatE) extern bool uvria_CXGSMatLib_aplicando;
UVRIA_JOGO(_ZN10CXGSMatLib6UnloadEv) extern void uvria_CXGSMatLib_Unload(void);

/* _ZN10CXGSMatLib10InitialiseEv @00399d40 */
void uvria_CXGSMatLib_Initialise(void)
{
    return;
}

/* _ZN10CXGSMatLib8ShutdownEv @00399d44 */
void uvria_CXGSMatLib_Shutdown(void)
{
    uvria_CXGSMatLib_Unload();
}

/* _ZN10CXGSMatLib15RestoreMaterialEPK12CXGSMaterial @0039c230 */
bool uvria_CXGSMatLib_RestoreMaterial(const uvria_MaterialGfx *material)
{
    (void)material; bool aplicando=uvria_CXGSMatLib_aplicando;
    uvria_CXGSMatLib_aplicando=false; return aplicando;
}

/* _ZN10CXGSMatLib19AllowMaterialDetachEv @0039cd04 */
bool uvria_CXGSMatLib_AllowMaterialDetach(void)
{
    return false;
}

typedef struct {int cena,indice;} uvria_EstadoCena;
typedef void (*uvria_AvisoTexturaLib)(const void *,int,void **,void *);
typedef void (*uvria_AvisoShaderLib)(const void *,const void *,void *,void *);
typedef void (*uvria_AvisoEstadoLib)(const void *,int,unsigned *,void *);
typedef struct {uvria_AvisoTexturaLib textura;uvria_AvisoShaderLib shader;uvria_AvisoEstadoLib estado;void *ctx;} uvria_AvisosMatLib;
typedef struct {uint8_t desconhecido_00[0x1b0 + UVRIA_PONTEIROS(2)];void *instancia;} uvria_MaterialLigado;   /* 1: solto da biblioteca */
UVRIA_JOGO(dado_006cffa4) extern uvria_EstadoCena uvria_estado_cena;
UVRIA_JOGO(dado_00890540) extern int *uvria_indices_cenas;
UVRIA_JOGO(dado_00890548) extern uvria_AvisosMatLib uvria_avisos_mat;
UVRIA_JOGO(func_0039cd0c) extern void uvria_CXGSMatLib_func_003acd0c(void *instancia);

/* _ZN10CXGSMatLib15SetCurrentSceneEi @0039b3a0
*/
void uvria_CXGSMatLib_SetCurrentScene(int cena)
{
    int indice=cena==-1 ? -1 : uvria_indices_cenas[cena]; uvria_estado_cena.cena=indice==-1 ? -1:cena; if(uvria_estado_cena.indice!=indice) uvria_estado_cena.indice=indice;
}

/* _ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_ @0039b91c */
void uvria_CXGSMatLib_SetCallbacks(uvria_AvisoTexturaLib textura,uvria_AvisoShaderLib shader,uvria_AvisoEstadoLib estado,void *contexto)
{
    uvria_avisos_mat.textura=textura; uvria_avisos_mat.shader=shader; uvria_avisos_mat.estado=estado; uvria_avisos_mat.ctx=contexto;
}

/* _ZN10CXGSMatLib14DetachMaterialEP12CXGSMaterial @0039ce38
*/
void uvria_CXGSMatLib_DetachMaterial(uvria_MaterialLigado *material)
{
    void *instancia=material->instancia;
    if((uintptr_t)instancia<2) return;
    material->instancia=(void *)1;
    uvria_CXGSMatLib_func_003acd0c(instancia);
}


