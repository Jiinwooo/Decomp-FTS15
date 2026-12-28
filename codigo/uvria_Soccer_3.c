/* As duas primeiras etapas da partida do jogo: perfil e textos, depois conteúdo baixado e controles. */
#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(MP_bDefaultsSet) extern bool uvria_MP_bDefaultsSet;
typedef struct { uint8_t desconhecido_0[4]; } uvria_TBucketInfo;
UVRIA_JOGO(BUCKET_tBucketInfo) extern uvria_TBucketInfo uvria_BUCKET_tBucketInfo;
UVRIA_JOGO(_ZN11TBucketInfo4LoadEv) extern bool uvria_TBucketInfo_Load(uvria_TBucketInfo *este);
UVRIA_JOGO(_ZN11TBucketInfo10SetDefaultEv) extern void uvria_TBucketInfo_SetDefault(uvria_TBucketInfo *este);
UVRIA_JOGO(_ZN12CUnlockables7PreInitEv) extern void uvria_CUnlockables_PreInit(void);
UVRIA_JOGO(_ZN12CUnlockables4InitEb) extern void uvria_CUnlockables_Init(bool zera);
UVRIA_JOGO(_ZN10CMyProfile4LoadEv) extern bool uvria_CMyProfile_Load(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN10CMyProfile13UpdateFromAWSEv) extern void uvria_CMyProfile_UpdateFromAWS(uvria_CMyProfile *este);
UVRIA_JOGO(_Z19SYS_GetHardwareTypev) extern int uvria_SYS_GetHardwareType(void);
UVRIA_JOGO(_ZN8CContext42UpdateScreenDimenionsFromProfileResolutionEv) extern void uvria_CContext_UpdateScreenDimenionsFromProfileResolution(void);
UVRIA_JOGO(_ZN8CContext21AttemptConfigDownloadEb) extern void uvria_CContext_AttemptConfigDownload(bool forca);
UVRIA_JOGO(_ZN8CContext25AttemptDailyMatchDownloadEb) extern void uvria_CContext_AttemptDailyMatchDownload(bool forca);
UVRIA_JOGO(_ZN20CXGSSocialNetworking17LogIntoGooglePlusEv) extern void uvria_CXGSSocialNetworking_LogIntoGooglePlus(void);
UVRIA_JOGO(_Z11SNDGEN_Initv) extern void uvria_SNDGEN_Init(void);
UVRIA_JOGO(_ZN13CTextDatabase16LoadLanguageTextEib) extern void uvria_CTextDatabase_LoadLanguageText(int32_t idioma, bool de_novo);
UVRIA_JOGO(_ZN10CGfxPlayer16InitBatchManagerEv) extern void uvria_CGfxPlayer_InitBatchManager(void);
UVRIA_JOGO(_ZN13CModelManager10InitialiseEv) extern void uvria_CModelManager_Initialise(void);
UVRIA_JOGO(_ZN16CResourceManager10InitialiseEv) extern void uvria_CResourceManager_Initialise(void);
UVRIA_JOGO(_Z28XGSMEM_PlatformFreeDiskSpacev) extern int uvria_XGSMEM_PlatformFreeDiskSpace(void);
UVRIA_JOGO(_ZN10CDownloads15CheckLocalFilesEii) extern bool uvria_CDownloads_CheckLocalFiles(int32_t primeiro, int32_t ultimo);
UVRIA_JOGO(_ZN8CCredits4InitEv) extern void uvria_CCredits_Init(void);
UVRIA_JOGO(_ZN13CProfileFeats18ReadAchievementIDsEv) extern void uvria_CProfileFeats_ReadAchievementIDs(uvria_CProfileFeats *este);
UVRIA_JOGO(_ZN10CFEEffects4InitEv) extern void uvria_CFEEffects_Init(void);
UVRIA_JOGO(_Z10XCTRL_Initv) extern void uvria_XCTRL_Init(void);
UVRIA_JOGO(_Z27XGS3D_SetPhysiqueMaxThreadsi) extern int uvria_XGS3D_SetPhysiqueMaxThreads(int quantidade);
UVRIA_JOGO(_Z30XGS3D_SetPhysiqueBufferMinSizeib) extern void uvria_XGS3D_SetPhysiqueBufferMinSize(int bytes, bool imediato);
UVRIA_JOGO(_ZN12CAnimManager14InitAnimationsEv) extern void uvria_CAnimManager_InitAnimations(void);
UVRIA_JOGO(_ZN10CGameSetup23SetFixedPlayerControlIDEii) extern void uvria_CGameSetup_SetFixedPlayerControlID(int32_t lado, int32_t id);
enum { UVRIA_APARELHO_RESOLUCAO_DO_PERFIL = 20, UVRIA_ESPACO_PARA_BAIXAR_MB = 6 };     /* nomes prováveis */

/* _Z13Soccer_Init_Av @00199d90
*/
void uvria_Soccer_Init_A(void)
{
    uvria_CMyProfile *perfil = &uvria_MP_cMyProfile;
    uvria_CUnlockables_PreInit();
    if (!uvria_TBucketInfo_Load(&uvria_BUCKET_tBucketInfo)) uvria_TBucketInfo_SetDefault(&uvria_BUCKET_tBucketInfo);
    uvria_MP_bDefaultsSet = false;
    if (!uvria_CMyProfile_Load(perfil)) {
        uvria_MP_bDefaultsSet = true;
        uvria_CMyProfile_Save(perfil);
    } else if (uvria_SYS_GetHardwareType() == UVRIA_APARELHO_RESOLUCAO_DO_PERFIL) uvria_CContext_UpdateScreenDimenionsFromProfileResolution();
    else if (perfil->opcoes.entra_google_plus) uvria_CXGSSocialNetworking_LogIntoGooglePlus();
    uvria_SNDGEN_Init();
    perfil->desconhecido_14++;
    uvria_CMyProfile_Save(perfil);
    uvria_CTextDatabase_LoadLanguageText(perfil->opcoes.idioma, false);
    uvria_CGfxPlayer_InitBatchManager();
    uvria_CModelManager_Initialise();
    uvria_CResourceManager_Initialise();
    uvria_CMyProfile_UpdateFromAWS(perfil);
    uvria_CMyProfile_Save(perfil);
}

/* _Z13Soccer_Init_Bv @00199ebc
*/
void uvria_Soccer_Init_B(void)
{
    if (uvria_XGSMEM_PlatformFreeDiskSpace() < UVRIA_ESPACO_PARA_BAIXAR_MB) uvria_CDownloads_CheckLocalFiles(0, 5);
    else {
        uvria_CContext_AttemptConfigDownload(true);
        uvria_CContext_AttemptDailyMatchDownload(true);
    }
    if (!uvria_MP_bDefaultsSet) uvria_CUnlockables_Init(false);
    uvria_CCredits_Init();
    uvria_CProfileFeats_ReadAchievementIDs(&uvria_MP_cMyProfile.conquistas);
    uvria_CFEEffects_Init();
    uvria_XCTRL_Init();
    uvria_XGS3D_SetPhysiqueMaxThreads(1);
    uvria_XGS3D_SetPhysiqueBufferMinSize(0x8000, true);
    uvria_CAnimManager_InitAnimations();
    uvria_CGameSetup_SetFixedPlayerControlID(0, -1);
    uvria_CGameSetup_SetFixedPlayerControlID(1, -1);
}
