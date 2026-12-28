/* Callbacks, recursos e posições disponíveis na biblioteca de materiais. */
#include "uvria_CXGSMaterialManager.h"
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN12CXGSMaterial15CreateResourcesERK16CXGSMatSetupDatab) extern uint32_t uvria_CXGSMaterial_CreateResources(uvria_MaterialGfx *,const uvria_PreparacaoMaterial *,bool);
UVRIA_JOGO(_ZN12CXGSMaterial16ReleaseResourcesEv) extern void uvria_CXGSMaterial_ReleaseResources(uvria_MaterialGfx *);
UVRIA_JOGO(_ZN10CXGSMatLib15RestoreMaterialEPK12CXGSMaterial) extern bool uvria_CXGSMatLib_RestoreMaterial(const uvria_MaterialGfx *);
UVRIA_JOGO(_ZN10CXGSMatLib14AttachMaterialEP12CXGSMaterialb) extern void uvria_CXGSMatLib_AttachMaterial(uvria_MaterialGfx *,bool);
UVRIA_JOGO(_ZN10CXGSMatLib14DetachMaterialEP12CXGSMaterial) extern void uvria_CXGSMatLib_DetachMaterial(uvria_MaterialGfx *);

/* _ZN19CXGSMaterialManager19SetMaterialCallbackEPFjtP12CXGSMaterialPvES2_PFvtS1_S2_ES2_ @003996e8 */
void uvria_CXGSMaterialManager_SetMaterialCallback(uvria_CXGSMaterialManager *este,uvria_MatPreparar preparar,void *a,uvria_MatNotificar restaurar,void *b)
{
    este->preparar=preparar; este->ctx_preparar=a; este->restaurar=restaurar; este->ctx_restaurar=b;
}

/* _ZN19CXGSMaterialManager25SetMaterialSwitchCallbackEPFttP12CXGSMaterialPvES2_ @00399700 */
void uvria_CXGSMaterialManager_SetMaterialSwitchCallback(uvria_CXGSMaterialManager *este,uvria_MatTrocar trocar,void *ctx)
{
    este->trocar=trocar; este->ctx_trocar=ctx;
}

/* _ZN19CXGSMaterialManager11GetMaterialEt @003998e8
*/
uvria_MaterialGfx * uvria_CXGSMaterialManager_GetMaterial(uvria_CXGSMaterialManager *este,uint16_t id)
{
    return id==UINT16_MAX ? NULL : &este->materiais[id];
}

/* _ZN19CXGSMaterialManager15CreateResourcesEtRK16CXGSMatSetupDatab @00399960
*/
void uvria_CXGSMaterialManager_CreateResources(uvria_CXGSMaterialManager *este,uint16_t id,const uvria_PreparacaoMaterial *cfg,bool carregar)
{
    if(id==UINT16_MAX) return;
    if(!este->materiais && id==0) return;
    uvria_MaterialGfx *m=este->materiais+id;
    if(cfg->antes) cfg->antes(id,m,cfg->ctx_antes);
    uint32_t r=uvria_CXGSMaterial_CreateResources(m,cfg,carregar);
    if(cfg->depois) cfg->depois(id,m,cfg->ctx_depois);
    if(r && cfg->material) *cfg->material=r;
}

/* _ZN19CXGSMaterialManager15ReleaseMaterialEt @00399a1c
*/
void uvria_CXGSMaterialManager_ReleaseMaterial(uvria_CXGSMaterialManager *este,uint16_t id)
{
    if(id==UINT16_MAX || !este->materiais[id].ativo) return;
    uvria_CXGSMaterial_ReleaseResources(&este->materiais[id]); este->materiais[id].ativo=0;
    uvria_XGSMutex_Lock(este->mutex);
    uvria_MaterialGfx *m=&este->materiais[id]; m->proximo=este->pool->livre; este->pool->livre=m;
    este->pool->ocupados--; este->usados--; uvria_XGSMutex_Unlock(este->mutex);
}

/* _ZN19CXGSMaterialManager21RestoreMaterialStatesEt @00399bf8
*/
void uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_CXGSMaterialManager *este,uint16_t id)
{
    if(id==UINT16_MAX) return;
    uvria_MaterialGfx *m=&este->materiais[id];
    if(este->trocar){ uint16_t novo=este->trocar(id,m,este->ctx_trocar); if(novo!=id){ id=novo; m=&este->materiais[id]; } }
    este->atual=UINT16_MAX;
    if(!uvria_CXGSMatLib_RestoreMaterial(m) && este->restaurar) este->restaurar(id,m,este->ctx_restaurar);
}

/* _ZN19CXGSMaterialManager9LockMutexEv @00399c8c */
void uvria_CXGSMaterialManager_LockMutex(uvria_CXGSMaterialManager *este)
{
    uvria_XGSMutex_Lock(este->mutex);
}

/* _ZN19CXGSMaterialManager11UnlockMutexEv @00399c94 */
void uvria_CXGSMaterialManager_UnlockMutex(uvria_CXGSMaterialManager *este)
{
    uvria_XGSMutex_Unlock(este->mutex);
}

/* _ZN19CXGSMaterialManager12OnMatLibLoadEv @00399c9c
*/
void uvria_CXGSMaterialManager_OnMatLibLoad(uvria_CXGSMaterialManager *este)
{
    for(unsigned i=0;i<este->capacidade;i++) if(este->materiais[i].ativo) uvria_CXGSMatLib_AttachMaterial(&este->materiais[i],false);
}

/* _ZN19CXGSMaterialManager14OnMatLibUnloadEv @00399cf0
*/
void uvria_CXGSMaterialManager_OnMatLibUnload(uvria_CXGSMaterialManager *este)
{
    for(unsigned i=0;i<este->capacidade;i++) if(este->materiais[i].ativo) uvria_CXGSMatLib_DetachMaterial(&este->materiais[i]);
}

UVRIA_JOGO(_ZN19CXGSMaterialManager16ReleaseMaterialsEv) extern void uvria_CXGSMaterialManager_ReleaseMaterials(uvria_CXGSMaterialManager *);
typedef struct {uint32_t tamanho_do_item,quantos; uvria_MaterialGfx itens[4];} uvria_ListaDeMateriais;
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *,int);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN12CXGSMaterialD2Ev) extern uvria_MaterialGfx *uvria_CXGSMaterial_destroi(uvria_MaterialGfx *);
UVRIA_JOGO(_ZN8XGSMutexD1Ev) extern void uvria_XGSMutex_destroi(void *);

/* _ZN19CXGSMaterialManagerD1Ev @0039958c
*/
uvria_CXGSMaterialManager *uvria_CXGSMaterialManager_destroi(uvria_CXGSMaterialManager *este)
{
    uvria_CXGSMaterialManager_ReleaseMaterials(este);
    if(este->pool){if(este->pool->proprio) uvria_CXGSMem_Free_Internal(este->pool->memoria,0); uvria_apaga(este->pool);}
    if(este->materiais){uvria_ListaDeMateriais *lista=UVRIA_DONO_DE(este->materiais,uvria_ListaDeMateriais,itens);
        for(unsigned i=lista->quantos;i>0;i--) uvria_CXGSMaterial_destroi(&lista->itens[i-1]);
        uvria_apaga_vetor(lista);}
    uvria_XGSMutex_destroi(este->mutex); return este;
}
