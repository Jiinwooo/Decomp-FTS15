/* Pontes nativas do aplicativo Android. Os parâmetros iniciais seguem a ABI JNI. */
#include "uvria_CMyProfile.h"
#include "uvria_CXGSFileSystem.h"
#include "uvria_CXGSFile.h"
typedef struct uvria_AmbienteJava uvria_AmbienteJava;
typedef struct {
    void *reservados_00[21]; void *(*NewGlobalRef)(uvria_AmbienteJava *,void *);
    void *reservados_58[147];
    const char *(*GetStringUTFChars)(uvria_AmbienteJava *,void *,uint8_t *);
    void (*ReleaseStringUTFChars)(uvria_AmbienteJava *,void *,const char *);
} uvria_FuncoesJava;
struct uvria_AmbienteJava { const uvria_FuncoesJava *vt; };
UVRIA_LAYOUT32(uvria_FuncoesJava,NewGlobalRef,0x54);
UVRIA_LAYOUT32(uvria_FuncoesJava,GetStringUTFChars,0x2a4);
typedef struct { uint8_t obrigatoria,reservado[3]; int32_t progresso; } uvria_EstadoExpansao;
UVRIA_JOGO(dado_00843a87) extern uint8_t uvria_jogoAndroidIniciado;
UVRIA_JOGO(dado_006cd88c) extern uvria_EstadoExpansao uvria_requer_expansao;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(FE_bBackButtonPressed) extern bool uvria_FE_bBackButtonPressed;
typedef void (*uvria_EventoAndroid)(void *);
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface14m_ResignActiveE) extern uvria_EventoAndroid uvria_CXGSAndroidAppCInterface_m_ResignActive;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface14m_BecomeActiveE) extern uvria_EventoAndroid uvria_CXGSAndroidAppCInterface_m_BecomeActive;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface15m_WillTerminateE) extern uvria_EventoAndroid uvria_CXGSAndroidAppCInterface_m_WillTerminate;
UVRIA_JOGO(_Z12GPIAP_Updatev) extern void uvria_GPIAP_Update(void);
UVRIA_JOGO(_Z15Soccer_MainLoopv) extern void uvria_Soccer_MainLoop(void);
UVRIA_JOGO(_Z8AppStartv) extern void uvria_AppStart(void);
UVRIA_JOGO(_Z10GPIAP_InitPKci) extern void uvria_GPIAP_Init(const char *,int);
UVRIA_JOGO(_Z11Soccer_Initv) extern void uvria_Soccer_Init(void);
UVRIA_JOGO(_Z19AndroidApp_SetupJNIP7_JNIEnvP8_jobject) extern void uvria_AndroidApp_SetupJNI(uvria_AmbienteJava *,void *);
UVRIA_JOGO(_Z30AndroidApp_RegisterPackageNamePKc) extern void uvria_AndroidApp_RegisterPackageName(const char *);
UVRIA_JOGO(_ZN20CProfileGameSettings18SetAllowGooglePlusEb) extern void uvria_CProfileGameSettings_SetAllowGooglePlus(uvria_CProfileGameSettings *,bool);
UVRIA_JOGO(_ZN13CProfileFeats31SendAllAchievementsToGooglePlayEv) extern void uvria_CProfileFeats_SendAllAchievementsToGooglePlay(uvria_CProfileFeats *);
UVRIA_JOGO(_ZN13CProfileFeats29SendAllAchievementsToFacebookEv) extern void uvria_CProfileFeats_SendAllAchievementsToFacebook(uvria_CProfileFeats *);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android26AndroidSetExternalFilesDirEPKc) extern void uvria_CXGSFileSystem_Android_AndroidSetExternalFilesDir(const char *);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android23AndroidSetExpansionPathEPKc) extern void uvria_CXGSFileSystem_Android_AndroidSetExpansionPath(const char *);
UVRIA_JOGO(_Z28XGSGraphicsAndroid_SetScreenii) extern void uvria_XGSGraphicsAndroid_SetScreen(int,int);
UVRIA_JOGO(_Z32XGSGraphicsAndroid_SetScreenSizef) extern void uvria_XGSGraphicsAndroid_SetScreenSize(float);
UVRIA_JOGO(_Z29XGSInput_AddTouchEventAndroidffi) extern void uvria_XGSInput_AddTouchEventAndroid(float,float,int);
UVRIA_JOGO(_ZN8CContext29VideoAdCurrencyRewardCallbackEi) extern void uvria_CContext_VideoAdCurrencyRewardCallback(int);
UVRIA_JOGO(_Z13XGSInitializeiibb) extern void uvria_XGSInitialize(int,int,bool,bool);
UVRIA_JOGO(_ZN10CMyProfile4LoadEv) extern void uvria_CMyProfile_Load(uvria_CMyProfile *);

/* Java_com_firsttouchgames_fts15_JNI_step @00372540
*/
void uvria_Java_step(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    if(uvria_jogoAndroidIniciado){uvria_GPIAP_Update();uvria_Soccer_MainLoop();return;}
    uvria_AppStart();
    /* A chave pública de verificação é a da configuração original do jogo. */
    uvria_GPIAP_Init("MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAlyXuQblpTeRVqeKX/QstKd8cvWOWYE59iA1UypIM2Lt/Ofvg2Nv7xcyXgS0IJnByT/LM8OOhrTxZn9bdaZhxLL/ManPF98JQCjfAxN1EFePvAOqFj6Ib42iBwBf7SPp3yGQLJsS3CjcWfBaRvrY8QxVZ3IZFEMg79fnyuFn9AN3ZWVfMymeL9KceH1BDb30FGMYq1wmenmdyPpTZ8KOElsUEQlpVWTc8jbVtwHQhLrvFKdaEjADH2G8xylAmqWRpxzlCaSmWpM6tM5bepT6alWUZAguwdZMUA3CkxvZbAQUSL2igoaYckHvg9xGBXTIxWuIT0Ng3/sMuwiZiz3jkCwIDAQAB",64);
    uvria_jogoAndroidIniciado=1;uvria_Soccer_Init();
}

/* Java_com_firsttouchgames_fts15_JNI_getJNIEnv @003725ac */
void uvria_Java_getJNIEnv(uvria_AmbienteJava *jni,void *classe,void *atividade)
{
    (void)classe;
    void *global=jni->vt->NewGlobalRef(jni,atividade);
    uvria_AndroidApp_SetupJNI(jni,global);uvria_AndroidApp_RegisterPackageName("com/firsttouchgames/fts15/");
}

/* Java_com_firsttouchgames_fts15_JNI_setDeviceModel @003725f4 */
void uvria_Java_setDeviceModel(uvria_AmbienteJava *jni,void *classe,void *modelo)
{
    (void)classe;
    const char *nome=jni->vt->GetStringUTFChars(jni,modelo,NULL);
    jni->vt->ReleaseStringUTFChars(jni,modelo,nome);
}

/* Java_com_firsttouchgames_fts15_JNI_areConnectedToGoogle @00372634 */
void uvria_Java_areConnectedToGoogle(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    uvria_CProfileGameSettings_SetAllowGooglePlus(&uvria_MP_cMyProfile.opcoes,true);
    uvria_CProfileFeats_SendAllAchievementsToGooglePlay(&uvria_MP_cMyProfile.conquistas);
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}

/* Java_com_firsttouchgames_fts15_JNI_areConnectedToFacebook @00372678 */
void uvria_Java_areConnectedToFacebook(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    uvria_MP_cMyProfile.opcoes.facebook=1;
    uvria_CProfileFeats_SendAllAchievementsToFacebook(&uvria_MP_cMyProfile.conquistas);
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}

/* Java_com_firsttouchgames_fts15_JNI_getAreConnectedToGoogle @003726b8
*/
bool uvria_Java_getAreConnectedToGoogle(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    return uvria_MP_cMyProfile.opcoes.google_plus!=0;
}

/* Java_com_firsttouchgames_fts15_JNI_getAreConnectedToFacebook @003726e4 */
bool uvria_Java_getAreConnectedToFacebook(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    return uvria_MP_cMyProfile.opcoes.facebook!=0;
}

/* Java_com_firsttouchgames_fts15_JNI_setExternalFilesDir @00372724 */
void uvria_Java_setExternalFilesDir(uvria_AmbienteJava *jni,void *classe,void *caminho)
{
    (void)classe;
    const char *nome=jni->vt->GetStringUTFChars(jni,caminho,NULL);
    uvria_CXGSFileSystem_Android_AndroidSetExternalFilesDir(nome);
    jni->vt->ReleaseStringUTFChars(jni,caminho,nome);
}

/* Java_com_firsttouchgames_fts15_JNI_setExpansionPath @0037276c */
void uvria_Java_setExpansionPath(uvria_AmbienteJava *jni,void *classe,void *caminho)
{
    (void)classe;
    const char *nome=jni->vt->GetStringUTFChars(jni,caminho,NULL);
    uvria_CXGSFileSystem_Android_AndroidSetExpansionPath(nome);
    jni->vt->ReleaseStringUTFChars(jni,caminho,nome);
}

/* Java_com_firsttouchgames_fts15_JNI_setExpansionProgress @003727b4 */
void uvria_Java_setExpansionProgress(uvria_AmbienteJava *jni,void *classe,int progresso)
{
    (void)jni;(void)classe;
    uvria_requer_expansao.progresso=progresso;
}

/* Java_com_firsttouchgames_fts15_JNI_setExpansionRequired @003727d4
*/
void uvria_Java_setExpansionRequired(uvria_AmbienteJava *jni,void *classe,int obrigatoria)
{
    (void)jni;(void)classe;
    uvria_requer_expansao.obrigatoria=obrigatoria!=0;
}

/* Java_com_firsttouchgames_fts15_JNI_SetScreen @003727f8 */
void uvria_Java_SetScreen(uvria_AmbienteJava *jni,void *classe,int largura,int altura)
{
    (void)jni;(void)classe;
    uvria_XGSGraphicsAndroid_SetScreen(largura,altura);
}

/* Java_com_firsttouchgames_fts15_JNI_SetScreenSize @00372804 */
void uvria_Java_SetScreenSize(uvria_AmbienteJava *jni,void *classe,float tamanho)
{
    (void)jni;(void)classe;
    uvria_XGSGraphicsAndroid_SetScreenSize(tamanho);
}

/* Java_com_firsttouchgames_fts15_JNI_AddTouch @0037280c */
void uvria_Java_AddTouch(uvria_AmbienteJava *jni,void *classe,float x,float y,int acao)
{
    (void)jni;(void)classe;
    uvria_XGSInput_AddTouchEventAndroid(x,y,acao);
}

/* Java_com_firsttouchgames_fts15_JNI_appPaused @00372820 */
void uvria_Java_appPaused(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    if(uvria_CXGSAndroidAppCInterface_m_ResignActive) uvria_CXGSAndroidAppCInterface_m_ResignActive(NULL);
}

/* Java_com_firsttouchgames_fts15_JNI_appResumed @0037284c */
void uvria_Java_appResumed(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    if(uvria_CXGSAndroidAppCInterface_m_BecomeActive) uvria_CXGSAndroidAppCInterface_m_BecomeActive(NULL);
}

/* Java_com_firsttouchgames_fts15_JNI_appDestroyed @00372878 */
void uvria_Java_appDestroyed(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    if(uvria_CXGSAndroidAppCInterface_m_WillTerminate) uvria_CXGSAndroidAppCInterface_m_WillTerminate(NULL);
}

/* Java_com_firsttouchgames_fts15_JNI_backButtonPressed @003728a4 */
void uvria_Java_backButtonPressed(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    uvria_FE_bBackButtonPressed=true;
}

/* Java_com_firsttouchgames_fts15_JNI_rewardUser @003728c8 */
void uvria_Java_rewardUser(uvria_AmbienteJava *jni,void *classe,int recompensa)
{
    (void)jni;(void)classe;
    uvria_CContext_VideoAdCurrencyRewardCallback(recompensa);
}

/* Java_com_firsttouchgames_fts15_JNI_LoadProfile @003728d0 */
void uvria_Java_LoadProfile(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;
    uvria_XGSInitialize(0,0,true,false);uvria_CMyProfile_Load(&uvria_MP_cMyProfile);
}

UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *,const char *,int);
UVRIA_JOGO(_ZN7CSeason11GetFileNameEib) extern const char *uvria_CSeason_GetFileName(int,bool);
UVRIA_JOGO(_ZN18CPlayerDevelopment11GetFileNameE9ESaveSlot) extern const char *uvria_CPlayerDevelopment_GetFileName(int);
UVRIA_JOGO(_ZN9CDataBase11GetFileNameEPci9EDataFile9ESaveSlot) extern char *uvria_CDataBase_GetFileName(char *,int,int,int);
UVRIA_JOGO(sp_ManagerModeSaveBackupFileName) extern const char *uvria_sp_ManagerModeSaveBackupFileName;
UVRIA_JOGO(sp_DatabaseSaveBackupFileName) extern const char *uvria_sp_DatabaseSaveBackupFileName;
UVRIA_JOGO(sp_PlayerDevelopmentSaveBackupFileName) extern const char *uvria_sp_PlayerDevelopmentSaveBackupFileName;
UVRIA_JOGO(CUSTOMDATA_FILENAME) extern const char *uvria_CUSTOMDATA_FILENAME;
UVRIA_JOGO(ADBOARDS_FILE_NAME) extern const char uvria_ADBOARDS_FILE_NAME[25];

/* Java_com_firsttouchgames_fts15_JNI_SafeModeResetCurrentSeason @00372af0
*/
void uvria_Java_SafeModeResetCurrentSeason(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe; uvria_XGSInitialize(0,0,true,true);
    uvria_CXGSFileSystem *fs=uvria_CXGSFileSystem_FindFileSystem("DOCS");
    if(!uvria_CXGSFileSystem_FileExists(uvria_sp_ManagerModeSaveBackupFileName) ||
       !uvria_CXGSFileSystem_FileExists(uvria_sp_DatabaseSaveBackupFileName)) return;
    const char *destino=uvria_CSeason_GetFileName(1,false);
    uvria_CXGSFileSystem_fopen(uvria_sp_ManagerModeSaveBackupFileName,"rb",0);
    fs->vt->Rename(fs,uvria_sp_ManagerModeSaveBackupFileName,destino,0);
    char caminho[256]; destino=uvria_CDataBase_GetFileName(caminho,sizeof caminho,2,1);
    uvria_CXGSFileSystem_fopen(uvria_sp_DatabaseSaveBackupFileName,"rb",0);
    fs->vt->Rename(fs,uvria_sp_DatabaseSaveBackupFileName,destino,0);
    destino=uvria_CPlayerDevelopment_GetFileName(1);
    uvria_CXGSFile *arquivo=uvria_CXGSFileSystem_fopen(uvria_sp_PlayerDevelopmentSaveBackupFileName,"rb",0);
    if(arquivo && arquivo->vt->aberto(arquivo))
        fs->vt->Rename(fs,uvria_sp_PlayerDevelopmentSaveBackupFileName,destino,0);
}
/* Java_com_firsttouchgames_fts15_JNI_SafeModeResetCustomData @00372cbc
*/
void uvria_Java_SafeModeResetCustomData(uvria_AmbienteJava *jni,void *classe)
{
    (void)jni;(void)classe;uvria_XGSInitialize(0,0,true,true);
    uvria_CXGSFileSystem *fs=uvria_CXGSFileSystem_FindFileSystem("DOCS");
    char caminho[256];snprintf(caminho,sizeof caminho,uvria_CUSTOMDATA_FILENAME,0);
    fs->vt->Delete(fs,caminho);fs->vt->Delete(fs,uvria_ADBOARDS_FILE_NAME);
}
