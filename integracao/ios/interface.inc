#include "som.h"
typedef struct Obj { int tipo; char *txt; int tam; uint8_t *dados; } Obj;          /* 1 classe, 2 objeto, 3 texto, 4 bytes, 5 inteiros */
typedef struct { char *classe, *nome, *sig; } Metodo;
static Obj *novo_obj(int t, const char *s) { Obj *o = calloc(1, sizeof *o); o->tipo = t; o->txt = s ? strdup(s) : NULL; return o; }
static struct JNINativeInterface tab_env; static const struct JNINativeInterface *env_ = &tab_env;
static struct JNIInvokeInterface tab_vm; static const struct JNIInvokeInterface *vm_ = &tab_vm;
static void (*nat_expansao)(void *, void *, void *);
static struct { const char *nome, *valor; } textos[] = {
    {"GetPackageName", UVRIA_BUNDLE}, {"GetApplicationID", UVRIA_BUNDLE}, {"GetApplicationName", UVRIA_APP},
    {"GetVersionNumber", "2.09"}, {"GetLanguage", "en"}, {"GetDefaultLanguageISO3", "eng"}, {"GetCountryCode", "GB"}, {"GetCountryCodeFromStore", "GB"},
    {"GetMake", UVRIA_RESPONSAVEL}, {"GetModel", "iPhone"}, {"GetDeviceName", "iPhone"}, {"GetDeviceNameForDisplay", "iPhone"},
    {"GetDeviceID", "uvria0000000001"}, {"GetCurrencyCode", "GBP"}, {"GetGamerID", ""}, {NULL, NULL}};
static struct { const char *nome; long valor; } numeros[] = {
    {"HaveStoragePermission", 1}, {"CheckStoragePermission", 1}, {"CheckSpaceForDownload", 1}, {"IsActivityVisible", 1}, {"GetCPUCores", 4},
    {"GetNumCores", 4}, {"GetVersionCode", 60}, {"GetTotalMemory", 3000}, {"GetAvailableMemory", 2000}, {"GetMemoryClass", 512},
    {"SDK_INT", 28}, {"GetSDKVersion", 28}, {"GetViewportWidth", 1280}, {"GetViewportHeight", 720}, {NULL, 0}};
static int opcoes[4096]; static int8_t opcao_ok[4096];                       /* FTTGraphicsOptions guarda isto num mapa */
static Obj *perfil(const char *nome, Obj *grava) {   /* BP3: UvriaCofre.lerPerfil/gravarPerfil, aqui em claro na pasta do save */
    char c[1100]; snprintf(c, sizeof c, "%s/uvria_%s", pasta_save, strncmp(nome, "DOCS:", 5) ? nome : nome + 5);
    FILE *f = fopen(c, grava ? "wb" : "rb"); if (!f) return NULL;
    if (grava) { fwrite(grava->dados, 1, grava->tam, f); fclose(f); return grava; }
    Obj *o = novo_obj(4, NULL); fseek(f, 0, SEEK_END); o->tam = ftell(f); rewind(f); o->dados = malloc(o->tam + 1);
    if (fread(o->dados, 1, o->tam, f) != (size_t)o->tam) o->tam = 0;
    fclose(f); return o;
}
static int com_extensao(const char *ext, int qual, char *sai) {   /* FileManager: conta os arquivos da pasta do save, em ordem de nome, e copia o nome do pedido */
    struct dirent **l; int n = scandir(pasta_save, &l, NULL, alphasort), k = 0; size_t e = strlen(ext);
    for (int i = 0; i < n; i++) { size_t t = strlen(l[i]->d_name); if (t > e && !strcmp(l[i]->d_name + t - e, ext) && k++ == qual && sai) snprintf(sai, 300, "%s", l[i]->d_name); free(l[i]); }
    if (n >= 0) free(l);
    return k; }
static jlong responde(Metodo *m, va_list *v, const jvalue *a) {   /* argumentos em v (…, V) ou em a (A) */
#define PEGA_ARG(campo, tipo) (a ? (tipo)a[ni].campo : va_arg(*v, tipo))
    const char *ret = strchr(m->sig, ')'); ret = ret ? ret + 1 : m->sig;
    if (!strcmp(m->nome, "SetExpansionLocation")) { nat_expansao(&env_, NULL, novo_obj(3, caminho_obb)); return 1; }
    char txt[600] = ""; long in[12] = {0}; int ni = 0; size_t nt = 0;
    if (v || a) for (const char *q = strchr(m->sig, '(') + 1; *q && *q != ')' && ni < 12; q++) {
        if (*q == 'L') { Obj *o = PEGA_ARG(l, Obj *); nt += snprintf(txt + nt, sizeof txt - nt, "\"%.120s\" ", o && o->txt ? o->txt : "-"); q = strchr(q, ';'); in[ni++] = (long)(intptr_t)o; }
        else if (*q == '[') { Obj *o = PEGA_ARG(l, Obj *); nt += snprintf(txt + nt, sizeof txt - nt, "[%d] ", o ? (int)o->tam : -1); q++; if (*q == 'L') q = strchr(q, ';'); in[ni++] = (long)(intptr_t)o; }
        else if (*q == 'D' || *q == 'F') { double x = a ? (*q == 'D' ? a[ni].d : a[ni].f) : va_arg(*v, double); nt += snprintf(txt + nt, sizeof txt - nt, "%g ", x); in[ni++] = 0; }
        else if (*q == 'J') { long long x = PEGA_ARG(j, long long); nt += snprintf(txt + nt, sizeof txt - nt, "%lld ", x); in[ni++] = x; }
        else { int x = a ? (*q == 'Z' || *q == 'B' ? a[ni].b : a[ni].i) : va_arg(*v, int); nt += snprintf(txt + nt, sizeof txt - nt, "%d ", x); in[ni++] = x; }
        if (nt >= sizeof txt) break;
    }
    REG("java %s.%s%s %s\n", m->classe, m->nome, m->sig, txt);
    if (!strcmp(m->nome, "lerPerfil")) return (intptr_t)perfil(((Obj *)in[0])->txt, NULL);
    if (!strcmp(m->nome, "gravarPerfil")) return perfil(((Obj *)in[0])->txt, (Obj *)in[1]) != NULL;
    if ((v || a) && !strcmp(m->nome, "GetFilesWithExtension")) return com_extensao(((Obj *)in[0])->txt, -1, NULL);
    if ((v || a) && !strcmp(m->nome, "GetFileNameWithExtension")) { char n[300] = ""; com_extensao(((Obj *)in[0])->txt, in[1], n); return (intptr_t)novo_obj(3, n); }
    int k = (in[0] * 64 + in[1]) & 4095;
    if (!strcmp(m->nome, "SetGraphicsOption")) { opcoes[k] = in[2]; return 0; }
    if (!strcmp(m->nome, "GetGraphicsOption")) return opcoes[k];
    if (!strcmp(m->nome, "SetOptionAvailability")) { opcao_ok[k] = in[2]; return 0; }
    if (!strcmp(m->nome, "GetOptionAvailability")) return opcao_ok[k];
    if (!strcmp(ret, "Ljava/lang/String;")) {
        for (int i = 0; textos[i].nome; i++) if (!strcmp(textos[i].nome, m->nome)) return (intptr_t)novo_obj(3, textos[i].valor);
        return (intptr_t)novo_obj(3, "");
    }
    if (*ret == 'L') return (intptr_t)novo_obj(2, m->nome);
    if (!strcmp(ret, "[I")) { Obj *o = novo_obj(5, NULL); o->tam = 4; o->dados = calloc(4, 4); return (intptr_t)o; }
    if (*ret == '[') return 0;
    for (int i = 0; numeros[i].nome; i++) if (!strcmp(numeros[i].nome, m->nome)) return numeros[i].valor;
    return 0;
}
static jclass j_FindClass(JNIEnv *e, const char *n) { (void)e; return (jclass)novo_obj(1, n); }
static jclass j_GetObjectClass(JNIEnv *e, jobject o) { (void)e; return (jclass)novo_obj(1, o ? ((Obj *)o)->txt : "?"); }
static jmethodID j_GetMethodID(JNIEnv *e, jclass c, const char *n, const char *s) { (void)e; Metodo *m = malloc(sizeof *m); m->classe = strdup(c && ((Obj *)c)->txt ? ((Obj *)c)->txt : "?"); m->nome = strdup(n); m->sig = strdup(s); return (jmethodID)m; }
static jfieldID j_GetFieldID(JNIEnv *e, jclass c, const char *n, const char *s) { return (jfieldID)j_GetMethodID(e, c, n, s); }
static jobject j_ref(JNIEnv *e, jobject o) { (void)e; return o; }
static void j_solta(JNIEnv *e, jobject o) { (void)e; (void)o; }
static jstring j_NewStringUTF(JNIEnv *e, const char *s) { (void)e; return (jstring)novo_obj(3, s ? s : ""); }
static jstring j_NewString(JNIEnv *e, const jchar *s, jsize n)  /* só o que cabe em um byte; o resto vira ? */
{
    (void)e; char t[512]; jsize i = 0;
    for (; i < n && i < 511; i++) t[i] = s[i] < 0x80 ? (char)s[i] : '?';
    t[i] = 0; return (jstring)novo_obj(3, t);
}
static const char *j_GetStringUTFChars(JNIEnv *e, jstring s, jboolean *c) { (void)e; if (c) *c = 0; return s ? ((Obj *)s)->txt : NULL; }
static void j_ReleaseStringUTFChars(JNIEnv *e, jstring s, const char *c) { (void)e; (void)s; (void)c; }
static jsize j_GetStringUTFLength(JNIEnv *e, jstring s) { (void)e; return s ? strlen(((Obj *)s)->txt) : 0; }
static jsize j_GetArrayLength(JNIEnv *e, jarray a) { (void)e; return a ? ((Obj *)a)->tam : 0; }
static jbyte *j_GetByteArrayElements(JNIEnv *e, jbyteArray a, jboolean *c) { (void)e; if (c) *c = 0; return a ? (jbyte *)((Obj *)a)->dados : NULL; }
static void j_ReleaseByteArrayElements(JNIEnv *e, jbyteArray a, jbyte *p, jint m) { (void)e; (void)a; (void)p; (void)m; }
static void j_GetByteArrayRegion(JNIEnv *e, jbyteArray a, jsize i, jsize n, jbyte *p) { (void)e; if (a) memcpy(p, ((Obj *)a)->dados + i, n); }
static void j_GetIntArrayRegion(JNIEnv *e, jintArray a, jsize i, jsize n, jint *p) { (void)e; if (a) memcpy(p, ((Obj *)a)->dados + i * 4, n * 4); }
static jbyteArray j_NewByteArray(JNIEnv *e, jsize n) { (void)e; Obj *o = novo_obj(4, NULL); o->tam = n; o->dados = calloc(1, n + 1); return (jbyteArray)o; }
static void j_SetByteArrayRegion(JNIEnv *e, jbyteArray a, jsize i, jsize n, const jbyte *p) { (void)e; memcpy(((Obj *)a)->dados + i, p, n); }
static jboolean j_ExceptionCheck(JNIEnv *e) { (void)e; return 0; }
static jthrowable j_ExceptionOccurred(JNIEnv *e) { (void)e; return NULL; }
static void j_nada(JNIEnv *e) { (void)e; }
static jlong j_chama(JNIEnv *e, void *o, jmethodID m, ...) { (void)e; (void)o; return responde((Metodo *)m, NULL, NULL); }
static jlong j_chamaV(JNIEnv *e, void *o, jmethodID m, va_list a) { (void)e; (void)o; va_list b; va_copy(b, a); jlong r = responde((Metodo *)m, &b, NULL); va_end(b); return r; }
static jlong j_chamaA(JNIEnv *e, void *o, jmethodID m, const jvalue *a) { (void)e; (void)o; return responde((Metodo *)m, NULL, a); }
static jobject j_NewObjectA(JNIEnv *e, jclass c, jmethodID m, const jvalue *a) { (void)e; responde((Metodo *)m, NULL, a); return (jobject)novo_obj(2, c ? ((Obj *)c)->txt : "?"); }
static jint j_PushLocalFrame(JNIEnv *e, jint n) { (void)e; (void)n; return 0; }
static jboolean j_IsInstanceOf(JNIEnv *e, jobject o, jclass c) { (void)e; (void)o; (void)c; return 0; }
static jfloatArray j_NewFloatArray(JNIEnv *e, jsize n) { (void)e; Obj *o = novo_obj(6, NULL); o->tam = n; o->dados = calloc(n + 1, 4); return (jfloatArray)o; }
static jint j_RegisterNatives(JNIEnv *e, jclass c, const JNINativeMethod *t, jint n) { (void)e; for (int i = 0; i < n; i++) REG("nativo %s.%s%s\n", ((Obj *)c)->txt, t[i].name, t[i].signature); return 0; }
static jobject j_NewDirectByteBuffer(JNIEnv *e, void *p, jlong n) { (void)e; Obj *o = novo_obj(4, NULL); o->tam = n; o->dados = p; return (jobject)o; }
static PCS jdouble j_chamaD(JNIEnv *e, void *o, jmethodID m, ...) { (void)e; (void)o; responde((Metodo *)m, NULL, NULL); return 0; }
static PCS jfloat j_chamaF(JNIEnv *e, void *o, jmethodID m, ...) { (void)e; (void)o; responde((Metodo *)m, NULL, NULL); return 0; }
static jobject j_GetStaticObjectField(JNIEnv *e, jclass c, jfieldID f) { (void)e; (void)c; Metodo *m = (Metodo *)f; REG("java campo %s.%s %s\n", m->classe, m->nome, m->sig); return (jobject)novo_obj(!strcmp(m->sig, "Ljava/lang/String;") ? 3 : 2, !strcmp(m->sig, "Ljava/lang/String;") ? "9" : m->nome); }
static jlong j_CampoInt(JNIEnv *e, jclass c, jfieldID f) { (void)e; (void)c; Metodo *m = (Metodo *)f; Metodo k = *m; char s[80]; snprintf(s, sizeof s, ")%s", m->sig); k.sig = s; return responde(&k, NULL, NULL); }
static jint j_GetJavaVM(JNIEnv *e, JavaVM **v) { (void)e; *v = (JavaVM *)&vm_; return 0; }
static jint j_GetVersion(JNIEnv *e) { (void)e; return 0x10006; }
static jint v_anexa(JavaVM *v, JNIEnv **e, void *a) { (void)v; (void)a; *e = (JNIEnv *)&env_; return 0; }
static jint v_env(JavaVM *v, void **e, jint n) { (void)v; (void)n; *e = &env_; return 0; }
static jint v_solta(JavaVM *v) { (void)v; return 0; }
#define JF(n) static void jf##n(void) { uvria_log("Chamada indisponível %d",0x##n); abort(); }
#define JL(h) JF(h##0) JF(h##1) JF(h##2) JF(h##3) JF(h##4) JF(h##5) JF(h##6) JF(h##7) JF(h##8) JF(h##9) JF(h##a) JF(h##b) JF(h##c) JF(h##d) JF(h##e) JF(h##f)
JL(0) JL(1) JL(2) JL(3) JL(4) JL(5) JL(6) JL(7) JL(8) JL(9) JL(a) JL(b) JL(c) JL(d) JL(e)
#undef JL
#define JL(h) jf##h##0, jf##h##1, jf##h##2, jf##h##3, jf##h##4, jf##h##5, jf##h##6, jf##h##7, jf##h##8, jf##h##9, jf##h##a, jf##h##b, jf##h##c, jf##h##d, jf##h##e, jf##h##f
static void (*const jni_falta[])(void) = {JL(0), JL(1), JL(2), JL(3), JL(4), JL(5), JL(6), JL(7), JL(8), JL(9), JL(a), JL(b), JL(c), JL(d), JL(e)};
static void prepara_java(void) {
    void **t = (void **)&tab_env; for (size_t i = 0; i < sizeof tab_env / sizeof *t; i++) t[i] = jni_falta[i];
#define P(n, f) *(void **)&tab_env.n = (void *)(f)
    P(GetVersion, j_GetVersion); P(FindClass, j_FindClass); P(GetObjectClass, j_GetObjectClass); P(GetMethodID, j_GetMethodID); P(GetStaticMethodID, j_GetMethodID);
    P(GetFieldID, j_GetFieldID); P(GetStaticFieldID, j_GetFieldID); P(NewGlobalRef, j_ref); P(NewLocalRef, j_ref); P(DeleteGlobalRef, j_solta); P(DeleteLocalRef, j_solta);
    P(NewStringUTF, j_NewStringUTF); P(NewString, j_NewString); P(GetStringUTFChars, j_GetStringUTFChars); P(ReleaseStringUTFChars, j_ReleaseStringUTFChars); P(GetStringUTFLength, j_GetStringUTFLength);
    P(GetArrayLength, j_GetArrayLength); P(GetByteArrayElements, j_GetByteArrayElements); P(ReleaseByteArrayElements, j_ReleaseByteArrayElements);
    P(GetIntArrayElements, j_GetByteArrayElements); P(ReleaseIntArrayElements, j_ReleaseByteArrayElements);
    P(GetByteArrayRegion, j_GetByteArrayRegion); P(NewByteArray, j_NewByteArray); P(GetIntArrayRegion, j_GetIntArrayRegion); P(NewDirectByteBuffer, j_NewDirectByteBuffer); P(SetByteArrayRegion, j_SetByteArrayRegion);
    P(ExceptionCheck, j_ExceptionCheck); P(ExceptionOccurred, j_ExceptionOccurred); P(ExceptionClear, j_nada); P(ExceptionDescribe, j_nada); P(GetJavaVM, j_GetJavaVM);
    P(GetStaticObjectField, j_GetStaticObjectField); P(GetObjectField, j_GetStaticObjectField); P(GetStaticIntField, j_CampoInt); P(GetIntField, j_CampoInt); P(GetStaticBooleanField, j_CampoInt);
#define C3(T) P(Call##T##Method, j_chama); P(Call##T##MethodV, j_chamaV); P(Call##T##MethodA, j_chamaA); P(CallStatic##T##Method, j_chama); P(CallStatic##T##MethodV, j_chamaV); P(CallStatic##T##MethodA, j_chamaA)
    C3(Object); C3(Boolean); C3(Byte); C3(Char); C3(Short); C3(Int); C3(Long); C3(Void);
    P(CallDoubleMethod, j_chamaD); P(CallDoubleMethodV, j_chamaD); P(CallStaticDoubleMethod, j_chamaD); P(CallStaticDoubleMethodV, j_chamaD);
    P(CallFloatMethod, j_chamaF); P(CallFloatMethodV, j_chamaF); P(CallStaticFloatMethod, j_chamaF); P(CallStaticFloatMethodV, j_chamaF);
    P(PushLocalFrame, j_PushLocalFrame); P(PopLocalFrame, j_ref); P(NewObjectA, j_NewObjectA); P(IsInstanceOf, j_IsInstanceOf); P(NewFloatArray, j_NewFloatArray);
    P(GetFloatArrayRegion, j_GetIntArrayRegion); P(RegisterNatives, j_RegisterNatives);
    void **v = (void **)&tab_vm; for (size_t i = 0; i < sizeof tab_vm / sizeof *v; i++) v[i] = jni_falta[i];
    *(void **)&tab_vm.AttachCurrentThread = v_anexa; *(void **)&tab_vm.AttachCurrentThreadAsDaemon = v_anexa; *(void **)&tab_vm.GetEnv = v_env; *(void **)&tab_vm.DetachCurrentThread = v_solta;
}
