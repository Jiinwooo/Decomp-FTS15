/* Consulta o identificador do dispositivo pela interface Java da plataforma. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Jni_dispositivo uvria_Jni_dispositivo;
typedef struct {
    void *reservados_0[23]; void (*DeleteLocalRef)(uvria_Jni_dispositivo *,void *);
    void *reservados_18[89]; void *(*GetStaticMethodID)(uvria_Jni_dispositivo *,void *,const char *,const char *);
    void *reservados_72[55]; const char *(*GetStringUTFChars)(uvria_Jni_dispositivo *,void *,uint8_t *copia);
} uvria_VtJni_dispositivo;
struct uvria_Jni_dispositivo {const uvria_VtJni_dispositivo *vt;};
UVRIA_LAYOUT32(uvria_VtJni_dispositivo,GetStringUTFChars,0x2a4);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Jni_dispositivo *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_Jni_dispositivo *,void *,void *,...);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern void uvria_UTF8ToUnicode(uvria_letra *destino,const char *origem,uint32_t cabe);

/* _ZN17CXGSAndroidDevice11GetDeviceIDEPwj @003c0d6c : o código original libera as referências locais, mas não chama ReleaseStringUTFChars. */
bool uvria_CXGSAndroidDevice_GetDeviceID(uvria_letra *destino,uint32_t capacidade)
{
    uvria_Jni_dispositivo *jni=uvria_AndroidApp_GetJNI();
    if(!jni) return false;
    void *classe=uvria_AndroidApp_FindJavaClass("DeviceManager");
    void *metodo=jni->vt->GetStaticMethodID(jni,classe,"GetDeviceID","()Ljava/lang/String;");
    void *texto=uvria__JNIEnv_CallStaticObjectMethod(jni,classe,metodo);
    jni->vt->DeleteLocalRef(jni,classe);
    if (!texto) return false;
    const char *utf8=jni->vt->GetStringUTFChars(jni,texto,NULL);
    uvria_UTF8ToUnicode(destino,utf8,capacidade);
    jni->vt->DeleteLocalRef(jni,texto);
    return true;
}
