/* Leitor de modelos: escolhe os leitores pela versão do arquivo. */
#include "uvria_CXGS_XGMLoader.h"
typedef struct { int32_t versao; void *arquivo; uint32_t desconhecido_08, desconhecido_0c; int32_t erro; } uvria_LeitorVersao_3;
UVRIA_LAYOUT32(uvria_LeitorVersao_3, erro, 0x10);
enum { UVRIA_VERSOES_XGM = 8 };
UVRIA_JOGO(XGSLoadLookup) extern uvria_XGM_Leitores uvria_XGSLoadLookup[UVRIA_VERSOES_XGM];
UVRIA_JOGO(dado_006cff90) extern uint8_t uvria_faltam_leitores_XGM;
UVRIA_JOGO(_ZN14CXGS_XGMLoader12LoadModel_02EiPP9TXGSModel) extern bool uvria_CXGS_XGMLoader_LoadModel_02(uvria_CXGS_XGMLoader *este, int modelo, void **saida);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadMaterial_03EPtRK16CXGSMatSetupData) extern uint32_t uvria_CXGS_XGMLoader_LoadMaterial_03(uvria_CXGS_XGMLoader *este, uint16_t *material, const void *preparo);
UVRIA_JOGO(_ZN14CXGS_XGMLoader17LoadAnimHeader_02EPP14TXGSAnimHeader) extern int uvria_CXGS_XGMLoader_LoadAnimHeader_02(uvria_CXGS_XGMLoader *este, void **cabecalho);
UVRIA_JOGO(_ZN14CXGS_XGMLoader16LoadAnimBlock_03EP14TXGSAnimHeaderi) extern int uvria_CXGS_XGMLoader_LoadAnimBlock_03(uvria_CXGS_XGMLoader *este, void *animacao, int bloco);
UVRIA_JOGO(_ZN14CXGS_XGMLoader21LoadPhysiqueHeader_02EPP14TXGSAnimHeaderiPP5TBoneii) extern int uvria_CXGS_XGMLoader_LoadPhysiqueHeader_02(uvria_CXGS_XGMLoader *este, void **animacao, int total, void **ossos, int indice, int versao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader20LoadPhysiqueBlock_03EP14TXGSAnimHeaderii) extern bool uvria_CXGS_XGMLoader_LoadPhysiqueBlock_03(uvria_CXGS_XGMLoader *este, void *animacao, int bloco, int indice);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19LoadCameraHeader_01EP10TXGSCamera) extern bool uvria_CXGS_XGMLoader_LoadCameraHeader_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Camera *camera);
UVRIA_JOGO(_ZN14CXGS_XGMLoader18LoadCameraBlock_01EP10TXGSCamera) extern bool uvria_CXGS_XGMLoader_LoadCameraBlock_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Camera *camera);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19LoadHelperHeader_01EP10TXGSHelper) extern bool uvria_CXGS_XGMLoader_LoadHelperHeader_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Helper *helper);
UVRIA_JOGO(_ZN14CXGS_XGMLoader18LoadHelperBlock_01EP10TXGSHelper) extern bool uvria_CXGS_XGMLoader_LoadHelperBlock_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Helper *helper);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19LoadBlendWeights_01EP14TBoneBlendInfoi) extern bool uvria_CXGS_XGMLoader_LoadBlendWeights_01(uvria_CXGS_XGMLoader *este, void *pesos, int total);
UVRIA_JOGO(_ZN14CXGS_XGMLoader16LoadHierarchy_01EPP19TXGSHierarchyHeader) extern bool uvria_CXGS_XGMLoader_LoadHierarchy_01(uvria_CXGS_XGMLoader *este, void **hierarquia);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19LoadSplineHeader_01EP10TXGSSpline) extern bool uvria_CXGS_XGMLoader_LoadSplineHeader_01(uvria_CXGS_XGMLoader *este, void *curva);
UVRIA_JOGO(_ZN14CXGS_XGMLoader22LoadStaticStripData_01EPPti) extern bool uvria_CXGS_XGMLoader_LoadStaticStripData_01(uvria_CXGS_XGMLoader *este, uint16_t **indices, int quantidade);
UVRIA_JOGO(_ZN14CXGS_XGMLoader18LoadLightHeader_01EP9TXGSLight) extern bool uvria_CXGS_XGMLoader_LoadLightHeader_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Luz *luz);
UVRIA_JOGO(_ZN14CXGS_XGMLoader17LoadLightBlock_01EP9TXGSLight) extern bool uvria_CXGS_XGMLoader_LoadLightBlock_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Luz *luz);
UVRIA_JOGO(_ZN14CXGS_XGMLoader28LoadCollisionBlock_Normal_01EP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Colisao *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader26LoadCollisionBlock_Hull_01EP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Colisao *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadPVSBlock_01EP9TPVSBlock) extern bool uvria_CXGS_XGMLoader_LoadPVSBlock_01(uvria_CXGS_XGMLoader *este, uvria_XGM_PVS *pvs);
UVRIA_JOGO(_ZN14CXGS_XGMLoader18LoadMarkupBlock_01EP12TMarkupBlock) extern bool uvria_CXGS_XGMLoader_LoadMarkupBlock_01(uvria_CXGS_XGMLoader *este, uvria_XGM_Marcador *marcador);
UVRIA_JOGO(_ZN14CXGS_XGMLoader21LoadPhysiqueHeader_03EPP14TXGSAnimHeaderiPP5TBoneii) extern int uvria_CXGS_XGMLoader_LoadPhysiqueHeader_03(uvria_CXGS_XGMLoader *este, void **animacao, int total, void **ossos, int indice, int versao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader28LoadCollisionBlock_Normal_02EP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_02(uvria_CXGS_XGMLoader *este, uvria_XGM_Colisao *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader26LoadCollisionBlock_Hull_02EP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_02(uvria_CXGS_XGMLoader *este, uvria_XGM_Colisao *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadMaterial_04EPtRK16CXGSMatSetupData) extern uint32_t uvria_CXGS_XGMLoader_LoadMaterial_04(uvria_CXGS_XGMLoader *este, uint16_t *material, const void *preparo);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19LoadSplineHeader_02EP10TXGSSpline) extern bool uvria_CXGS_XGMLoader_LoadSplineHeader_02(uvria_CXGS_XGMLoader *este, void *curva);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19LoadCameraHeader_02EP10TXGSCamera) extern bool uvria_CXGS_XGMLoader_LoadCameraHeader_02(uvria_CXGS_XGMLoader *este, uvria_XGM_Camera *camera);
UVRIA_JOGO(_ZN14CXGS_XGMLoader19LoadHelperHeader_02EP10TXGSHelper) extern bool uvria_CXGS_XGMLoader_LoadHelperHeader_02(uvria_CXGS_XGMLoader *este, uvria_XGM_Helper *helper);
UVRIA_JOGO(_ZN14CXGS_XGMLoader18LoadLightHeader_02EP9TXGSLight) extern bool uvria_CXGS_XGMLoader_LoadLightHeader_02(uvria_CXGS_XGMLoader *este, uvria_XGM_Luz *luz);
UVRIA_JOGO(_ZN14CXGS_XGMLoader28LoadCollisionBlock_Normal_03EP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_03(uvria_CXGS_XGMLoader *este, uvria_XGM_Colisao *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader26LoadCollisionBlock_Hull_03EP10TCollBlock) extern bool uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_03(uvria_CXGS_XGMLoader *este, uvria_XGM_Colisao *colisao);
UVRIA_JOGO(_ZN14CXGS_XGMLoader15LoadMaterial_05EPtRK16CXGSMatSetupData) extern uint32_t uvria_CXGS_XGMLoader_LoadMaterial_05(uvria_CXGS_XGMLoader *este, uint16_t *material, const void *preparo);
UVRIA_JOGO(_ZN14CXGS_XGMLoader12LoadModel_03EiPP9TXGSModel) extern bool uvria_CXGS_XGMLoader_LoadModel_03(uvria_CXGS_XGMLoader *este, int modelo, void **saida);

/* Cada versão começa igual a uma anterior e troca só o que mudou nela. */
static inline void monta_leitores(uvria_XGM_Leitores v[UVRIA_VERSOES_XGM])
{
    v[0] = (uvria_XGM_Leitores){
        .LoadModel = {uvria_CXGS_XGMLoader_LoadModel_02, 0},
        .LoadMaterial = {uvria_CXGS_XGMLoader_LoadMaterial_03, 0},
        .LoadAnimHeader = {uvria_CXGS_XGMLoader_LoadAnimHeader_02, 0},
        .LoadAnimBlock = {uvria_CXGS_XGMLoader_LoadAnimBlock_03, 0},
        .LoadPhysiqueHeader = {uvria_CXGS_XGMLoader_LoadPhysiqueHeader_02, 0},
        .LoadPhysiqueBlock = {uvria_CXGS_XGMLoader_LoadPhysiqueBlock_03, 0},
        .LoadCameraHeader = {uvria_CXGS_XGMLoader_LoadCameraHeader_01, 0},
        .LoadCameraBlock = {uvria_CXGS_XGMLoader_LoadCameraBlock_01, 0},
        .LoadHelperHeader = {uvria_CXGS_XGMLoader_LoadHelperHeader_01, 0},
        .LoadHelperBlock = {uvria_CXGS_XGMLoader_LoadHelperBlock_01, 0},
        .LoadBlendWeights = {uvria_CXGS_XGMLoader_LoadBlendWeights_01, 0},
        .LoadHierarchy = {uvria_CXGS_XGMLoader_LoadHierarchy_01, 0},
        .LoadSplineHeader = {uvria_CXGS_XGMLoader_LoadSplineHeader_01, 0},
        .LoadStaticStripData = {uvria_CXGS_XGMLoader_LoadStaticStripData_01, 0},
        .LoadLightHeader = {uvria_CXGS_XGMLoader_LoadLightHeader_01, 0},
        .LoadLightBlock = {uvria_CXGS_XGMLoader_LoadLightBlock_01, 0},
        .LoadCollisionBlock_Normal = {uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_01, 0},
        .LoadCollisionBlock_Hull = {uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_01, 0},
        .LoadPVSBlock = {uvria_CXGS_XGMLoader_LoadPVSBlock_01, 0},
        .LoadMarkupBlock = {uvria_CXGS_XGMLoader_LoadMarkupBlock_01, 0},
    };
    v[1] = v[0];
    v[1].LoadPhysiqueHeader.executar = uvria_CXGS_XGMLoader_LoadPhysiqueHeader_03;
    v[2] = v[1];
    v[2].LoadCollisionBlock_Normal.executar = uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_02;
    v[2].LoadCollisionBlock_Hull.executar = uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_02;
    v[3] = v[2];
    v[3].LoadMaterial.executar = uvria_CXGS_XGMLoader_LoadMaterial_04;
    v[4] = v[3];
    v[5] = v[3];
    v[5].LoadSplineHeader.executar = uvria_CXGS_XGMLoader_LoadSplineHeader_02;
    v[5].LoadCameraHeader.executar = uvria_CXGS_XGMLoader_LoadCameraHeader_02;
    v[5].LoadHelperHeader.executar = uvria_CXGS_XGMLoader_LoadHelperHeader_02;
    v[5].LoadLightHeader.executar = uvria_CXGS_XGMLoader_LoadLightHeader_02;
    v[5].LoadCollisionBlock_Normal.executar = uvria_CXGS_XGMLoader_LoadCollisionBlock_Normal_03;
    v[5].LoadCollisionBlock_Hull.executar = uvria_CXGS_XGMLoader_LoadCollisionBlock_Hull_03;
    v[6] = v[5];
    v[6].LoadMaterial.executar = uvria_CXGS_XGMLoader_LoadMaterial_05;
    v[7] = v[6];
    v[7].LoadModel.executar = uvria_CXGS_XGMLoader_LoadModel_03;
}

/* _ZN14CXGS_XGMLoader10CanLoadXGSEP8CXGSFilej @0038ceb4
*/
bool uvria_CXGS_XGMLoader_CanLoadXGS(uvria_LeitorVersao_3 *este, void *arquivo, uint32_t versao)
{
    static const uint32_t versoes[UVRIA_VERSOES_XGM] = {0x1010110, 0x1010111, 0x1010112, 0x1010120, 0x1010121, 0x1010122, 0x1010123, 0x1010124};
    este->erro = 0;
    este->arquivo = arquivo;
    if (uvria_faltam_leitores_XGM) {
        monta_leitores(uvria_XGSLoadLookup);
        uvria_faltam_leitores_XGM = 0;
    }
    for (int32_t i = 0; i < UVRIA_VERSOES_XGM; i++) {
        if (versao != versoes[i]) continue;
        este->versao = i;
        return true;
    }
    return false;
}
