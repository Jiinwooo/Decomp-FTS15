/* Entrada JNI para registro do gerenciador de recursos Android.
 * A chamada Android e o setter do motor são interceptados no emulador. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(AAssetManager_fromJava) extern void *uvria_AAssetManager_fromJava(void *env,void *manager);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android22AndroidSetAssetManagerEPv) extern void uvria_CXGSFileSystem_Android_AndroidSetAssetManager(void *manager);

/* Java_com_firsttouchgames_fts15_JNI_getAssetManager @00372710 */
void uvria_Java_JNI_getAssetManager(void *env,void *objeto,void *manager)
{
    (void)objeto;
    uvria_CXGSFileSystem_Android_AndroidSetAssetManager(uvria_AAssetManager_fromJava(env,manager));
}

#include "uvria_CConfig.h"
#include "uvria_CDownloadFileInfo.h"
#include "uvria_fts15_libc.h"
typedef struct uvria_Jni_suporte uvria_Jni_suporte;
typedef struct { void *outras[169]; const char *(*GetStringUTFChars)(uvria_Jni_suporte *,void *texto,uint8_t *copia); } uvria_VtJni_suporte;
struct uvria_Jni_suporte { const uvria_VtJni_suporte *vt; };
UVRIA_LAYOUT32(uvria_VtJni_suporte,GetStringUTFChars,0x2a4);
typedef struct { uint8_t perfil,falha,configuracao; } uvria_Fim_download;
UVRIA_JOGO(dado_00843a84) extern uvria_Fim_download uvria_fim_download;
UVRIA_JOGO(g_bInSafeMode) extern bool uvria_g_bInSafeMode;
UVRIA_JOGO(_Z18XGSFILE_Initialisev) extern void uvria_XGSFILE_Initialise(void);
UVRIA_JOGO(_ZN10CDownloads13StartDownloadE13EDownloadFilePFviiEPFvP16CXGSHttpDownloadEPFvvE) extern void uvria_CDownloads_StartDownload(int32_t qual,uvria_AoAndar processo,uvria_AoBaixar sucesso,uvria_AoFalhar falha);
UVRIA_JOGO(_ZN10CDownloads16ProcessDownloadsEv) extern void uvria_CDownloads_ProcessDownloads(void);
UVRIA_JOGO(_Z34SafeMode_ConfigFileDownloadProcessii) extern void uvria_SafeMode_ConfigFileDownloadProcess(int32_t feito,int32_t tamanho);
UVRIA_JOGO(_Z34SafeMode_ConfigFileDownloadSuccessP16CXGSHttpDownload) extern void uvria_SafeMode_ConfigFileDownloadSuccess(uvria_CXGSHttpDownload *);
UVRIA_JOGO(_Z31SafeMode_ConfigFileDownloadFailv) extern void uvria_SafeMode_ConfigFileDownloadFail(void);
UVRIA_JOGO(_Z42SafeMode_ProfileRestoreFileDownloadProcessii) extern void uvria_SafeMode_ProfileRestoreFileDownloadProcess(int32_t feito,int32_t tamanho);
UVRIA_JOGO(_Z42SafeMode_ProfileRestoreFileDownloadSuccessP16CXGSHttpDownload) extern void uvria_SafeMode_ProfileRestoreFileDownloadSuccess(uvria_CXGSHttpDownload *);
UVRIA_JOGO(_Z39SafeMode_ProfileRestoreFileDownloadFailv) extern void uvria_SafeMode_ProfileRestoreFileDownloadFail(void);
UVRIA_JOGO(_ZN7CConfig21GetProfileRestoreInfoEv) extern uvria_CProfileRestore *uvria_CConfig_GetProfileRestoreInfo(void);
UVRIA_JOGO(_ZN15CProfileRestore19CheckProfileRestoreEPw) extern bool uvria_CProfileRestore_CheckProfileRestore(uvria_CProfileRestore *,uvria_letra *codigo);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern int uvria_UTF8ToUnicode(uvria_letra *destino,const char *origem,uint32_t cabe);
UVRIA_JOGO(sleep) extern uint32_t uvria_sleep(uint32_t segundos);

/* Java_com_firsttouchgames_fts15_JNI_SafeModeSupportRestore @00372908 : baixa a configuração, confere o código do suporte e baixa o perfil guardado
 * O texto cabe em 64 letras; a original não conferia o tamanho.
*/
void uvria_Java_JNI_SafeModeSupportRestore(uvria_Jni_suporte *env,void *objeto,void *codigo)
{
    (void)objeto;
    uvria_fim_download.configuracao=0;
    uvria_fim_download.perfil=0;
    uvria_g_bInSafeMode=true;
    uvria_XGSFILE_Initialise();
    uvria_CDownloads_StartDownload(0,uvria_SafeMode_ConfigFileDownloadProcess,uvria_SafeMode_ConfigFileDownloadSuccess,uvria_SafeMode_ConfigFileDownloadFail);
    if(!uvria_fim_download.perfil)do{
        if(uvria_fim_download.falha==1)break;
        if(uvria_fim_download.configuracao==1){
            uvria_letra letras[64];
            const char *texto=env->vt->GetStringUTFChars(env,codigo,NULL);
            uint32_t cabe=(uint32_t)strlen(texto)+1;
            uvria_UTF8ToUnicode(letras,texto,cabe<64?cabe:64);
            if(!uvria_CProfileRestore_CheckProfileRestore(uvria_CConfig_GetProfileRestoreInfo(),letras))break;
            uvria_CDownloads_StartDownload(9,uvria_SafeMode_ProfileRestoreFileDownloadProcess,uvria_SafeMode_ProfileRestoreFileDownloadSuccess,uvria_SafeMode_ProfileRestoreFileDownloadFail);
            uvria_fim_download.configuracao=0;
        }else uvria_CDownloads_ProcessDownloads();
        uvria_sleep(5);
    }while(uvria_fim_download.perfil!=1);
    uvria_fim_download.configuracao=uvria_fim_download.perfil=uvria_fim_download.falha=0;
}
