/* Configuração e liberação dos recursos da malha da plataforma GL. */
#include "uvria_pontos.h"
typedef struct { uint32_t modo;int32_t quantidade;uint32_t offset_indices; } uvria_DesenhoPlatform_2;
typedef struct { uint16_t marcas,material;int32_t total;uvria_DesenhoPlatform_2 *desenhos; } uvria_GrupoPlatform_2;
UVRIA_TAMANHO32(uvria_GrupoPlatform_2,12);
typedef struct {float v[4];} uvria_ConstPlatform_2;
typedef struct {
    uint16_t instancia;uint8_t desconhecido_02[14];uint32_t flags;uint8_t desconhecido_14[32];
    void *descritor;int32_t total_grupos;uvria_GrupoPlatform_2 *grupos;
    uint16_t passo,marcas;uint32_t buffers[2];
    uvria_CXGSMatrix32 matriz;uvria_ConstPlatform_2 constantes;float *vertices;
} uvria_MalhaPlatform_2;
UVRIA_TAMANHO32(uvria_MalhaPlatform_2,0xa0);
UVRIA_LAYOUT32(uvria_MalhaPlatform_2,buffers,0x44);
UVRIA_LAYOUT32(uvria_MalhaPlatform_2,constantes,0x8c);
UVRIA_LAYOUT32(uvria_MalhaPlatform_2,vertices,0x9c);
UVRIA_JOGO(glBindBuffer) extern void uvria_glBindBuffer(uint32_t,uint32_t);
UVRIA_JOGO(glDeleteBuffers) extern void uvria_glDeleteBuffers(int,const uint32_t *);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_ConstPlatform_2 *,unsigned);
UVRIA_JOGO(_Z20XGSGraphics_SetupFVFjPvi) extern void uvria_XGSGraphics_SetupFVF(unsigned,void *,int);
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN19CXGSMaterialManager15ReleaseMaterialEt) extern void uvria_CXGSMaterialManager_ReleaseMaterial(void *,uint16_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _Z27PlatformMesh_PerMeshRestorePK16CXGSPlatformMesh @00389120 : os quatro floats constantes da rodata original são 1,1,0,0; callback nativo complementar verifica os quatro e rejeita separadamente os quatro mutantes da constante.
*/
void uvria_PlatformMesh_PerMeshRestore(const uvria_MalhaPlatform_2 *este)
{
    if(este->marcas&2){
        static const uvria_ConstPlatform_2 padrao={{1.0f,1.0f,0.0f,0.0f}};
        uvria_XGSSetShaderConstant(0x20,&padrao,1);
    }
    if(este->buffers[0])uvria_glBindBuffer(0x8892,0);
    uvria_glBindBuffer(0x8893,0);
}
/* _Z25PlatformMesh_PerMeshSetupPK16CXGSPlatformMeshj @003890b8
*/
void uvria_PlatformMesh_PerMeshSetup(const uvria_MalhaPlatform_2 *este,unsigned formato)
{
    void *vertices=NULL;
    if(este->buffers[0])uvria_glBindBuffer(0x8892,este->buffers[0]);
    else vertices=este->vertices;
    uvria_glBindBuffer(0x8893,este->buffers[1]);
    uvria_XGSGraphics_SetupFVF(formato,vertices,este->passo);
    if(este->marcas&2)uvria_XGSSetShaderConstant(0x20,&este->constantes,1);
}
/* _Z17PlatformMesh_FreeP16CXGSPlatformMesh @00388f54
*/
void uvria_PlatformMesh_Free(uvria_MalhaPlatform_2 *este)
{
    uvria_glDeleteBuffers(2,este->buffers);
    for(int i=0;i<este->total_grupos;i++)uvria_CXGSMaterialManager_ReleaseMaterial(uvria_XGS_pMtlL,este->grupos[i].material);
    if(este->instancia==0){
        if(este->descritor)uvria_apaga_vetor(este->descritor);
        if(este->total_grupos!=0&&este->grupos[0].desenhos)uvria_apaga_vetor(este->grupos[0].desenhos);
        if(este->grupos)uvria_apaga_vetor(este->grupos);
    }
    if(este->vertices)uvria_apaga_vetor(este->vertices);
    uvria_apaga_vetor(este);
}
