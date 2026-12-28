/* Capacidades de CPU consultadas nas APIs da plataforma. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(android_getCpuFamily) extern int uvria_android_getCpuFamily(void);
UVRIA_JOGO(android_getCpuFeatures) extern uint64_t uvria_android_getCpuFeatures(void);
/* _Z27AndroidApp_GetNEONAvailablev @003c0964
*/
bool uvria_AndroidApp_GetNEONAvailable(void)
{
    int familia=uvria_android_getCpuFamily();
    if(familia!=1&&familia!=4)return false;return (uvria_android_getCpuFeatures()&4u)!=0;
}
typedef struct uvria_Environ_jni uvria_Environ_jni;
typedef struct uvria_Maquina_jni uvria_Maquina_jni;
typedef struct { int versao;const char *nome;void *grupo; } uvria_Thread_jni;
typedef struct { void (*reserva[4])(void);int (*anexa)(uvria_Maquina_jni *,uvria_Environ_jni **,const uvria_Thread_jni *); } uvria_VT_maquina;
typedef struct { void (*reserva[219])(void);int (*maquina)(uvria_Environ_jni *,uvria_Maquina_jni **); } uvria_VT_env;
struct uvria_Environ_jni { const uvria_VT_env *vt; };
struct uvria_Maquina_jni { const uvria_VT_maquina *vt; };
typedef struct { uvria_Maquina_jni *maquina;void *atividade; } uvria_Processo_jni;
UVRIA_JOGO(dado_009324e0) extern uvria_Processo_jni uvria_processo_jni;
/* _Z19AndroidApp_SetupJNIP7_JNIEnvP8_jobject @003c0720 */
void uvria_AndroidApp_SetupJNI(uvria_Environ_jni *ambiente,void *atividade)
{
    ambiente->vt->maquina(ambiente,&uvria_processo_jni.maquina);uvria_processo_jni.atividade=atividade;
}
/* _Z17AndroidApp_GetJNIv @003c0758
*/
uvria_Environ_jni *uvria_AndroidApp_GetJNI(void)
{
    uvria_Thread_jni dados={0x10006,"NativeThread",NULL};uvria_Environ_jni *ambiente=NULL;
    if(uvria_processo_jni.maquina->vt->anexa(uvria_processo_jni.maquina,&ambiente,&dados))return NULL;return ambiente;
}
