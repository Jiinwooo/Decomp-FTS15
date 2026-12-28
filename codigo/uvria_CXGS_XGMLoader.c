/* Leitores do modelo XGM e seleção da implementação pela versão do arquivo. */
#include "uvria_CXGS_XGMLoader.h"
UVRIA_JOGO(XGSLoadLookup) extern uvria_XGM_Leitores uvria_XGSLoadLookup[];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
static bool ler(uvria_CXGSFile *arquivo,void *destino,int bytes)
{
    return arquivo->vt->Read(arquivo,destino,bytes)==bytes;
}

typedef struct { uint8_t dados[44]; uint32_t trilhas[2],extensao; } uvria_CameraDisco;
typedef struct { uint8_t dados[72]; uint32_t trilhas[3],extensao; } uvria_HelperDisco;
typedef struct { uint8_t dados[40]; uint32_t trilhas[2],extensao; } uvria_LuzDisco;
/* No arquivo cada trilha ocupa 4 bytes, e a extensão vem logo depois: abre os três no lugar que têm na memória.
 * Como na original, a trilha fica com o que o arquivo trouxe até alguém limpar. */
static void abre_trilhas(uintptr_t trilhas[2],uint32_t *extensao)
{
    uint32_t lidos[3]; memcpy(lidos,trilhas,sizeof lidos);
    trilhas[0]=lidos[0]; trilhas[1]=lidos[1]; *extensao=lidos[2];
}
/* _ZN14CXGS_XGMLoader19LoadCameraHeader_01EP10TXGSCamera @0038d2c4
*/
bool uvria_CXGS_XGMLoader_LoadCameraHeader_01(uvria_CXGS_XGMLoader *este,uvria_XGM_Camera *camera)
{
    if(!ler(este->arquivo,camera,52)) return false;
    memset(camera->trilhas,0,sizeof camera->trilhas); camera->extensao=0; return true;
}

/* _ZN14CXGS_XGMLoader19LoadHelperHeader_01EP10TXGSHelper @0038d4f0
*/
bool uvria_CXGS_XGMLoader_LoadHelperHeader_01(uvria_CXGS_XGMLoader *este,uvria_XGM_Helper *helper)
{
    if(!ler(este->arquivo,helper,84)) return false;
    memset(helper->trilhas,0,sizeof helper->trilhas); helper->extensao=0; return true;
}

/* _ZN14CXGS_XGMLoader18LoadLightHeader_01EP9TXGSLight @0038e634
*/
bool uvria_CXGS_XGMLoader_LoadLightHeader_01(uvria_CXGS_XGMLoader *este,uvria_XGM_Luz *luz)
{
    memset(luz->trilhas,0,sizeof luz->trilhas);
    bool completo=ler(este->arquivo,luz,48); luz->extensao=0; return completo;
}

/* _ZN14CXGS_XGMLoader15LoadPVSBlock_01EP9TPVSBlock @0038ea18
*/
bool uvria_CXGS_XGMLoader_LoadPVSBlock_01(uvria_CXGS_XGMLoader *este,uvria_XGM_PVS *pvs)
{
    return ler(este->arquivo,pvs->dados,12);
}

/* _ZN14CXGS_XGMLoader18LoadMarkupBlock_01EP12TMarkupBlock @0038ea50
*/
bool uvria_CXGS_XGMLoader_LoadMarkupBlock_01(uvria_CXGS_XGMLoader *este,uvria_XGM_Marcador *marcador)
{
    return ler(este->arquivo,marcador->dados,84);
}

/* _ZN14CXGS_XGMLoader19LoadCameraHeader_02EP10TXGSCamera @0038f0e8
*/
bool uvria_CXGS_XGMLoader_LoadCameraHeader_02(uvria_CXGS_XGMLoader *este,uvria_XGM_Camera *camera)
{
    bool completo=ler(este->arquivo,camera,56);
    abre_trilhas(camera->trilhas,&camera->extensao);
    if(!completo) return false;
    memset(camera->trilhas,0,sizeof camera->trilhas); return true;
}

/* _ZN14CXGS_XGMLoader19LoadHelperHeader_02EP10TXGSHelper @0038f130 : 98% no original; a única instrução não visitada é a falha do protetor de pilha. Uma leitura válida de até 88 bytes não corrompe a sentinela.
*/
bool uvria_CXGS_XGMLoader_LoadHelperHeader_02(uvria_CXGS_XGMLoader *este,uvria_XGM_Helper *helper)
{
    uvria_HelperDisco disco;
    if(!ler(este->arquivo,&disco,sizeof disco)) return false;
    memcpy(helper->dados,disco.dados,sizeof disco.dados); helper->extensao=disco.extensao;
    memset(helper->trilhas,0,sizeof helper->trilhas); return true;
}

/* _ZN14CXGS_XGMLoader18LoadLightHeader_02EP9TXGSLight @0038f1e0
*/
bool uvria_CXGS_XGMLoader_LoadLightHeader_02(uvria_CXGS_XGMLoader *este,uvria_XGM_Luz *luz)
{
    memset(luz->trilhas,0,sizeof luz->trilhas);
    bool completo=ler(este->arquivo,luz,52);
    abre_trilhas(luz->trilhas,&luz->extensao);
    return completo;
}

/* _ZN14CXGS_XGMLoader28LoadCollisionBlock_Normal_03EP10TCollBlock @0038f21c
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_03(uvria_CXGS_XGMLoader *este,uvria_XGM_Colisao *colisao)
{
    return ler(este->arquivo,colisao->cabecalho,20) && ler(este->arquivo,colisao->detalhes,60);
}

/* _ZN14CXGS_XGMLoader26LoadCollisionBlock_Hull_03EP10TCollBlock @0038f288
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_03(uvria_CXGS_XGMLoader *este,uvria_XGM_Colisao *colisao)
{
    return ler(este->arquivo,colisao->cabecalho,80);
}

/* _ZN14CXGS_XGMLoader16LoadBlendWeightsEP14TBoneBlendInfoi @0038f518
*/
bool uvria_CXGS_XGMLoader_LoadBlendWeights(uvria_CXGS_XGMLoader *este,void *pesos,int total)
{
    return uvria_XGSLoadLookup[este->versao].LoadBlendWeights.executar(este,pesos,total);
}

/* _ZN14CXGS_XGMLoader9LoadModelEiPP9TXGSModel @0038f560
*/
bool uvria_CXGS_XGMLoader_LoadModel(uvria_CXGS_XGMLoader *este,int modelo,void **saida)
{
    return uvria_XGSLoadLookup[este->versao].LoadModel.executar(este,modelo,saida);
}

/* _ZN14CXGS_XGMLoader12LoadMaterialEPtRK16CXGSMatSetupData @0038f5a4
*/
uint32_t uvria_CXGS_XGMLoader_LoadMaterial(uvria_CXGS_XGMLoader *este,uint16_t *material,const void *preparo)
{
    return uvria_XGSLoadLookup[este->versao].LoadMaterial.executar(este,material,preparo);
}

/* _ZN14CXGS_XGMLoader14LoadAnimHeaderEPP14TXGSAnimHeader @0038f5ec
*/
int uvria_CXGS_XGMLoader_LoadAnimHeader(uvria_CXGS_XGMLoader *este,void **cabecalho)
{
    return uvria_XGSLoadLookup[este->versao].LoadAnimHeader.executar(este,cabecalho);
}

/* _ZN14CXGS_XGMLoader13LoadAnimBlockEP14TXGSAnimHeaderi @0038f62c
*/
int uvria_CXGS_XGMLoader_LoadAnimBlock(uvria_CXGS_XGMLoader *este,void *animacao,int bloco)
{
    return uvria_XGSLoadLookup[este->versao].LoadAnimBlock.executar(este,animacao,bloco);
}

/* _ZN14CXGS_XGMLoader18LoadPhysiqueHeaderEPP14TXGSAnimHeaderiPP5TBoneii @0038f674
*/
int uvria_CXGS_XGMLoader_LoadPhysiqueHeader(uvria_CXGS_XGMLoader *este,void **animacao,int total,void **ossos,int indice,int versao)
{
    return uvria_XGSLoadLookup[este->versao].LoadPhysiqueHeader.executar(este,animacao,total,ossos,indice,versao);
}

/* _ZN14CXGS_XGMLoader17LoadPhysiqueBlockEP14TXGSAnimHeaderii @0038f6bc
*/
bool uvria_CXGS_XGMLoader_LoadPhysiqueBlock(uvria_CXGS_XGMLoader *este,void *animacao,int bloco,int indice)
{
    return uvria_XGSLoadLookup[este->versao].LoadPhysiqueBlock.executar(este,animacao,bloco,indice);
}

/* _ZN14CXGS_XGMLoader16LoadCameraHeaderEP10TXGSCamera @0038f704
*/
bool uvria_CXGS_XGMLoader_LoadCameraHeader(uvria_CXGS_XGMLoader *este,uvria_XGM_Camera *camera)
{
    return uvria_XGSLoadLookup[este->versao].LoadCameraHeader.executar(este,camera);
}

/* _ZN14CXGS_XGMLoader15LoadCameraBlockEP10TXGSCamera @0038f744
*/
bool uvria_CXGS_XGMLoader_LoadCameraBlock(uvria_CXGS_XGMLoader *este,uvria_XGM_Camera *camera)
{
    return uvria_XGSLoadLookup[este->versao].LoadCameraBlock.executar(este,camera);
}

/* _ZN14CXGS_XGMLoader16LoadHelperHeaderEP10TXGSHelper @0038f784
*/
bool uvria_CXGS_XGMLoader_LoadHelperHeader(uvria_CXGS_XGMLoader *este,uvria_XGM_Helper *helper)
{
    return uvria_XGSLoadLookup[este->versao].LoadHelperHeader.executar(este,helper);
}

/* _ZN14CXGS_XGMLoader15LoadHelperBlockEP10TXGSHelper @0038f7c4
*/
bool uvria_CXGS_XGMLoader_LoadHelperBlock(uvria_CXGS_XGMLoader *este,uvria_XGM_Helper *helper)
{
    return uvria_XGSLoadLookup[este->versao].LoadHelperBlock.executar(este,helper);
}

/* _ZN14CXGS_XGMLoader15LoadLightHeaderEP9TXGSLight @0038f804
*/
bool uvria_CXGS_XGMLoader_LoadLightHeader(uvria_CXGS_XGMLoader *este,uvria_XGM_Luz *luz)
{
    return uvria_XGSLoadLookup[este->versao].LoadLightHeader.executar(este,luz);
}

/* _ZN14CXGS_XGMLoader14LoadLightBlockEP9TXGSLight @0038f844
*/
bool uvria_CXGS_XGMLoader_LoadLightBlock(uvria_CXGS_XGMLoader *este,uvria_XGM_Luz *luz)
{
    return uvria_XGSLoadLookup[este->versao].LoadLightBlock.executar(este,luz);
}

/* _ZN14CXGS_XGMLoader13LoadHierarchyEPP19TXGSHierarchyHeader @0038f884
*/
bool uvria_CXGS_XGMLoader_LoadHierarchy(uvria_CXGS_XGMLoader *este,void **hierarquia)
{
    return uvria_XGSLoadLookup[este->versao].LoadHierarchy.executar(este,hierarquia);
}

/* _ZN14CXGS_XGMLoader16LoadSplineHeaderEP10TXGSSpline @0038f8c4
*/
bool uvria_CXGS_XGMLoader_LoadSplineHeader(uvria_CXGS_XGMLoader *este,void *curva)
{
    return uvria_XGSLoadLookup[este->versao].LoadSplineHeader.executar(este,curva);
}

/* _ZN14CXGS_XGMLoader25LoadCollisionBlock_NormalEP10TCollBlock @0038f94c
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal(uvria_CXGS_XGMLoader *este,uvria_XGM_Colisao *colisao)
{
    return uvria_XGSLoadLookup[este->versao].LoadCollisionBlock_Normal.executar(este,colisao);
}

/* _ZN14CXGS_XGMLoader23LoadCollisionBlock_HullEP10TCollBlock @0038f98c
*/
bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull(uvria_CXGS_XGMLoader *este,uvria_XGM_Colisao *colisao)
{
    return uvria_XGSLoadLookup[este->versao].LoadCollisionBlock_Hull.executar(este,colisao);
}

/* _ZN14CXGS_XGMLoader12LoadPVSBlockEP9TPVSBlock @0038f9cc
*/
bool uvria_CXGS_XGMLoader_LoadPVSBlock(uvria_CXGS_XGMLoader *este,uvria_XGM_PVS *pvs)
{
    return uvria_XGSLoadLookup[este->versao].LoadPVSBlock.executar(este,pvs);
}

/* _ZN14CXGS_XGMLoader15LoadMarkupBlockEP12TMarkupBlock @0038fa0c
*/
bool uvria_CXGS_XGMLoader_LoadMarkupBlock(uvria_CXGS_XGMLoader *este,uvria_XGM_Marcador *marcador)
{
    return uvria_XGSLoadLookup[este->versao].LoadMarkupBlock.executar(este,marcador);
}

/* _ZN14CXGS_XGMLoader27LoadCollisionHullVertexDataEP8CXGSFileP20TCollisionHullHeaderPPf @0038fa7c
*/
bool uvria_CXGS_XGMLoader_LoadCollisionHullVertexData(uvria_CXGS_XGMLoader *este,uvria_CXGSFile *arquivo,const uvria_XGM_Hull *cabecalho,float **saida)
{
    (void)este;
    int bytes=cabecalho->bytes-8;
    if(*saida) uvria_apaga_vetor(*saida);
    *saida=uvria_novo_vetor((uint32_t)bytes/sizeof **saida*sizeof **saida,0,0);
    return ler(arquivo,*saida,bytes);
}

/* _ZN14CXGS_XGMLoader25LoadCollisionHullFaceDataEP8CXGSFileP20TCollisionHullHeaderPPt @0038faf0
*/
bool uvria_CXGS_XGMLoader_LoadCollisionHullFaceData(uvria_CXGS_XGMLoader *este,uvria_CXGSFile *arquivo,const uvria_XGM_Hull *cabecalho,uint16_t **saida)
{
    (void)este;
    int bytes=cabecalho->bytes-8;
    if(*saida) uvria_apaga_vetor(*saida);
    *saida=uvria_novo_vetor((uint32_t)bytes/sizeof **saida*sizeof **saida,0,0);
    return ler(arquivo,*saida,bytes);
}

/* _ZN14CXGS_XGMLoader19FixupCollisionBlockEP10TCollBlockPfPt @0038fa4c
*/
void uvria_CXGS_XGMLoader_FixupCollisionBlock(uvria_CXGS_XGMLoader *este,uvria_XGM_ColisaoViva *bloco,float *vertices,uint16_t *faces)
{
    (void)este;
    if(bloco->tipo!=42) return;
    uint32_t iv, ifa;
    memcpy(&iv,&bloco->vertices,sizeof iv); memcpy(&ifa,&bloco->faces,sizeof ifa);
    bloco->vertices=vertices+3u*iv; bloco->faces=faces+3u*ifa;
}

