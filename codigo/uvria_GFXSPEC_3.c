/* Escolha das qualidades gráficas pelo tipo de aparelho. */
#include "uvria_fts15_tipos.h"
#include "uvria_CXmlUtil.h"
#pragma STDC FP_CONTRACT OFF
typedef struct {
    float qualidade_vertices, qualidade_mapa;           /* no arquivo: fLODMultGame e fLODMultNIS */
    float escala_largura, escala_altura;                /* da tela desenhada, 1 = inteira */
    int32_t atlas_largura, atlas_altura, formato_uniforme, tamanho_uniforme;
    uint8_t sombras, sombras_estadio, estadio_no_jogo, torcida_animada, sem_reducoes, foco, brilho, nevoa;   /* 0x20 */
} uvria_Especificacao_3;
UVRIA_LAYOUT_FIXO(uvria_Especificacao_3, sombras, 0x20);
UVRIA_TAMANHO_FIXO(uvria_Especificacao_3, 0x28);
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_Especificacao_3 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(GFXSPEC_tSpecification_iPhone3GS) extern uvria_Especificacao_3 uvria_GFXSPEC_iPhone3GS;
UVRIA_JOGO(GFXSPEC_tSpecification_iPhone4) extern uvria_Especificacao_3 uvria_GFXSPEC_iPhone4;
UVRIA_JOGO(GFXSPEC_tSpecification_iPhone4S) extern uvria_Especificacao_3 uvria_GFXSPEC_iPhone4S;
UVRIA_JOGO(GFXSPEC_tSpecification_iPhone5) extern uvria_Especificacao_3 uvria_GFXSPEC_iPhone5;
UVRIA_JOGO(GFXSPEC_tSpecification_iPhone6) extern uvria_Especificacao_3 uvria_GFXSPEC_iPhone6;
UVRIA_JOGO(GFXSPEC_tSpecification_iPad1_iPod4) extern uvria_Especificacao_3 uvria_GFXSPEC_iPad1_iPod4;
UVRIA_JOGO(GFXSPEC_tSpecification_iPad2) extern uvria_Especificacao_3 uvria_GFXSPEC_iPad2;
UVRIA_JOGO(GFXSPEC_tSpecification_Android) extern uvria_Especificacao_3 uvria_GFXSPEC_Android;
UVRIA_JOGO(GFXSPEC_tSpecification_PC) extern uvria_Especificacao_3 uvria_GFXSPEC_PC;
UVRIA_JOGO(GFXSPEC_tSpecification_WindowsPhone) extern uvria_Especificacao_3 uvria_GFXSPEC_WindowsPhone;
UVRIA_JOGO(_Z19SYS_GetHardwareTypev) extern int uvria_SYS_GetHardwareType(void);
UVRIA_JOGO(_Z32XGSGraphics_Android_GetRTTRatingv) extern uint8_t uvria_XGSGraphics_Android_GetRTTRating(void);
UVRIA_JOGO(_Z41XGSGraphics_Android_GetMapBufferSupportedv) extern uint8_t uvria_XGSGraphics_Android_GetMapBufferSupported(void);
UVRIA_JOGO(_Z41XGSGraphics_Android_GetDynamicVertexLevelv) extern int32_t uvria_XGSGraphics_Android_GetDynamicVertexLevel(void);
UVRIA_JOGO(_ZN10CDownloads20OverrideGraphicsSpecEv) extern void uvria_CDownloads_OverrideGraphicsSpec(void);

static uvria_Especificacao_3 *do_aparelho(int32_t aparelho)
{
    switch (aparelho) {
    case 0: case 7: return &uvria_GFXSPEC_iPhone3GS;
    case 1: return &uvria_GFXSPEC_iPhone4;
    case 2: case 9: return &uvria_GFXSPEC_iPhone4S;
    case 3: case 4: return &uvria_GFXSPEC_iPhone5;
    case 5: case 6: return &uvria_GFXSPEC_iPhone6;
    case 8: case 10: return &uvria_GFXSPEC_iPad1_iPod4;
    case 19: return &uvria_GFXSPEC_Android;
    case 20: return &uvria_GFXSPEC_PC;
    case 21: return &uvria_GFXSPEC_WindowsPhone;
    default: return &uvria_GFXSPEC_iPad2;
    }
}
static void qualidade_android(float vertices, float mapa)
{
    uvria_GFXSPEC_Android.qualidade_vertices = vertices;
    uvria_GFXSPEC_Android.qualidade_mapa = mapa;
}

/* _Z24GFXSPEC_InitGraphicsSpecv @0018a758
*/
void uvria_GFXSPEC_InitGraphicsSpec(void)
{
    uvria_GFXSPEC_pSpecification = do_aparelho(uvria_SYS_GetHardwareType());
    if (!uvria_XGSGraphics_Android_GetRTTRating()) uvria_GFXSPEC_pSpecification->sombras = 0;
    bool mapeia = uvria_XGSGraphics_Android_GetMapBufferSupported() != 0;
    if (uvria_XGSGraphics_Android_GetDynamicVertexLevel() < 1) {
        if (mapeia) qualidade_android(3.0f, 1.5f); else qualidade_android(4.3f, 3.0f);
    } else if (uvria_XGSGraphics_Android_GetDynamicVertexLevel() < 2) {
        if (mapeia) qualidade_android(1.8f, 1.2f); else qualidade_android(2.3f, 2.0f);
    }
    uvria_CDownloads_OverrideGraphicsSpec();
}

typedef struct uvria_Jni_dispositivo uvria_Jni_dispositivo;
typedef struct {
    void *reservados_0[23]; void (*DeleteLocalRef)(uvria_Jni_dispositivo *, void *);
    void *reservados_18[89]; void *(*GetStaticMethodID)(uvria_Jni_dispositivo *, void *, const char *, const char *);
    void *reservados_72[55]; const char *(*GetStringUTFChars)(uvria_Jni_dispositivo *, void *, uint8_t *copia);
} uvria_VtJni_dispositivo;
struct uvria_Jni_dispositivo { const uvria_VtJni_dispositivo *vt; };
UVRIA_LAYOUT32(uvria_VtJni_dispositivo, GetStringUTFChars, 0x2a4);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Jni_dispositivo *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_Jni_dispositivo *, void *, void *, ...);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode13GetFirstChildEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetFirstChild(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode14GetNextSiblingEPKc) extern uvria_CXGSXmlReaderNode uvria_CXGSXmlReaderNode_GetNextSibling(const uvria_CXGSXmlReaderNode *este, const char *nome);
UVRIA_JOGO(_ZNK17CXGSXmlReaderNode7IsValidEv) extern bool uvria_CXGSXmlReaderNode_IsValid(const uvria_CXGSXmlReaderNode *este);
UVRIA_JOGO(_ZN8CXmlUtil7GetTextE17CXGSXmlReaderNode) extern const char *uvria_CXmlUtil_GetText(uvria_CXGSXmlReaderNode no);

static const char *pergunta_ao_java(uvria_Jni_dispositivo *jni, void *classe, const char *metodo)
{
    void *qual = jni->vt->GetStaticMethodID(jni, classe, metodo, "()Ljava/lang/String;");
    return jni->vt->GetStringUTFChars(jni, uvria__JNIEnv_CallStaticObjectMethod(jni, classe, qual), 0);
}
static bool le_numero(const uvria_CXGSXmlReaderNode *grupo, const char *campo, int32_t *valor)
{
    uvria_CXGSXmlReaderNode no = uvria_CXGSXmlReaderNode_GetFirstChild(grupo, campo);
    if (!uvria_CXGSXmlReaderNode_IsValid(&no)) return false;
    const char *texto = uvria_CXmlUtil_GetText(no);
    if (!texto) return false;
    *valor = atoi(texto);
    return true;
}
static void le_porcento(const uvria_CXGSXmlReaderNode *grupo, const char *campo, float *onde)
{
    int32_t valor;
    if (le_numero(grupo, campo, &valor)) *onde = (float)valor * 0.01f;
}
static void le_escolha(const uvria_CXGSXmlReaderNode *grupo, const char *campo, int32_t *onde, int32_t se_zero, int32_t se_nao)
{
    int32_t valor;
    if (le_numero(grupo, campo, &valor)) *onde = valor ? se_nao : se_zero;
}
static void le_chave(const uvria_CXGSXmlReaderNode *grupo, const char *campo, uint8_t *onde)
{
    int32_t valor;
    if (le_numero(grupo, campo, &valor)) *onde = valor != 0;
}
static bool serve_ao_aparelho(const uvria_CXGSXmlReaderNode *grupo, const char *tipo, const char *tipo_e_sistema)
{
    uvria_CXGSXmlReaderNode modelo = uvria_CXGSXmlReaderNode_GetFirstChild(grupo, "Model");
    while (uvria_CXGSXmlReaderNode_IsValid(&modelo)) {
        const char *nome = uvria_CXmlUtil_GetText(modelo);
        if (nome && (!strcmp(nome, tipo) || !strcmp(nome, tipo_e_sistema))) return true;
        modelo = uvria_CXGSXmlReaderNode_GetNextSibling(&modelo, "Model");
    }
    return false;
}
static void aplica(const uvria_CXGSXmlReaderNode *grupo)
{
    le_porcento(grupo, "fLODMultGame", &uvria_GFXSPEC_pSpecification->qualidade_vertices);
    le_porcento(grupo, "fLODMultNIS", &uvria_GFXSPEC_pSpecification->qualidade_mapa);
    le_porcento(grupo, "fRTTScaleFactorX", &uvria_GFXSPEC_pSpecification->escala_largura);
    le_porcento(grupo, "fRTTScaleFactorY", &uvria_GFXSPEC_pSpecification->escala_altura);
    le_escolha(grupo, "iAtlasWidth", &uvria_GFXSPEC_pSpecification->atlas_largura, 128, 256);
    le_escolha(grupo, "iAtlasHeight", &uvria_GFXSPEC_pSpecification->atlas_altura, 128, 256);
    le_escolha(grupo, "iKitTexFormat", &uvria_GFXSPEC_pSpecification->formato_uniforme, 2, 3);
    le_escolha(grupo, "iKitDims", &uvria_GFXSPEC_pSpecification->tamanho_uniforme, 256, 512);
    le_chave(grupo, "bSoftShadows", &uvria_GFXSPEC_pSpecification->sombras);
    le_chave(grupo, "bEnvObjectShadows", &uvria_GFXSPEC_pSpecification->sombras_estadio);
    le_chave(grupo, "bGameplayStadium", &uvria_GFXSPEC_pSpecification->estadio_no_jogo);
    le_chave(grupo, "bCrowdAnimated", &uvria_GFXSPEC_pSpecification->torcida_animada);
    le_chave(grupo, "bDropTexMips", &uvria_GFXSPEC_pSpecification->sem_reducoes);
    le_chave(grupo, "bEnableDOF", &uvria_GFXSPEC_pSpecification->foco);
    le_chave(grupo, "bEnableBloom", &uvria_GFXSPEC_pSpecification->brilho);
    le_chave(grupo, "bEnableDepthFog", &uvria_GFXSPEC_pSpecification->nevoa);
}

/* _Z32GFXSPEC_UpdateGraphicsFromConfigP17CXGSXmlReaderNode @0018aa68
 * : defeito da original: os textos pedidos ao Java nunca são devolvidos.
*/
void uvria_GFXSPEC_UpdateGraphicsFromConfig(const uvria_CXGSXmlReaderNode *lista)
{
    uvria_Jni_dispositivo *jni = uvria_AndroidApp_GetJNI();
    void *classe = uvria_AndroidApp_FindJavaClass("DeviceManager");
    const char *tipo = pergunta_ao_java(jni, classe, "GetDeviceType");
    const char *tipo_e_sistema = pergunta_ao_java(jni, classe, "GetDeviceTypeAndOS");
    jni->vt->DeleteLocalRef(jni, classe);
    uvria_CXGSXmlReaderNode grupo = uvria_CXGSXmlReaderNode_GetFirstChild(lista, "Spec");
    while (uvria_CXGSXmlReaderNode_IsValid(&grupo)) {
        if (serve_ao_aparelho(&grupo, tipo, tipo_e_sistema)) {
            aplica(&grupo);
            return;
        }
        grupo = uvria_CXGSXmlReaderNode_GetNextSibling(&grupo, "Spec");
    }
}
