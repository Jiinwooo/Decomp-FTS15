/* Escrita e apresentação de vértices no motor gráfico. */
#include "uvria_CXGSVertexList.h"
#include "uvria_fts15_libc.h"
UVRIA_JOGO(_ZTV14CXGSVertexList) extern const void *const uvria_vt_CXGSVertexList[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN19CXGSMaterialManager15ReleaseMaterialEt) extern void uvria_CXGSMaterialManager_ReleaseMaterial(void *,uint16_t);
UVRIA_JOGO(_ZN19CXGSMaterialManager21RestoreMaterialStatesEt) extern void uvria_CXGSMaterialManager_RestoreMaterialStates(void *,uint16_t);
UVRIA_JOGO(_ZN14CXGSVertexList26Platform_SetupRenderStatesEi) extern void uvria_CXGSVertexList_Platform_SetupRenderStates(uvria_CXGSVertexList *,int);
UVRIA_JOGO(_ZN14CXGSVertexList28Platform_RestoreRenderStatesEv) extern void uvria_CXGSVertexList_Platform_RestoreRenderStates(uvria_CXGSVertexList *);
UVRIA_JOGO(_Z20XGSGraphics_SetupFVFjPvi) extern void uvria_XGSGraphics_SetupFVF(unsigned,void *,int);
UVRIA_JOGO(_ZN13CXGSIndexList13GetIndicesRefEv) extern uint16_t *uvria_CXGSIndexList_GetIndicesRef(void *);
UVRIA_JOGO(_Z30XGSGraphics_DrawVolatileArray2iiiPv) extern void uvria_XGSGraphics_DrawVolatileArray2(int,int,int,void *);
UVRIA_JOGO(XGSInternalIdentity) extern uvria_CXGSMatrix32 uvria_XGSInternalIdentity;
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern void *uvria_CXGSMaterialManager_GetMaterial(void *,uint16_t);
UVRIA_JOGO(_ZN10CXGSMatLib12UpdateConstsEPK12CXGSMaterial) extern void uvria_CXGSMatLib_UpdateConsts(const void *);
UVRIA_JOGO(_Z23XGSApplyShaderConstantsb) extern void uvria_XGSApplyShaderConstants(bool);
UVRIA_JOGO(_ZN13CXGSIndexList17SetUpRenderStatesEv) extern void uvria_CXGSIndexList_SetUpRenderStates(void *);
UVRIA_JOGO(_ZN13CXGSIndexList7GetSizeEv) extern int uvria_CXGSIndexList_GetSize(void *);
UVRIA_JOGO(_ZN13CXGSIndexList19RestoreRenderStatesEv) extern void uvria_CXGSIndexList_RestoreRenderStates(void *);
void uvria_CXGSVertexList_AddColour32(uvria_CXGSVertexList *,unsigned);
static void liberar(uvria_CXGSVertexList *este,bool apaga)
{
    este->vt=(const uvria_CXGSVertexList_vt *)(uvria_vt_CXGSVertexList+2);
    if(este->dono_dados){
        if(este->dados) uvria_apaga_vetor(este->dados);
        este->dados=NULL;
    }
    if(este->dono_material) uvria_CXGSMaterialManager_ReleaseMaterial(uvria_XGS_pMtlL,este->material);
    if(este->auxiliar){
        uvria_apaga_vetor(este->auxiliar);
        if(!apaga) este->auxiliar=NULL;
    }
}

/* _ZN14CXGSVertexListD1Ev @00385b18 */
uvria_CXGSVertexList *uvria_CXGSVertexList_destroi(uvria_CXGSVertexList *este)
{
    liberar(este,false); return este;
}

/* _ZN14CXGSVertexListD0Ev @00385bb4 */
void uvria_CXGSVertexList_destroi_e_apaga(uvria_CXGSVertexList *este)
{
    liberar(este,true); uvria_apaga(este);
}

/* _ZN14CXGSVertexList12SetBlendModeE25EXGSVertexList_BlendModes @00385c4c */
void uvria_CXGSVertexList_SetBlendMode(uvria_CXGSVertexList *este,int modo)
{
    este->mistura=modo;
}

/* _ZN14CXGSVertexList5EmptyEv @00385c54 */
void uvria_CXGSVertexList_Empty(uvria_CXGSVertexList *este)
{
    este->total=0; este->bytes_usados=0; este->escritos=0; este->cursor=este->dados;
}

/* _ZN14CXGSVertexList7PrepareEv @00386098
*/
void uvria_CXGSVertexList_Prepare(uvria_CXGSVertexList *este)
{
    uvria_CXGSVertexList_Platform_SetupRenderStates(este,1);
    uvria_XGSGraphics_SetupFVF(este->formato,este->modo_buffer==3 ? este->dados : NULL,este->passo);
}

/* _ZN14CXGSVertexList6FinishEv @003861f4
*/
void uvria_CXGSVertexList_Finish(uvria_CXGSVertexList *este)
{
    uvria_CXGSVertexList_Platform_RestoreRenderStates(este);
    if(este->material!=-1) uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_XGS_pMtlL,este->material);
}

static void desenhar(uvria_CXGSVertexList *este,int quantidade,uint16_t *indices)
{
    uint8_t *anterior=este->dados;
    if(este->modo_buffer==4) este->dados=NULL;
    uvria_XGSGraphics_DrawVolatileArray2(este->primitiva,65536,quantidade,indices);
    if(este->modo_buffer==4) este->dados=anterior;
}

/* _ZN14CXGSVertexList31InsertIntoDisplayListNoSettingsEP13CXGSIndexListii @003862b4
*/
bool uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_faixa(uvria_CXGSVertexList *este,void *lista,int primeiro,int quantidade)
{
    uint16_t *indices=uvria_CXGSIndexList_GetIndicesRef(lista);
    desenhar(este,quantidade,indices+primeiro); return true;
}

/* _ZN14CXGSVertexList31InsertIntoDisplayListNoSettingsEP13CXGSIndexListP12CXGSMatrix32 @00386374
*/
bool uvria_CXGSVertexList_InsertIntoDisplayListNoSettings_matriz(uvria_CXGSVertexList *este,void *lista,const uvria_CXGSMatrix32 *matriz)
{
    uvria_XGSMatrix_SetWorldMatrix(matriz ? matriz : &uvria_XGSInternalIdentity);
    uvria_CXGSMatLib_UpdateConsts(uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL,este->material));
    uvria_XGSApplyShaderConstants(false);
    uint16_t *indices=uvria_CXGSIndexList_GetIndicesRef(lista);
    uvria_CXGSIndexList_SetUpRenderStates(lista);
    desenhar(este,uvria_CXGSIndexList_GetSize(lista),indices);
    uvria_CXGSIndexList_RestoreRenderStates(lista); return true;
}

/* _ZN14CXGSVertexList11SetupMatrixEPK12CXGSMatrix32b @00386428 */
bool uvria_CXGSVertexList_SetupMatrix(uvria_CXGSVertexList *este,const uvria_CXGSMatrix32 *matriz,bool usar)
{
    (void)este;
    if(usar) uvria_XGSMatrix_SetWorldMatrix(matriz ? matriz : &uvria_XGSInternalIdentity);
    return true;
}

/* _ZNK14CXGSVertexList5AtEndEv @003865bc
*/
bool uvria_CXGSVertexList_AtEnd(const uvria_CXGSVertexList *este)
{
    return (int)(este->cursor-este->dados)/este->passo==este->capacidade;
}

/* _ZN14CXGSVertexList9AddVertexEPv @003865ec
*/
void uvria_CXGSVertexList_AddVertex(uvria_CXGSVertexList *este,uint8_t *dados)
{
    if(este->vt->AddElementStart(este)==1){
        memcpy(este->cursor,dados,este->passo); este->cursor+=este->passo;
    }
}

/* _ZN14CXGSVertexList13ReserveVertexEi @00386698
*/
uint8_t *uvria_CXGSVertexList_ReserveVertex(uvria_CXGSVertexList *este,int quantidade)
{
    uint8_t *inicio=este->cursor;
    if((int)(inicio-este->dados)/este->passo+quantidade>este->capacidade) return NULL;
    este->cursor+=este->passo*quantidade; return inicio;
}

/* _ZN14CXGSVertexList12RemoveVertexEi @003866dc
*/
void uvria_CXGSVertexList_RemoveVertex(uvria_CXGSVertexList *este,int quantidade)
{
    este->cursor-=este->passo*quantidade;
}

static void atributo_escrito(uvria_CXGSVertexList *este,unsigned marca)
{
    este->escritos|=marca;
    if(este->escritos==este->atributos){ este->escritos=0; este->cursor+=este->passo; }
}

/* _ZN14CXGSVertexList5AddUVEff @003866f4
*/
void uvria_CXGSVertexList_AddUV(uvria_CXGSVertexList *este,float u,float v)
{
    if(este->vt->AddElementStart(este)!=1) return;
    float *uv=(float *)(este->cursor+este->desloc_uv);
    uv[0]=u; uv[1]=v; atributo_escrito(este,1);
}

/* _ZN14CXGSVertexList9AddNormalERK12CXGSVector32 @00386968
*/
void uvria_CXGSVertexList_AddNormal(uvria_CXGSVertexList *este,const uvria_CXGSVector32 *normal)
{
    uvria_CXGSVector32 valor=*normal;
    if(este->vt->AddElementStart(este)!=1) return;
    *(uvria_CXGSVector32 *)(este->cursor+este->desloc_normal)=valor;
    atributo_escrito(este,4);
}

/* _ZN14CXGSVertexList11AddPositionERK12CXGSVector32 @00386a74
*/
void uvria_CXGSVertexList_AddPosition(uvria_CXGSVertexList *este,const uvria_CXGSVector32 *posicao)
{
    uvria_CXGSVector32 valor=*posicao;
    if(este->vt->AddElementStart(este)!=1) return;
    *(uvria_CXGSVector32 *)(este->cursor+este->desloc_posicao)=valor;
    atributo_escrito(este,8);
}

/* _ZN14CXGSVertexList15AddElementStartEv @00386b00 */
int uvria_CXGSVertexList_AddElementStart(uvria_CXGSVertexList *este)
{
    return este->escritos ? 1 : !este->vt->AtEnd(este);
}

/* _ZN14CXGSVertexList11AddColour32Ej @00386808
*/
void uvria_CXGSVertexList_AddColour32(uvria_CXGSVertexList *este,unsigned cor)
{
    if(este->vt->AddElementStart(este)!=1) return;
    *(uint32_t *)(este->cursor+este->desloc_cor)=cor;
    atributo_escrito(este,2);
}

/* _ZN14CXGSVertexList18AddColourARGB_8888Ej @0038b664 */
void uvria_CXGSVertexList_AddColourARGB_8888(uvria_CXGSVertexList *este,unsigned argb)
{
    uvria_CXGSVertexList_AddColour32(este,(argb&0xff00ff00u)|((argb&255u)<<16)|((argb>>16)&255u));
}

