/* Ponte para os métodos estáticos da VM; a lista variável segue a ABI nativa. */
#include "uvria__JNIEnv.h"
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIEnv *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_JNIEnv *,void *,void *,...);
/* FUN_00255fac @00245fac : fecha a atividade após o aviso de falta de espaço. */
int uvria__JNIEnv_EncerrarAtividade(void)
{
    uvria_JNIEnv *env=uvria_AndroidApp_GetJNI();
    if(env){
        void *classe=uvria_AndroidApp_FindJavaClass("MainActivity");
        void *metodo=env->vt->GetStaticMethodID(env,classe,"TerminateApp","()V");
        uvria__JNIEnv_CallStaticVoidMethod(env,classe,metodo); env->vt->DeleteLocalRef(env,classe);
    }
    return 0;
}


/* _ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz @0018b368 */
void * uvria__JNIEnv_CallStaticObjectMethod(uvria_JNIEnv *env,void *classe,void *metodo,...)
{
    va_list args; va_start(args,metodo);
    void * resultado=env->vt->CallStaticObjectMethodV(env,classe,metodo,args);
    va_end(args); return resultado;
}

/* _ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz @0018eec0 */
void uvria__JNIEnv_CallStaticVoidMethod(uvria_JNIEnv *env,void *classe,void *metodo,...)
{
    va_list args; va_start(args,metodo);
    env->vt->CallStaticVoidMethodV(env,classe,metodo,args);
    va_end(args);
}

/* _ZN7_JNIEnv19CallStaticIntMethodEP7_jclassP10_jmethodIDz @0023eba0 */
int32_t uvria__JNIEnv_CallStaticIntMethod(uvria_JNIEnv *env,void *classe,void *metodo,...)
{
    va_list args; va_start(args,metodo);
    int32_t resultado=env->vt->CallStaticIntMethodV(env,classe,metodo,args);
    va_end(args); return resultado;
}

/* _ZN7_JNIEnv23CallStaticBooleanMethodEP7_jclassP10_jmethodIDz @00245f78 */
uint8_t uvria__JNIEnv_CallStaticBooleanMethod(uvria_JNIEnv *env,void *classe,void *metodo,...)
{
    va_list args; va_start(args,metodo);
    uint8_t resultado=env->vt->CallStaticBooleanMethodV(env,classe,metodo,args);
    va_end(args); return resultado;
}

/* _ZN7_JNIEnv21CallStaticFloatMethodEP7_jclassP10_jmethodIDz @0039f298 */
float uvria__JNIEnv_CallStaticFloatMethod(uvria_JNIEnv *env,void *classe,void *metodo,...)
{
    va_list args; va_start(args,metodo);
    float resultado=env->vt->CallStaticFloatMethodV(env,classe,metodo,args);
    va_end(args); return resultado;
}

/* _ZN7_JNIEnv20CallStaticLongMethodEP7_jclassP10_jmethodIDz @003b69b4 */
int64_t uvria__JNIEnv_CallStaticLongMethod(uvria_JNIEnv *env,void *classe,void *metodo,...)
{
    va_list args; va_start(args,metodo);
    int64_t resultado=env->vt->CallStaticLongMethodV(env,classe,metodo,args);
    va_end(args); return resultado;
}


