/* Tela inicial e retomada do download pelo Android. */
#include "uvria_CFESTitle.h"

UVRIA_JOGO(_ZTV9CFESTitle) extern const void *const uvria_vt_CFESTitle[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
typedef struct {
    uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)];
    int32_t estado;
} uvria_CContext_CFESTitle;
UVRIA_LAYOUT32(uvria_CContext_CFESTitle, estado, 0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_CFESTitle *uvria_CContext_ms_pThis;

typedef struct uvria_JNI_titulo uvria_JNI_titulo;
typedef struct {
    void *reservado[4];
    void (*posicoes_4_a_22[19])(void);
    void (*DeleteLocalRef)(uvria_JNI_titulo *, void *);
    void (*posicoes_24_a_112[89])(void);
    void *(*GetStaticMethodID)(uvria_JNI_titulo *, void *, const char *, const char *);
} uvria_FuncoesJNI_titulo;
UVRIA_LAYOUT32(uvria_FuncoesJNI_titulo, DeleteLocalRef, 0x5c);
UVRIA_LAYOUT32(uvria_FuncoesJNI_titulo, GetStaticMethodID, 0x1c4);
struct uvria_JNI_titulo { const uvria_FuncoesJNI_titulo *funcoes; };

UVRIA_JOGO(_ZN9CFESTitle8ms_iModeE) extern int32_t uvria_CFESTitle_ms_iMode;
UVRIA_JOGO(FE_bGoToInfoScreen) extern bool uvria_FE_bGoToInfoScreen;
UVRIA_JOGO(_ZN18CFEHelpTextManager6EnableEb) extern void uvria_CFEHelpTextManager_Enable(uvria_CFEHelpTextManager *este, bool liga);
UVRIA_JOGO(_ZN8CFETitle6EnableEb) extern void uvria_CFETitle_Enable(uvria_CFETitle *este, bool liga);
UVRIA_JOGO(_Z22FE_SetBackgroundOffsetff) extern void uvria_FE_SetBackgroundOffset(float x, float y);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNI_titulo *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_JNI_titulo *ambiente, void *classe, void *metodo, ...);

/* _ZN9CFESTitleC2Ev @00244518 */
uvria_CFESTitle *uvria_CFESTitle_cria(uvria_CFESTitle *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESTitle + 2);
    return este;
}

/* _ZN9CFESTitleD1Ev @00244544 */
uvria_CFESTitle *uvria_CFESTitle_destroi(uvria_CFESTitle *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN9CFESTitleD0Ev @00244548 */
void uvria_CFESTitle_destroi_e_apaga(uvria_CFESTitle *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN9CFESTitle12InitHelpTextEv @00244558 */
void uvria_CFESTitle_InitHelpText(uvria_CFESTitle *este)
{
    (void)este;
}

/* _ZN9CFESTitle4InitEPvS0_ @002445d0
*/
void uvria_CFESTitle_Init(uvria_CFESTitle *este, void *dados, void *extra)
{
    (void)dados;
    (void)extra;
    if (uvria_CContext_ms_pThis->estado == 2) return;
    este->tempo = 0.0f;
    uvria_CFESTitle_ms_iMode = 0;
    este->ultimo_tick = 0;
    este->iniciado = false;
    este->tentativas = 0;
    este->quadros = 0;
    este->progresso = 0;
    uvria_FE_bGoToInfoScreen = false;
    uvria_CFEHelpTextManager_Enable(este->tela.tela.ajuda, false);
    uvria_CFETitle_Enable(este->tela.tela.titulo, false);
}

/* _ZN9CFESTitle4ExitEv @00244664 */
void uvria_CFESTitle_Exit(uvria_CFESTitle *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    uvria_FE_SetBackgroundOffset(0.0f, 320.0f);
}

/* FUN_002558fc @002458fc
*/
int32_t uvria_CFESTitle_ResumeDownload(void)
{
    uvria_JNI_titulo *ambiente = uvria_AndroidApp_GetJNI();
    if (ambiente) {
        void *classe = uvria_AndroidApp_FindJavaClass("MainActivity");
        void *metodo = ambiente->funcoes->GetStaticMethodID(ambiente, classe, "ResumeDownload", "()V");
        uvria__JNIEnv_CallStaticVoidMethod(ambiente, classe, metodo);
        ambiente->funcoes->DeleteLocalRef(ambiente, classe);
    }
    return 0;
}

/* _ZN9CFESTitle12IsFullscreenEv @00245f70 */
bool uvria_CFESTitle_IsFullscreen(uvria_CFESTitle *este)
{
    (void)este;
    return true;
}
