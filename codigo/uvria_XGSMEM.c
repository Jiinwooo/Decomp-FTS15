/* Consulta o espaço livre informado pelo dispositivo. */
#include "uvria__JNIEnv.h"
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIEnv *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv19CallStaticIntMethodEP7_jclassP10_jmethodIDz) extern int uvria__JNIEnv_CallStaticIntMethod(uvria_JNIEnv *,void *,void *,...);
/* _Z28XGSMEM_PlatformFreeDiskSpacev @003c337c
*/
int uvria_XGSMEM_PlatformFreeDiskSpace(void)
{
    uvria_JNIEnv *jni=uvria_AndroidApp_GetJNI();void *cls=uvria_AndroidApp_FindJavaClass("DeviceManager");
    void *id=jni->vt->GetStaticMethodID(jni,cls,"GetAvailableMemory","()I");
    uint32_t n=(uint32_t)uvria__JNIEnv_CallStaticIntMethod(jni,cls,id);jni->vt->DeleteLocalRef(jni,cls);return (int32_t)(n-100u);
}
