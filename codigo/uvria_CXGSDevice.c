#include "uvria__JNIEnv.h"
UVRIA_JOGO(_ZN17CXGSAndroidDevice11GetDeviceIDEPwj) extern bool uvria_CXGSAndroidDevice_GetDeviceID(uvria_letra *,unsigned);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIEnv *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv19CallStaticIntMethodEP7_jclassP10_jmethodIDz) extern int uvria__JNIEnv_CallStaticIntMethod(uvria_JNIEnv *,void *,void *,...);

/* _ZN10CXGSDevice11GetDeviceIDEPwjb @003acdbc */
bool uvria_CXGSDevice_GetDeviceID(uvria_letra *destino,unsigned tamanho,bool opcao)
{
    (void)opcao; return uvria_CXGSAndroidDevice_GetDeviceID(destino,tamanho);
}

/* _ZN10CXGSDevice15GetCPUCoreCountEv @003c0fd0 */
int uvria_CXGSDevice_GetCPUCoreCount(void)
{
    uvria_JNIEnv *env=uvria_AndroidApp_GetJNI(); if(!env) return 1;
    void *c=uvria_AndroidApp_FindJavaClass("DeviceManager"); void *m=env->vt->GetStaticMethodID(env,c,"GetCPUCores","()I");
    int total=uvria__JNIEnv_CallStaticIntMethod(env,c,m); env->vt->DeleteLocalRef(env,c); return total;
}


