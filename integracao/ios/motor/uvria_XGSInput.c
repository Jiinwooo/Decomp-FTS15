/* Teclas, eixos e fila circular de eventos da tela. */
#include "uvria_XGSInput.h"
/* Incluído no módulo de entrada do motor. O chamador já mantém a trava.
   A fila copia coordenadas e um identificador simples. Não retém UITouch. */
enum { UVRIA_CAPACIDADE_IOS = 32 };
typedef struct {
    uvria_EventoToque eventos[UVRIA_CAPACIDADE_IOS];
    unsigned inicio, n;
} uvria_FilaIos;
static uvria_FilaIos uvria_filas_ios[2];
static unsigned uvria_lidos_ios;
static void uvria_ios_limpar(void){
    for(unsigned i=0;i<2;++i)uvria_filas_ios[i].inicio=uvria_filas_ios[i].n=0;
    uvria_lidos_ios=0;
}
static void uvria_ios_gravar(unsigned id,uvria_EventoToque ev){
    uvria_FilaIos *q=&uvria_filas_ios[id];
    if(ev.tipo==3)q->n=0; // Um cancelamento do sistema não vira um clique.
    if(q->n){
        unsigned ultimo=(q->inicio+q->n-1)%UVRIA_CAPACIDADE_IOS;
        if(q->eventos[ultimo].tipo==2 && ev.tipo!=0){
            q->eventos[ultimo]=ev; // O movimento mais recente ou a soltura tem prioridade.
            return;
        }
    }
    if(q->n==UVRIA_CAPACIDADE_IOS){
        // Mesmo se a tela travar por muitos gestos, não deixar o controle preso.
        q->n=0;
        uvria_EventoToque cancelar=ev;
        cancelar.tipo=3;
        q->eventos[q->inicio]=cancelar;
        q->n=1;
        if(ev.tipo!=0)return;
    }
    q->eventos[(q->inicio+q->n)%UVRIA_CAPACIDADE_IOS]=ev;
    ++q->n;
}
static uvria_EventoToque uvria_ios_ler(void){
    for(unsigned i=0;i<2;++i){
        uvria_FilaIos *q=&uvria_filas_ios[i];
        if(q->n && !(uvria_lidos_ios&(1u<<i))){
            uvria_lidos_ios|=1u<<i;
            uvria_EventoToque ev=q->eventos[q->inicio];
            q->inicio=(q->inicio+1)%UVRIA_CAPACIDADE_IOS;
            --q->n;
            return ev;
        }
    }
    // O motor encerra a amostragem ao receber -1. Um toque rápido ocupa duas
    // amostragens consecutivas sem atrasar o outro dedo.
    uvria_lidos_ios=0;
    return (uvria_EventoToque){.tipo=-1};
}

#include "uvria__JNIEnv.h"
#define memset __builtin_memset
UVRIA_JOGO(dado_00891ac0) extern int32_t uvria_mutexEntrada;
UVRIA_JOGO(dado_00891960) extern uvria_EstadoTeclas uvria_historicoTeclas;
UVRIA_JOGO(XGSInput_bInitialised) extern bool uvria_XGSInput_bInitialised;
UVRIA_JOGO(XGSThread_tInvalidMutex) extern int32_t uvria_XGSThread_tInvalidMutex;
UVRIA_JOGO(g_iQueueCount) extern int uvria_g_iQueueCount;
UVRIA_JOGO(g_iQueueStart) extern int uvria_g_iQueueStart;
UVRIA_JOGO(g_iQueueEnd) extern int uvria_g_iQueueEnd;
UVRIA_JOGO(g_aEventQueue) extern uvria_EventoToque uvria_g_aEventQueue[100];
UVRIA_JOGO(g_pTouchEventCallback) extern uvria_AoToque uvria_g_pTouchEventCallback;
UVRIA_JOGO(g_pTouchPadCallback) extern uvria_AoControle uvria_g_pTouchPadCallback;
UVRIA_JOGO(s_bKeyStatesPressed) extern uint8_t uvria_s_bKeyStatesPressed[343];
UVRIA_JOGO(s_bKeyStatesReleased) extern uint8_t uvria_s_bKeyStatesReleased[343];
UVRIA_JOGO(s_uKeyStates) extern uint8_t uvria_s_uKeyStates[343];
UVRIA_JOGO(s_fAxisValues) extern float uvria_s_fAxisValues[16];
UVRIA_JOGO(s_fRollerValues) extern float uvria_s_fRollerValues[5];
UVRIA_JOGO(_Z19XGSThread_LockMutexi) extern void uvria_XGSThread_LockMutex(int);
UVRIA_JOGO(_Z21XGSThread_UnlockMutexi) extern void uvria_XGSThread_UnlockMutex(int);
UVRIA_JOGO(_Z21XGSThread_CreateMutexbPKc) extern int uvria_XGSThread_CreateMutex(bool,const char *);
UVRIA_JOGO(_Z21XGSThread_DeleteMutexi) extern void uvria_XGSThread_DeleteMutex(int);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIEnv *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv19CallStaticIntMethodEP7_jclassP10_jmethodIDz) extern int uvria__JNIEnv_CallStaticIntMethod(uvria_JNIEnv *,void *,void *,...);
UVRIA_JOGO(_ZN7_JNIEnv21CallStaticFloatMethodEP7_jclassP10_jmethodIDz) extern float uvria__JNIEnv_CallStaticFloatMethod(uvria_JNIEnv *,void *,void *,...);
void uvria_XGSInput_PlatformShutdown(void);
void uvria_XGSInput_PlatformInit(void);
void uvria_XGSInput_PlatformProcess(void);
void uvria_XGSInput_ProcessJoystick(void);
static void limpa_entrada(void)
{
    memset(uvria_s_uKeyStates,0,sizeof uvria_s_uKeyStates);
    memset(uvria_s_bKeyStatesPressed,0,sizeof uvria_s_bKeyStatesPressed);
    memset(uvria_s_bKeyStatesReleased,0,sizeof uvria_s_bKeyStatesReleased);
    memset(uvria_s_fAxisValues,0,sizeof uvria_s_fAxisValues);
}

/* _Z17XGSInput_Shutdownv @0039f0f0 */
void uvria_XGSInput_Shutdown(void)
{
    uvria_XGSInput_bInitialised=false;uvria_XGSInput_PlatformShutdown();
}

/* _Z26XGSInput_PlatformLockMutexv @0039f3f0 */
void uvria_XGSInput_PlatformLockMutex(void)
{
    uvria_XGSThread_LockMutex(uvria_mutexEntrada);
}

/* _Z28XGSInput_PlatformUnlockMutexv @0039f40c */
void uvria_XGSInput_PlatformUnlockMutex(void)
{
    uvria_XGSThread_UnlockMutex(uvria_mutexEntrada);
}

/* _Z21XGSInput_PlatformInitv @0039f564 */
void uvria_XGSInput_PlatformInit(void)
{
    uvria_g_iQueueCount=0;uvria_g_iQueueStart=0;uvria_g_iQueueEnd=0;uvria_ios_limpar();
    uvria_mutexEntrada=uvria_XGSThread_CreateMutex(false,"XGSInput mutex");
}

/* _Z25XGSInput_PlatformShutdownv @0039f5cc */
void uvria_XGSInput_PlatformShutdown(void)
{
    uvria_XGSThread_DeleteMutex(uvria_mutexEntrada);
    uvria_mutexEntrada=uvria_XGSThread_tInvalidMutex;
}

/* _Z24XGSInput_PlatformProcessv @0039f604 */
void uvria_XGSInput_PlatformProcess(void)
{
    uvria_XGSInput_ProcessJoystick();
}

/* _Z13XGSInput_Initv @0039ece4 */
void uvria_XGSInput_Init(void)
{
    limpa_entrada();memset(uvria_historicoTeclas.anterior,0,sizeof uvria_historicoTeclas.anterior);
    memset(uvria_s_fRollerValues,0,sizeof uvria_s_fRollerValues);
    uvria_XGSInput_PlatformInit();uvria_XGSInput_bInitialised=true;
}

/* _Z16XGSInput_Processv @0039edb8
 * A prova normal não pressiona teclas depois da limpeza: os ramos de tecla nova são cobertos com o controle simulado ativo. */
void uvria_XGSInput_Process(void)
{
    limpa_entrada();uvria_XGSInput_PlatformProcess();
    if(uvria_g_pTouchPadCallback) uvria_g_pTouchPadCallback(&uvria_s_uKeyStates[259],&uvria_s_bKeyStatesPressed[259],&uvria_s_bKeyStatesReleased[259],uvria_s_fAxisValues);
    for(uint32_t i=0;i<uvria_historicoTeclas.quantidade;i++){
        uvria_ParTeclas p=uvria_historicoTeclas.pares[i];
        if(p.origem<343 && p.destino<343 && uvria_s_uKeyStates[p.origem]>uvria_s_uKeyStates[p.destino]) uvria_s_uKeyStates[p.destino]=uvria_s_uKeyStates[p.origem];
    }
    for(unsigned i=0;i<343;i++){
        bool ativa=uvria_s_uKeyStates[i]>=33;
        if(ativa && !uvria_historicoTeclas.anterior[i]) uvria_s_bKeyStatesPressed[i]=1;
        if(!ativa && uvria_historicoTeclas.anterior[i]) uvria_s_bKeyStatesReleased[i]=1;
        uvria_historicoTeclas.anterior[i]=ativa;
    }
}

/* _Z22XGSInput_GetTouchEventv @0039f008 */
void uvria_XGSInput_GetTouchEvent(uvria_EventoToque *saida)
{
    uvria_XGSInput_PlatformLockMutex();
    *saida=uvria_ios_ler();
    uvria_XGSInput_PlatformUnlockMutex();
}

/* _Z24XGSInput_ProcessJoystickv @0039f138 */
void uvria_XGSInput_ProcessJoystick(void)
{
    uvria_JNIEnv *env=uvria_AndroidApp_GetJNI();void *classe=uvria_AndroidApp_FindJavaClass("DeviceManager");
    void *metodo=env->vt->GetStaticMethodID(env,classe,"GetControllerButtons","()I");
    uint32_t botoes=(uint32_t)uvria__JNIEnv_CallStaticIntMethod(env,classe,metodo);
    metodo=env->vt->GetStaticMethodID(env,classe,"GetControllerAxisX","()F");
    float x=uvria__JNIEnv_CallStaticFloatMethod(env,classe,metodo);
    metodo=env->vt->GetStaticMethodID(env,classe,"GetControllerAxisY","()F");
    float y=uvria__JNIEnv_CallStaticFloatMethod(env,classe,metodo);
    env->vt->DeleteLocalRef(env,classe);
    uvria_s_uKeyStates[263]=(botoes&8u)?255:0;uvria_s_uKeyStates[264]=(botoes&16u)?255:0;
    uvria_s_uKeyStates[265]=(botoes&2u)?255:0;uvria_s_uKeyStates[266]=(botoes&1u)?255:0;
    uvria_s_uKeyStates[275]=(botoes&4096u)?255:0;uvria_s_uKeyStates[271]=(botoes&64u)?255:0;
    uvria_s_uKeyStates[273]=(botoes&128u)?255:0;uvria_s_fAxisValues[0]=x;uvria_s_fAxisValues[1]=-y;
}

/* _Z29XGSInput_AddTouchEventAndroidffi @0039f428 */
void uvria_XGSInput_AddTouchEventAndroid(float x,float y,int acao)
{
    if((unsigned)acao>7u)return;
    uvria_XGSThread_LockMutex(uvria_mutexEntrada);
    int id=acao>>2,tipo=acao&3;
    uvria_EventoToque ev={.tipo=tipo,.x=x,.y=y,.contatos=1,.reservado_10=id+1,.acao=tipo==1?3:tipo==2?1:0};
    if(uvria_g_pTouchEventCallback)uvria_g_pTouchEventCallback(&ev);
    uvria_ios_gravar(id,ev);
    uvria_XGSThread_UnlockMutex(uvria_mutexEntrada);
}
