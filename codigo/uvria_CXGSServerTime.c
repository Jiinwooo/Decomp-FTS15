/* Data do servidor, sincronização pelo relógio monotônico Android e calendário UTC. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Jni_servidor uvria_Jni_servidor;
typedef struct {
    void *ate_soltar[23];
    void (*soltar_local)(uvria_Jni_servidor *, void *);
    void *ate_metodo[89];
    void *(*metodo_estatico)(uvria_Jni_servidor *, void *, const char *nome, const char *assinatura);
} uvria_VtJni_servidor;
struct uvria_Jni_servidor { const uvria_VtJni_servidor *vt; };
UVRIA_LAYOUT32(uvria_VtJni_servidor, metodo_estatico, 0x1c4);
UVRIA_JOGO(_ZN14CXGSServerTime16s_bServerTimeSetE) extern uint8_t uvria_CXGSServerTime_s_bServerTimeSet;
UVRIA_JOGO(_ZN14CXGSServerTime20s_iServerTimeSecondsE) extern int64_t uvria_CXGSServerTime_s_iServerTimeSeconds;
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Jni_servidor *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticLongMethodEP7_jclassP10_jmethodIDz) extern int64_t uvria__JNIEnv_CallStaticLongMethod(uvria_Jni_servidor *, void *classe, void *metodo, ...);

static int32_t decorrido_android(void)
{
    uvria_Jni_servidor *jni = uvria_AndroidApp_GetJNI();
    void *classe = uvria_AndroidApp_FindJavaClass("DeviceManager");
    void *metodo = jni->vt->metodo_estatico(jni, classe, "GetElapsedRealtime", "()J");
    int32_t segundos = (int32_t)uvria__JNIEnv_CallStaticLongMethod(jni, classe, metodo);
    jni->vt->soltar_local(jni, classe);
    return segundos;
}

/* _ZN14CXGSServerTime16GetServerTimeSetEi @003b7014
*/
bool uvria_CXGSServerTime_GetServerTimeSet(int32_t minutos)
{
    if (minutos && uvria_CXGSServerTime_s_bServerTimeSet) {
        int32_t agora = decorrido_android();
        int64_t idade = (int64_t)((uint64_t)(int64_t)agora - (uint64_t)uvria_CXGSServerTime_s_iServerTimeSeconds);
        int32_t limite = (int32_t)((uint32_t)minutos * 60u);
        if (idade >= limite) uvria_CXGSServerTime_s_bServerTimeSet = 0;
    }
    return uvria_CXGSServerTime_s_bServerTimeSet != 0;
}
