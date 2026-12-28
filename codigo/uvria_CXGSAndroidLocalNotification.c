/* Limpa as notificações locais na ponte Java do Android. */
#include "uvria__JNIEnv.h"
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIEnv *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_JNIEnv *,void *,void *,...);
/* _ZN28CXGSAndroidLocalNotification5ResetEv @003c09f8 */
void uvria_CXGSAndroidLocalNotification_Reset(void)
{
    uvria_JNIEnv *jni=uvria_AndroidApp_GetJNI();
    void *classe=uvria_AndroidApp_FindJavaClass("PushNotifications");
    void *metodo=jni->vt->GetStaticMethodID(jni,classe,"Reset","()V");
    uvria__JNIEnv_CallStaticVoidMethod(jni,classe,metodo);
    jni->vt->DeleteLocalRef(jni,classe);
}
