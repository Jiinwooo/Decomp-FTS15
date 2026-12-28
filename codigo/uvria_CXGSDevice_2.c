/* Preferências regionais e formato de data, interface JNI emulada. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_JNIIdioma_2 uvria_JNIIdioma_2;
typedef struct {
    void *antes_excluir[23];
    void (*DeleteLocalRef)(uvria_JNIIdioma_2 *,void *);
    void *antes_estatico[89];
    void *(*GetStaticMethodID)(uvria_JNIIdioma_2 *,void *,const char *,const char *);
    void *antes_utf[55];
    const char *(*GetStringUTFChars)(uvria_JNIIdioma_2 *,void *,uint8_t *);
    void (*ReleaseStringUTFChars)(uvria_JNIIdioma_2 *,void *,const char *);
} uvria_JNIIdiomaVT_2;
struct uvria_JNIIdioma_2 {const uvria_JNIIdiomaVT_2 *vt;};
UVRIA_LAYOUT32(uvria_JNIIdiomaVT_2,DeleteLocalRef,0x5c);
UVRIA_LAYOUT32(uvria_JNIIdiomaVT_2,GetStaticMethodID,0x1c4);
UVRIA_LAYOUT32(uvria_JNIIdiomaVT_2,GetStringUTFChars,0x2a4);
UVRIA_LAYOUT32(uvria_JNIIdiomaVT_2,ReleaseStringUTFChars,0x2a8);
UVRIA_JOGO(dado_00932568) extern char uvria_idioma_dispositivo[8];
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIIdioma_2 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_JNIIdioma_2 *,void *,void *,...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);

/* _ZN10CXGSDevice14GetLanguageStrEv @003c0ee8
*/
const char *uvria_CXGSDevice_GetLanguageStr(void)
{
    uvria_JNIIdioma_2 *env=uvria_AndroidApp_GetJNI();
    if(env){
        void *classe=uvria_AndroidApp_FindJavaClass("DeviceManager");
        void *metodo=env->vt->GetStaticMethodID(env,classe,"GetDefaultLanguageISO3","()Ljava/lang/String;");
        void *res=uvria__JNIEnv_CallStaticObjectMethod(env,classe,metodo);
        const char *texto=env->vt->GetStringUTFChars(env,res,NULL);
        strcpy(uvria_idioma_dispositivo,texto);
        env->vt->DeleteLocalRef(env,classe);
        env->vt->ReleaseStringUTFChars(env,res,texto);
    }
    return uvria_idioma_dispositivo;
}
/* _ZN10CXGSDevice21GetDateInRegionFormatEPwbiii @003acdd4
*/
void uvria_CXGSDevice_GetDateInRegionFormat(uvria_letra *destino,bool ano_completo,int dia,int mes,int ano)
{
    const char *idioma=uvria_CXGSDevice_GetLanguageStr();
    if(!strcmp(idioma,"en_US")){
        uvria_xsprintf_c(destino,ano_completo?"%02i/%02i/%04i":"%02i/%02i/%02i",mes,dia,ano);
    }else if(!strcmp(idioma,"zh_CN")||!strcmp(idioma,"zh_TW")||!strcmp(idioma,"ko_KR")||!strcmp(idioma,"ja_JP")){
        uvria_xsprintf_c(destino,ano_completo?"%04i/%02i/%02i":"%02i/%02i/%02i",ano,mes,dia);
    }else{
        uvria_xsprintf_c(destino,ano_completo?"%02i/%02i/%04i":"%02i/%02i/%02i",dia,mes,ano);
    }
}
